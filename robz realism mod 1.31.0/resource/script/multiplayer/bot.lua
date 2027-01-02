-- ====================================================================================================
-- RobZ Realism 1.31.0: integrated 2026-12-04 from another mod, with credit (credit.md section 4).
-- Owner 2026-12-04: "batch integrate just the non test lua scripts from here with credit"
-- Source mod: "AI Spawn Improved for RobZ 1.30.x" (mod.info Name), Steam Workshop id 3756666257,
--   author marcohwlam (LICENSE copyright line), made for RobZ 1.30.x on game 3.262.
--   mod.info: "Based on cbyyy2013 Better AI and frontlines AI concepts."
-- File taken: resource/script/multiplayer/bot.lua of that mod. Local changes include a per-decision flag
--   snapshot for bot performance and two removals marked "RobZ Realism 2026-12-04" (owner: "149.3 a"): the printing of
--   environment values (user name, profile path) to game.log and the write of aispawn_probe.txt. The parts marked
--   "RobZ Realism 2026-12-22" are ours too: the cards of a unit, the seat of a bot in its team, maps without flag data.
--   2026-12-22: units under their card names of every year preset (owner: "Add them for bots, make sure bots have all the
--   updated names for eveything"). First done by a function TryOtherName; since 2026-12-23 "CARDS OF A UNIT" below does it.
--   2026-12-24: "TOWED GUNS" below (owner: "If the AI can move it's cannons and they understand the ene system add cannons
--   to robz bots as you think is logical", "And the barrage stuff").
-- Not taken from that mod: its tests folder, set/multiplayer/games/bots_generic.inc (its AI income values),
--   set/stuff artillery presets (PrepareTime 0), tools and docs.
-- Licence of the source, kept as its terms ask:
--   MIT License
--
--   Copyright (c) 2026 marcohwlam
--
--   Permission is hereby granted, free of charge, to any person obtaining a copy
--   of this software and associated documentation files (the "Software"), to deal
--   in the Software without restriction, including without limitation the rights
--   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
--   copies of the Software, and to permit persons to whom the Software is
--   furnished to do so, subject to the following conditions:
--
--   The above copyright notice and this permission notice shall be included in all
--   copies or substantial portions of the Software.
--
--   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
--   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
--   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
--   AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
--   LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
--   OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
--   SOFTWARE.
-- ====================================================================================================
require([[/script/multiplayer/bot.data]])
require([[/script/multiplayer/flag_sectors]])
GunRating = require([[/script/multiplayer/gun_ratings]])

-- Engine/API scope note: BotApi.Scene.Squads and BotApi.Scene.Flags are THIS bot's own view --
-- Squads is every squad this player (bot) currently controls (not the whole match), and Flags
-- is the full flag set with each flag's occupant/team-relative state. Each AI-controlled player
-- in a match runs its own instance of this script, so there is no cross-bot or cross-team read
-- here: BotApi.Commands:CaptureFlag/Spawn only ever act on this player's own units. This matters
-- for the catch-all order loop at the bottom of OnGameQuant (squads with no SquadTimers entry,
-- e.g. the pre-placed starting garrison that never went through AttemptSpawn/OnGameSpawn) --
-- it is safe to blanket-order everything in BotApi.Scene.Squads precisely because that set is
-- already scoped to this bot's own units.
Context = {
	Purchase = nil,
	SpawnInfo = nil,
	SquadTimers = {},
	FieldUnits = {},  -- squadId -> unit entry, tracks live units we spawned
	-- Descriptor for the one Spawn() call we're waiting on OnGameSpawn to confirm, or nil
	-- if none is outstanding. Single-slot (not a queue): only ever one unconfirmed spawn
	-- at a time, so the next GameSpawn event is unambiguously this one -- see PendingSpawn
	-- comment above SpawnSlotFree for why a multi-deep FIFO could not guarantee that.
	PendingSpawn = nil,
	PendingSpawnQuant = nil, -- Context.MatchQuants when PendingSpawn was issued, for timeout
	SpawnFlags = {
		isAirborne = false,
		isRare = false,
	},
	Cappers = {},      -- squadId -> true, cheap line units sent to grab neutral flags
	CapperTarget = {}, -- squadId -> flag name the capper is committed to until it is capped or lost
	LastWaveTime = 0,     -- Elapsed() at last wave start
	WaveRemaining = 0, -- units left to attempt in the current wave (0 = idle)
	WaveFails = 0,     -- consecutive failed Spawns this wave (MP-spent detector)
	WaveCooldown = 0,  -- quant countdown between spawns within a wave
	LastNeutralTime = 0,  -- Elapsed() at last neutral-capper trickle
	LastBackfillTime = 0, -- Elapsed() at last idle backfill
	LastDefenderTime = 0, -- Elapsed() at last MG defender trickle
	LastArtyTime = 0,     -- Elapsed() at last artillery defender trickle
	LastMortarTime = 0,   -- Elapsed() at last mortar keep-alive trickle
	LastAtTankTime = 0,   -- Elapsed() at last tank-destroyer keep-alive trickle
	LastSniperTime = 0,   -- Elapsed() at last sniper keep-alive trickle
	LastDeepStrikeTime = 0, -- Elapsed() at last airborne deep-strike drop
	AirborneSquads = {},    -- squadId -> true, elite airborne squads sent at enemy bases
	LastOfficerTime = 0,  -- Elapsed() at last officer keep-alive
	OfficerCame = nil,    -- Elapsed() at which the last officer arrived
	LastAtRifleTime = 0,  -- Elapsed() at last AT-rifle keep-alive
	LastAssaultGunTime = 0, -- Elapsed() at last assault-gun escort keep-alive
	LastSupportVehicleTime = 0, -- Elapsed() at last support-vehicle keep-alive
	RatioCount = 0,    -- ratio (non-aux) units spawned since the last aux batch
	Groups = {},        -- array of at most 2 live groups
	SquadGroup = {},    -- squadId -> index into Context.Groups
	FillGroup = nil,    -- index of the group currently being filled (set per spawn)
	AuxOwed = 0,       -- aux units still to inject in the current batch
	MatchQuants = 0,   -- quant ticks since match start (elapsed-time estimate)
	StartTime = nil,   -- os.time() at match start; set in OnGameStart
	GameClock = 0,     -- real game-seconds since match start (AdvanceClock accumulates this)
	LastWall = nil,    -- os.time() at the last Quant tick
	FailCooldown = {}, -- unit.unit -> Elapsed() seconds of last FAILED spawn (skip a while)
	PrevOwned = {},    -- flag name -> true if we owned it last tick
	LostStamp = {},    -- flag name -> Elapsed() seconds when we lost it (recapture priority)
	CapturedStamp = {}, -- flag name -> Elapsed() seconds when we captured it (settle grace)
	FlagLabel = {},    -- flag name -> {sector, rank, axis, x, y}; set by LabelFlags at start
	FlagBases = nil,   -- the matched map's base coords, or nil on an unrecognized map
	FlagOwner = {},    -- flag name -> {band, shared, mine, lat}; set by PartitionFlags at start
	-- RobZ Realism 2026-12-22 (see "CARDS OF A UNIT" and "SEAT OF THE BOT" below)
	Cards = {},        -- unit name or its CardPlaces line -> which buy card stands for the unit now
	AskedCard = nil,   -- card name of the last Spawn() call
	CardsOut = 0,      -- units found without a card in this preset
	AnyArrived = false, -- true once any squad was bought
	LastLost = nil,    -- the last spawn that never arrived, kept until the next one is claimed or confirmed
	Seat = nil,        -- place of this bot among the bots of its team: 1, 2, ...; nil while unknown
	SeatCount = nil,   -- number of bots in this team
	SeatMark = nil,    -- the line this bot prints to game.log to see when the log is on disk
	SeatTry = 1,       -- next entry of SeatTimes
	MapSure = false,   -- true once the map name comes from the log of this very match (CheckMap)
	MapRefused = false, -- true while the entry of a map name that is not sure is left out (LabelFlags)
	FlagTurn = {},     -- flag name -> order for flags without coordinates, different for each bot
	-- RobZ Realism 2026-12-24 (see "TOWED GUNS" below)
	Guns = {},         -- squadId -> { since = Elapsed() when it was bought, flag = the flag it is to hold, towed, freeAt }
	Tractors = {},     -- squadId of a tractor -> { flag = where it takes its gun, till = Elapsed() when it drives back }
	GunCrews = nil,    -- { push, barrage }: what the crews of this game version do by themselves (CrewsPushGuns)
	LastGunTime = 0,   -- Elapsed() at last front gun trickle
	LastBarrageGunTime = 0, -- Elapsed() at last howitzer or mortar trickle
	LastAaGunTime = 0, -- Elapsed() at last anti-aircraft gun trickle
	GunCheckTime = nil, -- Elapsed() at the last look at them
	LastGunBought = nil, -- Elapsed() at the last bought gun of any kind
	ArmourSinceGun = false, -- a tank has come since then
	BigGun = nil,      -- { unit, from }: the dear gun the bot saves for right now
	BigGunNext = 0,    -- Elapsed() from which it may save again
	BigGuns = {},      -- unit name -> how many of this dear gun were bought
	PairInfo = nil,    -- the unit of the card of two squads that has just arrived; the second one comes in the same quant
	PairQuant = nil,
	PairTractor = nil, -- squadId of the first of the two when it is a tractor
	-- RobZ Realism 2026-12-31 (see EnemyTanks and "STAND-INS IN CONQUEST" below)
	TanksSeen = false, -- the last answer of the game to EnemyHasTanks
	TanksAt = nil,     -- Elapsed() at which it was given; nil: not asked yet
	StandIns = false,  -- true in Conquest: the squad that arrives may be another one than the squad asked for
}

-- Wave spawning. The engine accepts at most ~1 Spawn per quant tick, so a wave
-- must be SPREAD across quants, not dumped in one tick (doing so wasted MP: one
-- unit landed and the rest were rejected, leaving 3000+ MP unspent at game end).
-- Each wave attempts up to phase.budget units, one every WaveSpawnSpacing quants,
-- and ends early only after MaxWaveFails spawns in a row fail (= truly out of MP).
-- Global (not local), unlike the other tuning constants nearby: tests reference these by name
-- from outside bot.lua's dofile'd chunk (Lua file-locals in a dofile'd chunk are invisible to
-- code outside it).
WaveIntervalSec     = 110  -- seconds between wave starts
MinWaveIntervalSec  = 35   -- floor: never faster than ~35s even when far behind

-- Gun-rating (AP) boost: when the enemy fields armor, weightOf leans the within-tier
-- pick toward the candidate with the highest penetration (GunRating, from gun_ratings.lua).
-- Global (not local), same reason as WaveIntervalSec above: the offline test suite
-- asserts GunRatingMul directly.
GunRatingRef    = 60    -- mm; reference penetration (roughly a medium tank's flank)
GunRatingMulMin = 0.5
GunRatingMulMax = 1.8

function GunRatingMul(unitId)
	local r = GunRating and GunRating[unitId]
	if not r or not EnemyTanks() then return 1.0 end
	local m = r / GunRatingRef
	if m < GunRatingMulMin then m = GunRatingMulMin end
	if m > GunRatingMulMax then m = GunRatingMulMax end
	return m
end

local WaveSpawnSpacing = 7      -- quants between spawns inside a wave (~0.1s)
local PendingSpawnTimeoutQuants = 20 -- give up on an unconfirmed spawn after this many quants
local MaxWaveFails    = 6       -- consecutive failed Spawns => treat MP as spent, end wave

-- Late-game heavy-tank affordability guard: repeatedly failing to spawn a heavy tank (too
-- expensive right now) just burns the attempt cadence without ever landing one, while cheaper
-- tiers keep draining MP behind it -- the army never actually accumulates enough to afford
-- the heavy. After HeavyFailStreakLimit consecutive failed heavy-tier Spawn attempts in the
-- late phase, slow down EVERY interval-gated spawn cadence (every check site multiplies its
-- base interval by IntervalMult()) for SpawnSlowdownSec instead of a hard stop -- a -100% rate
-- change (interval doubled) so MP still banks up toward the heavy, just at half the outflow,
-- while DEFENDER/backfill/etc keep enough on the field that it doesn't go empty during the
-- window.
local HeavyFailStreakLimit = 3     -- consecutive failed late-phase heavy Spawn attempts => slow down
local SpawnSlowdownSec     = 150   -- seconds every interval runs at HeavyFailSlowdownMult once tripped
local HeavyFailSlowdownMult = 2.0  -- -100% rate change: every interval doubles during the window
local ArmorBankSec = 90   -- seconds: after an affordable armor unit fails to spawn (MP balance
                          -- drained), refuse to downgrade to a cheaper tier for this long so MP
                          -- banks toward the armor. Self-ends the instant armor is affordable.

-- Neutral-flag capper trickle: every NeutralInterval quants, if any flag is
-- neutral, spawn one cheap single soldier ordered to grab a neutral flag.
local NeutralIntervalSec  = 12   -- seconds between capper checks (longer cooldown: cappers trickle, not stream)
local CapperCap       = 6       -- max live single-soldier cappers (prevents stacking)
-- Cappers re-pick their target far faster than the standard 3-minute rotation so a capper
-- rolls on to the next neutral flag right after taking one, instead of idling on it.
local CapperRotationPeriod = 15 * 1000 -- ms between capper target re-picks
-- Distance falloff (world units, same scale as ArtyReach) applied to capper target choice:
-- a flag this far from our nearest owned ground has its priority halved. Without this, a
-- capper is equally likely to be sent across the whole lane as to the flag next door; the
-- far pick dies to opportunistic fire en route far more often, so that flag never finishes
-- capping while a safer, closer one sits neutral and unpicked. Distance only narrows the
-- choice among same-tier candidates -- it never promotes a farther enemy-held flag over a
-- closer neutral one by more than the existing 5:1 base-weight gap allows.
local CapperNearRange = 2500
local GroupHomeGraceSec = 240 -- first N seconds: groups ignore OWN-sector (home) flags and push forward
local GroupTargetStuckSec = 480 -- if a group can't take its target within this long, force a re-pick
-- A flag's occupant flipping to our team is the only capture signal the engine exposes (no
-- progress %, no "still contesting" flag) -- it is NOT proof the capture is secure. Without
-- this grace period, a group/capper that just took a flag saw it as no longer a valid target
-- (FlagTier/FlagAttackable/FlagNeutralByName all treat an owned flag as done) and immediately
-- moved on the same tick, sometimes before the position was defended -- letting the enemy
-- recontest an undefended, barely-won flag. During this window a just-captured flag still
-- counts as the group/capper's objective (hold it), instead of the next target.
local CaptureSettleSec = 30

-- When a Spawn fails (usually the picked unit is unaffordable right now), bench
-- that unit for FailCooldownSec seconds so the picker falls through to a cheaper tier
-- instead of hammering the same too-expensive unit until MaxWaveFails ends the wave.
local FailCooldownSec     = 10   -- seconds bench after a failed spawn

-- Between waves the field still loses units; backfill trickles one spawn every
-- BackfillInterval quants while idle to keep the composition near its ratio.
-- A quiet window after each wave start keeps backfill from merging into the wave
-- and reading as one continuous infantry stream.
local BackfillIntervalSec = 50   -- seconds between idle backfill spawns
local BackfillQuietSec    = 30   -- seconds after a wave start before idle backfill may resume

-- Between-wave defensive trickle: a small, capped number of mobile MG teams (mgs2)
-- sent to dig in on owned flags. Only fires while idle and only when we hold ground.
-- Global (not local): tests reference these by name from outside bot.lua's dofile'd chunk
-- (Lua file-locals in a dofile'd chunk are invisible to code outside it), and ValidateFactionBias
-- needs DefenderCap to check the "mg" FactionBias category.
DefenderIntervalSec = 40   -- seconds between defender checks
DefenderCap      = 3       -- max live MG teams the bot keeps fielded
-- Global (not local), unlike the other tuning constants below: tests reference these by name
-- from outside bot.lua's dofile'd chunk (Lua file-locals in a dofile'd chunk are invisible to
-- code outside it).
ArtyIntervalSec  = 65      -- seconds between artillery trickle checks (rarer than MG)
-- max live artillery pieces the bot keeps fielded, shared across every arty subtype (field/
-- heavy/rocket) a faction has. At 1, the first subtype to unlock and win GetArtyUnit's
-- priority-weighted pick (usually the cheapest/earliest, e.g. wespe_ss at unlock=900) fills
-- the only slot and, as long as it survives, permanently locks out every other subtype for
-- the rest of the match -- e.g. ger_ss's sdkfz4_ss rocket halftrack (unlock=1200, lowest
-- priority of the three) would essentially never get a turn. 2 gives a second subtype room
-- to appear once its own unlock passes, without turning artillery into a real force pillar.
ArtyCap          = 1       -- baseline max live artillery (see ArtyCapNow for the live value)
BadlyLosingDeficit = 3     -- FlagDeficit at/above which artillery is dropped entirely
-- Hand-carried mortar keep-alive, mirroring the artillery pattern above: its own cap+interval
-- pair, independent of the generic aux batch (which would otherwise let it compete with
-- AT/MG/sniper/officer/AA for a fixed AuxPerCycle=2 slot -- see the collectAux exclusion).
MortarIntervalSec = 65     -- seconds between mortar trickle checks
MortarCap         = 2      -- max live hand-carried mortars the bot keeps fielded
-- Tank destroyer (UnitClass.ATTank) keep-alive, mirroring the artillery/mortar pattern above:
-- its own cap+interval pair, independent of the generic aux batch (which would otherwise let
-- it compete with AT-infantry/MG/sniper/officer/AA for a fixed AuxPerCycle=2 slot -- see the
-- collectAux exclusion). Still gated by AuxEligible-equivalent logic (enemyHasTanks) inside
-- the call site, not this trickle itself -- see the ATTANK call site.
AtTankIntervalSec = 65     -- seconds between tank-destroyer trickle checks
AtTankCap         = 1      -- max live tank destroyers the bot keeps fielded
-- Sniper keep-alive, mirroring the artillery/mortar/attank pattern above: its own cap+interval
-- pair, independent of the generic aux batch (which would otherwise let it compete with
-- MG/officer/AA for a fixed AuxPerCycle=2 slot -- see the collectAux exclusion). No phaseGate
-- (unlike ATTank's enemyHasTanks gate): a sniper is useful regardless of enemy composition.
SniperIntervalSec = 65     -- seconds between sniper trickle checks
SniperCap         = 1      -- max live snipers the bot keeps fielded
local DeepStrikePct        = 0.65   -- trigger deep-strike when enemy holds > this share of all flags
local DeepStrikeIntervalSec = 200   -- seconds between airborne drops (frontline-equivalent of c(900) x 0.2)
local DeepStrikeCap        = 2      -- max live airborne squads kept fielded
-- Firing reach per artillery subtype, in flag_sectors.lua world units (reach = range x 10,
-- see the 2026-06-29 placement design). Used to keep a piece on the REARMOST owned flag
-- from which an enemy/contested target is already in range, so it never over-runs forward.
local ArtyReach        = { rocket = 2200, field = 3000, heavy = 4000 }
-- A piece never sits closer than this to its nearest target: the safe-band lower bound.
-- A flag qualifies as a firing position only when its nearest target distance is in
-- [ArtySafeMin, reach]. No qualifying flag => the piece stays parked at base, unexposed.
local ArtySafeMin      = 1500    -- world units; standoff floor from the nearest enemy fire

-- Officer keep-alive: after OfficerUnlock seconds, keep up to OfficerCap officers parked
-- at the spawn (no capture order) -- they hold the unit cap and must not die at the front.
local OfficerUnlock   = 600     -- seconds before officers become available (~10 min)
local OfficerIntervalSec  = 50   -- seconds between officer checks
local OfficerCap      = 1       -- max live officers
-- RobZ Realism 2026-12-24, owner: "Fix the bot scripts": a dead officer was replaced as soon as his card was charged, after
-- 150 s in some presets of 1941 to 1943 and after 1800 s in the others. Now he is replaced after 1800 s in all of them.
local OfficerRestSec  = 1800

-- AT-rifle keep-alive: from mid phase on, keep one AT rifle on the field (anti half-track).
local AtRifleIntervalSec  = 40   -- seconds between AT-rifle keep-alive checks
local AtRifleCap      = 1       -- max live AT rifles kept

-- Assault-gun escort keep-alive: units tagged assault=true (stuh42, brummbar, ...) are
-- close-support gun-howitzers, not backline artillery -- they escort a group and follow its
-- target, same shape as the AT-rifle keep-alive above, instead of parking at a rear
-- safe-band flag via ArtilleryTargetFlag like wespe/hummel/sdkfz4.
local AssaultGunIntervalSec = 60   -- seconds between assault-gun keep-alive checks
local AssaultGunCap    = 1       -- max live assault guns kept PER DESIGNATED INSTANCE (see below)

-- True if this bot instance is the one designated to run the assault-gun keep-alive trickle.
-- AssaultGunCap is per-instance (each bot player's Context is independent, and the engine
-- exposes no cross-player squad visibility -- see the Context.AssaultGunDesignated comment
-- in OnGameStart), so with teamSize>1 every teammate would otherwise independently field its
-- own capped assault gun, letting the team field up to teamSize instead of 1. Solo teams
-- (teamSize<=1) always run it.
-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic":
-- every second bot OF THE TEAM runs it (seat 1, 3, ...). Was: every odd playerId. The game numbers the players in the
-- order of the lobby, both teams mixed, so one team got all the assault guns and the other none. Pure.
function AssaultGunDesignatedFor(teamSize, seat)
	if (teamSize or 1) <= 1 then return true end
	return seat ~= nil and seat % 2 == 1
end

-- Support-vehicle keep-alive: units tagged support=true (e.g. the 75mm gun halftracks) get
-- their own guaranteed slot, mirroring the AT-rifle keep-alive shape, instead of competing
-- for AuxPerCycle picks in the crowded generic aux pool (which also holds every faction's
-- MG/AT/sniper/flame variants -- ger alone has 7 duplicate MG entries in there). Attaches to
-- a group as an escort (aux member, does not fill the combat cap), same as the AT rifle.
local SupportVehicleIntervalSec = 140  -- seconds between support-vehicle keep-alive checks
local SupportVehicleCap    = 1       -- max live support vehicles kept

local PAUSE_CLAMP = 2  -- seconds; an inter-quant os.time gap larger than this is a pause/hitch, skipped


-- Match elapsed seconds: a wall-clock accumulator advanced only on Quant ticks (see AdvanceClock),
-- so it tracks real game-seconds and is pause-immune (frozen while the sim is paused).
function Elapsed()
	return Context.GameClock
end

-- Accumulate real seconds between consecutive Quant events. A gap > PAUSE_CLAMP (pause / multi-second
-- hitch) or a backward clock step is skipped so the clock never jumps.
function AdvanceClock()
	local now = os.time()
	if Context.LastWall then
		local d = now - Context.LastWall
		if d >= 0 and d <= PAUSE_CLAMP then
			Context.GameClock = Context.GameClock + d
		end
	end
	Context.LastWall = now
end

-- True while the enemy has a tank. RobZ Realism 2026-12-31, owner: "Fix all but the disabled maps": the answer of the game is kept
-- for a second of match time, for all callers. The game looks through every actor of the map until it finds a tank, and the
-- trickle of the tank destroyers (TryCappedTrickle) asked in every tick for as long as there was none.
-- A match that is loaded starts this script anew; an answer from later than now is not used either.
function EnemyTanks()
	local now = Elapsed()
	if not Context.TanksAt or now < Context.TanksAt or now - Context.TanksAt >= 1 then
		Context.TanksSeen = BotApi.Commands:EnemyHasTanks()
		Context.TanksAt = now
	end
	return Context.TanksSeen
end

-- True when the income is high enough for this unit (min_income in bot.data.lua). RobZ Realism 2026-12-31, owner: "Fix all but the disabled maps":
-- an income of 0 says nothing about the money and refuses no unit. The game reports 0 in the wave presets, where the money
-- comes in one sum every few minutes, and in every match whose budget is fully paid out (Conquest too). Bots bought no tank
-- there. The unlock time (GetUnitToSpawn) and the price (the game) still hold, also in the first tick of a match, when the
-- income is not known yet. Was: income >= min_income alone.
function IncomeAllows(unit, income)
	return income <= 0 or income >= (unit.min_income or -1)
end

local MainGroupSize = 5   -- main prong member count (fallback; per-phase mainGroup overrides)
local SubGroupSize  = 3   -- sub prong member count  (fallback; per-phase subGroup overrides)
local MaxGroups = 2       -- main + sub prongs on adjacent flags

-- Hard ceiling on this bot's OWN live squads (combat fill). The engine is 32-bit (~2GB);
-- on team games every AI bot runs this script, so per-bot count multiplies. Aux counts 0.5
-- (see OwnedSquadCount), so 24 is roughly 24 combat or up to ~32-40 mixed squads. Sized for
-- 2v2 (<=4 bots): ~96 weighted / ~130-160 real squads, under the ~200-squad level that OOM'd
-- the 32-bit engine. Lower this if playing larger team games. Tune per typical match size.
local MaxLiveSquads = 24

-- Half-width (normalized lateral units [0,1]) of the SHARED band around each internal
-- teammate-band boundary. Flags within this margin belong to both teammates on purpose;
-- narrower = cleaner split, wider = more overlap/coverage. Tunable.
local PartSharedHalfWidth = 0.15

-- Composition is driven by a core infantry : tank ratio. Auxiliary units do not
-- count toward the ratio; they are injected up to a cap and filtered by trigger.
local Ratio      = 4    -- target core infantry per tank (4:1)
-- After each full ratio cycle (sum of the phase's target weights), inject this many
-- auxiliary units (AT / sniper / flame / MG). Aux never counts toward the ratio.
local AuxPerCycle = 2

-- Role assignment. Defender classes hold captured flags; everything else pushes
-- enemy/neutral flags. BotApi has no "hold position" order, so "defend" means the
-- squad is routed to an owned flag and the engine fights off attackers there.
-- Global (not local) so the offline test suite can assert membership directly.
DefenderClasses = {
	[UnitClass.ATInfantry]    = true,  -- AT teams anchor the line
	[UnitClass.AATank]        = true,  -- AA covers the rear
	[UnitClass.ArtilleryTank] = true,  -- SPGs sit back
	[UnitClass.Sniper]        = true,
	[UnitClass.Officer]       = true,
	[UnitClass.MG]            = true,  -- MG teams dig in on owned flags
	[UnitClass.Mortar]        = true,  -- mortars sit back on owned flags, same as MG
	[UnitClass.Cannon]        = true,  -- towed guns hold one owned flag each, see "TOWED GUNS"
}

local PIter = {}
PIter.__index = PIter

function PIter:new(data)
	local obj = { idx = nil, rpt = nil, purchases = data }
	self.nextIndex(obj)
	return setmetatable(obj, self)
end

function PIter:current()
	if self.idx then return self.purchases[self.idx].Units end
end

function PIter:nextIndex()
	self.idx = next(self.purchases, self.idx)
	if self.idx then self.rpt = self.purchases[self.idx].Repeat
	else self.rpt = nil end
end

function PIter:moveNext()
	if not self.rpt or self.rpt == 0 then return end
	self.rpt = self.rpt - 1
	if self.rpt == 0 then self:nextIndex() end
end

function PIter:advanceGroup()
	self.idx = next(self.purchases, self.idx)
	if not self.idx then self.idx = next(self.purchases) end
	self.rpt = self.purchases[self.idx].Repeat
end

-- Weighted-random pick. NOTE: the loop below can, in principle, run off the end without
-- matching (float rounding on `bound / total` can leave the last boundary a hair under 1.0
-- while rnd lands in that sliver) -- with a plain `for` returning nothing in that branch, this
-- would silently hand back nil even though total > 0 and a valid item existed. Every caller
-- (capper/flag targeting, unit picks) treats nil as "no candidate" and drops the order/spawn
-- entirely, so falling off the end must never happen: always return the last item as a fallback.
function GetRandomItem(items, getRate)
	local item_rates = {}
	local total = 0
	for i, item in pairs(items) do
		local rate = getRate(item)
		total = total + rate
		table.insert(item_rates, {i = item, r = rate})
	end
	if total == 0 then return nil end
	local rnd = math.random()
	local bound = 0.0
	for j, item_rate in pairs(item_rates) do
		bound = bound + item_rate.r
		if rnd < bound / total then return item_rate.i end
	end
	return item_rates[#item_rates].i
end

-- Scene.Flags materializes a new Lua table on every read. Keep one per decision,
-- never on Context. Iterate the original sparse list for selection and random
-- weights. The indexes are for lookups only, so ties retain engine order.
local function ReadFlags()
	local flags = {
		list = BotApi.Scene.Flags, team = BotApi.Instance.team, enemyTeam = BotApi.Instance.enemyTeam,
		byName = {}, owned = {}, held = 0, enemyHeld = 0, total = 0,
		tiers = {}, distances = {},
	}
	for _, flag in pairs(flags.list) do
		local name = flag.name
		-- Named lookups used the first match. Frontier checks accept any owned match.
		flags.byName[name] = flags.byName[name] or flag
		flags.total = flags.total + 1
		if flag.occupant == flags.team then
			flags.held = flags.held + 1
			flags.owned[name] = true
		end
		if flag.occupant == flags.enemyTeam then flags.enemyHeld = flags.enemyHeld + 1 end
	end
	-- RobZ Realism 2026-12-31: a field order of High Command brings a flag that was not there before (SceneEntry).
	for name, flag in pairs(flags.byName) do
		if flag.x and not Context.FlagLabel[name] then
			LabelFlags()
			PartitionFlags()
			break
		end
	end
	return flags
end

function IsCapturedFlag(flags, flag) return flag.occupant == flags.team end
function IsEnemyFlag(flags, flag)    return flag.occupant == flags.enemyTeam end
function IsNeutralFlag(flags, flag)
	return flag.occupant ~= flags.team
	   and flag.occupant ~= flags.enemyTeam
end

-- True if the named flag exists and is currently neutral (capture in progress, not yet
-- ours and not taken by the enemy). Used to keep a capper committed to its flag.
function FlagNeutralByName(flags, name)
	local flag = flags.byName[name]
	return flag ~= nil and IsNeutralFlag(flags, flag)
end

function GetFlagPriority(flags, flag)
	if     IsCapturedFlag(flags, flag) then return FlagPriority.Captured
	elseif IsEnemyFlag(flags, flag)    then return FlagPriority.Enemy
	else                             return FlagPriority.Neutral
	end
end

-- Defenders weight owned flags highest, but still drift forward if the bot holds
-- none so they never sit idle.
function DefenderFlagPriority(flags, flag)
	if     IsCapturedFlag(flags, flag) then return 3.0
	elseif IsNeutralFlag(flags, flag)  then return 1.0
	else                             return 0.5
	end
end

-- Distance to the nearest enemy-held or contested flag from (x, y), or nil if there are
-- no targets or no coords. The firing-position test below reads this distance directly.
function ArtyNearestTarget(flags, x, y)
	if not x or not y then return nil end
	local best = nil
	for _, f in pairs(flags.list) do
		local lab = Context.FlagLabel[f.name]
		local isTarget = IsEnemyFlag(flags, f) or (lab and lab.sector == "CONTESTED")
		if isTarget and lab and lab.x and lab.y then
			local dx, dy = lab.x - x, lab.y - y
			local d = math.sqrt(dx * dx + dy * dy)
			if not best or d < best then best = d end
		end
	end
	return best
end

-- Score an OWNED flag as an artillery firing position. A flag qualifies only when its
-- nearest target sits inside the safe band [ArtySafeMin, reach]: far enough that the
-- piece is not overrun by enemy fire, near enough to actually hit. Among qualifying flags
-- the rearmost (lowest team-axis) scores highest, so a piece sits as far back as it can
-- while still reaching a target. A non-qualifying flag scores 0 -- the router then parks
-- the piece at base rather than sending it somewhere too exposed or out of range.
function ArtilleryFlagPriority(flags, flag, entry)
	if not IsCapturedFlag(flags, flag) then return 0 end
	local label = Context.FlagLabel[flag.name]
	if not label then return 0 end
	local sub = entry and entry.arty
	local reach = ArtyReach[sub] or ArtyReach.field
	local d = ArtyNearestTarget(flags, label.x, label.y)
	if not d or d < ArtySafeMin or d > reach then return 0 end
	return 3.0 - (label.axis or 0.5)
end

-- The owned flag an artillery piece should hold, or nil to stay parked at base. Picks the
-- highest-scoring (rearmost qualifying) flag deterministically; ties break toward the
-- first scanned, which is good enough since equal scores mean equal safety.
function ArtilleryTargetFlag(flags, entry)
	local best, bestK = nil, 0
	for _, f in pairs(flags.list) do
		local k = ArtilleryFlagPriority(flags, f, entry)
		if k > bestK then best, bestK = f.name, k end
	end
	return best
end

-- The flag an airborne deep-strike squad should attack: the FURTHEST enemy-held flag in
-- the enemy base sector (max team-axis = deepest in enemy territory; tiebreak by name so
-- teammates agree). As each base falls it stops being enemy-held, so successive calls roll
-- inward through the remaining bases. When no enemy base remains, fold into the main group
-- target (Context.Groups[1]); nil if there is nothing to attack.
function DeepStrikeTarget(flags)
	local best, bestAxis
	for i, flag in pairs(flags.list) do
		local label = Context.FlagLabel[flag.name]
		if label and label.sector == "ENEMY" and IsEnemyFlag(flags, flag) then
			local axis = label.axis or 0.5
			if not best or axis > bestAxis or (axis == bestAxis and flag.name < best) then
				best, bestAxis = flag.name, axis
			end
		end
	end
	if best then return best end
	-- Never fall back to a home-sector flag: the main group may legitimately be
	-- recapturing an OWN flag post-grace-period, but paras dropped there would land
	-- in our own territory instead of contesting the enemy.
	local fallback = Context.Groups[1] and Context.Groups[1].target
	if fallback then
		local label = Context.FlagLabel[fallback]
		if label and label.sector == "OWN" then return nil end
	end
	return fallback
end

function IsDefender(squad)
	local entry = Context.FieldUnits[squad]
	return entry ~= nil and DefenderClasses[entry.class] == true
end

function GetFlagToCapture(flags, getPriority)
	-- consider every flag (stock-game behavior); the frontlines name filter was
	-- mis-routing squads and stalling them at the spawn point
	local choices = {}
	for i, flag in pairs(flags.list) do
		table.insert(choices, {name = flag.name, k = getPriority(flags, flag)})
	end
	return GetRandomItem(choices, function(f) return f.k end)
end

-- Cappers grab uncontested ground inside this bot's own lane: neutral flags first,
-- then in-lane enemy-held flags. Two hard exclusions (weight 0 = never picked):
--   * the enemy home sector -- cheap single units must not walk into the enemy base.
--   * a teammate's partition -- each bot's cappers stay in their own sector.
-- A flag we already own also returns 0 so a capper moves on to the next target after
-- a capture instead of sitting on the flag it just took.
function CapperFlagPriority(flags, flag)
	local label = Context.FlagLabel[flag.name]
	if label and label.sector == "ENEMY" then return 0 end
	local owner = Context.FlagOwner[flag.name]
	if owner and not owner.mine then return 0 end
	local base
	if     IsNeutralFlag(flags, flag)  then base = 5.0
	elseif IsEnemyFlag(flags, flag)    then base = 1.0
	else                             return 0
	end
	-- Favor the nearest candidate flag to our own ground (see CapperNearRange comment):
	-- skip the discount when position data is unavailable (unit-test flags, or a map
	-- with no flag_sectors.lua coords) so the base weight is unaffected.
	if label and label.x then
		local d = NearestOwnedDist(flags, label)
		if d then
			local r2 = CapperNearRange * CapperNearRange
			base = base * r2 / (r2 + d)
		end
	end
	return base
end

-- True if some flag currently scores > 0 under CapperFlagPriority, i.e. a capper spawned
-- right now would actually have somewhere to go. Gating the trickle on this (instead of a
-- plain global neutral-flag count, which the trickle used to use) matters in a partitioned
-- team game: a neutral flag can exist in a teammate's lane while THIS bot's own lane has none,
-- so "a neutral flag exists somewhere" does not imply a capper has a legal target. Spawning on
-- that mismatch produced a capper with no CaptureFlag order at all (GetFlagToCapture returns
-- nil, CaptureFlag's `if flag then` just skips the order) -- one of the "capper stuck at base"
-- symptoms, distinct from the SpawnQueue FIFO desync fixed earlier.
function AnyCapperTarget(flags)
	for _, flag in pairs(flags.list) do
		if CapperFlagPriority(flags, flag) > 0 then return true end
	end
	return false
end

-- ==========================================================================================
-- CARDS OF A UNIT
-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic".
-- The game answers "bought" for a card that is hidden or not sold in the chosen year, and nothing arrives
-- (eBotExports.cpp, eCommandsExport::Spawn). So the bot keeps, for each unit, the card to ask for now:
--   the squad arrived      -> the game hides this card and shows the next one of its place: step on
--   nothing arrived        -> this card is not on sale: step on; after the last card of the step take the older cards;
--                             after the last step the unit is out for this match
-- The names come from CardPlaces in bot.data.lua.
-- Lines in game.log:   CARD_NOT_SOLD          no card of the unit is sold in this preset, the bot leaves it out. Normal in
--                                             the early years
--                      ALERT ARMY_NOT_SOLD    20 units tried, none is sold: this army has no cards in this preset
--                      ALERT CARD_OUT_OF_STEP  cards that were bought before did not arrive; tried again after a minute
--                      ALERT CARD_LATE       a squad arrived after the bot had given it up; it is taken in as usual
-- ==========================================================================================
local ArmyOutAlert = 20 -- units found without a card, and not one squad bought, before ALERT ARMY_NOT_SOLD
local CardRetrySec = 60 -- seconds before a unit whose cards all went missing after earlier purchases is tried again

local function CardState(name)
	local place = CardPlaces and CardPlaces[name]
	local state = Context.Cards[place or name]
	if state then return state end
	local steps = {}
	for _, step in ipairs(place or { name }) do
		steps[#steps + 1] = type(step) == "table" and step or { step }
	end
	-- The game stores card names in small letters and compares exactly; "Bulgarian_Infantry(axis_minor)" was never found.
	-- The name as written stays as the second step, in case a game version does it the other way.
	if not place and name ~= string.lower(name) then table.insert(steps, 1, { string.lower(name) }) end
	state = { steps = steps, step = 1, at = 1, gone = {}, known = {}, out = false, waitUntil = 0 }
	Context.Cards[place or name] = state
	return state
end

-- Move to the next card of the step that may be on sale; the current card comes last. False when none is left.
local function NextCard(state)
	local ring = state.steps[state.step]
	for i = 1, #ring do
		local at = (state.at + i - 1) % #ring + 1
		if not state.gone[ring[at]] then
			state.at = at
			return true
		end
	end
	return false
end

-- The card that stands for the unit now.
function CardNow(unit)
	local state = CardState(unit.unit)
	return state.steps[state.step][state.at]
end

-- True when the unit has no card at all in this preset.
function CardOut(unit)
	return CardState(unit.unit).out
end

-- True when the unit may be asked for now: it has a card, and it was not refused a moment ago (FailCooldownSec).
function UnitReady(unit)
	local state = CardState(unit.unit)
	if state.out or Elapsed() < state.waitUntil then return false end
	-- The bot saves for a dear gun (SaveForGun): only this gun and cappers may be bought.
	if Context.BigGun and unit ~= Context.BigGun.unit and not unit.line then return false end
	local failed = Context.FailCooldown[unit.unit]
	return failed == nil or Elapsed() - failed >= FailCooldownSec
end

-- Every purchase goes through here: asks for the card that stands for the unit now.
function SpawnUnit(unit, size)
	local state = CardState(unit.unit)
	if state.out then return false end
	Context.AskedCard = state.steps[state.step][state.at]
	-- A pair of guns comes as two squads, or the order to a squad would move only the first gun.
	-- So does a tractor with its gun, or the gun could get no order of its own.
	if GunPairs and (GunPairs[Context.AskedCard] or GunTows[Context.AskedCard]) then size = 1 end
	return BotApi.Commands:Spawn(Context.AskedCard, size)
end

-- The squad of this purchase arrived.
function CardArrived(unit, card)
	local state = CardState(unit.unit)
	for s, ring in ipairs(state.steps) do
		for at, name in ipairs(ring) do
			if name == card then state.step, state.at = s, at end
		end
	end
	Context.AnyArrived = true
	state.out = false
	state.known[card] = true
	for name in pairs(state.known) do state.gone[name] = nil end
	NextCard(state)
end

-- Nothing arrived for this purchase.
function CardLost(unit, card)
	local state = CardState(unit.unit)
	state.gone[card] = true
	if NextCard(state) then return end
	if next(state.known) then
		for name in pairs(state.known) do state.gone[name] = nil end
		NextCard(state)
		state.waitUntil = Elapsed() + CardRetrySec
		print("[AISPAWN] ALERT CARD_OUT_OF_STEP unit=" .. tostring(unit.unit) .. PidTag())
	elseif state.step < #state.steps then
		state.step, state.at = state.step + 1, 1
	else
		state.out = true
		print("[AISPAWN] CARD_NOT_SOLD unit=" .. tostring(unit.unit) .. PidTag())
		Context.CardsOut = Context.CardsOut + 1
		if Context.CardsOut == ArmyOutAlert and not Context.AnyArrived then
			print("[AISPAWN] ALERT ARMY_NOT_SOLD army=" .. tostring(BotApi.Instance.army) .. PidTag())
		end
	end
end

-- Pick a cheap line-infantry unit from the current faction roster, or nil.
function GetLineUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local lines = {}
	for i, t in pairs(roster) do
		if t.line and t.class == UnitClass.Infantry and UnitReady(t) then table.insert(lines, t) end
	end
	if #lines == 0 then return nil end
	return GetRandomItem(lines, function(t) return t.priority end)
end

-- The capper unit: a single soldier, not a full squad. RobZ exposes a one-man rifleman
-- as "riflemans2(<army>)" for every faction the bot fields, so a capper is one body that
-- grabs an undefended flag without burning a whole squad's manpower. Falls back to a line
-- squad only on an unknown faction (no roster), where the single-man name is unverified.
function GetCapperUnit()
	local army = BotApi.Instance.army
	local roster = Purchases[1] and Purchases[1].Units[army]
	if not roster then return GetLineUnit() end
	-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic":
	-- CapperUnits (bot.data.lua) names the single soldier of an army that has no "riflemans2" card (axis_minor).
	local name = (CapperUnits and CapperUnits[army]) or ("riflemans2(" .. army .. ")")
	local capper = { class = UnitClass.Infantry, unit = name, line = true, inf = "rifle" }
	if not UnitReady(capper) then return nil end
	return capper
end

-- The defender MG: use the cheapest MG only (the basic mgs2 team). Falls back to any
-- MG if a faction has no mgs2, or none in the chosen year (CardOut). An mgs2 that is only charging is waited for.
function GetMGUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	for i, t in pairs(roster) do
		if t.class == UnitClass.MG and string.find(t.unit, "mgs2", 1, true) and not CardOut(t) then
			return UnitReady(t) and t or nil
		end
	end
	for i, t in pairs(roster) do
		if t.class == UnitClass.MG and UnitReady(t) then return t end
	end
	return nil
end

-- Flags we currently own (something worth defending).
function HeldFlagCount(flags)
	return flags.held
end

-- Live MG teams we have fielded (the defender cap).
function LiveMGCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.MG then n = n + 1 end
	end
	return n
end

-- An artillery unit from the current faction roster, drawn by priority, or nil. Filters out
-- subtypes not yet unlocked (GetUnitToSpawn's pool does this for every other unit; the arty
-- trickle calls this directly instead, so it must apply the same check itself) and any
-- subtype already fielded live, so with ArtyCap > 1 the extra slot(s) go toward variety
-- instead of a second copy of whichever subtype won the last pick.
function GetArtyUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local elapsed = Elapsed()
	local live = {}
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.ArtilleryTank then live[entry.unit] = true end
	end
	local arty = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.ArtilleryTank and not t.assault -- assault guns escort the
		-- main group instead (see GetAssaultGunUnit); they are not backline artillery.
		and (t.unlock == nil or elapsed >= t.unlock)
		and UnitReady(t)
		and not live[t.unit] then
			table.insert(arty, t)
		end
	end
	if #arty == 0 then return nil end
	return GetRandomItem(arty, function(t) return t.priority end)
end

-- Live backline artillery pieces we have fielded (the artillery cap). Excludes assault=true
-- guns (stuh42, brummbar, ...) -- those escort a group under their own separate cap
-- (AssaultGunCap), not this backline one.
function LiveArtyCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.ArtilleryTank and not entry.assault then n = n + 1 end
	end
	return n
end

-- Live hand-carried mortars we have fielded (the mortar keep-alive cap).
function LiveMortarCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.Mortar then n = n + 1 end
	end
	return n
end

-- A hand-carried mortar from the current faction roster, drawn by priority, or nil. Mirrors
-- GetArtyUnit: filters out subtypes not yet unlocked and any subtype already fielded live, so
-- with MortarCap > 1 the extra slot goes toward variety instead of a duplicate.
function GetMortarUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local elapsed = Elapsed()
	local live = {}
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.Mortar then live[entry.unit] = true end
	end
	local mortars = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.Mortar
		and (t.unlock == nil or elapsed >= t.unlock)
		and UnitReady(t)
		and not live[t.unit] then
			table.insert(mortars, t)
		end
	end
	if #mortars == 0 then return nil end
	return GetRandomItem(mortars, function(t) return t.priority end)
end

-- Live tank destroyers we have fielded (the ATTank keep-alive cap).
function LiveAtTankCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.ATTank then n = n + 1 end
	end
	return n
end

-- A tank destroyer from the current faction roster, drawn by priority, or nil. Mirrors
-- GetArtyUnit/GetMortarUnit: filters out subtypes not yet unlocked and any subtype already
-- fielded live, so with AtTankCap > 1 the extra slot goes toward variety instead of a
-- duplicate.
function GetAtTankUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local elapsed = Elapsed()
	local live = {}
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.ATTank then live[entry.unit] = true end
	end
	local attanks = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.ATTank
		and (t.unlock == nil or elapsed >= t.unlock)
		and (t.retire == nil or elapsed <  t.retire)   -- obsolete-chassis fade-out (see bot.data.lua)
		and UnitReady(t)
		and not live[t.unit] then
			table.insert(attanks, t)
		end
	end
	if #attanks == 0 then return nil end
	return GetRandomItem(attanks, function(t) return t.priority end)
end

-- Live snipers we have fielded (the sniper keep-alive cap).
function LiveSniperCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.Sniper then n = n + 1 end
	end
	return n
end

-- A sniper from the current faction roster, drawn by priority, or nil. Mirrors
-- GetArtyUnit/GetMortarUnit/GetAtTankUnit: filters out subtypes not yet unlocked and any
-- subtype already fielded live, so with SniperCap > 1 the extra slot goes toward variety
-- instead of a duplicate.
function GetSniperUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local elapsed = Elapsed()
	local live = {}
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.Sniper then live[entry.unit] = true end
	end
	local snipers = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.Sniper
		and (t.unlock == nil or elapsed >= t.unlock)
		and UnitReady(t)
		and not live[t.unit] then
			table.insert(snipers, t)
		end
	end
	if #snipers == 0 then return nil end
	return GetRandomItem(snipers, function(t) return t.priority end)
end

-- Dev-time self-check: a faction's artillery/mortar/attank/sniper floor must never exceed
-- that category's cap (ArtyCap/MortarCap/AtTankCap/SniperCap) -- a floor above the cap could
-- never be satisfied and would spin TryCappedTrickle's floor-bypass forever. Not wired into
-- OnGameStart (a shipped data mistake should not crash the mod at match start); run from the
-- test suite instead, same as
-- tools/check_unit_roster.py's roster-correctness checks. Pure. Returns a list of violation
-- strings; empty means every faction's data is consistent. FactionBias[army] is keyed by
-- phase name first ({early={cat=N,...}, mid={...}, late={...}}); every phase's every
-- category is checked.
function ValidateFactionBias()
	local violations = {}
	local caps = { artillery = ArtyCap, mortar = MortarCap, attank = AtTankCap, mg = DefenderCap, sniper = SniperCap }
	for army, bias in pairs(FactionBias or {}) do
		for phaseName, phaseBias in pairs(bias) do
			for cat, floor in pairs(phaseBias) do
				local cap = caps[cat]
				if cap and floor > cap then
					table.insert(violations, army .. "." .. phaseName .. "." .. cat .. ": floor "
						.. tostring(floor) .. " exceeds cap " .. tostring(cap))
				end
			end
		end
	end
	return violations
end

-- An airborne (paradrop) unit from the current faction roster, drawn by priority, or nil.
function GetAirborneUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local drops = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.Airborne and UnitReady(t) then table.insert(drops, t) end
	end
	if #drops == 0 then return nil end
	return GetRandomItem(drops, function(t) return t.priority end)
end

-- Live airborne squads we have fielded (the deep-strike cap).
function LiveAirborneCount()
	local n = 0
	for squadId in pairs(Context.AirborneSquads) do n = n + 1 end
	return n
end

-- An officer unit from the current faction roster (parked at spawn for the cap), or nil.
-- None in Conquest: the formations have no officer, see "STAND-INS IN CONQUEST".
function GetOfficerUnit()
	if Context.StandIns then return nil end
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	for i, t in pairs(roster) do
		if t.class == UnitClass.Officer and UnitReady(t) then return t end
	end
	return nil
end

-- Live officers we have fielded (the officer cap).
function OfficerOnField()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.Officer then n = n + 1 end
	end
	return n
end

-- An AT-rifle team from the current faction roster (name contains "at_rifle"), or nil.
function GetAtRifleUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	for i, t in pairs(roster) do
		if t.class == UnitClass.ATInfantry and string.find(string.lower(t.unit), "at_rifle", 1, true) and UnitReady(t) then
			return t
		end
	end
	return nil
end

-- Live AT-rifle teams we have fielded.
function AtRifleOnField()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.ATInfantry and string.find(string.lower(entry.unit), "at_rifle", 1, true) then
			n = n + 1
		end
	end
	return n
end

-- An assault=true ArtilleryTank (close-support gun-howitzer: stuh42, brummbar, ...) from the
-- current faction roster, unlocked and drawn by priority, or nil. Mirrors GetArtyUnit's
-- unlock filtering, but pulls from the disjoint assault=true set instead of the backline set.
function GetAssaultGunUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local elapsed = Elapsed()
	local cands = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.ArtilleryTank and t.assault and UnitReady(t)
		and (t.unlock == nil or elapsed >= t.unlock) then
			table.insert(cands, t)
		end
	end
	if #cands == 0 then return nil end
	return GetRandomItem(cands, function(t) return t.priority end)
end

-- Live assault guns we have fielded (the assault-gun cap).
function LiveAssaultGunCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.ArtilleryTank and entry.assault then n = n + 1 end
	end
	return n
end

-- A support=true Vehicle from the current faction roster, unlocked and drawn by priority, or
-- nil. Mirrors GetArtyUnit's unlock filtering (see that comment): the dedicated keep-alive
-- trickle calls this directly instead of going through GetUnitToSpawn's pool, so it must apply
-- the same unlockOk check itself.
function GetSupportVehicleUnit()
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local elapsed = Elapsed()
	local cands = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.Vehicle and t.support and UnitReady(t)
		and (t.unlock == nil or elapsed >= t.unlock) then
			table.insert(cands, t)
		end
	end
	if #cands == 0 then return nil end
	return GetRandomItem(cands, function(t) return t.priority end)
end

-- Live support vehicles we have fielded (the support-vehicle cap).
function LiveSupportVehicleCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.Vehicle and entry.support then n = n + 1 end
	end
	return n
end

-- The engine confirms a Spawn() call asynchronously via OnGameSpawn, typically a quant or
-- more later -- not within the same quant it was issued. Gating on "one claimed slot per
-- quant" alone (the old approach) only prevented two Commands:Spawn calls landing in the
-- SAME quant; it did nothing to stop this quant's spawn from being issued before the LAST
-- quant's spawn had actually been confirmed. With two unconfirmed spawns in flight, if the
-- engine's OnGameSpawn events for them fire out of order, a simple FIFO pops the WRONG
-- descriptor (e.g. a tank spawn's descriptor consuming a capper's confirmation). That left
-- the real spawn with no group/role assignment -- it never gets ordered anywhere and sits at
-- base -- and, worse, tagged the OTHER squad with the wrong class, corrupting tier-ratio
-- accounting (GetFieldCounts/DecideTier) for as long as that squad stays alive.
-- Fix: allow only ONE unconfirmed spawn at a time. SpawnSlotFree blocks every trickle until
-- OnGameSpawn clears Context.PendingSpawn, so whichever squad confirms next is unambiguous.
-- PendingSpawnTimeoutQuants is a safety net in case the engine drops a confirmation outright
-- (rare) -- without it, one lost event would permanently wedge all future spawning.
function SpawnSlotFree()
	if Context.PendingSpawn ~= nil then
		if Context.MatchQuants - Context.PendingSpawnQuant > PendingSpawnTimeoutQuants then
			local lost = Context.PendingSpawn
			print("[AISPAWN] SPAWN_LOST try=" .. tostring(lost.info and lost.info.unit))
			-- A non-aux group fill's g.pending was incremented when this was claimed (see
			-- AttemptSpawn), expecting OnGameSpawn to decrement it back on confirm. Since that
			-- confirm is now never coming, undo it here immediately instead of leaving the
			-- group to discover the leak on its own via PruneGroups' separate 3s staleSince
			-- timer -- that redundant second timeout meant a group could sit unable to accept
			-- new fills for several extra seconds after a lost confirmation was already known.
			if lost.kind == "group" and not lost.aux and lost.slot then
				local g = Context.Groups[lost.slot]
				if g then g.pending = math.max(0, (g.pending or 0) - 1) end
			end
			Context.PendingSpawn = nil
			-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic":
			-- the unit steps to its next card, and what this purchase had used up of the wave and of the unit mix is given
			-- back (before, an empty purchase counted as a delivered unit).
			if lost.info and lost.card then CardLost(lost.info, lost.card) end
			local before = lost.before
			if before then
				Context.RatioCount, Context.AuxOwed = before.ratio, before.aux
				if before.lead and before.group then before.group.armorLead = before.lead end
			end
			if lost.wave and lost.wave == Context.LastWaveTime then Context.WaveRemaining = Context.WaveRemaining + 1 end
			Context.LastLost = lost
			-- A dear gun without a card in this preset: save for another one at once (SaveForGun).
			-- And no pause for a gun that never came.
			if lost.info and lost.info.gun then Context.LastGunBought = nil end
			if lost.info and lost.info.dear and lost.info.gun then
				Context.BigGunNext = Elapsed()
				Context.BigGuns[lost.info.unit] = math.max(0, (Context.BigGuns[lost.info.unit] or 0) - 1)
			end
		else
			return false
		end
	end
	return true
end

function ClaimSpawnSlot(descriptor)
	print("[AISPAWN] CLAIM mq=" .. tostring(Context.MatchQuants)
		.. " kind=" .. tostring(descriptor.kind)
		.. " unit=" .. tostring(descriptor.info and descriptor.info.unit)
		.. " slot=" .. tostring(descriptor.slot)
		.. " aux=" .. tostring(descriptor.aux) .. PidTag())
	descriptor.card = Context.AskedCard
	Context.LastLost = nil
	Context.PendingSpawn = descriptor
	Context.PendingSpawnQuant = Context.MatchQuants
end

function LiveCapperCount()
	local n = 0
	for _ in pairs(Context.Cappers) do n = n + 1 end
	return n
end

-- Five-tier classification. Aux (AT, MG, sniper, officer, AA, artillery, flamer)
-- returns nil and never counts toward the ratio.
function TierOf(t)
	-- Support half-tracks (scout/utility variants tagged support=true in bot.data.lua) ride
	-- along as aux, same as MG/AT/officer -- they must never crowd out real light tanks in
	-- the "light" ratio slot.
	if t.support then return nil end
	-- mech=true (mounted/panzergrenadier-style Infantry, e.g. pzgren_mech(ger_ss)) is still
	-- infantry, not armor -- it must NOT share the "light" bucket with actual light tanks/
	-- vehicles. It used to: once a mech squad filled the field's light-tier count, DecideTier's
	-- deficit calculation saw "light" as satisfied and stopped picking that tier at all, so real
	-- light armor (pz2l, sdkfz222, np_sdkfz250_1, ...) went unpicked for the first 10+ minutes of
	-- a match even though it was unlocked and affordable the whole time. Falls through to the
	-- same rifle/smg classification as any other non-mech infantry.
	if t.class == UnitClass.Infantry and not t.flame then
		if t.inf == "smg" then return "smg"
		else return "rifle" end
	elseif t.class == UnitClass.HeavyTank then
		return "heavy"
	elseif t.class == UnitClass.Tank then
		if t.weight == "heavy" or t.weight == "sheavy" then return "heavy"
		elseif t.weight == "medium" then return "medium"
		else return "light" end
	elseif t.class == UnitClass.Vehicle then
		return "light"
	else
		return nil
	end
end

function GetFieldCounts()
	local c = { heavy = 0, medium = 0, light = 0, rifle = 0, smg = 0, aux = 0, total = 0 }
	for squadId, entry in pairs(Context.FieldUnits) do
		if not Context.Cappers[squadId] then
			c.total = c.total + 1
			local tier = TierOf(entry)
			if tier then c[tier] = c[tier] + 1 else c.aux = c.aux + 1 end
		end
	end
	return c
end

-- Combat member count: aux (AT/MG/sniper/etc.) ride along with a group but do NOT fill
-- its 5/3 cap, so only non-aux (ratio) members count toward "is the group full". Aux
-- members are tracked in group.auxMembers and excluded here.
function GroupMemberCount(group)
	local n = 0
	local aux = group.auxMembers
	for sq in pairs(group.members) do
		if not (aux and aux[sq]) then n = n + 1 end
	end
	return n
end

function GroupEliteCount(group)
	local n = 0
	for squadId in pairs(group.members) do
		local e = Context.FieldUnits[squadId]
		if e and e.elite then n = n + 1 end
	end
	return n
end

-- Tag for per-bot attribution in shared game.log (multiple AI bots print to one file).
function PidTag() return " pid=" .. tostring(BotApi.Instance.playerId) end

-- Sum of live group sizes: the standing-army size the ratio targets are scaled to.
function TotalGroupCapacity()
	local n = 0
	for i = 1, MaxGroups do
		local g = Context.Groups[i]
		if g then n = n + g.size end
	end
	return n
end

-- How many armor units the standing army should hold for this phase, scaled from
-- the phase's armor share to the total group capacity.
function ArmorTargetCount(phase)
	local armorTotal = (phase.targets.heavy or 0) + (phase.targets.medium or 0)
	local cap = TotalGroupCapacity()
	if cap == 0 then return 0 end
	return math.floor(armorTotal / CycleSize(phase) * cap + 0.5)
end

-- Distribute the phase's armor quota (heavy + medium target weights) across the live
-- groups by the largest-remainder method on group size, writing g.armorLead. Each
-- prong receives armor support rather than the main group taking all of it.
function ApportionArmor(phase)
	local armorTotal = (phase.targets.heavy or 0) + (phase.targets.medium or 0)
	local groups, cap = {}, 0
	for i = 1, MaxGroups do
		local g = Context.Groups[i]
		if g then groups[#groups + 1] = g; cap = cap + g.size end
	end
	if cap == 0 then return end
	local fracs, assigned = {}, 0
	for idx = 1, #groups do
		local exact = armorTotal * groups[idx].size / cap
		local f = math.floor(exact)
		groups[idx].armorLead = f
		fracs[idx] = exact - f
		assigned = assigned + f
	end
	local remainder = armorTotal - assigned
	while remainder > 0 do
		local bestIdx, bestFrac = nil, -1
		for idx = 1, #groups do
			if fracs[idx] > bestFrac then bestFrac = fracs[idx]; bestIdx = idx end
		end
		groups[bestIdx].armorLead = groups[bestIdx].armorLead + 1
		fracs[bestIdx] = -1
		remainder = remainder - 1
	end
end

-- Create groups: the 1st whenever none exist; the 2nd only once the 1st is full.
function ManageGroups(flags)
	local phase = CurrentPhase(Elapsed())
	if not Context.Groups[1] then
		local t = PickGroupTarget(flags, nil)
		Context.Groups[1] = { members = {}, auxMembers = {}, size = phase.mainGroup or MainGroupSize, target = t, pending = 0,
			phase = phase.name, targetSince = Elapsed() }
		print("[AISPAWN] GROUP_NEW id=1 target=" .. tostring(t) .. PidTag())
	elseif MaxGroups >= 2 and not Context.Groups[2]
	   and GroupMemberCount(Context.Groups[1]) >= Context.Groups[1].size then
		local t = PickSubTarget(flags, Context.Groups[1].target)
		Context.Groups[2] = { members = {}, auxMembers = {}, size = phase.subGroup or SubGroupSize, target = t, pending = 0,
			phase = phase.name }
		print("[AISPAWN] GROUP_NEW id=2 target=" .. tostring(t) .. PidTag())
	end
end

-- Re-issue the capture order to every live member of a group immediately, so a
-- target change takes effect without waiting for the OrderRotationPeriod timer.
function ReorderGroup(flags, gi)
	local g = Context.Groups[gi]
	if not g then return end
	for squad in pairs(g.members) do
		if BotApi.Scene:IsSquadExists(squad) then
			CaptureFlag(squad, flags)
		end
	end
end

-- The sub group's flag: the attackable objective nearest the main group's target
-- (by flag coords), excluding the main target. Falls back to the main target when
-- no other objective exists, so the sub never idles. nil when there is no main.
function PickSubTarget(flags, mainTarget)
	if not mainTarget then return nil end
	local mainLabel = Context.FlagLabel[mainTarget]
	local best, bestKey
	for _, flag in pairs(flags.list) do
		local name = flag.name
		if name ~= mainTarget and FlagTier(flags, name) ~= nil then
			local label = Context.FlagLabel[name]
			local key = 1e18
			if mainLabel and mainLabel.x and label and label.x then
				local dx, dy = label.x - mainLabel.x, label.y - mainLabel.y
				key = dx * dx + dy * dy
			end
			if not best or key < bestKey or (key == bestKey and FlagBefore(name, best)) then
				best, bestKey = name, key
			end
		end
	end
	return best or mainTarget
end

-- Refresh each group's target: if nil or the flag is gone, re-pick de-conflicted from the other.
function UpdateGroupTargets(flags)
	local g1 = Context.Groups[1]
	local g2 = Context.Groups[2]
	if g1 then
		local other = g2 and g2.target
		local newT, stuck
		if not g1.target or not FlagAttackable(flags, g1.target) then
			newT = PickGroupTarget(flags, other)
		else
			local cand = PickGroupTarget(flags, other)
			local ct = cand and FlagTier(flags, cand)
			local gt = FlagTier(flags, g1.target)
			if ct and gt and ct < gt then
				newT = cand
			elseif Elapsed() - (g1.targetSince or Elapsed()) > GroupTargetStuckSec then
				-- Still attackable and no better tier, but the group hasn't taken it within
				-- GroupTargetStuckSec: force a re-pick excluding both the stuck flag and the
				-- sub group's target, so escaping a stuck flag can't just hand group 1 group 2's
				-- own objective (the plain `other` exclude above is not in scope here).
				newT = PickGroupTarget(flags, g1.target, other)
				stuck = true
			end
		end
		if newT and newT ~= g1.target then
			print("[AISPAWN] GROUP_TARGET id=1 target=" .. tostring(newT)
				.. " reason=" .. (stuck and "stuck" or (Context.LostStamp[newT] and "recapture" or "priority"))
				.. " tier=" .. tostring(Context.LastPickTier) .. PidTag())
			g1.target = newT
			g1.targetSince = Elapsed()
			ReorderGroup(flags, 1)
		end
	end
	if g2 then
		local mainT = g1 and g1.target
		local newT = PickSubTarget(flags, mainT)
		if newT and newT ~= g2.target then
			print("[AISPAWN] GROUP_TARGET id=2 target=" .. tostring(newT)
				.. " reason=sub" .. PidTag())
			g2.target = newT
			ReorderGroup(flags, 2)
		end
	end
end

-- The first group not yet at size, or nil if all full. Counts pending (queued, not yet landed
-- via OnGameSpawn) fills alongside live members -- a wave drives multiple AttemptSpawn calls
-- across the quants before any of them resolve, so checking live members alone kept re-selecting
-- the same under-cap group on every one of those calls and let it massively overshoot g.size
-- (observed ballooning a 3-member sub group to 6-8 members in one wave) while a co-existing
-- group sat starved of that wave's budget. AttemptSpawn's own GROUP_FILL log line already
-- computes size this way (GroupMemberCount(g) + (g.pending or 0)) for display; this just applies
-- the same accounting to the fill decision itself.
function GroupToFill()
	for i = 1, MaxGroups do
		local g = Context.Groups[i]
		if g and GroupMemberCount(g) + (g.pending or 0) < g.size then return i end
	end
	return nil
end

-- Drop a group only when it has no live members AND no pending (queued) members, so a
-- freshly-filled group is never reaped before its deferred OnGameSpawn lands. Stable slots:
-- no reindexing, so SquadGroup indices and queued slot refs stay valid.
--
-- A group that has never been seeded (its very first fill attempt failed, typically on
-- affordability -- e.g. match-start income too low for any roster unit) is NOT reaped here:
-- it used to be, which deleted the group in the SAME quant its first AttemptSpawn failed,
-- so GroupToFill() saw no group needing a fill on the next WaveCooldown tick (7 quants,
-- under a second) and the wave ended immediately via the "nothing to fill" WAVE_END path.
-- The main group then sat empty until the NEXT wave interval (WaveIntervalSec, ~90s) created
-- a fresh one -- one unlucky first roll cost the bot most of a minute of real spawning,
-- visible as nothing but the capper trickle firing while combat units never appear. Leaving
-- an unseeded group in place lets GroupToFill() keep offering it every WaveCooldown tick
-- instead.
function PruneGroups()
	for i = 1, MaxGroups do
		local g = Context.Groups[i]
		if g and next(g.members) == nil then  -- raw emptiness: keep alive while ANY member (incl aux) lives
			if (g.pending or 0) == 0 then
				if g.seeded then
					print("[AISPAWN] GROUP_END id=" .. i .. PidTag())
					Context.Groups[i] = nil
				end
			else
				-- pending should clear within ~1 quant once OnGameSpawn lands. If it lingers,
				-- a Spawn/OnGameSpawn pairing was lost at the engine level; age the slot out so
				-- it cannot orphan (and desync the queue) for the rest of the match.
				g.staleSince = g.staleSince or Elapsed()
				if Elapsed() - g.staleSince > 3 then
					print("[AISPAWN] GROUP_END id=" .. i .. " reason=stale_pending"
						.. " pending=" .. tostring(g.pending) .. " target=" .. tostring(g.target)
						.. " staleFor=" .. tostring(Elapsed() - g.staleSince) .. PidTag())
					Context.Groups[i] = nil
				end
			end
		elseif g then
			g.staleSince = nil
		end
	end
end
-- Backward-compat alias: tests check this name; the old reindexing logic is gone.
CompactGroups = PruneGroups

function LiveSquadCount()
	local n = 0
	for _ in pairs(BotApi.Scene.Squads) do n = n + 1 end
	return n
end

-- Count this bot's own live squads (units we spawned and still track). This is the memory
-- footprint we can actually bound; LiveSquadCount() counts the whole scene and must not be
-- used for the cap. Aux units (TierOf == nil: MG, AT, sniper, officer, etc.) count as 0.5
-- since they have their own small caps and cost less headroom.
function OwnedSquadCount()
	local n = 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if TierOf(entry) == nil then n = n + 0.5 else n = n + 1 end
	end
	return n
end

function IsLosing(flags)
	return FlagDeficit(flags) > 0
end

-- How many more flags the enemy holds than we do (negative = we are ahead).
function FlagDeficit(flags)
	return flags.enemyHeld - flags.held
end

-- Live artillery cap right now. Artillery is MP-heavy rear support: drop it to 0 while badly
-- losing (FlagDeficit >= BadlyLosingDeficit) so MP goes to the front line that retakes flags,
-- and to 0 while the armor-bank window is active (banking must not bleed MP into the rear).
-- Otherwise the baseline ArtyCap. The trickle's `live >= cap` check hard-gates on this, so a
-- FactionBias artillery floor cannot bypass a 0 cap.
function ArtyCapNow(flags)
	if Elapsed() < (Context.ArmorBankUntil or 0) then return 0 end
	if FlagDeficit(flags) >= BadlyLosingDeficit then return 0 end
	return ArtyCap
end

-- Share of all flags currently held by the enemy, in [0,1]. 0 when there are no flags.
function EnemyFlagPct(flags)
	if flags.total == 0 then return 0 end
	return flags.enemyHeld / flags.total
end

-- Wave budget multiplier that scales with how badly we are losing on flags.
-- Even (or ahead) -> 1.0; each flag behind adds 0.25, capped so it cannot run away.
function LosingBudgetMult(flags)
	local deficit = FlagDeficit(flags)
	if deficit <= 0 then return 1.0 end
	return math.min(1.0 + 0.25 * deficit, 2.5)
end

-- (our share - enemy share) of all flags, in [-1,1] naturally (0 with no flags; positive =
-- we're ahead, negative = we're behind). Clamped to [-1.5,1.5] as a safety margin -- the
-- natural range cannot exceed +-1, but WaveIntervalNow's formula is defined over the wider
-- clamp band so a transient counting edge case (e.g. a flag briefly counted in both/neither
-- bucket) cannot silently exceed the intended +-150% swing.
function FlagWinPct(flags)
	if flags.total == 0 then return 0 end
	local pct = (flags.held - flags.enemyHeld) / flags.total
	return math.max(-1.5, math.min(1.5, pct))
end

-- Current global interval multiplier: 1.0 normally, HeavyFailSlowdownMult (2.0, a -100% rate
-- change) while the late-phase heavy-fail slowdown window (Context.SpawnSlowdownUntil, see
-- HeavyFailStreakLimit) is active. Every interval-gated spawn cadence in this file multiplies
-- its base interval by this so the whole spawn economy slows down together, not just heavies.
function IntervalMult()
	if Elapsed() < (Context.SpawnSlowdownUntil or 0) then return HeavyFailSlowdownMult end
	return 1.0
end

-- Wave cadence: base gap scales up by the phase's waveMult (later phases wait longer so MP
-- banks for pricier units), then symmetrically adjusted by FlagWinPct -- winning slows the
-- cadence down (longer gap, bank MP for a stronger follow-up) and losing speeds it up
-- (shorter gap, keep pressure on), swinging the base gap by up to +-150% -- and finally by
-- IntervalMult (heavy-fail slowdown). Floored at MinWaveIntervalSec so a bad enough deficit
-- still can't spawn waves faster than that.
function WaveIntervalNow(flags)
	local phase = CurrentPhase(Elapsed())
	local base = WaveIntervalSec * (phase.waveMult or 1.0)
	local winPct = FlagWinPct(flags)
	return math.max(MinWaveIntervalSec, math.floor(base * (1.0 + winPct) * IntervalMult()))
end

-- Live-squad ceiling for the current phase (grows +2 per phase). Falls back to the
-- MaxLiveSquads base if a phase omits squadCap.
function CurrentSquadCap()
	local phase = CurrentPhase(Elapsed())
	return phase.squadCap or MaxLiveSquads
end

-- A1 filter: which aux units may spawn right now. ATTank is not in this pool (own dedicated
-- trickle, see TryCappedTrickle/collectAux exclusion) -- its enemyHasTanks gate lives at the
-- ATTANK call site instead.
function AuxEligible(flags, t, enemyHasTanks)
	local c = t.class
	if c == UnitClass.ATInfantry then
		return enemyHasTanks            -- AT only matters against enemy armor
	elseif c == UnitClass.MG then
		return not IsLosing(flags)           -- MG holds ground; skip when retaking flags
	else
		return true                     -- sniper, officer, flamer, vehicle, AA, SPG
	end
end

-- Build a faction-resolved phase array from the global Phases template: apply this
-- faction's mid/late boundaries and (Japan) its late targets, keeping the shared
-- budget/waveMult/squadCap. Returns the global Phases table unchanged when the faction
-- has no entry. Pure: depends only on its argument and the module-level Phases/FactionPhases.
function ResolvePhases(army)
	local fp = FactionPhases and FactionPhases[army]
	if not fp then return Phases end
	return {
		{ name = "early", upto = fp.mid, targets = Phases[1].targets,
		  budget = Phases[1].budget, waveMult = Phases[1].waveMult, squadCap = Phases[1].squadCap,
		  mainGroup = Phases[1].mainGroup, subGroup = Phases[1].subGroup },
		{ name = "mid", upto = fp.late, targets = Phases[2].targets,
		  budget = Phases[2].budget, waveMult = Phases[2].waveMult, squadCap = Phases[2].squadCap,
		  mainGroup = Phases[2].mainGroup, subGroup = Phases[2].subGroup },
		{ name = "late", upto = 1000000000, targets = fp.lateTargets or Phases[3].targets,
		  budget = Phases[3].budget, waveMult = Phases[3].waveMult, squadCap = Phases[3].squadCap,
		  mainGroup = Phases[3].mainGroup, subGroup = Phases[3].subGroup },
	}
end

-- Pick the active phase for an elapsed time in seconds.
function CurrentPhase(elapsedSec)
	local phases = Context.Phases or Phases
	for i = 1, #phases do
		if elapsedSec < phases[i].upto then return phases[i] end
	end
	return phases[#phases]
end

-- Resolves a FactionBias[army] entry to a floor number for the given category and phase
-- name. FactionBias[army] is keyed by phase name first ({early={cat=N,...}, mid={...},
-- late={...}}), so a faction can bias a different category per phase (not just a different
-- magnitude of the same category) -- e.g. a mechanized-infantry doctrine that gains an
-- armor floor only once it reaches its late-war phase. Missing phase or missing category
-- both default to 0. Pure.
function BiasFloor(bias, cat, phaseName)
	if not bias then return 0 end
	local phaseBias = bias[phaseName]
	if not phaseBias then return 0 end
	return phaseBias[cat] or 0
end

-- Choose the tier whose share is furthest below its target, among phase-allowed tiers
-- that actually have a spawnable candidate. enemyHasTanks adds a small armor lean.
-- losing bumps the smg weight to 2. `bias` (optional, a FactionBias[army]-shaped table) is
-- checked FIRST, restricted to tierEligible: a tier whose live count is below its floor wins
-- immediately, skipping the weight/deficit math (and the enemyHasTanks/losing adjustments)
-- below. Floor values may vary by phase (see BiasFloor). The tierEligible restriction is
-- load-bearing: it keeps the floor from ever forcing a tier that hasn't unlocked yet for
-- this phase/faction, which would otherwise starve every other tier for the rest of the
-- phase (same failure shape as the pre-fix PruneGroups group-starvation bug from the
-- spawn-reliability work). Pure: all inputs passed in, no BotApi/Context reads.
function DecideTier(phase, field, enemyHasTanks, tierEligible, losing, bias)
	if bias then
		local order = { "heavy", "medium", "light", "rifle", "smg" }
		for i = 1, #order do
			local tier = order[i]
			if tierEligible[tier] and (field[tier] or 0) < BiasFloor(bias, tier, phase.name) then
				return tier
			end
		end
	end

	local targets = phase.targets
	local totalT = 0
	for tier, w in pairs(targets) do
		totalT = totalT + ((losing and tier == "smg") and 2 or w)
	end
	local totalF = 0
	for tier in pairs(targets) do totalF = totalF + (field[tier] or 0) end

	local best, bestDeficit = nil, -1e9
	for tier, w in pairs(targets) do
		local ew = (losing and tier == "smg") and 2 or w
		local targetShare = ew / totalT
		local actualShare = (totalF > 0) and ((field[tier] or 0) / totalF) or 0
		local deficit = targetShare - actualShare
		if enemyHasTanks and (tier == "medium" or tier == "heavy") then
			deficit = deficit + 0.15
		end
		if (tierEligible[tier]) and deficit > bestDeficit then
			best, bestDeficit = tier, deficit
		end
	end
	return best or "rifle"
end

-- Number of ratio units in one full composition cycle for a phase (sum of target weights).
function CycleSize(phase)
	local n = 0
	for _, w in pairs(phase.targets) do n = n + w end
	return n
end

function GetNextUnitToSpawn(flags, purchase)
	for attempt = 1, #Purchases do
		local units = purchase:current()
		if units then
			local unit = GetUnitToSpawn(flags, units[BotApi.Instance.army])
			if unit then
				purchase:moveNext()
				if unit.class == UnitClass.Airborne then Context.SpawnFlags.isAirborne = true end
				if unit.class == UnitClass.Rare     then Context.SpawnFlags.isRare = true end
				return unit
			end
		end
		purchase:advanceGroup()
	end
	return nil
end

function GetUnitToSpawn(flags, units)
	if not units then return nil end

	local teamSize = BotApi.Instance.teamSize
	local income = BotApi.Commands:Income(BotApi.Instance.playerId)
	local enemyHasTanks = EnemyTanks()
	local elapsed = Elapsed()
	local phase = CurrentPhase(elapsed)

	-- Resolve fill group for per-group field counts and elite cap.
	local g = Context.FillGroup and Context.Groups[Context.FillGroup]

	-- Build the eligible pool: affordable, unlocked, and within the phase composition targets.
	local pool = {}
	for i, unit in pairs(units) do
		local affordable = teamSize >= (unit.min_team or 0)
			and IncomeAllows(unit, income)
		local unlockOk = (unit.unlock == nil) or (elapsed >= unit.unlock)
		local retireOk = (unit.retire == nil) or (elapsed < unit.retire)
		local ready = UnitReady(unit) -- has a card in this preset and was not refused in the last seconds
		local tier = TierOf(unit)
		local phaseOk = (unit.phase == nil) or (unit.phase == phase.name) -- per-unit phase lock
		-- Elite infantry only spawns in early. From mid on, tanks dominate the field and
		-- elite inf just feeds them, so ban elite outside early. In early, still cap at 1/group.
		local elitePhaseOk = (not unit.elite) or (phase.name == "early")
		local eliteCapOk = not (g and unit.elite and GroupEliteCount(g) >= 1)
		local eliteOk = elitePhaseOk and eliteCapOk
		-- Officers have their own trickle too. The last resort below (a tier without a candidate) takes anything in this pool,
		-- so a wave of the first minutes could buy an officer, send him to the front and leave a second one to the trickle.
		if affordable and unlockOk and retireOk and ready and phaseOk and eliteOk
		and unit.class ~= UnitClass.Officer
		and unit.class ~= UnitClass.Cannon then -- towed guns: own trickles, see "TOWED GUNS"
			table.insert(pool, unit)
		end
	end
	if #pool == 0 then return nil end

	-- Army-wide composition: the tier ratio is enforced across the whole force, not
	-- per group, so splitting the force into prongs does not skew the ratio.
	local field = GetFieldCounts()
	local function collectAux()
		local out = {}
		for i, t in pairs(pool) do
			if TierOf(t) == nil and AuxEligible(flags, t, enemyHasTanks) then
				if t.class ~= UnitClass.Airborne         -- airborne ONLY via the deep-strike trickle (late + losing gate)
				and not (t.class == UnitClass.Rare and Context.SpawnFlags.isRare)
				and t.class ~= UnitClass.Howitzrer
				and t.class ~= UnitClass.ArtilleryTank   -- SPGs disabled (poor bot AI use)
				and t.class ~= UnitClass.Officer         -- officers are parked by their own trickle
				and t.class ~= UnitClass.Mortar          -- mortars: own dedicated trickle (see TryCappedTrickle)
			and t.class ~= UnitClass.ATTank          -- tank destroyers: own dedicated trickle (see TryCappedTrickle)
			and t.class ~= UnitClass.Sniper          -- snipers: own dedicated trickle (see TryCappedTrickle)
				and not (t.class == UnitClass.Vehicle and t.support) then -- support vehicles: own keep-alive trickle
					table.insert(out, t)
				end
			end
		end
		return out
	end
	-- Which tiers have a candidate in the pool right now?
	local tierEligible, byTier = {}, { heavy = {}, medium = {}, light = {}, rifle = {}, smg = {} }
	for i, t in pairs(pool) do
		local tier = TierOf(t)
		if tier then
			tierEligible[tier] = true
			table.insert(byTier[tier], t)
		end
	end

	-- Shared weighting: lean toward the strongest / most relevant pick within a tier.
	local function weightOf(t)
		local mul = 1.0
		if enemyHasTanks then
			if t.class == UnitClass.HeavyTank then mul = mul * 1.5
			elseif t.class == UnitClass.ATInfantry then mul = mul * 1.5 end
		end
		-- From mid phase on, tanks dominate the field and infantry mostly rides escort --
		-- lean the rifle/smg pick toward mech=true (mounted) squads over foot infantry.
		if t.mech and phase.name ~= "early" then mul = mul * 1.8 end
		mul = mul * GunRatingMul(t.unit)
		return t.priority * mul
	end

	-- Armor-bank window: an affordable armor unit just failed to spawn (MP balance drained).
	-- Refuse to downgrade to a cheaper tier -- spawn armor if any is affordable now, else
	-- spawn nothing so MP accumulates for it. Wave + backfill both route through here, so
	-- both stop; the capper/defender/attank trickles use their own pickers and keep running,
	-- and the flag-capturing cappers keep lifting income while the balance recovers.
	if elapsed < (Context.ArmorBankUntil or 0) then
		if #byTier.heavy > 0 then
			return GetRandomItem(byTier.heavy, weightOf)
		elseif #byTier.medium > 0 then
			return GetRandomItem(byTier.medium, weightOf)
		else
			return nil
		end
	end

	-- Per-group armor lead, gated by the army-wide armor deficit. Front-loading leads
	-- with armor at the wave start but stops once the army meets its armor target, so
	-- surviving tanks across waves no longer crowd out infantry refills.
	if g and (g.armorLead or 0) > 0 then
		if (field.heavy + field.medium) < ArmorTargetCount(phase) then
			local lead = nil
			if #byTier.heavy > 0 then lead = "heavy"
			elseif #byTier.medium > 0 then lead = "medium" end
			if lead then
				return GetRandomItem(byTier[lead], weightOf)
			else
				g.armorLead = 0 -- no armor available; resume normal selection
			end
		else
			g.armorLead = 0 -- armor already at target; resume normal selection
		end
	end

	-- If aux is owed for this cycle, inject one now (skips the four-tier deficit pick).
	if Context.AuxOwed > 0 then
		local aux = collectAux()
		if #aux > 0 then
			return GetRandomItem(aux, function(t) return t.priority end)
		end
	end

	local tier = DecideTier(phase, field, enemyHasTanks, tierEligible, FlagDeficit(flags) > 0,
		FactionBias[BotApi.Instance.army])
	local cands = byTier[tier]
	if not cands or #cands == 0 then cands = pool end
	return GetRandomItem(cands, weightOf)
end

function UpdateUnitToSpawn(flags, purchase)
	Context.SpawnInfo = GetNextUnitToSpawn(flags, purchase)
end

-- The sorted, comma-joined set of current flag names. The engine exposes no map id, so
-- this set is the map fingerprint used to look a precomputed sector table up.
function FlagFingerprint()
	local names = {}
	for _, flag in pairs(BotApi.Scene.Flags) do
		names[#names + 1] = flag.name
	end
	table.sort(names)
	return table.concat(names, ",")
end

-- Extract the loaded map's base name from game.log text. The engine writes
-- `Starting "multi/<X>:<variant>"` at match start; the LAST such line names the current
-- map. Returns the token between `multi/` and the first `:` or `"`, or nil. Pure (no io).
function ParseMapName(text)
	if not text then return nil end
	local found
	for line in text:gmatch("[^\r\n]+") do
		local tok = line:match('Starting "multi/([^:"]+)')
		if tok then found = tok end
	end
	return found
end

local TAIL_BYTES = 65536
local MAP_TAIL_WIN = [[\Documents\my games\men of war - assault squad 2\log\game.log]]
local MAP_TAIL_NIX = [[/Documents/my games/men of war - assault squad 2/log/game.log]]

-- Read the last 64KB of a file (the current match's Starting line sits near the end).
-- If that tail has no Starting line and the file is bigger than the tail, re-read in full.
-- Returns the text, or nil on any failure. pcall-wrapped.
function TailRead(path)
	local ok, res = pcall(function()
		local f = io.open(path, "r")
		if not f then return nil end
		local size = f:seek("end")
		local from = size - TAIL_BYTES
		if from < 0 then from = 0 end
		f:seek("set", from)
		local text = f:read("*a")
		f:close()
		if text and from > 0 and not text:find('Starting "multi/', 1, true) then
			local g = io.open(path, "r")
			if g then text = g:read("*a"); g:close() end
		end
		return text
	end)
	return ok and res or nil
end

-- ==========================================================================================
-- SEAT OF THE BOT
-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic".
-- The game tells a script its own player number and nothing about the other players. The numbers follow the lobby list,
-- in which the teams may be mixed (a, b, a, b) or in blocks (a, a, b, b), so the number alone does not say which place a
-- bot has in its team. But every bot prints a START_PROBE line with team and number to game.log. Each bot reads these
-- lines back and counts: seat 1, 2, ... of the bots of its team. It uses the seat for the assault guns (every second bot
-- has one) and for the lanes (PartitionFlags).
-- The log reaches the disk with a delay, so the bot prints a mark of its own first and reads until the mark is there.
-- Alert in game.log:  ALERT SEAT_UNKNOWN  the log could not be read in time. Then a draw decides about the assault gun
--                     (one in two) and the lanes follow the player number as before.
--
-- The same mark proves the map name. At the start of the match the name can come from another log: a second copy of the
-- game writes to its own folder, or the "Starting" line of this match is not on disk yet. So the name read at the start
-- is used for the time being, and CheckMap reads it again from the text that holds the mark.
-- Lines in game.log:  MAP_FIXED           the name of the start was wrong or left out; flags and lanes are set anew
--                     ALERT MAP_UNSURE    the mark did not show up in time. The flag data are dropped and the bot plays as on a
--                                         map without data: better none than the coordinates of another map.
-- ==========================================================================================
local SeatTimes = { 5, 15, 30, 60, 120, 200, 280, 340 } -- match seconds at which the log is read, until the seat is known

-- Seat and number of bots of `team`, from the text of game.log; nil when `mark` is not in it yet. Pure.
function SeatFromLog(text, team, playerId, mark)
	if not text or not text:find(mark, 1, true) then return nil end
	-- Only the lines of the running match count: start behind the last "Starting" line.
	local from, at = 1, 1
	while at do
		at = text:find('Starting "multi/', at, true)
		if at then
			from = at
			at = at + 1
		end
	end
	local seen, seat, count = {}, 1, 0
	for side, id in text:sub(from):gmatch("START_PROBE team=(%w+) enemyTeam=[^\r\n]- playerId=(%d+)") do
		id = tonumber(id)
		if side == team and not seen[id] then
			seen[id] = true
			count = count + 1
			if id < playerId then seat = seat + 1 end
		end
	end
	if not seen[playerId] then return nil end
	return seat, count
end

-- ==========================================================================================
-- STAND-INS IN CONQUEST
-- RobZ Realism 2026-12-31, owner: "Fix all but the disabled maps".
-- In Conquest a bot can buy only the cards of its formation. When it asks for another card, the game gives a squad of the
-- formation in its place (AS64: ConquestMatch.cpp, Match::standIn) and tells the script the number of the squad, not what
-- it is. So nothing that arrives there may be left without an order because of what was asked for:
--   officer               not asked for: no formation has one, and the squad that came stood at the spawn (GetOfficerUnit)
--   artillery on vehicles  holds one of our flags when none lies in the range of a howitzer (CaptureFlag)
--   slow towed gun        goes to a flag of ours, as behind a tractor; was: stayed at the spawn (OrderGun)
--   paratroops             take any flag when the enemy has no flag deep in his ground (CaptureFlag)
--   tractor with its gun  when no second squad comes, the first is taken for the gun, not for a tractor (LoneTractor)
-- All other kinds always had an order. The script learns that it plays Conquest from game.log, in the text that also proves
-- the map name (CheckMap). When the log cannot be read, it plays as in the other modes.
-- Line in game.log:   STAND_INS  this match is a Conquest battle
-- ==========================================================================================

-- True when the last match in the text of game.log is a Conquest battle: the game lists its players behind the "Starting"
-- line, before the bots start. Pure.
function ConquestFromLog(text)
	local from, at = 1, 1
	while at do
		at = text:find('Starting "multi/', at, true)
		if at then
			from = at
			at = at + 1
		end
	end
	return text:find("Conquest: players: ", from, true) ~= nil
end

-- Weights for GetFlagToCapture: only flags we hold.
local function HeldFlagPriority(flags, flag)
	return IsCapturedFlag(flags, flag) and 1 or 0
end

-- The card of a tractor with its gun was asked for and only one squad came: it is no tractor.
local function LoneTractor(flags)
	local squad, info = Context.PairTractor, Context.PairInfo
	if not Context.StandIns or not squad or Context.PairQuant == Context.MatchQuants then return end
	Context.PairInfo, Context.PairTractor = nil, nil
	Context.Tractors[squad] = nil
	if not BotApi.Scene:IsSquadExists(squad) then return end
	Context.FieldUnits[squad] = info
	OrderGun(flags, squad, info)
end

-- Sets flags, lanes and turns for map `name` (nil: a map without data).
function UseMap(name)
	Context.MapName = name
	LabelFlags()
	PartitionFlags()
	SetFlagTurns()
end

-- Only the entry of this map stays in memory (each bot holds its own copy of the table). Called when the name is settled.
function KeepMapEntry()
	if not Sectors then return end
	local name = Context.MapName
	if name and not Sectors[name] then name = string.lower(name) end
	Sectors = name and { [name] = Sectors[name] } or {}
end

-- Settles the map name from `text`, when the text holds the mark of this bot.
function CheckMap(text)
	if Context.MapSure or not text or not text:find(Context.SeatMark, 1, true) then return end
	Context.MapSure = true
	Context.StandIns = ConquestFromLog(text)
	if Context.StandIns then print("[AISPAWN] STAND_INS conquest" .. PidTag()) end
	local name = ParseMapName(text)
	if name ~= Context.MapName or Context.MapRefused then
		print("[AISPAWN] MAP_FIXED from=" .. tostring(Context.MapName) .. " to=" .. tostring(name) .. PidTag())
		UseMap(name)
	end
	KeepMapEntry()
end

function FindSeat()
	local inst = BotApi.Instance
	if (Context.Seat and Context.MapSure) or Context.SeatTry > #SeatTimes then return end
	-- A bot alone in its team has seat 1; it reads the log for the map name only.
	if (inst.teamSize or 1) <= 1 then Context.Seat, Context.SeatCount = 1, 1 end
	if not Context.SeatMark then
		Context.SeatMark = "SEAT_MARK pid=" .. tostring(inst.playerId) .. " time=" .. tostring(os.time()) .. ";"
		print("[AISPAWN] " .. Context.SeatMark)
	end
	if Elapsed() < SeatTimes[Context.SeatTry] then return end
	Context.SeatTry = Context.SeatTry + 1
	local seatWasKnown = Context.Seat ~= nil
	for _, path in ipairs(LogPaths()) do
		local text = TailRead(path)
		if not Context.Seat then
			local seat, count = SeatFromLog(text, inst.team, inst.playerId, Context.SeatMark)
			if seat then Context.Seat, Context.SeatCount = seat, count end
		end
		CheckMap(text)
		if Context.Seat and Context.MapSure then break end
	end
	if not Context.MapSure and Context.SeatTry > #SeatTimes then
		if Context.MapName then
			print("[AISPAWN] ALERT MAP_UNSURE dropped=" .. tostring(Context.MapName) .. PidTag())
			UseMap(nil)
		end
		KeepMapEntry()
	end
	if seatWasKnown then return end
	if Context.Seat then
		print("[AISPAWN] SEAT seat=" .. tostring(Context.Seat) .. " of=" .. tostring(Context.SeatCount) .. PidTag())
		Context.AssaultGunDesignated = AssaultGunDesignatedFor(inst.teamSize, Context.Seat)
		PartitionFlags()
		SetFlagTurns()
	elseif Context.SeatTry > #SeatTimes then
		Context.AssaultGunDesignated = math.random() < 0.5
		print("[AISPAWN] ALERT SEAT_UNKNOWN assaultgun=" .. tostring(Context.AssaultGunDesignated) .. PidTag())
	end
end

-- Resolve the loaded map name by reading game.log from env-derived candidate paths.
-- No hardcoded username; Proton is covered by USERPROFILE. First parse hit wins. nil if none.
function ReadMapName()
	for _, path in ipairs(LogPaths()) do
		local name = ParseMapName(TailRead(path))
		if name then return name end
	end
	return nil
end

-- The places where game.log may lie.
function LogPaths()
	if not (io and io.open and os and os.getenv) then return {} end
	local up = os.getenv("USERPROFILE")
	local home = os.getenv("HOME")
	local candidates = {}
	if up then
		candidates[#candidates + 1] = up .. MAP_TAIL_WIN
		candidates[#candidates + 1] = up .. [[\OneDrive]] .. MAP_TAIL_WIN
	end
	if home then candidates[#candidates + 1] = home .. MAP_TAIL_NIX end
	return candidates
end

-- Label every live flag OWN / CONTESTED / ENEMY plus a rank toward the enemy home,
-- from the precomputed Sectors table, oriented by this bot's team. Unknown maps fall
-- back to all-CONTESTED. Writes Context.FlagLabel and Context.FlagBases. Never errors.
-- RobZ Realism 2026-12-31: AS64's Conquest mode High Command says where the flags and the start points are, because its maps
-- are not in flag_sectors.lua and the sides change their ends. The same data as there, made from these places, with the flags
-- in a row from team a to team b: each one is the neighbour of the next, so the attackers take the nearest one first.
-- nil in every other game.
function SceneEntry()
	local flags, starts = {}, { a = {}, b = {} }
	for _, flag in pairs(BotApi.Scene.Flags) do
		if not flag.x then return nil end
		flags[#flags + 1] = { name = flag.name, x = flag.x, y = flag.y }
	end
	if #flags == 0 then return nil end
	local entry = { bases = {}, flags = {} }
	for _, start in pairs(BotApi.Scene.Starts or {}) do
		local list = starts[start.team]
		if list then
			list[#list + 1] = start
			entry.bases[start.team .. #list] = { x = start.x, y = start.y }
		end
	end
	if #starts.a == 0 or #starts.b == 0 then return nil end
	local function near(flag, list)
		local best
		for _, start in ipairs(list) do
			local d = math.sqrt((flag.x - start.x) ^ 2 + (flag.y - start.y) ^ 2)
			if not best or d < best then best = d end
		end
		return best
	end
	for _, flag in ipairs(flags) do
		local da, db = near(flag, starts.a), near(flag, starts.b)
		flag.axis = da / math.max(1, da + db)
	end
	table.sort(flags, function(p, q)
		if p.axis ~= q.axis then return p.axis < q.axis end
		return p.name < q.name
	end)
	for i, flag in ipairs(flags) do
		local nb, base = {}, {}
		if flags[i - 1] then nb[#nb + 1] = flags[i - 1].name end
		if flags[i + 1] then nb[#nb + 1] = flags[i + 1].name end
		if i == 1 and flag.axis < 0.5 then base[1] = "a" end
		if i == #flags and flag.axis > 0.5 then base[1] = "b" end
		entry.flags[flag.name] = { x = flag.x, y = flag.y, axis = flag.axis, nb = nb, base = base }
	end
	return entry
end

function LabelFlags()
	Context.FlagLabel = {}
	Context.FlagBases = nil
	local fp = FlagFingerprint()
	-- RobZ Realism 2026-12-22: map folders with capital letters are listed in small letters.
	local entry = Sectors and Context.MapName and (Sectors[Context.MapName] or Sectors[string.lower(Context.MapName)])
	local team = BotApi.Instance.team
	local pid = BotApi.Instance.playerId
	-- RobZ Realism 2026-12-22: while the map name is not sure (CheckMap), an entry that lacks a flag of this match is taken
	-- for the entry of another map and left out.
	Context.MapRefused = false
	if entry and not Context.MapSure then
		for _, flag in pairs(BotApi.Scene.Flags) do
			if not entry.flags[flag.name] then Context.MapRefused = true end
		end
		if Context.MapRefused then entry = nil end
	end
	if not entry then entry = SceneEntry() end
	if not entry then
		for _, flag in pairs(BotApi.Scene.Flags) do
			Context.FlagLabel[flag.name] = { sector = "CONTESTED" }
		end
		print("[AISPAWN] SECTOR_FALLBACK map=" .. tostring(Context.MapName) .. " fp=" .. fp)
		return
	end
	Context.FlagBases = entry.bases
	-- Collect present flags with a team-oriented axis (team b sees the axis reversed).
	local present = {}
	for _, flag in pairs(BotApi.Scene.Flags) do
		local d = entry.flags[flag.name]
		if d then
			local myAxis = (team == "b") and (1 - d.axis) or d.axis
			present[#present + 1] = { name = flag.name, myAxis = myAxis, x = d.x, y = d.y,
				nb = d.nb, base = d.base }
		else
			Context.FlagLabel[flag.name] = { sector = "CONTESTED" } -- present but unmapped
		end
	end
	-- Rank by myAxis descending; rank 1 = closest to enemy home. Tie-break by name so the
	-- two teammates compute an identical ranking regardless of pairs() iteration order.
	table.sort(present, function(p, q)
		if p.myAxis ~= q.myAxis then return p.myAxis > q.myAxis end
		return p.name < q.name
	end)
	for rank, p in ipairs(present) do
		local sector = "CONTESTED"
		if p.base and p.base[1] then
			sector = (p.base[1] == team) and "OWN" or "ENEMY"
		end
		Context.FlagLabel[p.name] = { sector = sector, rank = rank, axis = p.myAxis,
			x = p.x, y = p.y, nb = p.nb, base = p.base }
		print("[AISPAWN] SECTOR pid=" .. tostring(pid) .. " team=" .. tostring(team)
			.. " " .. p.name .. " sector=" .. sector .. " rank=" .. rank
			.. " axis=" .. string.format("%.2f", p.myAxis))
	end
end

-- A flag is on the frontier if a neighbor is held by our team, or it is adjacent to our base.
-- Needs the offline adjacency graph (Context.FlagLabel[name].nb/base); false without it.
function IsFrontier(flags, name)
	local label = Context.FlagLabel[name]
	if not label or not label.nb then return false end
	local team = flags.team
	if label.base then
		for _, t in ipairs(label.base) do
			if t == team then return true end
		end
	end
	for _, nbname in ipairs(label.nb) do
		if flags.owned[nbname] then return true end
	end
	return false
end

-- Split the labeled flags laterally between teammate bots. Pure geometry over the Phase 1
-- coords: project each flag onto the axis perpendicular to A->B, band by normalized lateral
-- position, and mark band / shared / mine. Compute + log only -- issues no orders. Two
-- teammates compute an identical partition (same data, same teamSize); only `mine` differs.
-- Collision-safe: if this bot's idx is outside 1..teamSize (the playerId assumption failed),
-- every flag is marked mine (own-all = no partition). nil FlagBases => skip + PART_FALLBACK.
-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic":
-- once the seat of the bot is known (FindSeat) the lanes go by the seat and the number of BOTS in the team, and a lane
-- overlaps with its neighbours only. Every bot has at least two contested flags in its lane.
function PartitionFlags()
	Context.FlagOwner = {}
	local bases = Context.FlagBases
	local team = BotApi.Instance.team
	local pid = BotApi.Instance.playerId
	local teamSize = BotApi.Instance.teamSize
	if not bases or not teamSize or teamSize < 1 then
		print("[AISPAWN] PART_FALLBACK reason=no_bases")
		return
	end
	-- A-home and B-home centroids from the base spawns (names start with "a" / "b").
	local ax, ay, an, bx, by, bn = 0, 0, 0, 0, 0, 0
	for name, b in pairs(bases) do
		if string.sub(name, 1, 1) == "a" then ax = ax + b.x; ay = ay + b.y; an = an + 1
		elseif string.sub(name, 1, 1) == "b" then bx = bx + b.x; by = by + b.y; bn = bn + 1 end
	end
	if an == 0 or bn == 0 then
		print("[AISPAWN] PART_FALLBACK reason=missing_side")
		return
	end
	ax, ay, bx, by = ax / an, ay / an, bx / bn, by / bn
	-- Forward axis A->B = (fx, fy); lateral axis is the perpendicular (-fy, fx).
	local fx, fy = bx - ax, by - ay
	local px, py = -fy, fx
	-- Each labeled flag's signed lateral projection, relative to the A centroid.
	local flags = {}
	for name, lab in pairs(Context.FlagLabel) do
		if lab.x and lab.y then
			local lat = (lab.x - ax) * px + (lab.y - ay) * py
			flags[#flags + 1] = { name = name, lat = lat }
		end
	end
	if #flags == 0 then
		print("[AISPAWN] PART_FALLBACK reason=no_coords")
		return
	end
	-- Normalize lateral to [0,1] across the present flags.
	local lo, hi = flags[1].lat, flags[1].lat
	for _, f in ipairs(flags) do
		if f.lat < lo then lo = f.lat end
		if f.lat > hi then hi = f.lat end
	end
	local span = hi - lo
	-- This bot's team index, and whether it is in range (the gate-verified assumption).
	local idx = (team == "b") and (pid - teamSize) or pid
	local idxTrusted = (idx >= 1 and idx <= teamSize)
	local lanes = teamSize
	local seat = Context.Seat
	if seat then idx, idxTrusted, lanes = seat, true, Context.SeatCount end
	-- With two lanes the overlap is PartSharedHalfWidth on each side; more lanes are narrower, and so is their overlap.
	local overlap = PartSharedHalfWidth * 2 / math.max(2, lanes)
	local laneMine = {}
	if seat then
		local contested, byMiddle = 0, {}
		for _, f in ipairs(flags) do
			f.u = (span > 0) and ((f.lat - lo) / span) or 0.5
			if f.u >= (seat - 1) / lanes - overlap and f.u <= seat / lanes + overlap then laneMine[f.name] = true end
			if Context.FlagLabel[f.name].sector == "CONTESTED" then
				if laneMine[f.name] then contested = contested + 1 else byMiddle[#byMiddle + 1] = f end
			end
		end
		local middle = (seat - 0.5) / lanes
		table.sort(byMiddle, function(p, q)
			local dp, dq = math.abs(p.u - middle), math.abs(q.u - middle)
			if dp ~= dq then return dp < dq end
			return p.name < q.name
		end)
		for i = 1, math.min(#byMiddle, 2 - contested) do laneMine[byMiddle[i].name] = true end
	end
	for _, f in ipairs(flags) do
		local u = (span > 0) and ((f.lat - lo) / span) or 0.5
		local band = math.floor(u * lanes) + 1
		if band > lanes then band = lanes end
		local shared = false
		for k = 1, lanes - 1 do
			if math.abs(u - k / lanes) <= overlap then shared = true; break end
		end
		local mine = (not idxTrusted) or shared or (band == idx)
		if seat then mine = laneMine[f.name] == true end
		Context.FlagOwner[f.name] = { band = band, shared = shared, mine = mine, lat = f.lat }
		print("[AISPAWN] PART pid=" .. tostring(pid) .. " team=" .. tostring(team)
			.. " idx=" .. tostring(idx) .. " trusted=" .. tostring(idxTrusted)
			.. " " .. f.name .. " band=" .. band
			.. " shared=" .. tostring(shared) .. " mine=" .. tostring(mine))
	end
end

-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic".
-- Maps that flag_sectors.lua does not know: all flags look the same to the script and every bot took the first name, so
-- all groups of a team marched to one flag. Here each bot starts the count of the flag names at another place. Flags with
-- coordinates get no turn (0), nothing changes for them.
function SetFlagTurns()
	Context.FlagTurn = {}
	local names = {}
	for name, label in pairs(Context.FlagLabel) do
		if not label.x then names[#names + 1] = name end
	end
	table.sort(names)
	local first = Context.Seat or BotApi.Instance.playerId or 1
	for i, name in ipairs(names) do Context.FlagTurn[name] = (i - first) % #names end
end

-- True when flag `name` comes before flag `other`, both being equally good.
function FlagBefore(name, other)
	local p, q = Context.FlagTurn[name] or 0, Context.FlagTurn[other] or 0
	if p ~= q then return p < q end
	return name < other
end

-- One-shot diagnostic: dump the runtime environment so a captured log can reveal whether
-- ANY map/scene identity or flag coordinate is reachable (to disambiguate maps with the
-- same flag-name set). Pure introspection, every access pcall-guarded -- never errors.
function MapProbe()
	local function keys(label, t)
		local ok, s = pcall(function()
			local o = {}
			for k in pairs(t) do o[#o + 1] = tostring(k) end
			table.sort(o)
			return table.concat(o, ",")
		end)
		print("[AISPAWN] MAPPROBE " .. label .. "=" .. (ok and s or "<not iterable>"))
	end
	keys("_G", _G)
	keys("BotApi", BotApi)
	keys("Instance", BotApi.Instance)
	keys("Scene", BotApi.Scene)
	keys("Commands", BotApi.Commands)
	-- Speculative engine globals that might name the map/mission.
	for _, g in ipairs({ "GetMissionName", "MissionName", "Mission", "mission",
		"Map", "map", "GetMap", "Scene", "scene", "Game", "GameInfo", "GetSceneName" }) do
		local ok, v = pcall(function() return _G[g] end)
		print("[AISPAWN] MAPPROBE global." .. g .. "=" .. tostring(ok and v))
	end
	-- File/OS capability: os.time is already used, so the sandbox is not fully locked. If io
	-- read works on an engine-written file (game.log names the loaded map), map identity
	-- becomes reachable -- which would resolve the flag-name collision across 20 maps.
	keys("os", os)
	keys("io", io)
	print("[AISPAWN] MAPPROBE has_loadfile=" .. tostring(_G.loadfile ~= nil)
		.. " has_dofile=" .. tostring(_G.dofile ~= nil)
		.. " has_io=" .. tostring(io ~= nil) .. " has_os=" .. tostring(os ~= nil))
	local function tryRead(path)
		local ok, res = pcall(function()
			local f = io.open(path, "r")
			if not f then return "nil" end
			local line = f:read("*l")
			f:close()
			return "OPENED first_line=[" .. tostring(line) .. "]"
		end)
		print("[AISPAWN] MAPPROBE read[" .. path .. "]=" .. tostring((ok and res) or "<err>"))
	end
	if io and io.open then
		tryRead("game.log")
		tryRead("log/game.log")
		tryRead("mission.mi")
		-- RobZ Realism 2026-12-04, owner: "149.3 a". Removed here: the write test that made aispawn_probe.txt
		-- in the game folder.
	end
	-- Engine root objects never dumped before. `root` is in _G and may expose scene/mission
	-- identity natively -- portable, no log scraping. `package`/`log` listed for completeness.
	for _, g in ipairs({ "root", "package", "log" }) do
		local ok, v = pcall(function() return _G[g] end)
		print("[AISPAWN] MAPPROBE global." .. g .. "=" .. tostring(ok and v)
			.. " type=" .. tostring(type(_G[g])))
		keys(g, _G[g])
	end
	-- If `root` holds an object, probe speculative map-name accessors on it.
	if type(root) == "table" or type(root) == "userdata" then
		for _, fld in ipairs({ "name", "scene", "Scene", "mission", "Mission", "map", "Map",
			"sceneName", "missionName", "GetName", "GetScene", "GetMission" }) do
			local ok, v = pcall(function() return root[fld] end)
			print("[AISPAWN] MAPPROBE root." .. fld .. "=" .. tostring(ok and v))
		end
	end
	-- RobZ Realism 2026-12-04, owner: "149.3 a". Removed here: the lines that printed PWD, CD, USERPROFILE,
	-- USERNAME, APPDATA, HOMEDRIVE, HOMEPATH and HOME to game.log and the log scan that printed the profile path.
	-- One flag object: list its fields, then probe speculative coordinate/id accessors.
	local f1
	for _, fl in pairs(BotApi.Scene.Flags) do f1 = fl; break end
	if f1 then
		keys("flag", f1)
		for _, fld in ipairs({ "name", "occupant", "position", "pos", "point", "coord",
			"x", "y", "z", "id", "tag", "mid", "index" }) do
			local ok, v = pcall(function() return f1[fld] end)
			print("[AISPAWN] MAPPROBE flag." .. fld .. "=" .. tostring(ok and v))
		end
	end
end

function OnGameStart()
	-- START_PROBE: dump the BotApi surface so a captured log can show whether the engine
	-- exposes any player/team count. Speculative fields print "nil" if they do not exist.
	local inst = BotApi.Instance
	local nflags, nsquads = 0, 0
	for _ in pairs(BotApi.Scene.Flags) do nflags = nflags + 1 end
	for _ in pairs(BotApi.Scene.Squads) do nsquads = nsquads + 1 end
	print("[AISPAWN] START_PROBE team=" .. tostring(inst.team)
		.. " enemyTeam=" .. tostring(inst.enemyTeam)
		.. " army=" .. tostring(inst.army)
		.. " teamSize=" .. tostring(inst.teamSize)
		.. " hostId=" .. tostring(inst.hostId)
		.. " playerId=" .. tostring(inst.playerId)
		.. " players=" .. tostring(inst.players)
		.. " playerCount=" .. tostring(inst.playerCount)
		.. " numPlayers=" .. tostring(inst.numPlayers)
		.. " teamPlayers=" .. tostring(inst.teamPlayers)
		.. " teamCount=" .. tostring(inst.teamCount)
		.. " allies=" .. tostring(inst.allies)
		.. " flags=" .. tostring(nflags)
		.. " squads=" .. tostring(nsquads))
	MapProbe()
	Context.MapName = ReadMapName() -- for the time being, until CheckMap has settled it
	Context.MapSure, Context.MapRefused = false, false
	Context.Seat, Context.SeatCount, Context.SeatMark, Context.SeatTry = nil, nil, nil, 1
	Context.Cards, Context.AskedCard, Context.LastLost = {}, nil, nil
	Context.TanksSeen, Context.TanksAt, Context.StandIns = false, nil, false
	Context.CardsOut, Context.AnyArrived = 0, false
	LabelFlags()
	PartitionFlags()
	SetFlagTurns()
	math.randomseed(os.time() * BotApi.Instance.hostId)
	math.random() math.random() math.random()
	Context.Purchase = PIter:new(Purchases)
	Context.Phases = ResolvePhases(BotApi.Instance.army)
	Context.LastWaveTime = -WaveIntervalSec -- negative so the first wave-start check passes immediately at Elapsed()==0
	Context.MatchQuants = 0
	Context.StartTime = os.time()
	Context.GameClock = 0
	Context.LastWall = os.time()
	Context.WaveRemaining = 0
	Context.WaveFails = 0
	Context.WaveCooldown = 0
	Context.ConsecutiveHeavyFails = 0
	Context.HeavyFailStreak = {}
	Context.SpawnSlowdownUntil = 0
	Context.ArmorBankUntil = 0
	Context.LastNeutralTime = 0
	Context.LastBackfillTime = 0
	Context.LastDefenderTime = 0
	Context.LastArtyTime = 0
	Context.LastMortarTime = 0
	Context.LastAtTankTime = 0
	Context.LastSniperTime = 0
	Context.LastDeepStrikeTime = 0
	Context.AirborneSquads = {}
	Context.LastOfficerTime = 0
	Context.OfficerCame = nil
	Context.LastAtRifleTime = 0
	Context.LastAssaultGunTime = 0
	Context.LastSupportVehicleTime = 0
	Context.LastGunTime = 0
	Context.LastBarrageGunTime = 0
	Context.LastAaGunTime = 0
	Context.LastGunBought = nil
	Context.BigGun, Context.BigGunNext, Context.BigGuns = nil, 0, {}
	Context.Tractors = {}
	Context.GunCheckTime = nil
	Context.Guns = {}
	Context.PairInfo, Context.PairQuant, Context.PairTractor = nil, nil, nil
	Context.GunCrews = CrewsPushGuns()
	print("[AISPAWN] GUN_CREWS push=" .. tostring(Context.GunCrews.push == true)
		.. " barrage=" .. tostring(Context.GunCrews.barrage == true) .. PidTag())
	-- AssaultGunCap is enforced per bot INSTANCE (Context is per-player; Instance/Scene are
	-- opaque with no cross-player squad visibility -- START_PROBE above confirms players/
	-- playerCount/teamPlayers/allies all read nil). With teamSize>1 (multiple AI players
	-- sharing a team/faction), each teammate's instance independently caps at 1, so the team
	-- fields up to teamSize assault guns instead of 1. See AssaultGunDesignatedFor.
	-- With more than one player in the team this is false until the seat of the bot is known (FindSeat).
	Context.AssaultGunDesignated = AssaultGunDesignatedFor(BotApi.Instance.teamSize, nil)
	Context.RatioCount = 0
	Context.AuxOwed = 0
	Context.Cappers = {}
	Context.CapperTarget = {}
	Context.PendingSpawn = nil
	Context.PendingSpawnQuant = nil
	Context.FailCooldown = {}
	Context.PrevOwned = {}
	Context.LostStamp = {}
	Context.CapturedStamp = {}
	Context.Groups = {}
	Context.SquadGroup = {}
	Context.FillGroup = nil
	UpdateUnitToSpawn(ReadFlags(), Context.Purchase)
end

function OnGameStop()
	for squad, timer in pairs(Context.SquadTimers) do
		if timer then BotApi.Events:KillQuantTimer(timer) end
	end
end

-- Attempt one spawn of the current pick, log it, and re-roll the next pick.
-- On failure the unit is benched (FailCooldown) so the picker falls through to a
-- cheaper tier next time. Returns "ok", "fail", or "empty" (nothing spawnable).
-- Shared by the wave driver and the between-wave backfill (tag distinguishes them).
function AttemptSpawn(flags, tag)
	-- RobZ Realism 2026-12-22 (B-28): the unit was picked right after the last purchase. When that purchase has since shown
	-- that the unit has no card, pick again; a refused tank without a card was taken for "money is short" and opened the
	-- saving window for armour. Was: a new pick only when there was none.
	if not Context.SpawnInfo or not UnitReady(Context.SpawnInfo) then UpdateUnitToSpawn(flags, Context.Purchase) end
	if not Context.SpawnInfo then return "empty" end
	local unit = Context.SpawnInfo
	local ok = SpawnUnit(unit, MaxSquadSize)
	-- RobZ Realism 2026-12-22: the state of the unit mix before this purchase, given back when nothing arrives.
	local group = Context.FillGroup and Context.Groups[Context.FillGroup]
	local before = { ratio = Context.RatioCount, aux = Context.AuxOwed, group = group, lead = group and group.armorLead }
	local field = GetFieldCounts()
	print("[AISPAWN] " .. tag .. " mq=" .. tostring(Context.MatchQuants)
		.. " phase=" .. CurrentPhase(Elapsed()).name
		.. " income=" .. tostring(BotApi.Commands:Income(BotApi.Instance.playerId))
		.. " squads=" .. tostring(LiveSquadCount())
		.. " H=" .. tostring(field.heavy)
		.. " Md=" .. tostring(field.medium)
		.. " L=" .. tostring(field.light)
		.. " R=" .. tostring(field.rifle)
		.. " S=" .. tostring(field.smg)
		.. " A=" .. tostring(field.aux)
		.. " tier=" .. tostring(TierOf(unit))
		.. " try=" .. tostring(unit.unit)
		.. " ok=" .. tostring(ok))
	local g = Context.FillGroup and Context.Groups[Context.FillGroup]
	if g then
		local pname = CurrentPhase(Elapsed()).name
		if g.phase ~= pname then
			g.phase = pname
			print("[AISPAWN] GROUP_UP id=" .. tostring(Context.FillGroup) .. " phase=" .. pname .. PidTag())
		end
		if ok then
			-- Aux (TierOf == nil) rides along but does not fill the cap, so it does not
			-- count as a pending combat slot either; only ratio units bump g.pending.
			local isAux = (TierOf(unit) == nil)
			if not isAux then g.pending = (g.pending or 0) + 1 end
			ClaimSpawnSlot({ kind = "group", info = unit, slot = Context.FillGroup, aux = isAux })
		end
		-- size reflects committed fills (live members + pending), since the member for THIS
		-- spawn lands a quant later via OnGameSpawn.
		print("[AISPAWN] GROUP_FILL id=" .. tostring(Context.FillGroup)
			.. " tier=" .. tostring(TierOf(unit))
			.. " try=" .. tostring(unit.unit)
			.. " ok=" .. tostring(ok)
			.. " size=" .. tostring(GroupMemberCount(g) + (g.pending or 0)) .. "/" .. tostring(g.size) .. PidTag())
	elseif ok then
		-- No group to attach to (FillGroup unset or pruned between the check and here):
		-- still claim the slot so OnGameSpawn has a descriptor to confirm against this
		-- successful Spawn (see ClaimSpawnSlot/SpawnSlotFree for why leaving it unclaimed
		-- would let a later spawn confirm out of order and inherit this one's identity).
		ClaimSpawnSlot({ kind = "trickle", info = unit })
	end
	if ok and Context.PendingSpawn then Context.PendingSpawn.before = before end
	if CurrentPhase(Elapsed()).name == "late" and TierOf(unit) == "heavy" then
		if ok then
			Context.HeavyFailStreak = {}
			Context.ConsecutiveHeavyFails = 0
		else
			-- Track DISTINCT heavy unit ids tried, not just a raw fail count: a single too-
			-- expensive heavy failing 3x in a row (still benched by FailCooldown each retry)
			-- says nothing about affordability of the OTHER heavies in the roster, so only
			-- trip the pause once several different heavies have all failed. Rosters with
			-- few heavy types (some have just one) would otherwise never reach that distinct
			-- count -- ConsecutiveHeavyFails is the fallback ceiling for those.
			Context.HeavyFailStreak = Context.HeavyFailStreak or {}
			Context.HeavyFailStreak[unit.unit] = true
			local distinct = 0
			for _ in pairs(Context.HeavyFailStreak) do distinct = distinct + 1 end
			Context.ConsecutiveHeavyFails = (Context.ConsecutiveHeavyFails or 0) + 1
			if distinct >= HeavyFailStreakLimit or Context.ConsecutiveHeavyFails >= HeavyFailStreakLimit * 3 then
				Context.SpawnSlowdownUntil = Elapsed() + SpawnSlowdownSec
				Context.HeavyFailStreak = {}
				Context.ConsecutiveHeavyFails = 0
				print("[AISPAWN] SPAWNSLOWDOWN heavy-fail-streak until=" .. tostring(Context.SpawnSlowdownUntil))
			end
		end
	end
	if not ok then
		Context.FailCooldown[unit.unit] = Elapsed()
		-- An affordable armor unit (it passed IncomeAllows to be picked) failed to spawn =>
		-- the MP balance is drained. Open the bank window so GetUnitToSpawn stops downgrading
		-- to cheap tanks and banks toward this armor instead. Generalises the late-heavy
		-- HeavyFailSlowdown to all armor, every phase.
		local bankTier = TierOf(unit)
		if bankTier == "heavy" or bankTier == "medium" then
			Context.ArmorBankUntil = Elapsed() + ArmorBankSec
		end
	else
		-- Advance the ratio/aux cycle on a successful spawn.
		if TierOf(unit) == nil then
			if Context.AuxOwed > 0 then Context.AuxOwed = Context.AuxOwed - 1 end
		else
			local utier = TierOf(unit)
			if g and (g.armorLead or 0) > 0 and (utier == "heavy" or utier == "medium") then
				g.armorLead = g.armorLead - 1
			end
			Context.RatioCount = Context.RatioCount + 1
			local phase = CurrentPhase(Elapsed())
			if Context.RatioCount >= CycleSize(phase) then
				Context.RatioCount = 0
				Context.AuxOwed = AuxPerCycle
			end
		end
	end
	UpdateUnitToSpawn(flags, Context.Purchase)
	if ok then return "ok" else return "fail" end
end

-- Stamp flags we just lost (ours last tick, now no longer ours) with the loss time, and
-- flags we just captured (not ours last tick, ours now) with the capture time. The engine's
-- flag object exposes only `name` and `occupant` (confirmed via MapProbe's field dump) --
-- no capture-progress percentage, no "still contesting" flag -- so `occupant` flipping to our
-- team is the only signal we get, and it is NOT proof the capture is secure: a fresh capture
-- can still be flipped back quickly if the position is undefended. CapturedStamp lets
-- FlagJustCaptured approximate "how long have we held this" from that one bit of information.
-- Triggers on owned->neutral (enemy mid-capture), not only owned->enemy, so FlagTier
-- can escalate an own-sector flag to tier 1 before the enemy finishes capturing it.
function TrackLostFlags(flags)
	for i, flag in pairs(flags.list) do
		local ownedNow = (flag.occupant == flags.team)
		if Context.PrevOwned[flag.name] and not ownedNow then
			Context.LostStamp[flag.name] = Elapsed()
		elseif ownedNow and not Context.PrevOwned[flag.name] then
			Context.CapturedStamp[flag.name] = Elapsed()
		end
		Context.PrevOwned[flag.name] = ownedNow
	end
end

-- Late-game comeback: when the enemy holds more than DeepStrikePct of all flags, drop an
-- elite airborne squad on its own cooldown (capped). The squad is queued as kind="airborne"
-- so OnGameSpawn tags it for the deep-strike router instead of a group. Mirrors the MG/arty
-- trickle shape; runs as an independent trickle because its trigger differs from theirs.
function DeepStrikeTrickle(flags)
	if Elapsed() - Context.LastDeepStrikeTime < DeepStrikeIntervalSec * IntervalMult() then return end
	local phaseName = CurrentPhase(Elapsed()).name
	if phaseName ~= "mid" and phaseName ~= "late" then return end
	if EnemyFlagPct(flags) <= DeepStrikePct and not IsLosing(flags) then return end
	if LiveAirborneCount() >= DeepStrikeCap then return end
	local u = GetAirborneUnit()
	if not u then return end
	if not SpawnSlotFree() then return end
	Context.LastDeepStrikeTime = Elapsed()
	-- RobZ Realism 2026-12-22: Context.SpawnInfo stays as it is. Was: set to the airborne squad, and the next wave or refill
	-- bought the same squad once more as a normal group member, past DeepStrikeCap.
	local ok = SpawnUnit(u, MaxSquadSize)
	print("[AISPAWN] DEEPSTRIKE try=" .. tostring(u.unit) .. " ok=" .. tostring(ok)
		.. " pct=" .. string.format("%.2f", EnemyFlagPct(flags)))
	if ok then
		ClaimSpawnSlot({ kind = "airborne", info = u })
	else
		Context.FailCooldown[u.unit] = Elapsed()
	end
end

-- ==========================================================================================
-- TOWED GUNS
-- RobZ Realism 2026-12-24, owner: "If the AI can move it's cannons and they understand the ene system add cannons to robz
-- bots as you think is logical", "And the barrage stuff", "Well I mean the AI should know how to push them forward now.
-- They could not in the base game".
-- A bought gun stands at the spawn. In AS64 1.3.0 Enhanced the order to a flag makes its crew push it there: it stops for
-- enemy vehicles in sight, sets up, fires, packs up again and goes on, and sets up at the flag. The same order given again
-- changes nothing. In every other game version the order only turns the gun, so the bot buys none there (CrewsPushGuns).
--   front guns   (gun = "at", "infantry"): the held flag next to a flag that is not ours. A gun keeps its flag until the
--                flag is lost or the front has moved on by GunKeepDist.
--   barrage guns (gun = "howitzer", "mortar"): the rearmost held flag from which the weapon covers the front. The crews
--                pick the targets themselves (AS64's aiBarrage, list as64/resource/set/as64/barrage.set).
--   anti-aircraft guns (gun = "aa"): a held flag like the front guns, one that has no other gun if there is one.
-- Guns too heavy to push far (slow = true) stay where they first stand: at the rearmost held flag, or, howitzers, at the spawn.
-- Cards with a tractor (GunTows, bot.data.lua): the tractor takes the gun to its flag. The bots have no order to unhitch, so the
-- script at the end of robz_load.inc lets the gun go when the tractor of a bot has stopped.
-- The bot cannot see whether the crew of a gun still lives, and a gun without a crew stays in the list of squads. So a gun
-- counts against its cap for GunCountSec only, and GunSpare is how many more than the cap may stand at most.
-- ==========================================================================================
local UnitsPerMetre = 20 -- map units, the scale of the coordinates in flag_sectors.lua
FrontGunCap      = 1     -- front guns; one more against tanks for every second bot of a team
BarrageGunCap    = 1     -- howitzers and mortars together, besides the artillery on vehicles and the light mortars
AaGunCap         = 1     -- for the bots that have no howitzers: every other one of a team, or a bot that is alone
GunSpare         = 2
local FrontGunIntervalSec   = 120 -- seconds between front guns, half of it against tanks
local BarrageGunIntervalSec = 120
local AaGunIntervalSec = 180
local BigGunSaveSec  = 200 -- the bot saves for a dear gun for so long and buys only cappers meanwhile,
local BigGunRestSec  = 720 -- and starts to save again this long after it ended
local BigGunAskSec   = 5   -- seconds between two attempts to buy it
local TowSec         = 300 -- the tractor drives back after this
local TowFreeSec     = 120 -- a gun behind its tractor takes no orders; the first own order comes after this
local GunCountSec    = 600
local GunRestSec     = 300 -- seconds after a bought gun, of any kind, without another one: the money goes to tanks and infantry
local GunLongRestSec = 900 -- the same as long as no tank has come since that gun; tank destroyers have a trickle of their own and come anyway
local GunRotationPeriod = 60 * 1000 -- ms between two orders; a failed push starts again with the next one
local GunKeepDist    = 200 * UnitsPerMetre -- the reach of an anti-tank gun
local GunShareDist   = 150 * UnitsPerMetre -- a second gun takes another flag when that one is no further from the front
local BarrageMinDist = 80 * UnitsPerMetre  -- crews do not barrage with an enemy within 60 m
local BarrageShare   = 0.8 -- share of the reach to a new flag, to cover the ground behind the front too

-- What the crews of the AI do by themselves: { push, barrage }. The file stands in the as64 folder of the mod alone.
function CrewsPushGuns()
	local ok, crews = pcall(require, [[/script/multiplayer/gun_crews]])
	if ok and type(crews) == "table" then return crews end
	return {}
end

local function IsBarrageGun(entry)
	return entry.gun == "howitzer" or entry.gun == "mortar"
end

local function GunKind(entry)
	if IsBarrageGun(entry) then return "barrage" end
	return entry.gun == "aa" and "aa" or "front"
end

-- Bought guns of a kind ("front", "barrage", "aa"): those that count against the cap, and all that stand.
function GunCount(kind)
	local live, all = 0, 0
	for squadId, entry in pairs(Context.FieldUnits) do
		if entry.class == UnitClass.Cannon and GunKind(entry) == kind then
			all = all + 1
			local gun = Context.Guns[squadId]
			if gun and Elapsed() - gun.since < GunCountSec then live = live + 1 end
		end
	end
	return live, all
end

-- The kinds share one pause, or the three caps together take the money of the tanks.
local function GunsRest()
	if Context.LastGunBought == nil then return false end
	return Elapsed() - Context.LastGunBought < (Context.ArmourSinceGun and GunRestSec or GunLongRestSec)
end

local function GunRoom(kind, cap)
	local _, all = GunCount(kind)
	return all < cap + GunSpare and cap or 0
end

function FrontGunCapNow(tanks)
	if Elapsed() < (Context.ArmorBankUntil or 0) then return 0 end
	local cap = FrontGunCap
	if Context.AssaultGunDesignated and tanks then cap = cap + 1 end
	return GunRoom("front", cap)
end

-- Like the artillery on vehicles: none while the bot is far behind or saves for armour.
function BarrageGunCapNow(flags)
	if not Context.GunCrews.barrage then return 0 end
	if Elapsed() < (Context.ArmorBankUntil or 0) or FlagDeficit(flags) >= BadlyLosingDeficit then return 0 end
	return GunRoom("barrage", BarrageGunCap)
end

function AaGunCapNow()
	if Elapsed() < (Context.ArmorBankUntil or 0) then return 0 end
	if Context.AssaultGunDesignated and (BotApi.Instance.teamSize or 1) > 1 then return 0 end
	return GunRoom("aa", AaGunCap)
end

-- Cap of a kind of gun right now.
local function GunCapNow(flags, kind)
	if kind == "front" then return FrontGunCapNow(EnemyTanks()) end
	if kind == "barrage" then return BarrageGunCapNow(flags) end
	return AaGunCapNow()
end

-- A towed gun that can be bought now, or nil. A card that brings two is taken only while no such gun counts.
function GetGunUnit(kind, dear)
	local roster = Purchases[1] and Purchases[1].Units[BotApi.Instance.army]
	if not roster then return nil end
	local elapsed = Elapsed()
	local live = GunCount(kind)
	local tanks = EnemyTanks()
	local guns = {}
	for i, t in pairs(roster) do
		if t.class == UnitClass.Cannon and GunKind(t) == kind
		and (t.unlock == nil or elapsed >= t.unlock)
		and (t.gun ~= "howitzer" or Context.AssaultGunDesignated) -- howitzers for every second bot of a team
		and not t.dear == not dear
		and UnitReady(t)
		and (live == 0 or not GunPairs[CardNow(t)]) then
			table.insert(guns, t)
		end
	end
	if #guns == 0 then return nil end
	return GetRandomItem(guns, function(t)
		if dear then return t.priority / (1 + 3 * (Context.BigGuns[t.unit] or 0)) end -- each of them gets its turn
		if t.gun == "infantry" then return t.priority * (tanks and 0.3 or 1.5) end
		if t.gun == "at" then return t.priority * (tanks and GunRatingMul(t.unit) or 0.5) end
		return t.priority
	end)
end

-- Distance from a flag to the nearest flag that is not ours, or nil.
function FrontDistance(flags, label)
	if not (label and label.x) then return nil end
	local best = nil
	for _, flag in pairs(flags.list) do
		local o = flag.occupant ~= flags.team and Context.FlagLabel[flag.name]
		if o and o.x then
			local dx, dy = label.x - o.x, label.y - o.y
			local d = math.sqrt(dx * dx + dy * dy)
			if not best or d < best then best = d end
		end
	end
	return best
end

-- True while a gun may stay at the flag it holds, or, with isNew, go to this flag. The limits for staying are wider, or a flag
-- that changes hands would have the crew push to and fro. Without coordinates, or with no flag left to take, only the owner
-- counts.
local function GunFlagGood(flags, entry, name, isNew)
	local flag = flags.byName[name]
	if not flag then return false end
	if not IsCapturedFlag(flags, flag) then
		return not IsBarrageGun(entry) and IsNeutralFlag(flags, flag) -- being taken: the gun fights for it
	end
	local d = FrontDistance(flags, Context.FlagLabel[name])
	if not d then return true end
	if IsBarrageGun(entry) then
		local reach = entry.reach * UnitsPerMetre
		if isNew then return d >= BarrageMinDist and d <= reach * BarrageShare end
		return d >= BarrageMinDist / 2 and (entry.slow or d <= reach)
	end
	if entry.slow then return true end
	return d <= GunKeepDist
end

-- The held flag for a gun, or nil: a howitzer that covers the front from no held flag stays where it is. A gun behind a
-- tractor always gets one, or it would never be let go.
local function PickGunFlag(flags, squad, entry, towed)
	if entry.slow and not towed and IsBarrageGun(entry) then return nil end
	local taken = {}
	for other, gun in pairs(Context.Guns) do
		if other ~= squad and gun.flag then taken[gun.flag] = true end
	end
	local best, bestKey
	for _, flag in pairs(flags.list) do
		if IsCapturedFlag(flags, flag) then
			local name = flag.name
			local label = Context.FlagLabel[name]
			local d = FrontDistance(flags, label)
			local key = 0
			if IsBarrageGun(entry) then
				if d then key = GunFlagGood(flags, entry, name, true) and (label.axis or 0.5) or towed and 9 + (label.axis or 0.5) or nil end
			elseif entry.slow and not towed then
				key = label and label.axis or 0.5
			else
				local owner = Context.FlagOwner[name]
				key = (d or 0) + (taken[name] and GunShareDist or 0)
					+ ((owner and not owner.mine) and GunShareDist or 0) -- our own lane first
			end
			if key and (not best or key < bestKey or (key == bestKey and FlagBefore(name, best))) then
				best, bestKey = name, key
			end
		end
	end
	return best
end

function OrderGun(flags, squad, entry)
	local gun = Context.Guns[squad]
	if not gun then
		gun = { since = Elapsed() }
		Context.Guns[squad] = gun
	end
	if entry.slow and gun.flag and not GunFlagGood(flags, entry, gun.flag) then return end -- it stays and fights there
	if not (gun.flag and GunFlagGood(flags, entry, gun.flag)) then
		local name = PickGunFlag(flags, squad, entry, (gun.towed or Context.StandIns) and not gun.flag)
		if name and name ~= gun.flag then
			print("[AISPAWN] GUN_FLAG squad=" .. tostring(squad) .. " unit=" .. tostring(entry.unit)
				.. " flag=" .. tostring(name) .. PidTag())
		end
		gun.flag = name or gun.flag
		if not name then return end
	end
	if gun.freeAt and Elapsed() < gun.freeAt then return end
	BotApi.Commands:CaptureFlag(squad, gun.flag)
end

-- To the flag of its gun first, later to the rearmost held flag.
function OrderTractor(flags, squad)
	local tow = Context.Tractors[squad]
	if tow and Elapsed() < tow.till and flags.byName[tow.flag] and not IsEnemyFlag(flags, flags.byName[tow.flag]) then
		BotApi.Commands:CaptureFlag(squad, tow.flag)
		return
	end
	local best, bestKey
	for _, flag in pairs(flags.list) do
		if IsCapturedFlag(flags, flag) then
			local label = Context.FlagLabel[flag.name]
			local key = label and label.axis or 0.5
			if not best or key < bestKey or (key == bestKey and FlagBefore(flag.name, best)) then
				best, bestKey = flag.name, key
			end
		end
	end
	if best then BotApi.Commands:CaptureFlag(squad, best) end
end

-- Shared "capped keep-alive trickle" pattern: attempt at most one spawn of a capped,
-- cooldown-gated unit category. An optional per-faction floor (cfg.floorValue) bypasses the
-- interval cooldown -- but never the cap -- when the category's live count is currently below
-- that floor, so a faction's guaranteed minimum is reached faster than the normal keep-alive
-- cadence would allow. Returns true if it attempted a spawn this tick (regardless of whether
-- the attempt itself succeeded), so a caller's if/elseif chain treats this the same as any
-- other trickle branch (at most one attempt per tick). Used by the ARTY, MORTAR, ATTANK, and
-- SNIPER trickles.
-- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic":
-- returns true only when the purchase went through. Was: true after every attempt, so a sniper or gun that was still
-- charging was asked for in every tick and the refill between waves never got its turn. The pickers now leave out a
-- unit that was refused in the last FailCooldownSec seconds (UnitReady).
function TryCappedTrickle(flags, cfg)
	local live = cfg.liveCountFn()
	local floorUnmet = live < (cfg.floorValue or 0)
	local intervalOk = Elapsed() - Context[cfg.lastTimeField] >= cfg.interval * IntervalMult()
	if not (floorUnmet or intervalOk) then return false end
	if live >= cfg.cap then return false end
	if cfg.phaseGate and not cfg.phaseGate() then return false end
	if HeldFlagCount(flags) <= 0 then return false end
	if not SpawnSlotFree() then return false end
	-- An escort trickle rides a group and follows its target; if that group does not exist
	-- yet, skip WITHOUT stamping lastTimeField so it fires promptly once the group forms.
	if cfg.groupSlot and not Context.Groups[cfg.groupSlot] then return false end

	Context[cfg.lastTimeField] = Elapsed()
	local unit = cfg.unitPickerFn()
	if not unit then return false end
	Context.SpawnInfo = unit
	local ok = SpawnUnit(unit, MaxSquadSize)
	print("[AISPAWN] " .. cfg.label .. " try=" .. tostring(unit.unit) .. " ok=" .. tostring(ok))
	if ok then
		if cfg.groupSlot then
			ClaimSpawnSlot({ kind = "group", info = unit, slot = cfg.groupSlot, aux = cfg.aux == true })
		else
			ClaimSpawnSlot({ kind = "trickle", info = unit })
		end
	else
		Context.FailCooldown[unit.unit] = Elapsed()
	end
	UpdateUnitToSpawn(flags, Context.Purchase)
	return ok
end

-- One trickle of the towed guns.
local function TryGun(flags, kind, field, label, interval, cap, phaseGate)
	return TryCappedTrickle(flags, {
		lastTimeField = field, interval = interval, cap = cap, label = label, phaseGate = phaseGate,
		liveCountFn = function() return (GunCount(kind)) end,
		unitPickerFn = function() return GetGunUnit(kind) end,
	})
end

-- The trickles of the towed guns, looked at once a second at most.
function GunTrickle(flags)
	if not (Context.GunCrews and Context.GunCrews.push) or Context.GunCheckTime == Elapsed() then return false end
	Context.GunCheckTime = Elapsed()
	if GunsRest() then return false end
	local tanks = EnemyTanks()
	local bought = TryGun(flags, "front", "LastGunTime", "GUN", FrontGunIntervalSec * (tanks and 0.5 or 1), FrontGunCapNow(tanks))
		or TryGun(flags, "barrage", "LastBarrageGunTime", "BARRAGEGUN", BarrageGunIntervalSec, BarrageGunCapNow(flags),
			function() return CurrentPhase(Elapsed()).name ~= "early" end)
		or TryGun(flags, "aa", "LastAaGunTime", "AAGUN", AaGunIntervalSec, AaGunCapNow())
	if bought then Context.LastGunBought, Context.ArmourSinceGun = Elapsed(), false end
	return bought
end

-- Dear guns (dear = true): a bot spends its money as it comes and would never have enough for them. So now and then, while it is
-- not behind, it picks one and saves: no waves, no refills, only cappers (UnitReady), until the gun is bought or BigGunSaveSec
-- are over. True while it saves.
function SaveForGun(flags)
	if not (Context.GunCrews and Context.GunCrews.push) then return false end
	local big = Context.BigGun
	if not big then
		if GunsRest() or Elapsed() < Context.BigGunNext or CurrentPhase(Elapsed()).name == "early" or IsLosing(flags)
		or HeldFlagCount(flags) <= 0 or Elapsed() < (Context.ArmorBankUntil or 0) then return false end
		Context.BigGunNext = Elapsed() + BigGunAskSec
		local guns = {}
		for _, kind in ipairs({ "front", "barrage", "aa" }) do
			local gun = GunCount(kind) < GunCapNow(flags, kind) and GetGunUnit(kind, true)
			if gun then table.insert(guns, gun) end
		end
		if #guns == 0 then return false end
		big = { unit = guns[math.random(#guns)], from = Elapsed(), ask = 0 }
		Context.BigGun = big
		print("[AISPAWN] BIGGUN saves for " .. tostring(big.unit.unit) .. PidTag())
	end
	if Elapsed() - big.from >= BigGunSaveSec or IsLosing(flags) or CardOut(big.unit) then
		Context.BigGun, Context.BigGunNext = nil, Elapsed() + BigGunRestSec
		return false
	end
	if Elapsed() < big.ask or not SpawnSlotFree() or not UnitReady(big.unit) then return true end
	big.ask = Elapsed() + BigGunAskSec
	local ok = SpawnUnit(big.unit, MaxSquadSize)
	print("[AISPAWN] BIGGUN try=" .. tostring(big.unit.unit) .. " ok=" .. tostring(ok))
	if ok then
		Context.LastGunBought, Context.ArmourSinceGun = Elapsed(), false
		ClaimSpawnSlot({ kind = "trickle", info = big.unit })
		Context.BigGuns[big.unit.unit] = (Context.BigGuns[big.unit.unit] or 0) + 1
		Context.BigGun, Context.BigGunNext = nil, Elapsed() + BigGunRestSec
	end
	return true
end

function OnGameQuant()
	Context.MatchQuants = Context.MatchQuants + 1
	AdvanceClock()
	FindSeat()
	local flags = ReadFlags()
	LoneTractor(flags)

	-- Stamp flags we just lost so FlagTier can prioritise recapture (see TrackLostFlags).
	TrackLostFlags(flags)

	-- Refresh group targets each quant (re-pick if gone or nil).
	UpdateGroupTargets(flags)

	-- Start a wave every WaveIntervalNow() quants (shorter when losing on flags, longer when
	-- winning; only when no wave is in progress).
	if Elapsed() - Context.LastWaveTime >= WaveIntervalNow(flags) and Context.WaveRemaining == 0 then
		Context.LastWaveTime = Elapsed()
		local phase = CurrentPhase(Elapsed())
		local budget = math.floor(phase.budget * LosingBudgetMult(flags))
		Context.WaveRemaining = budget
		Context.WaveFails = 0
		Context.WaveCooldown = 0
		-- Build/refresh the groups, then split the phase's armor quota across them so
		-- each prong leads with armor (front-load is gated by the army-wide deficit).
		ManageGroups(flags)
		ApportionArmor(phase)
		local ng = 0
		for i = 1, MaxGroups do if Context.Groups[i] then ng = ng + 1 end end
		print("[AISPAWN] WAVE mq=" .. tostring(Context.MatchQuants)
			.. " t=" .. tostring(math.floor(Elapsed()))
			.. " phase=" .. phase.name .. " budget=" .. tostring(budget)
			.. " deficit=" .. tostring(FlagDeficit(flags))
			.. " groups=" .. tostring(ng))
	end

	-- Drive the in-progress wave: one Spawn every WaveSpawnSpacing quants (the
	-- engine accepts ~1 spawn per tick, so attempts must be spread across quants).
	if SaveForGun(flags) then
		-- nothing else is bought for the time being
	elseif Context.WaveRemaining > 0 then
		Context.LastBackfillTime = Elapsed() -- no idle backfill while a wave is running
		Context.WaveCooldown = Context.WaveCooldown - 1
		if Context.WaveCooldown <= 0 then
			Context.WaveCooldown = WaveSpawnSpacing
			Context.FillGroup = GroupToFill()
			local endReason = nil
			if Context.FillGroup ~= nil and OwnedSquadCount() < CurrentSquadCap() then
				if not SpawnSlotFree() then
					-- Another trickle already claimed this quant's one spawn slot; retry
					-- next tick instead of racing it (see SpawnSlotFree comment).
					Context.WaveCooldown = 0
				else
					local r = AttemptSpawn(flags, "SPAWN")
					if r == "ok" then
						Context.WaveRemaining = Context.WaveRemaining - 1
						Context.WaveFails = 0
						if Context.PendingSpawn then Context.PendingSpawn.wave = Context.LastWaveTime end
					else
						-- "fail" (benched a unit) or "empty" (pool exhausted): a persistently
						-- unspendable wave still ends after MaxWaveFails, but a single failure
						-- just falls through to the next-cheapest pick on the following tick.
						Context.WaveFails = Context.WaveFails + 1
						if Context.WaveFails >= MaxWaveFails then
							Context.WaveRemaining = 0
							endReason = "max_fails:" .. tostring(r)
						end
					end
				end
			else
				-- Both groups are full (or no group exists at all): nothing to fill, so end the
				-- wave now (otherwise the cadence would freeze until attrition frees a slot).
				Context.WaveRemaining = 0
				endReason = (Context.FillGroup == nil) and "no_group_to_fill" or "squad_cap"
			end
			if Context.WaveRemaining == 0 then
				local ng = 0
				for i = 1, MaxGroups do if Context.Groups[i] then ng = ng + 1 end end
				print("[AISPAWN] WAVE_END reason=" .. tostring(endReason)
					.. " groups=" .. tostring(ng) .. " owned=" .. tostring(OwnedSquadCount())
					.. " cap=" .. tostring(CurrentSquadCap()) .. PidTag())
			end
		end
	else
		-- Idle between waves. Two trickles share this window; at most one spawns per
		-- tick (the engine accepts ~1 spawn/quant). The rarer MG defender takes
		-- priority, then the combat backfill toward the deficit tier. FactionBias mg floor
		-- bypasses the interval cooldown when unmet, same shape as ARTY/MORTAR/ATTANK.
		local mgFloorUnmet = LiveMGCount() < BiasFloor(FactionBias[BotApi.Instance.army], "mg", CurrentPhase(Elapsed()).name)
		-- RobZ Realism 2026-12-22: the MG is picked first, and without one that can be bought now the branches below get
		-- their turn (was: the MG branch took the tick also when its unit had just been refused).
		local mg = nil
		if (mgFloorUnmet or Elapsed() - Context.LastDefenderTime >= DefenderIntervalSec * IntervalMult())
		and HeldFlagCount(flags) > 0 and LiveMGCount() < DefenderCap and SpawnSlotFree() then
			mg = GetMGUnit()
		end
		if mg then
			Context.LastDefenderTime = Elapsed()
			Context.SpawnInfo = mg -- routed as a defender (DefenderClasses[MG]=true)
			local ok = SpawnUnit(mg, MaxSquadSize)
			print("[AISPAWN] DEFENDER try=" .. tostring(mg.unit) .. " ok=" .. tostring(ok))
			if ok then
				ClaimSpawnSlot({ kind = "trickle", info = mg })
			else
				Context.FailCooldown[mg.unit] = Elapsed()
			end
			UpdateUnitToSpawn(flags, Context.Purchase)
		elseif TryCappedTrickle(flags, {
			lastTimeField = "LastArtyTime", interval = ArtyIntervalSec, cap = ArtyCapNow(flags),
			liveCountFn = LiveArtyCount, unitPickerFn = GetArtyUnit, label = "ARTY",
			phaseGate = function() return CurrentPhase(Elapsed()).name ~= "early" end,
			floorValue = BiasFloor(FactionBias[BotApi.Instance.army], "artillery", CurrentPhase(Elapsed()).name),
		}) then
		elseif TryCappedTrickle(flags, {
			lastTimeField = "LastMortarTime", interval = MortarIntervalSec, cap = MortarCap,
			liveCountFn = LiveMortarCount, unitPickerFn = GetMortarUnit, label = "MORTAR",
			floorValue = BiasFloor(FactionBias[BotApi.Instance.army], "mortar", CurrentPhase(Elapsed()).name),
		}) then
		elseif TryCappedTrickle(flags, {
			lastTimeField = "LastAtTankTime", interval = AtTankIntervalSec, cap = AtTankCap,
			liveCountFn = LiveAtTankCount, unitPickerFn = GetAtTankUnit, label = "ATTANK",
			phaseGate = EnemyTanks,
			floorValue = BiasFloor(FactionBias[BotApi.Instance.army], "attank", CurrentPhase(Elapsed()).name),
			groupSlot = 1, aux = true,   -- escort the main group and follow its target
		}) then
		elseif TryCappedTrickle(flags, {
			lastTimeField = "LastSniperTime", interval = SniperIntervalSec, cap = SniperCap,
			liveCountFn = LiveSniperCount, unitPickerFn = GetSniperUnit, label = "SNIPER",
			floorValue = BiasFloor(FactionBias[BotApi.Instance.army], "sniper", CurrentPhase(Elapsed()).name),
		}) then
		elseif GunTrickle(flags) then
		elseif Elapsed() - Context.LastWaveTime >= BackfillQuietSec
		and Elapsed() - Context.LastBackfillTime >= BackfillIntervalSec * IntervalMult() and SpawnSlotFree() then
			Context.LastBackfillTime = Elapsed()
			Context.FillGroup = GroupToFill()
			if Context.FillGroup ~= nil and OwnedSquadCount() < CurrentSquadCap() then
				AttemptSpawn(flags, "BACKFILL")
			end
		end
	end

	-- Neutral-flag capper trickle, independent of the wave cadence.
	if Elapsed() - Context.LastNeutralTime >= NeutralIntervalSec * IntervalMult() and SpawnSlotFree() then
		Context.LastNeutralTime = Elapsed()
		if AnyCapperTarget(flags) and LiveCapperCount() < CapperCap then
			local line = GetCapperUnit()
			if line then
				local ok = SpawnUnit(line, 1) -- single-soldier capper entity (riflemans2)
				print("[AISPAWN] CAPPER try=" .. tostring(line.unit)
					.. " ok=" .. tostring(ok))
				if ok then
					ClaimSpawnSlot({ kind = "capper", info = line })
				end
			end
		end
	end

	-- Officer keep-alive trickle: after the unlock, maintain OfficerCap officers parked
	-- at the spawn. They are spawned here (never via the ratio/aux pool) so OnGameSpawn
	-- can withhold their capture order and leave them safe in the rear.
	if Elapsed() - Context.LastOfficerTime >= OfficerIntervalSec * IntervalMult() and SpawnSlotFree() then
		Context.LastOfficerTime = Elapsed()
		if Elapsed() >= OfficerUnlock
		and OfficerOnField() < OfficerCap
		and (Context.OfficerCame == nil or Elapsed() - Context.OfficerCame >= OfficerRestSec) then
			local off = GetOfficerUnit()
			if off then
				Context.SpawnInfo = off
				local ok = SpawnUnit(off, MaxSquadSize)
				print("[AISPAWN] OFFICER try=" .. tostring(off.unit) .. " ok=" .. tostring(ok))
				if ok then
					ClaimSpawnSlot({ kind = "trickle", info = off })
				else
					Context.FailCooldown[off.unit] = Elapsed()
				end
				UpdateUnitToSpawn(flags, Context.Purchase)
			end
		end
	end

	-- AT-rifle keep-alive: from mid phase on, keep one AT rifle fielded as a GROUP member so it
	-- moves with and escorts the platoon (anti half-track) instead of wandering alone.
	if Elapsed() - Context.LastAtRifleTime >= AtRifleIntervalSec * IntervalMult() and SpawnSlotFree() then
		Context.LastAtRifleTime = Elapsed()
		if CurrentPhase(Elapsed()).name ~= "early"
		and AtRifleOnField() < AtRifleCap
		and OwnedSquadCount() < CurrentSquadCap() then
			-- Attach to a group: the one being filled, else the first live group. Only spawn
			-- the AT rifle when a group exists for it to follow.
			local slot = GroupToFill()
			if not slot then
				for i = 1, MaxGroups do
					if Context.Groups[i] then slot = i; break end
				end
			end
			local g = slot and Context.Groups[slot]
			if g then
				local atr = GetAtRifleUnit()
				if atr then
					Context.SpawnInfo = atr
					local ok = SpawnUnit(atr, MaxSquadSize)
					print("[AISPAWN] ATRIFLE try=" .. tostring(atr.unit)
						.. " ok=" .. tostring(ok) .. " group=" .. tostring(slot))
					if ok then
						-- AT rifle is aux: rides along to escort the platoon but does not fill
						-- the group cap, so it is not a pending combat slot.
						ClaimSpawnSlot({ kind = "group", info = atr, slot = slot, aux = true })
					else
						Context.FailCooldown[atr.unit] = Elapsed()
					end
					UpdateUnitToSpawn(flags, Context.Purchase)
				end
			end
		end
	end

	-- Assault-gun escort keep-alive: close-support gun-howitzers (stuh42, brummbar, ...)
	-- attach specifically to the MAIN group (id 1) and follow its target, unlike the AT rifle
	-- above which is fine escorting whichever group needs it -- these are meant as the main
	-- push's direct-fire support, not a sub-prong add-on.
	if Context.AssaultGunDesignated
	and Elapsed() - Context.LastAssaultGunTime >= AssaultGunIntervalSec * IntervalMult() and SpawnSlotFree() then
		Context.LastAssaultGunTime = Elapsed()
		-- TEMP diagnostic (remove once the "2 live from one instance" report is confirmed or
		-- ruled out): pid disambiguates this instance from a teammate's in a shared log, and
		-- the live squadId list proves whether LiveAssaultGunCount is under- or over-counting
		-- at the exact moment the cap gate is evaluated.
		if LiveAssaultGunCount() < AssaultGunCap
		and OwnedSquadCount() < CurrentSquadCap()
		and Context.Groups[1] then
			local liveIds = {}
			for sid, entry in pairs(Context.FieldUnits) do
				if entry.class == UnitClass.ArtilleryTank and entry.assault then
					liveIds[#liveIds + 1] = tostring(sid)
				end
			end
			local ag = GetAssaultGunUnit()
			if ag then
				Context.SpawnInfo = ag
				local ok = SpawnUnit(ag, MaxSquadSize)
				print("[AISPAWN] ASSAULTGUN try=" .. tostring(ag.unit) .. " ok=" .. tostring(ok)
					.. " pid=" .. tostring(BotApi.Instance.playerId)
					.. " liveBefore=" .. table.concat(liveIds, ","))
				if ok then
					-- Assault gun is aux: rides along to escort the main group but does not
					-- fill the group cap, so it is not a pending combat slot.
					ClaimSpawnSlot({ kind = "group", info = ag, slot = 1, aux = true })
				else
					Context.FailCooldown[ag.unit] = Elapsed()
				end
				UpdateUnitToSpawn(flags, Context.Purchase)
			end
		end
	end

	-- Support-vehicle keep-alive: guarantee these a real shot at the field (see
	-- SupportVehicleIntervalSec comment) instead of leaving them to compete for AuxPerCycle
	-- picks in the crowded generic aux pool. Same shape as the AT-rifle trickle above: attach
	-- to a group as an escort, only spawn when a group exists to follow.
	if Elapsed() - Context.LastSupportVehicleTime >= SupportVehicleIntervalSec * IntervalMult() and SpawnSlotFree() then
		Context.LastSupportVehicleTime = Elapsed()
		if LiveSupportVehicleCount() < SupportVehicleCap
		and OwnedSquadCount() < CurrentSquadCap() then
			local slot = GroupToFill()
			if not slot then
				for i = 1, MaxGroups do
					if Context.Groups[i] then slot = i; break end
				end
			end
			local g = slot and Context.Groups[slot]
			if g then
				local sv = GetSupportVehicleUnit()
				if sv then
					Context.SpawnInfo = sv
					local ok = SpawnUnit(sv, MaxSquadSize)
					print("[AISPAWN] SUPPORTVEH try=" .. tostring(sv.unit)
						.. " ok=" .. tostring(ok) .. " group=" .. tostring(slot))
					if ok then
						-- Support vehicle is aux: rides along to escort the platoon but does not
						-- fill the group cap, so it is not a pending combat slot.
						ClaimSpawnSlot({ kind = "group", info = sv, slot = slot, aux = true })
					else
						Context.FailCooldown[sv.unit] = Elapsed()
					end
					UpdateUnitToSpawn(flags, Context.Purchase)
				end
			end
		end
	end

	DeepStrikeTrickle(flags)

	for squadId in pairs(Context.FieldUnits) do
		if not BotApi.Scene:IsSquadExists(squadId) then
			local gi = Context.SquadGroup[squadId]
			if gi and Context.Groups[gi] then
				Context.Groups[gi].members[squadId] = nil
				if Context.Groups[gi].auxMembers then Context.Groups[gi].auxMembers[squadId] = nil end
			end
			Context.SquadGroup[squadId] = nil
			Context.FieldUnits[squadId] = nil
			Context.Cappers[squadId] = nil
			Context.CapperTarget[squadId] = nil
			Context.AirborneSquads[squadId] = nil
			Context.Guns[squadId] = nil
			Context.Tractors[squadId] = nil
		end
	end
	PruneGroups()

	for i, squad in pairs(BotApi.Scene.Squads) do
		if not Context.SquadTimers[squad] then
			local entry = Context.FieldUnits[squad]
			if not (entry and entry.class == UnitClass.Officer) then
				SetSquadOrder(CaptureFlag, squad, OrderRotationPeriod, flags) -- officers stay parked
			end
		end
	end
end

-- True if a flag (by name) is still worth attacking: it exists and is not already ours.
function FlagAttackable(flags, name)
	local flag = flags.byName[name]
	return flag ~= nil and flag.occupant ~= flags.team
end

-- True if we currently own this flag AND captured it within the last CaptureSettleSec
-- seconds (see the constant's comment). Requires the CURRENT occupant to still be us, not
-- just a recent-enough CapturedStamp -- a flag captured, then lost, then not yet recaptured
-- must not read as "settling" off a stale timestamp.
function FlagJustCaptured(flags, name)
	local stamp = Context.CapturedStamp[name]
	if not stamp or Elapsed() - stamp >= CaptureSettleSec then return false end
	local flag = flags.byName[name]
	return flag ~= nil and flag.occupant == flags.team
end

-- Squared distance from a flag's coords to the nearest flag our team currently owns.
-- nil when the flag has no coords or we own no coord-bearing flag (triggers legacy ordering).
function NearestOwnedDist(flags, label)
	if not (label and label.x) then return nil end
	local cached = flags.distances[label]
	if cached ~= nil then return cached or nil end
	local team = flags.team
	local best
	for _, flag in pairs(flags.list) do
		if flag.occupant == team then
			local o = Context.FlagLabel[flag.name]
			if o and o.x then
				local dx, dy = label.x - o.x, label.y - o.y
				local d = dx * dx + dy * dy
				if not best or d < best then best = d end
			end
		end
	end
	flags.distances[label] = best or false
	return best
end

-- Classify a flag into the attack tier ladder, or nil when it is not a valid
-- candidate (not enemy-held and not a recently-lost neutral).
-- Tier 1:   enemy holds/attacks an OWN-sector flag (home invaded).
-- Tier 2:   a mine + frontier + CONTESTED flag the enemy holds (our lane front).
-- Tier 2.5: a mine + CONTESTED flag in our lane whose frontier status is momentarily
--           unconfirmed (still ranked ahead of tier 3 so a frontier gap never sends the
--           group past the frontline at the enemy's OWN/base flag).
-- Tier 3:   every other enemy/attacked flag (expand).
local function ClassifyFlag(flags, name)
	local team, enemy = flags.team, flags.enemyTeam
	local flag = flags.byName[name]
	if not flag then return nil end
	-- Hold newly-won ground for CaptureSettleSec before it can be dropped as a target: an
	-- owned flag would otherwise fall straight through to nil below (neither held nor
	-- lostNeutral) the instant occupant flips, which is not proof the capture is secure (see
	-- CaptureSettleSec's comment). Same tier as an active frontier fight so this never loses
	-- out to a genuinely better candidate, but also never permanently outranks one.
	if FlagJustCaptured(flags, name) then return 2 end
	local held = flag.occupant == enemy
	local neutral = flag.occupant ~= team and flag.occupant ~= enemy
	local lostNeutral = neutral and Context.LostStamp[name] ~= nil
	local label = Context.FlagLabel[name] or {}
	local owner = Context.FlagOwner[name]
	-- Natural frontline: a frontier flag in our own lane is a group target whether the enemy
	-- holds it OR it is still neutral. This keeps groups fighting at the contested boundary
	-- instead of marching past a neutral center straight into the enemy base.
	if owner and owner.mine and label.sector == "CONTESTED" and (held or neutral) then
		if IsFrontier(flags, name) then return 2 end
		-- IsFrontier can go transiently false (a neighbor flag briefly recontested, or not
		-- yet registered right at match start) even though this is still our lane's own
		-- CONTESTED flag. Once we actually hold ground somewhere (HeldFlagCount() > 0 --
		-- true from t=0 in a real match, since home starts owned), rank this flag just
		-- behind a confirmed frontier flag but still strictly ahead of tier 3, so a
		-- momentary frontier gap never sends the group past the frontline straight at the
		-- enemy's OWN/base flag. Guarded on HeldFlagCount() so the all-neutral/nothing-
		-- captured-anywhere case still falls through to nil below, unchanged.
		if HeldFlagCount(flags) > 0 then return 2.5 end
	end
	-- Everything below is a recapture/deep target: the flag must be enemy-held or freshly lost.
	if not (held or lostNeutral) then return nil end
	if label.sector == "OWN" then
		-- First 4 minutes: groups do not pull back to recapture home flags; they push
		-- forward and leave home defense to cappers/defenders. After the grace, home
		-- recapture resumes at top priority.
		if Elapsed() < GroupHomeGraceSec then return nil end
		return 1
	end
	return 3
end

function FlagTier(flags, name)
	local tier = flags.tiers[name]
	if tier == nil then
		tier = ClassifyFlag(flags, name) or false -- false caches an ineligible flag
		flags.tiers[name] = tier
	end
	return tier or nil
end

-- The group's attack flag, by the FlagTier ladder over candidates, excluding excludeName and
-- (optionally) excludeName2 -- the stuck-timeout re-pick in UpdateGroupTargets passes both the
-- stuck flag AND the other group's target, so forcing group 1 off a stuck flag can never just
-- hand it group 2's own objective. Within a tier, lower key wins (tier 1/2 by lane axis, tier 3
-- by distance to our nearest owned flag, then recapture recency). Sets Context.LastPickTier for
-- logging. Returns nil only when no candidate exists.
function PickGroupTarget(flags, excludeName, excludeName2)
	local best
	for _, flag in pairs(flags.list) do
		local name = flag.name
		if name ~= excludeName and name ~= excludeName2 then
			local tier = FlagTier(flags, name)
			if tier then
				local label = Context.FlagLabel[name] or {}
				local key
				if tier == 1 or tier == 2 or tier == 2.5 then
					-- Within the frontier tier, contest enemy-held flags before advancing onto
					-- still-neutral ones (bias held ahead); ties break by axis (rear first).
					local heldHere = flag.occupant == flags.enemyTeam
					key = (heldHere and 0 or 1000) + (label.axis or 1)
				else
					local d = NearestOwnedDist(flags, label)
					if d then
						key = d
					else
						local stamp = Context.LostStamp[name]
						key = (stamp and -stamp or (1e9 - GetFlagPriority(flags, flag)))
					end
				end
				if not best or tier < best.tier
				   or (tier == best.tier and key < best.key)
				   or (tier == best.tier and key == best.key and FlagBefore(name, best.name)) then
					best = { name = name, tier = tier, key = key }
				end
			end
		end
	end
	Context.LastPickTier = best and best.tier
	return best and best.name
end

function CaptureFlag(squad, flags)
	-- Spawn and timer callbacks must see current ownership, even in the same quant.
	flags = flags or ReadFlags()
	-- Group members: attack the group's shared target (membership overrides class role).
	-- FlagJustCaptured also qualifies: a freshly-taken flag still orders the group there
	-- (the command holds/garrisons an owned flag, same mechanism defenders use) instead of
	-- going order-less for the rest of the settle window while UpdateGroupTargets keeps it
	-- as the group's target but CaptureFlag itself refuses to route to an owned flag.
	local gi = Context.SquadGroup[squad]
	if gi and Context.Groups[gi] and Context.Groups[gi].target
	   and (FlagAttackable(flags, Context.Groups[gi].target) or FlagJustCaptured(flags, Context.Groups[gi].target)) then
		BotApi.Commands:CaptureFlag(squad, Context.Groups[gi].target)
		return
	end
	-- Airborne deep-strike squads: drive at the deepest enemy base, then the main target.
	if Context.AirborneSquads[squad] then
		local name = DeepStrikeTarget(flags)
		local attack = name and FlagAttackable(flags, name)
		if attack then BotApi.Commands:CaptureFlag(squad, name) end
		-- In Conquest this is another squad, and it stands at the spawn: with nothing deep to attack it takes a flag as all others.
		if attack or not Context.StandIns then return end
	end
	-- Cappers chase neutral flags (trickle; never group members).
	if Context.Cappers[squad] then
		-- Stay committed to the current flag while it is still neutral (capture unfinished
		-- and not lost to the enemy), so a re-pick never pulls the capper off a flag it is
		-- mid-way through capping. FlagJustCaptured extends this past the occupant flip: the
		-- capper is the only thing garrisoning a flag it just took, so pulling it off
		-- immediately (occupant == team no longer reads as neutral) hands the enemy an
		-- undefended, barely-won flag back for free. Only actually moves on once the flag has
		-- been ours long enough to count as settled, lost again, or unset.
		local cur = Context.CapperTarget[squad]
		if cur and (FlagNeutralByName(flags, cur) or FlagJustCaptured(flags, cur)) then
			BotApi.Commands:CaptureFlag(squad, cur)
			return
		end
		local flag = GetFlagToCapture(flags, CapperFlagPriority)
		if flag then
			Context.CapperTarget[squad] = flag.name
			BotApi.Commands:CaptureFlag(squad, flag.name)
		end
		return
	end
	-- A gun with a crew keeps to one flag; a new one every few minutes would have the crew push it about all the time.
	if Context.Tractors[squad] then
		OrderTractor(flags, squad)
		return
	end
	local gunner = Context.FieldUnits[squad]
	if gunner and gunner.gun then
		OrderGun(flags, squad, gunner)
		return
	end
	-- Defenders (MG, AT, sniper, etc.) hold owned flags. Artillery uses a range-aware
	-- priority so each piece sits where its reach covers the contested center.
	if IsDefender(squad) then
		local entry = Context.FieldUnits[squad]
		if entry and entry.class == UnitClass.ArtilleryTank then
			-- Artillery holds the rearmost owned flag in its safe band, or stays parked
			-- at base (no order) when no held flag is both in range and far enough from
			-- enemy fire -- never advances into a position where it gets killed.
			local name = ArtilleryTargetFlag(flags, entry)
			if name then
				BotApi.Commands:CaptureFlag(squad, name)
			elseif Context.StandIns then
				local own = GetFlagToCapture(flags, HeldFlagPriority)
				if own and IsCapturedFlag(flags, flags.byName[own.name]) then BotApi.Commands:CaptureFlag(squad, own.name) end
			elseif not Context.FlagBases then
				-- RobZ Realism 2026-12-22: a map without flag data (flag_sectors.lua). The piece holds one of our own flags
				-- like the other defenders; before, it stood at the spawn for the whole match.
				local own = GetFlagToCapture(flags, DefenderFlagPriority)
				if own and IsCapturedFlag(flags, flags.byName[own.name]) then BotApi.Commands:CaptureFlag(squad, own.name) end
			end
			return
		end
		local flag = GetFlagToCapture(flags, DefenderFlagPriority)
		if flag then BotApi.Commands:CaptureFlag(squad, flag.name) end
		return
	end
	-- Fallback: best flag by priority.
	local flag = GetFlagToCapture(flags, GetFlagPriority)
	if flag then BotApi.Commands:CaptureFlag(squad, flag.name) end
end

function SetSquadOrder(order, squad, delay, flags)
	order(squad, flags)
	local setTimer = function(callback)
		Context.SquadTimers[squad] = BotApi.Events:SetQuantTimer(
			function()
				Context.SquadTimers[squad] = nil
				if BotApi.Scene:IsSquadExists(squad) then
					order(squad)
					callback(callback)
				end
			end, delay)
	end
	setTimer(setTimer)
end

function OnGameSpawn(args)
	-- PendingSpawn is the one descriptor we're waiting to confirm (see SpawnSlotFree/
	-- ClaimSpawnSlot): at most one Spawn() call is ever unconfirmed at a time, so this event
	-- IS that spawn. If PendingSpawn is nil, this GameSpawn was not one we issued (pre-placed
	-- garrison, or any other engine-driven spawn outside AttemptSpawn/the trickles) -- do NOT
	-- guess an identity for it from stale Context.SpawnInfo (that used to corrupt tier-ratio
	-- accounting: an untracked squad could get mislabeled as e.g. a light tank, permanently
	-- inflating GetFieldCounts().light and starving real light-tank picks in DecideTier). Leave
	-- it unclassified; it still gets a capture order below via the same path pre-placed
	-- garrison squads already use.
	local d = Context.PendingSpawn
	Context.PendingSpawn = nil
	-- RobZ Realism 2026-12-22: the game takes no new purchase while one is on its way, so a squad that comes while none is
	-- awaited, and after one was given up, is that one.
	if not d and Context.LastLost then
		d = Context.LastLost
		print("[AISPAWN] ALERT CARD_LATE unit=" .. tostring(d.info and d.info.unit) .. PidTag())
	end
	Context.LastLost = nil
	if d and d.info and d.card then CardArrived(d.info, d.card) end
	-- Cards of two squads: the second gun of a pair (GunPairs), the gun behind its tractor (GunTows). It comes right behind the
	-- first squad.
	if not d and Context.PairInfo and Context.PairQuant == Context.MatchQuants then
		d = { kind = "trickle", info = Context.PairInfo }
		if Context.PairTractor then
			local gun = { since = Elapsed(), towed = true, freeAt = Elapsed() + TowFreeSec }
			Context.Guns[args.squadId] = gun
			Context.FieldUnits[args.squadId] = d.info
			local flags = ReadFlags()
			OrderGun(flags, args.squadId, d.info)
			if gun.flag then
				Context.Tractors[Context.PairTractor] = { flag = gun.flag, till = Elapsed() + TowSec }
				OrderTractor(flags, Context.PairTractor)
			end
		end
		Context.PairInfo, Context.PairTractor = nil, nil
	elseif d and d.info and d.card and (GunPairs[d.card] or GunTows[d.card]) then
		Context.PairInfo, Context.PairQuant = d.info, Context.MatchQuants
		Context.PairTractor = nil
		if GunTows[d.card] then
			Context.PairTractor = args.squadId
			Context.Tractors[args.squadId] = { till = 0 }
			d = { kind = "trickle", info = { class = UnitClass.Support, unit = "tractor of " .. tostring(d.info.unit) } }
		end
	end
	local info = d and d.info
	print("[AISPAWN] CONFIRM squad=" .. tostring(args.squadId)
		.. " matched=" .. tostring(d ~= nil)
		.. " kind=" .. tostring(d and d.kind)
		.. " unit=" .. tostring(info and info.unit)
		.. " slot=" .. tostring(d and d.slot) .. PidTag())
	-- Clear the airborne/rare dedup flags now that the unit has physically spawned.
	Context.SpawnFlags.isAirborne = false
	Context.SpawnFlags.isRare = false
	if info then
		Context.FieldUnits[args.squadId] = info
		if info.class == UnitClass.Officer then Context.OfficerCame = Elapsed() end
		if info.class == UnitClass.Tank or info.class == UnitClass.HeavyTank then
			Context.ArmourSinceGun = true
		end
		if info.class == UnitClass.ArtilleryTank and info.assault then
			print("[AISPAWN] ASSAULTGUN_SPAWNED squad=" .. tostring(args.squadId)
				.. " unit=" .. tostring(info.unit)
				.. " pid=" .. tostring(BotApi.Instance.playerId))
		end
	end
	if d and d.kind == "capper" then
		Context.Cappers[args.squadId] = true
	elseif d and d.kind == "group" and d.slot and Context.Groups[d.slot] then
		local g = Context.Groups[d.slot]
		g.members[args.squadId] = true
		g.seeded = true
		Context.SquadGroup[args.squadId] = d.slot
		-- Aux members ride along (follow the group target) but do not occupy a combat slot,
		-- so they are tracked separately and never decrement the combat pending count.
		if d.aux then
			g.auxMembers = g.auxMembers or {}
			g.auxMembers[args.squadId] = true
		else
			g.pending = math.max(0, (g.pending or 0) - 1)
		end
	elseif d and d.kind == "airborne" then
		Context.AirborneSquads[args.squadId] = true
	end
	-- Officers stay parked at the spawn (they hold the unit cap); everyone else gets a
	-- capture order. Cappers rotate fast so they advance to the next flag after capping;
	-- everyone else uses the slow standard rotation.
	local entry = Context.FieldUnits[args.squadId]
	if not (entry and entry.class == UnitClass.Officer) then
		local period = Context.Cappers[args.squadId] and CapperRotationPeriod
			or entry and entry.gun and GunRotationPeriod or OrderRotationPeriod
		SetSquadOrder(CaptureFlag, args.squadId, period)
	end
end

BotApi.Events:Subscribe(BotApi.Events.GameStart, OnGameStart)
BotApi.Events:Subscribe(BotApi.Events.GameEnd, OnGameStop)
BotApi.Events:Subscribe(BotApi.Events.Quant, OnGameQuant)
BotApi.Events:Subscribe(BotApi.Events.GameSpawn, OnGameSpawn)
