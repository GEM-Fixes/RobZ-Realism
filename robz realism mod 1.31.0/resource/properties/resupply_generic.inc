


;###############################################################################
;####################	new ammo boxes/trucks	################################
;###############################################################################

; BARRAGE ROWS (2026-12-31, owner: "Weapons that fire barrage should resupply the entire barrage amount per resupply tick. Use the
; largest if it overlaps. Account for the calliope. ... a partial draw of the amount is allowed.")
; The engine draws a row whole or not at all: with fewer points left than {value} the row gives nothing (eSupplyZoneExtender.cpp TakeSupply).
; So a barrage is written as several equal rows of a few rounds. One resupply runs through all of them: it gives the whole barrage,
; or as many rows as the points and the missing rounds allow. A round costs what it cost before.
; - Rocket launcher: rows x rounds = the largest full load that fires this rocket (Calliope 60, it fires them 20 at a time; BM-8 48).
; - Gun with a barrage: a gun with two modes (direct fire, barrage) draws from the rows with each of them, so half of the largest barrage is
;   written here (6 shells: 3). A gun with one mode, or that has none of the round in its own load, draws with one: then rows for all of it.
;   A gun without a barrage that fires the same shell draws as many rows as there are.
; - Armour-piercing, HEAT and other aimed rounds are no barrage: one row, as before.
; A new launcher or barrage gun: add its rows here, in every list that has the round.

;                               	GERMAN
; truck_ammo_ger_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_ger_art")
(define "truck_ammo_ger_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 20}}
			{item "bullet152" "rus" "ap" "ammo" 1 {max 8}{value 150}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet47_ita" "ap" "ammo" 3 {max 32}{value 20}}
			{item "bullet75" "us" "ap" "ammo" 2 {max 10}{value 40}}
			{item "bullet75_ita" "ap" "ammo" 2 {max 13}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 75}{value 30}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 28}{value 40}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 30}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}{value 10}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bullet76" "rus" "br350a" "ammo" 2 {max 25}{value 40}}
			{item "bullet76" "rus" "br350sp" "ammo" 2 {max 5}{value 40}}
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 100}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 100}}
			{item "bullet15" "ammo" 25 {max 1000}{value 20}}
			{item "bullet152" "rus" "fg" "ammo" 1 {max 28}{value 150}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 150}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 150}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "Fix the french ones" - was 3 for 20; now the price of the US 155 mm, captured
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 40}{value 30}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 35}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 25}{value 20}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 50
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 30
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "mortar120" "rus" "fg" "ammo" 1 {max 6}{value 90}}
			{item "mortar120" "rus" "hefg" "ammo" 1 {max 3}{value 90}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "g43_mag" "mauser" "ammo" 20 {max 80}}
			{item "fg42_mag" "ammo" 20 {max 160}}
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mp28_mag" "ammo" 90 {max 180}}
			{item "mp28_50_mag" "ammo" 50 {max 150}}
			{item "mp40_mag" "ammo" 96 {max 192}}
			{item "mab_38a_mag" "ammo" 120 {max 200}}
			{item "stg44_mag" "ammo" 90 {max 180}}
			{item "mg_mauser" "drum" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 100}{value 2}}	; 2026-12-24 owner: "Fix all of these": the armour-piercing rounds of the rifle-calibre guns had no row, so what was fired was gone; new rows after each ball row, up to what a soldier's kit holds (belts 100), value 2 as the .50 AP (captured: 10)
			{item "zb30_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 600, capped at 250 (machine gun resupply)
			{item "k98_grenade" "fg" 1 {max 10}{value 2}}
			{item "k98_grenade" "ap" 1 {max 5}{value 2}}
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}

			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: 7.92x94 of the PzB 39, was the shared ptr
			{item "ptr" "ammo" 5 {max 20}{value 10}}	; 2026-12-30 owner's split rule: 14.5 mm of the captured PTRD, 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 100}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "mortar120" "ger" "fg" "ammo" 1 {max 100}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			{item "mortar120" "ger" "sm" "ammo" 1 {max 100}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			;
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 1000}

			{item "bullet37" "ger" "zenite" "aphe" "ammo" 10 {max 1000}{value 2}}
			{item "bullet37" "ger" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}

			{item "bullet37" "ger" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet50" "ger" "apc" "ammo" 3 {max 100}{value 3}}
			{item "bullet50" "ger" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet50" "gerl" "apc" "ammo" 3 {max 100}{value 3}}
			{item "bullet50" "gerl" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 10}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 10}{value 3}}

			{item "bullet75" "gers" "apc" "ammo" 2 {max 50}{value 3}}
			{item "bullet75" "gers" "fg" "ammo" 2 {max 50}{value 3}}
			{item "bullet75" "gers" "sm" "ammo" 1 {max 6}{value 2}}	; 2026-11-29 (rounds-axis-2): KwK 37 smoke; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)

			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 50}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "ger" "fg" "ammo" 1 {max 50}{value 2}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 50}{value 2}}

			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet76_ger" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 50}{value 5}}
			{item "bullet76_ger" "fg" "ammo" 2 {max 50}{value 5}}

			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 50}{value 5}}

			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "ger" "fg" "ammo" 2 {max 40}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet88" "ger" "fg" "ammo" 2 {max 40}{value 5}}

			{item "bullet88" "gerl" "apcbc" "ammo" 2 {max 40}{value 6}}
			{item "bullet88" "gerl" "fg" "ammo" 2 {max 40}{value 6}}

			{item "bullet105" "ger" "apc" "ammo" 1 {max 10}{value 6}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 30}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 30}{value 6}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 9}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)
			{item "bullet105" "ger" "sm" "ammo" 1 {max 9}{value 3}}

			{item "bullet128" "ger" "apc" "ammo" 1 {max 25}{value 10}}
			{item "bullet128" "ger" "apcbc" "ammo" 1 {max 25}{value 10}}
			{item "bullet128" "ger" "fg" "ammo" 1 {max 14}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet128" "ger" "fg" "ammo" 1 {max 14}{value 10}}
			;
			{item "bullet150" "ger" "fg" "ammo" 1 {max 15}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "fg" "ammo" 1 {max 15}{value 15}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 8}}
			{item "bullet150" "gers" "fg" "ammo" 1 {max 29}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "gers" "fg" "ammo" 1 {max 29}{value 15}}
			{item "bullet150" "gers" "sm" "ammo" 1 {max 6}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet150" "gers" "sm" "ammo" 1 {max 6}{value 8}}
			;
			{item "bullet170" "ger" "fg" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet210" "ammo" 1 {max 3}{value 40}}

			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 30}{value 10}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 10 (engine reads value as an integer, rounded up)
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel42" "ammo" 1 {max 30}{value 15}}
			{item "nebel" "fg" "ammo" 1 {max 30}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1
			{item "nebel" "fg" "ammo" 1 {max 30}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 30}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 30}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 30}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 30}{value 25}}
			;{item "nebel" "incendiary" "ammo" 1 {max 30}{value 25}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_ger_special only; this row was here: count 1, max 30, value 25
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 12 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 10
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "ammo" 4 {max 48}{value 15}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 12 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 10 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}
			{item "8cm_wurfgranate" "sm" "ammo" 4 {max 48}{value 8}}

			{item "sturmtiger" "ammo" 1 {max 30}{value 50}}
			{item "bullet600" "60cm_light" "ammo" 1 {max 30}{value 75}}
			{item "bullet600" "60cm_heavy" "ammo" 1 {max 30}{value 100}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet30" "ger" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet30" "ger" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 100}{value 3}}
			;{item "bullet28" "apcr" "ammo" 3 {max 100}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_ger_special only; this row was here: count 3, max 100, value 3
			{item "bullet28" "fg" "ammo" 3 {max 100}{value 3}}
			{item "k98_grenade" "ap2" "ammo" 1 {max 5}{value 2}}
			{item "k98_grenade" "ap3" "ammo" 1 {max 5}{value 2}}
			{item "dp27_mag" "ammo" 94 {max 235}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 1504
			{item "mosin_clip" "ammo" 20 {max 60}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 40
			{item "ppsh41_mag" "ammo" 70 {max 140}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 210
			{item "ppsh_mag" "ammo" 71 {max 213}{value 10}}	; captured: value 10 x 1
			{item "dt29_mag" "ammo" 120 {max 250}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 1560; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2460, capped at 250 (machine gun resupply)
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 10}}
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 42}{value 40}}	; captured: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 50
			{item "bullet76" "rus" "fg" "ammo" 1 {max 46}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: captured: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 64
			{item "bullet76" "rus" "fg" "ammo" 1 {max 46}{value 20}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 46}{value 20}}
			{item "bullet85" "rus" "aphebc" "ammo" 2 {max 20}{value 50}}	; captured: value 10 x 5; 2026-11-30 owner: "49.2 cap to load" - max was 50
			{item "bullet85" "rus" "fg" "ammo" 2 {max 37}{value 50}}	; captured: value 10 x 5; 2026-11-30 owner: "49.2 cap to load" - max was 50

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bullet88" "eng" "ap" "ammo" 2 {max 6}{value 50}}	; captured 25-pdr, as its HE row
			{item "smoke" "ammo" 3 {max 3}{value 1}}	; smoke launcher of the Panther D
			{item "katusha" "ammo" 1 {max 32}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 16 rows, was 1 of 2 for 300; before: captured BM-13, imported: 10 x the home price
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
			{item "katusha" "ammo" 1 {max 32}{value 150}}
		}
		{radius 			10}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				500}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

; halftrack_ammo_ger_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("halftrack_ammo_ger_art")
(define "halftrack_ammo_ger_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 20}}
			{item "bullet152" "rus" "ap" "ammo" 1 {max 8}{value 150}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet47_ita" "ap" "ammo" 3 {max 32}{value 20}}
			{item "bullet75" "us" "ap" "ammo" 2 {max 10}{value 40}}
			{item "bullet75_ita" "ap" "ammo" 2 {max 13}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 75}{value 30}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 28}{value 40}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 30}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}{value 10}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bullet76" "rus" "br350a" "ammo" 2 {max 25}{value 40}}
			{item "bullet76" "rus" "br350sp" "ammo" 2 {max 5}{value 40}}
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 100}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 100}}
			{item "bullet15" "ammo" 25 {max 1000}{value 20}}
			{item "bullet152" "rus" "fg" "ammo" 1 {max 28}{value 150}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 150}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 150}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "Fix the french ones" - was 3 for 20; now the price of the US 155 mm, captured
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 40}{value 30}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 35}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 25}{value 20}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 50
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 30
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "mortar120" "rus" "fg" "ammo" 1 {max 6}{value 90}}
			{item "mortar120" "rus" "hefg" "ammo" 1 {max 3}{value 90}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 30}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 30}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 30}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "mortar120" "ger" "fg" "ammo" 1 {max 10}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			{item "mortar120" "ger" "sm" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 100}{value 2}}

			{item "bullet37" "ger" "zenite" "aphe" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "ger" "zenite" "fg" "ammo" 10 {max 100}{value 2}}

			{item "bullet37" "ger" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 10}{value 3}}

			{item "bullet50" "ger" "apc" "ammo" 3 {max 8}{value 3}}
			{item "bullet50" "ger" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet50" "gerl" "apc" "ammo" 3 {max 8}{value 3}}
			{item "bullet50" "gerl" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 7}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 7}{value 3}}

			{item "bullet75" "gers" "apc" "ammo" 2 {max 7}{value 3}}
			{item "bullet75" "gers" "fg" "ammo" 2 {max 7}{value 3}}

			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "ger" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 7}{value 2}}

			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet76_ger" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 7}{value 5}}
			{item "bullet76_ger" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet88" "ger" "fg" "ammo" 2 {max 7}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet88" "ger" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet88" "gerl" "apcbc" "ammo" 2 {max 7}{value 6}}
			{item "bullet88" "gerl" "fg" "ammo" 2 {max 7}{value 6}}

			{item "bullet105" "ger" "apc" "ammo" 1 {max 6}{value 6}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 6}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 6}{value 6}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 6}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)
			{item "bullet105" "ger" "sm" "ammo" 1 {max 6}{value 3}}

			{item "bullet128" "ger" "apc" "ammo" 1 {max 6}{value 10}}
			{item "bullet128" "ger" "apcbc" "ammo" 1 {max 6}{value 10}}
			{item "bullet128" "ger" "fg" "ammo" 1 {max 6}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet128" "ger" "fg" "ammo" 1 {max 6}{value 10}}
			;
			{item "bullet150" "ger" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 5}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet150" "ger" "sm" "ammo" 1 {max 5}{value 8}}
			{item "bullet150" "gers" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "gers" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet150" "gers" "sm" "ammo" 1 {max 5}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet150" "gers" "sm" "ammo" 1 {max 5}{value 8}}
			;
			{item "bullet170" "ger" "fg" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet210" "ammo" 1 {max 3}{value 40}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bullet88" "eng" "ap" "ammo" 2 {max 6}{value 50}}	; captured 25-pdr, as its HE row
			{item "smoke" "ammo" 3 {max 3}{value 1}}	; smoke launcher of the Panther D
		}
		{radius 			8}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				150}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

; box_ammo_ger_special: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_ger_special")
(define "box_ammo_ger_special"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet122" "rus" "heat" "ammo" 1 {max 4}{value 75}}	; 2026-12-30: was value 100, more than this source holds (limit 75), so it never gave a round
			{item "bullet47_ita" "cu" "ammo" 1 {max 2}{value 50}}
			{item "bullet75_ita" "cu" "ammo" 1 {max 5}{value 50}}
			{item "bullet76" "rus" "heat" "ammo" 1 {max 5}{value 60}}
			{item "mortar120" "rus" "inc" "ammo" 1 {max 3}{value 75}}	; 2026-12-30: was value 150, more than this source holds (limit 75), so it never gave a round
			;
			{item "bullet20" "ger" "zenite" "apcr" "ammo" 20 {max 80}{value 2}}
			{item "bullet28" "apcr" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, was in truck_ammo_ger_art, box_ammo_ger_art; numbers as the like row bullet37 ger apcr of this crate

			{item "bullet37" "ger" "apcr" "ammo" 1 {max 10}{value 2}}
			{item "bullet37" "ger" "heat" "ammo" 1 {max 10}{value 2}}

			{item "bullet50" "ger" "apcr" "ammo" 1 {max 10}{value 3}}

			{item "bullet50" "gerl" "apcr" "ammo" 1 {max 10}{value 3}}
			{item "bullet50" "gerl" "heat" "ammo" 1 {max 10}{value 3}}

			{item "bullet75" "gerlg" "heat" "ammo" 1 {max 10}{value 4}}
			{item "bullet75" "gerlg" "heata" "ammo" 1 {max 10}{value 4}}
			{item "bullet75" "gerlg" "heatb" "ammo" 1 {max 10}{value 4}}
			{item "bullet75" "gerlg" "heatc" "ammo" 1 {max 10}{value 4}}

			{item "bullet75" "gers" "heat" "ammo" 1 {max 10}{value 4}}
			{item "bullet75" "gers" "heata" "ammo" 1 {max 10}{value 4}}
			{item "bullet75" "gers" "heatb" "ammo" 1 {max 10}{value 4}}
			{item "bullet75" "gers" "heatc" "ammo" 1 {max 10}{value 4}}

			{item "bullet75" "ger" "apcr" "ammo" 1 {max 10}{value 5}}
			{item "bullet75" "ger" "heatb" "ammo" 1 {max 10}{value 5}}
			{item "bullet75" "ger" "heatc" "ammo" 1 {max 10}{value 5}}

			{item "bullet75" "gerp" "apcr" "ammo" 1 {max 10}{value 6}}
			{item "bullet76_ger" "apcr" "ammo" 1 {max 10}{value 6}}
			{item "bullet75" "gerp" "heatb" "ammo" 1 {max 10}{value 6}}
			{item "bullet76_ger" "heatb" "ammo" 1 {max 10}{value 6}}
			{item "bullet75" "gerp" "heatc" "ammo" 1 {max 10}{value 6}}

			{item "bullet75" "gerl" "apcr" "ammo" 1 {max 10}{value 6}}

			{item "bullet88" "ger" "apcr" "ammo" 1 {max 10}{value 6}}
			{item "bullet88" "ger" "heat" "ammo" 1 {max 10}{value 6}}

			{item "bullet88" "gerl" "apcr" "ammo" 1 {max 10}{value 7}}
			{item "bullet88" "gerl" "heat" "ammo" 1 {max 10}{value 7}}

			{item "bullet105" "ger" "heat" "ammo" 1 {max 6}{value 8}}

			{item "bullet150" "gers" "heat" "ammo" 1 {max 9}{value 15}}	; 2026-11-30 owner: "50.3 ... yes raise the limit" - max was 3
			{item "nebel" "incendiary" "ammo" 1 {max 20}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, was in truck_ammo_ger_art, box_ammo_ger_art; no like row here: own numbers of the box_ammo_ger_art row
			{item "nebel" "incendiary" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "incendiary" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "incendiary" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "incendiary" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "incendiary" "ammo" 1 {max 20}{value 25}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet30" "ger" "zenite" "apcr" "ammo" 20 {max 80}{value 2}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				75}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_ger_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_ger_art")
(define "box_ammo_ger_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 20}}
			{item "bullet152" "rus" "ap" "ammo" 1 {max 8}{value 80}}	; 2026-12-30: was value 150, more than this source holds (limit 80), so it never gave a round
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet47_ita" "ap" "ammo" 3 {max 32}{value 20}}
			{item "bullet75" "us" "ap" "ammo" 2 {max 10}{value 40}}
			{item "bullet75_ita" "ap" "ammo" 2 {max 13}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 75}{value 30}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 28}{value 40}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 30}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}{value 10}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bullet76" "rus" "br350a" "ammo" 2 {max 25}{value 40}}
			{item "bullet76" "rus" "br350sp" "ammo" 2 {max 5}{value 40}}
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30: was value 100, more than this source holds (limit 80), so it never gave a round
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 80}}
			{item "bullet15" "ammo" 25 {max 1000}{value 20}}
			{item "bullet152" "rus" "fg" "ammo" 1 {max 28}{value 80}}	; 2026-12-30: was value 150, more than this source holds (limit 80), so it never gave a round
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30: was value 150, more than this source holds (limit 80), so it never gave a round
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 80}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 6}{value 80}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "Fix the french ones" - was 3 for 20; now the price of the US 155 mm, captured (this source holds 80)
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 80}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 80}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 40}{value 30}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 35}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 65}{value 20}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 25}{value 20}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 50
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 30
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "mortar120" "rus" "fg" "ammo" 1 {max 6}{value 80}}	; 2026-12-30: was value 90, more than this source holds (limit 80), so it never gave a round
			{item "mortar120" "rus" "hefg" "ammo" 1 {max 3}{value 80}}	; 2026-12-30: was value 90, more than this source holds (limit 80), so it never gave a round
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 30}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 30}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 30}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "mortar120" "ger" "fg" "ammo" 1 {max 10}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			{item "mortar120" "ger" "sm" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}

			{item "bullet37" "ger" "zenite" "aphe" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "ger" "zenite" "fg" "ammo" 10 {max 100}{value 2}}

			{item "bullet37" "ger" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 10}{value 3}}

			{item "bullet50" "ger" "apc" "ammo" 3 {max 8}{value 3}}
			{item "bullet50" "ger" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet50" "gerl" "apc" "ammo" 3 {max 8}{value 3}}
			{item "bullet50" "gerl" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 7}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 7}{value 3}}

			{item "bullet75" "gers" "apc" "ammo" 2 {max 7}{value 3}}
			{item "bullet75" "gers" "fg" "ammo" 2 {max 7}{value 3}}

			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "ger" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 7}{value 2}}

			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet76_ger" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 7}{value 5}}
			{item "bullet76_ger" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet88" "ger" "fg" "ammo" 2 {max 7}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet88" "ger" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet88" "gerl" "apcbc" "ammo" 2 {max 7}{value 6}}
			{item "bullet88" "gerl" "fg" "ammo" 2 {max 7}{value 6}}

			{item "bullet105" "ger" "apc" "ammo" 1 {max 6}{value 6}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 6}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 6}{value 6}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 6}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)
			{item "bullet105" "ger" "sm" "ammo" 1 {max 6}{value 3}}

			{item "bullet128" "ger" "apc" "ammo" 1 {max 6}{value 10}}
			{item "bullet128" "ger" "apcbc" "ammo" 1 {max 6}{value 10}}
			{item "bullet128" "ger" "fg" "ammo" 1 {max 6}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet128" "ger" "fg" "ammo" 1 {max 6}{value 10}}
			;
			{item "bullet150" "ger" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 5}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet150" "ger" "sm" "ammo" 1 {max 5}{value 8}}
			;
			{item "bullet150" "gers" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "gers" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet150" "gers" "sm" "ammo" 1 {max 5}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet150" "gers" "sm" "ammo" 1 {max 5}{value 8}}
			;
			{item "bullet170" "ger" "fg" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet210" "ammo" 1 {max 3}{value 40}}

			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 20}{value 10}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 10 (engine reads value as an integer, rounded up)
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 20}{value 5}}
			{item "nebel42" "ammo" 1 {max 20}{value 15}}
			{item "nebel" "fg" "ammo" 1 {max 20}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1
			{item "nebel" "fg" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 20}{value 25}}
			{item "nebel" "fg" "ammo" 1 {max 20}{value 25}}
			;{item "nebel" "incendiary" "ammo" 1 {max 20}{value 25}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_ger_special only; this row was here: count 1, max 20, value 25

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet30" "ger" "zenite" "ap" "ammo" 10 {max 200}{value 2}}
			{item "bullet30" "ger" "zenite" "fg" "ammo" 10 {max 800}{value 2}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 10}{value 3}}
			;{item "bullet28" "apcr" "ammo" 3 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_ger_special only; this row was here: count 3, max 10, value 3
			{item "bullet28" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 42}{value 40}}	; captured: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet76" "rus" "fg" "ammo" 1 {max 46}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: captured: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet76" "rus" "fg" "ammo" 1 {max 46}{value 20}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 46}{value 20}}
			{item "bullet85" "rus" "aphebc" "ammo" 2 {max 20}{value 50}}	; captured: value 10 x 5; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet85" "rus" "fg" "ammo" 2 {max 37}{value 50}}	; captured: value 10 x 5; 2026-11-30 owner: "49.2 cap to load" - max was 7

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bullet88" "eng" "ap" "ammo" 2 {max 6}{value 50}}	; captured 25-pdr, as its HE row
			{item "smoke" "ammo" 3 {max 3}{value 1}}	; smoke launcher of the Panther D
			{item "katusha" "ammo" 1 {max 32}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 16 rows, was 1; before: captured BM-13, imported: 10 x the home price, held to what this source holds
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
			{item "katusha" "ammo" 1 {max 32}{value 80}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				80}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; truck_ammo_ger_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_ger_inf")
(define "truck_ammo_ger_inf"
	{extender "supply_zone"
		{resupply
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "g43_mag" "mauser" "ammo" 20 {max 80}}
			{item "fg42_mag" "ammo" 20 {max 160}}
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mp28_mag" "ammo" 90 {max 180}}
			{item "mp28_50_mag" "ammo" 50 {max 150}}
			{item "mp40_mag" "ammo" 96 {max 192}}
			{item "mab_38a_mag" "ammo" 120 {max 200}}
			{item "stg44_mag" "ammo" 90 {max 180}}
			{item "mg_mauser" "drum" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "zb30_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "k98_grenade" "fg" 1 {max 10}{value 2}}
			{item "k98_grenade" "ap" 1 {max 5}{value 2}}

			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: 7.92x94 of the PzB 39, was the shared ptr
			{item "ptr" "ammo" 5 {max 20}{value 10}}	; 2026-12-30 owner's split rule: 14.5 mm of the captured PTRD, 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 100}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "bullet37" "ger" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 100}{value 3}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "flaer" "ammo" 5 {max 50}{value 15}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 100}{value 3}}
			{item "k98_grenade" "ap2" "ammo" 1 {max 5}{value 2}}
			{item "k98_grenade" "ap3" "ammo" 1 {max 5}{value 2}}
			{item "dp27_mag" "ammo" 94 {max 235}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 1034
			{item "mosin_clip" "ammo" 20 {max 60}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 40
			{item "ppsh41_mag" "ammo" 70 {max 140}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 210
			{item "ppsh_mag" "ammo" 71 {max 213}{value 10}}	; captured: value 10 x 1
			{item "dt29_mag" "ammo" 120 {max 250}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 1080; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2460, capped at 250 (machine gun resupply)
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 10}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 2}}
			{item "bullet37" "ger" "zenite" "aphe" "ammo" 10 {max 1000}{value 2}}
			{item "bullet37" "ger" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			{item "bullet28" "fg" "ammo" 3 {max 100}{value 3}}
			{item "bullet30" "ger" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet30" "ger" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "ppd40_mag" "ammo" 71 {max 142}{value 10}}
			{item "svt40_mag" "ammo" 20 {max 20}{value 10}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 75}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 40}{value 30}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "7x57" "ammo" 20 {max 120}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 30}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 20}}
			{item "7x51" "ammo" 20 {max 200}{value 10}}
			{item "13x96" "ammo" 20 {max 200}{value 10}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}{value 10}}
			{item "garand_clip" "ammo" 20 {max 64}{value 10}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 20}}
			{item "bullet47_ita" "ap" "ammo" 3 {max 32}{value 20}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 35}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet15" "ammo" 25 {max 1000}{value 20}}
		}
		{radius 			10}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				300}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; halftrack_ammo_ger_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("halftrack_ammo_ger_inf")
