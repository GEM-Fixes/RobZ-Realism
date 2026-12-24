; =====================================================================================================================
; robz_karl.inc - the Karl-Geraet 040 (entity karlthor): hard to kill, easy to disable
; =====================================================================================================================
; Owner 2026-12-05: "Karl is a massive vehicle that should be hard to kill, but easy to disable. Suggest how to change
;   that." Answer: "Batch" (job karlrule, wave23). Notes: notes/robz-karl.md. Not run in the game: every line is [T].
; Included in entity.set right after cannon.inc, so this block is a level above every tank block that reaches the
;   Karl ({"tank"}, {"medium tank"}, the two {"karlthor tank"} sound blocks). Handlers without overload run after
;   the lower levels; handlers with overload replace them and pass on with {inherited} where they say so.
; One block, named by the entity: no other unit is touched.
;
; ---- What reaches the Karl (step 0, 2026-12-05, read from the files) ----
;   tank wear pool      {"tank"} safety_pool.inc, one pool of 10 steps per part, class fallback rung medium sgf_50 / sgr_30
;                       (2026-12-10 build CD; was: 10 steps per half)
;   gun wear pool       props robz_gun_fixed, removed from karlthor.def by this job (point 1)
;   crash               robz_crash_medium only once robz_gun_fixed is gone (tracks from 13.33, stall from 26.67, no wreck)
;   wreck               every knock-out path ends in mp_destroy (body destroy) or in the explosion event
;
; ---- HARD TO KILL ----
;   rule                                              how it is built here
;   1 no gun wear pool, tank pool only               karlthor.def: props robz_gun_fixed commented out
;   2 end of the tank pool = quiet death              mp_destroy overload: robz_karl_quiet, then the stock death script
;     2026-12-05 owner: "it should still run the death script like everything so kills are attributed":
;     every knock-out runs the stock mp_destroy (body break, kill credit, body destroy) in its quiet form. Was: a
;     scripted hulk (abandoned, player -1, body kept) that the game did not count as lost.
;   3 wreck only from own ammunition or a big hit     wreck causes below; explosion overload holds every other explosion
;   4 no armour raised, fuel never burns              no armour line; fuel_leak, fuel_fire, fuel_fire_2, robz_fire_engine held
;
;   wreck causes (robz_karl_wreck_cause, tag rk_pass for one call)
;   cause                                              test
;   big hit (this file)                                tag robz_karl_wreck
;   detonation already under way                       able exploded
;   ammunition fire (safety_fire.inc)                  tags af_roll, fr_ammo, af_burn
;   cook-off load roll (general_scripts_defines.inc)   tags instant_explosion, ammo_overload, ammo_normal_load
;   ammunition cooked                                  flag ammo_cooked (existing name)
;   scuttle by the crew (vehicle.inc leave_unit)       tag abandoned without robz_karl_hulk (explosion only)
;
;   big hit (robz_karl_big) [E]
;   source                                             test                                          where
;   direct hit, shell of 150 mm and up                 bullet_hit, stuff shell_maximum               hull volumes
;   direct hit, aircraft bomb                          bullet_hit, stuff bomb                         hull volumes
;   aircraft bomb burst                                blast_hit, stuff bomb, min_energy 10           hull volumes
;   hull volumes = every volume but trackleft and trackright. shell_maximum = 149 mm and up, big rockets, Goliath,
;   the 600 mm Karl rounds. bomb = air_bomb ammo and the off-map bombs; the 132 mm Katusha rocket carries it too.
;
; ---- EASY TO DISABLE ----
;   rule                                              how it is built here
;   5 tracks: HE near miss 75 mm and up, any pierce   pierce on a track volume breaks it; blast on a track volume, rows below
;   6 engine (15 mm) stops from HMG fire             not changed: tank_medium.inc gives an HMG engine pierce 0.30 [V read]
;   7 wear rungs                                     robz_karl_rungs after every hit: step 2 track, 4 loading gear, 6 engine
;   8 crew in the open                                tag op_top on spawn (safety_open.inc E4) + the Karl seats in the pick
;   9 repair 3 x a tank                               karlthor.def: tracks 190 s, gun 265 s (3 x the medium tank 62.5 / 87.5)
;
;   track blast rows [E] (blast_hit on volume trackleft / trackright, stuff = any size tag of 75 mm and up)
;   energy at the track    result
;   over 3.0               the track breaks
;   over 1.0               the track breaks at chance 0.5
;   size tags taken as 75 mm and up: size_small size_medium size_big size_maximum shell_maximum shell_verybig big bomb
;   size_minimum (20-57 mm) never breaks a track by blast.
;
;   wear rungs (either pool half, highest step counts; each fires once)
;   step   result                                                  tag
;   2      one track breaks (random side, the other if it is broken)  rk_w2
;   4      loading gear: component gun breaks, the gun cannot fire    rk_w4
;   6      engine breaks, the vehicle stops                           rk_w6
;   10     the pool knock-out: crew out, then the quiet death (rule 2)
;
; ---- Tags (entity tags only, no flag name) ----
;   robz_karl_hulk     the quiet death ran (rule 2), never removed (name kept from the first build)
;   robz_karl_wreck    a big hit came (rule 3), never removed
;   rk_w2 rk_w4 rk_w6  rung results given, never removed
;   rk_pass rk_tl rk_tr rk_sz rk_sm rk_hull rk_s2 rk_s4 rk_s6   scratch of one event, removed in the same event
;   Existing tags set here: destroyed, op_top. Flags: none set here (notify_break sets notified_broken).
;
; ---- Alerts ----
;   robz_karl_explosion_held   an explosion was asked with no wreck cause: held. Sources: a stock pierce row with an
;                              explosive chance, the end of a burn, a second airborne contact. Nothing happens.
;   robz_karl_track_blast_untagged  a blast over 3.0 on a track carried none of the size tags: the
;                              size tags may not reach blast_hit, or a sourceless script blast; no track break.
;   robz_karl_fuel_held        a fuel or engine fire was asked: none starts (rule 4).
;   robz_karl_op_top_preset    the Karl already had op_top at spawn: another rule now marks it open; nothing changes.
; =====================================================================================================================

