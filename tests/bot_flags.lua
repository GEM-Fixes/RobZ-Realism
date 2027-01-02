-- From the repository root: lua tests/bot_flags.lua [path/to/original/bot.lua]
-- Lua 5.2+. The optional baseline runs against the same roster, clock and inputs.
local dir = "robz realism mod 1.31.0/resource/script/multiplayer/"
local current = dir .. "bot.lua"

local function game(script, n, team)
	local g = {board = {}, reads = 0, time = 1000, orders = {}, buys = {}, draws = 0}
	for i = 1, n do g.board[i] = {name = "f"..i, occupant = ""} end
	local scene = {Squads = {}}
	function scene:IsSquadExists(id) return self.Squads[id] ~= nil end
	setmetatable(scene, {__index = function(_, key)
		if key ~= "Flags" then return nil end
		g.reads = g.reads + 1
		local list = {}
		for i, f in ipairs(g.board) do
			-- Like AS64, return fresh objects with no element at index 1.
			list[i+1] = {name = f.name, occupant = f.occupant, x = f.x, y = f.y}
		end
		return list
	end})
	local events = {Subscribe = function() end, KillQuantTimer = function() end}
	function events:SetQuantTimer(fn) return fn end
	local commands = {}
	function commands:Income() return 1000 end
	function commands:EnemyHasTanks() return g.time % 7 < 4 end
	function commands:Spawn(unit, size)
		table.insert(g.buys, unit.."/"..size)
		return #g.buys % 5 ~= 0
	end
	function commands:CaptureFlag(id, name)
		assert(scene:IsSquadExists(id))
		table.insert(g.orders, id.."/"..name)
	end
	local instance = {team = team, enemyTeam = team == "a" and "b" or "a", teamSize = 3,
		army = team == "a" and "usa" or "ger", playerId = 4, hostId = 3}
	local env = setmetatable({
		BotApi = {Scene = scene, Events = events, Commands = commands, Instance = instance},
		print = function() end, io = {}, os = {time = function() return g.time end},
		math = setmetatable({}, {__index = math}),
	}, {__index = _G})
	env._G = env
	local seed
	function env.math.randomseed(value) seed = value end
	function env.math.random()
		g.draws = g.draws + 1
		seed = (seed * 16807) % 2147483647
		return seed / 2147483647
	end
	function env.require(name)
		return assert(loadfile(dir..name:match("[^/]+$")..".lua", "t", env))()
	end
	assert(loadfile(script, "t", env))()
	env.ReadMapName = function() if n == 11 then return "3v3_cirenaica" end end
	env.OnGameStart()
	g.bot, g.ctx, g.squads = env, env.Context, scene.Squads
	-- Inspect the decision without exposing test hooks in the mod.
	local track = env.TrackLostFlags
	function env.TrackLostFlags(flags)
		g.view = flags
		track(flags)
	end
	function g:tick()
		local before, map = self.reads, env.Context.MapName
		env.OnGameQuant()
		-- One read per quant. The one quant in which the bot sets another map name (CheckMap, MAP_UNSURE) reads the flags anew.
		if script == current and env.Context.MapName == map then assert(self.reads == before + 1, "expected one flag read per quant") end
	end
	return g
end