(define "halftrack_ammo_ger_inf"
	{extender "supply_zone"
		{resupply
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "g43_mag" "mauser" "ammo" 20 {max 80}}
			{item "fg42_mag" "ammo" 20 {max 160}}
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mp28_mag" "ammo" 90 {max 180}}
			{item "mp28_50_mag" "ammo" 50 {max 150}}
			{item "mp40_mag" "ammo" 96 {max 192}}
			{item "mab_38a_mag" "ammo" 120 {max 200}}
			{item "stg44_mag" "ammo" 90 {max 180}}
			{item "mg_mauser" "drum" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "zb30_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "k98_grenade" "fg" 1 {max 10}{value 2}}
			{item "k98_grenade" "ap" 1 {max 5}{value 2}}

			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: 7.92x94 of the PzB 39, was the shared ptr
			{item "ptr" "ammo" 5 {max 20}{value 10}}	; 2026-12-30 owner's split rule: 14.5 mm of the captured PTRD, 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 10}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "bullet37" "ger" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 10}{value 3}}
		}
		{radius 			8}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				150}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_small_ger: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_small_ger")
(define "box_ammo_small_ger"
	{extender "supply_zone"
		{resupply
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "g43_mag" "mauser" "ammo" 20 {max 80}}
			{item "fg42_mag" "ammo" 20 {max 160}}
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mp28_mag" "ammo" 90 {max 180}}
			{item "mp28_50_mag" "ammo" 50 {max 150}}
			{item "mp40_mag" "ammo" 96 {max 192}}
			{item "mab_38a_mag" "ammo" 120 {max 200}}
			{item "stg44_mag" "ammo" 90 {max 180}}
			{item "mg_mauser" "drum" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "zb30_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "k98_grenade" "fg" 1 {max 10}{value 5}}
			{item "k98_grenade" "ap" 1 {max 5}{value 5}}

			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: 7.92x94 of the PzB 39, was the shared ptr
			{item "ptr" "ammo" 5 {max 20}{value 10}}	; 2026-12-30 owner's split rule: 14.5 mm of the captured PTRD, 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 10}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 2}}
			{item "bullet37" "ger" "zenite" "aphe" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "ger" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 10}{value 3}}
			{item "bullet28" "fg" "ammo" 3 {max 10}{value 3}}
			{item "k98_grenade" "ap2" "ammo" 1 {max 5}{value 2}}
			{item "bullet30" "ger" "zenite" "ap" "ammo" 10 {max 200}{value 2}}
			{item "bullet30" "ger" "zenite" "fg" "ammo" 10 {max 800}{value 2}}
			{item "k98_grenade" "ap3" "ammo" 1 {max 5}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "ppd40_mag" "ammo" 71 {max 142}{value 10}}
			{item "svt40_mag" "ammo" 20 {max 20}{value 10}}
			{item "mosin_clip" "ammo" 20 {max 60}{value 10}}
			{item "dp27_mag" "ammo" 94 {max 235}{value 10}}
			{item "dt29_mag" "ammo" 120 {max 250}{value 10}}
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 10}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 75}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 40}{value 30}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "7x57" "ammo" 20 {max 120}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "ppsh_mag" "ammo" 71 {max 213}{value 10}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 30}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 20}}
			{item "7x51" "ammo" 20 {max 200}{value 10}}
			{item "13x96" "ammo" 20 {max 200}{value 10}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}{value 10}}
			{item "garand_clip" "ammo" 20 {max 64}{value 10}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 20}}
			{item "bullet47_ita" "ap" "ammo" 3 {max 32}{value 20}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 35}{value 20}}
			{item "ppsh41_mag" "ammo" 70 {max 140}{value 10}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet15" "ammo" 25 {max 1000}{value 20}}
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				30}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_ger_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_ger_inf")
(define "box_ammo_ger_inf"
	{extender "supply_zone"
		{resupply
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "g43_mag" "mauser" "ammo" 20 {max 80}}
			{item "fg42_mag" "ammo" 20 {max 160}}
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mp28_mag" "ammo" 90 {max 180}}
			{item "mp28_50_mag" "ammo" 50 {max 150}}
			{item "mp40_mag" "ammo" 96 {max 192}}
			{item "mab_38a_mag" "ammo" 120 {max 200}}
			{item "stg44_mag" "ammo" 90 {max 180}}
			{item "mg_mauser" "drum" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "zb30_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "k98_grenade" "fg" 1 {max 10}{value 5}}
			{item "k98_grenade" "ap" 1 {max 5}{value 5}}

			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: 7.92x94 of the PzB 39, was the shared ptr
			{item "ptr" "ammo" 5 {max 20}{value 10}}	; 2026-12-30 owner's split rule: 14.5 mm of the captured PTRD, 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 10}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "bullet37" "ger" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 10}{value 3}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "flaer" "ammo" 5 {max 50}{value 15}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 10}{value 3}}
			{item "k98_grenade" "ap2" "ammo" 1 {max 5}{value 5}}
			{item "k98_grenade" "ap3" "ammo" 1 {max 5}{value 5}}
			{item "dp27_mag" "ammo" 47 {max 235}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 141
			{item "mosin_clip" "ammo" 20 {max 60}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 40
			{item "ppsh41_mag" "ammo" 70 {max 140}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 210
			{item "ppsh_mag" "ammo" 71 {max 213}{value 10}}	; captured: value 10 x 1
			{item "dt29_mag" "ammo" 60 {max 250}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 240; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2460, capped at 250 (machine gun resupply)
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 10}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 2}}
			{item "bullet37" "ger" "zenite" "aphe" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "ger" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet28" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet30" "ger" "zenite" "ap" "ammo" 10 {max 200}{value 2}}
			{item "bullet30" "ger" "zenite" "fg" "ammo" 10 {max 800}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "ppd40_mag" "ammo" 71 {max 142}{value 10}}
			{item "svt40_mag" "ammo" 20 {max 20}{value 10}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 75}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 40}{value 30}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "7x57" "ammo" 20 {max 120}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 30}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 20}}
			{item "7x51" "ammo" 20 {max 200}{value 10}}
			{item "13x96" "ammo" 20 {max 200}{value 10}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}{value 10}}
			{item "garand_clip" "ammo" 20 {max 64}{value 10}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 20}}
			{item "bullet47_ita" "ap" "ammo" 3 {max 32}{value 20}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 35}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet15" "ammo" 25 {max 1000}{value 20}}
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