; ---- wreck cause: rk_pass when the wreck is allowed (rule 3) ----
(define "robz_karl_wreck_cause"
	{tags remove "rk_pass"}
	{if tagged "robz_karl_wreck" {tags add "rk_pass"}
		else able "exploded" {tags add "rk_pass"}
		else tagged "af_roll" {tags add "rk_pass"}
		else tagged "fr_ammo" {tags add "rk_pass"}
		else tagged "af_burn" {tags add "rk_pass"}
		else tagged "instant_explosion" {tags add "rk_pass"}
		else tagged "ammo_overload" {tags add "rk_pass"}
		else tagged "ammo_normal_load" {tags add "rk_pass"}
		else "ammo_cooked" {tags add "rk_pass"}
	}
)

; ---- the quiet death (rule 2): 2026-12-05 owner: "it should still run the death script like everything so kills are attributed" ----
;   Runs once (tag robz_karl_hulk), then the caller runs the stock mp_destroy (general_scripts_defines.inc): body
;   break, stat_break, body destroy. No explosion, blast, shell hole or turret toss: those are only in the explosion
;   path. Kill credit: notify_break here = stat_notify break once (flag notified_broken; stat_break and
;   stat_body_break test the same flag, so a later death or wreck never counts again) [V files]. The killer is the
;   engine damage source of the moment: the round or blast whose handler made this call; from a delay (fire,
;   burn, pool ko at 7 s) none is set and the stats take the last enemy hitter of the Karl (eSceneStats.cpp
;   OnKill / TakeInflictor, OnHit) [V engine read, T in game]. Was (first build): a hulk kept alive, abandoned,
;   flag broken, player -1 at 10 s.
(define "robz_karl_quiet"
	{if not tagged "robz_karl_hulk"
		{tags add "robz_karl_hulk destroyed"}
		; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "body" "<c(FF8C00)>Knocked Out<c(FFFFFF)>"}
		("robz_end_ko")
		{reset_manual_control}
		{drop_orders}
		{able select 0}
		{able repaired 0}
		{call "notify_break"}
		{components "trackleft" destroy}
		{components "trackright" destroy}
		{components "engine" destroy}
		{components "gun" destroy}
		{weapon_work "gun" 0}
		{call "engine fullstop"}
		{crew_emit}
		{delay 2 {crew_emit}}
	}
)

