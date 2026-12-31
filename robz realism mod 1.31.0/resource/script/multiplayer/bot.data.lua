-- ====================================================================================================
-- RobZ Realism 1.31.0: integrated 2026-12-04 from another mod, with credit (credit.md section 4).
-- Owner 2026-12-04: "batch integrate just the non test lua scripts from here with credit"
-- Source mod: "AI Spawn Improved for RobZ 1.30.x" (mod.info Name), Steam Workshop id 3756666257,
--   author marcohwlam (LICENSE copyright line), made for RobZ 1.30.x on game 3.262.
--   mod.info: "Based on cbyyy2013 Better AI and frontlines AI concepts."
-- File taken: resource/script/multiplayer/bot.data.lua of that mod. Everything below this block is the source file
--   byte for byte, except: 38 unit names changed to the RobZ 1.31.0 buy card names (each line says what it was),
--   and the tables CardPlaces and CapperUnits above Purchases (RobZ Realism 2026-12-22).
-- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything":
--   6 more names changed (each line says what it was), 28 rows added for the new 1944-45 cards. The names of the other
--   year presets stand in CardPlaces.
-- 2026-12-23: two rows for the GAZ-AAA with DShK (rus, rus_guard).
-- 2026-12-24 owner: "If the AI can move it's cannons and they understand the ene system add cannons to robz bots as you
--   think is logical", "And the barrage stuff": towed cannons, howitzers and 8 cm mortars, the rows of class Cannon. Later the same day:
--   "Nothing should be left out for the bot": all other guns, with and without a tractor.
-- 2026-12-26 owner: "Do the buy menus and their parts": the year versions of the corrected cards stand in CardPlaces,
--   and 52 rows are new for squads that no list had before.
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
MaxSquadSize = 32
OrderRotationPeriod = 3 * 60 * 1000 -- 3 minutes in ms
FlagPriority = { Captured = 2, Enemy = 3, Neutral = 1 }
UnitClass = {
	Infantry      = "infantry",
	ATInfantry    = "at-infantry",
	Vehicle       = "vehicle",
	Tank          = "tank",
	AATank        = "aa-tank",
	ATTank        = "at-tank",
	HeavyTank     = "heavy-tank",
	ArtilleryTank = "artillery-tank",
	Sniper        = "sniper",
	Officer       = "officer",
	Airborne      = "airborne",
	Rare          = "rare",
	Howitzrer     = "howitzrer",
	MG            = "mg",
	Support       = "support",
	Mortar        = "mortar",
	Cannon        = "cannon", -- RobZ Realism 2026-12-24: towed guns, see TOWED GUNS in bot.lua
}

-- Wave phase config. `upto` is the exclusive upper time bound in seconds; the last
-- phase uses a huge bound. `targets` is the desired composition weight per tier;
-- only tiers listed participate. `waveMult` stretches the gap between waves as the match
-- matures (early 1.0, mid 1.5, late 2.25) so the bot banks MP for pricier units instead
-- of dribbling cheap ones to die. `squadCap` is the per-phase live-squad ceiling
-- (grows +2 per phase as the army gets pricier).
Phases = {
	{ name = "early", upto = 180,        targets = {                       light = 3, rifle = 3, smg = 1 }, budget = 14, waveMult = 1.0,  squadCap = 24, mainGroup = 4, subGroup = 3 },
	{ name = "mid",   upto = 480,        targets = {            medium = 2, light = 3, rifle = 1, smg = 1 }, budget = 22, waveMult = 1.5,  squadCap = 26, mainGroup = 5, subGroup = 4 },
	{ name = "late",  upto = 1000000000, targets = { heavy = 1, medium = 2, light = 2, rifle = 1, smg = 1 }, budget = 32, waveMult = 2.25, squadCap = 28, mainGroup = 6, subGroup = 4 },
}

-- Per-faction phase boundaries (seconds), anchored to real RobZ unlock times.
--   early -> mid = faction's first medium unlock.
--   mid   -> late = max(first HeavyTank-class unlock, first medium + 300s floor).
-- The 300s floor only binds eng (820 -> 1050) and rus (830 -> 1050), whose heavies
-- unlock right after their mediums. Japan has no HeavyTank unit, so its late anchors
-- to chi-to (1270) and its late composition drops the heavy tier (see lateTargets).
-- budget/waveMult/squadCap are NOT here; they stay shared on the global Phases template.
FactionPhases = {
	["eng"]       = { mid = 750, late = 1050 },
	-- ger/ger_ss/ger2: late medium target trimmed from the global 2 to 1 -- their FactionBias
	-- heavy floor (see FactionBias below) already pulls the spearhead toward heavy late, so
	-- the ratio's own medium weight is trimmed to match instead of double-counting armor lean.
	["ger"]       = { mid = 630, late = 1500,
	                  lateTargets = { heavy = 1, medium = 1, light = 2, rifle = 1, smg = 1 } },
	["ger_ss"]    = { mid = 630, late = 1500,
	                  lateTargets = { heavy = 1, medium = 1, light = 2, rifle = 1, smg = 1 } },
	["usa"]       = { mid = 530, late = 1200 },
	["rus"]       = { mid = 750, late = 1050 },
	["jap"]       = { mid = 580, late = 1270,
	                  lateTargets = { medium = 2, light = 2, rifle = 1, smg = 1 } },
	["ger2"]      = { mid = 630, late = 1750,
	                  lateTargets = { heavy = 1, medium = 1, light = 2, rifle = 1, smg = 1 } },
	["rus_guard"] = { mid = 750, late = 1232 },
	["axis_minor"] = { mid = 650, late = 1500,
	                   lateTargets = { medium = 2, light = 2, rifle = 1, smg = 1 } },
}

-- Per-faction minimum-count floor: a category short-circuits DecideTier (tier categories) or
-- an interval cooldown (artillery/mortar/attank/sniper via TryCappedTrickle, mg via the
-- DEFENDER call site) once the field's live count for that category drops below this value.
-- Categories omitted default to 0 (no floor, unchanged behavior). Categories: heavy | medium |
-- light | rifle | smg | artillery | mortar | attank | mg | sniper. Values are grounded in
-- each faction's real-world doctrine -- see
-- docs/superpowers/specs/2026-07-06-faction-composition-bias-design.md for the rationale
-- behind each entry.
--
-- FactionBias[army] is keyed by phase name first ({early={cat=N,...}, mid={...}, late={...}},
-- resolved by BiasFloor in bot.lua), so a faction can bias a *different* category per phase --
-- not just a bigger floor on the same one -- as its real-world doctrine evolved over the war.
-- A phase with no entry for a faction floors every category 0 (no-op; matches pre-feature
-- behavior). Doctrines that hold from the opening minutes (mechanized infantry, infiltration,
-- assault-infantry waves, defensive attrition) repeat the same category every phase. Doctrines
-- that intensified or picked up a second arm as the match/war matured (armor spearhead gaining
-- heavy tanks, artillery mass-fire buildup, Guards absorbing mass-produced mediums alongside
-- their heavies) add or escalate a category from mid into late.
FactionBias = {
	-- Blitzkrieg armor spearhead: medium from mid, heavy (Tiger/Panther-class) takes over the
	-- spearhead role late. MG42 teams anchoring the advance from the opening minutes.
	ger = {
		early = { mg = 1 },
		mid   = { medium = 1 },
		late  = { heavy = 1 },
	},
	-- Panzergrenadier mechanized infantry early; StuG/Hetzer/Jagdpanzer tank destroyers backing
	-- the infantry from mid (SS Panzerjäger doctrine); late-war SS divisions traded that
	-- mechanized mass for concentrated heavy armor (Tiger/King Tiger battalions).
	ger_ss = {
		early = { light = 1 },
		mid   = { attank = 1 },
		late  = { heavy = 1 },
	},
	-- Ostfront defensive infantry attrition early; reinforced with medium armor once it
	-- unlocks at the mid boundary, then scarce heavy armor (Tiger II) piecemeal late.
	ger2 = {
		early = { rifle = 1 },
		mid   = { medium = 1 },
		late  = { heavy = 1 },
	},
	-- King of Battle: US mass/TOT artillery fire support, sustained from mid.
	usa = {
		mid  = { artillery = 1 },
		late = { artillery = 1 },
	},
	-- PPSh assault infantry ("tommy gunner") waves early/mid, backed by Soviet sniper doctrine
	-- (Lyudmila Pavlichenko-style marksmanship training) from the opening minutes; Deep Battle
	-- doctrine's massed T-34 armor sweeps join from mid. Late-war, doctrine shifts to massed
	-- artillery preparation (Katyusha/ISU-152 fire support) ahead of the armor.
	rus = {
		early = { smg = 1, sniper = 1 },
		mid   = { smg = 1, medium = 1 },
		late  = { medium = 1, artillery = 1 },
	},
	-- Guards' elite marksmanship training from the opening minutes; Guards artillery support
	-- (Katyusha/lend-lease M7) from mid; by late-war T-34-85 mass production also reaches
	-- Guards formations alongside their IS-series heavies.
	rus_guard = {
		early = { sniper = 1 },
		mid   = { artillery = 1 },
		late  = { heavy = 1 },
	},
	-- Infiltration/night-attack doctrine centered on light infantry weapons throughout;
	-- Ho-Ni/Ha-To self-propelled artillery support joins from mid.
	jap = {
		early = { mortar = 1 },
		mid   = { mortar = 1, artillery = 1 },
		late  = { mortar = 1, artillery = 1 },
	},
	-- Montgomery's "colossal cracks" -- heavy artillery preparation, sustained from mid;
	-- Churchill/Firefly heavy armor joins the set-piece assault late.
	eng = {
		mid  = { artillery = 1 },
		late = { artillery = 1, heavy = 1 },
	},
	-- Second-line coalition (BUL/HUN/ROM/FIN/ITA): broad infantry defense early; weak, late
	-- tanks are met with tank destroyers and AT infantry rather than a tank spearhead; Turan
	-- mediums join the sustained TD presence late. No heavy floor (only 2 rare captured heavies).
	axis_minor = {
		early = { rifle = 1 },
		mid   = { attank = 1 },
		late  = { attank = 1, medium = 1 },
	},
}