;###############################################################################
;                               	JAPAN
; truck_ammo_jap_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_jap_art")
(define "truck_ammo_jap_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet37" "ger" "ap" "ammo" 3 {max 16}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet75" "us" "ap" "ammo" 2 {max 17}{value 40}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 18}{value 40}}
			{item "british303_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 32}{value 30}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 24}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "us" "fg" "ammo" 1 {max 24}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 24}{value 20}}
			{item "mortar81" "eng" "fg" "ammo" 2 {max 12}{value 30}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 6}{value 20}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "arisaka6-5_clip" "ammo" 20 {max 60}}
			{item "arisaka7-7_clip" "ammo" 20 {max 60}}
			{item "nambu_mag" "ammo" 32 {max 32}}
			{item "type2_mag" "ammo" 50 {max 150}}
			{item "type100_mag" "ammo" 90 {max 180}}
			{item "type92_strip" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "type96_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "type97_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "type99_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)

			{item "rifle" "ammo" 20 {max 60}}
			{item "6_5rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 90	{max 180}}
			{item "6_5mgun" "ammo" 90 {max 180}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "ptr20" "apt" "ammo" 5 {max 25}}	; 2026-12-28 owner: "Can the Japan 20 mm at rifle? reload from resupply": no list had a round of the Type 97, because the file names of ptr and ptr_fg did not hold its word ptr20; new line, up to the largest kit (25)
			{item "ptr20he" "fg" "ammo" 5 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "type_4" "ammo" 1	{max 6}}
			{item "rifle_grenade_at" "ammo" 1 {max 5}{value 2}}
			{item "5cm_grenade" "fg" "ammo" 2 {max 8}{value 2}}
			{item "mortar90" "fg" "ammo" 2 {max 100}{value 3}}
			{item "mortar150" "fg" "ammo" 1 {max 100}{value 11}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 7
			;
			{item "bullet20" "jap" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "jap" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}

			{item "bullet37" "jap" "aphe" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "jap" "fg" "ammo" 3 {max 100}{value 3}}

			;{item "bullet47" "jap" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 100}{value 3}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet57" "jap" "aphe" "ammo" 3 {max 100}{value 3}}
			{item "bullet57" "jap" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet75" "japs" "aphe" "ammo" 2 {max 50}{value 3}}
			{item "bullet75" "japs" "fg" "ammo" 2 {max 50}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "japs" "fg" "ammo" 2 {max 50}{value 3}}
			;{item "bullet75" "japs" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_jap_special (there count 1, max 10, value 5); value 5 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3

			;{item "bullet75" "jap" "ap" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "jap" "aphe" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "jap" "aphe2" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 50}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "jap" "fg" "ammo" 1 {max 50}{value 2}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 50}{value 2}}
			; 2026-12-04 SC-S01 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet75" "jap" "shrapnel" "ammo" 1 {max 10}{value 4}} moved to the sub-mod robz shrapnel canister

			;{item "bullet75" "japl" "ap" "ammo" 2 {max 50}{value 5}}
			{item "bullet75" "japl" "aphe" "ammo" 2 {max 50}{value 5}}
			{item "bullet75" "japl" "aphe2" "ammo" 2 {max 50}{value 5}}
			{item "bullet75" "japl" "fg" "ammo" 2 {max 50}{value 5}}

			;{item "bullet88" "jap" "ap" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "jap" "aphe" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "jap" "fg" "ammo" 2 {max 50}{value 5}}

			{item "bullet105" "jap" "fg" "ammo" 1 {max 10}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "jap" "fg" "ammo" 1 {max 10}{value 6}}
			; 2026-12-04 SC-S02 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet105" "jap" "shrapnel" "ammo" 1 {max 10}{value 6}} moved to the sub-mod robz shrapnel canister

			{item "bullet105" "japl" "aphe" "ammo" 1 {max 30}{value 6}}
			{item "bullet105" "japl" "fg" "ammo" 1 {max 30}{value 6}}
			;
			{item "bullet120" "jap" "fg" "ammo" 1 {max 30}{value 10}}

			{item "bullet150" "jap" "fg" "ammo" 1 {max 30}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "jap" "fg" "ammo" 1 {max 30}{value 15}}
			;{item "bullet150" "jap" "wp" "ammo" 1 {max 5}{value 8}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_jap_special (there count 1, max 5, value 15); value 15 halved to 8 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 8

			{item "20cm_rocket" "ammo" 1 {max 10}{value 20}}
			;
			{item "30cm_rocket" "ammo" 1 {max 10}{value 30}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "type99_grenade" "fg" "ammo" 1 {max 5}{value 2}}
		}
		{radius 			10}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				500}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_jap_special: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_jap_special")
(define "box_ammo_jap_special"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet37" "ger" "heat" "ammo" 1 {max 5}{value 20}}
			{item "bullet57" "jap" "heat" "ammo" 1 {max 10}{value 3}}

			{item "bullet75" "japs" "heat" "ammo" 1 {max 10}{value 5}}
			{item "bullet75" "japs" "wp" "ammo" 1 {max 10}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet75" "japs" "wp" "ammo" 1 {max 10}{value 5}}
			{item "bullet75" "japs" "wp" "ammo" 1 {max 10}{value 5}}

			{item "bullet75" "japl" "aphe3" "ammo" 1 {max 48}{value 5}}	; 2026-11-30 owner: "49.4 a" - max was 10, raised to the start load

			{item "bullet105" "jap" "heat" "ammo" 1 {max 6}{value 8}}

			{item "bullet120" "jap" "heat" "ammo" 1 {max 6}{value 10}}

			{item "bullet150" "jap" "wp" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet150" "jap" "wp" "ammo" 1 {max 5}{value 15}}
			{item "bullet150" "jap" "wp" "ammo" 1 {max 5}{value 15}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				75}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_jap_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_jap_art")
(define "box_ammo_jap_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet37" "ger" "ap" "ammo" 3 {max 16}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet75" "us" "ap" "ammo" 2 {max 17}{value 40}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 18}{value 40}}
			{item "british303_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 32}{value 30}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 24}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "us" "fg" "ammo" 1 {max 24}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 24}{value 20}}
			{item "mortar81" "eng" "fg" "ammo" 2 {max 12}{value 30}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 6}{value 20}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "5cm_grenade" "fg" "ammo" 2 {max 16}{value 2}}
			{item "mortar90" "fg" "ammo" 2 {max 30}{value 3}}
			{item "mortar150" "fg" "ammo" 1 {max 10}{value 11}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 7
			;
			{item "bullet20" "jap" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "jap" "zenite" "fg" "ammo" 10 {max 200}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}

			{item "bullet37" "jap" "aphe" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "jap" "fg" "ammo" 3 {max 10}{value 3}}

			;{item "bullet47" "jap" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 10}{value 3}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 10}{value 3}}

			{item "bullet57" "jap" "aphe" "ammo" 3 {max 8}{value 3}}
			{item "bullet57" "jap" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet75" "japs" "aphe" "ammo" 2 {max 7}{value 3}}
			{item "bullet75" "japs" "fg" "ammo" 2 {max 12}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 7}
			{item "bullet75" "japs" "fg" "ammo" 2 {max 12}{value 3}}
			;{item "bullet75" "japs" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_jap_special (there count 1, max 10, value 5); value 5 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3

			;{item "bullet75" "jap" "ap" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "jap" "aphe" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "jap" "aphe2" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "jap" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 7}{value 2}}
			; 2026-12-04 SC-S03 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet75" "jap" "shrapnel" "ammo" 1 {max 2}{value 4}} moved to the sub-mod robz shrapnel canister

			;{item "bullet75" "japl" "ap" "ammo" 2 {max 7}{value 5}}
			{item "bullet75" "japl" "aphe" "ammo" 2 {max 7}{value 5}}
			{item "bullet75" "japl" "aphe2" "ammo" 2 {max 7}{value 5}}
			{item "bullet75" "japl" "fg" "ammo" 2 {max 32}{value 5}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 7}

			;{item "bullet88" "jap" "ap" "ammo" 2 {max 7}{value 5}}
			{item "bullet88" "jap" "aphe" "ammo" 2 {max 7}{value 5}}
			{item "bullet88" "jap" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet105" "jap" "fg" "ammo" 1 {max 6}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "jap" "fg" "ammo" 1 {max 6}{value 6}}
			; 2026-12-04 SC-S04 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet105" "jap" "shrapnel" "ammo" 1 {max 2}{value 6}} moved to the sub-mod robz shrapnel canister

			{item "bullet105" "japl" "aphe" "ammo" 1 {max 6}{value 6}}
			{item "bullet105" "japl" "fg" "ammo" 1 {max 6}{value 6}}
			;
			{item "bullet120" "jap" "fg" "ammo" 1 {max 6}{value 10}}

			{item "bullet150" "jap" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "jap" "fg" "ammo" 1 {max 5}{value 15}}
			;{item "bullet150" "jap" "wp" "ammo" 1 {max 5}{value 8}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_jap_special (there count 1, max 5, value 15); value 15 halved to 8 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 8

			{item "20cm_rocket" "ammo" 1 {max 3}{value 20}}
			;
			{item "30cm_rocket" "ammo" 1 {max 3}{value 30}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				80}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; truck_ammo_jap_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_jap_inf")
(define "truck_ammo_jap_inf"
	{extender "supply_zone"
		{resupply
			{item "arisaka6-5_clip" "ammo" 20 {max 60}}
			{item "arisaka7-7_clip" "ammo" 20 {max 60}}
			{item "nambu_mag" "ammo" 32 {max 32}}
			{item "type2_mag" "ammo" 50 {max 150}}
			{item "type100_mag" "ammo" 90 {max 180}}
			{item "type92_strip" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1020, capped at 250 (machine gun resupply)
			{item "type96_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1020, capped at 250 (machine gun resupply)
			{item "type97_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1020, capped at 250 (machine gun resupply)
			{item "type99_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1020, capped at 250 (machine gun resupply)

			{item "rifle" "ammo" 20 {max 60}}
			{item "6_5rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 90	{max 180}}
			{item "6_5mgun" "ammo" 90 {max 180}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "ptr20" "apt" "ammo" 5 {max 25}}	; 2026-12-28 owner: "Can the Japan 20 mm at rifle? reload from resupply": no list had a round of the Type 97, because the file names of ptr and ptr_fg did not hold its word ptr20; new line, up to the largest kit (25)
			{item "ptr20he" "fg" "ammo" 5 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "type_4" "ammo" 1	{max 6}}
			{item "rifle_grenade_at" "ammo" 1 {max 5}{value 2}}
			{item "5cm_grenade" "fg" "ammo" 2 {max 16}{value 2}}
			{item "mortar90" "fg" "ammo" 2 {max 100}{value 3}}
			{item "bullet37" "jap" "aphe" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "jap" "fg" "ammo" 3 {max 100}{value 3}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "flaer" "ammo" 5 {max 50}{value 15}}
			{item "type99_grenade" "fg" "ammo" 1 {max 5}{value 2}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet20" "jap" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "jap" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 100}{value 3}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 100}{value 3}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 16}{value 30}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 32}{value 30}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}{value 10}}
			{item "m1carbine_mag" "ammo" 30 {max 90}{value 10}}
			{item "bar_mag" "ammo" 40 {max 200}{value 10}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 20}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "british303_clip" "ammo" 20 {max 50}{value 10}}
			{item "bren_mag" "ammo" 112 {max 224}{value 10}}
			{item "british303_belt" "ammo" 100 {max 250}{value 10}}
		}
		{radius 			10}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				300}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; halftrack_ammo_jap_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("halftrack_ammo_jap_inf")
(define "halftrack_ammo_jap_inf"
	{extender "supply_zone"
		{resupply
			{item "arisaka6-5_clip" "ammo" 20 {max 60}}
			{item "arisaka7-7_clip" "ammo" 20 {max 60}}
			{item "nambu_mag" "ammo" 32 {max 32}}
			{item "type2_mag" "ammo" 50 {max 150}}
			{item "type100_mag" "ammo" 90 {max 180}}
			{item "type92_strip" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type96_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type97_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type99_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)

			{item "rifle" "ammo" 20 {max 60}}
			{item "6_5rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 90	{max 180}}
			{item "6_5mgun" "ammo" 90 {max 180}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "ptr20" "apt" "ammo" 5 {max 25}}	; 2026-12-28 owner: "Can the Japan 20 mm at rifle? reload from resupply": no list had a round of the Type 97, because the file names of ptr and ptr_fg did not hold its word ptr20; new line, up to the largest kit (25)
			{item "ptr20he" "fg" "ammo" 5 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "type_4" "ammo" 1	{max 6}}
			{item "rifle_grenade_at" "ammo" 1 {max 5}{value 2}}
			{item "5cm_grenade" "fg" "ammo" 2 {max 16}{value 2}}
			{item "mortar90" "fg" "ammo" 2 {max 10}{value 3}}
			{item "bullet37" "jap" "aphe" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "jap" "fg" "ammo" 3 {max 10}{value 3}}
		}
		{radius 			8}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				150}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_small_jap: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. none (not called)
(define "box_ammo_small_jap"
	{extender "supply_zone"
		{resupply
			{item "arisaka6-5_clip" "ammo" 20 {max 60}}
			{item "arisaka7-7_clip" "ammo" 20 {max 60}}
			{item "nambu_mag" "ammo" 32 {max 32}}
			{item "type2_mag" "ammo" 50 {max 150}}
			{item "type100_mag" "ammo" 90 {max 180}}
			{item "type92_strip" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type96_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type97_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type99_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)

			{item "rifle" "ammo" 20 {max 60}}
			{item "6_5rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 90	{max 180}}
			{item "6_5mgun" "ammo" 90 {max 180}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "ptr20" "apt" "ammo" 5 {max 25}}	; 2026-12-28 owner: "Can the Japan 20 mm at rifle? reload from resupply": no list had a round of the Type 97, because the file names of ptr and ptr_fg did not hold its word ptr20; new line, up to the largest kit (25)
			{item "ptr20he" "fg" "ammo" 5 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "type_4" "ammo" 1	{max 6}}
			{item "rifle_grenade_at" "ammo" 1 {max 5}{value 5}}
			{item "5cm_grenade" "fg" "ammo" 2 {max 16}{value 2}}
			{item "mortar90" "fg" "ammo" 2 {max 10}{value 3}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "type99_grenade" "fg" "ammo" 1 {max 5}{value 2}}
			{item "bullet20" "jap" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "jap" "zenite" "fg" "ammo" 10 {max 200}{value 2}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 10}{value 3}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "jap" "aphe" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "jap" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 16}{value 30}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 32}{value 30}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}{value 10}}
			{item "m1carbine_mag" "ammo" 30 {max 90}{value 10}}
			{item "bar_mag" "ammo" 40 {max 200}{value 10}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 20}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "british303_clip" "ammo" 20 {max 50}{value 10}}
			{item "bren_mag" "ammo" 56 {max 224}{value 10}}
			{item "british303_belt" "ammo" 100 {max 250}{value 10}}
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				30}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_jap_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_jap_inf")
(define "box_ammo_jap_inf"
	{extender "supply_zone"
		{resupply
			{item "arisaka6-5_clip" "ammo" 20 {max 60}}
			{item "arisaka7-7_clip" "ammo" 20 {max 60}}
			{item "nambu_mag" "ammo" 32 {max 32}}
			{item "type2_mag" "ammo" 50 {max 150}}
			{item "type100_mag" "ammo" 90 {max 180}}
			{item "type92_strip" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type96_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type97_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "type99_mag" "ammo" 60 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)

			{item "rifle" "ammo" 20 {max 60}}
			{item "6_5rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 90	{max 180}}
			{item "6_5mgun" "ammo" 90 {max 180}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "ptr20" "apt" "ammo" 5 {max 25}}	; 2026-12-28 owner: "Can the Japan 20 mm at rifle? reload from resupply": no list had a round of the Type 97, because the file names of ptr and ptr_fg did not hold its word ptr20; new line, up to the largest kit (25)
			{item "ptr20he" "fg" "ammo" 5 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "type_4" "ammo" 1	{max 6}}
			{item "rifle_grenade_at" "ammo" 1 {max 5}{value 5}}
			{item "5cm_grenade" "fg" "ammo" 2 {max 16}{value 2}}
			{item "mortar90" "fg" "ammo" 2 {max 10}{value 3}}
			{item "bullet37" "jap" "aphe" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "jap" "fg" "ammo" 3 {max 10}{value 3}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "flaer" "ammo" 5 {max 50}{value 15}}
			{item "type99_grenade" "fg" "ammo" 1 {max 5}{value 5}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet20" "jap" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "jap" "zenite" "fg" "ammo" 10 {max 200}{value 2}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 10}{value 3}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 16}{value 30}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 70}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 32}{value 30}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}{value 10}}
			{item "m1carbine_mag" "ammo" 30 {max 90}{value 10}}
			{item "bar_mag" "ammo" 40 {max 200}{value 10}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 20}}
			{item "hmgun" "ammo" 30 {max 200}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "british303_clip" "ammo" 20 {max 50}{value 10}}
			{item "bren_mag" "ammo" 56 {max 224}{value 10}}
			{item "british303_belt" "ammo" 100 {max 250}{value 10}}
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

;###############################################################################
;                               	USA

; truck_ammo_us_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_us_art")
(define "truck_ammo_us_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet75_ita" "ap" "ammo" 2 {max 10}{value 20}}
			{item "dt29_mag" "ap" "ammo" 1 {max 60}{value 20}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "bullet57" "us-eng" "eng" "apcbc" "ammo" 3 {max 48}{value 30}}
			{item "bullet75" "us" "eng" "apcbc" "ammo" 2 {max 38}{value 40}}
			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 41}{value 40}}
			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 9}{value 50}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet75" "jap" "aphe" "ammo" 2 {max 5}{value 40}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}{value 10}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 11}{value 40}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 60}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 60}}
			{item "bullet105" "jap" "fg" "ammo" 1 {max 8}{value 60}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "jap" "fg" "ammo" 1 {max 8}{value 60}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 30}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 30}}
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 100}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 100}}
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 150}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "Fix the french ones" - was 3 for 20; now the price of the US 155 mm, captured
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 150}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet57" "us-eng" "eng" "fg" "ammo" 3 {max 36}{value 30}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 35}{value 20}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 12}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet76" "rus" "fg" "ammo" 1 {max 12}{value 20}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 12}{value 20}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 50
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 30
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 6}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 50
			{item "bullet88" "ger" "fg" "ammo" 1 {max 6}{value 25}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 6}{value 25}}
			{item "dt29_mag" "ammo" 1 {max 250}{value 10}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 6}{value 30}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 6}{value 20}}
			{item "mgun" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}
			{item "garand_clip" "ammo" 20 {max 80}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "springfield_clip" "ammo" 20 {max 60}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "bar_mag" "ammo" 40 {max 240}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1941lmg_mag" "ammo" 40 {max 240}}
			{item "m1carbine_mag" "ammo" 30 {max 90}}
			{item "m2carbine_mag" "ammo" 30 {max 90}}
			{item "colt_mag" "ammo" 28 {max 28}}
			{item "hdm_mag" "ammo" 30 {max 30}}
			{item "m3a_mag" "ammo" 75 {max 150}}
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "springfield_belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 10}{value 2}}
			{item "m1garand_grenade" "ap" 1 {max 5}{value 2}}
			;{item "m1garand_grenade" "wp" 1 {max 3}{value 5}}
			{item "mortar_60_flare" "ammo" 1 {max 5}{value 10}}
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}
			{item "artillery_105_flare" "ammo" 1 {max 5}{value 50}}
			{item "artillery_155_flare" "ammo" 1 {max 5}{value 75}}
			{item "artillery_240_flare" "ammo" 1 {max 5}{value 150}}

			{item "rifle" "ammo" 20 {max 80}}
			{item "pistol" "ammo" 75 {max 150}}
			{item "carbine" "ammo" 30 {max 90}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "bazooka" "ammo" 1 {max 6}}	; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode" - was "bazooka" "ap" "cumulative_small" "ammo" since 2026-11-30: only file name words count, so the row named no round
			{item "m18recoilless" "ammo" 1 {max 11}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "m18recoilless" "fg" "ammo" 1 {max 3}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "shotgun" "ammo" 3 {max 20}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			;{item "hmgun" "inc" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 800, capped at 250 (machine gun resupply); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_us_special only; this row was here: count 30, max 250, value 2
			{item "mortar60" "us" "fg" "ammo" 2 {max 100}{value 2}}
			;{item "mortar60" "us" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "us" "fg" "heavy" "ammo" 1 {max 100}{value 4}}	; 2026-12-05 owner: "Increase us 81mm heavy ammo resupply cost by 25 percent." - value x 1.25 = 2.5, nearest whole 3 (value must be a whole number): was value 2
			{item "mortar81" "us" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "us" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "mortar107" "us" "sm" "ammo" 1 {max 100}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 5 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "mortar107" "us" "fg" "ammo" 1 {max 100}{value 8}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			;{item "mortar107" "us" "wp" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 8); value 8 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4
			;
			{item "bullet37" "us_aa" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}	; 2026-11-30 owner: "Set 53 default" - was "bullet37" "us" "zenite"
			{item "bullet37" "us_aa" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}	; 2026-11-30 owner: "Set 53 default" - was "bullet37" "us" "zenite"

			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}

			{item "bullet37" "us" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 100}{value 3}}
			; 2026-12-04 SC-S05 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet37" "us" "canister" "ammo" 1 {max 10}{value 3}} moved to the sub-mod robz shrapnel canister

			{item "bullet57" "us-eng" "us" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet57" "us-eng" "us" "apcbc" "ammo" 3 {max 100}{value 3}}
			{item "bullet57" "us-eng" "us" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet75" "usm8" "fg" "ammo" 2 {max 30}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "usm8" "fg" "ammo" 2 {max 30}{value 3}}
			;{item "bullet75" "usm8" "wp" "ammo" 1 {max 16}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 16, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3

			{item "bullet75" "us" "ap" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 50}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "us" "fg" "ammo" 1 {max 50}{value 2}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 50}{value 2}}
			;{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 16, value 7); value 7 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4

			{item "bullet76" "us3inch" "ap" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us3inch" "apcbc" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 14}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 14}{value 2}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 14}{value 2}}

			{item "bullet76" "us" "ap" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us" "apcbc" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 40}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us" "fg" "ammo" 1 {max 40}{value 2}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 40}{value 2}}

			{item "bullet90" "us" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet90" "us" "fg" "ammo" 2 {max 25}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet90" "us" "fg" "ammo" 2 {max 25}{value 5}}

			{item "bullet90" "usl" "apcbc" "ammo" 2 {max 40}{value 6}}
			{item "bullet90" "usl" "fg" "ammo" 2 {max 40}{value 6}}
			;
			{item "bullet105" "us" "fg" "ammo" 1 {max 45}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "us" "fg" "ammo" 1 {max 45}{value 10}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 9}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 4 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 10 (engine reads value as an integer, rounded up)
			{item "bullet105" "us" "sm" "ammo" 1 {max 9}{value 5}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 9}{value 5}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 9}{value 5}}
			;{item "bullet105" "us" "wp" "ammo" 1 {max 6}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 6, value 10); value 10 halved to 5 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 5
			{item "bullet155" "us" "fg" "ammo" 1 {max 7}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet155" "us" "fg" "ammo" 1 {max 7}{value 15}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 7}{value 15}}
			{item "bullet155" "us" "aphe" "ammo" 1 {max 6}{value 15}}	; 2026-11-30 owner: "52.1 a" - max was 3
			{item "bullet155" "us" "sm" "ammo" 1 {max 6}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet155" "us" "sm" "ammo" 1 {max 6}{value 8}}
			;{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 8}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 4, value 16); value 16 halved to 8 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 8
			{item "bullet203" "us" "ammo" 1 {max 3}{value 40}}
			;
			{item "calliope" "ammo" 4 {max 120}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 15 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 10
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "ptr_boys" "ammo" 5 {max 15}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 25
			{item "bullet76" "us" "sm" "ammo" 1 {max 6}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 4 (engine reads value as an integer, rounded up)

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bm8" "ammo" 2 {max 48}{value 75}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 24 rows, was 1 of 4 for 150; before: BM-8-48, imported: 10 x the home price
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
		}
		{radius 			10}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				500}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_us_special: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_us_special")
(define "box_ammo_us_special"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet105" "ger" "heat" "ammo" 1 {max 3}{value 75}}	; 2026-12-30: was value 80, more than this source holds (limit 75), so it never gave a round
			{item "bullet105" "jap" "heat" "ammo" 1 {max 4}{value 75}}	; 2026-12-30: was value 80, more than this source holds (limit 75), so it never gave a round
			{item "bullet122" "rus" "heat" "ammo" 1 {max 4}{value 75}}	; 2026-12-30: was value 100, more than this source holds (limit 75), so it never gave a round
			{item "bullet75" "ger" "heatc" "ammo" 1 {max 5}{value 50}}
			{item "bullet76" "rus" "heat" "ammo" 1 {max 5}{value 60}}
			{item "bullet88" "ger" "heat" "ammo" 1 {max 5}{value 60}}
			{item "m1garand_grenade" "wp" 1 {max 3}{value 4}}
			{item "m18recoilless" "wp" "ammo" 1 {max 3}}
			{item "mortar60" "us" "wp" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "mortar81" "us" "wp" "ammo" 1 {max 10}{value 6}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "mortar107" "us" "wp" "ammo" 1 {max 10}{value 12}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 8
			{item "hmgun" "inc" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, was in truck_ammo_us_art, truck_ammo_us_inf, halftrack_ammo_us_inf, box_ammo_small_us, box_ammo_us_inf; no like row here: own numbers of the old rows

			{item "bullet57" "eng" "apcr" "ammo" 1 {max 10}{value 4}}
			{item "bullet57" "eng" "apds" "ammo" 1 {max 10}{value 4}}

			{item "bullet75" "usm8" "heat" "ammo" 1 {max 10}{value 5}}
			{item "bullet75" "usm8" "wp" "ammo" 1 {max 16}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-11-30 owner: "50.3 ... yes raise the limit" - max was 10; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet75" "usm8" "wp" "ammo" 1 {max 16}{value 6}}
			{item "bullet75" "usm8" "wp" "ammo" 1 {max 16}{value 6}}

			{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 7}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1; before: 2026-11-30 owner: "50.3 ... yes raise the limit" - max was 10; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 7}}

			{item "bullet76" "us3inch" "hvap" "ammo" 1 {max 10}{value 6}}

			{item "bullet76" "us" "hvap" "ammo" 1 {max 10}{value 6}}

			{item "bullet90" "us" "hvap" "ammo" 1 {max 10}{value 7}}

			{item "bullet90" "usl" "hvap" "ammo" 1 {max 10}{value 8}}

			{item "bullet105" "us" "heat" "ammo" 1 {max 6}{value 8}}
			{item "bullet105" "us" "wp" "ammo" 1 {max 6}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet105" "us" "wp" "ammo" 1 {max 6}{value 10}}

			{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 16}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 16}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bazooka" "wp" "ammo" 1 {max 3}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 40}}	; British crews on US cards, imported: 10 x the home price
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				75}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_us_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_us_art")
(define "box_ammo_us_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet75_ita" "ap" "ammo" 2 {max 10}{value 20}}
			{item "dt29_mag" "ap" "ammo" 1 {max 60}{value 20}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "bullet57" "us-eng" "eng" "apcbc" "ammo" 3 {max 48}{value 30}}
			{item "bullet75" "us" "eng" "apcbc" "ammo" 2 {max 38}{value 40}}
			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 41}{value 40}}
			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 9}{value 50}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet75" "jap" "aphe" "ammo" 2 {max 5}{value 40}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}{value 10}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 11}{value 40}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 60}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 60}}
			{item "bullet105" "jap" "fg" "ammo" 1 {max 8}{value 60}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "jap" "fg" "ammo" 1 {max 8}{value 60}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 30}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 30}}
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30: was value 100, more than this source holds (limit 80), so it never gave a round
			{item "bullet122" "rus" "fg" "ammo" 1 {max 12}{value 80}}
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30: was value 150, more than this source holds (limit 80), so it never gave a round
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 80}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "Fix the french ones" - was 3 for 20; now the price of the US 155 mm, captured (this source holds 80)
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 80}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 12}{value 80}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet57" "us-eng" "eng" "fg" "ammo" 3 {max 36}{value 30}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 35}{value 20}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 12}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet76" "rus" "fg" "ammo" 1 {max 12}{value 20}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 12}{value 20}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 50
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 30
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 6}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 50
			{item "bullet88" "ger" "fg" "ammo" 1 {max 6}{value 25}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 6}{value 25}}
			{item "dt29_mag" "ammo" 1 {max 250}{value 10}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 6}{value 30}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 6}{value 20}}
			{item "mgun" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 30}{value 2}}
			;{item "mortar60" "us" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 30}{value 3}}
			{item "mortar81" "us" "fg" "heavy" "ammo" 1 {max 30}{value 4}}	; 2026-12-05 owner: "Increase us 81mm heavy ammo resupply cost by 25 percent." - value x 1.25 = 2.5, nearest whole 3 (value must be a whole number): was value 2
			{item "mortar81" "us" "sm" "ammo" 2 {max 30}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "us" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "mortar107" "us" "sm" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 5 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "mortar107" "us" "fg" "ammo" 1 {max 10}{value 8}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			;{item "mortar107" "us" "wp" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 8); value 8 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4
			{item "mortar_60_flare" "ammo" 1 {max 5}{value 10}}
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}
			{item "artillery_105_flare" "ammo" 1 {max 5}{value 50}}
			{item "artillery_155_flare" "ammo" 1 {max 5}{value 75}}
			{item "artillery_240_flare" "ammo" 1 {max 5}{value 150}}
			;
			{item "bullet37" "us_aa" "zenite" "ap" "ammo" 10 {max 100}{value 2}}	; 2026-11-30 owner: "Set 53 default" - was "bullet37" "us" "zenite"
			{item "bullet37" "us_aa" "zenite" "fg" "ammo" 10 {max 100}{value 2}}	; 2026-11-30 owner: "Set 53 default" - was "bullet37" "us" "zenite"

			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 100}{value 2}}

			{item "bullet37" "us" "ap" "ammo" 3 {max 79}{value 3}}	; 2026-11-30 owner: "49.4 a" - max was 10, raised to the start load
			{item "bullet37" "us" "fg" "ammo" 3 {max 55}{value 3}}	; 2026-11-30 owner: "49.4 a" - max was 10, raised to the start load
			; 2026-12-04 SC-S06 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet37" "us" "canister" "ammo" 1 {max 2}{value 3}} moved to the sub-mod robz shrapnel canister

			{item "bullet57" "us" "ap" "ammo" 3 {max 8}{value 3}}
			{item "bullet57" "us" "apcbc" "ammo" 3 {max 8}{value 3}}
			{item "bullet57" "us" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet75" "usm8" "fg" "ammo" 2 {max 7}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "usm8" "fg" "ammo" 2 {max 7}{value 3}}
			;{item "bullet75" "usm8" "wp" "ammo" 1 {max 16}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 16, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3

			{item "bullet75" "us" "ap" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "us" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 7}{value 2}}
			;{item "bullet75" "us" "wp" "ammo" 1 {max 16}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 16, value 7); value 7 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4

			{item "bullet76" "us3inch" "ap" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us3inch" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 2}}

			{item "bullet76" "us" "ap" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 2}}

			{item "bullet90" "us" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet90" "us" "fg" "ammo" 2 {max 7}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet90" "us" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet90" "usl" "apcbc" "ammo" 2 {max 7}{value 6}}
			{item "bullet90" "usl" "fg" "ammo" 2 {max 7}{value 6}}
			;
			{item "bullet105" "us" "fg" "ammo" 1 {max 6}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "us" "fg" "ammo" 1 {max 6}{value 8}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 6}{value 4}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 4 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 8 (engine reads value as an integer, rounded up)
			{item "bullet105" "us" "sm" "ammo" 1 {max 6}{value 4}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 6}{value 4}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 6}{value 4}}
			;{item "bullet105" "us" "wp" "ammo" 1 {max 6}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 6, value 10); value 10 halved to 5 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 5
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "aphe" "ammo" 1 {max 6}{value 15}}	; 2026-11-30 owner: "52.1 a" - max was 3
			{item "bullet155" "us" "sm" "ammo" 1 {max 5}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet155" "us" "sm" "ammo" 1 {max 5}{value 8}}
			;{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 8}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 4, value 16); value 16 halved to 8 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 8
			{item "bullet203" "us" "ammo" 1 {max 3}{value 40}}
			;
			{item "calliope" "ammo" 4 {max 120}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 15 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 10
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}
			{item "calliope" "ammo" 4 {max 120}{value 15}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet76" "us" "sm" "ammo" 1 {max 6}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 4 (engine reads value as an integer, rounded up)

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bm8" "ammo" 2 {max 48}{value 75}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 24 rows, was 1; before: BM-8-48, imported: 10 x the home price
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
			{item "bm8" "ammo" 2 {max 48}{value 75}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				80}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; truck_ammo_us_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_us_inf")
(define "truck_ammo_us_inf"
	{extender "supply_zone"
		{resupply
			{item "garand_clip" "ammo" 20 {max 80}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "springfield_clip" "ammo" 20 {max 60}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "bar_mag" "ammo" 40 {max 240}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1941lmg_mag" "ammo" 40 {max 240}}
			{item "m1carbine_mag" "ammo" 30 {max 90}}
			{item "m2carbine_mag" "ammo" 30 {max 90}}
			{item "colt_mag" "ammo" 28 {max 28}}
			{item "hdm_mag" "ammo" 30 {max 30}}
			{item "m3a_mag" "ammo" 75 {max 150}}
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "springfield_belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 10}{value 2}}
			{item "m1garand_grenade" "ap" 1 {max 5}{value 2}}
			;{item "m1garand_grenade" "wp" 1 {max 3}{value 5}}

			{item "rifle" "ammo" 20 {max 80}}
			{item "pistol" "ammo" 75 {max 150}}
			{item "carbine" "ammo" 30 {max 90}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "bazooka" "ammo" 1 {max 6}}	; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode" - was "bazooka" "ap" "cumulative_small" "ammo" since 2026-11-30: only file name words count, so the row named no round
			{item "m18recoilless" "ammo" 1 {max 11}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "m18recoilless" "fg" "ammo" 1 {max 3}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "shotgun" "ammo" 3 {max 20}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 100}{value 2}}
			;{item "mortar60" "us" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "us" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "us" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			;{item "hmgun" "inc" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 800, capped at 250 (machine gun resupply); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_us_special only; this row was here: count 30, max 250, value 2
			{item "bullet37" "us" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 100}{value 3}}
			; 2026-12-04 SC-S07 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet37" "us" "canister" "ammo" 1 {max 10}{value 3}} moved to the sub-mod robz shrapnel canister

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "ptr_boys" "ammo" 5 {max 15}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 25
			{item "flaer" "ammo" 5 {max 50}{value 15}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			{item "bullet37" "us_aa" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet37" "us_aa" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "vickersk_mag" "ammo" 96 {max 250}{value 10}}
			{item "british303_clip" "ammo" 20 {max 60}{value 10}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "sten_mag" "ammo" 64 {max 128}{value 10}}
			{item "rifle_grenade" "ammo" 1 {max 6}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "mab_38a_mag" "ammo" 120 {max 160}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "7x51" "ammo" 20 {max 200}{value 10}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}
			{item "dt29_mag" "ammo" 60 {max 250}{value 10}}
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 20}}
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}
			{item "mosin_clip" "ammo" 20 {max 30}{value 10}}
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; partisans on US cards, imported: 10 x the home price
			{item "piatrocket" "ammo" 1 {max 6}{value 10}}	; British crews on US cards, imported: 10 x the home price
			{item "mortar50" "eng" "fg" "ammo" 2 {max 10}{value 20}}	; British crews on US cards, imported: 10 x the home price
			{item "mortar50" "eng" "sm" "ammo" 2 {max 10}{value 10}}	; British crews on US cards, imported: 10 x the home price
		}
		{radius 			10}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				300}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; halftrack_ammo_us_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("halftrack_ammo_us_inf")
(define "halftrack_ammo_us_inf"
	{extender "supply_zone"
		{resupply
			{item "garand_clip" "ammo" 20 {max 80}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "springfield_clip" "ammo" 20 {max 60}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "bar_mag" "ammo" 40 {max 240}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1941lmg_mag" "ammo" 40 {max 240}}
			{item "m1carbine_mag" "ammo" 30 {max 90}}
			{item "m2carbine_mag" "ammo" 30 {max 90}}
			{item "colt_mag" "ammo" 28 {max 28}}
			{item "hdm_mag" "ammo" 30 {max 30}}
			{item "m3a_mag" "ammo" 75 {max 150}}
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 50 {max 250}}
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 10}{value 2}}
			{item "m1garand_grenade" "ap" 1 {max 5}{value 2}}
			;{item "m1garand_grenade" "wp" 1 {max 3}{value 5}}

			{item "rifle" "ammo" 20 {max 80}}
			{item "pistol" "ammo" 75 {max 150}}
			{item "carbine" "ammo" 30 {max 90}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "bazooka" "ammo" 1 {max 6}}	; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode" - was "bazooka" "ap" "cumulative_small" "ammo" since 2026-11-30: only file name words count, so the row named no round
			{item "m18recoilless" "ammo" 1 {max 11}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "m18recoilless" "fg" "ammo" 1 {max 3}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "shotgun" "ammo" 3 {max 20}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 10}{value 2}}
			;{item "mortar60" "us" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "us" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "us" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			;{item "hmgun" "inc" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 800, capped at 250 (machine gun resupply); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_us_special only; this row was here: count 30, max 250, value 2
			{item "bullet37" "us" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-04 SC-S08 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet37" "us" "canister" "ammo" 1 {max 2}{value 3}} moved to the sub-mod robz shrapnel canister
		}
		{radius 			8}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				150}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_small_us: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_small_us")
(define "box_ammo_small_us"
	{extender "supply_zone"
		{resupply
			{item "garand_clip" "ammo" 20 {max 80}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "springfield_clip" "ammo" 20 {max 60}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "bar_mag" "ammo" 40 {max 240}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1941lmg_mag" "ammo" 40 {max 240}}
			{item "m1carbine_mag" "ammo" 30 {max 90}}
			{item "m2carbine_mag" "ammo" 30 {max 90}}
			{item "colt_mag" "ammo" 28 {max 28}}
			{item "hdm_mag" "ammo" 30 {max 30}}
			{item "m3a_mag" "ammo" 75 {max 150}}
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 50 {max 250}}
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 10}{value 5}}
			{item "m1garand_grenade" "ap" 1 {max 5}{value 5}}
			;{item "m1garand_grenade" "wp" 1 {max 3}{value 5}}

			{item "rifle" "ammo" 20 {max 80}}
			{item "pistol" "ammo" 75 {max 150}}
			{item "carbine" "ammo" 30 {max 90}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "bazooka" "ammo" 1 {max 6}}	; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode" - was "bazooka" "ap" "cumulative_small" "ammo" since 2026-11-30: only file name words count, so the row named no round
			{item "m18recoilless" "ammo" 1 {max 11}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "m18recoilless" "fg" "ammo" 1 {max 3}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "shotgun" "ammo" 3 {max 20}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 10}{value 2}}
			;{item "mortar60" "us" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "us" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "us" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			;{item "hmgun" "inc" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 800, capped at 250 (machine gun resupply); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_us_special only; this row was here: count 30, max 250, value 2

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet37" "us" "ap" "ammo" 3 {max 79}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 55}{value 3}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "us_aa" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "us_aa" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "ptr_boys" "ammo" 5 {max 15}{value 10}}	; 2026-12-30 owner's split rule: .55 Boys, was the shared ptr
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "vickersk_mag" "ammo" 96 {max 250}{value 10}}
			{item "british303_clip" "ammo" 20 {max 60}{value 10}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "sten_mag" "ammo" 64 {max 128}{value 10}}
			{item "rifle_grenade" "ammo" 1 {max 6}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "mab_38a_mag" "ammo" 120 {max 160}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "7x51" "ammo" 20 {max 200}{value 10}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}
			{item "dt29_mag" "ammo" 60 {max 250}{value 10}}
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 20}}
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}
			{item "mosin_clip" "ammo" 20 {max 30}{value 10}}
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; partisans on US cards, imported: 10 x the home price
			{item "piatrocket" "ammo" 1 {max 6}{value 10}}	; British crews on US cards, imported: 10 x the home price
			{item "mortar50" "eng" "fg" "ammo" 2 {max 10}{value 20}}	; British crews on US cards, imported: 10 x the home price
			{item "mortar50" "eng" "sm" "ammo" 2 {max 10}{value 10}}	; British crews on US cards, imported: 10 x the home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				30}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_small_us_57mm: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_small_us_57mm")
