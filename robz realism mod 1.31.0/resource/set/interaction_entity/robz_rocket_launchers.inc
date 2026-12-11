; =====================================================================================================================
; robz_rocket_launchers.inc - rocket launchers: easy to break, loaded rockets cook off on a heavy hit (defines, blocks)
; =====================================================================================================================
; 2026-12-05 owner: "Rocket tube thicknesses should be adjusted and be easy to break. If hit by high energy very close
;   its ammo should cook off if loaded" (job gunrocket, part 2). New file, was: none.
; Included by entity.set after robz_gun_bighit_hits.inc (a level above the tank, car and gun blocks; no overload, so
;   every lower level still runs first). Notes: notes/robz-rocket-launchers.md. Values [E]; not run in the game [T].
;
; ---- who ----------------------------------------------------------------------------------------------------------
;   block "robz_rl"     launcher defs with {props "robz_rl"}: tube volumes tagged gun, component "gun", weapon places
;                       gun gun2 gun3
;   block "m4calliope"  T34 Calliope: tube volumes guns1-5 (tag guns), component "guns", weapon place gun2. The tank
;                       itself keeps its normal rules; the rack is the launcher. The Tulip carries the same props but no
;                       guns volume and no robz_rl_on tag, so nothing here acts on it.
;   Def tags: robz_rl_on (this file acts), robz_rlt_<s> (reload time of the weapon in s), robz_rln_<n> (rockets in a
;   full load, cook-off events, at most 24), robz_rlck (cook-off armed: the rocket has an item blast row in
;   robz_cookoff_gen.inc robz_ck_blast_s, through the def tag robz_cki_s_<item>), robz_rl_nock (no item blast row:
;   the launcher only breaks).
;
; ---- one labelled place: lines and chances [E] -------------------------------------------------------------------
;   what                         value                     note
;   break                        any hit                   bullet_hit (bullets, fragments, shells) or blast over
;                                                          0.0002 (the ring guard of robz_gun_wear.inc) on a tube
;                                                          volume breaks the launcher: repairable, cannot fire
;   cook-off, direct hit         round class 2 and up      class ladder of robz_gun_bighit.inc: shells of 50 mm class
;                                that pierces the tube     and up, HEAT of cumulative_small and up; chance 1. Tested
;                                                          in {on pierce} of the tube volume: the round passed the
;                                                          tube wall or rail into the loaded rockets. HE (fg) rounds
;                                                          never pierce (detonationThickness 2): no direct-hit
;                                                          cook-off, their blast line below still applies
; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off"
;   (it is written out). Was: the class test ran in {on bullet_hit}, before the pen test, so any class 2 round
;   that touched a tube cooked the rockets off, pierced or not. Bullets, fragments and every other hit still only
;   break the launcher. Casing of the rocket: no own volume in the models (bm13.mdl has none), so the tube volume
;   is the only plate the round must pass [I]; no casing figure added. Chances unchanged.
; 2026-12-06 owner (N-513, launcherfix round 2): "yes" to: the penetration cutoff covers both parts. So ANY round that pierces
;   the tube of a loaded launcher cooks it off, class under 2 too (rifle, MG, fragments): the class 2 test is
;   commented out in robz_rl_hit_round (was: class 2 and up only; the lines above about class 2 and "bullets only
;   break" are kept as history). And a blast on a tube no longer cooks it off by itself: the min_energy 4 line is
;   commented out in both blocks (was: cook-off chance 1); the blast break stays. A fragment of a burst that pierces
;   the tube goes through {on pierce} like any round. Only the engine bullet code raises pierce (eBullet.cpp:890,
;   always with a bullet; a quoted {call "pierce"} is a different, custom event), so no guard is needed. Chance 1.
;   cook-off, blast              min_energy 4              blast energy on a tube volume (the line the nebelwerfer
;                                                          block of cannon.inc already uses on the body); chance 1
;                                                          2026-12-06 N-513: OFF, line commented out (see above)
;   loaded                       not tagged rl_fired       rl_fired is set by the first shot of a salvo; it is taken
;                                                          off robz_rlt_<s> + 5 s after the last shot if any explosive
;                                                          is still aboard (the crew reloads from it)
;   events                       one per loaded rocket     at most 24, 0.3 s apart (+-0.15); each: 0.5 motor flare
;                                                          (fire), else 0.6 warhead blast (the own blast row of the rocket,
;                                                          robz_ck_blast_s, unchanged), else burn: the kind r odds of
;                                                          robz_cookoff.inc
;   after the cook-off           launcher destroyed        the rockets burst in the rails; Calliope: rack torn off
;                                                          (the old tear_guns)
;   No new blast figure: each warhead event is the own blast of the rocket. No explosion from contact (only bullet_hit,
;   pierce and blast act). An empty launcher (rl_fired) never cooks off. Nothing here throws a turret or starts a fuel
;   fire. (2026-12-06 launcherfix: pierce added to the list, was: only bullet_hit and blast act.)
;
; ---- runtime tags --------------------------------------------------------------------------------------------------
;   rl_fired    fired since the last reload (counted empty)        rl_cooked   the load has cooked off (once)
;   rl_hi       one test: the round is over the direct-hit line    rl_s1..rl_s24  cook-off event slots still to run
;               (rl_hi not used since 2026-12-06 N-513: the class test is commented out)
;
; ---- alerts --------------------------------------------------------------------------------------------------------
; ALERT robz_rl_no_component: a launcher tube was hit but the launcher component is missing (neither working, broken
;   nor destroyed); the launcher cannot break. Add {component "gun"} to the def.
; ALERT robz_rl_clock_missing: a launcher fired but its def has no robz_rlt_ row here; it stays counted empty.
; ALERT robz_rl_count_missing: a launcher cooked off but its def has no robz_rln_ row here; no rocket events.
; ALERT robz_rl_cook_unarmed: a loaded launcher took a cook-off hit but its def has neither robz_rlck nor robz_rl_nock;
;   it only breaks. Land Mattress and Type 4 20 cm carry robz_rl_nock (no item blast row, they only break, silent).
; ALERT robz_rl_pierce_fg (2026-12-06 launcherfix): an fg (HE) round gave a pierce event on a tube volume. The engine
;   stops fg rounds on any plate of 2 mm and up and gives them no pierce (eBullet.cpp detonationThickness test), so
;   this should never show; the cook-off test then runs for it as for any round. Costs one stuff test per pierce.
; =====================================================================================================================

; ---- break -------------------------------------------------------------------------------------------------------
(define "robz_rl_break_gun"
	{if work "gun"
		{components "gun" break}
		{damage_report "gun" "component/gun_broken"}
		{weapon_work "gun" 0}
		{weapon_work "gun2" 0}
		{weapon_work "gun3" 0}
		else broken "gun"
		else destroyed "gun"
		else
		{con "ROBZ-ALERT robz_rl_no_component: a launcher tube was hit but the def has no component gun, in robz_rocket_launchers.inc robz_rl_break_gun"}
	}
)
(define "robz_rl_break_guns"
	{if work "guns"
		{components "guns" break}
		{damage_report "guns" "component/gun_broken"}
		{weapon_work "gun2" 0}
		else broken "guns"
		else destroyed "guns"
		else
		{con "ROBZ-ALERT robz_rl_no_component: a Calliope rack tube was hit but the def has no component guns, in robz_rocket_launchers.inc robz_rl_break_guns"}
	}
)

; ---- loaded state: first shot counts the launcher empty, the reload clock gives it back ---------------------------
(define "robz_rl_fired"
	{if tagged "robz_rl_on"
		{tags add "rl_fired"}
		{if tagged "robz_rlt_400" {delay 405 ("robz_rl_reloaded")}
			else tagged "robz_rlt_330" {delay 335 ("robz_rl_reloaded")}
			else tagged "robz_rlt_300" {delay 305 ("robz_rl_reloaded")}
			else tagged "robz_rlt_290" {delay 295 ("robz_rl_reloaded")}
			else tagged "robz_rlt_250" {delay 255 ("robz_rl_reloaded")}
			else tagged "robz_rlt_240" {delay 245 ("robz_rl_reloaded")}
			else tagged "robz_rlt_210" {delay 215 ("robz_rl_reloaded")}
			else tagged "robz_rlt_190" {delay 195 ("robz_rl_reloaded")}
			else tagged "robz_rlt_180" {delay 185 ("robz_rl_reloaded")}
			else tagged "robz_rlt_75" {delay 80 ("robz_rl_reloaded")}
			else tagged "robz_rlt_45" {delay 50 ("robz_rl_reloaded")}
			else tagged "robz_rlt_20" {delay 25 ("robz_rl_reloaded")}
			else
			{con "ROBZ-ALERT robz_rl_clock_missing: a launcher fired but its def has no robz_rlt_ row, it stays counted empty, in robz_rocket_launchers.inc robz_rl_fired"}
		}
	}
)
(define "robz_rl_reloaded"
	{if tagged "rl_cooked"
		else explosive_amount 0
		{tags remove "rl_fired"}
	}
)

; ---- cook-off ------------------------------------------------------------------------------------------------------
(define "robz_rl_event"
	{if rand 0.5
		{spawn "fire_cooking_explosion" "basis"}
		{fire radius 2 time 5 heating 0.3}
		else rand 0.6
		{spawn "ex_grenade_big" "basis"}
		("robz_ck_blast_s")
		else
		{spawn "fire_cooking_explosion" "basis"}
		{fire radius 1 time 10 heating 0.3}
	}
)
(define "robz_rl_count"
	{if tagged "robz_rln_24" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10 rl_s11 rl_s12 rl_s13 rl_s14 rl_s15 rl_s16 rl_s17 rl_s18 rl_s19 rl_s20 rl_s21 rl_s22 rl_s23 rl_s24"}
		else tagged "robz_rln_16" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10 rl_s11 rl_s12 rl_s13 rl_s14 rl_s15 rl_s16"}
		else tagged "robz_rln_12" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10 rl_s11 rl_s12"}
		else tagged "robz_rln_10" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10"}
		else tagged "robz_rln_6" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6"}
		else tagged "robz_rln_2" {tags add "rl_s1 rl_s2"}
		else tagged "robz_rln_1" {tags add "rl_s1"}
		else
		{con "ROBZ-ALERT robz_rl_count_missing: a launcher cooked off but its def has no robz_rln_ row, no rocket events, in robz_rocket_launchers.inc robz_rl_count"}
	}
)
(define "robz_rl_slots"
	{if tagged "rl_s1" {tags remove "rl_s1"} {delay 0.3 0.15 ("robz_rl_event")}}
	{if tagged "rl_s2" {tags remove "rl_s2"} {delay 0.6 0.15 ("robz_rl_event")}}
	{if tagged "rl_s3" {tags remove "rl_s3"} {delay 0.9 0.15 ("robz_rl_event")}}
	{if tagged "rl_s4" {tags remove "rl_s4"} {delay 1.2 0.15 ("robz_rl_event")}}
	{if tagged "rl_s5" {tags remove "rl_s5"} {delay 1.5 0.15 ("robz_rl_event")}}
	{if tagged "rl_s6" {tags remove "rl_s6"} {delay 1.8 0.15 ("robz_rl_event")}}
	{if tagged "rl_s7" {tags remove "rl_s7"} {delay 2.1 0.15 ("robz_rl_event")}}
	{if tagged "rl_s8" {tags remove "rl_s8"} {delay 2.4 0.15 ("robz_rl_event")}}
	{if tagged "rl_s9" {tags remove "rl_s9"} {delay 2.7 0.15 ("robz_rl_event")}}
	{if tagged "rl_s10" {tags remove "rl_s10"} {delay 3.0 0.15 ("robz_rl_event")}}
	{if tagged "rl_s11" {tags remove "rl_s11"} {delay 3.3 0.15 ("robz_rl_event")}}
	{if tagged "rl_s12" {tags remove "rl_s12"} {delay 3.6 0.15 ("robz_rl_event")}}
	{if tagged "rl_s13" {tags remove "rl_s13"} {delay 3.9 0.15 ("robz_rl_event")}}
	{if tagged "rl_s14" {tags remove "rl_s14"} {delay 4.2 0.15 ("robz_rl_event")}}
	{if tagged "rl_s15" {tags remove "rl_s15"} {delay 4.5 0.15 ("robz_rl_event")}}
	{if tagged "rl_s16" {tags remove "rl_s16"} {delay 4.8 0.15 ("robz_rl_event")}}
	{if tagged "rl_s17" {tags remove "rl_s17"} {delay 5.1 0.15 ("robz_rl_event")}}
	{if tagged "rl_s18" {tags remove "rl_s18"} {delay 5.4 0.15 ("robz_rl_event")}}
	{if tagged "rl_s19" {tags remove "rl_s19"} {delay 5.7 0.15 ("robz_rl_event")}}
	{if tagged "rl_s20" {tags remove "rl_s20"} {delay 6.0 0.15 ("robz_rl_event")}}
	{if tagged "rl_s21" {tags remove "rl_s21"} {delay 6.3 0.15 ("robz_rl_event")}}
	{if tagged "rl_s22" {tags remove "rl_s22"} {delay 6.6 0.15 ("robz_rl_event")}}
	{if tagged "rl_s23" {tags remove "rl_s23"} {delay 6.9 0.15 ("robz_rl_event")}}
	{if tagged "rl_s24" {tags remove "rl_s24"} {delay 7.2 0.15 ("robz_rl_event")}}
)
; robz_rl_cook_try: a cook-off hit; only a loaded, armed launcher that has not cooked off yet goes
(define "robz_rl_cook_try"
	{if tagged "rl_cooked"
		else tagged "rl_fired"
		else tagged "robz_rlck"
		{tags add "rl_cooked rl_fired"}
		; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G4): rl_ckw marks the cook-off for 8 s (robz_rl_wreck at 7.5 s); the black-gun watch of cannon.inc stays
		;   quiet only inside it. Was: the watch read rl_cooked, which is never removed
		{tags add "rl_ckw"}
		{delay 8 {tags remove "rl_ckw"}}
		("robz_rl_count")
		("robz_rl_slots")
		{delay 7.5 {call "robz_rl_wreck"}}
		else tagged "robz_rl_nock"
		else
		{con "ROBZ-ALERT robz_rl_cook_unarmed: a loaded launcher took a cook-off hit but has neither robz_rlck nor robz_rl_nock, it only breaks, in robz_rocket_launchers.inc robz_rl_cook_try"}
	}
)