-- ====================================================================================================
-- CARDS OF A UNIT. RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic".
--
-- The left side is the unit name used in Purchases below. The right side says which buy cards stand for it, step by step:
--   { "a", "b" }   inside one step: cards that share one place in the buy menu. The game shows one of them, hides it after
--                  the purchase and shows the next one. The bot walks along in the same order.
--   next step      the card of an earlier or later year. It is used only when no card of the step before is sold in the
--                  chosen year (example: Panzer IV H, in 1942 the Panzer IV G, in 1941 the Panzer IV E).
-- A unit without a line here has one card with its own name. Before this table the bot asked for the first card only: it
-- bought each main tank once per match, and in the presets 41, 42, 43 and 45 it asked for cards that are not sold there.
-- All names are checked against the buy lists by build/offgame/groups/bots.js.
-- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything": the names of that change
-- (first written as `also` lists in the rows of Purchases) stand here too, one table for everything (joined 2026-12-23).
-- Without a line on purpose: hero cards.
-- 2026-12-24: towed guns have lines too. Was: left out, because bots placed them once and left them.
-- ====================================================================================================
CardPlaces = {
	-- ENGLAND
	["riflemans(eng)"]             = { "riflemans(eng)", "riflemans_44(eng)", "riflemans_43(eng)", "riflemans_42b(eng)", "riflemans_40(eng)" },
	["smgs(eng)"]                  = { "smgs(eng)", "smgs_42(eng)", "smgs_40(eng)" },
	["elites(eng)"]                = { "elites(eng)", "elites_43(eng)", "elites_40(eng)" },
	["mgs2(eng)"]                  = { "mgs2(eng)", "mgs2_40(eng)" },
	["officers(eng)"]              = { { "officers(eng)", "officers_40(eng)" } },
	["riflemans2(eng)"]            = { "riflemans2(eng)", "riflemans2_40(eng)" },
	["m3_eng_single"]              = { "m3_eng_single", "m3_eng" },
	["universal_carrier_seq(eng)"] = { { "universal_carrier_seq(eng)", "universal_carrier_seqx2(eng)" }, "universal_carrier" },
	["mk7_43"]                     = { "mk7_43", "mk7" },
	["mk3_43"]                     = { "mk3_43", "mk3" },
	["mk4"]                        = { "mk4", "mk4_42" },
	["m10wolverine_eng"]          = { "m10wolverine_eng", "m10wolverine_eng_44" }, -- 2026-12-30 owner: "Check shells by year for every unit and split where needed": 1944 sells m10wolverine_eng_44
	["grant_m3"]                  = { "grant_m3", "grant_m3_44", "m3grant" },
	["cromwell_mk_iv_seq(eng)"]    = { { "cromwell_mk_iv_seq(eng)", "cromwell_mk_iv_seqx2(eng)" }, "cromwell_mk_iv", "m4a1_eng", "crusaderii" },
	["m4a1_76w_eng"]               = { "m4a1_76w_eng", "m4a1_eng", "crusaderii" },
	["qf2"]                        = { "qf2", "qf2_40" },
	["qf6"]                        = { "qf6", "qf6_43", "qf6_42" },
	["qf17"] = { "qf17", "qf17_43" },
	["pdr25"]                      = { "pdr25", "how_b(eng)" },
	["3.7_towed"]                  = { "3.7_towed", "3.7_towed_43", "3.7_towed_44", "how_aa(eng)" },
	["bl45_towed"]                 = { "bl45_towed", "bl45(eng)" },
	["bl6_towed"]                  = { "bl6_towed", "how_a(eng)" },
	["long_tom_towed_eng"]         = { "long_tom_towed_eng", "long_tom(eng)" },
	["bl72_towed"]                 = { "bl72_towed", "bl72(eng)" },
	["land_mattress(eng)"]         = { "land_mattress(eng)", "land_mattress" },
	["riflemans_at(eng)"] = { "riflemans_at(eng)", "riflemans_at_43(eng)" },
	["riflemans_scot(eng)"] = { "riflemans_scot(eng)", "riflemans_scot_44(eng)", "riflemans_scot_41(eng)" },
	["pioneers(eng)"] = { "pioneers(eng)", "pioneers_44(eng)", "pioneers_43(eng)", "pioneers_41(eng)" },
	["stormtroopers(eng)"] = { "stormtroopers(eng)", "stormtroopers_43(eng)", "stormtroopers_42(eng)" },
	["paratroopers(eng)"] = { "paratroopers(eng)", "paratroopers_42(eng)" },
	["mech_rifles(eng)"] = { "mech_rifles(eng)", "mech_rifles_44(eng)", "mech_rifles_41(eng)" },
	["stormtrooper5(eng)"] = { "stormtrooper5(eng)", "stormtrooper5_43(eng)" },
	["airlanding(eng)"] = { "airlanding(eng)", "airlanding_43(eng)" },
	["paratroopers_drop(eng)"] = { "paratroopers_drop(eng)", "paratroopers_drop_42(eng)" },
	["stormtroopers_drop(eng)"] = { "stormtroopers_drop(eng)", "stormtroopers_drop_43(eng)" },

	-- GERMANY
	["grenadiers_44(ger)"]        = { "grenadiers_44(ger)", "grenadiers_45(ger)", "grenadiers_44_44(ger)", "grenadiers_43(ger)", "grenadiers_42(ger)", "grenadiers_40(ger)" },
	["fusiliers_44(ger)"]         = { "fusiliers_44(ger)", "fusiliers_44_44(ger)", "fusiliers_43(ger)", "fusiliers_42(ger)", "fusiliers_40(ger)" },
	["jagers_44(ger)"]            = { "jagers_44(ger)", "jagers_43(ger)", "jagers_42(ger)" },
	["elites_44(ger)"]            = { "elites_44(ger)", "elites_43(ger)", "elites_42(ger)", "elites_41(ger)" },
	["stormtroopers_44(ger)"]     = { "stormtroopers_44(ger)", "stormtroopers_43(ger)", "stormtroopers_42(ger)", "stormtroopers_41(ger)" },
	["gebirgsjager_44(ger)"]      = { "gebirgsjager_44(ger)", "gebirgsjager_44_44(ger)", "gebirgsjager_43(ger)", "gebirgsjager_42(ger)", "gebirgsjager_41(ger)" },
	["grenadiers_elite(ger)"]     = { "grenadiers_elite(ger)", "grenadiers_elite_44(ger)", "grenadiers_elite_43(ger)" },
	["elites_44_drop(ger)"]       = { "elites_44_drop(ger)", "elites_43_drop(ger)", "elites_42_drop(ger)", "elites_41_drop(ger)" },
	["officers(ger)"]             = { { "officers(ger)", "officers_40(ger)" } },
	["np_sdkfz251_1_late_single"] = { "np_sdkfz251_1_late_single", "np_sdkfz251_1_late", "np_sdkfz251_1" },
	["pz2l"]                      = { "pz2l", "pz2f" },
	["pz3_m"]                     = { "pz3_m", "pz3j" },
	["pz3n"]                      = { "pz3n", "pz3n_42" },
	["kv85_guard"]                 = { "kv85_guard", "kv85_guard_43" },
	["is1_guard"]                  = { "is1_guard", "is1_guard_43" },
	["zis2_guard"]                 = { "zis2_guard", "zis2_guard_43" },
	["zis2_towed_guard"]           = { "zis2_towed_guard", "zis2_towed_guard_43" },
	["bt42"]                       = { "bt42", "bt42_42" },  -- 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed": the 1943 lists have cards of their own
	["pz4h_seq(ger)"]             = { { "pz4h_seq(ger)", "pz4h_seqx2(ger)" }, "pz4h", "pz4g_42", "pz4e" },
	["stug3g_seq(ger)"]           = { { "stug3g_seq(ger)", "stug3g_seqx2(ger)" }, "stug3g", "stug3f_8", "stug3e" },
	["marder_3m"]                 = { "marder_3m", "marder_3h" },
	["flammpz38(ger)"]            = { "flammpz38(ger)", "flammpz38" },
	["pz6e"]                      = { "pz6e", "pz6h" },
	["stug4g(ger)"]               = { "stug4g(ger)", "stug4g" },
	["pz5g"]                      = { "pz5g", "pz5a" },
	["pak36"]                      = { "pak36", "pak36_41" },
	["np_sdkfz251_9"]              = { "np_sdkfz251_9", "np_sdkfz251_9_43" },  -- 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed": the 1944 list has the card np_sdkfz251_9_43
	["np_pak40_seq(ger)"]          = { { "np_pak40_seq(ger)", "np_pak40_seqx2(ger)" }, "np_pak40" },
	["75mm_leig18_seq(ger)"]       = { { "75mm_leig18_seq(ger)", "75mm_leig18_seq2(ger)" }, "75mm_leig18" },
	["pzgren_pios(ger)"] = { "pzgren_pios(ger)", "pioneers_42(ger)", "pioneers_41(ger)" },
	["pzgren_mech(ger)"] = { "pzgren_mech(ger)", "pzgren_mech_43(ger)", "pzgren_mech_42(ger)", "pzgren_mech_41(ger)" },
	["dak_rifles_43(ger)"] = { "dak_rifles_43(ger)", "dak_rifles_42(ger)", "dak_rifles_41(ger)" },
	["lw_field_44(ger)"] = { "lw_field_44(ger)", "lw_field_42(ger)" },
	["lefh18"]                     = { "lefh18", "how_b(ger)" },
	["flak36a_towed"]              = { "flak36a_towed", "how_aa(ger)", "how_aa_2(ger)" },
	["sfh18_towed"]                = { "sfh18_towed", "how_a(ger)" },
	["morser18"]                   = { "morser18", "morser18(ger)" },
	["pak43_towed"]                = { "pak43_towed", "pak43" },
	["volksgrens(ger)"] = { "volksgrens(ger)", "volksgrens_44(ger)" },
	["volksgrens_sturm(ger)"] = { "volksgrens_sturm(ger)", "volksgrens_sturm_45(ger)", "volksgrens_sturm_44(ger)" },
	["sturmgrens_44(ger)"] = { "sturmgrens_44(ger)", "sturmgrens_44_44(ger)" },
	["sturmgrens_44_mech(ger)"] = { "sturmgrens_44_mech(ger)", "sturmgrens_44_mech_44(ger)" },
	["volksgrens_heavy(ger)"] = { "volksgrens_heavy(ger)", "volksgrens_heavy_44(ger)" },
	["security_division_captured(ger)"] = { "security_division_captured(ger)", "security_division(ger)" },
	["motorized_panzergrenadier_44(ger)"] = { "motorized_panzergrenadier_44(ger)", "motorized_panzergrenadier(ger)" },
	["fallschirm_pioneer_44(ger)"] = { "fallschirm_pioneer_44(ger)", "fallschirm_pioneer_42(ger)", "fallschirm_pioneer(ger)" },

	-- GERMANY SS
	["grenadiers_44(ger_ss)"]    = { "grenadiers_44(ger_ss)", "grenadiers_44_44(ger_ss)", "grenadiers_43(ger_ss)", "grenadiers_42(ger_ss)", "grenadiers_41(ger_ss)" },
	["pzgrens_44(ger_ss)"]       = { "pzgrens_44(ger_ss)", "pzgrens_44_44(ger_ss)", "pzgrens_43(ger_ss)", "pzgrens_42(ger_ss)", "pzgrens_41(ger_ss)" },
	["gebirgs_44(ger_ss)"]       = { "gebirgs_44(ger_ss)", "gebirgs_43(ger_ss)", "gebirgs_42(ger_ss)" },
	["lssah_pzgrens_44(ger_ss)"] = { "lssah_pzgrens_44(ger_ss)", "lssah_pzgrens_44_44(ger_ss)", "lssah_pzgrens_43(ger_ss)", "lssah_pzgrens_42(ger_ss)", "lssah_pzgrens_41(ger_ss)" },
	["tk_pzgrens_44(ger_ss)"]    = { "tk_pzgrens_44(ger_ss)", "tk_pzgrens_44_44(ger_ss)", "tk_pzgrens_43(ger_ss)", "tk_pzgrens_42(ger_ss)", "tk_pzgrens_41(ger_ss)" },
	["officers(ger_ss)"]         = { { "officers(ger_ss)", "officers_40(ger_ss)" } },
	["sdkfz251_1_ss(ger_ss)"]    = { "sdkfz251_1_ss(ger_ss)", "np_sdkfz251_1_ss(ger_ss)" },
	["pz2l_ss(ger_ss)"]          = { "pz2l_ss(ger_ss)", "pz2f_ss(ger_ss)" },
	["pz3_m_ss"]                 = { "pz3_m_ss", "pz3j_ss(ger_ss)" },
	["pz4g_ss"]                  = { "pz4g_ss", "pz4j_ss(ger_ss)", "pz4h_ss(ger_ss)", "pz4g_42_ss(ger_ss)", "pz4e_ss(ger_ss)" },
	["pz5a_ss(ger_ss)"]          = { "pz5a_ss(ger_ss)", "pz5g_ss(ger_ss)" },
	["pz6h_ss(ger_ss)"]          = { "pz6h_ss(ger_ss)", "pz6e_ss(ger_ss)" },
	["stug4g_ss(ger_ss)"]        = { "stug4g_ss(ger_ss)", "stug3g_ss(ger_ss)", "stug3f_8_ss(ger_ss)", "stug3e_ss(ger_ss)" },
	["stug3f_ss(ger_ss)"]        = { "stug3f_ss(ger_ss)", "stug3g_ss(ger_ss)", "stug3e_ss(ger_ss)" },
	["marder_3m_ss"]             = { "marder_3m_ss", "marder_3h_ss(ger_ss)" },
	["np_pak40_ss(ger_ss)"]        = { { "np_pak40_ss(ger_ss)", "np_pak40_ssx2(ger_ss)" } },
	["lefh18_ss(ger_ss)"]          = { "lefh18_ss(ger_ss)", "how_b(ger_ss)" },
	["sturmpios(ger_ss)"] = { "sturmpios(ger_ss)", "pioneers_42(ger_ss)", "pioneers_41(ger_ss)" },
	["dr_pzgrens_44(ger_ss)"] = { "dr_pzgrens_44(ger_ss)", "dr_pzgrens_44_44(ger_ss)", "dr_pzgrens_43(ger_ss)", "dr_pzgrens_42(ger_ss)", "dr_pzgrens_41(ger_ss)" },
	["flak36a_towed_ss"]           = { "flak36a_towed_ss", "how_aa(ger_ss)" },
	["flak18a_towed_ss"]           = { "flak18a_towed_ss", "flak18a_ss(ger_ss)" },
	["sfh18_towed_ss"]             = { "sfh18_towed_ss", "how_a(ger_ss)" },
	["np_sdkfz251_9_ss(ger_ss)"]    = { "np_sdkfz251_9_ss(ger_ss)", "np_sdkfz251_9_43_ss(ger_ss)" },  -- 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed"
	["morser18_ss"]                = { "morser18_ss", "morser18(ger_ss)" },
	["pak44_towed_ss"]             = { "pak44_towed_ss", "pak44_ss(ger_ss)" },
	["sturmgrens(ger_ss)"] = { "sturmgrens(ger_ss)", "sturmgrens_44(ger_ss)" },
	["pzgren_mech(ger_ss)"] = { "pzgren_mech(ger_ss)", "pzgren_mech_44(ger_ss)" },
	["lssah_mech(ger_ss)"] = { "lssah_mech(ger_ss)", "lssah_mech_44(ger_ss)" },

	-- OSTFRONT
	["officers(ger2)"] = { { "officers(ger2)", "officers_40(ger2)" } },
	["riflemans(ger2)"] = { "riflemans(ger2)", "riflemans_44(ger2)" },
	["smgs(ger2)"] = { "smgs(ger2)", "smgs_45(ger2)", "smgs_44(ger2)" },
	["home_guards(ger2)"] = { "home_guards(ger2)", "home_guards_sb(ger2)", "home_guards_44(ger2)" },
	["home_guards2(ger2)"] = { "home_guards2(ger2)", "home_guards2_sb(ger2)", "home_guards2_44(ger2)" },
	["elites(ger2)"] = { "elites(ger2)", "elites_45(ger2)", "elites_44(ger2)" },
	["stormtroopers(ger2)"] = { "stormtroopers(ger2)", "stormtroopers_45(ger2)", "stormtroopers_44(ger2)" },
	["elites_para(ger2)"] = { "elites_para(ger2)", "elites_para_44(ger2)" },
	["volksgrens(ger2)"] = { "volksgrens(ger2)", "volksgrens_44(ger2)" },
	["pzkpfw756"] = { "pzkpfw756", "pzkpfw756_43" }, -- 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed"
	["volksgrens_sturm(ger2)"] = { "volksgrens_sturm(ger2)", "volksgrens_sturm_44(ger2)" },

	-- UNITED STATES
	["officers(usa)"]    = { { "officers(usa)", "officers_40(usa)" } },
	["m3_seq(usa)"]      = { { "m3_seq(usa)", "m3_seqx2(usa)" }, "m3_usa" },
	["m4a3_75_seq(usa)"] = { { "m4a3_75_seq(usa)", "m4a3_75_seqx2(usa)" }, "m4sherman", "m4a1" },
	["m4a3e8_seq(usa)"]  = { { "m4a3e8_seq(usa)", "m4a3e8_seqx2(usa)" }, "m4sherman" },
	["m10wolverine"]     = { "m10wolverine", "m10wolverine_42" },
	-- 2026-12-30 owner: "Check shells by year for every unit and split where needed": the vehicles, guns and squads of one year
	["m36"]              = { "m36", "m36_44" },
	["m1_57mm"]          = { "m1_57mm", "m1_57mm_43" },
	["60mm_brandt_usa"]  = { "60mm_brandt_usa", "60mm_brandt_usa_43" },
	["mechanized_light_machine_gun(usa)"] = { "mechanized_light_machine_gun(usa)", "mechanized_light_machine_gun_43(usa)" },
	["mechanized_combat_engineer(usa)"]   = { "mechanized_combat_engineer(usa)", "mechanized_combat_engineer_43(usa)" },
	["m2a1l"]                      = { "m2a1l", "how_b(usa)" },
	["bofors"]                     = { "bofors", "how_aa(usa)" },
	["m114_towed"]                 = { "m114_towed", "how_a(usa)" },
	["longtom_155mm_towed"]        = { "longtom_155mm_towed", "longtom_155mm(usa)" },
	["m115_towed"]                 = { "m115_towed", "m115(usa)" },
	["riflemans(usa)"] = { "riflemans(usa)", "riflemans_43(usa)" },
	["smgs(usa)"] = { "smgs(usa)", "smgs_44(usa)", "smgs_43(usa)" },
	["engineers(usa)"] = { "engineers(usa)", "engineers_43(usa)", "engineers_42(usa)" },
	["bazookers(usa)"] = { "bazookers(usa)", "bazookers_45(usa)", "bazookers_43(usa)" },
	["snipers(usa)"] = { "snipers(usa)", "snipers_42(usa)" },
	["elites(usa)"] = { "elites(usa)", "elites_43(usa)" },
	["elites_101st(usa)"] = { "elites_101st(usa)", "elites_101st_45(usa)", "elites_101st_44(usa)" },
	["stormtroopers(usa)"] = { "stormtroopers(usa)", "stormtroopers_43(usa)" },
	["stormtroopers_heavy(usa)"] = { "stormtroopers_heavy(usa)", "stormtroopers_heavy_43(usa)" },
	["mech_armor_rifles(usa)"] = { "mech_armor_rifles(usa)", "mech_armor_rifles_43(usa)", "mech_armor_rifles_43b(usa)", "mech_armor_rifles_42(usa)" },
	["stormtrooper5(usa)"] = { "stormtrooper5(usa)", "stormtrooper5_43(usa)", "stormtrooper5_42(usa)" },
	["stormtrooper_at(usa)"] = { "stormtrooper_at(usa)", "stormtrooper_at_45(usa)" },
	["flamers(usa)"] = { "flamers(usa)", "flamers_43(usa)" },
	["elite3b(usa)"] = { "elite3b(usa)", "elite3b_42(usa)" },
	["mg2(usa)"] = { "mg2(usa)", "mg2_42(usa)" },
	["elites_drop(usa)"] = { "elites_drop(usa)", "elites_drop_43(usa)" },
	["elites_101st_drop(usa)"] = { "elites_101st_drop(usa)", "elites_101st_drop_45(usa)", "elites_101st_drop_44(usa)" },
	["paramarines_drop(usa)"] = { "paramarines_drop(usa)", "paramarines_drop_43(usa)" },
	["specialinf(usa)"] = { "specialinf(usa)", "specialinf_43(usa)", "specialinf_44(usa)" },
	["airborne_engineer_44(usa)"] = { "airborne_engineer_44(usa)", "airborne_engineer(usa)" },

	-- SOVIET UNION
	["riflemans(rus)"] = { { "riflemans(rus)", "riflemansv2(rus)", "riflemansv3(rus)", "riflemansv4(rus)", "riflemansv5(rus)" }, "riflemans_42(rus)", "riflemans_41(rus)" },
	["smgs(rus)"]      = { { "smgs(rus)", "smgsv2(rus)", "smgsv3(rus)", "smgsv4(rus)", "smgsv5(rus)" } },
	["at_rifles(rus)"] = { { "at_rifles(rus)", "at_riflesv2(rus)", "at_riflesv3(rus)", "at_riflesv4(rus)", "at_riflesv5(rus)" }, { "at_rifles_43(rus)", "at_riflesv2_43(rus)", "at_riflesv3_43(rus)", "at_riflesv4_43(rus)", "at_riflesv5_43(rus)" } },
	["elites(rus)"]    = { "elites(rus)", "elites_42(rus)", "elites_40(rus)" },
	["mgs2(rus)"]      = { "mgs2(rus)", "mgs2_41(rus)" },
	["officers(rus)"]  = { { "officers(rus)", "officers_40(rus)" } },
	["t34_2_seq(rus)"] = { { "t34_2_seq(rus)", "t34_2_seqx2(rus)" }, "t34_2", "t34_42", "t34_41" },
	["t34_3_seq(rus)"] = { { "t34_3_seq(rus)", "t34_3_seqx2(rus)" }, "t34_2", "t34_42", "t34_1" },
	["kv1"]            = { "kv1", "kv1_42", "kv1_41" },
	["kv1s"]           = { "kv1s", "kv1s_42" },
	["mk3_43(rus)"] = { "mk3_43(rus)", "mk3(rus)" },
	["is2_44"]         = { "is2_44", "is122" },
	["su76"]           = { "su76", "zis_30" },
	["m42"]                        = { "m42", "m37" },
	["zis3_seq(rus)"]              = { { "zis3_seq(rus)", "zis3_seqx2(rus)" }, "zis3", "zis3_42" },
	["m30_1938"]                   = { "m30_1938", "how_b(rus)" },
	["bm_37_seq(rus)"]             = { { "bm_37_seq(rus)", "bm_37_seqx2(rus)" }, "bm_37" },
	["k61(rus)"]                   = { "k61(rus)", "how_aa(rus)" },
	["riflemans_coat(rus)"] = { "riflemans_coat(rus)", "riflemans_coat_42(rus)" },
	["smgs_coat(rus)"] = { "smgs_coat_42(rus)", "smgs_coat_41(rus)" },
	["recons(rus)"] = { "recons(rus)", "recons_41(rus)", "recons_41_41(rus)" },
	["np_ml20_towed"]              = { "np_ml20_towed", "np_ml20(rus)" },
	["np_52k_43_towed"]            = { "np_52k_43_towed", "np_52k_43" },
	["d1_towed"]                   = { "d1_towed", "how_a(rus)" },
	["shock_assault(rus)"] = { "shock_assault(rus)", "shock_assault_43(rus)" },
	["bazookers(rus)"] = { "bazookers(rus)", "bazookers_44(rus)" },
	["shock_assault_mech(rus)"] = { "shock_assault_mech(rus)", "shock_assault_mech_43(rus)" },
	["flamers(rus)"] = { "flamers(rus)", "flamers_43(rus)", "flamers_41(rus)" },
	["paras_drop(rus)"] = { "paras_drop(rus)", "paras_drop_44(rus)", "paras_drop_43(rus)" },
	["sapper_42(rus)"] = { "sapper_42(rus)", "sapper(rus)" },
	["ptrd_at_rifle_43(rus)"] = { "ptrd_at_rifle_43(rus)", "ptrd_at_rifle(rus)" },

	-- SOVIET GUARDS
	["officers(rus_guard)"] = { { "officers(rus_guard)", "officers_40(rus_guard)" } },
	["t34_3_guard"]         = { "t34_3_guard", "t34_2_guard" },
	["mk4(rus_guard)"] = { "mk4(rus_guard)", "mk4_42(rus_guard)" },
	["at_rifles(rus_guard)"] = { "at_rifles(rus_guard)", "at_rifles_43(rus_guard)" },
	["bazookers(rus_guard)"] = { "bazookers(rus_guard)", "bazookers_44(rus_guard)" },
	["elite_guards(rus_guard)"] = { "elite_guards(rus_guard)", "elite_guards_44(rus_guard)" },
	["elite_guards_shock(rus_guard)"] = { "elite_guards_shock(rus_guard)", "elite_guards_shock_43(rus_guard)" },
	["guards_shock_assault(rus_guard)"] = { "guards_shock_assault(rus_guard)", "guards_shock_assault_43(rus_guard)" },
	["elite_guards_shock_assault(rus_guard)"] = { "elite_guards_shock_assault(rus_guard)", "elite_guards_shock_assault_43(rus_guard)" },

	-- JAPAN
	["riflemans2(jap)"]      = { "riflemans2(jap)", "riflemans2b(jap)" }, -- 2026-12-31 owner: "Fix all but the disabled maps": 1941 sells riflemans2b only; without it no soldier took empty flags
	["riflemans(jap)"]       = { { "riflemans(jap)", "riflemans_2(jap)", "riflemans_3(jap)", "riflemans_4(jap)" }, { "riflemans_44(jap)", "riflemans_2_44(jap)", "riflemans_3_44(jap)", "riflemans_4_44(jap)" }, { "riflemans_42(jap)", "riflemans_42_2(jap)", "riflemans_42_3(jap)", "riflemans_42_4(jap)" } },
	["riflemans_t96(jap)"]   = { { "riflemans_t96(jap)", "riflemans_t96_2(jap)", "riflemans_t96_3(jap)", "riflemans_t96_4(jap)" }, { "riflemans_t96_44(jap)", "riflemans_t96_2_44(jap)", "riflemans_t96_3_44(jap)", "riflemans_t96_4_44(jap)" }, { "riflemans_t96_42(jap)", "riflemans_t96_42_2(jap)", "riflemans_t96_42_3(jap)", "riflemans_t96_41(jap)", "riflemans_t96_42_2_41(jap)", "riflemans_t96_42_3_41(jap)", "riflemans_t96_42_4(jap)" } },
	["smgs(jap)"]            = { "smgs(jap)", "smgs_44(jap)", { "smgs_42_42(jap)", "smgs_42(jap)" } },
	["home_guards(jap)"]     = { "home_guards(jap)", "home_guards_44(jap)", "home_guards_42(jap)" },
	["elites(jap)"]          = { "elites(jap)", "elites_42(jap)", "elites_42_42(jap)" },
	["elites_takasago(jap)"] = { "elites_takasago(jap)", "elites_takasago_44(jap)", { "elites_42_takasago_42(jap)", "elites_42_takasago(jap)" } },
	["stormtroopers(jap)"]   = { "stormtroopers(jap)", "stormtroopers_45(jap)", "stormtroopers_44(jap)", "stormtroopers_42(jap)" },
	["elites_ig(jap)"]       = { "elites_ig(jap)", "elites_ig_44(jap)", { "elites_ig_42_42(jap)", "elites_ig_42(jap)" }, "elites_ig_41(jap)" },
	["elites_drop(jap)"]     = { "elites_drop(jap)", "elites_42_drop(jap)", "elites_42_drop_42(jap)" },
	["officers(jap)"]        = { { "officers(jap)", "officers_40(jap)" } },
	["ha-go_seq(jap)"]       = { { "ha-go_seq(jap)", "ha-go_seqx2(jap)" } },
	["type89mortarinf(jap)"] = { { "type89mortarinf(jap)", "type89mortarinfx2(jap)", "type89mortarinfx3(jap)", "type89mortarinfx4(jap)", "type89mortarinfx5(jap)", "type89mortarinf_41x2(jap)", "type89mortarinf_41x3(jap)", "type89mortarinf_41x4(jap)", "type89mortarinf_41x5(jap)" }, { "type89mortarinf_44(jap)", "type89mortarinf_44x2(jap)", "type89mortarinf_44x3(jap)", "type89mortarinf_44x4(jap)", "type89mortarinf_44x5(jap)" } },
	["at_rifles(jap)"] = { "at_rifles(jap)", "at_rifles_44(jap)" },
	["bazookers(jap)"] = { "bazookers(jap)", "bazookers_45(jap)", "bazookers_44(jap)" },
	["flamers(jap)"] = { "flamers(jap)", "flamers_44(jap)" },
	["mgs2(jap)"] = { "mgs2(jap)", "mgs2_44(jap)" },
	["mg3(jap)"] = { "mg3(jap)", "mg3_44(jap)" },
	["stormtrooper6(jap)"] = { "stormtrooper6(jap)", "stormtrooper6_41(jap)" },
	["jap_rifle_t11(jap)"] = { { "jap_rifle_t11(jap)", "jap_rifle_t11x2(jap)", "jap_rifle_t11x3(jap)", "jap_rifle_t11x4(jap)" } },

	-- AXIS MINOR
	["zb_24rifle(axis_minor)"] = { "zb_24rifle(axis_minor)", "zb_24rifle_45(axis_minor)" }, -- 2026-12-31 owner: "Fix all but the disabled maps": 1945 sells zb_24rifle_45; without it no soldier took empty flags
	["officer(axis_minor)"] = { { "officer(axis_minor)", "officers_40(axis_minor)" }, { "officer_45(axis_minor)", "officers_45(axis_minor)" } },
	["hungarian_rifles(axis_minor)"] = { "hungarian_rifles(axis_minor)", "hungarian_rifles_41(axis_minor)", "hungarian_rifles_41_41(axis_minor)" },
	["romanian_mountain(axis_minor)"] = { "romanian_mountain(axis_minor)", "romanian_mountain_41(axis_minor)" },
	["fin_infantry(axis_minor)"] = { "fin_infantry(axis_minor)", "fin_infantry_41(axis_minor)" },
	["m1139_seq"]           = { { "m1139_seq", "m1139_seqx2" } },
	["m7518_seq"]           = { { "m7518_seq", "m7518_seqx2" } },
	["resita_seq"]                 = { { "resita_seq", "resita_seqx2" } },
	["brixia45_seq"]               = { { "brixia45_seq", "brixia45_seqx2", "brixia45_seqx3" } },
	["Bulgarian_Infantry(axis_minor)"] = { "bulgarian_infantry(axis_minor)", "bulgarian_infantry_43(axis_minor)", "bulgarian_infantry_41(axis_minor)" },
	["romanian_rifle_squad(axis_minor)"] = { "romanian_rifle_squad(axis_minor)", "romanian_rifle_squad_42(axis_minor)", "romanian_rifle_squad_41(axis_minor)" },
	["Bersaglieri(axis_minor)"] = { "bersaglieri(axis_minor)", "bersaglieri_42(axis_minor)" },
	["Alpini(axis_minor)"] = { "alpini(axis_minor)", "alpini_41(axis_minor)" },
	["Paracadutisti(axis_minor)"] = { "paracadutisti(axis_minor)", "paracadutisti_44(axis_minor)", "paracadutisti_42(axis_minor)" },
	["fin_kaukopartio(axis_minor)"] = { "fin_kaukopartio(axis_minor)", "fin_kaukopartio_41(axis_minor)" },
	["fin_pioneer(axis_minor)"] = { "fin_pioneer(axis_minor)", "fin_pioneer_41(axis_minor)" },
	["Motorized_Hungarian_Rifles(axis_minor)"] = { "motorized_hungarian_rifles(axis_minor)", "motorized_hungarian_rifles_44(axis_minor)", "motorized_hungarian_rifles_42(axis_minor)" },
	["Bersaglieri_Mot(axis_minor)"] = { "bersaglieri_mot(axis_minor)", "bersaglieri_mot_43(axis_minor)", "bersaglieri_mot_41(axis_minor)" },
	["panzershreck(axis_minor)"] = { "panzershreck(axis_minor)", "panzershreck_44(axis_minor)" },
	["Boys_AT_Rifle(axis_minor)"] = { "boys_at_rifle(axis_minor)", "boys_at_rifle_41(axis_minor)" },
	["finnish_sniper(axis_minor)"] = { "finnish_sniper(axis_minor)", "finnish_sniper_45(axis_minor)" },
	["flamers(axis_minor)"] = { "flamers(axis_minor)", "flamers_45(axis_minor)" },
	["ita_infantry(axis_minor)"] = { "ita_infantry(axis_minor)", "ita_infantry_43(axis_minor)", "ita_infantry_41(axis_minor)" },
	["fin_jaeger_43(axis_minor)"] = { "fin_jaeger_43(axis_minor)", "fin_jaeger(axis_minor)" },
}