(define "box_ammo_small_us_57mm"
	{extender "supply_zone"
		{resupply
			{item "bullet57" "us" "ap" "ammo" 1 {max 8}{value 1}}
			{item "bullet57" "us" "apcbc" "ammo" 1 {max 8}{value 1}}
			{item "bullet57" "us" "fg" "ammo" 1 {max 8}{value 1}}
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				10}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_small_us_76mm: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_small_us_76mm")
(define "box_ammo_small_us_76mm"
	{extender "supply_zone"
		{resupply
			{item "bullet76" "us" "ap" "ammo" 1 {max 7}{value 1}}
			{item "bullet76" "us" "apcbc" "ammo" 1 {max 7}{value 1}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 1}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 1}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 1}}
			; 2026-11-29 (merge): the towed 3-inch M5 (np_m5cannon) now carries the 3-inch family; same counts as the 76 mm M1 rows
			{item "bullet76" "us3inch" "ap" "ammo" 1 {max 7}{value 1}}
			{item "bullet76" "us3inch" "apcbc" "ammo" 1 {max 7}{value 1}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 1}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 1}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 1}}
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				8}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_us_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_us_inf")
(define "box_ammo_us_inf"
	{extender "supply_zone"
		{resupply
			{item "garand_clip" "ammo" 20 {max 80}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "springfield_clip" "ammo" 20 {max 60}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "bar_mag" "ammo" 40 {max 240}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1941lmg_mag" "ammo" 40 {max 240}}
			{item "m1carbine_mag" "ammo" 30 {max 90}}
			{item "m2carbine_mag" "ammo" 30 {max 90}}
			{item "colt_mag" "ammo" 28 {max 28}}
			{item "hdm_mag" "ammo" 30 {max 30}}
			{item "m3a_mag" "ammo" 75 {max 150}}
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 50 {max 250}}
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 10}{value 5}}
			{item "m1garand_grenade" "ap" 1 {max 5}{value 5}}
			;{item "m1garand_grenade" "wp" 1 {max 3}{value 5}}

			{item "rifle" "ammo" 20 {max 80}}
			{item "pistol" "ammo" 75 {max 150}}
			{item "carbine" "ammo" 30 {max 90}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "bazooka" "ammo" 1 {max 6}}	; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode" - was "bazooka" "ap" "cumulative_small" "ammo" since 2026-11-30: only file name words count, so the row named no round
			{item "m18recoilless" "ammo" 1 {max 11}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "m18recoilless" "fg" "ammo" 1 {max 3}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 6}
			{item "shotgun" "ammo" 3 {max 20}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 10}{value 2}}
			;{item "mortar60" "us" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "us" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "us" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_us_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 400, capped at 250 (machine gun resupply)
			;{item "hmgun" "inc" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 800, capped at 250 (machine gun resupply); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_us_special only; this row was here: count 30, max 250, value 2
			{item "bullet37" "us" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-04 SC-S09 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet37" "us" "canister" "ammo" 1 {max 2}{value 3}} moved to the sub-mod robz shrapnel canister

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "ptr_boys" "ammo" 5 {max 15}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 25
			{item "flaer" "ammo" 5 {max 50}{value 15}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "us_aa" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "us_aa" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "vickersk_mag" "ammo" 96 {max 250}{value 10}}
			{item "british303_clip" "ammo" 20 {max 60}{value 10}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "sten_mag" "ammo" 64 {max 128}{value 10}}
			{item "rifle_grenade" "ammo" 1 {max 6}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 89}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 60}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 250}{value 10}}
			{item "mab_38a_mag" "ammo" 120 {max 160}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "7x51" "ammo" 20 {max 200}{value 10}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}
			{item "dt29_mag" "ammo" 60 {max 250}{value 10}}
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 20}}
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}
			{item "mosin_clip" "ammo" 20 {max 30}{value 10}}
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; partisans on US cards, imported: 10 x the home price
			{item "piatrocket" "ammo" 1 {max 6}{value 10}}	; British crews on US cards, imported: 10 x the home price
			{item "mortar50" "eng" "fg" "ammo" 2 {max 10}{value 20}}	; British crews on US cards, imported: 10 x the home price
			{item "mortar50" "eng" "sm" "ammo" 2 {max 10}{value 10}}	; British crews on US cards, imported: 10 x the home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

;###############################################################################
;                               	ENGLAND	is my city