; ---- big hit (rule 3): the wreck, crew out first, then the stock death script ----
;   2026-12-05 owner: "it should still run the death script like everything so kills are attributed": notify_break
;   runs at once, inside the hit handler, so the shooter of the big hit gets the kill (skipped by its flag when the
;   quiet death already ran). At 5 s mp_destroy (rule 2 overload: quiet death, then the stock body destroy; a no-op
;   on a Karl already dead). No explosion here: robz_karl_wreck only lets a later explosion request pass.
;   Was: on a hulk mp_destroy at once; on a live Karl destroyed, notify_break, crew out, mp_destroy at 5 s.
(define "robz_karl_big"
	{if tagged "robz_karl_wreck"
		else
		{tags add "robz_karl_wreck"}
		{damage_report "body" "<c(FF1F00)>Wrecked By A Heavy Hit<c(FFFFFF)>"}
		{call "notify_break"}
		{if not tagged "robz_karl_hulk"
			{reset_manual_control}
			{able select 0}
			{able repaired 0}
			{crew_emit}
			{delay 2 {crew_emit}}
			{delay 4 {crew_emit}}
			{delay 5 {call "mp_destroy"}}
		}
	}
)

; ---- hull volume of this hit: rk_hull for every volume but the tracks ----
(define "robz_karl_hull"
	{tags remove "rk_hull"}
	{if volume "trackleft"
		else volume "trackright"
		else {tags add "rk_hull"}
	}
)

; ---- track side of this hit: rk_tl or rk_tr ----
(define "robz_karl_track_side"
	{tags remove "rk_tl rk_tr"}
	{if volume "trackleft" {tags add "rk_tl"}
		else volume "trackright" {tags add "rk_tr"}
	}
)

; ---- breaks the track of this hit (rule 5) ----
(define "robz_karl_track_break"
	{if tagged "rk_tl"
		{if work "trackleft"
			{components "trackleft" break}
			{damage_report "trackleft" "component/track_broken"}
		}
		else tagged "rk_tr"
		{if work "trackright"
			{components "trackright" break}
			{damage_report "trackright" "component/track_broken"}
		}
	}
)

; ---- HE of 75 mm and up: rk_sz (rule 5) ----
(define "robz_karl_size_he"
	{tags remove "rk_sz rk_sm"}
	{if stuff "size_minimum" {tags add "rk_sm"}
		else stuff "size_small" {tags add "rk_sz"}
		else stuff "size_medium" {tags add "rk_sz"}
		else stuff "size_big" {tags add "rk_sz"}
		else stuff "size_maximum" {tags add "rk_sz"}
		else stuff "shell_maximum" {tags add "rk_sz"}
		else stuff "shell_verybig" {tags add "rk_sz"}
		else stuff "big" {tags add "rk_sz"}
		else stuff "bomb" {tags add "rk_sz"}
	}
)

; ---- a blast over 3.0 on a track with no size tag at all: alert (rule 5) ----
(define "robz_karl_untagged"
	{if tagged "rk_sm"
		else min_energy 3
		{con "ROBZ-ALERT robz_karl_track_blast_untagged: a blast over 3.0 on a Karl track carried no size tag, no track break, in robz_karl.inc blast_hit"}
	}
)

; ---- wear rungs (rule 7): highest step of the body or turret pool -> rk_s2 / rk_s4 / rk_s6 ----
; 2026-12-10 owner: "Every component should have its own wear pool" (heavy HE plan point 5, build CD): the body and turret pools of safety_pool.inc.
;   Was: the front half pf_ and the rear half pr_ (the side pool ps_ was never read here).
(define "robz_karl_steps"
	{tags remove "rk_s2 rk_s4 rk_s6"}
	{if tagged "wp_body_10" {tags add "rk_s6"}
		else tagged "wp_body_9" {tags add "rk_s6"}
		else tagged "wp_body_8" {tags add "rk_s6"}
		else tagged "wp_body_7" {tags add "rk_s6"}
		else tagged "wp_body_6" {tags add "rk_s6"}
		else tagged "wp_body_5" {tags add "rk_s4"}
		else tagged "wp_body_4" {tags add "rk_s4"}
		else tagged "wp_body_3" {tags add "rk_s2"}
		else tagged "wp_body_2" {tags add "rk_s2"}
	}
	{if tagged "wp_turret_10" {tags add "rk_s6"}
		else tagged "wp_turret_9" {tags add "rk_s6"}
		else tagged "wp_turret_8" {tags add "rk_s6"}
		else tagged "wp_turret_7" {tags add "rk_s6"}
		else tagged "wp_turret_6" {tags add "rk_s6"}
		else tagged "wp_turret_5" {tags add "rk_s4"}
		else tagged "wp_turret_4" {tags add "rk_s4"}
		else tagged "wp_turret_3" {tags add "rk_s2"}
		else tagged "wp_turret_2" {tags add "rk_s2"}
	}
	{if tagged "rk_s6" {tags add "rk_s4"}}
	{if tagged "rk_s4" {tags add "rk_s2"}}
)

