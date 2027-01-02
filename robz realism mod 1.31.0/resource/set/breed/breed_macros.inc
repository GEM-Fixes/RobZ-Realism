; breed_macros.inc: shared perk and veterancy blocks of the soldier breeds (set/breed/**/*.set, written by macrostd step breed).
;   A breed that calls one of these macros includes this file first: (include "/set/breed/breed_macros.inc").
;   Perks a macro does not hold (tankgun, stealth, telescope, ...) stay literal lines next to the calls, in the breed's order.
(include "/set/breed/breed_kit.inc")
(include "/set/breed/breed_soldier.inc")

; breed_body: the body perks health, health_regeneration, stamina, stamina_regeneration, vision, speed (in this order)
;   health - "health" perk, percent of the base with a % sign
;   regen_health - "health_regeneration" perk, percent with a % sign
;   stamina - "stamina" perk, percent with a % sign
;   regen_stamina - "stamina_regeneration" perk, percent with a % sign
;   vision - "vision" perk, vision preset name as the breed writes it (quoted "mp_soldier" or bare mp_soldier)
;   speed - "speed" perk, move speed factor (1 = normal)
;   e.g. ("breed_body" health(150%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_soldier") speed(0.9))
(define "breed_body"
	{"health" "%health"}
	{"health_regeneration" "%regen_health"}
	{"stamina" "%stamina"}
	{"stamina_regeneration" "%regen_stamina"}
	{"vision" %vision}
	{"speed" %speed}
)

; breed_drive: the crew perks tank, vehicle, cannon (in this order)
;   tank - "tank" perk, tank driving and crew skill factor
;   vehicle - "vehicle" perk, soft vehicle driving skill factor
;   cannon - "cannon" perk, gun crew skill factor
;   e.g. ("breed_drive" tank(0.75) vehicle(1) cannon(0.8))
(define "breed_drive"
	{"tank" %tank}
	{"vehicle" %vehicle}
	{"cannon" %cannon}
)

; breed_skills: the weapon skill perks pistol, smg, mgun, rifle, rocketlauncher, melee as lvl_<n> (in this order)
;   pistol - "pistol" skill level number (4 = lvl_4)
;   smg - "smg" skill level number
;   mgun - "mgun" skill level number
;   rifle - "rifle" skill level number
;   rocket - "rocketlauncher" skill level number
;   melee - "melee" skill level number
;   e.g. ("breed_skills" pistol(4) smg(4) mgun(2) rifle(3) rocket(2) melee(4))
(define "breed_skills"
	{"pistol" lvl_%pistol}
	{"smg" lvl_%smg}
	{"mgun" lvl_%mgun}
	{"rifle" lvl_%rifle}
	{"rocketlauncher" lvl_%rocket}
	{"melee" lvl_%melee}
)

; breed_vet: the soldier's veterancy: which score table, and the rank he starts at
;   table - standard (soldiers up to level 5), elite (level 6 and 7), crew (vehicle and gun crews), ss (ger_ss only, start 3 only)
;   start - rank he has when bought: 1 = no rank yet (the plain table, for every table), 2, 3, or 5 (top rank from the start)
;   tables that exist: standard 1 2 3 5, elite 1 2 5, crew 1 3, ss 3. Any other pair is an undefined macro (fatal).
;     ss 1 (vet_ss) is still defined but unused since 2026-11-28 (owner: SS get no default bonus over ger; those 7 breeds moved to standard/elite start 1)
;   numbers and rank effects: top of set/breed/mp/robz_vet.inc
;   e.g. ("breed_vet" table(standard) start(1))    ("breed_vet" table(elite) start(2))
(define "breed_vet"
	{veterancy
		(include "veterancy_generic.inc")
		("vet_start_%start" table(%table))
	}
)

; perks_sniper: the three sniper perks
;   e.g. ("perks_sniper")
(define "perks_sniper"
	{"stealth"}
	{"telescope"}
	{"aimedshot"}
)

; perks_officer: the officer's field glass (every breed that has it also has vision "mp_officer")
;   e.g. ("perks_officer")
(define "perks_officer"
	{"field_glass"}
)

; breed_icon_<icon> and breed_nation_<nation>: the lines icon and nationality of a soldier, and with them who takes part in the
;   Auto charge of AS64's close combat. breed_look calls them, so the Conquest variants in as64/ have the tags too.
;   2027-01-01: for the close combat that AS64 gets after 1.3.7. Was {icon "%icon"} and {nationality %nation} in breed_look.
;   as64_no_charge    he never has Auto charge, also when the player wants to switch it on; it counts before as64_auto_charge
;   as64_auto_charge  a soldier of an AI player has it on by himself; a player's soldier waits for the button. AS64 gives
;                     it to men with a rifle or a submachine gun only, so the machine gunner of such a squad stays back
;   AS64 before the close combat and the original game do not know the two tags and do nothing with them.
;   Who charges: troops whose trade is the assault at close range, and the Japanese. Line infantry, Guards riflemen, most engineers,
;     partisans and militia do not; a player can switch it on for them. The men with the tag in their own breed: CHARGES in tests/check_breed_melee.py.
;   Every icon and every nation that a breed gives to breed_look needs its line here: the game ends on a macro that does not
;   exist. tests/check_breed_look.py finds a missing one.
; men with another task: anti-tank men, medics, radio men, snipers, officers, tank crews, men with a bomb on the body
(define "breed_icon_at_rifle" {icon "at_rifle"} {tags "as64_no_charge"})
(define "breed_icon_bazooker" {icon "bazooker"} {tags "as64_no_charge"})
(define "breed_icon_bazooker3" {icon "bazooker3"} {tags "as64_no_charge"})
(define "breed_icon_kamikaze" {icon "kamikaze"} {tags "as64_no_charge"})
(define "breed_icon_medics" {icon "medics"} {tags "as64_no_charge"})
(define "breed_icon_officer" {icon "officer"} {tags "as64_no_charge"})
(define "breed_icon_oficer" {icon "oficer"} {tags "as64_no_charge"})
(define "breed_icon_radioman" {icon "radioman"} {tags "as64_no_charge"})
(define "breed_icon_sniper" {icon "sniper"} {tags "as64_no_charge"})
(define "breed_icon_sniper2" {icon "sniper2"} {tags "as64_no_charge"})
(define "breed_icon_tankman" {icon "tankman"} {tags "as64_no_charge"})
(define "breed_icon_tankman2" {icon "tankman2"} {tags "as64_no_charge"})
(define "breed_icon_tankmans" {icon "tankmans"} {tags "as64_no_charge"})
; assault troops: paratroopers, rangers, SAS, Panzergrenadiers and naval landing troops (stormtrooper), Soviet shock troops and scouts (smg3)
(define "breed_icon_stormtrooper" {icon "stormtrooper"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper2" {icon "stormtrooper2"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper3" {icon "stormtrooper3"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper4" {icon "stormtrooper4"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper4b" {icon "stormtrooper4b"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper4c" {icon "stormtrooper4c"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper5" {icon "stormtrooper5"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper5b" {icon "stormtrooper5b"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper6" {icon "stormtrooper6"} {tags "as64_auto_charge"})
(define "breed_icon_stormtrooper6b" {icon "stormtrooper6b"} {tags "as64_auto_charge"})
(define "breed_icon_smg3" {icon "smg3"} {tags "as64_auto_charge"})
; parachute, mountain and landing troops: commandos, Fallschirmjaeger, Gebirgsjaeger, US airborne, raiders, Folgore, Soviet and
;   Japanese marines, the Devils Brigade
(define "breed_icon_elite" {icon "elite"} {tags "as64_auto_charge"})
(define "breed_icon_elite2" {icon "elite2"} {tags "as64_auto_charge"})
(define "breed_icon_elite3" {icon "elite3"} {tags "as64_auto_charge"})
(define "breed_icon_elite_para" {icon "elite_para"} {tags "as64_auto_charge"})
(define "breed_icon_devil_brigade" {icon "devil_brigade"} {tags "as64_auto_charge"})
(define "breed_icon_devil_brigade2" {icon "devil_brigade2"} {tags "as64_auto_charge"})
(define "breed_icon_devil_brigade3" {icon "devil_brigade3"} {tags "as64_auto_charge"})
(define "breed_icon_elite4" {icon "elite4"} ("breed_elite4_%nation"))
(define "breed_icon_elite5" {icon "elite5"} ("breed_elite4_%nation"))
(define "breed_icon_elite6" {icon "elite6"} ("breed_elite4_%nation"))
; the icons elite4, elite5 and elite6 stand for the US Marines, but also for Guards riflemen and Anzacs, who are line infantry:
;   breed_elite4_<nation> says who charges; "-" takes a tag away, here one that he does not have. A nation that gets one of the
;   three icons needs its line here. The Japanese get the tag from their nation.
(define "breed_elite4_usa" {tags "as64_auto_charge"})
(define "breed_elite4_anzac" {tags "-as64_auto_charge"})
(define "breed_elite4_eng" {tags "-as64_auto_charge"})
(define "breed_elite4_fin" {tags "-as64_auto_charge"})
(define "breed_elite4_ger" {tags "-as64_auto_charge"})
(define "breed_elite4_ger2" {tags "-as64_auto_charge"})
(define "breed_elite4_jap" {tags "-as64_auto_charge"})
(define "breed_elite4_rus" {tags "-as64_auto_charge"})
; everybody else. German and Italian assault pioneers and assault grenadiers have icons of this group: the tag stands in their breeds
(define "breed_icon_ap_miner" {icon "ap_miner"})
(define "breed_icon_at_miner" {icon "at_miner"})
(define "breed_icon_elite-mg" {icon "elite-mg"})
(define "breed_icon_elite-rifle" {icon "elite-rifle"})
(define "breed_icon_elite-smg" {icon "elite-smg"})
(define "breed_icon_flamer" {icon "flamer"})
(define "breed_icon_flamer3" {icon "flamer3"})
(define "breed_icon_flamers" {icon "flamers"})
(define "breed_icon_home_guard" {icon "home_guard"})
(define "breed_icon_home_guard2" {icon "home_guard2"})
(define "breed_icon_mg" {icon "mg"})
(define "breed_icon_mg2" {icon "mg2"})
(define "breed_icon_mg2_eng" {icon "mg2_eng"})
(define "breed_icon_rifleman" {icon "rifleman"})
(define "breed_icon_rifleman3_eng" {icon "rifleman3_eng"})
(define "breed_icon_riflemans2" {icon "riflemans2"})
(define "breed_icon_sapper" {icon "sapper"})
(define "breed_icon_sapper2" {icon "sapper2"})
(define "breed_icon_sapper3" {icon "sapper3"})
(define "breed_icon_scout" {icon "scout"})
(define "breed_icon_shotgun" {icon "shotgun"})
(define "breed_icon_smg" {icon "smg"})
(define "breed_icon_smgs2" {icon "smgs2"})
(define "breed_icon_squadleader" {icon "squadleader"})
(define "breed_icon_squadleader2" {icon "squadleader2"})
; nations: the Japanese riflemen charge by themselves
(define "breed_nation_anzac" {nationality anzac})
(define "breed_nation_bul" {nationality bul})
(define "breed_nation_eng" {nationality eng})
(define "breed_nation_fin" {nationality fin})
(define "breed_nation_ger" {nationality ger})
(define "breed_nation_ger2" {nationality ger2})
(define "breed_nation_hun" {nationality hun})
(define "breed_nation_ita" {nationality ita})
(define "breed_nation_jap" {nationality jap} {tags "as64_auto_charge"})
(define "breed_nation_rom" {nationality rom})
(define "breed_nation_rus" {nationality rus})
(define "breed_nation_usa" {nationality usa})

; breed_look: how the soldier looks and what the buy menu shows
;   skin - model skin (entity/humanskin)
;   portrait - face picture
;   icon - class icon over his head and in the squad list; one of the breed_icon_ macros above
;   priority - icon_priority: with several classes in one squad the highest number gives the squad its icon
;   nation - nationality (voice, names); one of the breed_nation_ macros above
;   e.g. ("breed_look" skin(ger-para-rfl) portrait(ger_elite1) icon(elite) priority(4) nation(ger))
(define "breed_look"
	{skin "%skin"}
	{portrait "%portrait"}
	("breed_icon_%icon" nation(%nation))
	{icon_priority %priority}
	("breed_nation_%nation")
)

; breed_armor: he wears a helmet only
;   head - helmet item
;   e.g. ("breed_armor" head(helmet_ger_m40))
(define "breed_armor"
	{armors
		{head "%head"}
	}
)

; breed_armor_vest: helmet plus something on the body (vest, ammo pouches)
;   vest - body item
;   head - helmet item
;   e.g. ("breed_armor_vest" vest(ammo_ger3) head(waffen_helmet_camo))
(define "breed_armor_vest"
	{armors
		{body "%vest"}
		{head "%head"}
	}
)