; truck_ammo_eng_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_eng_art")
(define "truck_ammo_eng_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. 2026-12-30 owner: "Britain is exempt from the 10x multiplier in cost": home price, was 10x. Later that day, asked if captured too: "2b" - lend-lease only, captured rounds stay at 10x.
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}	; captured: 10 x the home price
			{item "bredam38_belt" "ap" "ammo" 48 {max 144}{value 20}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 30}}	; captured: 10 x the home price
			{item "bullet37_ita" "ap" "ammo" 3 {max 41}{value 20}}	; captured: 10 x the home price
			{item "bullet75_ita" "ap" "ammo" 2 {max 10}{value 20}}	; captured: 10 x the home price
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}
			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 40}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 16}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 38}{value 4}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet75" "jap" "aphe" "ammo" 2 {max 5}{value 40}}	; captured: 10 x the home price
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 4 rows, was 1
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet20_ita" "zenite" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet37_ita" "fg" "ammo" 3 {max 42}{value 20}}	; captured: 10 x the home price
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 41}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 8}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: captured: 10 x the home price
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75" "usm8" "fg" "ammo" 2 {max 30}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "usm8" "fg" "ammo" 2 {max 30}{value 3}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 35}{value 20}}	; captured: 10 x the home price
			{item "mortar81" "us" "fg" "heavy" "ammo" 1 {max 3}{value 4}}
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 3}{value 3}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 6}{value 2}}
			{item "mgun" "ammo" 100 {max 250}{value 1}}
			{item "mortar81" "us" "sm" "ammo" 2 {max 6}{value 2}}
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}	; captured: 10 x the home price
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "springfield_belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "bren_mag" "ammo" 112 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1456, capped at 250 (machine gun resupply)
			{item "british303_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "british303_clip" "ammo" 20 {max 60}}
			{item "lewis_mag" "ammo" 47 {max 235}}
			{item "vickersk_mag" "ammo" 96 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 288, capped at 250 (machine gun resupply)
			{item "webley_clip" "ammo" 30 {max 30}}
			{item "welrod_mag" "ammo" 30 {max 30}}
			{item "sten_mag" "ammo" 64 {max 128}}
			{item "owen_mag" "ammo" 64 {max 128}}
			{item "airstrike_rp3_flare" "ammo" 1 {max 5}{value 50}}

			{item "rifle" "ammo" 20 {max 50}}
			{item "pistol" "ammo" 75 {max 128}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: .55 Boys, was the shared ptr
			{item "piatrocket" "ammo" 1 {max 6}}
			{item "rifle_grenade" "ammo" 1 {max 10}{value 2}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bullet15" "ammo" 25 {max 200}{value 2}}
			{item "mortar50" "eng" "fg" "ammo" 2 {max 16}{value 2}}	; 2026-12-30 exact resupply check: max was 100; a full soldier has no room for more, the source paid and the rounds were lost
			{item "mortar50" "eng" "sm" "ammo" 2 {max 16}{value 1}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 2 (engine reads value as an integer, rounded up); 2026-12-30 exact resupply check: max was 100; a full soldier has no room for more, the source paid and the rounds were lost
			;{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "eng" "fg" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "mortar107" "eng" "sm" "ammo" 1 {max 100}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 5 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "mortar107" "eng" "fg" "ammo" 1 {max 100}{value 8}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			;{item "mortar107" "eng" "wp" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 8); value 8 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4

			;
			{item "bullet20" "eng" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "eng" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}

			{item "bullet37" "us" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}

			{item "bullet40" "eng" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 100}{value 3}}
			;{item "bullet40lj" "eng" "apcr" "ammo" 3 {max 100}{value 3}}	; Littlejohn APSV, as the APCBC line (rounds audit 2026-11-29); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_eng_special only; this row was here: count 3, max 100, value 3
			{item "bullet40" "eng" "fg" "ammo" 3 {max 100}{value 3}}	; 2-pdr HE, as the APCBC line (rounds audit N5 2026-11-29)

			{item "bullet57" "us-eng" "eng" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet57" "us-eng" "eng" "apc" "ammo" 3 {max 100}{value 3}}
			{item "bullet57" "us-eng" "eng" "apcbc" "ammo" 3 {max 100}{value 3}}
			{item "bullet57" "us-eng" "eng" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet75" "us" "ap" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "us" "eng" "apcbc" "ammo" 2 {max 50}{value 4}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 50}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "us" "fg" "ammo" 1 {max 50}{value 2}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 50}{value 2}}

			{item "bullet76" "us3inch" "ap" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us3inch" "apcbc" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 14}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 14}{value 2}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 14}{value 2}}

			{item "bullet76" "us" "ap" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us" "apcbc" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 40}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us" "fg" "ammo" 1 {max 40}{value 2}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 40}{value 2}}

			{item "bullet76" "engs" "fg" "ammo" 2 {max 50}{value 4}}

			{item "bullet76" "eng" "ap" "ammo" 2 {max 50}{value 5}}
			{item "bullet76" "eng" "apc" "ammo" 2 {max 50}{value 5}}
			{item "bullet76" "eng" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet76" "eng" "fg" "ammo" 2 {max 50}{value 5}}

			{item "bullet77" "eng" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet77" "eng" "fg" "ammo" 2 {max 50}{value 5}}

			{item "bullet88" "eng" "ap" "ammo" 2 {max 30}{value 5}}
			{item "bullet88" "eng" "fg" "ammo" 2 {max 30}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet88" "eng" "fg" "ammo" 2 {max 30}{value 5}}
			{item "bullet88" "eng" "fg" "ammo" 2 {max 30}{value 5}}

			{item "bullet94" "eng" "ap" "ammo" 1 {max 20}{value 6}}	; 2026-11-29 (merge, owner "3.7-inch APCBC to solid and semi then"): was apcbc 2 {max 40}, split shot / SAP
			{item "bullet94" "eng" "aphe" "ammo" 1 {max 20}{value 6}}	; 2026-11-29 (merge, owner "3.7-inch APCBC to solid and semi then"): SAP
			{item "bullet94" "eng" "fg" "ammo" 2 {max 40}{value 6}}

			{item "bullet95" "eng" "fg" "ammo" 2 {max 40}{value 6}}
			{item "bullet95" "eng" "sm" "ammo" 2 {max 40}{value 3}}	; 95 mm smoke, as the HE line (rounds audit N4 2026-11-29); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)
			;
			{item "bullet105" "us" "fg" "ammo" 1 {max 45}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "us" "fg" "ammo" 1 {max 45}{value 6}}
			;{item "bullet105" "us" "wp" "ammo" 1 {max 4}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 4, value 10); value 10 halved to 5 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 5
			{item "bullet114" "eng" "fg" "ammo" 1 {max 8}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 4 rows, was 1
			{item "bullet114" "eng" "fg" "ammo" 1 {max 8}{value 10}}
			{item "bullet114" "eng" "fg" "ammo" 1 {max 8}{value 10}}
			{item "bullet114" "eng" "fg" "ammo" 1 {max 8}{value 10}}
			{item "bullet152" "eng" "fg" "ammo" 1 {max 6}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "eng" "fg" "ammo" 1 {max 6}{value 15}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "aphe" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "sm" "ammo" 1 {max 5}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet155" "us" "sm" "ammo" 1 {max 5}{value 8}}
			;{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 8}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 4, value 16); value 16 halved to 8 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 8
			{item "bullet183" "ammo" 1 {max 3}{value 35}}
			;
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 8 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 15
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "bullet290" "ammo" 1 {max 20}{value 15}}
			{item "tulip" "ammo" 1 {max 6}{value 10}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			; 2026-12-04 SC-S10 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet37" "us" "canister" "ammo" 1 {max 15}{value 30}} moved to the sub-mod robz shrapnel canister
			{item "bullet88" "eng" "sm" "ammo" 2 {max 30}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 5 (engine reads value as an integer, rounded up)
			{item "bullet88" "eng" "sm" "ammo" 2 {max 30}{value 3}}
			{item "bullet88" "eng" "sm" "ammo" 2 {max 30}{value 3}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bullet57" "us-eng" "us" "ap" "ammo" 3 {max 100}{value 3}}	; US 57 mm M1 on British cards
			{item "bullet57" "us-eng" "us" "apcbc" "ammo" 3 {max 100}{value 3}}	; US 57 mm M1 on British cards
			{item "bullet57" "us-eng" "us" "fg" "ammo" 3 {max 100}{value 3}}	; US 57 mm M1 on British cards
		}
		{radius 			10}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				500}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_eng_special: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_eng_special")
(define "box_ammo_eng_special"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. 2026-12-30 owner: "Britain is exempt from the 10x multiplier in cost": home price, was 10x. Later that day, asked if captured too: "2b" - lend-lease only, captured rounds stay at 10x.
			{item "bullet105" "us" "heat" "ammo" 1 {max 4}{value 8}}
			{item "bullet37" "ger" "heat" "ammo" 1 {max 5}{value 20}}	; captured: 10 x the home price
			{item "bullet75" "gerp" "heatc" "ammo" 1 {max 3}{value 60}}	; captured: 10 x the home price
			{item "bullet75" "usm8" "heat" "ammo" 1 {max 5}{value 5}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 6}{value 7}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1
			{item "bullet75" "us" "wp" "ammo" 1 {max 6}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 6}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 6}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 6}{value 7}}
			{item "bullet75" "us" "wp" "ammo" 1 {max 6}{value 7}}
			{item "bullet75" "usm8" "wp" "ammo" 1 {max 10}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet75" "usm8" "wp" "ammo" 1 {max 10}{value 6}}
			{item "bullet75" "usm8" "wp" "ammo" 1 {max 10}{value 6}}
			{item "mortar60" "us" "wp" "ammo" 1 {max 6}{value 4}}
			{item "mortar81" "us" "wp" "ammo" 1 {max 6}{value 6}}
			{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 6}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "mortar107" "eng" "wp" "ammo" 1 {max 10}{value 12}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 8

			{item "bullet57" "us-eng" "eng" "apcr" "ammo" 1 {max 10}{value 4}}
			{item "bullet57" "us-eng" "eng" "apds" "ammo" 1 {max 10}{value 4}}
			{item "bullet40lj" "eng" "apcr" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, was in truck_ammo_eng_art, box_ammo_eng_art, truck_ammo_eng_inf, halftrack_ammo_eng_inf, box_ammo_eng_inf; numbers as the like rows bullet57 apcr / apds of this crate

			{item "bullet76" "eng" "apds" "ammo" 1 {max 10}{value 6}}

			{item "bullet77" "eng" "apds" "ammo" 1 {max 10}{value 6}}

			{item "bullet94" "eng" "apds" "ammo" 1 {max 10}{value 7}}

			{item "bullet95" "eng" "heat" "ammo" 1 {max 10}{value 7}}
			{item "bullet105" "us" "wp" "ammo" 1 {max 4}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet105" "us" "wp" "ammo" 1 {max 4}{value 10}}
			{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 16}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 16}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "m1garand_grenade" "wp" 1 {max 3}{value 4}}	; US crews on British cards
			{item "bazooka" "wp" "ammo" 1 {max 3}}	; US crews on British cards
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				75}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_eng_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_eng_art")
(define "box_ammo_eng_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. 2026-12-30 owner: "Britain is exempt from the 10x multiplier in cost": home price, was 10x. Later that day, asked if captured too: "2b" - lend-lease only, captured rounds stay at 10x.
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}	; captured: 10 x the home price
			{item "bredam38_belt" "ap" "ammo" 48 {max 144}{value 20}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 30}}	; captured: 10 x the home price
			{item "bullet37_ita" "ap" "ammo" 3 {max 41}{value 20}}	; captured: 10 x the home price
			{item "bullet75_ita" "ap" "ammo" 2 {max 10}{value 20}}	; captured: 10 x the home price
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}
			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 40}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 16}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 38}{value 4}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet75" "jap" "aphe" "ammo" 2 {max 5}{value 40}}	; captured: 10 x the home price
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 4 rows, was 1
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}
			{item "bullet105" "us" "sm" "ammo" 1 {max 4}{value 5}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet20_ita" "zenite" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet37_ita" "fg" "ammo" 3 {max 42}{value 20}}	; captured: 10 x the home price
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 41}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 8}{value 50}}	; captured: 10 x the home price
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: captured: 10 x the home price
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75" "jap" "fg" "ammo" 1 {max 5}{value 20}}
			{item "bullet75" "usm8" "fg" "ammo" 2 {max 30}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "usm8" "fg" "ammo" 2 {max 30}{value 3}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 35}{value 20}}	; captured: 10 x the home price
			{item "mortar81" "us" "fg" "heavy" "ammo" 1 {max 3}{value 4}}
			{item "mortar81" "us" "fg" "light" "ammo" 2 {max 3}{value 3}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 6}{value 2}}
			{item "mgun" "ammo" 100 {max 250}{value 1}}
			{item "mortar81" "us" "sm" "ammo" 2 {max 6}{value 2}}
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}	; captured: 10 x the home price
			{item "mortar50" "eng" "fg" "ammo" 2 {max 16}{value 2}}	; 2026-12-30 exact resupply check: max was 30; a full soldier has no room for more, the source paid and the rounds were lost
			{item "mortar50" "eng" "sm" "ammo" 2 {max 16}{value 1}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 2 (engine reads value as an integer, rounded up); 2026-12-30 exact resupply check: max was 30; a full soldier has no room for more, the source paid and the rounds were lost
			;{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "eng" "fg" "ammo" 2 {max 30}{value 3}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 30}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "mortar107" "eng" "sm" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 5 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "mortar107" "eng" "fg" "ammo" 1 {max 10}{value 8}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			;{item "mortar107" "eng" "wp" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 8); value 8 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4
			;
			{item "bullet20" "eng" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "eng" "zenite" "fg" "ammo" 10 {max 500}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}

			{item "bullet37" "us" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 10}{value 3}}

			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 100}{value 2}}

			{item "bullet40" "eng" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 10}{value 3}}
			;{item "bullet40lj" "eng" "apcr" "ammo" 3 {max 10}{value 3}}	; Littlejohn APSV, as the APCBC line (rounds audit 2026-11-29); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_eng_special only; this row was here: count 3, max 10, value 3
			{item "bullet40" "eng" "fg" "ammo" 3 {max 10}{value 3}}	; 2-pdr HE, as the APCBC line (rounds audit N5 2026-11-29)

			{item "bullet57" "us-eng" "eng" "ap" "ammo" 3 {max 8}{value 3}}
			{item "bullet57" "us-eng" "eng" "apc" "ammo" 3 {max 8}{value 3}}
			{item "bullet57" "us-eng" "eng" "apcbc" "ammo" 3 {max 8}{value 3}}
			{item "bullet57" "us-eng" "eng" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet75" "us" "ap" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "us" "eng" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet75" "us" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 7}{value 2}}

			{item "bullet76" "us3inch" "ap" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us3inch" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 7}{value 2}}

			{item "bullet76" "us" "ap" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us" "apcbc" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 7}{value 2}}

			{item "bullet76" "engs" "fg" "ammo" 2 {max 7}{value 4}}

			{item "bullet76" "eng" "ap" "ammo" 2 {max 7}{value 5}}
			{item "bullet76" "eng" "apc" "ammo" 2 {max 7}{value 5}}
			{item "bullet76" "eng" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet76" "eng" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet77" "eng" "apcbc" "ammo" 2 {max 7}{value 5}}
			{item "bullet77" "eng" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet88" "eng" "ap" "ammo" 2 {max 7}{value 5}}
			{item "bullet88" "eng" "fg" "ammo" 2 {max 7}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet88" "eng" "fg" "ammo" 2 {max 7}{value 5}}
			{item "bullet88" "eng" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet94" "eng" "ap" "ammo" 1 {max 4}{value 6}}	; 2026-11-29 (merge, owner "3.7-inch APCBC to solid and semi then"): was apcbc 2 {max 7}, split shot / SAP
			{item "bullet94" "eng" "aphe" "ammo" 1 {max 3}{value 6}}	; 2026-11-29 (merge, owner "3.7-inch APCBC to solid and semi then"): SAP
			{item "bullet94" "eng" "fg" "ammo" 2 {max 7}{value 6}}

			{item "bullet95" "eng" "fg" "ammo" 2 {max 7}{value 6}}
			{item "bullet95" "eng" "sm" "ammo" 2 {max 7}{value 3}}	; 95 mm smoke, as the HE line (rounds audit N4 2026-11-29); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)
			;
			{item "bullet15" "ammo" 25 {max 200}{value 2}}	; 2026-12-29 owner: "Fix both" - the 15 mm Besa of the Humber had no row here, same row as truck_ammo_eng_art
			{item "bullet105" "us" "fg" "ammo" 1 {max 6}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "us" "fg" "ammo" 1 {max 6}{value 6}}
			;{item "bullet105" "us" "wp" "ammo" 1 {max 4}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 4, value 10); value 10 halved to 5 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 5
			{item "bullet114" "eng" "fg" "ammo" 1 {max 6}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 4 rows, was 1
			{item "bullet114" "eng" "fg" "ammo" 1 {max 6}{value 10}}
			{item "bullet114" "eng" "fg" "ammo" 1 {max 6}{value 10}}
			{item "bullet114" "eng" "fg" "ammo" 1 {max 6}{value 10}}
			{item "bullet152" "eng" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "eng" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "fg" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "aphe" "ammo" 1 {max 5}{value 15}}
			{item "bullet155" "us" "sm" "ammo" 1 {max 5}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 15 (engine reads value as an integer, rounded up)
			{item "bullet155" "us" "sm" "ammo" 1 {max 5}{value 8}}
			;{item "bullet155" "us" "wp" "ammo" 1 {max 4}{value 8}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 4, value 16); value 16 halved to 8 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 8
			{item "bullet183" "ammo" 1 {max 3}{value 35}}
			;
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 8 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 15
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "lm_ammo" "ammo" 4 {max 64}{value 23}}
			{item "bullet290" "ammo" 1 {max 20}{value 15}}
			{item "tulip" "ammo" 1 {max 6}{value 10}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			; 2026-12-04 SC-S11 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet37" "us" "canister" "ammo" 1 {max 15}{value 30}} moved to the sub-mod robz shrapnel canister
			{item "bullet88" "eng" "sm" "ammo" 2 {max 7}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 5 (engine reads value as an integer, rounded up)
			{item "bullet88" "eng" "sm" "ammo" 2 {max 7}{value 3}}
			{item "bullet88" "eng" "sm" "ammo" 2 {max 7}{value 3}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bullet57" "us-eng" "us" "ap" "ammo" 3 {max 8}{value 3}}	; US 57 mm M1 on British cards
			{item "bullet57" "us-eng" "us" "apcbc" "ammo" 3 {max 8}{value 3}}	; US 57 mm M1 on British cards
			{item "bullet57" "us-eng" "us" "fg" "ammo" 3 {max 8}{value 3}}	; US 57 mm M1 on British cards
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				80}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; truck_ammo_eng_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_eng_inf")
(define "truck_ammo_eng_inf"
	{extender "supply_zone"
		{resupply
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "springfield_belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "bren_mag" "ammo" 112 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1008, capped at 250 (machine gun resupply)
			{item "british303_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "british303_clip" "ammo" 20 {max 60}}
			{item "lewis_mag" "ammo" 47 {max 235}}
			{item "vickersk_mag" "ammo" 96 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 288, capped at 250 (machine gun resupply)
			{item "webley_clip" "ammo" 30 {max 30}}
			{item "welrod_mag" "ammo" 30 {max 30}}
			{item "sten_mag" "ammo" 64 {max 128}}
			{item "owen_mag" "ammo" 64 {max 128}}

			{item "rifle" "ammo" 20 {max 50}}
			{item "pistol" "ammo" 75 {max 128}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: .55 Boys, was the shared ptr
			{item "piatrocket" "ammo" 1 {max 6}}
			{item "rifle_grenade" "ammo" 1 {max 10}{value 2}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bullet15" "ammo" 25 {max 200}{value 2}}
			{item "mortar50" "eng" "fg" "ammo" 2 {max 16}{value 2}}	; 2026-12-30 exact resupply check: max was 100; a full soldier has no room for more, the source paid and the rounds were lost
			{item "mortar50" "eng" "sm" "ammo" 2 {max 16}{value 1}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 2 (engine reads value as an integer, rounded up); 2026-12-30 exact resupply check: max was 100; a full soldier has no room for more, the source paid and the rounds were lost
			;{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "eng" "fg" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "bullet40" "eng" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 100}{value 3}}
			;{item "bullet40lj" "eng" "apcr" "ammo" 3 {max 100}{value 3}}	; Littlejohn APSV, as the APCBC line (rounds audit 2026-11-29); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_eng_special only; this row was here: count 3, max 100, value 3
			{item "bullet40" "eng" "fg" "ammo" 3 {max 100}{value 3}}	; 2-pdr HE, as the APCBC line (rounds audit N5 2026-11-29)

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "flaer" "ammo" 5 {max 50}{value 15}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet37" "us" "ap" "ammo" 3 {max 100}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 100}{value 3}}
			{item "bullet20" "eng" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "eng" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army.
			; 2026-12-30 owner: "Britain is exempt from the 10x multiplier in cost": home price, was 10x. Later that day, asked if captured too: "2b" - lend-lease only, captured rounds stay at 10x.
			{item "bullet20_ita" "zenite" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet37_ita" "ap" "ammo" 3 {max 41}{value 20}}	; captured: 10 x the home price
			{item "bullet37_ita" "fg" "ammo" 3 {max 42}{value 20}}	; captured: 10 x the home price
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bredam38_belt" "ap" "ammo" 48 {max 144}{value 20}}	; captured: 10 x the home price
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "mosin_clip" "ammo" 20 {max 30}{value 10}}	; captured: 10 x the home price
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 30}}	; captured: 10 x the home price
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "garand_clip" "ammo" 20 {max 64}{value 1}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "bar_mag" "ammo" 40 {max 200}{value 1}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1carbine_mag" "ammo" 30 {max 90}{value 1}}
			{item "springfield_clip" "ammo" 20 {max 60}{value 1}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 5}{value 2}}
			{item "m1garand_grenade" "ap" 1 {max 1}{value 2}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}	; captured: 10 x the home price
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}	; captured: 10 x the home price
			{item "mab_38a_mag" "ammo" 120 {max 200}{value 10}}	; captured: 10 x the home price
			{item "7x51" "ammo" 20 {max 180}{value 10}}	; captured: 10 x the home price
			{item "breda_mag" "ammo" 20 {max 200}{value 10}}	; captured: 10 x the home price
			{item "9x17" "ammo" 20 {max 35}{value 10}}	; captured: 10 x the home price
			{item "6x52" "ammo" 20 {max 200}{value 10}}	; captured: 10 x the home price
			{item "ppsh_mag" "ammo" 71 {max 71}{value 10}}	; captured: 10 x the home price
			{item "mauser_clip" "mauser" "ammo" 20 {max 30}{value 10}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bazooka" "ammo" 1 {max 6}}	; US crews on British cards
			{item "shotgun" "ammo" 3 {max 20}}	; US crews on British cards
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
		}
		{radius 			10}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				300}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; halftrack_ammo_eng_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("halftrack_ammo_eng_inf")
(define "halftrack_ammo_eng_inf"
	{extender "supply_zone"
		{resupply
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 50 {max 250}}
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "mg_besa" "belt" "red" "ammo" 50 {max 225}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bren_mag" "ammo" 56 {max 224}}
			{item "british303_belt" "ammo" 50 {max 250}}
			{item "british303_clip" "ammo" 20 {max 60}}
			{item "lewis_mag" "ammo" 47 {max 235}}
			{item "vickersk_mag" "ammo" 96 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 288, capped at 250 (machine gun resupply)
			{item "webley_clip" "ammo" 30 {max 30}}
			{item "welrod_mag" "ammo" 30 {max 30}}
			{item "sten_mag" "ammo" 64 {max 128}}
			{item "owen_mag" "ammo" 64 {max 128}}

			{item "rifle" "ammo" 20 {max 50}}
			{item "pistol" "ammo" 75 {max 128}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: .55 Boys, was the shared ptr
			{item "piatrocket" "ammo" 1 {max 6}}
			{item "rifle_grenade" "ammo" 1 {max 10}{value 2}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bullet15" "ammo" 25 {max 200}{value 2}}
			{item "mortar50" "eng" "fg" "ammo" 2 {max 10}{value 2}}
			{item "mortar50" "eng" "sm" "ammo" 2 {max 10}{value 1}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 2 (engine reads value as an integer, rounded up)
			;{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "eng" "fg" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "bullet40" "eng" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 10}{value 3}}
			;{item "bullet40lj" "eng" "apcr" "ammo" 3 {max 10}{value 3}}	; Littlejohn APSV, as the APCBC line (rounds audit 2026-11-29); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_eng_special only; this row was here: count 3, max 10, value 3
			{item "bullet40" "eng" "fg" "ammo" 3 {max 10}{value 3}}	; 2-pdr HE, as the APCBC line (rounds audit N5 2026-11-29)
		}
		{radius 			8}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				150}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; kangaroo_eng: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("kangaroo_eng")
(define "kangaroo_eng"
	{extender "supply_zone"
		{resupply
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 50 {max 250}}
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "mg_besa" "belt" "red" "ammo" 50 {max 225}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bren_mag" "ammo" 56 {max 224}}
			{item "british303_belt" "ammo" 50 {max 250}}
			{item "british303_clip" "ammo" 20 {max 60}}
			{item "lewis_mag" "ammo" 47 {max 235}}
			{item "vickersk_mag" "ammo" 96 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 288, capped at 250 (machine gun resupply)
			{item "webley_clip" "ammo" 30 {max 30}}
			{item "welrod_mag" "ammo" 30 {max 30}}
			{item "sten_mag" "ammo" 64 {max 128}}
			{item "owen_mag" "ammo" 64 {max 128}}

			{item "rifle" "ammo" 20 {max 50}}
			{item "pistol" "ammo" 75 {max 128}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: .55 Boys, was the shared ptr
			{item "piatrocket" "ammo" 1 {max 6}}
			{item "rifle_grenade" "ammo" 1 {max 10}{value 2}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bullet15" "ammo" 25 {max 200}{value 2}}
			{item "mortar50" "eng" "fg" "ammo" 2 {max 10}{value 2}}
			{item "mortar50" "eng" "sm" "ammo" 2 {max 10}{value 1}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 2 (engine reads value as an integer, rounded up)
			;{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "eng" "fg" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
		}
		{radius 			8}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				100}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_small_eng: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_small_eng")
(define "box_ammo_small_eng"
	{extender "supply_zone"
		{resupply
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 50 {max 250}}
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "mg_besa" "belt" "red" "ammo" 50 {max 225}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bren_mag" "ammo" 56 {max 224}}
			{item "british303_belt" "ammo" 50 {max 250}}
			{item "british303_clip" "ammo" 20 {max 60}}
			{item "lewis_mag" "ammo" 47 {max 235}}
			{item "vickersk_mag" "ammo" 96 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 288, capped at 250 (machine gun resupply)
			{item "webley_clip" "ammo" 30 {max 30}}
			{item "welrod_mag" "ammo" 30 {max 30}}
			{item "sten_mag" "ammo" 64 {max 128}}
			{item "owen_mag" "ammo" 64 {max 128}}

			{item "rifle" "ammo" 20 {max 50}}
			{item "pistol" "ammo" 75 {max 128}}
			{item "mgun" "red" "ammo" 100 {max 250}}
			{item "bandage"	1 {max 3}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: .55 Boys, was the shared ptr
			{item "piatrocket" "ammo" 1 {max 6}}
			{item "rifle_grenade" "ammo" 1 {max 10}{value 5}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bullet15" "ammo" 25 {max 200}{value 2}}
			{item "mortar50" "eng" "fg" "ammo" 2 {max 10}{value 2}}
			{item "mortar50" "eng" "sm" "ammo" 2 {max 10}{value 1}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 2 (engine reads value as an integer, rounded up)
			;{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "eng" "fg" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet37" "us" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet20" "eng" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "eng" "zenite" "fg" "ammo" 10 {max 500}{value 2}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 10}{value 3}}
			{item "bullet40" "eng" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army.
			; 2026-12-30 owner: "Britain is exempt from the 10x multiplier in cost": home price, was 10x. Later that day, asked if captured too: "2b" - lend-lease only, captured rounds stay at 10x.
			{item "bullet20_ita" "zenite" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet37_ita" "ap" "ammo" 3 {max 41}{value 20}}	; captured: 10 x the home price
			{item "bullet37_ita" "fg" "ammo" 3 {max 42}{value 20}}	; captured: 10 x the home price
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bredam38_belt" "ap" "ammo" 48 {max 144}{value 20}}	; captured: 10 x the home price
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "mosin_clip" "ammo" 20 {max 30}{value 10}}	; captured: 10 x the home price
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 30}}	; captured: 10 x the home price
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "garand_clip" "ammo" 20 {max 64}{value 1}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "bar_mag" "ammo" 40 {max 200}{value 1}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1carbine_mag" "ammo" 30 {max 90}{value 1}}
			{item "springfield_clip" "ammo" 20 {max 60}{value 1}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 5}{value 2}}
			{item "m1garand_grenade" "ap" 1 {max 1}{value 2}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}	; captured: 10 x the home price
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}	; captured: 10 x the home price
			{item "mab_38a_mag" "ammo" 120 {max 200}{value 10}}	; captured: 10 x the home price
			{item "7x51" "ammo" 20 {max 180}{value 10}}	; captured: 10 x the home price
			{item "breda_mag" "ammo" 20 {max 200}{value 10}}	; captured: 10 x the home price
			{item "9x17" "ammo" 20 {max 35}{value 10}}	; captured: 10 x the home price
			{item "6x52" "ammo" 20 {max 200}{value 10}}	; captured: 10 x the home price
			{item "ppsh_mag" "ammo" 71 {max 71}{value 10}}	; captured: 10 x the home price
			{item "mauser_clip" "mauser" "ammo" 20 {max 30}{value 10}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bazooka" "ammo" 1 {max 6}}	; US crews on British cards
			{item "shotgun" "ammo" 3 {max 20}}	; US crews on British cards
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				30}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_eng_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_eng_inf")
(define "box_ammo_eng_inf"
	{extender "supply_zone"
		{resupply
			{item "thompson_drum" "ammo" 75 {max 150}}
			{item "thompson_m1a1_mag" "ammo" 75 {max 150}}
			{item "m50reising_mag" "ammo" 75 {max 150}}
			{item "springfield_belt" "ammo" 50 {max 250}}
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "mg_besa" "belt" "red" "ammo" 50 {max 225}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bren_mag" "ammo" 56 {max 224}}
			{item "british303_belt" "ammo" 50 {max 250}}
			{item "british303_clip" "ammo" 20 {max 60}}
			{item "lewis_mag" "ammo" 47 {max 235}}
			{item "vickersk_mag" "ammo" 96 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 288, capped at 250 (machine gun resupply)
			{item "webley_clip" "ammo" 30 {max 30}}
			{item "welrod_mag" "ammo" 30 {max 30}}
			{item "sten_mag" "ammo" 64 {max 128}}
			{item "owen_mag" "ammo" 64 {max 128}}

			{item "rifle" "ammo" 20 {max 50}}
			{item "pistol" "ammo" 75 {max 128}}
			{item "mgun" "red" "ammo" 100	{max 250}}
			{item "bandage"	1 {max 3}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: .55 Boys, was the shared ptr
			{item "piatrocket" "ammo" 1 {max 6}}
			{item "rifle_grenade" "ammo" 1 {max 10}{value 5}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bullet15" "ammo" 25 {max 200}{value 2}}
			{item "mortar50" "eng" "fg" "ammo" 2 {max 10}{value 2}}
			{item "mortar50" "eng" "sm" "ammo" 2 {max 10}{value 1}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 2 (engine reads value as an integer, rounded up)
			;{item "mortar50" "eng" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar81" "eng" "fg" "ammo" 2 {max 10}{value 3}}
			{item "mortar81" "eng" "sm" "ammo" 2 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			;{item "mortar81" "eng" "wp" "ammo" 1 {max 10}{value 3}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_eng_special (there count 1, max 10, value 6); value 6 halved to 3 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 3
			{item "bullet40" "eng" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 10}{value 3}}
			;{item "bullet40lj" "eng" "apcr" "ammo" 3 {max 10}{value 3}}	; Littlejohn APSV, as the APCBC line (rounds audit 2026-11-29); 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_eng_special only; this row was here: count 3, max 10, value 3
			{item "bullet40" "eng" "fg" "ammo" 3 {max 10}{value 3}}	; 2-pdr HE, as the APCBC line (rounds audit N5 2026-11-29)

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "flaer" "ammo" 5 {max 50}{value 15}}

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet37" "us" "ap" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet20" "eng" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "eng" "zenite" "fg" "ammo" 10 {max 500}{value 2}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army.
			; 2026-12-30 owner: "Britain is exempt from the 10x multiplier in cost": home price, was 10x. Later that day, asked if captured too: "2b" - lend-lease only, captured rounds stay at 10x.
			{item "bullet20_ita" "zenite" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 75}{value 20}}	; captured: 10 x the home price
			{item "bullet37_ita" "ap" "ammo" 3 {max 41}{value 20}}	; captured: 10 x the home price
			{item "bullet37_ita" "fg" "ammo" 3 {max 42}{value 20}}	; captured: 10 x the home price
			{item "bredam38_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "bredam38_belt" "ap" "ammo" 48 {max 144}{value 20}}	; captured: 10 x the home price
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 2}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "mosin_clip" "ammo" 20 {max 30}{value 10}}	; captured: 10 x the home price
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 30}}	; captured: 10 x the home price
			{item "bullet37" "ger" "fg" "ammo" 3 {max 5}{value 30}}	; captured: 10 x the home price
			{item "garand_clip" "ammo" 20 {max 64}{value 1}}
			{item "garand_clip" "ap" "ammo" 16 {max 16}{value 2}}
			{item "bar_mag" "ammo" 40 {max 200}{value 1}}
			{item "bar_mag" "ap" "ammo" 40 {max 40}{value 2}}
			{item "m1carbine_mag" "ammo" 30 {max 90}{value 1}}
			{item "springfield_clip" "ammo" 20 {max 60}{value 1}}
			{item "springfield_clip" "ap" "ammo" 20 {max 20}{value 2}}
			{item "m1garand_grenade" "fg" 1 {max 5}{value 2}}
			{item "m1garand_grenade" "ap" 1 {max 1}{value 2}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
			{item "type92_strip" "ammo" 120 {max 250}{value 10}}	; captured: 10 x the home price
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}	; captured: 10 x the home price
			{item "mab_38a_mag" "ammo" 120 {max 200}{value 10}}	; captured: 10 x the home price
			{item "7x51" "ammo" 20 {max 180}{value 10}}	; captured: 10 x the home price
			{item "breda_mag" "ammo" 20 {max 200}{value 10}}	; captured: 10 x the home price
			{item "9x17" "ammo" 20 {max 35}{value 10}}	; captured: 10 x the home price
			{item "6x52" "ammo" 20 {max 200}{value 10}}	; captured: 10 x the home price
			{item "ppsh_mag" "ammo" 71 {max 71}{value 10}}	; captured: 10 x the home price
			{item "mauser_clip" "mauser" "ammo" 20 {max 30}{value 10}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 1600}{value 20}}	; captured: 10 x the home price

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bazooka" "ammo" 1 {max 6}}	; US crews on British cards
			{item "shotgun" "ammo" 3 {max 20}}	; US crews on British cards
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; captured: 10 x the home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
;###############################################################################
;                               	SOVIET

; truck_ammo_rus_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_rus_art")
(define "truck_ammo_rus_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 150}{value 20}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 51}{value 20}}
			{item "bullet57" "us-eng" "eng" "ap" "ammo" 3 {max 48}{value 30}}
			{item "bullet57" "us-eng" "us" "ap" "ammo" 3 {max 40}{value 30}}
			{item "bullet75_hun" "ap" "ammo" 2 {max 25}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet50" "ger" "apc" "ammo" 3 {max 50}{value 30}}
			{item "bullet50" "gerl" "apc" "ammo" 3 {max 42}{value 30}}
			{item "bullet75" "gers" "apc" "ammo" 2 {max 31}{value 20}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 30}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 61}{value 30}}
			{item "bullet57" "us-eng" "eng" "apcbc" "ammo" 3 {max 52}{value 30}}
			{item "bullet57" "us-eng" "us" "apcbc" "ammo" 3 {max 49}{value 30}}
			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 41}{value 40}}
			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 40}{value 50}}
			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 23}{value 50}}
			{item "bullet76" "us3inch" "apcbc" "ammo" 2 {max 40}{value 40}}
			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 45}{value 50}}
			{item "bullet88" "gerl" "apcbc" "ammo" 2 {max 24}{value 50}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}{value 10}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 25}{value 60}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 25}{value 60}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 7}{value 30}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "sm" "ammo" 1 {max 7}{value 30}}
			{item "bullet105_hun" "fg" "ammo" 1 {max 45}{value 50}}
			{item "bullet150" "ger" "fg" "ammo" 1 {max 9}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "fg" "ammo" 1 {max 9}{value 150}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 90}{value 20}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 30}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 49}{value 20}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 320}{value 20}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 316}{value 20}}
			{item "bullet50" "ger" "fg" "ammo" 3 {max 48}{value 30}}
			{item "bullet50" "gerl" "fg" "ammo" 3 {max 40}{value 30}}
			{item "bullet57" "us-eng" "eng" "fg" "ammo" 3 {max 36}{value 30}}
			{item "bullet57" "us-eng" "us" "fg" "ammo" 3 {max 10}{value 30}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 41}{value 50}}
			{item "bullet75" "gerlg" "fg" "ammo" 1 {max 6}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 30
			{item "bullet75" "gerlg" "fg" "ammo" 1 {max 6}{value 15}}
			{item "bullet75" "gerlg" "fg" "ammo" 1 {max 6}{value 15}}
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 10}{value 50}}
			{item "bullet75" "gers" "fg" "ammo" 2 {max 36}{value 20}}
			{item "bullet75" "gers" "sm" "ammo" 1 {max 4}{value 20}}
			{item "bullet75_hun" "fg" "ammo" 2 {max 26}{value 20}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 13}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 13}{value 20}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 13}{value 20}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 41}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 50
			{item "bullet88" "ger" "fg" "ammo" 1 {max 41}{value 25}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 41}{value 25}}
			{item "bullet88" "gerl" "fg" "ammo" 2 {max 15}{value 50}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 6}{value 30}}
			{item "gabauer_belt" "ammo" 100 {max 250}{value 10}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 6}{value 20}}
			{item "mgun" "ammo" 100 {max 250}{value 10}}
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "dp27_mag" "ammo" 94 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1504, capped at 250 (machine gun resupply)
			{item "dt29_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1560, capped at 250 (machine gun resupply)
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 2}}
			{item "nagant_clip" "ammo" 28 {max 28}}
			{item "tt_mag" "ammo" 32 {max 32}}
			{item "ppd40_mag" "ammo" 71 {max 213}}
			{item "ppsh_mag" "ammo" 71 {max 213}}
			{item "ppsh41_mag" "ammo" 70 {max 210}}
			{item "pps43_mag" "ammo" 70 {max 210}}
			{item "rus_mg_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "sks_clip" "ammo" 20 {max 40}}
			{item "svt40_mag" "ammo" 20 {max 40}}

			{item "rifle" "ammo" 20 {max 40}}
			{item "pistol" "ammo" 71 {max 210}}
			{item "mgun" "green" "ammo" 100	{max 240}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 300}; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "mortar82" "rus" "fg" "ammo" 2 {max 100}{value 3}}
			;{item "mortar82" "rus" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar120" "rus" "fg" "ammo" 1 {max 100}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			{item "mortar120" "rus" "hefg" "ammo" 1 {max 100}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			;{item "mortar120" "rus" "wp" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 10); value 10 halved to 5 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 5
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet20" "rus" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "rus" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}

			{item "bullet37" "rus" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet37" "rus" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}

			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 100}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 100}{value 3}}
			; 2026-12-04 SC-S12 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet45" "rus" "canister" "ammo" 1 {max 10}{value 3}} moved to the sub-mod robz shrapnel canister

			{item "bullet57" "rus" "aphebc" "ammo" 3 {max 100}{value 3}}
			{item "bullet57" "rus" "fg" "ammo" 3 {max 100}{value 3}}

			{item "bullet76" "rus" "br350a" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "br350sp" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}
			;{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 12, value 7); value 7 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4; before: 2026-11-29 (merge, owner "it probably had its own rounds check goh"): regimental round of 76mm_kt26 / 76mm_m43, as the row above
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}
			; 2026-12-04 SC-S13 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rus" "canister" "ammo" 1 {max 10}{value 4}} moved to the sub-mod robz shrapnel canister
			; 2026-12-04 SC-S14 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rus" "shrapnel" "ammo" 1 {max 10}{value 4}} moved to the sub-mod robz shrapnel canister
			; 2026-12-04 SC-S15 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rusreg" "shrapnel" "ammo" 1 {max 10}{value 4}} moved to the sub-mod robz shrapnel canister
			; 2026-12-04 SC-S16 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rusreg" "canister" "ammo" 1 {max 10}{value 4}} moved to the sub-mod robz shrapnel canister

			{item "bullet85" "rus" "aphe" "ammo" 2 {max 50}{value 5}}
			{item "bullet85" "rus" "aphebc" "ammo" 2 {max 50}{value 5}}
			{item "bullet85" "rus" "fg" "ammo" 2 {max 50}{value 5}}

			{item "bullet100" "rus" "aphe" "ammo" 1 {max 30}{value 6}}
			{item "bullet100" "rus" "aphebc" "ammo" 1 {max 30}{value 6}}
			{item "bullet100" "rus" "fg" "ammo" 1 {max 30}{value 6}}

			{item "bullet122" "rus" "fg" "ammo" 1 {max 28}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet122" "rus" "fg" "ammo" 1 {max 28}{value 10}}
			;{item "bullet122" "rus" "wp" "ammo" 1 {max 6}{value 6}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 6, value 12); value 12 halved to 6 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 6

			{item "bullet122" "rusl" "aphe" "ammo" 1 {max 20}{value 10}}
			{item "bullet122" "rusl" "aphebc" "ammo" 1 {max 20}{value 10}}
			{item "bullet122" "rusl" "fg" "ammo" 1 {max 12}{value 10}}

			{item "bullet152" "rusd" "fg" "ammo" 1 {max 6}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "rusd" "fg" "ammo" 1 {max 6}{value 15}}

			{item "bullet152" "rus" "ap" "ammo" 1 {max 12}{value 15}}
			{item "bullet152" "rus" "fg" "ammo" 1 {max 24}{value 15}}

			{item "bullet152" "rusl" "aphebc" "ammo" 1 {max 5}{value 15}}
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 14}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 14}{value 15}}
			;
			{item "bullet203" "ammo" 1 {max 3}{value 40}}

			{item "bullet280" "f674k" "ammo" 1 {max 3}{value 50}}
			{item "bullet280" "f674" "ammo" 1 {max 3}{value 50}}
			;
			{item "bm8" "ammo" 4 {max 48}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 12 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 10
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 16 rows, was 1 of 2 for 30; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 20
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "m31" "ammo" 1 {max 24}{value 30}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 12 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 20
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; captured: value 10 x 1; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 192
			{item "mauser_clip" "mauser" "ammo" 20 {max 30}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 60
			{item "bullet37" "us" "ap" "ammo" 3 {max 31}{value 30}}	; lend-lease: value 10 x 3; 2026-11-30 owner: "49.2 cap to load" - max was 100
			{item "bullet37" "us" "fg" "ammo" 3 {max 28}{value 30}}	; lend-lease: value 10 x 3; 2026-11-30 owner: "49.2 cap to load" - max was 100
			{item "bullet75" "us" "ap" "ammo" 2 {max 51}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 50
			{item "bullet75" "us" "fg" "ammo" 1 {max 51}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 50
			{item "bullet75" "us" "fg" "ammo" 1 {max 51}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 51}{value 20}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 39}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 50
			{item "bullet76" "us" "apcbc" "ammo" 2 {max 22}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 50
			{item "bullet76" "us" "ap" "ammo" 2 {max 8}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 50
			{item "bullet76" "us" "fg" "ammo" 1 {max 45}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 40
			{item "bullet76" "us" "fg" "ammo" 1 {max 45}{value 20}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 45}{value 20}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 1500; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2650, capped at 250 (machine gun resupply)
			{item "springfield_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "piatrocket" "ammo" 1 {max 7}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 6

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "nebel" "fg" "ammo" 1 {max 6}{value 250}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1; before: captured sWG 41, imported: 10 x the home price
			{item "nebel" "fg" "ammo" 1 {max 6}{value 250}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 250}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 250}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 250}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 250}}
		}
		{radius 			10}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				500}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_rus_special: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_rus_special")
(define "box_ammo_rus_special"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet37" "ger" "apcr" "ammo" 1 {max 1}{value 20}}
			{item "bullet50" "ger" "apcr" "ammo" 1 {max 1}{value 30}}
			{item "bullet50" "gerl" "apcr" "ammo" 1 {max 1}{value 30}}
			{item "bullet105" "ger" "heat" "ammo" 1 {max 4}{value 75}}	; 2026-12-30: was value 80, more than this source holds (limit 75), so it never gave a round
			{item "bullet105_hun" "heat" "ammo" 1 {max 6}{value 50}}
			{item "bullet75" "ger" "heatb" "ammo" 1 {max 5}{value 50}}
			{item "bullet75" "ger" "heatc" "ammo" 1 {max 5}{value 50}}
			{item "bullet75" "gerlg" "heat" "ammo" 1 {max 5}{value 40}}
			{item "bullet75" "gerp" "heatb" "ammo" 1 {max 5}{value 60}}
			{item "bullet75" "gers" "heat" "ammo" 1 {max 8}{value 40}}
			{item "bullet75" "gers" "heata" "ammo" 1 {max 8}{value 40}}
			{item "bullet88" "ger" "heat" "ammo" 1 {max 5}{value 60}}
			{item "hmgun" "inc" "ammo" 30 {max 250}{value 20}}
			{item "mortar82" "rus" "wp" "ammo" 1 {max 10}{value 4}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "mortar120" "rus" "wp" "ammo" 1 {max 10}{value 15}}	; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 10
			{item "mortar120" "rus" "inc" "ammo" 1 {max 10}{value 15}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 10

			{item "bullet45" "rus" "apcr" "ammo" 1 {max 10}{value 3}}

			{item "bullet57" "rus" "apcr" "ammo" 1 {max 10}{value 4}}

			{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 7}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1; before: 2026-11-30 owner: "50.3 ... yes raise the limit" - max was 10; 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 7}}
			{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 7}}
			{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 7}}
			{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 7}}
			{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 7}}
			{item "bullet76" "rus" "apcr" "ammo" 1 {max 10}{value 6}}
			{item "bullet76" "rus" "heat" "ammo" 1 {max 10}{value 6}}
			{item "bullet76" "rusreg" "heat" "ammo" 1 {max 10}{value 6}}	; 2026-11-29 (merge, owner "it probably had its own rounds check goh"): regimental round of 76mm_kt26 / 76mm_m43, as the row above

			{item "bullet85" "rus" "apcr" "ammo" 1 {max 10}{value 7}}

			{item "bullet122" "rus" "wp" "ammo" 1 {max 6}{value 12}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 4 rows, was 1; before: 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus is special ammo again, not smoke: row live again in the special box at full value (count, max and value as before the smoke move of the same day, which had commented it out)
			{item "bullet122" "rus" "wp" "ammo" 1 {max 6}{value 12}}
			{item "bullet122" "rus" "wp" "ammo" 1 {max 6}{value 12}}
			{item "bullet122" "rus" "wp" "ammo" 1 {max 6}{value 12}}
			{item "bullet122" "rus" "heat" "ammo" 1 {max 6}{value 10}}

		;{item "bullet152" "rusl" "heat" "ammo" 1 {max 100}{value 7}};not used ww2

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "nebel" "incendiary" "ammo" 1 {max 6}{value 75}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1; before: captured sWG 41, imported: 10 x the home price, held to what this source holds
			{item "nebel" "incendiary" "ammo" 1 {max 6}{value 75}}
			{item "nebel" "incendiary" "ammo" 1 {max 6}{value 75}}
			{item "nebel" "incendiary" "ammo" 1 {max 6}{value 75}}
			{item "nebel" "incendiary" "ammo" 1 {max 6}{value 75}}
			{item "nebel" "incendiary" "ammo" 1 {max 6}{value 75}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				75}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_rus_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_rus_art")
(define "box_ammo_rus_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 150}{value 20}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 51}{value 20}}
			{item "bullet57" "us-eng" "eng" "ap" "ammo" 3 {max 48}{value 30}}
			{item "bullet57" "us-eng" "us" "ap" "ammo" 3 {max 40}{value 30}}
			{item "bullet75_hun" "ap" "ammo" 2 {max 25}{value 20}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet50" "ger" "apc" "ammo" 3 {max 50}{value 30}}
			{item "bullet50" "gerl" "apc" "ammo" 3 {max 42}{value 30}}
			{item "bullet75" "gers" "apc" "ammo" 2 {max 31}{value 20}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 30}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 61}{value 30}}
			{item "bullet57" "us-eng" "eng" "apcbc" "ammo" 3 {max 52}{value 30}}
			{item "bullet57" "us-eng" "us" "apcbc" "ammo" 3 {max 49}{value 30}}
			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 41}{value 40}}
			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 40}{value 50}}
			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 23}{value 50}}
			{item "bullet76" "us3inch" "apcbc" "ammo" 2 {max 40}{value 40}}
			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 45}{value 50}}
			{item "bullet88" "gerl" "apcbc" "ammo" 2 {max 24}{value 50}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_besa" "belt" "red" "ammo" 100 {max 250}{value 10}}	; 2026-12-30 owner: "Split ammo if there is an overlap like that": was mg_mauser belt red, the MG 34 and MG 42 took it
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 25}{value 60}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 25}{value 60}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 7}{value 30}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "sm" "ammo" 1 {max 7}{value 30}}
			{item "bullet105_hun" "fg" "ammo" 1 {max 45}{value 50}}
			{item "bullet150" "ger" "fg" "ammo" 1 {max 9}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30: was value 150, more than this source holds (limit 80), so it never gave a round
			{item "bullet150" "ger" "fg" "ammo" 1 {max 9}{value 80}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 80}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 90}{value 20}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 30}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 49}{value 20}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 320}{value 20}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 316}{value 20}}
			{item "bullet50" "ger" "fg" "ammo" 3 {max 48}{value 30}}
			{item "bullet50" "gerl" "fg" "ammo" 3 {max 40}{value 30}}
			{item "bullet57" "us-eng" "eng" "fg" "ammo" 3 {max 36}{value 30}}
			{item "bullet57" "us-eng" "us" "fg" "ammo" 3 {max 10}{value 30}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "ger" "fg" "ammo" 1 {max 40}{value 20}}
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 41}{value 50}}
			{item "bullet75" "gerlg" "fg" "ammo" 1 {max 6}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 30
			{item "bullet75" "gerlg" "fg" "ammo" 1 {max 6}{value 15}}
			{item "bullet75" "gerlg" "fg" "ammo" 1 {max 6}{value 15}}
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 10}{value 50}}
			{item "bullet75" "gers" "fg" "ammo" 2 {max 36}{value 20}}
			{item "bullet75" "gers" "sm" "ammo" 1 {max 4}{value 20}}
			{item "bullet75_hun" "fg" "ammo" 2 {max 26}{value 20}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 13}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 13}{value 20}}
			{item "bullet76" "us3inch" "fg" "ammo" 1 {max 13}{value 20}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 41}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 50
			{item "bullet88" "ger" "fg" "ammo" 1 {max 41}{value 25}}
			{item "bullet88" "ger" "fg" "ammo" 1 {max 41}{value 25}}
			{item "bullet88" "gerl" "fg" "ammo" 2 {max 15}{value 50}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 6}{value 30}}
			{item "gabauer_belt" "ammo" 100 {max 250}{value 10}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 6}{value 20}}
			{item "mgun" "ammo" 100 {max 250}{value 10}}
			{item "mortar82" "rus" "fg" "ammo" 2 {max 30}{value 3}}
			;{item "mortar82" "rus" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "mortar120" "rus" "fg" "ammo" 1 {max 10}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			{item "mortar120" "rus" "hefg" "ammo" 1 {max 10}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			;{item "mortar120" "rus" "wp" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 10); value 10 halved to 5 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 5
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet20" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "rus" "zenite" "fg" "ammo" 10 {max 200}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}

			{item "bullet37" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "rus" "zenite" "fg" "ammo" 10 {max 100}{value 2}}

			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-04 SC-S17 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet45" "rus" "canister" "ammo" 1 {max 2}{value 3}} moved to the sub-mod robz shrapnel canister

			{item "bullet57" "rus" "aphebc" "ammo" 3 {max 8}{value 3}}
			{item "bullet57" "rus" "fg" "ammo" 3 {max 8}{value 3}}

			{item "bullet76" "rus" "br350a" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "rus" "br350sp" "ammo" 2 {max 7}{value 4}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "rus" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 7}{value 2}}
			;{item "bullet76" "rus" "wp" "ammo" 1 {max 12}{value 4}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 12, value 7); value 7 halved to 4 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 4
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 7}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4; before: 2026-11-29 (merge, owner "it probably had its own rounds check goh"): regimental round of 76mm_kt26 / 76mm_m43, as the row above
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 7}{value 2}}
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 7}{value 2}}
			; 2026-12-04 SC-S18 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rus" "canister" "ammo" 1 {max 2}{value 4}} moved to the sub-mod robz shrapnel canister
			; 2026-12-04 SC-S19 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rus" "shrapnel" "ammo" 1 {max 2}{value 4}} moved to the sub-mod robz shrapnel canister
			; 2026-12-04 SC-S20 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rusreg" "shrapnel" "ammo" 1 {max 2}{value 4}} moved to the sub-mod robz shrapnel canister
			; 2026-12-04 SC-S21 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet76" "rusreg" "canister" "ammo" 1 {max 2}{value 4}} moved to the sub-mod robz shrapnel canister

			{item "bullet85" "rus" "aphe" "ammo" 2 {max 7}{value 5}}
			{item "bullet85" "rus" "aphebc" "ammo" 2 {max 7}{value 5}}
			{item "bullet85" "rus" "fg" "ammo" 2 {max 7}{value 5}}

			{item "bullet100" "rus" "aphe" "ammo" 1 {max 6}{value 6}}
			{item "bullet100" "rus" "aphebc" "ammo" 1 {max 6}{value 6}}
			{item "bullet100" "rus" "fg" "ammo" 1 {max 6}{value 6}}

			{item "bullet122" "rus" "fg" "ammo" 1 {max 6}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet122" "rus" "fg" "ammo" 1 {max 6}{value 10}}
			;{item "bullet122" "rus" "wp" "ammo" 1 {max 6}{value 6}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 6, value 12); value 12 halved to 6 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 6

			{item "bullet122" "rusl" "aphe" "ammo" 1 {max 6}{value 10}}
			{item "bullet122" "rusl" "aphebc" "ammo" 1 {max 6}{value 10}}
			{item "bullet122" "rusl" "fg" "ammo" 1 {max 6}{value 10}}

			{item "bullet152" "rusd" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "rusd" "fg" "ammo" 1 {max 5}{value 15}}

			{item "bullet152" "rus" "ap" "ammo" 1 {max 5}{value 15}}
			{item "bullet152" "rus" "fg" "ammo" 1 {max 5}{value 15}}

			{item "bullet152" "rusl" "aphebc" "ammo" 1 {max 5}{value 15}}
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 5}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 5}{value 15}}
			;
			{item "bullet203" "ammo" 1 {max 3}{value 40}}

			{item "bullet280" "f674k" "ammo" 1 {max 3}{value 50}}
			{item "bullet280" "f674" "ammo" 1 {max 3}{value 50}}
			;
			{item "bm8" "ammo" 4 {max 48}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 12 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 10
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "bm8" "ammo" 4 {max 48}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 16 rows, was 1 of 2 for 30; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 20
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "katusha" "ammo" 1 {max 32}{value 15}}
			{item "m31" "ammo" 1 {max 24}{value 30}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 12 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 20
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}
			{item "m31" "ammo" 1 {max 24}{value 30}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet37" "us" "ap" "ammo" 3 {max 31}{value 30}}	; lend-lease: value 10 x 3; 2026-11-30 owner: "49.2 cap to load" - max was 10
			{item "bullet37" "us" "fg" "ammo" 3 {max 28}{value 30}}	; lend-lease: value 10 x 3; 2026-11-30 owner: "49.2 cap to load" - max was 10
			{item "bullet75" "us" "ap" "ammo" 2 {max 51}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet75" "us" "fg" "ammo" 1 {max 51}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet75" "us" "fg" "ammo" 1 {max 51}{value 20}}
			{item "bullet75" "us" "fg" "ammo" 1 {max 51}{value 20}}
			{item "bullet75" "us" "apcbc" "ammo" 2 {max 39}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet76" "us" "apcbc" "ammo" 2 {max 22}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet76" "us" "ap" "ammo" 2 {max 8}{value 40}}	; lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet76" "us" "fg" "ammo" 1 {max 45}{value 20}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 40; before: lend-lease: value 10 x 4; 2026-11-30 owner: "49.2 cap to load" - max was 7
			{item "bullet76" "us" "fg" "ammo" 1 {max 45}{value 20}}
			{item "bullet76" "us" "fg" "ammo" 1 {max 45}{value 20}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "nebel" "fg" "ammo" 1 {max 6}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1; before: captured sWG 41, imported: 10 x the home price, held to what this source holds
			{item "nebel" "fg" "ammo" 1 {max 6}{value 80}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 80}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 80}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 80}}
			{item "nebel" "fg" "ammo" 1 {max 6}{value 80}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				80}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; truck_ammo_rus_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_rus_inf")