(define "robz_karl_rungs"
	{if tagged "robz_karl_hulk"
		else tagged "robz_karl_wreck"
		else
		("robz_karl_steps")
		{if tagged "rk_s2"
			{if not tagged "rk_w2"
				{tags add "rk_w2"}
				{if rand 0.5
					{if work "trackleft" {components "trackleft" break}{damage_report "trackleft" "component/track_broken"}
						else work "trackright" {components "trackright" break}{damage_report "trackright" "component/track_broken"}
					}
					else
					{if work "trackright" {components "trackright" break}{damage_report "trackright" "component/track_broken"}
						else work "trackleft" {components "trackleft" break}{damage_report "trackleft" "component/track_broken"}
					}
				}
			}
		}
		{if tagged "rk_s4"
			{if not tagged "rk_w4"
				{tags add "rk_w4"}
				{if work "gun" {components "gun" break}}
				{damage_report "gun" "<c(FF8C00)>Loading Gear Damaged: Gun Cannot Fire<c(FFFFFF)>"}
			}
		}
		{if tagged "rk_s6"
			{if not tagged "rk_w6"
				{tags add "rk_w6"}
				{if work "engine" {components "engine" break}}
				{call "engine fullstop"}
				{damage_report "engine" "<c(FF8C00)>Engine Damaged<c(FFFFFF)>"}
			}
		}
		{tags remove "rk_s2 rk_s4 rk_s6"}
	}
)