; ---- hits on a tube volume ----------------------------------------------------------------------------------------
; robz_rl_hit_round: the round that pierced a tube (called from {on pierce}); class 2 and up tries the cook-off
;   2026-12-06 launcherfix (owner N-511, see the header): was called from {on bullet_hit}, the round of any direct hit
(define "robz_rl_hit_round"
	{if stuff "fg"
		{con "ROBZ-ALERT robz_rl_pierce_fg: an fg (HE) round pierced a launcher tube, read as never possible, the cook-off test runs for it, in robz_rocket_launchers.inc robz_rl_hit_round"}
	}
	; 2026-12-06 owner (N-513, launcherfix round 2): "yes": any round that pierces the tube runs the cook-off, also class under 2.
	;   Was: the class 2 test below (robz_rgb_ge2), now commented out, not deleted.
	;{tags remove "rl_hi"}
	;("robz_rgb_ge2" t(rl_hi))
	;{if tagged "rl_hi"
	;	{tags remove "rl_hi"}
		("robz_rl_cook_try")
	;}
)

{"robz_rl"
	{on bullet_hit
		{if tagged "robz_rl_on"
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": flag 2, a hit on any tube volume of the part gun (gun1 ..,
			;   any capitals) runs the tube row, not only a volume named gun (bullet_hit). Was: {if volume "gun"
			{if component "gun"
				("robz_rl_break_gun")
				;("robz_rl_hit_round")	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off": the cook-off test moved to {on pierce} below. Was: active here
			}
		}
	}
	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off"
	;   (it is written out): a loaded launcher cooks off only when the round pierces the tube volume into the rockets.
	;   New handler, was: none (the test ran in bullet_hit).
	{on pierce
		{if tagged "robz_rl_on"
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": flag 2, a hit on any tube volume of the part gun (gun1 ..,
			;   any capitals) runs the tube row, not only a volume named gun (pierce). Was: {if volume "gun"
			; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 5, M1): a plain bullet (stuff bullet) starts the cook-off only through a volume named gun, as before
			;   review 3 (44m_buzoganyveto: its 2 mm rocket_a00 / rocket_a01 and gun2 volumes were new reach for one rifle
			;   bullet); other rounds keep the part test. nebelwerfer42 (volume gun) is unchanged.
			;   Was: {if component "gun" ("robz_rl_hit_round")} for every round
			{if stuff "bullet"
				{if volume "gun" ("robz_rl_hit_round")}
				else component "gun"
				("robz_rl_hit_round")
			}
		}
	}
	{on blast
		{if tagged "robz_rl_on"
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": flag 2, a hit on any tube volume of the part gun (gun1 ..,
			;   any capitals) runs the tube row, not only a volume named gun (blast). Was: {if volume "gun"
			{if component "gun"
				{if min_energy 0.0002 ("robz_rl_break_gun")}
				;{if min_energy 4 ("robz_rl_cook_try")}	; 2026-12-06 owner (N-513, launcherfix round 2): "yes": a burst on a tube no longer cooks it off by itself, only a piercing fragment does (on pierce). Was: active, chance 1
			}
		}
	}
	{on fire "gun"
		("robz_rl_fired")
	}
	{on fire "gun2"
		("robz_rl_fired")
	}
	{on fire "gun3"
		("robz_rl_fired")
	}
	{on repair
		{if component "gun"
			{if work "gun"
				{weapon_work "gun" 1}
				{weapon_work "gun2" 1}
				{weapon_work "gun3" 1}
			}
		}
	}
	{on "robz_rl_wreck"
		{if work "gun" {components "gun" destroy}
			else broken "gun" {components "gun" destroy}
		}
		{weapon_work "gun" 0}
		{weapon_work "gun2" 0}
		{weapon_work "gun3" 0}
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): a towed launcher (prop cannon: nebelwerfer42, 44m_buzoganyveto) whose gun is now black goes to
		;   robz_cf_out (rule D) by the cannon.inc event robz_cf_black; vehicle launchers have no such event: unchanged. Was: black gun, unit alive
		{call "robz_cf_black"}
	}
}