-- Units of one roster that sit in the same place of the buy menu use the same line, so the bot keeps one pointer for them.
CardPlaces["smgsv2(rus)"]            = CardPlaces["smgs(rus)"]
CardPlaces["smgsv3(rus)"]            = CardPlaces["smgs(rus)"]
CardPlaces["at_riflesv2(rus)"]       = CardPlaces["at_rifles(rus)"]
CardPlaces["type89mortarinfx2(jap)"] = CardPlaces["type89mortarinf(jap)"]

-- Cards that bring two towed guns at once. The bot asks for them as two squads and only while it has no such gun.
GunPairs = {
	["np_pak40_seqx2(ger)"]   = true,
	["np_pak40_ssx2(ger_ss)"] = true,
	["zis3_seqx2(rus)"]       = true,
	["bm_37_seqx2(rus)"]      = true,
	["resita_seqx2"]          = true,
}

-- Cards that bring a tractor with the gun behind it. The bot asks for them as two squads: the tractor drives to the flag, lets
-- the gun go there (robz_load.inc, {on move off} of the tractors) and drives back. 2026-12-24, all of them in the buy lists.
GunTows = {
	["155mm_mle1917"] = true, ["15_cm_sig33_towed"] = true, ["15_cm_sig33_towed_ss"] = true, ["25-pdr_towed"] = true,
	["2cm_flakvierling38_towed"] = true, ["2cm_flakvierling38_towed_ss"] = true, ["3.7_towed"] = true, ["3.7_towed_43"] = true, ["3.7_towed_44"] = true,
	["37mm_flak_36_towed"] = true, ["37mm_flak_36_towed_ger2"] = true, ["37mm_flak_36_towed_ss"] = true,
	["61k_towed_guard"] = true, ["61k_towed_rus"] = true, ["bl45_towed"] = true, ["bl6_towed"] = true, ["bl72_towed"] = true,
	["bofors_towed"] = true, ["bofors_towed_eng"] = true, ["bs3_towed"] = true, ["bs3_towed_guard"] = true,
	["cannone9053"] = true, ["d1_towed"] = true, ["d1_towed_guard"] = true, ["flak18a_towed_ss"] = true,
	["flak36a_fin"] = true, ["flak36a_towed"] = true, ["flak36a_towed_ss"] = true, ["flak36a_vet_towed_ger2"] = true,
	["how_pak3"] = true, ["land_mattress_towed"] = true, ["lefh18_towed_fin"] = true, ["lefh18_towed_hun"] = true, ["lefh18_towed"] = true, ["lefh18_towed_ger2"] = true,
	["lefh18_towed_ss"] = true, ["long_tom_towed_eng"] = true, ["longtom_155mm_towed"] = true,
	["longtom_155mm_vet_towed"] = true, ["m114_towed"] = true, ["m114_vet_towed"] = true, ["m115_towed"] = true,
	["m115_vet_towed"] = true, ["m2a1l_towed"] = true, ["m2a1l_vet_towed"] = true, ["m30_1938_towed"] = true,
	["m30_1938_towed_guard"] = true, ["morser18"] = true, ["morser18_ss"] = true, ["nebelwerfer41_towed"] = true,
	["nebelwerfer41_towed_ss"] = true, ["nebelwerfer42_towed"] = true, ["nebelwerfer42_towed_ss"] = true,
	["np_52k_43_towed"] = true, ["np_52k_43_towed_guard"] = true, ["np_m5cannon_towed"] = true, ["np_ml20_towed"] = true,
	["np_ml20_towed_guard"] = true, ["np_pak40_towed"] = true, ["np_pak40_towed_ss"] = true, ["obice14940"] = true,
	["obice210"] = true, ["pak43_towed"] = true, ["pak43_towed_hun"] = true, ["pak43_vet_towed_ger2"] = true,
	["pak44_towed_ss"] = true, ["qf17_towed"] = true, ["sfh18_towed"] = true, ["sfh18_towed_fin"] = true, ["sfh18_towed_ger2"] = true,
	["sfh18_towed_ss"] = true, ["t4_75mm_towed"] = true, ["t90_75m_towed"] = true, ["t91_105mm_towed"] = true,
	["t96_150mm_towed"] = true, ["type4_200mm_towed"] = true, ["type_89_towed"] = true, ["zis2_towed"] = true,
	["zis2_towed_guard"] = true, ["zis2_towed_guard_43"] = true, ["zis3_towed"] = true, ["zis3_towed_guard"] = true,
}