-- Fresh ownership even between callbacks with the same match clock.
local g = game(current, 3, "a")
local b, c = g.bot, g.ctx
g.board[1].occupant, g.board[2].occupant = "a", "b"
c.FlagLabel.f1 = {x = 0, y = 0, sector = "OWN"}
c.FlagLabel.f2 = {x = 3, y = 4, sector = "CONTESTED", nb = {"f1"}}
c.FlagOwner.f2 = {mine = true}
g:tick()
assert(b.FlagDeficit(g.view) == 0 and b.EnemyFlagPct(g.view) == 1/3)
assert(b.FlagTier(g.view, "f2") == 2 and b.NearestOwnedDist(g.view, c.FlagLabel.f2) == 25)
assert(b.NearestOwnedDist(g.view, c.FlagLabel.f1) == 0)
assert(b.NearestOwnedDist(g.view, c.FlagLabel.f3) == nil)
g.squads[9], c.Cappers[9] = 9, true
c.CapperTarget[9] = "f3"
g:tick()
assert(g.orders[#g.orders] == "9/f3")
g.board[3].occupant, g.board[1].occupant = "a", ""
c.FlagOwner.f2.mine = false -- leave f1 as the only legal destination
c.SquadTimers[9]()
c.FlagOwner.f2.mine = true
assert(g.orders[#g.orders] == "9/f1", "timer used stale flags")
g:tick()
assert(b.FlagTier(g.view, "f2") == 2.5 and b.NearestOwnedDist(g.view, c.FlagLabel.f2) == nil)
assert(g.view.distances[c.FlagLabel.f2] == false, "missing distance was not cached")
assert(b.FlagTier(g.view, "f3") == 2)
c.GameClock = 29
g:tick()
assert(b.FlagJustCaptured(g.view, "f3"))
c.GameClock = 30
g:tick()
assert(not b.FlagJustCaptured(g.view, "f3"))
c.GameClock = 239
g:tick()
assert(b.FlagTier(g.view, "f1") == nil and g.view.tiers.f1 == false)
c.GameClock = 240
g:tick()
assert(b.FlagTier(g.view, "f1") == 1)
g.board[3].name = "f1"
g:tick()
assert(b.FlagNeutralByName(g.view, "f1") and b.IsFrontier(g.view, "f2"))

-- Re-pick only after the timeout. Exclude both the old and the other group's target.
local stuck = game(current, 3, "a")
for _, f in ipairs(stuck.board) do f.occupant = "b" end
for i = 1, 2 do
	stuck.squads[i] = i
	stuck.ctx.SquadGroup[i] = i
	stuck.ctx.Groups[i] = {target = "f"..i, targetSince = 0,
		members = {[i] = true}, auxMembers = {}, pending = 0, size = 4}
end
stuck.ctx.GameClock = 480
stuck:tick()
assert(stuck.ctx.Groups[1].target == "f1")
stuck.ctx.GameClock = 481
stuck:tick()
assert(stuck.ctx.Groups[1].target == "f3" and stuck.ctx.Groups[2].target == "f1")
assert(stuck.orders[#stuck.orders - 1] == "1/f3" and stuck.orders[#stuck.orders] == "2/f1")

local empty = game(current, 0, "b")
empty:tick()
assert(empty.bot.FlagWinPct(empty.view) == 0 and empty.bot.EnemyFlagPct(empty.view) == 0)
assert(empty.bot.PickGroupTarget(empty.view) == nil)

-- A spawn between quants must not inherit the last quant's ownership.
local spawn = game(current, 2, "b")
spawn.board[1].occupant = "b"
spawn:tick()
spawn.squads[1] = 1
spawn.ctx.PendingSpawn = {kind = "capper"}
spawn.board[1].occupant, spawn.board[2].occupant = "", "b"
spawn.bot.OnGameSpawn({squadId = 1})
assert(spawn.orders[1] == "1/f1")

-- A card that is not on sale is answered with true and no squad. The bot then steps to the next card of the unit
-- (CardPlaces), keeps the one that arrives, and leaves out a unit none of whose cards arrives.
local names = game(current, 3, "a")
local onSale = {["unit_42"] = true}
names.bot.CardPlaces["unit_44"] = {"unit_44", "unit_43", "unit_42"}
names.bot.CardPlaces["gone_44"] = {"gone_44", "gone_43"}
names.bot.BotApi.Commands.Spawn = function(_, unit) table.insert(names.buys, unit) return true end
local function buy(info)
	local ctx = names.ctx
	for _ = 1, 9 do
		if not names.bot.UnitReady(info) then return false end
		assert(names.bot.SpawnUnit(info, 1))
		names.bot.ClaimSpawnSlot({kind = "trickle", info = info})
		assert(not names.bot.SpawnSlotFree(), "a second purchase while one is on its way")
		if onSale[ctx.AskedCard] then
			names.squads[1] = 1
			names.bot.OnGameSpawn({squadId = 1})
			return true
		end
		ctx.MatchQuants = ctx.PendingSpawnQuant + 21
		assert(names.bot.SpawnSlotFree(), "the spawn slot never came free")
	end
	error("the bot asks for cards without an end")
end
local renamed = {unit = "unit_44"}
assert(buy(renamed) and #names.buys == 3 and names.ctx.AskedCard == "unit_42")
assert(buy(renamed) and #names.buys == 4 and names.ctx.AskedCard == "unit_42", "a card that has arrived is kept")
local missing = {unit = "gone_44"}
assert(not buy(missing) and #names.buys == 6 and names.bot.CardOut(missing))
assert(not buy(missing) and #names.buys == 6, "a unit without a card is not asked for again")
assert(not names.bot.CardOut(renamed))

-- AS64's High Command says where the flags and the start points are. b attacks: the outposts first, the last position at the
-- far end only when one of them is taken. A flag of a field order that comes later gets its data too.
local order = game(current, 3, "b")
local where = {{x = 600, y = -3000}, {x = -400, y = -200}, {x = 0, y = 4000}}
for i, f in ipairs(order.board) do f.x, f.y, f.occupant = where[i].x, where[i].y, "a" end
rawset(order.bot.BotApi.Scene, "Starts", {{team = "a", x = 0, y = 9000}, {team = "b", x = -500, y = -9000}, {team = "b", x = 500, y = -9000}})
order.bot.UseMap("high_command/3v3_mud")
local label = order.ctx.FlagLabel
assert(label.f1.sector == "OWN" and label.f1.rank == 3 and label.f3.sector == "ENEMY" and label.f2.sector == "CONTESTED")
order.ctx.GameClock = 300
order:tick()
assert(order.bot.PickGroupTarget(order.view) == "f1", "the attackers do not begin with the nearest flag")
order.board[1].occupant = "b"
order:tick()
assert(order.bot.PickGroupTarget(order.view) == "f2")
order.board[4] = {name = "f4", occupant = "a", x = 900, y = 100}
order.bot.OnGameQuant() -- reads the flags once more for the new one
assert(label ~= order.ctx.FlagLabel and order.ctx.FlagLabel.f4.x == 900 and order.ctx.FlagOwner.f4)

local function run(script, n, team)
	local sim = game(script, n, team)
	local ctx, trace = sim.ctx, {}
	local id, startReads = 0, sim.reads
	for t = 1, 600 do
		sim.time = sim.time + 1
		if n > 0 then
			local flag = sim.board[(t * 7) % n + 1]
			flag.occupant = ({"a", "b", ""})[(t + math.floor(t / 4)) % 3 + 1]
		end
		sim:tick()
		if ctx.PendingSpawn then
			id = id + 1
			sim.squads[id] = id
			sim.bot.OnGameSpawn({squadId = id})
		end
		if t % 17 == 0 then
			for i = 1, id do
				if sim.squads[i] and ctx.SquadTimers[i] then ctx.SquadTimers[i]() end
			end
		end
		local main, sub = ctx.Groups[1], ctx.Groups[2]
		trace[t] = table.concat({tostring(main and main.target), tostring(sub and sub.target),
			tostring(ctx.LastPickTier), sim.draws, #sim.orders, #sim.buys}, ":")
	end
	assert(#sim.buys > 0 and (n == 0 or #sim.orders > 0))
	return table.concat(trace, "|"), table.concat(sim.orders, "|"), table.concat(sim.buys, "|"), sim.reads - startReads
end

for _, n in ipairs({0, 1, 3, 11, 17, 25}) do
	for _, team in ipairs({"a", "b"}) do
		local trace, orders, buys, reads = run(current, n, team)
		if arg[1] then
			local oldTrace, oldOrders, oldBuys, oldReads = run(arg[1], n, team)
			assert(reads < oldReads, "no reduction in engine reads")
			assert(trace == oldTrace and orders == oldOrders and buys == oldBuys, "decision mismatch "..n..team)
		end
	end
end
print("PASS bot flag snapshots and 7200 quants" .. (arg[1] and " against baseline" or ""))