(define "truck_ammo_rus_inf"
	{extender "supply_zone"
		{resupply
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "dp27_mag" "ammo" 94 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1034, capped at 250 (machine gun resupply)
			{item "dt29_mag" "ammo" 120 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1080, capped at 250 (machine gun resupply)
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 2}}
			{item "nagant_clip" "ammo" 28 {max 28}}
			{item "tt_mag" "ammo" 32 {max 32}}
			{item "ppd40_mag" "ammo" 71 {max 213}}
			{item "ppsh_mag" "ammo" 71 {max 213}}
			{item "ppsh41_mag" "ammo" 70 {max 210}}
			{item "pps43_mag" "ammo" 70 {max 210}}
			{item "rus_mg_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "sks_clip" "ammo" 20 {max 40}}
			{item "svt40_mag" "ammo" 20 {max 40}}

			{item "rifle" "ammo" 20 {max 40}}
			{item "pistol" "ammo" 71 {max 210}}
			{item "mgun" "green" "ammo" 100	{max 240}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "mortar82" "rus" "fg" "ammo" 2 {max 100}{value 3}}
			;{item "mortar82" "rus" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 300}; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 100}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 100}{value 3}}
			; 2026-12-04 SC-S22 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet45" "rus" "canister" "ammo" 1 {max 10}{value 3}} moved to the sub-mod robz shrapnel canister

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}	; captured: value 10 x 1; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 192
			{item "mauser_clip" "mauser" "ammo" 20 {max 30}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 60
			{item "flaer" "ammo" 5 {max 50}{value 15}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 1000; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2650, capped at 250 (machine gun resupply)
			{item "springfield_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "piatrocket" "ammo" 1 {max 7}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 6

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet37" "rus" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet37" "rus" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "rus" "zenite" "ap" "ammo" 10 {max 1000}{value 2}}
			{item "bullet20" "rus" "zenite" "fg" "ammo" 10 {max 1000}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 31}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 28}{value 30}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 30}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 30}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 61}{value 30}}
			{item "gabauer_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 150}{value 20}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 90}{value 20}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "9x25" "ammo" 25 {max 160}{value 10}}
			{item "8x56" "ammo" 20 {max 200}{value 10}}
			{item "7x57" "ammo" 20 {max 200}{value 10}}
			{item "solothurn31m_mag" "ammo" 30 {max 200}{value 10}}
			{item "zb_vz26_mag" "ammo" 20 {max 120}{value 10}}
			{item "walther_mag" "ammo" 32 {max 32}{value 10}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 51}{value 20}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 49}{value 20}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 316}{value 20}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 320}{value 20}}
			{item "mab_38a_mag" "ammo" 120 {max 160}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bazooka" "ammo" 1 {max 6}{value 10}}	; lend-lease, imported: 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}{value 10}}	; captured, imported: 10 x the home price
		}
		{radius 			10}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				300}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; halftrack_ammo_rus_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("halftrack_ammo_rus_inf")
(define "halftrack_ammo_rus_inf"
	{extender "supply_zone"
		{resupply
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "dp27_mag" "ammo" 47 {max 141}}
			{item "dt29_mag" "ammo" 60 {max 240}}
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 2}}
			{item "nagant_clip" "ammo" 28 {max 28}}
			{item "tt_mag" "ammo" 32 {max 32}}
			{item "ppd40_mag" "ammo" 71 {max 213}}
			{item "ppsh_mag" "ammo" 71 {max 213}}
			{item "ppsh41_mag" "ammo" 70 {max 210}}
			{item "pps43_mag" "ammo" 70 {max 210}}
			{item "rus_mg_belt" "ammo" 50 {max 250}}
			{item "rus_mg_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "sks_clip" "ammo" 20 {max 40}}
			{item "svt40_mag" "ammo" 20 {max 40}}

			{item "rifle" "ammo" 20 {max 40}}
			{item "pistol" "ammo" 71 {max 210}}
			{item "mgun" "green" "ammo" 100	{max 240}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "mortar82" "rus" "fg" "ammo" 2 {max 30}{value 3}}
			;{item "mortar82" "rus" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 300}; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-04 SC-S23 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet45" "rus" "canister" "ammo" 1 {max 2}{value 3}} moved to the sub-mod robz shrapnel canister
		}
		{radius 			8}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				150}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_small_rus: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_small_rus")