{"m4calliope"
	{on bullet_hit
		{if tagged "robz_rl_on"
			{if volume "guns"
				("robz_rl_break_guns")
				;("robz_rl_hit_round")	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off": the cook-off test moved to {on pierce} below. Was: active here
			}
		}
	}
	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off"
	;   (it is written out): the rack cooks off only when the round pierces a tube volume into the rockets.
	;   New handler, was: none (the test ran in bullet_hit).
	{on pierce
		{if tagged "robz_rl_on"
			{if volume "guns"
				("robz_rl_hit_round")
			}
		}
	}
	{on blast
		{if tagged "robz_rl_on"
			{if volume "guns"
				{if min_energy 0.0002 ("robz_rl_break_guns")}
				;{if min_energy 4 ("robz_rl_cook_try")}	; 2026-12-06 owner (N-513, launcherfix round 2): "yes": a burst on a tube no longer cooks it off by itself, only a piercing fragment does (on pierce). Was: active, chance 1
			}
		}
	}
	{on fire "gun2"
		("robz_rl_fired")
	}
	{on repair
		{if component "guns"
			{if not "roof_broken"
				{if work "guns" {weapon_work "gun2" 1}}
			}
		}
	}
	; 2026-12-05 owner: "Rocket tube thicknesses should be adjusted and be easy to break": tank.inc m4calliope now calls
	;   this on an armour break of the rack (was: tear_guns, the rack torn off for good on any armour break)
	{on "robz_rl2_armor"
		{if tagged "robz_rl_on"
			("robz_rl_break_guns")
		}
	}
	{on "robz_rl_wreck"
		{call "tear_guns"}
	}
}