-- The single soldier that takes empty flags: "riflemans2(<army>)" in every army but this one, whose cards have their own
-- names. "zb_24rifle(axis_minor)" is one Romanian rifleman (11 MP), the like of the other armies' rifleman. Its card of 1945
-- and that of Japan of 1941 have their lines in CardPlaces.
-- Was "riflemans2(axis_minor)": no such card. The 1940 card of England, riflemans2_40(eng), has its line in CardPlaces.
CapperUnits = {
	["axis_minor"] = "zb_24rifle(axis_minor)",
}

Purchases = {

	-- Per-unit spawn-window fields: `unlock` = earliest elapsed seconds a unit may spawn;
	-- `retire` = elapsed seconds at which a unit drops from the pool (obsolete gun). Both are
	-- optional; omit for units that are eligible for the whole match. weight="medium" weak-gun
	-- tanks and open-top / gun-superseded tank destroyers (UnitClass.ATTank) carry `retire`:
	-- the tanks otherwise keep diluting the medium-armor pick share, and the TDs keep getting
	-- trickled onto the field long after their armored, better-gunned successor unlocked.
	-- RobZ Realism 2026-12-24: `gun` marks a gun with a crew: "at" (anti-tank) and "infantry" (direct fire) go to the held flag
	-- next to the front; "howitzer" and "mortar" to a held flag further back, from which `reach` (metres, the range of the
	-- weapon) covers the front. `unlock` of these rows is the first time the card can be bought.
	-- "aa" (light anti-aircraft guns) go to a held flag like the front guns, under their own cap. `slow` marks guns that the crew
	-- pushes at 1.5 to 3 km/h: without a tractor (GunTows) an anti-tank gun takes the rearmost held flag, a howitzer stays at the
	-- spawn and barrages from there, and none of them follows the front.
	-- `dear` marks guns of 450 MP and more: the bot saves for one of them now and then (SaveForGun).
	-- 2026-12-24 owner: "Nothing should be left out for the bot": every gun card of the buy lists is in (all but the hero cards).
	{--single full roster, infinite (category-driven selection)
		Repeat = 0,
		Units = {
			["eng"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="riflemans(eng)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="smgs(eng)", line=true, smg=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="riflemans_at(eng)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="riflemans_scot(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="pioneers(eng)", inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles(eng)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(eng)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(eng)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(eng)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites(eng)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="stormtroopers(eng)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="paratroopers(eng)", inf="rifle", elite=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="mech_rifles(eng)", mech=true,},
				{priority=1.5, class=UnitClass.ATInfantry, unit="stormtrooper5(eng)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="stormtrooper6(eng)",}, -- SAS Bren LMG team
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(eng)", flame=true,},
				-- 2026-12-31 owner: "Fix all but the disabled maps": was a row "riflemans_42(eng)" here. No year sells that card; the 1942
				-- section is riflemans_42b(eng), which stands in the line of riflemans(eng) in CardPlaces.
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_aus(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_nz(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_ind(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_gurkha(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_ffl(eng)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="airlanding(eng)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_pol(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="paratroopers_pol(eng)", inf="rifle", elite=true,},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.Infantry, unit="battalion_pioneer(eng)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="assault_pioneers(eng)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="desert_rifle(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="australian_jungle_rifle(eng)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="airborne_engineer(eng)", inf="rifle", elite=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="reconnaissance_assault(eng)", inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="parachute_piat_group(eng)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(eng)",},
				{priority=2.0, class=UnitClass.Airborne,   unit="paratroopers_drop(eng)",},
				{priority=1.5, class=UnitClass.Airborne,   unit="stormtroopers_drop(eng)",},
				{priority=1.5, class=UnitClass.Vehicle,    unit="m3_eng_single", unlock=240,},
				{priority=1.5, class=UnitClass.Vehicle,    unit="universal_carrier_seq(eng)", unlock=180,}, -- 2026-12-04 was "universal_carrier_seq": the 1.31.0 buy card is "universal_carrier_seq(eng)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Vehicle,    unit="churchill_kangaroo", unlock=750,},
				{priority=1.5, class=UnitClass.Tank,       unit="mk7_43",                min_income=1.0, unlock=300,}, -- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything": was "mk7", from 1943 the card is mk7_43; mk7 is the 1941-42 card; the 44-45 buy card is "mk7_43"
				{priority=1.5, class=UnitClass.Tank,       unit="m3stuart_eng",        min_income=1.0, unlock=460,},
				{priority=1.0, class=UnitClass.Tank,       unit="humber",              min_income=1.0, unlock=300,},
				{priority=1.0, class=UnitClass.Tank,       unit="staghound",       min_income=1.0, unlock=420,}, -- 2026-12-11 owner: "Remove the staghound sequence buy, convert it to one single buy at full price, remove its local text color": was "staghound_seq(eng)" (sequence card archived; the single buy card is "staghound"); before 2026-12-04 "staghound_seq"
				{priority=1.5, class=UnitClass.AATank,     unit="crusaderaa1",         min_income=1.5, unlock=550,},
				{priority=2.0, class=UnitClass.Tank,          unit="cromwell_mk_iv_seq(eng)",   min_income=1.5, unlock=750, retire=1130, weight="medium",}, -- 2026-12-04 was "cromwell_mk_iv_seq": the 1.31.0 buy card is "cromwell_mk_iv_seq(eng)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.0, class=UnitClass.Tank,       unit="m4a1_eng", min_income=1.5, unlock=750, retire=1130, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.Tank,       unit="m4a4", min_income=1.5, unlock=750, retire=1130, weight="medium",},
				{priority=1.0, class=UnitClass.Tank, unit="m4a2(eng)", min_income=1.5, unlock=750, retire=1130, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank, unit="m4sherman(eng)", min_income=1.5, unlock=750, retire=1130, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank, unit="mk6_42", min_income=1.5, unlock=560, retire=1130, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.8, class=UnitClass.Tank,       unit="grant_m3", min_income=1.5, unlock=680, retire=1130, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="mk3_43",                  min_income=1.5, unlock=480,}, -- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything": was "mk3", from 1943 the card is mk3_43; mk3 is the 1941-42 card; the 44-45 buy card is "mk3_43"
				{priority=1.5, class=UnitClass.Tank,          unit="cromwell_mk_vi",        min_income=1.5, unlock=750, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="m4a1_76w_eng",          min_income=1.5, unlock=1128, weight="medium",},
				{priority=1.0, class=UnitClass.Tank,          unit="cometa34",              min_income=2.0, unlock=1320, weight="medium",},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="mk4",                  min_income=2.0, min_team=1, unlock=820,},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="churchill_mk_vii",     min_income=2.0, min_team=1, unlock=1260,},
				{priority=1.0, class=UnitClass.HeavyTank,     unit="m4a4_firefly",         min_income=2.0, min_team=1, unlock=1781,},
				{priority=2.0, class=UnitClass.ATTank,        unit="m10wolverine_eng",     min_income=1.5, unlock=820, retire=1500,},
				{priority=1.5, class=UnitClass.ATTank,        unit="achilles",             min_income=1.5, unlock=1500,},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="m7_eng", min_income=2.0, min_team=1, unlock=900, arty="field",},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="bishop", min_income=2.0, min_team=1, unlock=900, arty="field",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="qf2", gun="at",},
				{priority=1.5, class=UnitClass.Cannon,     unit="qf6", gun="at", unlock=300,},
				{priority=0.5, class=UnitClass.Cannon,     unit="qf17", gun="at", unlock=900, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="m8_howitzer(eng)", gun="infantry", unlock=120,},
				{priority=1.0, class=UnitClass.Cannon,     unit="pdr25", gun="howitzer", reach=410, unlock=120,},
				{priority=0.8, class=UnitClass.Cannon,     unit="ml_3_inch_mk_ii", gun="mortar", reach=260, unlock=30,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.7, class=UnitClass.Cannon,     unit="3.7_towed", gun="at", unlock=900, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="qf17_towed", gun="at", unlock=900, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="oerlikon", gun="aa", unlock=150,},
				{priority=1.0, class=UnitClass.Cannon,     unit="bofors(eng)", gun="aa", unlock=70,},
				{priority=0.5, class=UnitClass.Cannon,     unit="bofors_towed_eng", gun="aa", unlock=240,},
				{priority=0.6, class=UnitClass.Cannon,     unit="bl45_towed", gun="howitzer", reach=600, unlock=900, dear=true,},
				{priority=0.6, class=UnitClass.Cannon,     unit="bl6_towed", gun="howitzer", reach=350, unlock=720, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="25-pdr_towed", gun="howitzer", reach=410, unlock=120, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="long_tom_towed_eng", gun="howitzer", reach=760, unlock=1200, slow=true, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="bl72_towed", gun="howitzer", reach=600, unlock=1200, slow=true, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="land_mattress(eng)", gun="howitzer", reach=315, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="land_mattress_towed", gun="howitzer", reach=315, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="4_2_inch_mk_ii", gun="mortar", reach=270, unlock=600, dear=true,},
			},
			["ger"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="volksgrens(ger)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="grenadiers_44(ger)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="volksgrens_sturm(ger)", line=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="fusiliers_44(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="jagers_44(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles(ger)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(ger)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(ger)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(ger)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites_44(ger)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="stormtroopers_44(ger)", smg=true, inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="sturmgrens_44(ger)", phase="mid", inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="sturmgrens_44_mech(ger)", mech=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="volksgrens_heavy(ger)", line=true, phase="early", inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="pzgren_pios(ger)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="gebirgsjager_44(ger)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="grenadiers_elite(ger)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="pzgren_mech(ger)", mech=true,},
				{priority=1.0, class=UnitClass.ATInfantry, unit="stormtrooper5(ger)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="fallschirm_mg(ger)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="gd_pzgren_mg(ger)",},
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(ger)", flame=true,},
				{priority=1.0, class=UnitClass.Infantry,   unit="krad_rifles(ger)", mech=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="dak_rifles_43(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="lw_field_44(ger)", line=true, inf="rifle",},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.Infantry, unit="security_division_captured(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="schutzen_truck(ger)", mech=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="motorized_panzergrenadier_44(ger)", mech=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="fallschirm_pioneer_44(ger)", inf="rifle", elite=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="eastern_battalion(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="volksgrenadier_support(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="landesschutzen(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="naval_infantry(ger)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="tank_destroyer_panzerschreck(ger)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(ger)",},
				{priority=3.0, class=UnitClass.Mortar    ,   unit="light_mortar_ger", unlock=30,},
				{priority=1.0, class=UnitClass.MG      ,   unit="fallschirm_mg_39(ger)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="stormtrooper6(ger)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="stormtrooper6_39(ger)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mg2(ger)",},
				{priority=2.0, class=UnitClass.Airborne,   unit="elites_44_drop(ger)",},
				{priority=1.5, class=UnitClass.Vehicle,    unit="np_sdkfz250_1", unlock=180,},
				{priority=1.5, class=UnitClass.Vehicle,    unit="np_sdkfz251_1_late_single", unlock=180,},
				-- support=true routes these three to the aux pool (bot.lua TierOf), where they
				-- compete purely by priority against ~7 duplicate MG entries + 3 AT entries above
				-- (each priority=1.0) plus sniper/flame, for only AuxPerCycle=2 picks per full
				-- ratio cycle. At the old priority=1.5 they were a small, easily-starved minority
				-- of that pool -- bumped to 2.5 (elite-infantry tier) so a support vehicle wins a
				-- meaningfully larger share of aux picks instead of reading as "never spawns".
				-- unlock times corrected to match the live mod's real .set data (were a flat
				-- 180s guess before; real unlock is per-unit and np_sdkfz234_3 in particular
				-- unlocks far later at 530s, not 180s).
				{priority=2.5, class=UnitClass.Vehicle,    unit="np_sdkfz250_10", unlock=240, support=true,},
				{priority=2.5, class=UnitClass.Vehicle,    unit="np_sdkfz251_9", unlock=370, support=true,},
				{priority=2.0, class=UnitClass.Vehicle, unit="np_sdkfz251_17", unlock=370, support=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.5, class=UnitClass.Vehicle,    unit="np_sdkfz234_3", unlock=530, support=true,},
				{priority=1.5, class=UnitClass.Tank,       unit="pz2l",               min_income=1.0, unlock=420,},
				{priority=1.5, class=UnitClass.Tank,       unit="sdkfz222",            min_income=1.0, unlock=380,},
				{priority=1.0, class=UnitClass.Tank, unit="np_sdkfz231", min_income=1.0, unlock=400,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank,       unit="np_sdkfz234_1",       min_income=1.0, unlock=420,},
				{priority=1.5, class=UnitClass.Tank,       unit="sdkfz234",            min_income=1.0, unlock=530,},
				{priority=1.0, class=UnitClass.Tank,       unit="pz3_m",               min_income=1.0, unlock=630, retire=950, weight="medium",},
				{priority=1.5, class=UnitClass.AATank,     unit="welberwind",          min_income=1.5, unlock=420,},
				{priority=1.0, class=UnitClass.AATank, unit="sdkfz7_2(ger)", min_income=1.5, unlock=530,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.0, class=UnitClass.Tank,          unit="pz4h_seq(ger)",             min_income=1.5, unlock=950, weight="medium",}, -- 2026-12-04 was "pz4h_seq": the 1.31.0 buy card is "pz4h_seq(ger)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Tank,       unit="pz4j", min_income=1.5, unlock=950, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.Tank,       unit="flammpz38(ger)", min_income=1.5, unlock=900, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="pz3n",                 min_income=1.5, unlock=630, retire=1300, weight="medium",},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="pz5g",                 min_income=2.0, min_team=1, unlock=1500,},
				{priority=1.0, class=UnitClass.HeavyTank,  unit="pz5a(ger)", min_income=2.0, min_team=1, unlock=1500,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.HeavyTank,     unit="pz6e",                 min_income=2.0, min_team=1, unlock=1752,},
				{priority=0.5, class=UnitClass.HeavyTank,     unit="sdkfz182b",            min_income=2.5, min_team=2, unlock=2160,},
				{priority=2.0, class=UnitClass.ATTank,        unit="stug3g_seq(ger)",           min_income=1.5, unlock=950,}, -- 2026-12-04 was "stug3g_seq": the 1.31.0 buy card is "stug3g_seq(ger)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.ATTank,     unit="stug4g(ger)", min_income=1.5, unlock=950,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.5, class=UnitClass.ATTank,        unit="hetzer",               min_income=1.5, unlock=880,},
				{priority=1.5, class=UnitClass.ATTank,        unit="marder_3m",            min_income=1.5, unlock=750, retire=880,},
				{priority=1.0, class=UnitClass.ATTank,        unit="marder_2",             min_income=1.5, unlock=750, retire=880,}, -- 2026-12-26 owner: "Update the marder, m10, and skink to robz standards"
				{priority=1.0, class=UnitClass.ATTank,        unit="jagdpanzer_iv",        min_income=2.0, unlock=1500,},
				{priority=1.0, class=UnitClass.ATTank,        unit="jagdpanther",          min_income=2.5, min_team=1, unlock=1998,},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="wespe", min_income=2.0, min_team=1, unlock=900, arty="field",},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="hummel", min_income=2.0, min_team=1, unlock=1200, arty="heavy",},
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="sdkfz4", min_income=2.0, min_team=1, unlock=1020, arty="rocket",},
				-- StuH42/Brummbär: close-support assault howitzers on a StuG/Panzer IV chassis.
				-- The mod's own .set groups these under a "medium" tank purchase button, but
				-- they are gun-howitzers, not line armor -- ArtilleryTank aux like the other
				-- self-propelled guns above, not a "medium" ratio-tier tank competing with
				-- pz3n/pz4h. assault=true: unlike wespe/hummel/sdkfz4 (indirect-fire, sit at a
				-- rear safe-band flag), these escort the main group and follow its target --
				-- direct-fire close support, not backline artillery. Excluded from GetArtyUnit
				-- (the backline trickle) and spawned instead via the assault-gun escort trickle.
				{priority=0.6, class=UnitClass.ArtilleryTank, unit="stuh42", min_income=1.5, min_team=1, unlock=880, arty="field", assault=true,},
				{priority=0.4, class=UnitClass.ArtilleryTank, unit="brummbar_early", min_income=2.0, min_team=1, unlock=1120, arty="heavy", assault=true,},
				{priority=1.0, class=UnitClass.AATank,        unit="ostwind",             min_income=1.5, unlock=550,},
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="pak36", gun="at",},
				{priority=1.5, class=UnitClass.Cannon,     unit="pak38", gun="at", unlock=150,},
				{priority=2.0, class=UnitClass.Cannon,     unit="np_pak40_seq(ger)", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="75mm_leig18_seq(ger)", gun="infantry", unlock=120,},
				{priority=1.0, class=UnitClass.Cannon,     unit="lefh18", gun="howitzer", reach=350, unlock=600,},
				{priority=0.4, class=UnitClass.Cannon,     unit="nebelwerfer41", gun="howitzer", reach=310, unlock=900, dear=true,},
				{priority=0.8, class=UnitClass.Cannon,     unit="sgrw_34_ger", gun="mortar", reach=255, unlock=30,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.7, class=UnitClass.Cannon,     unit="flak36a_towed", gun="at", unlock=900, slow=true, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="flak18a", gun="at", unlock=900, slow=true, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="pak43_towed", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="np_pak40_towed", gun="at", unlock=400, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="pak44", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="15_cm_sig33", gun="infantry", unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="15_cm_sig33_towed", gun="infantry", unlock=600, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="2cm_flak38", gun="aa", unlock=150,},
				{priority=1.0, class=UnitClass.Cannon,     unit="2cm_flakvierling38", gun="aa", unlock=150,},
				{priority=0.5, class=UnitClass.Cannon,     unit="2cm_flakvierling38_towed", gun="aa", unlock=180,},
				{priority=1.0, class=UnitClass.Cannon,     unit="37mm_flak_36", gun="aa", unlock=180,},
				{priority=0.5, class=UnitClass.Cannon,     unit="37mm_flak_36_towed", gun="aa", unlock=180,},
				{priority=0.6, class=UnitClass.Cannon,     unit="sfh18_towed", gun="howitzer", reach=440, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="morser18", gun="howitzer", reach=560, unlock=1200, slow=true, dear=true,},
				{priority=0.2, class=UnitClass.Cannon,     unit="karlthor", gun="howitzer", reach=260, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="nebelwerfer42", gun="howitzer", reach=230, unlock=900, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="nebelwerfer42_towed", gun="howitzer", reach=230, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="lefh18_towed", gun="howitzer", reach=350, unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="nebelwerfer41_towed", gun="howitzer", reach=310, unlock=1020, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="sgrw_42_ger", gun="mortar", reach=300, unlock=600, dear=true,},
			},
			["ger_ss"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="grenadiers_44(ger_ss)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="sturmgrens(ger_ss)", smg=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="pzgrens_44(ger_ss)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="gebirgs_44(ger_ss)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="kosaken_44(ger_ss)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles(ger_ss)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(ger_ss)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(ger_ss)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(ger_ss)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites_44(ger_ss)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="lssah_pzgrens_44(ger_ss)", inf="rifle", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="tk_pzgrens_44(ger_ss)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="sturmgrens_heavy(ger_ss)", inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="pzgren_mech(ger_ss)", mech=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="lssah_mech(ger_ss)", mech=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="gebirgs_cqc_44(ger_ss)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="sturmpios(ger_ss)", inf="smg",},
				{priority=1.0, class=UnitClass.MG      ,   unit="tk_pzgren_mg(ger_ss)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="lssah_pzgren_mg(ger_ss)",},
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(ger_ss)", flame=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="dr_pzgrens_44(ger_ss)", inf="rifle",},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.ATInfantry, unit="ss_panzerschreck_troop(ger_ss)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(ger_ss)",},
				{priority=3.0, class=UnitClass.Mortar    ,   unit="5_cm_granatwerfer_36_ss(ger_ss)", unlock=30,}, -- 2026-12-04 was "5_cm_granatwerfer_36_ss": the 1.31.0 buy card is "5_cm_granatwerfer_36_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.0, class=UnitClass.MG      ,   unit="lssah_pzgren_mg_39(ger_ss)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="tk_pzgren_mg_39(ger_ss)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mg2(ger_ss)",},
				{priority=2.0, class=UnitClass.Airborne,   unit="elites_44_drop(ger_ss)",},
				-- These four are "vs"/"vs_ss"-type entries in the mod's own vehicles_44.set: an
				-- empty vehicle shell plus a separate n(...)-count rider assignment, wrapped
				-- under an outer purchase button. ger's own vehicles_44.set defines the SAME
				-- ids (np_sdkfz250_1, np_sdkfz250_9, np_sdkfz251_9) as top-level "vs" buttons
				-- with no wrapper -- so for ger those bare ids ARE the button. For ger_ss the
				-- mod instead wraps them: `np_sdkfz250_1_ss` ("vs_ss" v1(np_sdkfz250_1) ...)
				-- is the real button; the bare id is only the v1() breed reference inside it.
				-- Spawning the bare id here created a crewless, orderless vehicle prop that
				-- never fired a squad GameSpawn confirmation -- confirmed via the CONFIRM/
				-- CLAIM diagnostics: every attempt at np_sdkfz250_1/sdkfz251_1_late_ss/
				-- np_sdkfz250_9 in a live match ended in SPAWN_LOST, 0 successful CONFIRMs.
				-- (np_sdkfz234_3/sdkfz222/pz2l are unaffected: their ger_ss buttons are "v_ss"
				-- type, which bakes crew into the SAME entry via n1/n2, same as tanks -- no
				-- wrapper, so the bare v1() id is directly spawnable there.)
				{priority=1.5, class=UnitClass.Vehicle,    unit="np_sdkfz250_1_ss(ger_ss)", unlock=180,}, -- 2026-12-04 was "np_sdkfz250_1_ss": the 1.31.0 buy card is "np_sdkfz250_1_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Vehicle,    unit="sdkfz251_1_ss(ger_ss)", unlock=180,}, -- 2026-12-04 was "sdkfz251_1_ss": the 1.31.0 buy card is "sdkfz251_1_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				-- np_sdkfz251_10_ss has no ger equivalent (ger's vehicles_44.set doesn't define
				-- this id at all) -- it's a ger_ss-only support gun-car, not an alternate name
				-- for one of the others above.
				{priority=2.5, class=UnitClass.Vehicle,    unit="np_sdkfz251_10_ss(ger_ss)", unlock=240, support=true,}, -- 2026-12-04 was "np_sdkfz251_10_ss": the 1.31.0 buy card is "np_sdkfz251_10_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=2.5, class=UnitClass.Vehicle,    unit="np_sdkfz250_9_ss(ger_ss)", unlock=320, support=true,}, -- 2026-12-04 was "np_sdkfz250_9_ss": the 1.31.0 buy card is "np_sdkfz250_9_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=2.5, class=UnitClass.Vehicle,    unit="np_sdkfz251_9_ss(ger_ss)", unlock=370, support=true,}, -- 2026-12-04 was "np_sdkfz251_9_ss": the 1.31.0 buy card is "np_sdkfz251_9_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=2.0, class=UnitClass.Vehicle, unit="np_sdkfz251_17_ss(ger_ss)", unlock=370, support=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.5, class=UnitClass.Vehicle,    unit="np_sdkfz234_3_ss(ger_ss)", unlock=530, support=true,}, -- 2026-12-04 was "np_sdkfz234_3_ss": the 1.31.0 buy card is "np_sdkfz234_3_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Tank,       unit="sdkfz234_ss(ger_ss)",         min_income=1.0, unlock=530,}, -- 2026-12-04 was "sdkfz234_ss": the 1.31.0 buy card is "sdkfz234_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Tank,       unit="pz2l_ss(ger_ss)",            min_income=1.0, unlock=420,}, -- 2026-12-04 was "pz2l_ss": the 1.31.0 buy card is "pz2l_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Tank,       unit="sdkfz222_ss",         min_income=1.0, unlock=380,},
				{priority=1.0, class=UnitClass.Tank,       unit="pz3_m_ss",            min_income=1.0, unlock=630, retire=830, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="pz3n_ss",              min_income=1.5, unlock=630, retire=1300, weight="medium",},
				{priority=1.5, class=UnitClass.AATank, unit="welberwind(ger_ss)", min_income=1.5, unlock=520,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.AATank, unit="ostwind(ger_ss)", min_income=1.5, unlock=580,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.0, class=UnitClass.Tank,          unit="pz4g_ss",              min_income=1.5, unlock=830, weight="medium",},
				{priority=1.5, class=UnitClass.Tank, unit="pz4h_ss(ger_ss)", min_income=1.5, unlock=950, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank,          unit="flammpz38_ss(ger_ss)",         min_income=1.5, unlock=900, weight="medium",}, -- 2026-12-04 was "flammpz38_ss": the 1.31.0 buy card is "flammpz38_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.HeavyTank,     unit="pz5a_ss(ger_ss)",              min_income=2.0, min_team=1, unlock=1750,}, -- 2026-12-04 was "pz5a_ss": the 1.31.0 buy card is "pz5a_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.0, class=UnitClass.HeavyTank, unit="pz5g_ss(ger_ss)", min_income=2.0, min_team=1, unlock=1750,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.HeavyTank,     unit="pz6h_ss(ger_ss)",              min_income=2.0, min_team=1, unlock=1500,}, -- 2026-12-04 was "pz6h_ss": the 1.31.0 buy card is "pz6h_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=0.5, class=UnitClass.HeavyTank,     unit="pz6bh_ss",             min_income=2.5, min_team=2, unlock=2160,},
				{priority=1.5, class=UnitClass.ATTank,        unit="hetzer_ss",            min_income=1.5, unlock=880,},
				{priority=1.5, class=UnitClass.ATTank,        unit="marder_3m_ss",         min_income=1.5, unlock=750, retire=830,},
				{priority=1.5, class=UnitClass.ATTank,        unit="stug3f_ss(ger_ss)",            min_income=1.0, unlock=830,}, -- 2026-12-04 was "stug3f_ss": the 1.31.0 buy card is "stug3f_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=2.0, class=UnitClass.ATTank,        unit="stug4g_ss(ger_ss)",            min_income=1.5, unlock=950,}, -- 2026-12-04 was "stug4g_ss": the 1.31.0 buy card is "stug4g_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.ATTank, unit="stug3g_ss(ger_ss)", min_income=1.5, unlock=950,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.5, class=UnitClass.ATTank,        unit="jagdpanzer_iv_l48_ss",    min_income=1.5, unlock=950,},
				{priority=1.0, class=UnitClass.ATTank,        unit="jagdpanzer_iv_ss",     min_income=2.0, unlock=1500,},
				{priority=1.0, class=UnitClass.ATTank,        unit="nashorn_ss",           min_income=2.0, min_team=1, unlock=1960,},
				{priority=1.0, class=UnitClass.ATTank,        unit="jagdpanther_ss",       min_income=2.5, min_team=1, unlock=1998,},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="wespe_ss(ger_ss)", min_income=2.0, min_team=1, unlock=900, arty="field",}, -- 2026-12-04 was "wespe_ss": the 1.31.0 buy card is "wespe_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="hummel_ss(ger_ss)", min_income=2.0, min_team=1, unlock=1200, arty="heavy",}, -- 2026-12-04 was "hummel_ss": the 1.31.0 buy card is "hummel_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="grille(ger_ss)", min_income=2.0, min_team=1, unlock=900, arty="heavy",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="sdkfz4_ss(ger_ss)", min_income=2.0, min_team=1, unlock=1020, arty="rocket",}, -- 2026-12-04 was "sdkfz4_ss": the 1.31.0 buy card is "sdkfz4_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				-- StuH42/Brummbär (ss variants): same rationale as the ger entries above --
				-- ArtilleryTank aux, not "medium" armor, and assault=true so they escort the
				-- main group (close-support) instead of parking at a rear artillery flag.
				{priority=0.6, class=UnitClass.ArtilleryTank, unit="stuh42_ss(ger_ss)", min_income=1.5, min_team=1, unlock=870, arty="field", assault=true,}, -- 2026-12-04 was "stuh42_ss": the 1.31.0 buy card is "stuh42_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=0.4, class=UnitClass.ArtilleryTank, unit="brummbar_ss(ger_ss)", min_income=2.0, min_team=1, unlock=1125, arty="heavy", assault=true,}, -- 2026-12-04 was "brummbar_ss": the 1.31.0 buy card is "brummbar_ss(ger_ss)"; owner "batch integrate just the non test lua scripts from here with credit"
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="pak36_ss(ger_ss)", gun="at",},
				{priority=1.5, class=UnitClass.Cannon,     unit="pak38_ss(ger_ss)", gun="at", unlock=150,},
				{priority=2.0, class=UnitClass.Cannon,     unit="np_pak40_ss(ger_ss)", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="75mm_leig18_ss(ger_ss)", gun="infantry", unlock=120,},
				{priority=1.0, class=UnitClass.Cannon,     unit="lefh18_ss(ger_ss)", gun="howitzer", reach=350, unlock=600,},
				{priority=0.4, class=UnitClass.Cannon,     unit="nebelwerfer41_ss(ger_ss)", gun="howitzer", reach=310, unlock=900, dear=true,},
				{priority=0.8, class=UnitClass.Cannon,     unit="sgrw_34_ss(ger_ss)", gun="mortar", reach=255, unlock=30,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.7, class=UnitClass.Cannon,     unit="flak36a_towed_ss", gun="at", unlock=900, slow=true, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="flak18a_towed_ss", gun="at", unlock=900, slow=true, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="pak43_ss(ger_ss)", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="np_pak40_towed_ss", gun="at", unlock=400, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="pak44_towed_ss", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="15_cm_sig33_ss(ger_ss)", gun="infantry", unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="15_cm_sig33_towed_ss", gun="infantry", unlock=600, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="2cm_flak38_ss(ger_ss)", gun="aa", unlock=150,},
				{priority=1.0, class=UnitClass.Cannon,     unit="2cm_flakvierling38_ss(ger_ss)", gun="aa", unlock=150,},
				{priority=0.5, class=UnitClass.Cannon,     unit="2cm_flakvierling38_towed_ss", gun="aa", unlock=180,},
				{priority=1.0, class=UnitClass.Cannon,     unit="37mm_flak_36_ss(ger_ss)", gun="aa", unlock=180,},
				{priority=0.5, class=UnitClass.Cannon,     unit="37mm_flak_36_towed_ss", gun="aa", unlock=180,},
				{priority=0.6, class=UnitClass.Cannon,     unit="sfh18_towed_ss", gun="howitzer", reach=440, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="morser18_ss", gun="howitzer", reach=560, unlock=1200, slow=true, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="nebelwerfer42_ss(ger_ss)", gun="howitzer", reach=230, unlock=900, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="nebelwerfer42_towed_ss", gun="howitzer", reach=230, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="lefh18_towed_ss", gun="howitzer", reach=350, unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="nebelwerfer41_towed_ss", gun="howitzer", reach=310, unlock=1020, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="sgrw_42_ss(ger_ss)", gun="mortar", reach=300, unlock=600, dear=true,},
			},
			["usa"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="riflemans(usa)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="smgs(usa)", line=true, smg=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="riflemans_bar(usa)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="riflemans_assault(usa)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="engineers(usa)", inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(usa)",},
				{priority=0.8, class=UnitClass.ATInfantry, unit="shotguns(usa)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(usa)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(usa)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites(usa)", inf="smg", elite=true,},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites_101st(usa)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="stormtroopers(usa)", inf="smg", elite=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="stormtroopers_heavy(usa)", inf="smg", elite=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="devils_brigade(usa)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="mech_armor_rifles(usa)", mech=true,},
				{priority=1.0, class=UnitClass.ATInfantry, unit="stormtrooper5(usa)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="stormtrooper_at(usa)",},
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(usa)", flame=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="glider_rifles(usa)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="cavalry_scouts(usa)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_fra(usa)", line=true, inf="rifle",},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.Infantry, unit="us_marine_bar(usa)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry, unit="specialinf(usa)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="marine_raider(usa)", inf="smg", elite=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="airborne_engineer_44(usa)", inf="rifle", elite=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="us_marine_assault(usa)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="mechanized_light_machine_gun(usa)", mech=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="mechanized_combat_engineer(usa)", mech=true,},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(usa)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="elite3b(usa)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mg2(usa)",},
				{priority=2.0, class=UnitClass.Airborne,   unit="elites_drop(usa)",},
				{priority=2.0, class=UnitClass.Airborne,   unit="elites_101st_drop(usa)",},
				{priority=1.5, class=UnitClass.Airborne,   unit="paramarines_drop(usa)",},
				{priority=1.5, class=UnitClass.Vehicle,    unit="m3_seq(usa)", unlock=240,}, -- 2026-12-04 was "m3_usa_seq": the 1.31.0 buy card is "m3_seq(usa)" [I] the 1.30.10 card m3_usa_seq is now m3_seq(usa), same vehicle m3_usa_single, usa/vehicles_43-45.set line 9; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Vehicle,    unit="m2halftrack", unlock=240,},
				{priority=1.5, class=UnitClass.Tank,       unit="m8grayhound",         min_income=1.0, unlock=420,},
				{priority=1.5, class=UnitClass.Tank,       unit="m5a1",                min_income=1.0, unlock=460,},
				{priority=1.0, class=UnitClass.Tank, unit="m3stuart_early", min_income=1.0, unlock=460,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank,       unit="m8",                  min_income=1.0, unlock=530, weight="medium",},
				{priority=1.0, class=UnitClass.Tank,       unit="m24",                 min_income=1.0, unlock=620,},
				{priority=1.5, class=UnitClass.AATank,     unit="m16",                 min_income=1.5, unlock=360,},
				{priority=2.0, class=UnitClass.Tank,          unit="m4a3_75_seq(usa)",          min_income=1.5, unlock=750, retire=1120, weight="medium",}, -- 2026-12-04 was "m4a3_75_seq": the 1.31.0 buy card is "m4a3_75_seq(usa)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.0, class=UnitClass.Tank,       unit="m4a1", min_income=1.5, unlock=750, retire=1120, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.Tank,       unit="m4a2(usa)", min_income=1.5, unlock=750, retire=1120, weight="medium",},
				{priority=1.0, class=UnitClass.Tank, unit="m4sherman", min_income=1.5, unlock=750, retire=1120, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank, unit="grant_m3(usa)", min_income=1.5, unlock=680, retire=1130, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.0, class=UnitClass.Tank,          unit="m4a3e8_seq(usa)",           min_income=1.5, unlock=1110, weight="medium",}, -- 2026-12-04 was "m4a3e8_seq": the 1.31.0 buy card is "m4a3e8_seq(usa)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.0, class=UnitClass.Tank,       unit="m4a1_76w", min_income=1.5, unlock=1110, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.5, class=UnitClass.Tank,          unit="m4a3_105",             min_income=1.5, unlock=950, weight="medium",},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="m4a3e2_jumbo",        min_income=2.0, min_team=1, unlock=1200,},
				{priority=1.0, class=UnitClass.HeavyTank,     unit="m26_pershing",        min_income=2.5, min_team=1, unlock=1780,},
				{priority=2.0, class=UnitClass.ATTank,        unit="m18",                  min_income=1.5, unlock=820,},
				{priority=1.5, class=UnitClass.ATTank,        unit="m10wolverine",         min_income=1.5, unlock=820,},
				{priority=1.0, class=UnitClass.ATTank,        unit="m36",                  min_income=2.0, min_team=1, unlock=1500,},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="m7", min_income=2.0, min_team=1, unlock=900, arty="field",},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="m12gmc", min_income=2.5, min_team=1, unlock=1200, arty="heavy",},
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="m4a3c", min_income=2.0, min_team=1, unlock=1200, arty="rocket",},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="np_t19", min_income=2.0, min_team=1, unlock=900, arty="field",},
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="m3cannon", gun="at",},
				{priority=1.5, class=UnitClass.Cannon,     unit="m1_57mm", gun="at", unlock=300,},
				{priority=1.5, class=UnitClass.Cannon,     unit="np_m5cannon", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="m8_howitzer", gun="infantry", unlock=120,},
				{priority=1.0, class=UnitClass.Cannon,     unit="m2a1l", gun="howitzer", reach=380, unlock=600, dear=true,},
				{priority=0.8, class=UnitClass.Cannon,     unit="81mm_brandt_usa", gun="mortar", reach=250, unlock=30,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.5, class=UnitClass.Cannon,     unit="np_m5cannon_towed", gun="at", unlock=400, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="bofors", gun="aa", unlock=70,},
				{priority=0.5, class=UnitClass.Cannon,     unit="bofors_towed", gun="aa", unlock=240,},
				{priority=1.0, class=UnitClass.Cannon,     unit="maxson", gun="aa", unlock=150,},
				{priority=0.6, class=UnitClass.Cannon,     unit="m114_towed", gun="howitzer", reach=500, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="longtom_155mm_towed", gun="howitzer", reach=760, unlock=1200, slow=true, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="m115_towed", gun="howitzer", reach=560, unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="m2a1l_towed", gun="howitzer", reach=380, unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="m2a1l_vet", gun="howitzer", reach=380, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="m2a1l_vet_towed", gun="howitzer", reach=380, unlock=1200, dear=true,},
				{priority=0.3, class=UnitClass.Cannon,     unit="m114_vet_towed", gun="howitzer", reach=500, unlock=1500, dear=true,},
				{priority=0.3, class=UnitClass.Cannon,     unit="longtom_155mm_vet_towed", gun="howitzer", reach=790, unlock=1500, slow=true, dear=true,},
				{priority=0.3, class=UnitClass.Cannon,     unit="m115_vet_towed", gun="howitzer", reach=560, unlock=1500, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="60mm_brandt_usa", gun="mortar", reach=245, unlock=30,},
				{priority=0.5, class=UnitClass.Cannon,     unit="4_2_inch_mortar_m_2", gun="mortar", reach=280, unlock=600, dear=true,},
			},
			["rus"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="riflemans(rus)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="smgs(rus)", line=true, smg=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="smgsv2(rus)", line=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="shock_assault(rus)", inf="smg", elite=true,},
				{priority=1.0, class=UnitClass.Infantry,   unit="sapper_squad(rus)", inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles(rus)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(rus)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(rus)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(rus)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites(rus)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="shock(rus)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="bsf_marines(rus)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="smgsv3(rus)", inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="shock_assault_mech(rus)", mech=true,},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_riflesv2(rus)",},
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(rus)", flame=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="smgs_41(rus)", line=true, smg=true, inf="smg",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_coat(rus)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="smgs_coat(rus)", smg=true, inf="smg",},
				{priority=1.0, class=UnitClass.Infantry,   unit="recons(rus)", inf="smg", smg=true,},
				{priority=1.0, class=UnitClass.Infantry,   unit="nkvd_rifles(rus)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="cossacks(rus)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_lwp(rus)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="smgs_lwp(rus)", inf="smg", smg=true,},
				{priority=1.0, class=UnitClass.Infantry,   unit="riflemans_cz(rus)", line=true, inf="rifle",},
				-- 2026-12-31 owner: "Fix all but the disabled maps": was a row "smgs_cz(rus)" here. No year sells that card, and none in its place.
				{priority=0.5, class=UnitClass.Infantry,   unit="partisan_demo(rus)", inf="smg",},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.Infantry, unit="rifle_svt_40(rus)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="rifle_march(rus)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="motorized_rifle_svt_40(rus)", mech=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="sapper_42(rus)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="smg_platoon_squad(rus)", inf="smg", smg=true,},
				{priority=1.0, class=UnitClass.Infantry, unit="heavy_rifle(rus)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="understrength_rifle(rus)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="assault_sapper(rus)", inf="smg", smg=true,},
				{priority=1.0, class=UnitClass.ATInfantry, unit="ptrd_at_rifle_43(rus)",},
				{priority=0.8, class=UnitClass.Infantry, unit="flamethrower_squad(rus)", flame=true,},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(rus)",},
				{priority=2.0, class=UnitClass.Airborne,   unit="paras_drop(rus)",},
				{priority=1.5, class=UnitClass.Tank,       unit="t60",                 min_income=1.0, unlock=420,},
				{priority=1.5, class=UnitClass.Tank,       unit="t70",                 min_income=1.0, unlock=440,},
				{priority=1.0, class=UnitClass.Tank,       unit="bt5",                 min_income=1.0, unlock=440,},
				{priority=1.0, class=UnitClass.Tank,       unit="bt7_37_1", min_income=1.0, unlock=440,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.Tank,       unit="mk3_43(rus)", min_income=1.0, unlock=480,},
				{priority=1.0, class=UnitClass.Tank, unit="m3stuart_early(rus)", min_income=1.0, unlock=460,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.5, class=UnitClass.AATank,     unit="m16(rus)", min_income=1.5, unlock=360,},
				{priority=1.0, class=UnitClass.AATank,     unit="gaz_aaa_dshk", min_income=1.0, unlock=90,}, -- 2026-12-23 owner: "put the gaz dshk in and make sure it has everything linked indirectly or directly"
				{priority=2.0, class=UnitClass.Tank,          unit="t34_2_seq(rus)",            min_income=1.5, unlock=750, retire=1170, weight="medium",}, -- 2026-12-04 was "t34_2_seq": the 1.31.0 buy card is "t34_2_seq(rus)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.0, class=UnitClass.Tank,       unit="m4a2(rus)", min_income=1.5, unlock=750, retire=1170, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=0.8, class=UnitClass.Tank, unit="grant_m3r", min_income=1.5, unlock=680, retire=1170, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank, unit="mk2a(rus)", min_income=1.5, unlock=600, retire=1170, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.0, class=UnitClass.Tank,          unit="t34_3_seq(rus)",            min_income=1.5, unlock=1170, weight="medium",}, -- 2026-12-04 was "t34_3_seq": the 1.31.0 buy card is "t34_3_seq(rus)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.0, class=UnitClass.Tank,       unit="t34_3_43", min_income=1.5, unlock=1170, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.Tank,       unit="m4a2_76w(rus)", min_income=1.5, unlock=1110, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="kv1",                  min_income=1.5, unlock=750, weight="heavy",},
				{priority=1.0, class=UnitClass.Tank,       unit="kv1s", min_income=1.5, unlock=820, weight="heavy",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.Tank,   unit="t34_2_riders(rus)", min_income=1.5, unlock=750, weight="medium",},
				{priority=1.0, class=UnitClass.Tank,   unit="t34_3_riders(rus)", min_income=1.5, unlock=1170, weight="medium",},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="kv2",                  min_income=1.5, min_team=1, unlock=830,},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="kv85",                 min_income=2.0, min_team=1, unlock=1239,},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="is1",                  min_income=2.0, min_team=1, unlock=1496,},
				{priority=1.0, class=UnitClass.HeavyTank,     unit="is2_44",                  min_income=2.5, min_team=1, unlock=2159,}, -- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything": was "is2", the card is2 is switched off, is2_44 is the one on sale; is122 is the 1943 card; the 44-45 buy card is "is2_44"
				{priority=2.0, class=UnitClass.ATTank,        unit="su85",                 min_income=1.5,},
				{priority=2.0, class=UnitClass.ATTank,        unit="su76",                 min_income=1.5, retire=1170,},
				{priority=1.0, class=UnitClass.ATTank,     unit="np_t48(rus)", min_income=1.5, unlock=410, retire=1170,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.5, class=UnitClass.ATTank,     unit="m10wolverine(rus)", min_income=1.5, unlock=820,},
				{priority=1.0, class=UnitClass.ATTank,        unit="isu122_44",               min_income=2.5, min_team=1,}, -- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything": was "isu122", the card isu122 is switched off, isu122_44 is the one on sale; the 44-45 buy card is "isu122_44"
				-- su122: closed-casemate 122mm howitzer on a T-34 hull, the direct Soviet
				-- counterpart to StuH42 -- direct-fire infantry support, escorts the main
				-- group rather than sitting backline (see the ger stuh42/brummbar comment).
				-- su152/isu152: same assault-gun doctrine as su122/StuH42/Brummbär --
				-- direct-fire close support, escorts the main group rather than backline.
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="su122", min_income=2.0, min_team=1, unlock=1120, arty="field", assault=true,},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="su152", min_income=2.0, min_team=1, unlock=1120, arty="heavy", assault=true,},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="isu152", min_income=2.0, min_team=1, unlock=1120, arty="heavy", assault=true,},
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="bm13", min_income=2.0, min_team=1, unlock=1320, arty="rocket",},
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="bm_8_24", min_income=2.0, min_team=1, unlock=1020, arty="rocket",},
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="bm8-48", min_income=2.0, min_team=1, unlock=1020, arty="rocket",},
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="np_bm31", min_income=2.5, min_team=1, unlock=1320, arty="rocket",},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="280br5", min_income=2.5, min_team=1, unlock=1200, arty="heavy",},
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="m42", gun="at",},
				{priority=2.0, class=UnitClass.Cannon,     unit="zis3_seq(rus)", gun="at", unlock=300,},
				{priority=1.5, class=UnitClass.Cannon,     unit="zis2", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="m43", gun="infantry", unlock=120,},
				{priority=1.0, class=UnitClass.Cannon,     unit="m30_1938", gun="howitzer", reach=390, unlock=600, dear=true,},
				{priority=0.8, class=UnitClass.Cannon,     unit="bm_37_seq(rus)", gun="mortar", reach=265, unlock=30,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=1.0, class=UnitClass.Cannon,     unit="np_52k", gun="at", unlock=600, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="np_52k_43_towed", gun="at", unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="zis3_towed", gun="at", unlock=300,},
				{priority=0.5, class=UnitClass.Cannon,     unit="zis2_towed", gun="at", unlock=400,},
				{priority=0.7, class=UnitClass.Cannon,     unit="bs3_towed", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="dshk_stank", gun="infantry", unlock=30,},
				{priority=0.7, class=UnitClass.Cannon,     unit="dshk_zenit", gun="aa", unlock=30,},
				{priority=1.0, class=UnitClass.Cannon,     unit="k61(rus)", gun="aa", unlock=210,},
				{priority=0.5, class=UnitClass.Cannon, unit="bofors(rus)", gun="aa", unlock=70,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.5, class=UnitClass.Cannon,     unit="61k_towed_rus", gun="aa", unlock=210,},
				{priority=0.6, class=UnitClass.Cannon,     unit="np_ml20_towed", gun="howitzer", reach=580, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="203b4", gun="howitzer", reach=600, unlock=1200, dear=true,},
				{priority=0.6, class=UnitClass.Cannon,     unit="d1_towed", gun="howitzer", reach=410, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="m30_1938_towed", gun="howitzer", reach=390, unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="pm_38", gun="mortar", reach=300, unlock=600, dear=true,},
			},
			["jap"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="riflemans(jap)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="riflemans_t96(jap)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="smgs(jap)", line=true, smg=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="home_guards(jap)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles(jap)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(jap)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(jap)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(jap)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites(jap)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="elites_takasago(jap)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="stormtroopers(jap)", inf="smg", elite=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="elites_ig(jap)", inf="smg", elite=true,},
				{priority=1.5, class=UnitClass.ATInfantry, unit="stormtrooper5(jap)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="teishin_at_rifles(jap)",},
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(jap)", flame=true,},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.5, class=UnitClass.Infantry, unit="jap_rifle_t11(jap)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="jap_cavalry(jap)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="jap_engineers(jap)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="jap_snlf_rifle(jap)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="jap_assault_flame(jap)", inf="rifle", flame=true,},
				{priority=1.0, class=UnitClass.ATInfantry, unit="jap_tank_fighters(jap)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(jap)",},
				{priority=3.0, class=UnitClass.Mortar    ,   unit="type89mortarinf(jap)",},
				{priority=3.0, class=UnitClass.Mortar    ,   unit="type89mortarinfx2(jap)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mg3(jap)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="stormtrooper6(jap)",},
				{priority=2.0, class=UnitClass.Airborne,   unit="elites_drop(jap)",},
				{priority=1.5, class=UnitClass.Vehicle,    unit="ho-ha3mgun_single", unlock=180,},
				{priority=1.5, class=UnitClass.Vehicle,    unit="type97", unlock=30,},
				{priority=1.5, class=UnitClass.Tank,       unit="ss-d",                min_income=1.0, unlock=300, weight="light",},
				{priority=1.5, class=UnitClass.Tank,       unit="ha-go_seq(jap)",           min_income=1.0, unlock=300, weight="light",}, -- 2026-12-04 was "ha-go_seq": the 1.31.0 buy card is "ha-go_seq(jap)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Tank,       unit="chi-ha57",            min_income=1.0, unlock=480, weight="light",},
				{priority=1.0, class=UnitClass.Tank,       unit="chi-ha47",            min_income=1.0, unlock=530, weight="light",},
				{priority=1.0, class=UnitClass.Tank,       unit="ke-nu",               min_income=1.0, unlock=360, weight="light",},
				{priority=1.5, class=UnitClass.AATank,     unit="isuzutx40_aa",        min_income=1.5, unlock=280,},
				{priority=2.0, class=UnitClass.Tank,          unit="chi-he",               min_income=1.5, unlock=580, weight="medium",},
				{priority=2.0, class=UnitClass.Tank,          unit="chi-nu",               min_income=1.5, unlock=750, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="chi-ha120",            min_income=1.5, unlock=750, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="chi-to",               min_income=2.0, min_team=1, unlock=1270, weight="medium",},
				{priority=1.0, class=UnitClass.Tank,          unit="chi-ri",               min_income=2.0, min_team=1, unlock=1500, weight="medium",},
				{priority=2.0, class=UnitClass.ATTank,        unit="ho-ni1",               min_income=1.5, unlock=750,},
				{priority=1.5, class=UnitClass.ATTank,        unit="ho-ni_3",              min_income=1.5, unlock=750,},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="ha-to", min_income=2.0, min_team=1, unlock=1200, arty="heavy",},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="ho-ni2", min_income=2.0, min_team=1, unlock=900, arty="field",},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="ho-ro", min_income=2.0, min_team=1, unlock=900, arty="heavy",},
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.5, class=UnitClass.Cannon,     unit="pak47", gun="at",},
				{priority=1.5, class=UnitClass.Cannon,     unit="t90_75m", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="type41_mountaingun", gun="infantry", unlock=180,},
				{priority=1.0, class=UnitClass.Cannon,     unit="t91_105m", gun="howitzer", reach=360, unlock=600, dear=true,},
				{priority=0.8, class=UnitClass.Cannon,     unit="type97mortar", gun="mortar", reach=275, unlock=30,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.5, class=UnitClass.Cannon,     unit="t90_75m_towed", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="t4_75mm_towed", gun="at", unlock=600, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="type2_20mm", gun="aa", unlock=150,},
				{priority=0.5, class=UnitClass.Cannon,     unit="t91_105mm_towed", gun="howitzer", reach=360, unlock=600, dear=true,},
				{priority=0.6, class=UnitClass.Cannon,     unit="t96_150mm_towed", gun="howitzer", reach=400, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="type_89_towed", gun="howitzer", reach=670, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="type4_200mm", gun="howitzer", reach=255, unlock=600, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="type4_200mm_towed", gun="howitzer", reach=255, unlock=600, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="type_97_150mm", gun="mortar", reach=275, unlock=600, dear=true,},
			},
			["ger2"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="riflemans(ger2)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="smgs(ger2)", line=true, smg=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="home_guards(ger2)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="home_guards2(ger2)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles(ger2)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(ger2)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(ger2)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(ger2)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elites(ger2)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="stormtroopers(ger2)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="elites_para(ger2)", inf="smg", elite=true,},
				{priority=1.5, class=UnitClass.ATInfantry, unit="bazooker3(ger2)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles2(ger2)",},
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(ger2)", flame=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="volksgrens(ger2)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="volksgrens_sturm(ger2)", smg=true, inf="smg",},
				{priority=1.0, class=UnitClass.Infantry,   unit="pioneers(ger2)", inf="rifle", flame=true,},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.Infantry, unit="volkssturm(ger2)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="ost_battalion(ger2)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="kosaken_44(ger2)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry, unit="volksgrenadier_fusilier(ger2)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="volkssturm_anti_tank_team(ger2)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="panzerschreck_half(ger2)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(ger2)",},
				{priority=3.0, class=UnitClass.Mortar    ,   unit="5_cm_granatwerfer_36_ger2", unlock=30,},
				{priority=1.0, class=UnitClass.MG      ,   unit="stormtroopers3(ger2)",},
				{priority=1.5, class=UnitClass.Vehicle,    unit="sdkfz250_1_single", unlock=180,},
				{priority=1.0, class=UnitClass.Vehicle, unit="np_sdkfz251_1_late(ger2)", unlock=180,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.5, class=UnitClass.Vehicle,    unit="kfz15_gun", unlock=30,},
				-- Same gap as ger_ss: no support=true entry existed, so the keep-alive trickle
				-- had nothing to spawn. sdkfz234_3 is ger2's confirmed real roster gun car
				-- (unlock per the live mod's .set data).
				{priority=2.5, class=UnitClass.Vehicle,    unit="sdkfz234_3", unlock=530, support=true,},
				{priority=2.5, class=UnitClass.Vehicle, unit="np_sdkfz251_9(ger2)", unlock=370, support=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.0, class=UnitClass.Vehicle, unit="np_sdkfz251_17(ger2)", unlock=370, support=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.5, class=UnitClass.Tank,       unit="pz2l_ger2",          min_income=1.0, unlock=420,},
				{priority=1.5, class=UnitClass.Tank,       unit="sdkfz234_ger2",      min_income=1.0, unlock=530,},
				{priority=1.5, class=UnitClass.Tank,       unit="sdkfz234_1",         min_income=1.0, unlock=420, weight="light",},
				{priority=1.0, class=UnitClass.Tank,       unit="pz3_ger2",           min_income=1.0, unlock=630, retire=830, weight="medium",},
				{priority=1.5, class=UnitClass.AATank,     unit="ostwind_ger2",       min_income=1.5, unlock=580,},
				{priority=1.5, class=UnitClass.AATank, unit="welberwind(ger2)", min_income=1.5, unlock=420,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.0, class=UnitClass.Tank,          unit="t34_2_ger",           min_income=1.5, unlock=750, retire=1750, weight="medium",},
				{priority=2.0, class=UnitClass.Tank,          unit="pz4j_ger2",           min_income=1.5, unlock=830, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="pzkpfw756",           min_income=1.5, unlock=1125, weight="heavy",},
				{priority=1.5, class=UnitClass.HeavyTank,     unit="pz5g_ger2",           min_income=2.0, min_team=1, unlock=1750,},
				{priority=1.0, class=UnitClass.HeavyTank,  unit="pz5a(ger2)", min_income=2.0, min_team=1, unlock=1750,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.HeavyTank,     unit="pz6e_ger2",           min_income=2.0, min_team=1, unlock=1750,},
				{priority=0.5, class=UnitClass.HeavyTank,     unit="sdkfz182b_ger2",      min_income=2.5, min_team=2, unlock=2120,},
				{priority=2.0, class=UnitClass.ATTank,        unit="stug3g_ger2",         min_income=1.5, unlock=950,},
				{priority=1.5, class=UnitClass.ATTank,     unit="stug4g(ger2)", min_income=1.5, unlock=950,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.5, class=UnitClass.ATTank,        unit="hetzer_ger2",         min_income=1.5, unlock=840,},
				{priority=1.0, class=UnitClass.ATTank,        unit="marder_2_ger2",       min_income=1.5, unlock=750, retire=840,}, -- 2026-12-26 owner: "Update the marder, m10, and skink to robz standards"
				{priority=1.5, class=UnitClass.ATTank, unit="jagdpanzer_iv_l48(ger2)", min_income=1.5, unlock=950,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.ATTank, unit="jagdpanzer_iv(ger2)", min_income=2.0, unlock=1500,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.ATTank,        unit="nashorn_ger2",        min_income=2.0, min_team=1, unlock=1960,},
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="wespe_ger2", min_income=2.0, min_team=1, unlock=900, arty="field",},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="sdkfz138_1", min_income=2.0, min_team=1, unlock=900, arty="heavy",},
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="pak36_ger2", gun="at",},
				{priority=1.5, class=UnitClass.Cannon,     unit="pak38_ger2", gun="at", unlock=150,},
				{priority=2.0, class=UnitClass.Cannon,     unit="pak40_ger2", gun="at", unlock=400, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="lefh18_ger2", gun="howitzer", reach=350, unlock=600,},
				{priority=0.8, class=UnitClass.Cannon,     unit="sgrw_34_vet", gun="mortar", reach=255, unlock=30,},
				{priority=1.0, class=UnitClass.Cannon, unit="75mm_leig18(ger2)", gun="infantry", unlock=120,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.5, class=UnitClass.Cannon, unit="15_cm_sig33(ger2)", gun="infantry", unlock=600, dear=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.5, class=UnitClass.Cannon,     unit="how_pak3", gun="at", unlock=400, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="flak36a_vet_towed_ger2", gun="at", unlock=900, slow=true, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="pak43_vet_towed_ger2", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="2cm_flak38_ger2", gun="aa", unlock=90,},
				{priority=1.0, class=UnitClass.Cannon, unit="2cm_flakvierling38(ger2)", gun="aa", unlock=150,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Cannon,     unit="37mm_flak_36_ger2", gun="aa", unlock=180,},
				{priority=0.5, class=UnitClass.Cannon,     unit="37mm_flak_36_towed_ger2", gun="aa", unlock=180,},
				{priority=0.5, class=UnitClass.Cannon,     unit="lefh18_towed_ger2", gun="howitzer", reach=350, unlock=900, dear=true,},
				{priority=0.6, class=UnitClass.Cannon,     unit="sfh18_towed_ger2", gun="howitzer", reach=440, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="sgrw_42_vet", gun="mortar", reach=300, unlock=600, dear=true,},
			},
			["rus_guard"] = {
				{priority=2.0, class=UnitClass.Infantry,   unit="specialinf(rus_guard)", line=true, inf="smg",},
				{priority=2.0, class=UnitClass.Infantry,   unit="specialinf_smg(rus_guard)", line=true, smg=true, inf="smg",},
				{priority=1.5, class=UnitClass.Infantry,   unit="guards_shock(rus_guard)", inf="smg", elite=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="sapper_squad(rus_guard)", inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="at_rifles(rus_guard)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers(rus_guard)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="snipers(rus_guard)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officers(rus_guard)",},
				{priority=2.5, class=UnitClass.Infantry,   unit="elite_guards(rus_guard)", inf="smg", elite=true,},
				{priority=2.5, class=UnitClass.Infantry,   unit="elite_guards_smg(rus_guard)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="elite_guards_shock(rus_guard)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="guards_shock_assault(rus_guard)", inf="smg", elite=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="elite_guards_shock_assault(rus_guard)", inf="smg", elite=true,},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.Infantry, unit="guards_smg_platoon(rus_guard)", inf="smg", smg=true,},
				{priority=1.0, class=UnitClass.ATInfantry, unit="bazookers_piat(rus_guard)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="mgs2(rus_guard)",},
				-- unlock corrected 180->240 to match the live mod's real .set data (both actually
				-- unlock at 240s, not the flat 180s guess used when these were first added).
				{priority=2.5, class=UnitClass.Vehicle,    unit="m3a1scout_guard(rus_guard)", unlock=240, support=true,}, -- 2026-12-04 was "m3a1scout_guard": the 1.31.0 buy card is "m3a1scout_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=2.5, class=UnitClass.Vehicle,    unit="m3_guard(rus_guard)", unlock=240, support=true,}, -- 2026-12-04 was "m3_guard": the 1.31.0 buy card is "m3_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Tank,       unit="t60_guard(rus_guard)",     min_income=1.0, unlock=420,}, -- 2026-12-04 was "t60_guard": the 1.31.0 buy card is "t60_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=1.5, class=UnitClass.Tank,       unit="t70_guard",     min_income=1.0, unlock=440,},
				{priority=1.0, class=UnitClass.AATank,     unit="gaz_aaa_dshk_guard(rus_guard)", min_income=1.0, unlock=90,}, -- 2026-12-23 owner: "put the gaz dshk in and make sure it has everything linked indirectly or directly"
				{priority=1.0, class=UnitClass.ATTank,     unit="su76_guard",    min_income=1.5, retire=1170,},
				{priority=1.0, class=UnitClass.ATTank,     unit="np_t48(rus_guard)", min_income=1.5, unlock=410, retire=1170,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=2.0, class=UnitClass.Tank,          unit="m4a2",           min_income=1.5, unlock=750, retire=1170, weight="medium",},
				{priority=2.0, class=UnitClass.Tank,          unit="t34_2_guard",    min_income=1.5, unlock=750, retire=1170, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,          unit="t34_3_guard",    min_income=1.5, unlock=1170, weight="medium",},
				{priority=1.0, class=UnitClass.Tank,       unit="t34_3_43(rus_guard)", min_income=1.5, unlock=1170, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.5, class=UnitClass.Tank,          unit="m4a2_76w",       min_income=1.5, unlock=1110, weight="medium",},
				{priority=1.0, class=UnitClass.Tank,   unit="t34_2_riders(rus_guard)", min_income=1.5, unlock=750, weight="medium",},
				{priority=1.0, class=UnitClass.Tank,   unit="t34_3_riders(rus_guard)", min_income=1.5, unlock=1170, weight="medium",},
				{priority=1.0, class=UnitClass.HeavyTank,  unit="mk4(rus_guard)", min_income=2.0, min_team=1, unlock=820,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.5, class=UnitClass.HeavyTank,     unit="kv85_guard",    min_income=2.0, min_team=1, unlock=1232,},
				{priority=1.0, class=UnitClass.HeavyTank,     unit="is1_guard",     min_income=2.0, min_team=1, unlock=1569,},
				{priority=1.0, class=UnitClass.HeavyTank,     unit="is2_guard_44",     min_income=2.5, min_team=1, unlock=2157,}, -- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything": was "is2_guard", the card is2_guard is switched off, is2_guard_44 is the one on sale; the 44-45 buy card is "is2_guard_44"
				{priority=0.7, class=UnitClass.HeavyTank, unit="is122_guard", min_income=2.5, min_team=1, unlock=2157,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=2.0, class=UnitClass.ATTank,        unit="su85_guard",    min_income=1.5,},
				{priority=1.0, class=UnitClass.ATTank,        unit="isu122_guard_44",  min_income=2.5, min_team=1,}, -- 2026-12-22 owner: "Add them for bots, make sure bots have all the updated names for eveything": was "isu122_guard", the card isu122_guard is switched off, isu122_guard_44 is the one on sale; the 44-45 buy card is "isu122_guard_44"
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="bm13_guard(rus_guard)", min_income=2.0, min_team=1, unlock=1320, arty="rocket",}, -- 2026-12-04 was "bm13_guard": the 1.31.0 buy card is "bm13_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="bm_8_24_guard(rus_guard)", min_income=2.0, min_team=1, unlock=1320, arty="rocket",}, -- 2026-12-04 was "bm_8_24_guard": the 1.31.0 buy card is "bm_8_24_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="bm8-48_guard(rus_guard)", min_income=2.0, min_team=1, unlock=1020, arty="rocket",}, -- 2026-12-04 was "bm8-48_guard": the 1.31.0 buy card is "bm8-48_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="isu152_guard", min_income=2.0, min_team=1, unlock=1120, arty="heavy", assault=true,},
				{priority=0.5, class=UnitClass.ArtilleryTank, unit="su152(rus_guard)", min_income=2.0, min_team=1, unlock=900, arty="heavy", assault=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.3, class=UnitClass.ArtilleryTank, unit="np_bm31_guard(rus_guard)", min_income=2.5, min_team=1, unlock=1320, arty="rocket",}, -- 2026-12-04 was "np_bm31_guard": the 1.31.0 buy card is "np_bm31_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				-- su122_guard: same rationale as the rus entry above -- escorts the main group.
				{priority=0.8, class=UnitClass.ArtilleryTank, unit="su122_guard(rus_guard)", min_income=2.0, min_team=1, unlock=1120, arty="field", assault=true,}, -- 2026-12-04 was "su122_guard": the 1.31.0 buy card is "su122_guard(rus_guard)"; owner "batch integrate just the non test lua scripts from here with credit"
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="m42_guard", gun="at",},
				{priority=2.0, class=UnitClass.Cannon,     unit="zis3_guard", gun="at", unlock=300,},
				{priority=1.5, class=UnitClass.Cannon,     unit="zis2_guard", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="m43_guard(rus_guard)", gun="infantry", unlock=120,},
				{priority=1.0, class=UnitClass.Cannon,     unit="m30_1938_guard(rus_guard)", gun="howitzer", reach=390, unlock=600, dear=true,},
				{priority=0.8, class=UnitClass.Cannon,     unit="bm_37_guard", gun="mortar", reach=265, unlock=30, dear=true,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.5, class=UnitClass.Cannon,     unit="zis3_towed_guard", gun="at", unlock=300,},
				{priority=0.5, class=UnitClass.Cannon,     unit="zis2_towed_guard", gun="at", unlock=400, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,     unit="np_52k_43_towed_guard", gun="at", unlock=600, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="bs3_towed_guard", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="dshk_stank_guard(rus_guard)", gun="infantry", unlock=30,},
				{priority=0.7, class=UnitClass.Cannon,     unit="dshk_zenit_guard(rus_guard)", gun="aa", unlock=30,},
				{priority=1.0, class=UnitClass.Cannon,     unit="k61", gun="aa", unlock=210,},
				{priority=0.5, class=UnitClass.Cannon,     unit="61k_towed_guard", gun="aa", unlock=210,},
				{priority=0.5, class=UnitClass.Cannon,     unit="m30_1938_towed_guard", gun="howitzer", reach=390, unlock=600, dear=true,},
				{priority=0.6, class=UnitClass.Cannon,     unit="d1_towed_guard", gun="howitzer", reach=410, unlock=1200, dear=true,},
				{priority=0.6, class=UnitClass.Cannon,     unit="np_ml20_towed_guard", gun="howitzer", reach=580, unlock=1200, dear=true,},
				{priority=0.4, class=UnitClass.Cannon,     unit="203b4_guard(rus_guard)", gun="howitzer", reach=600, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="pm_38_vet", gun="mortar", reach=300, unlock=600, dear=true,},
			},
			["axis_minor"] = {
				-- Six-nation coalition (BUL/HUN/ROM/FIN/ITA + captured German heavies). Whole
				-- roster fielded; late-phase heavy tier dropped (only 2 rare captured heavies).
				-- unlock = round(c*(|fore|+1)) per RobZ .set fields (see docs/REFERENCE.md).
				{priority=2.0, class=UnitClass.Infantry,   unit="Bulgarian_Infantry(axis_minor)", line=true, inf="rifle",},
				{priority=2.0, class=UnitClass.Infantry,   unit="romanian_rifle_squad(axis_minor)", line=true, inf="rifle",},
				{priority=2.5, class=UnitClass.Infantry,   unit="hungarian_smg_squad(axis_minor)", inf="smg", smg=true,},
				{priority=2.5, class=UnitClass.Infantry,   unit="Hungarian_Assualt_Infantry(axis_minor)", inf="smg", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="Bersaglieri(axis_minor)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="Alpini(axis_minor)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="Paracadutisti(axis_minor)", inf="rifle", elite=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="fin_kaukopartio(axis_minor)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="Sissi(axis_minor)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="fin_pioneer(axis_minor)", inf="rifle", flame=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="Motorized_Hungarian_Rifles(axis_minor)", mech=true,},
				{priority=1.5, class=UnitClass.Infantry,   unit="Bersaglieri_Mot(axis_minor)", mech=true,},
				{priority=1.0, class=UnitClass.ATInfantry, unit="panzerfaust(axis_minor)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="panzershreck(axis_minor)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="pzb_at_Rifle(axis_minor)",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="Boys_AT_Rifle(axis_minor)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="solothurn_31m(axis_minor)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="zb_vz26(axis_minor)",},
				{priority=1.0, class=UnitClass.MG      ,   unit="breda30_bers(axis_minor)",},
				{priority=0.8, class=UnitClass.Sniper,     unit="finnish_sniper(axis_minor)",},
				{priority=1.0, class=UnitClass.Infantry,   unit="flamers(axis_minor)", flame=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="ita_infantry(axis_minor)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry,   unit="ita_guastatori(axis_minor)", inf="rifle", flame=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="hungarian_rifles(axis_minor)", line=true, inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="romanian_mountain(axis_minor)", inf="rifle",},
				{priority=1.5, class=UnitClass.Infantry,   unit="romanian_smg_squad(axis_minor)", inf="smg", smg=true,},
				{priority=2.0, class=UnitClass.Infantry,   unit="fin_infantry(axis_minor)", line=true, inf="rifle",},
				-- 2026-12-26 owner: "Do the buy menus and their parts": new squads of the 1941 to 1945 menus
				{priority=1.0, class=UnitClass.Infantry, unit="fin_jaeger_43(axis_minor)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="fin_border(axis_minor)", inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="fin_cavalry(axis_minor)", line=true, inf="rifle",},
				{priority=1.0, class=UnitClass.Infantry, unit="rom_assault_42(axis_minor)", inf="rifle",},
				{priority=1.0, class=UnitClass.ATInfantry, unit="fin_at_44(axis_minor)",},
				{priority=0.3, class=UnitClass.Officer,    unit="officer(axis_minor)",},
				{priority=0.8, class=UnitClass.Vehicle,    unit="fiataa35",             unlock=180, support=true,},
				{priority=1.5, class=UnitClass.Vehicle,    unit="csaba39m",             unlock=380,},
				{priority=1.5, class=UnitClass.Vehicle,    unit="ab41",                 unlock=310,},
				{priority=1.0, class=UnitClass.Vehicle,    unit="Lancia1ZM",            unlock=310,},
				{priority=1.0, class=UnitClass.Vehicle,    unit="csaba40m",             unlock=320,},
				{priority=1.0, class=UnitClass.Vehicle,    unit="panhard_rom",          unlock=360,},
				{priority=1.5, class=UnitClass.Tank,       unit="toldi1",               min_income=1.0, unlock=370, weight="light",},
				{priority=1.5, class=UnitClass.Tank,       unit="toldi2",               min_income=1.0, unlock=530, weight="light",},
				{priority=1.5, class=UnitClass.AATank,     unit="nimrod",               min_income=1.5, unlock=420,},
				{priority=1.0, class=UnitClass.AATank,     unit="m15_contraereo",       min_income=1.5, unlock=420,},
				{priority=2.0, class=UnitClass.Tank,          unit="turan1",               min_income=1.5, unlock=650, weight="medium",},
				{priority=2.0, class=UnitClass.Tank,          unit="turan2",               min_income=1.5, unlock=850, weight="medium",},
				{priority=2.0, class=UnitClass.Tank,          unit="turan3",               min_income=1.5, unlock=950, weight="medium",},
				{priority=1.5, class=UnitClass.Tank,       unit="pz4h(axis_minor)", min_income=1.5, unlock=950, weight="medium",}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.Tank, unit="pz4h_rom(axis_minor)", min_income=1.5, unlock=950, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank, unit="pz4g_42_rom(axis_minor)", min_income=1.5, unlock=900, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank, unit="pz4f_hun(axis_minor)", min_income=1.5, unlock=600, weight="medium",}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.Tank,       unit="t34_3_fin", min_income=1.5, unlock=1170, weight="medium",},
				{priority=1.0, class=UnitClass.HeavyTank,     unit="panther5g_hungarian",  min_income=2.0, min_team=1, unlock=1500,},
				{priority=1.0, class=UnitClass.HeavyTank,     unit="pz6e_hungarian",       min_income=2.0, min_team=1, unlock=1752,},
				{priority=1.5, class=UnitClass.ATTank,        unit="tacam_t60",            min_income=1.5, unlock=520,},
				{priority=1.5, class=UnitClass.ATTank,        unit="tacam_r2",             min_income=1.5, unlock=540,},
				{priority=1.5, class=UnitClass.ATTank,        unit="zrinyi1",              min_income=1.5, unlock=950,},
				{priority=1.5, class=UnitClass.ATTank,     unit="stug3g(axis_minor)", min_income=1.5, unlock=950,}, -- 2026-12-22 owner: "Add them for bots" (1944-45 cards of that day)
				{priority=1.0, class=UnitClass.ATTank, unit="stug3g_rom(axis_minor)", min_income=1.5, unlock=950,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.0, class=UnitClass.ATTank, unit="stug3g_hun(axis_minor)", min_income=1.5, unlock=950,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=1.5, class=UnitClass.ATTank,     unit="hetzer(axis_minor)", min_income=1.5, unlock=880,},
				{priority=1.0, class=UnitClass.ATTank,        unit="3ro",                  min_income=1.5, unlock=950,},
				{priority=1.0, class=UnitClass.ATTank,        unit="m9053",                min_income=2.0, min_team=1, unlock=1080,},
				{priority=1.5, class=UnitClass.ArtilleryTank, unit="m1139_seq", min_income=1.5, unlock=490, arty="field", assault=true,},
				{priority=1.5, class=UnitClass.ArtilleryTank, unit="m7518_seq", min_income=1.5, unlock=490, arty="field", assault=true,},
				{priority=1.5, class=UnitClass.ArtilleryTank, unit="bt42",      min_income=1.5, unlock=540, arty="field", assault=true,},
				{priority=1.5, class=UnitClass.ArtilleryTank, unit="zrinyi2",   min_income=1.5, unlock=950, arty="field", assault=true,},
				{priority=1.0, class=UnitClass.Mortar    ,   unit="sgrw_42", gun="mortar", reach=300, unlock=600,},
				{priority=1.0, class=UnitClass.Mortar    ,   unit="22",      gun="at", unlock=180,},
				-- 2026-12-24 owner: "add cannons to robz bots as you think is logical", "And the barrage stuff"
				{priority=1.0, class=UnitClass.Cannon,     unit="37mm_bofors", gun="at", unlock=150,},
				{priority=2.0, class=UnitClass.Cannon,     unit="resita_seq", gun="at", unlock=390,},
				{priority=1.5, class=UnitClass.Cannon,     unit="np_pak40(axis_minor)", gun="at", unlock=400,},
				{priority=1.0, class=UnitClass.Cannon,     unit="skoda_75mm_gebirgskanone", gun="infantry", unlock=180,},
				{priority=0.8, class=UnitClass.Cannon,     unit="sgrw_34", gun="mortar", reach=255, unlock=30,},
				-- 2026-12-24 owner: "Nothing should be left out for the bot"
				{priority=0.7, class=UnitClass.Cannon,     unit="cannone9053", gun="at", unlock=900, slow=true, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="flak36a_fin", gun="at", unlock=1080, slow=true, dear=true,},
				{priority=0.7, class=UnitClass.Cannon,     unit="pak43_towed_hun", gun="at", unlock=1200, slow=true, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="bredasafat77_stan", gun="infantry", unlock=30,},
				{priority=0.5, class=UnitClass.Cannon,     unit="bredam31", gun="infantry", unlock=30,},
				{priority=0.6, class=UnitClass.Cannon,     unit="155mm_mle1917", gun="howitzer", reach=400, unlock=660, dear=true,},
				{priority=0.5, class=UnitClass.Cannon, unit="sfh18_towed_fin", gun="howitzer", reach=440, unlock=1200, dear=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.5, class=UnitClass.Cannon, unit="lefh18_towed_fin", gun="howitzer", reach=350, unlock=600, dear=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.5, class=UnitClass.Cannon, unit="lefh18_towed_hun", gun="howitzer", reach=350, unlock=900, dear=true,}, -- 2026-12-24 missing years and copies (BALANCE.md 0zzzzzzzzz9)
				{priority=0.5, class=UnitClass.Cannon,     unit="obice14940", gun="howitzer", reach=710, unlock=1200, dear=true,},
				{priority=0.5, class=UnitClass.Cannon,     unit="obice210", gun="howitzer", reach=560, unlock=1200, dear=true,},
				{priority=1.0, class=UnitClass.Cannon,   unit="maxim_fin(axis_minor)", gun="infantry", unlock=30,},
				{priority=0.5, class=UnitClass.Cannon,     unit="brixia45_seq", gun="mortar", reach=150, unlock=10,},
			},
		},
	},

}