(define "box_ammo_small_rus"
	{extender "supply_zone"
		{resupply
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "dp27_mag" "ammo" 47 {max 141}}
			{item "dt29_mag" "ammo" 60 {max 240}}
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 2}}
			{item "nagant_clip" "ammo" 28 {max 28}}
			{item "tt_mag" "ammo" 32 {max 32}}
			{item "ppd40_mag" "ammo" 71 {max 213}}
			{item "ppsh_mag" "ammo" 71 {max 213}}
			{item "ppsh41_mag" "ammo" 70 {max 210}}
			{item "pps43_mag" "ammo" 70 {max 210}}
			{item "rus_mg_belt" "ammo" 50 {max 250}}
			{item "rus_mg_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "sks_clip" "ammo" 20 {max 40}}
			{item "svt40_mag" "ammo" 20 {max 40}}

			{item "rifle" "ammo" 20 {max 40}}
			{item "pistol" "ammo" 71 {max 210}}
			{item "mgun" "green" "ammo" 100	{max 240}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "mortar82" "rus" "fg" "ammo" 2 {max 30}{value 3}}
			;{item "mortar82" "rus" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "rus" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "rus" "zenite" "fg" "ammo" 10 {max 200}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}
			{item "mg_mauser" "drum" "ammo" 100 {max 250}{value 10}}
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 31}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 28}{value 30}}
			{item "springfield_belt" "ammo" 100 {max 250}{value 10}}
			{item "springfield_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 30}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 30}}
			{item "mauser_clip" "mauser" "ammo" 20 {max 30}{value 10}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 61}{value 30}}
			{item "gabauer_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 150}{value 20}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 90}{value 20}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "9x25" "ammo" 25 {max 160}{value 10}}
			{item "8x56" "ammo" 20 {max 200}{value 10}}
			{item "7x57" "ammo" 20 {max 200}{value 10}}
			{item "solothurn31m_mag" "ammo" 30 {max 200}{value 10}}
			{item "zb_vz26_mag" "ammo" 20 {max 120}{value 10}}
			{item "walther_mag" "ammo" 32 {max 32}{value 10}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 51}{value 20}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 49}{value 20}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 316}{value 20}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 320}{value 20}}
			{item "mab_38a_mag" "ammo" 120 {max 160}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bazooka" "ammo" 1 {max 6}{value 10}}	; lend-lease, imported: 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}{value 10}}	; captured, imported: 10 x the home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				30}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
; box_ammo_rus_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_rus_inf")
(define "box_ammo_rus_inf"
	{extender "supply_zone"
		{resupply
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "dp27_mag" "ammo" 47 {max 141}}
			{item "dt29_mag" "ammo" 60 {max 240}}
			{item "dt29_mag" "ap" "ammo" 60 {max 60}{value 2}}
			{item "nagant_clip" "ammo" 28 {max 28}}
			{item "tt_mag" "ammo" 32 {max 32}}
			{item "ppd40_mag" "ammo" 71 {max 213}}
			{item "ppsh_mag" "ammo" 71 {max 213}}
			{item "ppsh41_mag" "ammo" 70 {max 210}}
			{item "pps43_mag" "ammo" 70 {max 210}}
			{item "rus_mg_belt" "ammo" 50 {max 250}}
			{item "rus_mg_belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "sks_clip" "ammo" 20 {max 40}}
			{item "svt40_mag" "ammo" 20 {max 40}}

			{item "rifle" "ammo" 20 {max 40}}
			{item "pistol" "ammo" 71 {max 210}}
			{item "mgun" "green" "ammo" 100	{max 240}}
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 20}}
			{item "mortar82" "rus" "fg" "ammo" 2 {max 30}{value 3}}
			;{item "mortar82" "rus" "wp" "ammo" 1 {max 10}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke, moved here from box_ammo_rus_special (there count 1, max 10, value 4); value 4 halved to 2 (engine reads value as an integer, rounded up); 2026-12-05 owner: "White and yellow phosphorus go back to special ammo" - phosphorus back to the special box only: this ordinary-list row commented out, it was live here at value 2
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 300}; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			; 2026-12-04 SC-S24 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet45" "rus" "canister" "ammo" 1 {max 2}{value 3}} moved to the sub-mod robz shrapnel canister

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "mg_mauser" "drum" "ammo" 50 {max 250}{value 10}}	; captured: value 10 x 1; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mp40_mag" "ammo" 96 {max 96}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 192
			{item "mauser_clip" "mauser" "ammo" 20 {max 30}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 60
			{item "flaer" "ammo" 5 {max 50}{value 15}}
			{item "springfield_belt" "ammo" 50 {max 250}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 250; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2650, capped at 250 (machine gun resupply)
			{item "springfield_belt" "ap" "ammo" 50 {max 100}{value 10}}
			{item "piatrocket" "ammo" 1 {max 7}{value 10}}	; lend-lease: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 6

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet37" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "rus" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "rus" "zenite" "fg" "ammo" 10 {max 200}{value 2}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "hmgun" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet40" "eng" "ap" "ammo" 3 {max 93}{value 30}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}{value 10}}
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 250}{value 20}}
			{item "bren_mag" "ammo" 112 {max 250}{value 10}}
			{item "bullet37" "us" "ap" "ammo" 3 {max 31}{value 30}}
			{item "bullet37" "us" "fg" "ammo" 3 {max 28}{value 30}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 30}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 30}}
			{item "bullet40" "eng" "apcbc" "ammo" 3 {max 61}{value 30}}
			{item "gabauer_belt" "ammo" 100 {max 250}{value 10}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 150}{value 20}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 90}{value 20}}
			{item "bullet40" "us" "zenite" "ap" "ammo" 10 {max 80}{value 20}}
			{item "bullet40" "us" "zenite" "fg" "ammo" 10 {max 80}{value 20}}
			{item "9x25" "ammo" 25 {max 160}{value 10}}
			{item "8x56" "ammo" 20 {max 200}{value 10}}
			{item "7x57" "ammo" 20 {max 200}{value 10}}
			{item "solothurn31m_mag" "ammo" 30 {max 200}{value 10}}
			{item "zb_vz26_mag" "ammo" 20 {max 120}{value 10}}
			{item "walther_mag" "ammo" 32 {max 32}{value 10}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 51}{value 20}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 49}{value 20}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 316}{value 20}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 320}{value 20}}
			{item "mab_38a_mag" "ammo" 120 {max 160}{value 10}}
			{item "breda_mag" "ammo" 20 {max 160}{value 10}}
			{item "9x17" "ammo" 20 {max 35}{value 10}}
			{item "6x52" "ammo" 20 {max 200}{value 10}}
			{item "bredasafat_belt" "ammo" 100 {max 250}{value 10}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "bazooka" "ammo" 1 {max 6}{value 10}}	; lend-lease, imported: 10 x the home price
			{item "panzershreck" "ammo" 1 {max 6}{value 10}}	; captured, imported: 10 x the home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)


;###############################################################################
;                               	Axis Minors