{"karlthor tank"
	; rule 8: open crew (safety_open.inc state E4)
	;   2026-12-24: tag robz_karl_spawned is new: loading a saved game runs spawn again and the Karl met its own op_top, one false alarm per load
	{on spawn
		{if not tagged "robz_karl_spawned"
			{if tagged "op_top"
				{con "ROBZ-ALERT robz_karl_op_top_preset: the Karl already had op_top at spawn, another rule marks it open, nothing changes, in robz_karl.inc spawn"}
			}
		}
		{tags add "op_top robz_karl_spawned"}
	}
	; rule 8: the man hit in an open-top burst is one of the five Karl seats (the stock pick names charger,
	;   commander and gunner2, which the Karl does not have). Other states: the stock pick.
	{on "robz_open_pick" overload
		{if tagged "op_e4"
			{if rand 0.2 ("robz_open_wound" place(gunner))
				else rand 0.25 ("robz_open_wound" place(gunner1))
				else rand 0.3333 ("robz_open_wound" place(charger1))
				else rand 0.5 ("robz_open_wound" place(charger2))
				else ("robz_open_wound" place(driver))
			}
			{tags remove "ow_k ow_s ow_l"}
			else
			("robz_open_pick_body")
		}
	}
	; rule 2: every knock-out runs the stock death script in its quiet form, once.
	;   2026-12-05 owner: "it should still run the death script like everything so kills are attributed". Was: no wreck cause -> the hulk define, no stock death.
	{on "mp_destroy" overload
		{if tagged "robz_karl_hulk"	; the quiet death already ran: nothing (stock guard body_destroyed comes 2 s later)
			else
			("robz_karl_quiet")
			{inherited}
		}
	}
	; rule 3 and 4: an explosion only for a wreck cause or the crew scuttle
	{on "explosion" overload
		("robz_karl_wreck_cause")
		{if tagged "rk_pass"
			{tags remove "rk_pass"}
			{inherited}
			else tagged "robz_karl_hulk"
			{con "ROBZ-ALERT robz_karl_explosion_held: an explosion was asked of the dead Karl with no wreck cause, held, in robz_karl.inc explosion"}
			else tagged "abandoned"
			{inherited}
			else
			{con "ROBZ-ALERT robz_karl_explosion_held: an explosion was asked of the Karl with no wreck cause, held, in robz_karl.inc explosion"}
		}
	}
	; rule 3: a blast that wears the body plate through no longer wrecks it (stock: mp_destroy); the open crew
	;   still takes the blast, 0.5 per seat as the stock row. Every other break passes on.
	{on break_armor overload
		{if name "blast"
			{if volume "body"
				{if rand 0.5 {kill_crew "gunner"}}
				{if rand 0.5 {kill_crew "gunner1"}}
				{if rand 0.5 {kill_crew "charger1"}}
				{if rand 0.5 {kill_crew "charger2"}}
				{if rand 0.5 {kill_crew "driver"}}
				else
				{inherited}
			}
			else
			{inherited}
		}
	}
	{on break_armor_again overload
		{if name "blast"
			{if volume "body"
				else
				{inherited}
			}
			else
			{inherited}
		}
	}
	; rule 4: fuel never starts a fire
	{on "fuel_leak" overload
		{con "ROBZ-ALERT robz_karl_fuel_held: a fuel leak was asked of the Karl, none starts, in robz_karl.inc fuel_leak"}
	}
	{on "fuel_fire" overload
		{con "ROBZ-ALERT robz_karl_fuel_held: a fuel fire was asked of the Karl, none starts, in robz_karl.inc fuel_fire"}
	}
	{on "fuel_fire_2" overload
		{con "ROBZ-ALERT robz_karl_fuel_held: a second-stage fuel fire was asked of the Karl, none starts, in robz_karl.inc fuel_fire_2"}
	}
	{on "robz_fire_engine" overload
		{con "ROBZ-ALERT robz_karl_fuel_held: an engine fire was asked of the Karl, none starts, in robz_karl.inc robz_fire_engine"}
	}
	; rule 5: any pierce of a track breaks it
	{on pierce
		{if tagged "robz_karl_hulk"
			else
			("robz_karl_track_side")
			("robz_karl_track_break")
			{tags remove "rk_tl rk_tr"}
		}
	}
	; rule 3 (big direct hit) and rule 7 (rungs, after the pool of {"tank"} has counted this hit)
	{on bullet_hit
		{if tagged "robz_karl_wreck"
			else
			("robz_karl_hull")
			{if tagged "rk_hull"
				{if stuff "shell_maximum" ("robz_karl_big")
					; 2026-12-05 owner: "rockets should be counted in their correct filler groups" (job gunrocket): big hit by filler group only (rockets now carry their filler group); was: else stuff "bomb" ("robz_karl_big")
				}
			}
			{tags remove "rk_hull"}
			("robz_karl_rungs")
		}
	}
	; rule 3 (bomb burst), rule 5 (track near miss), rule 7 (rungs)
	{on blast_hit
		{if tagged "robz_karl_wreck"
			else
			("robz_karl_hull")
			{if tagged "rk_hull"
				; 2026-12-05 owner: "rockets should be counted in their correct filler groups" (job gunrocket): the burst line keys on the filler group shell_maximum (rockets now carry their filler group); was: stuff "bomb"
				{if stuff "shell_maximum" {if min_energy 10 ("robz_karl_big")}}
			}
			{tags remove "rk_hull"}
			{if tagged "robz_karl_hulk"
				else tagged "robz_karl_wreck"
				else
				("robz_karl_track_side")
				{if tagged "rk_tl" ("robz_karl_size_he")
					else tagged "rk_tr" ("robz_karl_size_he")
				}
				{if tagged "rk_sz"
					{if min_energy 3 ("robz_karl_track_break")
						else min_energy 1 {if rand 0.5 ("robz_karl_track_break")}
					}
					else tagged "rk_tl" ("robz_karl_untagged")
					else tagged "rk_tr" ("robz_karl_untagged")
				}
				{tags remove "rk_tl rk_tr rk_sz rk_sm"}
			}
			("robz_karl_rungs")
		}
	}
}