; truck_ammo_axm_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_axm_art")
(define "truck_ammo_axm_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 3}}
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 20}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "bullet50" "gerl" "apc" "ammo" 3 {max 9}{value 3}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 3}}
			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 23}{value 5}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet85" "rus" "aphe" "ammo" 2 {max 2}{value 50}}
			{item "bullet152" "rusl" "aphebc" "ammo" 1 {max 5}{value 150}}
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 6}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 3}}
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 15}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 8}}
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 14}{value 150}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 14}{value 150}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 70}{value 2}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 3}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet50" "gerl" "fg" "ammo" 3 {max 5}{value 3}}
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 10}{value 5}}
			{item "bullet75" "gers" "sm" "ammo" 1 {max 4}{value 2}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 50
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 30
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "dshk_belt" "ammo" 30 {max 100}{value 20}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 12}{value 20}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "mortar50" "ger" "fg" "ammo" 2 {max 100}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "mortar120" "ger" "fg" "ammo" 1 {max 100}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			{item "mortar120" "ger" "sm" "ammo" 1 {max 100}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "bullet75" "gers" "apc" "ammo" 2 {max 20}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet75_kwk37_ger" "ap"
			{item "bullet75" "gers" "fg" "ammo" 2 {max 15}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet75_kwk37_ger" "fg"
;			{item "bullet75_350r_ger" "cu" "ammo" 2 {max 20}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; no such round file and no PaK 97/38 or PaK 36(r) gun in the mod; the nearest rounds already have rows (bullet75 gers fg, bullet76 rus fg)
;			{item "bullet75_350r_ger" "fg" "ammo" 2 {max 20}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; no such round file and no PaK 97/38 or PaK 36(r) gun in the mod; the nearest rounds already have rows (bullet75 gers fg, bullet76 rus fg)
;			{item "bullet76_ger" "fg" "ammo" 2 {max 15}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; no such round file and no PaK 97/38 or PaK 36(r) gun in the mod; the nearest rounds already have rows (bullet75 gers fg, bullet76 rus fg)
			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 10}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 10}{value 3}}

			{item "bullet75_ita" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 15}{value 2}}
			; 2026-12-04 SC-S25 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet75_ita" "shrapnel" "ammo" 1 {max 3}{value 2}} moved to the sub-mod robz shrapnel canister
			{item "bullet90_ita" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet90_ita" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet20_ita" "zenite" "ammo" 10 {max 1720}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}; 2026-11-30 owner: "49.4 a" - max was 200, raised to the start load
			{item "bullet47_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet149_ita" "fg" "ammo" 1 {max 10}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "1a" - was value 5, now as the other armies
			{item "bullet149_ita" "fg" "ammo" 1 {max 10}{value 15}}
			{item "bullet149_ita" "fg" "ammo" 1 {max 10}{value 15}}
			{item "bullet210_ita" "ammo" 1 {max 18}{value 40}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30 owner: "1a" - was value 5, now as the other armies; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 10}
			{item "bullet210_ita" "ammo" 1 {max 18}{value 40}}


			{item "5cm_grenade_brixia" "fg" "ammo" 4 {max 8}{value 2}}
			{item "13x96" "ammo" 100 {max 200}}
			{item "8x59" "ammo" 25 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2400, capped at 250 (machine gun resupply)
			{item "8x59" "ap" "ammo" 25 {max 100}{value 2}}

			{item "bullet40_hun" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 200}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}
			{item "bullet75_hun" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet75_hun" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet105_hun" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet75_hun" "ap" "ammo" 2 {max 20}{value 2}}
			{item "8x56" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2500, capped at 250 (machine gun resupply)
			;{item "bullet40_hun" "ap" "ammo" 3 {max 30}{value 2}}
			;{item "bullet40_hun" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 200}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}

			{item "bullet20" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet20_rus" "zenite"
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet20x105b_hun" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet20x105b_hun" "ap" "ammo" 2 {max 40}{value 5}}



			{item "bullet37_fin" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_fin" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 25}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "Fix the french ones" - was 3 for 20; now the price of the US 155 mm
			{item "bullet155_fra" "fg" "ammo" 1 {max 25}{value 15}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 25}{value 15}}
;			{item "bullet75_ger" "apcbc" "ammo" 3 {max 30}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; bullet75_ger is no round; it doubles the "bullet75" "ger" rows below
;			{item "bullet75_ger" "fg" "ammo" 3 {max 30}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; bullet75_ger is no round; it doubles the "bullet75" "ger" rows below
;			{item "bullet75_ger" "apcr" "ammo" 3 {max 30}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; bullet75_ger is no round; it doubles the "bullet75" "ger" rows below
			{item "bullet85" "rus" "aphebc" "ammo"   3 {max 30}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet85_rus" "aphebc"
			{item "bullet85" "rus" "fg" "ammo"   3 {max 30}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet85_rus" "fg"
			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "ger" "fg" "ammo" 2 {max 40}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet88" "ger" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet76" "rus" "br350a" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "br350sp" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4; before: 2026-11-29 (merge, owner "it probably had its own rounds check goh"): regimental round of 76mm_kt26 / 76mm_m43, as the row above
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}

			{item "bullet600" "60cm_light" "ammo" 1 {max 30}{value 75}}
			{item "bullet600" "60cm_heavy" "ammo" 1 {max 30}{value 100}}
			{item "bullet114_fin" "fg" "ammo" 2 {max 40}{value 5}}

			{item "bullet75" "ger" "fg" "ammo" 2 {max 40}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "ger" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 40}{value 5}}	; 2026-11-30 owner: "45.3 yes" - was "apcb"
			;{item "bullet75" "ger" "apcr" "ammo" 2 {max 40}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_axm_special only; this row was here: count 2, max 40, value 5
			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet75" "gerl" "fg" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "gerl" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "gerl" "fg" "ammo" 2 {max 40}{value 5}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet20_hun" "zenite" "ap" "ammo" 10 {max 1354}{value 2}}	; 2026-11-30 owner: "49.4 a" - max was 200, raised to the start load
			{item "bullet20_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 401}{value 20}}	; captured: value 10 x 2; 2026-11-30 owner: "49.2 cap to load" - max was 30
			{item "bullet25_fra" "fg" "ammo" 3 {max 101}{value 20}}	; captured: value 10 x 2; 2026-11-30 owner: "49.2 cap to load" - max was 25
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 2500; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2900, capped at 250 (machine gun resupply)
			{item "reibel_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1500, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 100}{value 2}}










			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1; before: German issue, home price
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1; before: German issue, home price
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "buzoganyveto215" "ammo" 1 {max 4}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30 owner: "The buzogany needs reuspllied now too" - value as the 21 cm Nebelwerfer 42 rocket, max = its own load
			{item "buzoganyveto215" "ammo" 1 {max 4}{value 15}}
			{item "mg_mauser" "drum" "ammo" 100 {max 250}}	; German issue, home price
		}

		{radius 			10}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				500}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)




; box_ammo_axm_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_axm_art")
(define "box_ammo_axm_art"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 3}}
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 20}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "bullet50" "gerl" "apc" "ammo" 3 {max 9}{value 3}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 3}}
			{item "bullet75" "gerp" "apcbc" "ammo" 2 {max 23}{value 5}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet85" "rus" "aphe" "ammo" 2 {max 2}{value 50}}
			{item "bullet152" "rusl" "aphebc" "ammo" 1 {max 5}{value 80}}	; 2026-12-30: was value 150, more than this source holds (limit 80), so it never gave a round
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 6}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "fg" "ammo" 1 {max 8}{value 6}}
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "ger" "sm" "ammo" 1 {max 4}{value 3}}
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "fg" "ammo" 1 {max 6}{value 15}}
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet150" "ger" "sm" "ammo" 1 {max 6}{value 8}}
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 14}{value 80}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30: was value 150, more than this source holds (limit 80), so it never gave a round
			{item "bullet152" "rusl" "fg" "ammo" 1 {max 14}{value 80}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 70}{value 2}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 3}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}
			{item "bullet50" "gerl" "fg" "ammo" 3 {max 5}{value 3}}
			{item "bullet75" "gerp" "fg" "ammo" 2 {max 10}{value 5}}
			{item "bullet75" "gers" "sm" "ammo" 1 {max 4}{value 2}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 50
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "fg" "ammo" 1 {max 12}{value 25}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 30
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "bullet88" "eng" "sm" "ammo" 1 {max 12}{value 15}}
			{item "dshk_belt" "ammo" 30 {max 100}{value 20}}
			{item "mortar60" "us" "fg" "ammo" 2 {max 12}{value 20}}
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}


			{item "mortar50" "ger" "fg" "ammo" 2 {max 100}{value 2}}
			{item "mortar81" "ger" "fg" "ammo" 2 {max 100}{value 3}}
			{item "mortar81" "ger" "sm" "ammo" 2 {max 100}{value 2}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 3 (engine reads value as an integer, rounded up)
			{item "mortar120" "ger" "fg" "ammo" 1 {max 100}{value 9}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 6
			{item "mortar120" "ger" "sm" "ammo" 1 {max 100}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - smoke at half price: value was 6 (engine reads value as an integer, rounded up)	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 3
			{item "bullet75" "gers" "apc" "ammo" 2 {max 20}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet75_kwk37_ger" "ap"
			{item "bullet75" "gers" "fg" "ammo" 2 {max 15}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet75_kwk37_ger" "fg"
;			{item "bullet75_350r_ger" "cu" "ammo" 2 {max 20}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; no such round file and no PaK 97/38 or PaK 36(r) gun in the mod; the nearest rounds already have rows (bullet75 gers fg, bullet76 rus fg)
;			{item "bullet75_350r_ger" "fg" "ammo" 2 {max 20}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; no such round file and no PaK 97/38 or PaK 36(r) gun in the mod; the nearest rounds already have rows (bullet75 gers fg, bullet76 rus fg)
;			{item "bullet76_ger" "fg" "ammo" 2 {max 15}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; no such round file and no PaK 97/38 or PaK 36(r) gun in the mod; the nearest rounds already have rows (bullet75 gers fg, bullet76 rus fg)
			{item "5cm_grenade_brixia" "fg" "ammo" 4 {max 8}{value 2}}
			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 10}{value 3}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet75" "gerlg" "fg" "ammo" 2 {max 10}{value 3}}

			{item "bullet75_ita" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet75_ita" "fg" "ammo" 2 {max 15}{value 2}}
			; 2026-12-04 SC-S26 owner: "batch you can split the shrapnel and canister files into their own mod": row {item "bullet75_ita" "shrapnel" "ammo" 1 {max 3}{value 2}} moved to the sub-mod robz shrapnel canister
			{item "bullet90_ita" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet90_ita" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet20_ita" "zenite" "ammo" 10 {max 1720}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}; 2026-11-30 owner: "49.4 a" - max was 200, raised to the start load
			{item "bullet47_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet149_ita" "fg" "ammo" 1 {max 10}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "1a" - was value 5, now as the other armies
			{item "bullet149_ita" "fg" "ammo" 1 {max 10}{value 15}}
			{item "bullet149_ita" "fg" "ammo" 1 {max 10}{value 15}}
			{item "bullet210_ita" "ammo" 1 {max 18}{value 40}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30 owner: "1a" - was value 5, now as the other armies; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 10}
			{item "bullet210_ita" "ammo" 1 {max 18}{value 40}}
			{item "brixia45" "fg" "ammo" 4 {max 8}{value 2}}
			{item "13x96" "ammo" 100 {max 200}}
			{item "8x59" "ammo" 25 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2400, capped at 250 (machine gun resupply)
			{item "8x59" "ap" "ammo" 25 {max 100}{value 2}}

			{item "bullet40_hun" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 200}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}
			{item "bullet75_hun" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet75_hun" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet105_hun" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet75_hun" "ap" "ammo" 2 {max 20}{value 2}}
			{item "8x56" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2500, capped at 250 (machine gun resupply)
			;{item "bullet40_hun" "ap" "ammo" 3 {max 30}{value 2}}
			;{item "bullet40_hun" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 200}{value 2}}	; 2026-11-30 owner: "45.2 raise it or lower the other side where relevant" - was {max 100}

			{item "bullet20" "rus" "zenite" "ap" "ammo" 10 {max 100}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet20_rus" "zenite"
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet76" "rus" "br350a" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "br350b" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "br350sp" "ammo" 2 {max 50}{value 4}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rus" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1 of 2 for 4; before: 2026-11-29 (merge, owner "it probably had its own rounds check goh"): regimental round of 76mm_kt26 / 76mm_m43, as the row above
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}
			{item "bullet76" "rusreg" "fg" "ammo" 1 {max 64}{value 2}}

			{item "bullet37_fin" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_fin" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 25}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 3 rows, was 1; before: 2026-12-30 owner: "Fix the french ones" - was 3 for 20; now the price of the US 155 mm
			{item "bullet155_fra" "fg" "ammo" 1 {max 25}{value 15}}
			{item "bullet155_fra" "fg" "ammo" 1 {max 25}{value 15}}
			{item "bullet75" "ger" "apcbc" "ammo" 3 {max 30}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was "bullet75_ger" (no such round); now the Resita rounds bullet75 ger, which this crate did not carry
			{item "bullet75" "ger" "fg" "ammo" 3 {max 30}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was "bullet75_ger" (no such round); now the Resita rounds bullet75 ger, which this crate did not carry
			;{item "bullet75" "ger" "apcr" "ammo" 3 {max 30}{value 2}}	; 2026-12-05 owner: "Fix the Axis minor guns": was "bullet75_ger" (no such round); now the Resita rounds bullet75 ger, which this crate did not carry; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_axm_special only; this row was here: count 3, max 30, value 2
			{item "bullet75" "gerl" "apcbc" "ammo" 2 {max 50}{value 5}}

			{item "bullet75" "gerl" "fg" "ammo" 2 {max 50}{value 5}}
			{item "bullet85" "rus" "aphebc" "ammo"   3 {max 30}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet85_rus" "aphebc"
			{item "bullet85" "rus" "fg" "ammo"   3 {max 30}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet85_rus" "fg"
			;{item "bullet85" "rus" "apcr" "ammo"  3 {max 30}{value 2}}	; 2026-11-30 owner: "45.3 yes" - was "bullet85_rus" "apcr"; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_axm_special only; this row was here: count 3, max 30, value 2
			{item "bullet88" "ger" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "ger" "fg" "ammo" 2 {max 40}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet88" "ger" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet88" "gerl" "apcbc" "ammo" 2 {max 50}{value 5}}
			{item "bullet88" "gerl" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet20x105b_hun" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet20x105b_hun" "ap" "ammo" 2 {max 40}{value 5}}
			{item "bullet114_fin" "fg" "ammo" 2 {max 40}{value 5}}


			{item "bullet75" "ger" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet75" "ger" "apcbc" "ammo" 2 {max 40}{value 5}}	; 2026-11-30 owner: "45.3 yes" - was "apcb"
			;{item "bullet75" "ger" "apcr" "ammo" 2 {max 40}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, moved to box_ammo_axm_special only; this row was here: count 2, max 40, value 5

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet20_hun" "zenite" "ap" "ammo" 10 {max 1354}{value 2}}	; 2026-11-30 owner: "49.4 a" - max was 200, raised to the start load
			{item "bullet20_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 401}{value 20}}	; captured: value 10 x 2; 2026-11-30 owner: "49.2 cap to load" - max was 30
			{item "bullet25_fra" "fg" "ammo" 3 {max 101}{value 20}}	; captured: value 10 x 2; 2026-11-30 owner: "49.2 cap to load" - max was 25
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}	; captured: value 10 x 1; 2026-11-30 owner: "49.2 cap to load" - max was 2500; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 2900, capped at 250 (machine gun resupply)
			{item "reibel_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "mortar_flaer" "ammo" 1 {max 5}{value 15}}









			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1; before: German issue, home price
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "fg" "ammo" 1 {max 12}{value 10}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1; before: German issue, home price
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "nebel41" "sm" "ammo" 1 {max 12}{value 5}}
			{item "buzoganyveto215" "ammo" 1 {max 4}{value 15}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1; before: 2026-12-30 owner: "The buzogany needs reuspllied now too" - value as the 21 cm Nebelwerfer 42 rocket, max = its own load
			{item "buzoganyveto215" "ammo" 1 {max 4}{value 15}}
		}
		{radius 			6}
		{resupplyPeriod 	5}
		{regenerationPeriod 0}
		{limit 				80}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)





; truck_ammo_axm_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_axm_inf")
(define "truck_ammo_axm_inf"
	{extender "supply_zone"
		{resupply


			{item "7x53" "ammo" 20 {max 200}}
			{item "9x25" "ammo" 25 {max 200}}
			{item "10x20" "ammo" 20 {max 200}}
			{item "9x17" "ammo" 20 {max 200}}
			{item "7x57" "ammo" 20 {max 200}}
			{item "7x51" "ammo" 20 {max 200}}
			;{item "7,5x55" "ammo" 20 {max 200}}	; 2026-12-30: off, no round and no weapon has this name (game.log: No Stuff found)
			{item "9x19" "ammo" 40 {max 200}}
			;{item "9x19b" "ammo" 20 {max 200}}	; 2026-12-30: off, no round and no weapon has this name (game.log: No Stuff found)
			{item "6x52" "ammo" 20 {max 200}}
			{item "8x56" "ammo" 20 {max 200}}
			{item "8x50" "ammo" 20 {max 200}}
			{item "8x59" "ammo" 20 {max 200}}
			{item "8x59" "ap" "ammo" 20 {max 100}{value 2}}
			{item "13x96" "ammo" 20 {max 200}}

			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: PzB 39, was the shared ptr
			{item "ptr_boys" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: Finnish Boys, was the shared ptr
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "suomi_drum" "ammo" 71 {max 213}}	; 2026-12-30 owner's split rule: 9x19 drum of the Suomi, home price
			{item "ppsh_mag" "ammo" 71 {max 213}{value 10}}	; 2026-12-30 owner's split rule: captured PPSh, 10 x the home price; was 1 while the Suomi shared the drum
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count

			{item "mp40_mag" "ammo" 32 {max 200}}
			{item "solothurn31m_mag" "ammo" 30 {max 200}}
			{item "zb_vz26_mag" "ammo" 20 {max 200}}
			{item "breda_mag" "ammo" 20 {max 200}}
			{item "LSM26_mag" "ammo" 20 {max 200}}

			{item "gabauer_belt" "ammo" 100 {max 200}}
			{item "bredam38_belt" "ammo" 100 {max 200}}
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 2}}
			{item "ravelli_belt" "ammo" 100 {max 200}}


			{item "mab_38a_mag" "ammo" 40 {max 200}}
			{item "zb30_mag" "ammo" 40 {max 200}}
			{item "dt29_mag" "ammo" 1 {max 200}}
			{item "dt29_mag" "ap" "ammo" 1 {max 60}{value 2}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mg_mauser" "belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 1000, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 100 {max 100}{value 2}}
			{item "9x19c" "ammo" 40 {max 200}}
			{item "bredasafat_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "no the safat and type 92 keep the same total ammo as the laffetes have but their magazine size was to go to 250" (job mgcap2): Italian cap raised to the German MG belt cap (mg_mauser belt max 250, owner "Adjust mg ammo resupplies to 250 max"); was max 200





			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet47_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "5cm_grenade_brixia" "fg" "ammo" 4 {max 8}{value 2}}
			{item "bullet20_ita" "zenite" "ammo" 10 {max 1720}{value 2}}
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_fin" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_fin" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet20_hun" "zenite" "ap" "ammo" 10 {max 1354}{value 2}}
			{item "bullet20_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 200}{value 2}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 3}}
			{item "k98_grenade" "fg" 1 {max 6}{value 2}}
			{item "k98_grenade" "ap" 1 {max 1}{value 2}}
			{item "dp27_mag" "ammo" 94 {max 235}}
			{item "svt40_mag" "ammo" 20 {max 20}}
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "bullet20x105b_hun" "ap" "ammo" 2 {max 40}{value 5}}
			{item "bullet20x105b_hun" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 70}{value 2}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 3}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 401}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 101}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "dshk_belt" "ammo" 30 {max 100}{value 20}}
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "mg_mauser" "drum" "ammo" 100 {max 250}}	; German issue, home price
		}
		{radius 			10}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				300}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)



; box_ammo_axm_inf: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_axm_inf")
(define "box_ammo_axm_inf"
	{extender "supply_zone"
		{resupply
			{item "7x53" "ammo" 20 {max 200}}
			{item "9x25" "ammo" 25 {max 200}}
			{item "10x20" "ammo" 20 {max 200}}
			{item "9x17" "ammo" 20 {max 200}}
			{item "7x57" "ammo" 20 {max 200}}
			{item "7x51" "ammo" 20 {max 200}}
			;{item "7,5x55" "ammo" 20 {max 200}}	; 2026-12-30: off, no round and no weapon has this name (game.log: No Stuff found)
			{item "9x19" "ammo" 40 {max 200}}
			;{item "9x19b" "ammo" 20 {max 200}}	; 2026-12-30: off, no round and no weapon has this name (game.log: No Stuff found)
			{item "6x52" "ammo" 20 {max 200}}
			{item "8x56" "ammo" 20 {max 200}}
			{item "8x50" "ammo" 20 {max 200}}
			{item "8x59" "ammo" 20 {max 200}}
			{item "8x59" "ap" "ammo" 20 {max 100}{value 2}}
			{item "13x96" "ammo" 20 {max 200}}


			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: PzB 39, was the shared ptr
			{item "ptr_boys" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: Finnish Boys, was the shared ptr
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "suomi_drum" "ammo" 71 {max 213}}	; 2026-12-30 owner's split rule: 9x19 drum of the Suomi, home price
			{item "ppsh_mag" "ammo" 71 {max 213}{value 10}}	; 2026-12-30 owner's split rule: captured PPSh, 10 x the home price; was 1 while the Suomi shared the drum
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count

			{item "mp40_mag" "ammo" 32 {max 200}}
			{item "solothurn31m_mag" "ammo" 30 {max 200}}
			{item "zb_vz26_mag" "ammo" 20 {max 200}}
			{item "breda_mag" "ammo" 20 {max 200}}
			{item "LSM26_mag" "ammo" 20 {max 200}}
			{item "zb30_mag" "ammo" 40 {max 200}}
			{item "gabauer_belt" "ammo" 100 {max 200}}
			{item "bredam38_belt" "ammo" 100 {max 200}}
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 2}}
			{item "ravelli_belt" "ammo" 100 {max 200}}





			{item "mab_38a_mag" "ammo" 40 {max 200}}

			{item "dt29_mag" "ammo" 1 {max 200}}
			{item "dt29_mag" "ap" "ammo" 1 {max 60}{value 2}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mg_mauser" "belt" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "9x19c" "ammo" 40 {max 200}}
			{item "bredasafat_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "no the safat and type 92 keep the same total ammo as the laffetes have but their magazine size was to go to 250" (job mgcap2): Italian cap raised to the German MG belt cap (mg_mauser belt max 250, owner "Adjust mg ammo resupplies to 250 max"); was max 200






			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet47_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "5cm_grenade_brixia" "fg" "ammo" 4 {max 8}{value 2}}
			{item "bullet20_ita" "zenite" "ammo" 10 {max 1720}{value 2}}
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_fin" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_fin" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet20_hun" "zenite" "ap" "ammo" 10 {max 1354}{value 2}}
			{item "bullet20_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 200}{value 2}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 3}}
			{item "k98_grenade" "fg" 1 {max 6}{value 2}}
			{item "k98_grenade" "ap" 1 {max 1}{value 2}}
			{item "dp27_mag" "ammo" 47 {max 141}}
			{item "svt40_mag" "ammo" 20 {max 20}}
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "bullet20x105b_hun" "ap" "ammo" 2 {max 40}{value 5}}
			{item "bullet20x105b_hun" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 70}{value 2}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 3}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 401}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 101}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "dshk_belt" "ammo" 30 {max 100}{value 20}}
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "mg_mauser" "drum" "ammo" 50 {max 250}}	; German issue, home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates" - new list: the Axis minors' small crate placed a US crate; rows of box_ammo_axm_inf, 30 points like the other small crates
(define "box_ammo_small_axm"
	{extender "supply_zone"
		{resupply
			{item "7x53" "ammo" 20 {max 200}}
			{item "9x25" "ammo" 25 {max 200}}
			{item "10x20" "ammo" 20 {max 200}}
			{item "9x17" "ammo" 20 {max 200}}
			{item "7x57" "ammo" 20 {max 200}}
			{item "7x51" "ammo" 20 {max 200}}
			;{item "7,5x55" "ammo" 20 {max 200}}	; 2026-12-30: off, no round and no weapon has this name (game.log: No Stuff found)
			{item "9x19" "ammo" 40 {max 200}}
			;{item "9x19b" "ammo" 20 {max 200}}	; 2026-12-30: off, no round and no weapon has this name (game.log: No Stuff found)
			{item "6x52" "ammo" 20 {max 200}}
			{item "8x56" "ammo" 20 {max 200}}
			{item "8x50" "ammo" 20 {max 200}}
			{item "8x59" "ammo" 20 {max 200}}
			{item "8x59" "ap" "ammo" 20 {max 100}{value 2}}
			{item "13x96" "ammo" 20 {max 200}}


			{item "rifle" "ammo" 20 {max 60}}
			{item "pistol" "ammo" 96 {max 192}}
			{item "stg" "ammo" 90 {max 180}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr_pzb" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: PzB 39, was the shared ptr
			{item "ptr_boys" "ammo" 5 {max 20}}	; 2026-12-30 owner's split rule: Finnish Boys, was the shared ptr
			{item "panzershreck" "ammo" 1 {max 6}}
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mauser_fg" "ammo" 20 {max 20}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count
			{item "suomi_drum" "ammo" 71 {max 213}}	; 2026-12-30 owner's split rule: 9x19 drum of the Suomi, home price
			{item "ppsh_mag" "ammo" 71 {max 213}{value 10}}	; 2026-12-30 owner's split rule: captured PPSh, 10 x the home price; was 1 while the Suomi shared the drum
			{item "mauser_clip" "mauser" "ammo" 20 {max 60}}
			{item "sniper_clip" "mosin_fg" "ammo" 20 {max 120}}	; 2026-11-30 owner: "50.1 a" - new line: the special round has its own words now, served up to the kit count

			{item "mp40_mag" "ammo" 32 {max 200}}
			{item "solothurn31m_mag" "ammo" 30 {max 200}}
			{item "zb_vz26_mag" "ammo" 20 {max 200}}
			{item "breda_mag" "ammo" 20 {max 200}}
			{item "LSM26_mag" "ammo" 20 {max 200}}
			{item "zb30_mag" "ammo" 40 {max 200}}
			{item "gabauer_belt" "ammo" 100 {max 200}}
			{item "bredam38_belt" "ammo" 100 {max 200}}
			{item "bredam38_belt" "ap" "ammo" 48 {max 48}{value 2}}
			{item "ravelli_belt" "ammo" 100 {max 200}}

			{item "mab_38a_mag" "ammo" 40 {max 200}}

			{item "dt29_mag" "ammo" 1 {max 200}}
			{item "dt29_mag" "ap" "ammo" 1 {max 60}{value 2}}

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "walther_mag" "ammo" 32 {max 32}}
			{item "mg_mauser" "belt" "ammo" 50 {max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mg_mauser" "belt" "ap" "ammo" 50 {max 100}{value 2}}
			{item "9x19c" "ammo" 40 {max 200}}
			{item "bredasafat_belt" "ammo" 100 {max 250}}	; 2026-12-05 owner: "no the safat and type 92 keep the same total ammo as the laffetes have but their magazine size was to go to 250" (job mgcap2): Italian cap raised to the German MG belt cap (mg_mauser belt max 250, owner "Adjust mg ammo resupplies to 250 max"); was max 200

			; 2026-12-28 owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates"
			{item "bullet47_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet47_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "5cm_grenade_brixia" "fg" "ammo" 4 {max 8}{value 2}}
			{item "bullet20_ita" "zenite" "ammo" 10 {max 1720}{value 2}}
			{item "bullet20_ita" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_fin" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_fin" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet20_hun" "zenite" "ap" "ammo" 10 {max 1354}{value 2}}
			{item "bullet20_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet40_hun" "zenite" "ammo" 10 {max 200}{value 2}}
			{item "bullet40_hun" "zenite" "fg" "ammo" 10 {max 100}{value 2}}
			{item "bullet37_ita" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37_ita" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40_hun" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet40_hun" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet45" "rus" "aphebc" "ammo" 3 {max 10}{value 3}}
			{item "bullet45" "rus" "fg" "ammo" 3 {max 10}{value 3}}
			{item "bullet37" "ger" "apcbc" "ammo" 3 {max 44}{value 3}}
			{item "bullet37" "ger" "fg" "ammo" 3 {max 44}{value 3}}
			{item "k98_grenade" "fg" 1 {max 6}{value 2}}
			{item "k98_grenade" "ap" 1 {max 1}{value 2}}
			{item "dp27_mag" "ammo" 47 {max 141}}
			{item "svt40_mag" "ammo" 20 {max 20}}
			{item "mosin_clip" "ammo" 20 {max 40}}
			{item "bullet20x105b_hun" "ap" "ammo" 2 {max 40}{value 5}}
			{item "bullet20x105b_hun" "fg" "ammo" 2 {max 40}{value 5}}
			{item "bullet20" "ger" "zenite" "ap" "ammo" 10 {max 100}{value 2}}
			{item "bullet20" "ger" "zenite" "fg" "ammo" 10 {max 70}{value 2}}
			{item "bullet37" "ger" "ap" "ammo" 3 {max 11}{value 3}}
			; 2026-12-28 owner, the same; foreign weapons in cards of this army, imported ammunition costs 10x as in the artillery lists
			{item "rus_mg_belt" "ammo" 100 {max 250}{value 10}}
			{item "rus_mg_belt" "ap" "ammo" 100 {max 100}{value 20}}
			{item "bullet25_fra" "ap" "ammo" 3 {max 401}{value 20}}
			{item "bullet25_fra" "fg" "ammo" 3 {max 101}{value 20}}
			{item "reibel_belt" "ammo" 100 {max 250}{value 10}}
			{item "reibel_belt" "ap" "ammo" 100 {max 100}{value 10}}
			{item "dshk_belt" "ammo" 30 {max 100}{value 20}}
			{item "dshk_belt" "ap" "ammo" 30 {max 250}{value 20}}
			{item "bullet47" "jap" "aphe" "ammo" 3 {max 5}{value 30}}
			{item "bullet47" "jap" "fg" "ammo" 3 {max 5}{value 30}}

			; 2026-12-30 owner: "some weapons recently added still can't reload in 44-45 mode"
			{item "mg_mauser" "drum" "ammo" 50 {max 250}}	; German issue, home price
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				30}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)



; box_ammo_axm_special: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("box_ammo_axm_special")
(define "box_ammo_axm_special"
	{extender "supply_zone"
		{resupply
			; Foreign vehicle reserves. Imported ammunition costs 10x. Axis Minor German issue uses domestic prices.
			{item "bullet37" "ger" "apcr" "ammo" 1 {max 1}{value 2}}
			{item "bullet50" "gerl" "apcr" "ammo" 1 {max 1}{value 3}}
			{item "bullet75" "gerp" "apcr" "ammo" 1 {max 1}{value 6}}
			{item "bullet105" "ger" "heat" "ammo" 1 {max 3}{value 8}}
			{item "bullet37" "ger" "heat" "ammo" 1 {max 5}{value 2}}
			{item "bullet50" "gerl" "heat" "ammo" 1 {max 5}{value 3}}
			{item "bullet75" "ger" "heatb" "ammo" 1 {max 5}{value 5}}
			{item "bullet75" "ger" "heatc" "ammo" 1 {max 5}{value 5}}
			{item "bullet75" "gerp" "heatb" "ammo" 1 {max 5}{value 6}}
			{item "bullet75" "gers" "heata" "ammo" 1 {max 8}{value 4}}
			{item "bullet75" "gers" "heatb" "ammo" 1 {max 8}{value 4}}
			{item "bullet75" "gers" "heatc" "ammo" 1 {max 8}{value 4}}
			{item "bullet76" "rus" "heat" "ammo" 1 {max 5}{value 60}}


			{item "bullet105_hun" "heat" "ammo" 1 {max 10}{value 5}}
			{item "bullet40_hun" "zenite" "heat" "ammo" 1 {max 10}{value 5}}
			{item "bullet75" "gerlg" "heat" "ammo" 1 {max 10}{value 4}}
			{item "bullet88" "ger" "apcr" "ammo" 1 {max 10}{value 6}}
			{item "bullet88" "ger" "heat" "ammo" 1 {max 10}{value 6}}

			{item "bullet88" "gerl" "apcr" "ammo" 1 {max 10}{value 7}}
			{item "bullet88" "gerl" "heat" "ammo" 1 {max 10}{value 7}}
			{item "bullet75" "gerl" "apcr" "ammo" 1 {max 10}{value 6}}
			{item "bullet75" "ger" "apcr" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, was in truck_ammo_axm_art, box_ammo_axm_art; numbers as the same round in box_ammo_ger_special
			{item "bullet85" "rus" "apcr" "ammo" 1 {max 10}{value 7}}	; 2026-12-05 owner: "Yes move them except smoke. All smoke goes to normal ammo but is half price" - special round, was in box_ammo_axm_art; numbers as the same round in box_ammo_rus_special

			; 2026-11-30 owner: "45.1 a but make captured or lend lease stuff 10x as expensive and comment it"
			; added lines for ammo with no line on this side; captured or lend-lease ammo at 10 x the home value
			{item "bullet47_ita" "cu" "ammo" 1 {max 10}{value 5}}
			{item "bullet75_ita" "cu" "ammo" 1 {max 10}{value 5}}
			{item "bullet114_fin" "heat" "ammo" 1 {max 10}{value 5}}
;			{item "bullet40_hun" "apcr" "ammo" 1 {max 10}{value 5}}	; 2026-12-05 owner: "Fix the Axis minor guns": was this row; no Hungarian 40 mm APCR in Gates of Hell or the sources found [G][W]
			{item "bullet75_hun" "apcr" "ammo" 1 {max 10}{value 5}}
			{item "bullet76" "rus" "apcr" "ammo" 1 {max 2}{value 60}}	; captured: value 10 x 6; 2026-11-30 owner: "49.2 cap to load" - max was 10



		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	5}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}

	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

; ---- vanilla macros restored (callers: crate8_art.def, crate8_inf.def, vanilla defs) ----
; para_ammo: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("para_ammo")
(define "para_ammo"
	{extender "supply_zone"
		{resupply
			{item "rifle" "ammo" 25 {max 100}}
			{item "pistol" "ammo" 100 {max 400}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 600, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 10}}
			{item "ptr_boys" "ammo" 5 {max 10}}	; 2026-12-30 owner's split rule: was the shared ptr
			{item "ptr_pzb" "ammo" 5 {max 10}}	; 2026-12-30 owner's split rule: was the shared ptr
			{item "bazooka" "ammo" 1 {max 3}}
			{item "panzershreck" "ammo" 1 {max 3}}
			{item "m18recoilless" "ammo" 1 {max 3}}
			{item "piatrocket" "ammo" 1	{max 3}}
			{item "type_4" "ammo" 1	{max 3}}
			{item "rifle_grenade" "ammo" 2 {max 5}}
			{item "rifle_grenade_at" "ammo" 2 {max 5}}
			{item "shotgun" "ammo" 3 {max 20}}
			{item "mortar" "fg" "ammo" 3 {max 30}{value 2}}
			{item "hmgun" "ammo" 30 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
		}
		{radius 			6}		;resupply radius in meter
		{resupplyPeriod 	3}		;resupply period in seconds
		{regenerationPeriod 0}		;regeneration period in seconds, +1 supply every x seconds (0 = no regeneration)
		{limit 				75}		;max number of resupplies (0 = unlimited)
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

; truck_ammo: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. none in the mod (called from vanilla files)
(define "truck_ammo"
	{extender "supply_zone"
		{resupply
			{item "rifle" "ammo" 25 {max 150}}
			{item "pistol" "ammo" 100 {max 600}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 800, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 25}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: was the shared ptr
			{item "ptr_pzb" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: was the shared ptr
			{item "bazooka" "ammo" 1 {max 5}}
			{item "panzershreck" "ammo" 1 {max 5}}
			{item "m18recoilless" "ammo" 1 {max 5}}
			{item "piatrocket" "ammo" 1 {max 5}}
			{item "type_4" "ammo" 1 {max 5}}
			{item "rifle_grenade" "ammo" 2 {max 10}}
			{item "rifle_grenade_at" "ammo" 2 {max 10}}
			{item "shotgun" "ammo" 5 {max 30}}
			{item "mortar" "fg" "ammo" 5 {max 30}{value 2}}
			{item "hmgun" "ammo" 50 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
		}
		{radius 			10}
		{resupplyPeriod 	3}
		{regenerationPeriod 30}
		{limit 				150}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)

; truck_ammo_art: {extender "supply_zone" {resupply} {radius} {resupplyPeriod} {regenerationPeriod} ..} {DecalView {Sprite} {Layer} {Visible}}
;   e.g. ("truck_ammo_art")
(define "truck_ammo_art"
	{extender "supply_zone"
		{resupply
			{item "rifle" "ammo" 25 {max 150}}
			{item "pistol" "ammo" 100 {max 600}}
			{item "mgun" "ammo" 100	{max 250}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 800, capped at 250 (machine gun resupply)
			{item "bandage"	1 {max 3}}
			{item "ptr" "ammo" 5 {max 25}}
			{item "ptr_boys" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: was the shared ptr
			{item "ptr_pzb" "ammo" 5 {max 25}}	; 2026-12-30 owner's split rule: was the shared ptr
			{item "bazooka" "ammo" 1 {max 5}}
			{item "panzershreck" "ammo" 1 {max 5}}
			{item "m18recoilless" "ammo" 1 {max 5}}
			{item "piatrocket" "ammo" 1 {max 5}}
			{item "type_4" "ammo" 1 {max 5}}
			{item "rifle_grenade" "ammo" 2 {max 10}}
			{item "rifle_grenade_at" "ammo" 2 {max 10}}
			{item "shotgun" "ammo" 5 {max 30}}
			{item "mortar" "fg" "ammo" 5 {max 30}{value 2}}
			{item "hmgun" "ammo" 50 {max 250}{value 2}}	; 2026-12-05 owner: "Adjust mg ammo resupplies to 250 max" - max was 300, capped at 250 (machine gun resupply)
			{item "mortar150" "fg" "ammo" 2 {max 15}{value 3}}	; 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 2
			;
			{item "bullet20" "zenite" "ammo" 10 {max 100}{value 2}}
			{item "bullet25" "zenite" "ammo" 10 {max 100}{value 2}}
			{item "bullet37" "zenite" "ammo" 10 {max 100}{value 2}}
			{item "bullet40" "zenite" "ammo" 10 {max 100}{value 2}}
			{item "bullet28" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet28" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet37" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet37" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet40" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet40" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet45" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet45" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet47" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet47" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet50" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet50" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet57" "ap" "ammo" 3 {max 30}{value 2}}
			{item "bullet57" "fg" "ammo" 3 {max 25}{value 2}}
			{item "bullet75" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet75" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet76" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet76" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet77" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet77" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet85" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet85" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet88" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet88" "fg" "ammo" 1 {max 15}{value 1}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1 of 2 for 2
			{item "bullet88" "fg" "ammo" 1 {max 15}{value 1}}
			{item "bullet88" "fg" "ammo" 1 {max 15}{value 1}}
			{item "bullet88" "fg" "ammo" 1 {max 15}{value 1}}
			{item "bullet88" "fg" "ammo" 1 {max 15}{value 1}}
			{item "bullet88" "fg" "ammo" 1 {max 15}{value 1}}
			{item "bullet89" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet89" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet90" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet90" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet93" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet93" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet95" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet95" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet100" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet100" "fg" "ammo" 2 {max 15}{value 2}}
			{item "bullet105" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet120" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet122" "ap" "ammo" 2 {max 20}{value 2}}
			{item "bullet128" "ap" "ammo" 2 {max 15}{value 2}}
			;
			{item "bullet105" "fg" "ammo" 1 {max 10}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet105" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet120" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet122" "fg" "ammo" 1 {max 10}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet122" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet128" "fg" "ammo" 1 {max 10}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet128" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet150" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet152" "fg" "ammo" 1 {max 10}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 2 rows, was 1
			{item "bullet152" "fg" "ammo" 1 {max 10}{value 5}}
			{item "bullet155" "fg" "ammo" 1 {max 10}{value 5}}
			;
			{item "bullet203" "ammo" 1 {max 5}{value 5}}
			{item "bullet290" "ammo" 1 {max 5}{value 5}}
			;
			{item "calliope" "ammo" 5 {max 60}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 12 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "calliope" "ammo" 5 {max 60}{value 8}}
			{item "lm_ammo" "ammo" 5 {max 32}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 7 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			{item "lm_ammo" "ammo" 5 {max 32}{value 8}}
			{item "lm_ammo" "ammo" 5 {max 32}{value 8}}
			{item "lm_ammo" "ammo" 5 {max 32}{value 8}}
			{item "lm_ammo" "ammo" 5 {max 32}{value 8}}
			{item "lm_ammo" "ammo" 5 {max 32}{value 8}}
			{item "lm_ammo" "ammo" 5 {max 32}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 10 rows, was 1 of max 24; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "bm8" "ammo" 5 {max 48}{value 8}}
			{item "katusha" "ammo" 3 {max 16}{value 8}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 6 rows, was 1; before: 2026-12-23 owner: "Increase the cost of their ammo by 50 percent rounded up" - was value 5
			{item "katusha" "ammo" 3 {max 16}{value 8}}
			{item "katusha" "ammo" 3 {max 16}{value 8}}
			{item "katusha" "ammo" 3 {max 16}{value 8}}
			{item "katusha" "ammo" 3 {max 16}{value 8}}
			{item "katusha" "ammo" 3 {max 16}{value 8}}
			{item "panzerwerfer42" "ammo" 2 {max 10}{value 5}}
			{item "nebel41" "ammo" 2 {max 12}{value 5}}	; 2026-12-31 owner: "the entire barrage amount per resupply tick": 5 rows, was 1
			{item "nebel41" "ammo" 2 {max 12}{value 5}}
			{item "nebel41" "ammo" 2 {max 12}{value 5}}
			{item "nebel41" "ammo" 2 {max 12}{value 5}}
			{item "nebel41" "ammo" 2 {max 12}{value 5}}
			{item "nebel42" "ammo" 2 {max 12}{value 5}}
			{item "swg41" "ammo" 2 {max 12}{value 5}}
			{item "20cm_rocket" "ammo" 2 {max 10}{value 5}}
			{item "tulip" "ammo" 2 {max 10}{value 5}}
			;
			{item "30cm_rocket" "ammo" 1 {max 5}{value 10}}
			{item "sturmtiger" "ammo" 1 {max 5}{value 10}}
		}
		{radius 			10}
		{resupplyPeriod 	3}
		{regenerationPeriod 30}
		{limit 				250}
	}
	{DecalView supply_zone
		{Sprite "supply_zone.ebm"
			{Visibility 0.3}
		}
		{Layer grounddynamic}
		{Visible 0}
	}
)
