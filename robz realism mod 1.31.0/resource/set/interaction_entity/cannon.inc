; handle_ik: {on} x9
;   e.g. ("handle_ik")
(define "handle_ik"
	{on ik begin "basis"
		{if "wheel_teared"
			{impulse up 0.3}
		}
		{if tagged "standl_tear"
			{impulse up 0.3}
		}
		{if tagged "standr_tear"
			{impulse up 0.3}
		}
	}
	{on ik begin "wheel"}
	{on ik end "basis"
		{if "wheel_teared"
			{impulse up 0.3}
		}
		{if tagged "standl_tear"
			{impulse up 0.3}
		}
		{if tagged "standr_tear"
			{impulse up 0.3}
		}
	}
	{on ik begin "turret"
		{play_sound "rotate_turret" 1}
	}
	{on ik end "turret"
		{stop_sound "rotate_turret"}
	}
	{on ik begin "gun_rot"}
	{on ik end "gun_rot"}
	{on ik begin "turret_rotator"}
	{on ik end "turret_rotator"}
)

; damage_cannon_process_pierce: by Svoyak (makes {if {if}})
;   staff - text in {if}
;   pierce_turret__gun_brake - {if}, [?]
;   pierce_turret__crew_die - {if}, [?]
;   pierce_turret__crew_contusion - {if}, [?]
;   e.g. ("damage_cannon_process_pierce" staff(ptr) pierce_turret__crew_die(0) pierce_turret__gun_brake(0) pierce_turret__crew_contusion(0))
(define "damage_cannon_process_pierce"
	{if stuff "%staff"
		{if volume "standl"
			;do nothing
			else volume "standr"
			;do nothing
			else volume "wheell"
			;do nothing
			else volume "wheelr"
			;do nothing
			; 2026-12-03 (owner: "102.2 yes", fix the plain faults): numbered gun wheels as wheel, trail legs and outriggers as stand: no crew harm,
			;   no smoke. Was: they fell to the else below (smoke, crew kill rolls).
			else volume "wheell1"	;do nothing
			else volume "wheell2"	;do nothing
			else volume "wheell3"	;do nothing
			else volume "wheell4"	;do nothing
			else volume "wheelr1"	;do nothing
			else volume "wheelr2"	;do nothing
			else volume "wheelr3"	;do nothing
			else volume "wheelr4"	;do nothing
			else volume "standl1"	;do nothing
			else volume "standl2"	;do nothing
			else volume "standr1"	;do nothing
			else volume "standr2"	;do nothing
			else volume "stand_back"	;do nothing
			else volume "stand_front"	;do nothing
			; 2026-12-05 cannonvol (owner: "Also check that all cannons have proper volume placement so that they die
			;   consistently"): 89 guns name their wheels wheelleft and wheelright (tag wheel). An AP shot through them fell to
			;   the else below (smoke, crew kill rolls, gun break) while wheell and wheelr guns got nothing. Was: no wheel line.
			else volume "wheel"	;do nothing
			; 2026-12-05 cannonvol fix 3 (owner: "Also check that all cannons have proper volume placement so that they
			;   die consistently"; owner 102.2 legs and wheels no crew harm): trail legs of oerlikon and vickers,
			;   outriggers of 20mm_breda_1935, support legs of nebelwerfer41, mortar legs of sgrw_34 and ml_3_inch_mk_ii,
			;   cart wheels of pm_38 and sgrw_42. Was: they fell to the else below (smoke, crew kill rolls, gun break).
			else volume "standl1_1"	;do nothing
			else volume "standl2_1"	;do nothing
			else volume "standr1_1"	;do nothing
			else volume "standr2_1"	;do nothing
			else volume "standl1_a"	;do nothing
			else volume "standl2_a"	;do nothing
			else volume "standr1_a"	;do nothing
			else volume "standr2_a"	;do nothing
			else volume "support01"	;do nothing
			else volume "support02"	;do nothing
			else volume "support03"	;do nothing
			else volume "sup1"	;do nothing
			else volume "sup2"	;do nothing
			else volume "noga_l"	;do nothing
			else volume "noga_r"	;do nothing
			else volume "wheelleft"	;do nothing
			else volume "wheelright"	;do nothing
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": flag 2, the barrel row matches the part gun, so barrels named gun1, gun_rot1,
			;   barrel or Gun_rot (flak38, 120mm_l50, flakvierling, dshk_stank, maxson, k18) take it; volumes of other names
			;   in the part gun (a cradle box) are the gun as well. Was: else volume "gun"
			else component "gun"
			; 2026-12-05 owner: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause a chance for the gun to be destroyed permanetly" (job gunrocket): the destroy roll now needs the unit tag robz_gun_bighit (robz_gun_bighit.inc, same chance);
			;   was: the destroy roll of the row value x 0.5 on every pierce of the towed barrel, tagged or not
			; 2026-12-11 owner: "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer" (rule A): a shell through the part gun is rolled once by robz_cf_gun_hit
			;   (end of this file, calibre tiers); only the AT rifle row (staff ptr) keeps the old barrel rows below.
			;   Was: the rows below for shell ap too (big-hit roll x 0.5, else break, broken again 0.5).
			{if stuff "ptr"
			; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G2): owner "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer" (rule A): an AT rifle round is no hard hit on a gun of
			;   class g1 and up (rgs_s1 to rgs_s5, or no class tag): the gun goes red at most, never black, never robz_cf_black.
			;   Class g0 (rgs_s0: MG mounts, mortars, light launchers) keeps the rows below.
			;   Was: the rows below for every gun unit (PTRD wrecked pak40, zis3, bofors, 76mm, sIG33, mk10 in 2 to 4 hits)
			{if tagged "rgs_s0"
			("robz_rgb_pre_towed" p(%pierce_turret__gun_brake))
			{if tagged "rgb_d"
				{components "gun" destroy}
				; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken towed barrel pierced again: 0.5 destroy (robz_redblack.inc).
				;   Was: else {components "gun" break}, a no-op on a broken gun.
				else broken "gun" 1
				("robz_rb" p(gun) k(0.5) r(gun_destroyed))
				else
				{components "gun" break}
			}
			else work "gun" 1
			{components "gun" break}
			}
			}	; end of the AT rifle only rows (rule A)
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): a gun set black by the rows above goes to robz_cf_out (rule D). Was: black gun, unit alive
			{call "robz_cf_black"}
			else
			{burn fx "smoke_dead_tank3" fake}
			{if rand %pierce_turret__crew_die
				{kill_crew "commander"}
				{kill_crew "driver1"}
				else rand %pierce_turret__crew_die
				{kill_crew "driver2"}
				{kill_crew "gunner"}
				else rand %pierce_turret__crew_die
				{kill_crew "commander1"}
			;{damage_report "body" "component/crew_down"}
			}

			{if rand %pierce_turret__crew_contusion
				{crew_throw_off up 2 1 dir 2 1 turn 0 180 forward 2 force}

				{if operatable
					{weapon_work "gun" 0}
					{weapon_work "gun1_2" 0}
					{tags add "contused"}
					{delay 2
						{if not tagged "gun_brake"
							{if "gun_mode"
								{weapon_work "gun1_2" 1}
								else
								{weapon_work "gun" 1}
							}
						}
						{tags remove "contused"}
					}
				}
			}
			; 2026-12-11 owner: "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer" (rules B, C): the gun break of a shell through the carriage is rolled by
			;   robz_cf_carr_hit (end of this file, by calibre); a shell through a shield does nothing to the gun. Was:
			;{if rand %pierce_turret__gun_brake
			;	{if broken "gun" 1 ("robz_rb" p(gun) k(0.5) r(gun_destroyed)) else {components "gun" break}}
			;}
		}
	}
)

{"cannon"
	;
	;	(define "tow_delay"
	;		{on spawn
	;			{if taggged "tow2"
	;				{delay 10{tags remove "tow2"}{chassis_work 1}
	;				}
	;			}
	;		}
	;	)
	;	(define "tow_delay"
	;		{delay 10{tags remove "tow2"}{chassis_work 1}}
	;		{tags remove "tow2"}
	;	)
	;
	; tear_bone: {spawn "spheredust_small"} {component} {tear "piece_large_steel"} {impulse}
	;   bone - text in {tear}
	;   e.g. ("tear_bone" bone(turret))
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally":
	;   tear_bone is replaced by robz_tear_bone (robz_tear.inc, checks the bone first and alerts robz_tear_no_bone);
	;   its last users (turret and trail leg rows below) are gone. Was (live define):
;	(define "tear_bone"
;		{spawn	"spheredust_small"}
;		{component destroy}
;		{tear "piece_large_steel" bone "%bone"
;			{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;			{impulse up 6 4 dir 7 3}
;		}
;		{impulse up 0.3}
;	)
;
	; 2026-12-04 owner: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."; then "Yes, tanks too" (job cookoff build 1 and 2):
	;   guns and mortars stay out of the slow cook-off (owner, standing: "small guns and mortars neither explode nor burn out").
	;   The vehicle handlers robz_ck_start and robz_ck_tail (robz_cookoff.inc) are refused here. Was: none (the handlers are new).
	; ALERT robz_ck_gun_called: the slow cook-off was asked on a gun (a caller reached it on the cannon block); refused.
	{on "robz_ck_start" overload
		{con "ROBZ-ALERT robz_ck_gun_called: slow cook-off asked on a gun, refused, in cannon.inc cannon robz_ck_start"}
	}
	{on "robz_ck_tail" overload
		{con "ROBZ-ALERT robz_ck_gun_called: slow cook-off tail asked on a gun, refused, in cannon.inc cannon robz_ck_tail"}
	}
	; 2026-12-04 owner: "Small guns and mortars should not explode or burn out (how would they they have no engine)" (job noexplode2):
	;   a gun, mortar, MG tripod or other unit with prop cannon that fails the explosion gate (vehicle.inc
	;   robz_nx_check, no nx_ok) is knocked out quietly instead of the vehicle burn-out: the crash wreck of
	;   robz_crash.inc (crew thrown off, no death chance; break_all, destroyed, wreck; no blast, no fire, no death
	;   smoke, no torn parts, flag crush). Guns over the gate still explode from their ammunition. Ammunition boxes
	;   always pass the gate and never reach this. Was (noexplode, same day): vehicle.inc burn-out with the 12 s fire.
	; ALERT robz_nx_gun_wreck_on_ok: the quiet wreck was asked for a gun that passed the gate (a caller skipped
	;   robz_nx_check); it is wrecked anyway. Costs one tag test per gun death.
	{on "robz_nx_burnout" overload
		{if not tagged "nx_out"
			{tags add "nx_out"}
			{if tagged "nx_ok"
				{con "ROBZ-ALERT robz_nx_gun_wreck_on_ok: quiet wreck asked for a gun that passed the explosion gate, wrecked anyway, in cannon.inc cannon robz_nx_burnout"}
			}
			{tags remove "ammo_overload"}
			{tags remove "ammo_normal_load"}
			{tags remove "instant_explosion"}
			; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q2, by cause): a quiet wreck that follows a blast (tag robz_tear_blast, set
			;   by blast_hit below for 0.5 s) marks the wreck, so cut_parts throws part1..6 at 0.5 like the blast
			;   would; after bullets, solid shot or a collision only the wreck model is swapped. Was: none.
			{if tagged "robz_tear_blast"
				{tags add "robz_tear_qblast"}
			}
			("robz_crash_wreck" args 0)
			; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "body" "<c(FF8C00)>Knocked out<c(FFFFFF)>"}
			("robz_end_ko")
			{drop_orders}
			{able select 0}
			{able repaired 0}
			{unlink_trailer}
			{call "stat_break"}
		}
	}
	; 2026-12-04 owner: "Small guns and mortars should not explode or burn out (how would they they have no engine)" (job noexplode2):
	;   guns have no engine, so the vehicle burn (vehicle.inc _burn: 12 s fire, then explosion 0.5) never runs on
	;   them. A fire bottle or flamethrower still burns the crew and scorches the gun (vehicle.inc burn_volume: a
	;   5 s fake fire on the volume). Was: _burn of vehicle.inc (only caller on guns: the burn-out above).
	; ALERT robz_nx_gun_burn_called: something asked a gun for the vehicle burn; refused. Costs nothing otherwise.
	{on "_burn" overload
		{con "ROBZ-ALERT robz_nx_gun_burn_called: the vehicle burn was asked for a gun, refused, guns do not burn, in cannon.inc cannon _burn"}
	}
	{on pierce
		("damage_cannon_process_pierce"
			staff(ptr)
			pierce_turret__crew_die(0)
			pierce_turret__gun_brake(0)
			pierce_turret__crew_contusion(0)
		)
		("damage_cannon_process_pierce"
			staff(shell ap)
			pierce_turret__crew_die(0.5)
			pierce_turret__gun_brake(0.3)
			pierce_turret__crew_contusion(1)
		)
		;{if volume "wheel"
		;	{if stuff "shell"
		;		{if not stuff "zenite"
		;			{call "tear_wheel"}
		;		}
		;	}
		;}
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): a hit never throws the upper carriage; only a very large
		;   blast (E over 9, on blast below) or the HE-load detonation (cut_parts) does. Was (AP toss rows):
;		{if volume "turret"
;			{if stuff "shell_big" {if rand 0.3 ("tear_bone" bone(turret))}
;				else stuff "shell_big_no_filler" {if rand 0.3 ("tear_bone" bone(turret))}	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
;				else stuff "shell_verybig" {if rand 0.5 ("tear_bone" bone(turret))}
;				else stuff "shell_maximum" {if rand 0.8 ("tear_bone" bone(turret))}}
;		}
;		{if volume "turret1"
;			{if stuff "shell_big" {if rand 0.3 ("tear_bone" bone(turret1))}
;				else stuff "shell_big_no_filler" {if rand 0.3 ("tear_bone" bone(turret1))}	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
;				else stuff "shell_verybig" {if rand 0.5 ("tear_bone" bone(turret1))}
;				else stuff "shell_maximum" {if rand 0.8 ("tear_bone" bone(turret1))}}
;		}
;		{if volume "turret2"
;			{if stuff "shell_big" {if rand 0.3 ("tear_bone" bone(turret2))}
;				else stuff "shell_big_no_filler" {if rand 0.3 ("tear_bone" bone(turret2))}	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
;				else stuff "shell_verybig" {if rand 0.5 ("tear_bone" bone(turret2))}
;				else stuff "shell_maximum" {if rand 0.8 ("tear_bone" bone(turret2))}}
;		}
;		{if volume "turret3"
;			{if stuff "shell_big" {if rand 0.3 ("tear_bone" bone(turret3))}
;				else stuff "shell_big_no_filler" {if rand 0.3 ("tear_bone" bone(turret3))}	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
;				else stuff "shell_verybig" {if rand 0.5 ("tear_bone" bone(turret3))}
;				else stuff "shell_maximum" {if rand 0.8 ("tear_bone" bone(turret3))}}
;		}
;		{if volume "turret4"
;			{if stuff "shell_big" {if rand 0.3 ("tear_bone" bone(turret4))}
;				else stuff "shell_big_no_filler" {if rand 0.3 ("tear_bone" bone(turret4))}	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
;				else stuff "shell_verybig" {if rand 0.5 ("tear_bone" bone(turret4))}
;				else stuff "shell_maximum" {if rand 0.8 ("tear_bone" bone(turret4))}}
;		}
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a shell of 75 mm and up through a trail leg tears it at 0.3 [E]; a shell
		;   through a wheel lets the tyre down (flat), it does not throw the wheel (robz_tear.inc). Was: the leg tore on any
		;   shell over 20 mm at 1.0 (bullet_hit below), a wheel shell went to car.inc tear_wheel (prop wheeled only).
		; ALERT robz_tear_no_bone (in robz_tear_bone), robz_stand_link_twice (kept), robz_tear_wheel_no_part (robz_tear_flat)
		("robz_tear_gun_stand_pierce" args standl standl_tear standr_tear)
		("robz_tear_gun_stand_pierce" args standl1 standl_tear standr_tear)
		("robz_tear_gun_stand_pierce" args standl2 standl_tear standr_tear)
		("robz_tear_gun_stand_pierce" args standr standr_tear standl_tear)
		("robz_tear_gun_stand_pierce" args standr1 standr_tear standl_tear)
		("robz_tear_gun_stand_pierce" args standr2 standr_tear standl_tear)
		{if volume "wheel"
			{if stuff "shell"
				{if not stuff "zenite"
					("robz_tear_flat")
				}
			}
		}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": handler removed, the trail leg rows moved to on pierce (75 mm and up,
	;   0.3) and on blast (robz_tear.inc table). Was (any shell over 20 mm tore the leg at 1.0):
;	{on bullet_hit
;		{if volume "standl"
;			{if stuff "shell"
;				{if not stuff "zenite"
;					("tear_bone" bone(standl))
;					{tags add "standl_tear"}
;					{if tagged "standr_tear"
;						{tear "piece_medium_steel" bone "link1"
;							{impulse up 0 1}
;							{delete}
;						}
;					}
;				}
;			}
;		}
;		; 2026-12-03 (owner: "102.2 yes", fix the plain faults): the numbered trail legs (standl1, standl2, standr1, standr2: vickers, oerlikon) tear like
;		;   standl and standr: a left leg sets standl_tear, a right leg standr_tear, and one torn leg on each side drops the gun. Was: no branch.
;		; ALERT robz_stand_link_twice (2026-12-03): the gun body (bone link1) is torn a second time, so the first tear did not remove it
;		;   (the model has no bone link1). Costs one tag test, only when a leg tear finds both sides torn.
;		{if volume "standl1" {if stuff "shell" {if not stuff "zenite" ("tear_bone" bone(standl1)) {tags add "standl_tear"} {if tagged "standr_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standl1, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}}
;		{if volume "standl2" {if stuff "shell" {if not stuff "zenite" ("tear_bone" bone(standl2)) {tags add "standl_tear"} {if tagged "standr_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standl2, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}}
;		{if volume "standr1" {if stuff "shell" {if not stuff "zenite" ("tear_bone" bone(standr1)) {tags add "standr_tear"} {if tagged "standl_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standr1, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}}
;		{if volume "standr2" {if stuff "shell" {if not stuff "zenite" ("tear_bone" bone(standr2)) {tags add "standr_tear"} {if tagged "standl_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standr2, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}}
;		{if volume "standr"
;			{if stuff "shell"
;				{if not stuff "zenite"
;					("tear_bone" bone(standr))
;					{tags add "standr_tear"}
;					{if tagged "standl_tear"
;						{tear "piece_medium_steel" bone "link1"
;							{impulse up 0 1}
;							{delete}
;						}
;					}
;				}
;			}
;		}
;	}
	{on break_armor
		{call "do_armor_break"}
	}
	{on break_armor_again
		; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a part already damaged whose armour is worn again can be destroyed: robz_rb_again (robz_redblack.inc).
		;   Was: do_armor_break only (blast on body or turret).
		; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G2): owner "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer" (rule A): a rifle or MG bullet (stuff bullet, every gun unit) and an AT
		;   rifle round (stuff ptr or ptr20, class g1 and up) never step the gun from red to black here; other parts roll as before.
		;   Was: ("robz_rb_again") for every round (rifle fire wrecked maxim, maxim_1910_30, ml_3_inch after 4 to 9 bullets)
		{if component "gun"
			{if stuff "bullet"
				else stuff "ptr" {if tagged "rgs_s0" ("robz_rb_again")}
				else stuff "ptr20" {if tagged "rgs_s0" ("robz_rb_again")}
				else
				("robz_rb_again")
			}
			else
			("robz_rb_again")
		}
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): robz_rb_again (shared with tanks and cars, unchanged there) can set the gun black: on a gun that
		;   goes to robz_cf_out (rule D). Was: black gun, unit alive
		{if component "gun" {call "robz_cf_black"}}
		{call "do_armor_break"}
	}
	{on "do_armor_break"
		; 2026-12-10 owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not cause them to explode or get wrecked immeidatly. Be realistic" (worker H):
		;   a near miss (rz_nm, robz_nearmiss.inc) never blows a gun up here. Was: the blast test alone for every blast.
		{if tagged "rz_nm"
			else name "blast"
			{if volume "body"
				{call "explosion"}
				else volume "turret"
				{call "explosion"}
			}
		}
	}
	{on blast_hit
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q2): marks a blast for 0.5 s, so a quiet wreck that follows it
		;   throws its wreck parts (robz_nx_burnout above). Canister ring codes (below 0.0002) never reach 0.5. Was: none.
		; ALERT robz_tear_qblast_live: the quiet-wreck blast mark is on a gun that was not wrecked (the mark leaked).
		{if tagged "robz_tear_qblast"
			{if not tagged "nx_out"
				{con "ROBZ-ALERT robz_tear_qblast_live: a gun carries the quiet-wreck blast mark but was not wrecked, in cannon.inc cannon blast_hit"}
			}
		}
		{if min_energy 0.5
			{tags add "robz_tear_blast"}
			{delay 0.5 {tags remove "robz_tear_blast"}}
		}
		{if min_energy 5
			{if not linked
				{impulse up 0.5 0.2 dir 1 0.2}
			}
			{if simulating
				{attack_save}
				{delay_ex 0.3
					{attack_load}
					{crew_throw_off up 4 1 dir 5 1 turn 0 180 forward 2 force}
				}
			}
			else min_energy 1.2
			{if not linked
				{impulse up 0.3 0.2 dir 0.7 0.2}
			}
			{if simulating
				{attack_save}
				{delay_ex 0.3
					{attack_load}
					{crew_throw_off up 4 1 dir 5 1 turn 0 180 forward 2 force}
				}
			}
			else min_energy 0.6
			{ani_play "hit"}
		}
		;{if volume "wheel"
		;	{if min_energy 2.5
		;		{call "tear_wheel"}
		;	else min_energy 1.5
		;		{component break}
		;	}
		;}

		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": rows moved to on blast below (robz_tear.inc table): upper carriage
		;   only over E 9 at 0.3 (owner Q1), trail legs 0.3 / 0.8. Was (E over 3 threw the carriage, E over 2.5 the leg, 1.0):
;		{if volume "turret"
;			{if min_energy 3 ("tear_bone" bone(turret))}
;		}
;		{if volume "turret1"
;			{if min_energy 3 ("tear_bone" bone(turret1))}
;		}
;		{if volume "turret2"
;			{if min_energy 3 ("tear_bone" bone(turret2))}
;		}
;		{if volume "turret3"
;			{if min_energy 3 ("tear_bone" bone(turret3))}
;		}
;		{if volume "turret4"
;			{if min_energy 3 ("tear_bone" bone(turret4))}
;		}
;
;		{if volume "standl"
;			{if min_energy 2.5
;				("tear_bone" bone(standl))
;				{tags add "standl_tear"}
;				{if tagged "standr_tear"
;					{tear "piece_medium_steel" bone "link1"
;						{impulse up 0 1}
;						{delete}
;					}
;				}
;			}
;		}
;		; 2026-12-03 (owner: "102.2 yes", fix the plain faults): the numbered trail legs (standl1, standl2, standr1, standr2: vickers, oerlikon) tear like
;		;   standl and standr: a left leg sets standl_tear, a right leg standr_tear, and one torn leg on each side drops the gun. Was: no branch.
;		; ALERT robz_stand_link_twice (2026-12-03): the gun body (bone link1) is torn a second time, so the first tear did not remove it
;		;   (the model has no bone link1). Costs one tag test, only when a leg tear finds both sides torn.
;		{if volume "standl1" {if min_energy 2.5 ("tear_bone" bone(standl1)) {tags add "standl_tear"} {if tagged "standr_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standl1, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}
;		{if volume "standl2" {if min_energy 2.5 ("tear_bone" bone(standl2)) {tags add "standl_tear"} {if tagged "standr_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standl2, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}
;		{if volume "standr1" {if min_energy 2.5 ("tear_bone" bone(standr1)) {tags add "standr_tear"} {if tagged "standl_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standr1, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}
;		{if volume "standr2" {if min_energy 2.5 ("tear_bone" bone(standr2)) {tags add "standr_tear"} {if tagged "standl_tear" {if tagged "stand_link_torn" {con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg standr2, the first tear did not remove it, in cannon.inc"}} {tags add "stand_link_torn"} {tear "piece_medium_steel" bone "link1" {impulse up 0 1} {delete}}}}}
;		{if volume "standr"
;			{if min_energy 2.5
;				("tear_bone" bone(standr))
;				{tags add "standr_tear"}
;				{if tagged "standl_tear"
;					{tear "piece_medium_steel" bone "link1"
;						{impulse up 0 1}
;						{delete}
;					}
;				}
;			}
;		}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": one blast tear table for every towed gun, mortar and MG stand
	;   (robz_tear.inc): a shield on its own bone, wheels, trail legs, the upper carriage only over E 9 (owner Q1).
	;   Overload: the car.inc wheel blast rows (tear over E 3, no flat) no longer run on guns with the prop wheeled;
	;   guns without that prop (13 defs) get wheel rows for the first time. Def tag robz_tear_no_wheel: wheels on a
	;   carriage bone, flat only. Was: no blast handler here; shields torn only on flak18a and flak36a.
	; ALERT robz_tear_no_bone (robz_tear_bone), robz_tear_wheel_no_part (robz_tear_flat), robz_stand_link_twice (kept)
	{on blast overload
		("robz_frag_part")	; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges" (worker G hook, first line, placed by worker H). Was: none
		{if volume "shield_front" ("robz_tear_gun_shield_blast" args shield_front)
			else volume "shield_left1" ("robz_tear_gun_shield_blast" args shield_left1)
			else volume "shield_right1" ("robz_tear_gun_shield_blast" args shield_right1)
			else volume "shield_left" ("robz_tear_gun_shield_blast" args shield_left)
			else volume "shield_right" ("robz_tear_gun_shield_blast" args shield_right)
			else volume "shield13" ("robz_tear_gun_shield_blast" args shield13)
			else volume "shield12" ("robz_tear_gun_shield_blast" args shield12)
			else volume "shield11" ("robz_tear_gun_shield_blast" args shield11)
			else volume "shield10" ("robz_tear_gun_shield_blast" args shield10)
			else volume "shield9" ("robz_tear_gun_shield_blast" args shield9)
			else volume "shield8" ("robz_tear_gun_shield_blast" args shield8)
			else volume "shield6" ("robz_tear_gun_shield_blast" args shield6)
			else volume "shield5" ("robz_tear_gun_shield_blast" args shield5)
			else volume "shield7" ("robz_tear_gun_shield_blast" args shield7)
			else volume "shield4" ("robz_tear_gun_shield_blast" args shield4)
			else volume "shield3" ("robz_tear_gun_shield_blast" args shield3)
			else volume "shield2" ("robz_tear_gun_shield_blast" args shield2)
			else volume "shield1" ("robz_tear_gun_shield_blast" args shield1)
			else volume "shield" ("robz_tear_gun_shield_blast" args shield)
		}
		; 2026-12-10 owner: "at mine should destroy and tear the wheel if it has one" (worker H): a wheel an AT mine reaches first is torn
		;   off and black, always (robz_mine.inc robz_mine_wheel_pick); the rows below then skip that wheel. Was: the rows below alone.
		("robz_mine_wheel_pick")
		{if tagged "rzm_wn" {tags remove "rzm_wn"} {call "tear_wheel"} ("robz_mine_wheel_check")
			else volume "wheel"
			{if tagged "robz_tear_no_wheel"
				{if min_energy 1.5 ("robz_tear_flat")}
				else min_energy 6
				{call "tear_wheel"}
				else min_energy 2.5
				{if rand 0.4
					{call "tear_wheel"}
					else
					("robz_tear_flat")
				}
				else min_energy 1.5
				("robz_tear_flat")
				else min_energy 1.1	; 2026-12-22 owner: "More realistic handling of HE gun sizes vs subcomponent damage": 75 mm and up near bursts cut a tyre at 0.2, hand grenades do not. Was: none
				{if not stuff "throwable" {if rand 0.2 ("robz_tear_flat")}}
			}
		}
		("robz_tear_gun_stand_blast" args standl standl_tear standr_tear)
		("robz_tear_gun_stand_blast" args standl1 standl_tear standr_tear)
		("robz_tear_gun_stand_blast" args standl2 standl_tear standr_tear)
		("robz_tear_gun_stand_blast" args standr standr_tear standl_tear)
		("robz_tear_gun_stand_blast" args standr1 standr_tear standl_tear)
		("robz_tear_gun_stand_blast" args standr2 standr_tear standl_tear)
		("robz_tear_gun_turret_blast" args turret)
		("robz_tear_gun_turret_blast" args turret1)
		("robz_tear_gun_turret_blast" args turret2)
		("robz_tear_gun_turret_blast" args turret3)
		("robz_tear_gun_turret_blast" args turret4)
	}
	{on "cut_parts"
		; 2026-12-04 owner: "More damage should probably be done in collisions no? Especially when forced on by a tank. Things like a gun should get wrecked if its in the way": no death smoke and no parts thrown when the gun was wrecked in a crash (flag crush, robz_crash.inc robz_crash_wreck). Was: always
		{if not "crush"
			{add_view "smoke_dead_norm" "deathfx" "FXfire1"}
			{view start "deathfx"}
		}
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": one death table for guns (robz_tear.inc). Explosion death (HE load
		;   detonated, tag nx_ok): torn bones cut again on the wreck, upper carriage 0.5 (up 6), part1..6 0.5 each.
		;   Quiet wreck after a blast (owner Q2): torn bones cut again, part1..6 0.5 each. Quiet wreck after bullets or
		;   solid shot, and a crash: torn bones cut again only. Was (part1..6 at 1.0 on every death but a crush):
;		; cut_part_call: {tear "piece_medium_steel" {impulse} {call}}
;		;   %0 - {tear}, [?]
;		;   e.g. ("cut_part_call" args "part1")
;		(define "cut_part_call"
;			{tear "piece_medium_steel" bone %0
;				{impulse up 8 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 10 no_position}
;				{call "check_delete_part"}
;			}
;		)
;		{if not "crush"	; 2026-12-04 owner: "More damage should probably be done in collisions no? Especially when forced on by a tank. Things like a gun should get wrecked if its in the way": as above
;			("cut_part_call" args "part1")
;			("cut_part_call" args "part2")
;			("cut_part_call" args "part3")
;			("cut_part_call" args "part4")
;			("cut_part_call" args "part5")
;			("cut_part_call" args "part6")
;			{delay 14 {view stop "deathfx"}}
;		}
		; ALERT robz_tear_gun_death_ungated: the explosion death (no crush) ran on a gun without nx_ok (the gate was skipped).
		{if not "crush"
			{if not tagged "nx_ok"
				{con "ROBZ-ALERT robz_tear_gun_death_ungated: a gun reached the explosion death without passing the explosion gate (no nx_ok), parts thrown anyway, in cannon.inc cannon cut_parts"}
			}
			("robz_tear_gun_recut")
			("robz_tear_gun_death_turret" args turret)
			("robz_tear_gun_death_turret" args turret1)
			("robz_tear_gun_death_turret" args turret2)
			("robz_tear_gun_death_turret" args turret3)
			("robz_tear_gun_death_turret" args turret4)
			("robz_tear_gun_parts")
			{delay 14 {view stop "deathfx"}}
			else tagged "robz_tear_qblast"
			("robz_tear_gun_recut")
			("robz_tear_gun_parts")
			else
			("robz_tear_gun_recut")
		}
	}
	{on operatable on
		{if tagged "standl_tear"
			{impulse up 0.3}
		}
		{if tagged "standr_tear"
			{impulse up 0.3}
		}
		{if "wheel_teared"
			{impulse up 0.3}
		}
	}
	{on fire "gun"
		{ani_play "recoil"}
		{view start "flashbarrel1"}
		{view start "flashbarrel1s"}
		{delay 0.15
			{view pause "flashbarrel1"}
		}
		{delay 0.3
			{view pause "flashbarrel1s"}
		}
		{call "spawn_shell"}
		{if tagged "standl_tear"
			{impulse up 0.3}
		}
		{if tagged "standr_tear"
			{impulse up 0.3}
		}
		{if "wheel_teared"
			{impulse up 0.3}
		}
	}
	{on fire "gun1_2"
		{ani_play "recoil"}
		{view start "flashbarrel1"}
		{view start "flashbarrel1s"}
		{delay 0.15
			{view pause "flashbarrel1"}
		}
		{delay 0.3
			{view pause "flashbarrel1s"}
		}
		{call "spawn_shell"}
		{if tagged "standl_tear"
			{impulse up 0.3}
		}
		{if tagged "standr_tear"
			{impulse up 0.3}
		}
		{if "wheel_teared"
			{impulse up 0.3}
		}
	}
	{on "spawn_shell"
		{start_sound "weapon/shot/shell"}
		{add_view "smoke_zenit_2" "smoke_shell" "fx_invers"}
		{view start "smoke_shell"}
		{delay 2.5 0.5
			{view stop "smoke_shell"}
		}
		{spawn "shell_cannon" "fx_invers" x scale 0.014
			{impulse up 1.5 0.5 dir -4.5 0.7 cz 0.2 0.1 com}
			{add_view "smoke_zenit_2" "smoke_shell" "fx_shellsmoke"}
			{view start "smoke_shell"}
			{delay_effect 3 1 "stop"}
			{delay 3 0.5
				{hide 9999}
			}
		}
	}
	{on contact
		{if not impregnable
			{if effector "killzone_medium"
				{call "explosion"}
			}
			{if effector "killzone_big"
				{call "explosion"}
			}
			{if effector "killzone_maximum"
				{call "explosion"}
			}
			; 2026-12-04 owner: "All cannons and towed guns should all get their own realistic crash rules": the tank crush moved to the gun class blocks at the end of this file
			;   (robz_crash.inc robz_crash_gun_g0 to g4, fixed: by striker class and speed, quiet wreck). Was: a tank (not
			;   an armoured car) at any speed destroyed the touched part, a body touch crushed the gun with an explosion call.
			{if not effector "armored_car"
				{if not effector "tank"
					{if effector "big part"	; unchanged: a big part (debris) above 3 km/h breaks the touched part
						{if effector_velocity 3
							{component break}
						}
					}
				}
			}
			("robz_gun_unclassed_check")	; 2026-12-04 owner: "All cannons and towed guns should all get their own realistic crash rules": alert robz_gun_unclassed, a gun with no class word
		}
	}
	("handle_ik")
	{on "check_water_level" overload
		{if not linked
			{if water_level 1.2
				{able "sinking" 1}
			}
		}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": one gun wheel tear: the hit wheel flies off (robz_tear_wheel_piece),
	;   the tow link (link1) goes, the gun cannot move or be towed. Overload: the car.inc tear_wheel (movement by wheel
	;   count) is for vehicles. Was (no wheel thrown here, its from_volume tear was commented out):
;	{on "tear_wheel"
;		;{set "wheel_teared" 1}
;		{spawn	"spheredust_small"}
;		{component destroy}
;		;{tear "piece_medium_steel" bone from_volume id "wheel"
;		;	{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;		;	{impulse up 6 4 dir 7 3}
;		;}
;		{tear "piece_medium_steel" bone "link1"
;			{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;			{impulse up 0 1}
;			{delete}
;		}
;		{impulse up 0.3}
;		{chassis_work 0}
;	}
	; ALERT robz_tear_gun_no_link: a gun lost a wheel but its model has no tow link bone link1 (once per unit).
	{on "tear_wheel" overload
		{set "wheel_teared" 1}
		("robz_tear_wheel_piece")
		{if bone "link1" visible
			{tear "piece_medium_steel" bone "link1"
				{volumes disable bullet contact blast}
				{impulse up 0 1}
				{delete}
			}
		}
		{if not bone "link1"
			{if not tagged "robz_tear_nl_said"
				{tags add "robz_tear_nl_said"}
				{con "ROBZ-ALERT robz_tear_gun_no_link: a gun lost a wheel but its model has no tow link bone link1 (model gap, once per unit), in cannon.inc cannon tear_wheel"}
			}
		}
		{chassis_work 0}
	}
}
{"bs3"
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": bs3 wheels follow the one gun wheel rule of the cannon block (blast
	;   table, flat on a shell). The whole-side rule also threw the twin wheel; its blast rows named bones bs3.mdl does
	;   not have (wheelleft1, the bones are wheell1 wheell2 wheelr1 wheelr2), so only the shell rows ever threw. Was:
;	; wheel_tear_bs3: {set "wheel_teared"} {spawn "spheredust_small"} {component} {tear "piece_medium_steel"} x3 {impulse} {chassis_work}
;	;   wheel_1 - text in {tear}
;	;   wheel_2 - text in {tear}
;	;   e.g. ("wheel_tear_bs3" wheel_1(wheell1) wheel_2(wheell2))
;	(define "wheel_tear_bs3"
;		{set "wheel_teared" 1}
;		{spawn	"spheredust_small"}
;		{component destroy}
;		{tear "piece_medium_steel" bone "%wheel_1"
;			{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;			{impulse up 6 4 dir 7 3}
;		}
;		{tear "piece_medium_steel" bone "%wheel_2"
;			{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;			{impulse up 6 4 dir 7 3}
;		}
;		{tear "piece_medium_steel" bone "link1"
;			;{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;			{impulse up 0 1}
;			{delete}
;		}
;		{impulse up 0.3}
;		{chassis_work 0}
;	)
;	{on pierce
;		{if stuff "shell"
;			{if not stuff "zenite"
;				{if volume "wheelleft1"
;					("wheel_tear_bs3" wheel_1(wheell1) wheel_2(wheell2))
;				}
;				{if volume "wheelleft2"
;					("wheel_tear_bs3" wheel_1(wheell1) wheel_2(wheell2))
;				}
;				{if volume "wheelright1"
;					("wheel_tear_bs3" wheel_1(wheelr1) wheel_2(wheelr2))
;				}
;				{if volume "wheelright2"
;					("wheel_tear_bs3" wheel_1(wheelr1) wheel_2(wheelr2))
;				}
;			}
;		}
;	}
;	{on blast_hit
;		{if volume "wheel"
;			{if min_energy 2.5
;				{if volume "wheelleft1"
;					("wheel_tear_bs3" wheel_1(wheelleft1) wheel_2(wheelleft2))
;				}
;				{if volume "wheelleft2"
;					("wheel_tear_bs3" wheel_1(wheelleft1) wheel_2(wheelleft2))
;				}
;				{if volume "wheelright1"
;					("wheel_tear_bs3" wheel_1(wheelright1) wheel_2(wheelright2))
;				}
;				{if volume "wheelright2"
;					("wheel_tear_bs3" wheel_1(wheelright1) wheel_2(wheelright2))
;				}
;			}
;		}
;	}
	{on contact
		; as64-keys 1 begin: 2026-12-22 not in the as64 copy (AS64+ does not read it); was in (mod not "as64_enhanced" ...) | 2026-12-16 owner: "You can remove the heavy tow script unlinker since this effectively supplements it": skipped in AS64+ Enhanced, where the drive model pulls the towed gun's weight on the tractor's own grip; kept in Classic and the game exe, which have no such physics. Was: read in every mode
		{if effector "tow_checker"
			{unlink_trailer}
		}
		; as64-keys 1 end
		{if effector "tow_check_heavy"
			{spawn "tow_gun_signal" "link1"}
		}
	}
}
{"longtom_script"
	{on pierce
		{if volume "wheel"
			{delay 0.5
				{if not destroyed "wheel" 2
					{set "wheel_teared" 0}
					{chassis_work 1}
				}
			}
		}
		{delay 0.1
			{if tagged "standl_tear"
				{if tagged "standr_tear"
					{tear "piece_medium_steel" bone "link1"
						{impulse up 0 1}
						{delete}
					}
					{tear "piece_large_steel" bone "pivot_back"
						{volumes disable bullet contact blast}	;prevent destroing at spawn moment
						{impulse up 0 1}
						{delete}
					}
				}
			}
		}
	}
	{on blast_hit
		{if min_energy 0.0002	; ring-energy guard 2026-11-29: canister rings (energy codes 0.000105-0.000195, dummy.inc canister_carrier_*) skip this handler: two delays per ring per gun for nothing (review cost line). min_energy is strictly greater (eIA_If.cpp:406), the same line as the human.inc dispatcher; no new flag name (review R1)
		{if volume "wheel"
			{delay 0.5
				{if not destroyed "wheel" 2
					{set "wheel_teared" 0}
					{chassis_work 1}
				}
			}
		}
		{delay 0.1
			{if tagged "standl_tear"
				{if tagged "standr_tear"
					{tear "piece_medium_steel" bone "link1"
						{impulse up 0 1}
						{delete}
					}
					{tear "piece_large_steel" bone "pivot_back"
						{volumes disable bullet contact blast}	;prevent destroing at spawn moment
						{impulse up 0 1}
						{delete}
					}
				}
			}
		}
			else stuff "canister"	; ALERT robz_ring_guard_sourced 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: rings have no source, so a canister-tagged blast of 0.0002 or less here is a ring that carries one. One test per weak blast; the guard's skip is unchanged
			{con "ROBZ-ALERT robz_ring_guard_sourced: a canister-tagged blast of 0.0002 or less reached the ring-energy guard, in cannon.inc longtom_script blast_hit"}
		}	; end of the ring-energy guard 2026-11-29
	}
	{on "tear_wheel"
		{delay 0.5
			{if not destroyed "wheel" 2
				{set "wheel_teared" 0}
				{chassis_work 1}
			}
		}
	}
}
{"cannon_small"
	{on contact overload
		{if not impregnable
			{if effector "killzone_medium"
				{call "explosion"}
			}
			{if effector "killzone_big"
				{call "explosion"}
			}
			{if effector "killzone_maximum"
				{call "explosion"}
			}
			; 2026-12-04 owner: "All cannons and towed guns should all get their own realistic crash rules": the crush moved to the gun class blocks at the end of this file
			;   (robz_crash.inc). Was: a tank or armoured car at any speed destroyed the touched part, a body touch crushed
			;   the stand with an explosion call. Ammunition boxes (also cannon_small) have their own rule in block ammo_box.
			("robz_gun_unclassed_check")	; 2026-12-04 owner: "All cannons and towed guns should all get their own realistic crash rules": alert robz_gun_unclassed, a gun with no class word
		}
	}
}

; 2026-12-03 owner: "135, crate_x is the only one that looks good": a destroyed ammo box leaves the crate_x debris (entity/-vehicle/ammo_box/wreck/ammo_box_<side>_<role>_xx.def,
; crate_x scaled to 0.26) instead of being deleted. The wreck keeps the props of the box, so every caller of end below
; is guarded by the tag destroyed (set here, and by vehicle.inc vehicle _explosion); end running twice is an alert.
{"ammo_box"
	{on spawn	; 2026-12-04 owner: "All cannons and towed guns should all get their own realistic crash rules": new, marks the box, skipped by the robz_gun_unclassed alert (a box carries the cannon prop)
		{tags add "robz_ammo_box"}
	}
	{on contact
		{if not tagged "destroyed"	; 2026-12-03 owner: "135, crate_x is the only one that looks good" - new guard: a box that is already a wreck (tag destroyed) does not run the death again (was: always ran, the box was deleted at once)
			{if not impregnable
				{if effector "killzone_medium"
					{call "explosion"}
				}
				{if effector "killzone_big"
					{call "explosion"}
				}
				{if effector "killzone_maximum"
					{call "explosion"}
				}
				; 2026-12-04 owner: "More damage should probably be done in collisions no? Especially when forced on by a tank. Things like a gun should get wrecked if its in the way"
				;   (rule 10): a train, tank, armoured car or truck above 5 km/h toward the box crushes it, quietly (robz_crash.inc
				;   robz_crash_box: flag crush, no blastwave, no smoke), cars and bikes do not. Was: a tank or armoured car at
				;   any speed, end with its explosion call and blastwave.
				{if effector_velocity 5
					{if effector "railway"
						("robz_crash_box")
						else effector "tank"
						("robz_crash_box")
						else effector "armored_car"
						("robz_crash_box")
						else effector "truck"
						("robz_crash_box")
					}
				}
			}
		}
	}
	{on blast_hit
		{if not tagged "destroyed"	; 2026-12-03 owner: "135, crate_x is the only one that looks good" - new guard: a box that is already a wreck (tag destroyed) does not run the death again (was: always ran, the box was deleted at once)
			{if min_energy 5
				{call "end"}
				else min_energy 1.2
				{call "end"}
				else min_energy 0.6
				{call "end"}
			}
		}
	}
	{on "explosion_blastwave" overload
		{if not tagged "destroyed"	; 2026-12-03 owner: "135, crate_x is the only one that looks good" - new guard: a box that is already a wreck (tag destroyed) does not run the death again (was: always ran, the box was deleted at once)
			{call "end"}
		}
	}
	{on bullet_hit
		{if not tagged "destroyed"	; 2026-12-03 owner: "135, crate_x is the only one that looks good" - new guard: a box that is already a wreck (tag destroyed) does not run the death again (was: always ran, the box was deleted at once)
			{if stuff "fg"
				{call "end"}
			}
		}
	}
	{on "end"
		{if tagged "destroyed"	; 2026-12-03 owner: "135, crate_x is the only one that looks good" - new: end on a box that is already a wreck is unexpected, every caller is guarded
			{con "ROBZ-ALERT robz_ammo_box_end_twice: the death of an ammo box ran on a box that is already destroyed, in cannon.inc ammo_box end: a caller of end is not guarded by the tag destroyed, or another script tagged a living box destroyed; nothing done"}
			else
			{spawn "wood_hit_big"}
			{spawn "wood_hit_circle_big"}
			{call "explosion"}
			{kill_crew}
			{drop_orders}
			{components destroy}
			{reset_manual_control}
			{able select 0}
			{able repaired 0}
			{clear_inventory}
			{tags add "destroyed"}	; 2026-12-03 owner: "135, crate_x is the only one that looks good" - new: marks the wreck (stops the resupply zone, eSupplyZoneExtender::Resupply, and the guards above)
			; 2026-12-07 owner: "when the infantry, heavy, and special ammo crates models break the game crashes": the model swap now runs right after
			;   this event (delay_ex 0, as vehicle.inc _explosion does). Was: at once, inside blast_hit; the engine then placed the hit mark of the
			;   blast on a volume of the living box that the swap had already removed (crash in eDamageSpot::Place).
			{delay_ex 0
				{set_skeleton "_xx" sync}	; 2026-12-03 owner: "135, crate_x is the only one that looks good" - was {delete}: the box now turns into its wreck ammo_box_<side>_<role>_xx (crate_x debris)
			}
		}
	}
}
{"mgun_tripod"
	; 2026-12-11 owner: "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer" (rule D): a shell through a leg, wheel or shield no longer blows the weapon
	;   up; a shell through the weapon (part gun) destroys it by robz_cf_gun_hit, and robz_cf_out then calls the explosion
	;   (the explosion gate of vehicle.inc: quiet wreck unless an HE load). Was (mgun_tripod):
	;{on pierce
	;	{if stuff "shell"
	;		{call "explosion"}
	;	}
	;	{if stuff "zenite"
	;		{call "explosion"}
	;	}
	;}
	{on blast_hit
		{if min_energy 1.1
			{call "explosion"}
		}
	}
	{on spawn
		{tags add "mgun_tripod"}
	}
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	}
}
{"small_weapons"
	; 2026-12-11 owner: "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer" (rule D): a shell through a leg, wheel or shield no longer blows the weapon
	;   up; a shell through the weapon (part gun) destroys it by robz_cf_gun_hit, and robz_cf_out then calls the explosion
	;   (the explosion gate of vehicle.inc: quiet wreck unless an HE load). Was (small_weapons):
	;{on pierce
	;	{if stuff "shell"
	;		{call "explosion"}
	;	}
	;	{if stuff "zenite"
	;		{call "explosion"}
	;	}
	;}
	{on spawn	; tag cf_sw: robz_cf_out ends this weapon by the explosion event (gate decides), as mgun_tripod
		{tags add "cf_sw"}
	}
	{on blast_hit
		{if min_energy 1.1
			{call "explosion"}
		}
	}
}
{"medium_weapons"
	{on blast_hit
		{if min_energy 2.2
			{call "explosion"}
		}
	}
}
{"big_weapons"
	{on blast_hit
		{if min_energy 3.3
			{call "explosion"}
		}
	}
}
{"mg_stan"
	{on spawn
		{add_view	"flash_gun_big"	"flashbarrel2"	"Foresight3"}
	}
	{on fire "mgun"
	;	{view show  "flashbarrel2"}
	;	{view start "flashbarrel2"}
	;	{delay 0.4 "fire"
	;		{view hide	"flashbarrel2"}
	;		{view pause	"flashbarrel2"}
	;		{view pause	"shell"}
	;	}
	}
	{on "explosion_blastwave" overload
		{impulse up 0.2 dir 0.3}
	}
	;	{on contact overload}
	; 2026-12-11 owner: "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer" (rule C): a shell through a shield does nothing to the gun, so a broken
	;   shield no longer ends the MG. Was:
	;{on break
	;	{if component "shield"
	;		{call "explosion"}
	;	}
	;}
}
{"maxim_1910_30"
	{on bullet_hit
		{if volume "shield"
			{if rand 0.5
				{kill_crew "gunner"}
			}
		}
	}
}
{"no_exp_blast"
	{on "explosion_blastwave" overload
	;		{impulse up 0.2 dir 0.3}
	}
	{on "explosion_sound" overload}
}

{"mortar"
	{on spawn overload
		{link_sound "rotate_turret" "vehicle/turret/mortar"}
		{link_sound "rotate_gun" "vehicle/turret/medium"}

		{add_view	"flash_cannon_small"	"flashbarrel1"	"Foresight1"}
		{add_view	"powdersmoke_big"	"flashbarrel1s"	"Foresight1"}
		{add_view	"smoke_zenit"		"smkafire"	"Foresight1"} ; 2026-12-25 owner: "Fix the missing ones as you see fit": no def named smoke_zenite exists, so the muzzle smoke never showed. Was: {add_view "smoke_zenite" "smkafire" "Foresight1"}
		{add_view	"spheredust_big"	"dust"		"basis"}
	}
	{on fire "gun" overload
		{ani_play "recoil"}
		{view start "dust"}
		{view start "flashbarrel1"}
		{view start "flashbarrel1s"}
		{view start "smkafire"}
		{delay 0.8
			{view pause "flashbarrel1"}
		}
		{delay 0.2
			{view pause "flashbarrel1s"}
		}
		{delay 1
			{view pause "dust"}
		}
		{delay 2.5
			{view stop "smkafire"}
		}
		{blastwave c4 0.6 r0 3 r1 5 bone "Foresight1" offset 40 0 0}
		{call "spawn_shell"}
	}
	{on "cut_parts" overload
		; 2026-12-04 owner: "More damage should probably be done in collisions no? Especially when forced on by a tank. Things like a gun should get wrecked if its in the way": no death smoke and no parts thrown when the gun was wrecked in a crash (flag crush, robz_crash.inc robz_crash_wreck). Was: always
		{if not "crush"
			{spawn "tank_die" "Basis"}
			{add_view "smoke_aero_big" "deathfx1" "fx_smoke1"}
			{add_view "smoke_black" "deathfx2" "fx_smoke2"}
			{view start "deathfx1"}
			{view start "deathfx2"}
		}
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the gun death table (robz_tear.inc), piece_medium_steel at 0.5 for
		;   all gun classes incl. mortars; owner Q2 quiet wreck after a blast throws them too. Was (piece_big_steel, 1.0):
;		; cut_part_piece_big_steel: {tear "piece_big_steel" {impulse} {call}}
;		;   %0 - {tear}, [?]
;		;   e.g. ("cut_part_piece_big_steel" args "part1")
;		(define "cut_part_piece_big_steel"
;			{tear "piece_big_steel" bone %0
;				{impulse up 8 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 10 no_position}
;				{call "check_delete_part"}
;			}
;		)
;		{if not "crush"	; 2026-12-04 owner: "More damage should probably be done in collisions no? Especially when forced on by a tank. Things like a gun should get wrecked if its in the way": as above
;			("cut_part_piece_big_steel" args "part1")
;			("cut_part_piece_big_steel" args "part2")
;			("cut_part_piece_big_steel" args "part3")
;			("cut_part_piece_big_steel" args "part4")
;			("cut_part_piece_big_steel" args "part5")
;			("cut_part_piece_big_steel" args "part6")
;			{delay 10 2 {view stop "deathfx1"}}
;			{delay 6 2 {view stop "deathfx2"}}
;		}
		; ALERT robz_tear_gun_death_ungated: the explosion death (no crush) ran on a gun without nx_ok (the gate was skipped).
		{if not "crush"
			{if not tagged "nx_ok"
				{con "ROBZ-ALERT robz_tear_gun_death_ungated: a gun reached the explosion death without passing the explosion gate (no nx_ok), parts thrown anyway, in cannon.inc mortar cut_parts"}
			}
			("robz_tear_gun_recut")
			("robz_tear_gun_parts")
			{delay 10 2 {view stop "deathfx1"}}
			{delay 6 2 {view stop "deathfx2"}}
			else tagged "robz_tear_qblast"
			("robz_tear_gun_recut")
			("robz_tear_gun_parts")
			else
			("robz_tear_gun_recut")
		}
	}
	{on ik begin "gun_rot"
		{play_sound "rotate_gun" 1}
	}
	{on ik end "gun_rot"
		{stop_sound "rotate_gun"}
	}
	{on contact overload}
}

{"cannon flak"
	{on spawn overload
		{call "init_gun"}
		{call "add_movement_sound"}
	}
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	}
}
; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": block rewritten below. Was (shield_front torn at E over 3, 1.0):
;{"flak18a"
;	{on blast_hit
;		{if volume "shield_front"
;			{if min_energy 3
;				{tear "piece_large_steel" bone "shield_front" id "shield"
;					{impulse up 0.5 0.5 dir 3 1.5 cx 1 1 cy 1 1 no_position}
;				}
;			}
;			else
;			{if min_energy 3.3
;				{call "explosion"}
;			}
;		}
;	}
;}
{"flak18a"
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the shield_front tear moved to the cannon blast table (E 2.5-6 0.5,
	;   over 6 1.0, every gun with a shield on its own bone); the old explosion row for a hit elsewhere stays.
	{on blast_hit
		{if not volume "shield_front"
			{if min_energy 3.3
				{call "explosion"}
			}
		}
	}
}
; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": block rewritten below. Was (shield_front torn at E over 3, 1.0):
;{"flak36a"
;	{on blast_hit
;		{if volume "shield_front"
;			{if min_energy 3
;				{tear "piece_large_steel" bone "shield_front" id "shield"
;					{impulse up 0.5 0.5 dir 3 1.5 cx 1 1 cy 1 1 no_position}
;				}
;			}
;			else
;			{if min_energy 3.3
;				{call "explosion"}
;			}
;		}
;	}
;}
{"flak36a"
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the shield_front tear moved to the cannon blast table (E 2.5-6 0.5,
	;   over 6 1.0, every gun with a shield on its own bone); the old explosion row for a hit elsewhere stays.
	{on blast_hit
		{if not volume "shield_front"
			{if min_energy 3.3
				{call "explosion"}
			}
		}
	}
}

{"vickers"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" "vehicle/turret/medium3"}
	}
}
{"flak41"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" "vehicle/turret/medium3"}
	}
}

{"flak"
	("handle_ik")
	{on "init_gun"
		{add_view "light_flash_zenit"	"flashbarrel"	"foresight1"}
		{add_view "flash_zenit"			"flashbarrel00"	"shooter00"}
		{add_view "flash_zenit"			"flashbarrel01"	"shooter01"}
		{add_view "flash_zenit"			"flashbarrel02"	"shooter02"}
		{add_view "flash_zenit"			"flashbarrel03"	"shooter03"}
		{add_view "smoke_zenit"			"smoke00"		"shooter00"}
		{add_view "smoke_zenit"			"smoke01"		"shooter01"}
		{add_view "smoke_zenit"			"smoke02"		"shooter02"}
		{add_view "smoke_zenit"			"smoke03"		"shooter03"}
		{add_view "zenit_gilz"			"shell"			"FXshell1"}
		{add_view "zenit_gilz"			"shell"			"FXshell2"}
		{add_view "zenit_gilz"			"shell"			"FXshell3"}
		{add_view "zenit_gilz"			"shell"			"FXshell4"}
		{add_view "circledust_norm2"	"dust"			"basis"}
		{call "update_gun"}
	}
	{on "add_movement_sound"
		{link_sound "rotate_turret" "vehicle/turret/light"}
	}
	{on fire "gun" overload
		; fire_barrel: {call "fire_barrel%0"} {view} {delay} {ani_play "fire%0"} {delay}
		;   %0 - text in a top-level string, text in {call}, text in {view}
		;   e.g. ("fire_barrel" args 00)
		(define "fire_barrel"
			name "%0"
			{call "fire_barrel%0"}
			{view start "flashbarrel%0"}
			{delay 0.42
				{view pause "flashbarrel%0"}
			}
			{ani_play "fire%0"}
			{delay 0.12
				{view start "smoke%0"}
				{delay 5
					{view pause "smoke%0"}
				}
			}
		)

		{if    ("fire_barrel" args 00)
			else ("fire_barrel" args 01)
			else ("fire_barrel" args 02)
			else ("fire_barrel" args 03)
		}

		{if name "00"
			{call "fire_gun_common"}
		}
		{if not tagged "full_auto_mode"
			{call "burst_stop"}
		}
	}
	{on "burst_stop"
		{if not tagged "burst_stop"
			{tags add "burst_stop"}
			{delay 0.5 0.2
				{weapon_work "gun" 0}
				{delay 0.7 0.1
					; 2026-12-22 owner: "Broken aa guns keep firing": the gun comes back only when it works and no crew stun holds it (robz_stun,
					;   robz_wpn_off, contused); the end of the stun or the repair switches it on. Was: {weapon_work "gun" 1} with no test
					{tags remove "burst_stop"}
					{if tagged "robz_stun" else tagged "robz_wpn_off" else tagged "contused"
						else work "gun"
						{weapon_work "gun" 1}
					}
				}
			}
		}
	}
	{on "fire_gun_common"
		{view start "flashbarrel"}
		{ani_play "recoil"}
		{kill_delay "shell_off"}
		{view start "shell"}
		{view start "dust"}
		{delay 0.12 "shell_off"
			{view pause "shell"}
			{view pause "dust"}
		}
		{if not tagged "full_auto_mode"
			{call "burst_stop"}
		}
	}
}

; 2026-12-22 owner: "Broken aa guns keep firing": the DShK on the wheeled stand (dshk_stan, the one unit with both props mg_stan and
;   flak) stops firing when its gun is broken and fires again after the repair. Its weapon place is named mgun, not gun, so no
;   {weapon_work "gun"} row (with_gun, burst_stop, the contused pause) reaches it; this block switches the place mgun.
;   The number 1 needs a real, working part.
;   2026-12-22 owner: "yes" (N-879): the same for every machine gun stand (Browning, Vickers, Degtyarev, Maxim, MG 34, MG 42, Breda,
;   Bredasafat, Type 1): all fire from the place mgun and nothing else switches it. Was: block mg_stan flak, the DShK alone;
;   the other stands kept firing with a broken gun.
;   Was: no row for the place mgun, plus a repair row {weapon_work "gun" 1} in the block flak, which did nothing here and
;   repeated with_gun on every other flak unit; that row is removed.
{"mg_stan"
	{on break
		{if component "gun"
			{weapon_work "mgun" 0}
		}
	}
	{on repair
		{if component "gun"
			{if work "gun" 1
				{weapon_work "mgun" 1}
			}
		}
	}
}
{"flak barrel1"
	{on fire "gun" overload
		{view start "flashbarrel00"}
		{delay 0.42
			{view pause "flashbarrel00"}
		}
		{ani_play "fire00"}
		{delay 0.12
			{view start "smoke00"}
			{delay 5
				{view pause "smoke00"}
			}
		}
		{call "fire_gun_common"}
	}
}

{"small cannon"
	{on spawn overload
		{link_sound "rotate_turret" "vehicle/turret/flak38"}	; 2026-12-31 owner: "Fix all but the disabled maps": no sound of the old name. Was: "turret.flak"

		{add_view "light_flash_zenit"	"flashbarrel"	"foresight1"}
		{add_view "flash_zenit"			"flashbarrel1"	"foresight1"}
		{add_view "smoke_zenit"			"smoke"			"foresight1"}
		{add_view "zenit_gilz"			"shell"			"FXshell1"}
		{call "update_gun"}

		{add_view	"human_linked_selection" "linked_selection" "visor"}
		{view hide "linked_selection"}
	}
	{on fire "gun" overload
		{view start "flashbarrel"}
		{view start "flashbarrel1"}
		{ani_play "fire"}
		{ani_play "recoil"}
		{kill_delay "shell_off"}
		{view start "shell"}
		{delay 0.12 "shell_off"
			{view pause "shell"}
			{view start "smoke"}
			{delay 0.3
				{view pause "flashbarrel1"}
			}
			{delay 5
				{view pause "smoke"}
			}
		}
	}
}

{"sg_small"
	{on "add_movement_sound" overload}
}

{"nebelwerfer"
	{on fire "gun"
		{spawn "startsmoke" inv_normal}
	}
	{on "__explosion"
		{set "big_explosion" 0}
		{if explosive_amount 50
			{blastwave c4 10 r0 10 r1 25}
			{blastwave c4 10 r0 10 r1 25}
			{spawn "train_die" "basis"}
			{set "big_explosion" 1}
		}
	}
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-11): the big crater
	;   when the rockets go up with the launcher, by the answer of the explosion gate (nx_ok, blast step), as in car.inc katusha,
	;   where the reasons stand. Was: {if "big_explosion" ...}, never set because __explosion above is never called
	;   Step 5 and 6 crater_big, only step 7 crater_extra_big (review of the same day). Was: crater_extra_big for all three
	{on "spawn_shellhole"
		{if tagged "nx_ok"
			{if not "crush"
				{if not tagged "energy_overload"
					{if tagged "nx_step7"
						{spawn "crater_extra_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
						else tagged "nx_step6"
						{spawn "crater_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
						else tagged "nx_step5"
						{spawn "crater_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
					}
				}
			}
		}
	}
	{on blast
		{if volume "body"
			{if min_energy 4
				; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines): a mine under a rocket
				;   vehicle rolls for the rockets (robz_mine.inc); a towed launcher goes up as before. Was: explosion always
				{tags remove "rzm_lv"}
				{if stuff "mine" {if tagged "armored_car" {tags add "rzm_lv"}}}
				{if tagged "rzm_lv"
					{tags remove "rzm_lv"}
					("robz_mine_rockets")
					else
					{delay 0.1
						{call "explosion"}
					}
				}
			}
		}
	}
}

{"zenite" ;gun mounted on car or tank
	("handle_ik")
	{on spawn
		{add_view "light_flash_zenit"	"zenite_flash"	"foresight1"}
		{add_view "flash_zenit"			"zenite_flash"	"foresight1"}
		{add_view "smoke_zenit"			"zenite_smoke"	"foresight1"}
		{add_view "zenit_gilz"			"zenite_shell"	"FXshell1"}
		{add_view "circledust_norm2"	"zenite_dust"	"turret"}
	}
	{on fire "gun" overload
		{view start "zenite_flash"}
		{ani_play "fire"}
		{kill_delay "shell_off"}
		{view start "zenite_shell"}
		{view start "zenite_dust"}
		{delay 0.12 "shell_off"
			{view pause "zenite_shell"}
			{view pause "zenite_dust"}
			{view pause "zenite_dust"}
			{view start "zenite_smoke"}
			{delay 0.3
				{view pause "zenite_flash"}
			}
			{delay 5
				{view pause "zenite_smoke"}
			}
		}
		{if not tagged "full_auto_mode"
			{call "burst_stop"}
		}
	}
	{on "burst_stop"
		{if not tagged "burst_stop"
			{tags add "burst_stop"}
			{delay 0.5 0.2
				{weapon_work "gun" 0}
				{delay 0.7 0.1
					; 2026-12-22 owner: "Broken aa guns keep firing": the gun comes back only when it works and no crew stun holds it (robz_stun,
					;   robz_wpn_off, contused); the end of the stun or the repair switches it on. Was: {weapon_work "gun" 1} with no test
					{tags remove "burst_stop"}
					{if tagged "robz_stun" else tagged "robz_wpn_off" else tagged "contused"
						else work "gun"
						{weapon_work "gun" 1}
					}
				}
			}
		}
	}
}

{"searchlight"
	{on blast_hit
		{if min_energy 0.4
			{call "light_break"}
		}
	}
	{on "light_break" ; handled in extender
		{call "lamp_broken"}
	}
	{on bullet_hit
		{if volume "lamp1"
			{call "lamp_broken"}
		}
	}
	{on "lamp_broken"
		{tags add "lamp_broken"}
	}
	{on ground_hit
		{call "explosion"}
	}
	{on "_explosion"
		{drop_orders}
		{call "light_break"}
	}
	{on operatable on}	; handled in extender
	{on operatable off}	; handled in extender
}

{"flak mortar"
	("handle_ik")
	{on "init_gun" overload
		{add_view "smoke_cannon400"			"smoke00"		"shooter00"}
		{add_view "smoke_cannon400"			"smoke01"		"shooter01"}
		{add_view "smoke_cannon400"			"smoke02"		"shooter02"}
		{call "update_gun"}
	}
	{on "fire_barrel00"
		{spawn "cannon400_fire" "shooter00" x}
	}
	{on "fire_barrel01"
		{spawn "cannon400_fire" "shooter01" x}
	}
	{on "fire_barrel02"
		{spawn "cannon400_fire" "shooter02" x}
	}
}
{"morser18"
	("gun_mode_reloadtimer" gun_reload(90) gun1_2_reload(60))
}
{"m115"
	("gun_mode_reloadtimer" gun_reload(90) gun1_2_reload(60))
}
{"bl72"
	("gun_mode_reloadtimer" gun_reload(80) gun1_2_reload(55))
}

; ============================================================================================================
; 2026-12-04 owner: "All cannons and towed guns should all get their own realistic crash rules"; "More damage should probably be done in collisions no? Especially when forced on by a tank. Things like a gun should get wrecked if its in the way"; "145.1 all 4".
; Gun crash class blocks: each gun def under entity/-vehicle/cannon, mortars and mg_tripods carries one class
; word (props robz_gun_g0 to robz_gun_g4 or robz_gun_fixed, by real travelling weight, every class line an estimate
; [E]; table E:/arsenal-tmp/wave23/crash2/gun_weights.tsv). The rules are in robz_crash.inc (section GUNS).
; Last in the file so they run after every other gun block; inherit, so the blocks above still run first.
; New, was: a tank crushed any gun at any speed (blocks cannon, cannon_small above).
; ============================================================================================================
{"robz_gun_g0"
	{on spawn
		("robz_gun_spawn" c(g0))
	}
	{on contact
		("robz_crash_gun_g0")
	}
	{on blast_hit	; 2026-12-05 owner: "Add the wear pool": blast wear pool of the gun (robz_gun_wear.inc, class g0). Was: none
		("robz_gw_feed_g0")
	}
}
{"robz_gun_g1"
	{on spawn
		("robz_gun_spawn" c(g1))
	}
	{on contact
		("robz_crash_gun_g1")
	}
	{on blast_hit	; 2026-12-05 owner: "Add the wear pool": blast wear pool of the gun (robz_gun_wear.inc, class g1). Was: none
		("robz_gw_feed_g1")
	}
}
{"robz_gun_g2"
	{on spawn
		("robz_gun_spawn" c(g2))
	}
	{on contact
		("robz_crash_gun_g2")
	}
	{on blast_hit	; 2026-12-05 owner: "Add the wear pool": blast wear pool of the gun (robz_gun_wear.inc, class g2). Was: none
		("robz_gw_feed_g2")
	}
}
{"robz_gun_g3"
	{on spawn
		("robz_gun_spawn" c(g3))
	}
	{on contact
		("robz_crash_gun_g3")
	}
	{on blast_hit	; 2026-12-05 owner: "Add the wear pool": blast wear pool of the gun (robz_gun_wear.inc, class g3). Was: none
		("robz_gw_feed_g3")
	}
}
{"robz_gun_g4"
	{on spawn
		("robz_gun_spawn" c(g4))
	}
	{on contact
		("robz_crash_gun_g4")
	}
	{on blast_hit	; 2026-12-05 owner: "Add the wear pool": blast wear pool of the gun (robz_gun_wear.inc, class g4). Was: none
		("robz_gw_feed_g4")
	}
}
{"robz_gun_fixed"
	{on spawn
		("robz_gun_spawn" c(fixed))
	}
	{on contact
		("robz_crash_gun_fixed")
	}
	{on blast_hit	; 2026-12-05 owner: "Add the wear pool": blast wear pool of the gun (robz_gun_wear.inc, class fixed). Was: none
		("robz_gw_feed_fixed")
	}
}

; ============================================================================================================
; 2026-12-05 owner: "186 add wear classes". Wear-only class props of the fixed guns (props robz_gun_wear_g0 .. g4 in the
; def, next to robz_gun_fixed). They only set the wear class tag gw_size_<c> on spawn; robz_gw_feed_fixed
; (robz_gun_wear.inc) runs that table. No crash rule and no spawn mark here: robz_gun_fixed keeps the crash rules.
; New, was: every fixed gun on the g1 table (5 steps).
; ============================================================================================================
{"robz_gun_wear_g0"
	{on spawn
		("robz_gw_size_check" c(g0))
		{tags add "gw_size_g0"}
	}
}
{"robz_gun_wear_g1"
	{on spawn
		("robz_gw_size_check" c(g1))
		{tags add "gw_size_g1"}
	}
}
{"robz_gun_wear_g2"
	{on spawn
		("robz_gw_size_check" c(g2))
		{tags add "gw_size_g2"}
	}
}
{"robz_gun_wear_g3"
	{on spawn
		("robz_gw_size_check" c(g3))
		{tags add "gw_size_g3"}
	}
}
{"robz_gun_wear_g4"
	{on spawn
		("robz_gw_size_check" c(g4))
		{tags add "gw_size_g4"}
	}
}

; ============================================================================================================
; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed":
;   the small HE rule, flag 2 (barrel marks for barrels not named gun) and, with it,
; 2026-12-11 owner: "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer"
;   (coordinator rules A to E [I]): what a shell that pierces a towed gun does, by calibre.
; Wave 28 CFIX, notes/robz-cannon-fix.md. Every chance [I]; nothing here has run in the game [T]. New, was: none.
;
; ---- small HE near bursts (owner rule) ----------------------------------------------------------------------
;   HE under 105 mm (no gun class tag gc_he105 / gc_he150 / gc_he203, energy under 10.6) destroys a gun only by a
;   direct hit. A near burst still runs every blast row (wear pool, part breaks, fragments, crew), so parts go red
;   or black, but the death call it makes (explosion, destroy_energy_overload) is held: the gun stays, with its gun
;   part one step worse at 0.5 [I] (working -> red, never black). 105 mm class (gc_he105): the first near burst on a gun
;   is held the same way, later ones are let through, as robz_nearmiss_cap.inc does for the 150 and 203 classes
;   (a first near miss never destroys). 150 / 203 class bursts are not touched here (robz_nearmiss_cap.inc owns them).
;   Not gated: thrown charges and grenades (stuff throwable), mines, bullets.
;   Direct hit (rule E) = a round, not a bullet or AT rifle round, that struck the part gun, body, turret or a
;   shield (bullet_hit) in the last 0.2 s: tag cf_dh. A strike on a wheel, trail leg, outrigger or support is no
;   direct hit (its tear and flat rows still run). Also direct: the big HE marks sg_bh sg_dh bh_hit.
;   Window: cf_sn 0.5 s from the first gated layer (a salvo is one near burst). cf_c1 = a 105 mm window,
;   cf_nm1 = a 105 mm near burst has happened (stays), cf_kb = a death call was held in this window,
;   cf_held = a hold in the last 1.5 s (read by robz_gun_wear.inc robz_gw_ko so its failure alert stays quiet).
;   A held wear pool knock-out leaves the pool full: robz_nm_step_back (robz_nearmiss.inc) steps it back at the end.
;
; ---- shells that pierce a gun (rules A to D) ------------------------------------------------------------------
;   Shell = any round that is not a bullet, AT rifle round (ptr ptr20), HE (fg; its blast and the rule above own
;   it) or thrown charge. Calibre scale: the round classes of robz_gun_bighit.inc (cf_r3 = robz_rgb_ge3, 75 mm AP
;   and up; cf_r2 = ge2, 50-57 mm; cf_r1 = shell_minimum size_minimum cumulative_tiny, 37-47 mm; none = 20-36 mm)
;   against the gun class rgs_s0..s5 of robz_gun_bighit_hits.inc (S0 MG / mortar, S1 20-47, S3 75, S4 88-122,
;   S5 150 up) for "at least half the calibre of the struck gun".
;   A part gun (barrel, breech, cradle box):  tier 1 (half calibre or more, or 75 mm and up): black 0.9, else red.
;     tier 2 (37 mm and up, under half): black 0.5, else red. tier 3 (20-36 mm): red; a red gun pierced again
;     black 0.5 (robz_redblack.inc rule). Tier by class:  cf_r3 any S: 1 | cf_r2: S0 S1 S3 1, S4 S5 2 |
;     cf_r1: S0 S1 1, S3 S4 S5 2 | none: S0 1, else 3. This pierce takes the big-hit mark (rgb_pend_t), so
;     robz_rgb_late does not roll the same shell again.
;   B part body or turret (carriage, cradle outside the part gun): gun red 0.5 (37 mm and up) or 0.3 (under);
;     75 mm and up: a red gun then black 0.3. Never an explosion from the shell itself.
;   C shield, wheels, trail legs, outriggers: nothing to the gun (crew, tear and flat rows as before).
;   Gun black = out of the fight for good (robz_cf_out): a quiet wreck (robz_nx_burnout: crew thrown off, no
;     death roll, no blast); MG mounts and small weapons (mgun_tripod, small_weapons: rule D) take the explosion
;     event instead, whose gate gives the quiet wreck unless the weapon has an HE load.
;
; ---- alerts ------------------------------------------------------------------------------------------------
;   (robz_cf_near_burst_held removed 2026-12-11, review 4 low: it fired on every designed hold; tag cf_held stays)
;   robz_cf_held_dh_late     a hold was followed within 0.1 s by the direct-hit mark cf_dh: a direct hit may have been
;                            held (review 5 L1). Cost: one 0.1 s timer per window with a hold.
;   robz_cf_held_no_gun      the held near burst found no gun part to step. Cost: none (last else).
;   robz_cf_blast_unknown    a blast over 0.02 on a gun carried no known round tag; gated as small. Cost: none.
;                            2026-12-22: floor 0.02 (weak muzzle blast of muzzle.inc, layers of 0.01). Was: over 0.0002
;   robz_cf_no_class         a shell pierced a gun that has no rgs_ class tag; tier 3 / break 0.3 used. Cost: none.
;   (robz_cf_gun_no_part removed 2026-12-11, review W2: it could not fire)
;   robz_cf_gun_kill_failed  the gun was set black but does not read black after it. Cost: one test per kill.
;   robz_cf_out_failed       a black gun was sent to its wreck but 1 s later is neither destroyed nor exploded
;                            (a near-miss hold of robz_nearmiss_cap.inc also shows here). Cost: one timer per kill.
; ============================================================================================================

; ---- small HE window ----
; robz_cf_sn_end: the end of a small HE window (delay, no hit context)
(define "robz_cf_sn_end"
	{if tagged "cf_c1" {tags add "cf_nm1"}}
	{if tagged "cf_kb" ("robz_nm_step_back")}
	{tags remove "cf_sn cf_c1 cf_kb"}
)
; robz_cf_sn_open: a gated layer opens the window (once per salvo)
(define "robz_cf_sn_open"
	{if tagged "cf_sn"
		else
		{tags add "cf_sn"}
		{delay 0.5 ("robz_cf_sn_end")}
	}
)
; robz_cf_sn_mark: first line of the blast_hit overload below: is this layer a small HE near burst?
(define "robz_cf_sn_mark"
	{if tagged "destroyed"
		else able "exploded"
		else tagged "rz_nm"	; a 150 / 203 class near miss window: robz_nearmiss_cap.inc owns it
		else tagged "cf_dh"
		else tagged "sg_bh"
		else tagged "sg_dh"
		else tagged "bh_hit"
		else stuff "throwable"	; thrown grenades and charges: not a shell, not gated
		else stuff "goliath" {if tagged "nm_dh" else min_energy 1.5 else ("robz_cf_sn_open")}	; 2026-12-22: the inner zone kills, the thin outer ring (1.5 energy, 25 to 35 m) stays a small near burst. Was: none
		else stuff "mine"
		else stuff "mine_heavy"
		else stuff "mine_light"
		else stuff "bullet"
		else stuff "gc_he203"
		else stuff "gc_he150"
		else min_energy 10.6	; an untagged heavy core (robz_frag_class energy fallback): not small
		else stuff "gc_he105"
		{if tagged "cf_nm1"	; a later 105 mm near burst: let through
			else tagged "rz_nm_1"
			else
			{tags add "cf_c1"}
			("robz_cf_sn_open")
		}
		else min_energy 0.0002
		{if stuff "weapon" ("robz_cf_sn_open")
			else stuff "gun" ("robz_cf_sn_open")
			else stuff "mrl" ("robz_cf_sn_open")
			else stuff "fg" ("robz_cf_sn_open")
			else stuff "shell" ("robz_cf_sn_open")
			else stuff "grenade" ("robz_cf_sn_open")
			; 2026-12-22: a blast with no known round tag counts only over 0.02 (the floor of robz_frag.inc and robz_nearmiss.inc): the muzzle
			;   blast of a heavy gun (muzzle.inc, layers of 0.01, no source) opens no window and raises no alert. A known round keeps 0.0002.
			;   Was: else (every untagged blast over 0.0002)
			else min_energy 0.02
			("robz_cf_sn_open")
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 2, low): the alert waits 0.1 s and stays quiet after a pierce (the burst of an AP shell carries no round
			;   tag; that is the normal case). Was: the con line at once
			{delay 0.1 {if not tagged "cf_pc" {con "ROBZ-ALERT robz_cf_blast_unknown: a blast on a gun carried no known round tag and no shell pierced, gated as a small blast, in cannon.inc robz_cf_sn_mark"}}}
		}
	}
)
; robz_cf_held: a death call inside a small HE window without a direct hit (w = what was held)
(define "robz_cf_held"
	{tags add "cf_held"}
	{delay 1.5 {tags remove "cf_held"}}
	{if tagged "cf_kb"
		else
		{tags add "cf_kb"}
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 2, low): quiet when a shell pierced in the last 0.5 s (the hold of its own burst is expected). Was: the con line at once
		; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, low): no alert: the hold is the designed case (633 sim rows, all by design); the tag cf_held (1.5 s) still marks it.
		; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 5, L1): a direct-hit mark (cf_dh, rule E) set after the hold means a direct hit was held as a near burst
		;   (event order). Once per window, one 0.1 s timer. Was: none
		{delay 0.1 {if tagged "cf_dh" {con "ROBZ-ALERT robz_cf_held_dh_late: a gun death was held as a small HE near burst but the direct-hit mark came 0.1 s later, a direct hit may have been held, in cannon.inc robz_cf_held"}}}
		;   Was: {delay 0.1 {if not tagged "cf_pc" {con "ROBZ-ALERT robz_cf_near_burst_held: a small HE near burst asked a gun for %w, held, the gun stays with its damage, in cannon.inc robz_cf_held"}}}
		; 2026-12-22 owner: "Adapt it if that puts it in line" (US 81 mm heavy bomb too strong against guns): a near burst breaks the gun
		;   at 0.25 for the 105 mm class (cf_c1) and at 0.08 for every smaller round. Direct hits and 150 mm and up are not changed here.
		;   Was: {if rand 0.5 ...} for every size
		{tags remove "cf_hg"}
		{if tagged "cf_c1"
			{if rand 0.25 {tags add "cf_hg"}}
			else rand 0.08
			{tags add "cf_hg"}
		}
		{if tagged "cf_hg"
			{tags remove "cf_hg"}
			{if work "gun" 1
				{components "gun" break}
				{damage_report "gun" "<c(FFFF00)>Near Burst: Gun Damaged<c(FFFFFF)>"}
				else broken "gun" 1	; never black from a near burst step (owner: damaged, not destroyed)
				else destroyed "gun" 1
				else
				{con "ROBZ-ALERT robz_cf_held_no_gun: a held near burst found no gun part to step, in cannon.inc robz_cf_held"}
			}
		}
	}
)
; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G1): owner "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed"; robz_nearmiss_cap.inc header: a first near miss never knocks out.
;   robz_cf_nm_gun: the gun roll of a 150 / 203 class near miss (gc_he150, gc_he203, or an untagged burst of 10.6 and
;   over) on a gun unit; robz_nm_roll_gun (robz_nearmiss_cap.inc, only the cannon block uses it) calls it in place of
;   robz_nm_deg_h p(gun). No hit context (robz_nm_end, delay). A working gun goes red. A red gun goes black only on a
;   later near miss (rz_nm_1, set by robz_nm_end after the first) and then the unit ends (robz_cf_black, rule D);
;   on the first near miss a red gun stays red. Smaller HE never reaches here (no near-miss window below the 150 class,
;   robz_frag_class; robz_cf_sn_mark holds it: gun red at most).
;   Was: robz_nm_deg_h p(gun) n(Gun): red, then black on any near miss, black gun on a live unit, no alert
(define "robz_cf_nm_gun"
	{tags remove "nmw_gun"}
	{if work "gun" 1
		{components "gun" break}
		{damage_report "gun" "<c(FFFF00)>Near Miss: Gun Damaged<c(FFFFFF)>"}
		else broken "gun" 1
		{if tagged "rz_nm_1"
			{components "gun" destroy}
			{damage_report "gun" "<c(FF1F00)>Near Miss: Gun Destroyed<c(FFFFFF)>"}
			{call "robz_cf_black"}
		}
	}
)
; robz_cf_dh: the direct-hit mark (rule E), bullet_hit context
(define "robz_cf_dh"
	{tags add "cf_dh"}
	{delay 0.2 {tags remove "cf_dh"}}
)

; ---- shells that pierce (rules A to D) ----
; robz_cf_rclass: round class tags of this round (robz_gun_bighit.inc ladders)
(define "robz_cf_rclass"
	{tags remove "cf_r3 cf_r2 cf_r1"}
	("robz_rgb_ge3" t(cf_r3))
	("robz_rgb_ge2" t(cf_r2))
	{if stuff "shell_minimum" {tags add "cf_r1"}
		else stuff "size_minimum" {tags add "cf_r1"}
		else stuff "cumulative_tiny" {tags add "cf_r1"}
	}
)
; robz_cf_out: the gun is black, out of the fight for good
(define "robz_cf_out"
	; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F1): tag cf_out in every branch, so the death call it makes passes the small HE hold
	;   (explosion and destroy_energy_overload overloads below); a gun already sent (cf_out) is not sent twice; a gun
	;   emptied by a held quiet wreck (nx_out, able exploded set, not destroyed) is wrecked again: robz_nx_burnout
	;   does nothing a second time. Was: destroyed / able exploded skipped, cf_out only on the explosion rows,
	;   burnout row without cf_out (its quiet wreck was held inside the window: an empty, undestroyed gun)
	{if tagged "destroyed"
		else tagged "cf_out"
		else tagged "nx_out"
		{tags add "cf_out"}
		{damage_report "body" "<c(FF1F00)>Gun Destroyed: Out Of Action<c(FFFFFF)>"}
		("robz_crash_wreck" args 0)
		else able "exploded"
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 2, H3): tag cf_out lets this explosion through the small HE hold (an AP
		;   burst opens the window, a shield hit is no direct hit, so the MG stayed with a black gun). Was: {call "explosion"} alone
		else tagged "cf_sw" {tags add "cf_out"} {call "explosion"}	; rule D: the explosion gate decides (HE load)
		else tagged "mgun_tripod" {tags add "cf_out"} {call "explosion"}
		else
		{tags add "cf_out"}
		{damage_report "body" "<c(FF1F00)>Gun Destroyed: Out Of Action<c(FFFFFF)>"}
		{tags remove "nx_ok"}	; a shell through the gun does not fire its ammunition: quiet even for a gun over the gate
		{call "robz_nx_burnout"}
	}
	{delay 1
		{tags remove "cf_out"}
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F1): a held quiet wreck sets able exploded too, so tag nx_out without destroyed is now a failure. Was: destroyed or able exploded passed
		{if tagged "destroyed"
			else tagged "nx_out"
			{con "ROBZ-ALERT robz_cf_out_failed: a gun with a black gun part was sent to its wreck but is neither destroyed nor exploded 1 s later, in cannon.inc robz_cf_out"}
			else able "exploded"
			else
			{con "ROBZ-ALERT robz_cf_out_failed: a gun with a black gun part was sent to its wreck but is neither destroyed nor exploded 1 s later, in cannon.inc robz_cf_out"}
		}
	}
)
; robz_cf_pc: a known shell pierced, its own burst raises no alert for 0.5 s (cannon review 3, F4)
(define "robz_cf_pc"
	{tags add "cf_pc"}
	{delay 0.5 {tags remove "cf_pc"}}
)
; robz_cf_black_watch: after a pierce or a blast, a black gun on a unit not destroyed is sent to its end (cannon review 3, F2)
(define "robz_cf_black_watch"
	{delay 0.1 {call "robz_cf_black"}}
	{if not tagged "cf_bl_w"
		{tags add "cf_bl_w"}
		{delay 3
			{tags remove "cf_bl_w"}
			{if destroyed "gun" 1
				{if tagged "destroyed"
					; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G4): the launcher quiet window is timed: rl_ckw lasts 8 s from the cook-off start (robz_rl_cook_try);
					;   a unit already sent to its end (cf_out) is left to robz_cf_out_failed. Was: else tagged "rl_cooked" (set for good)
					else tagged "rl_ckw"	; a launcher cook-off runs 7.5 s; robz_rl_wreck (robz_rocket_launchers.inc) then sends it to robz_cf_out
					else tagged "cf_out"
					else
					{con "ROBZ-ALERT robz_cf_black_live: the gun part is black but the unit is not destroyed 3 s after the hit (after the out window), in cannon.inc robz_cf_black_watch"}
				}
			}
		}
	}
)
(define "robz_cf_gun_kill"
	{components "gun" destroy}
	{damage_report "gun" "component/gun_destroyed"}
	{if destroyed "gun" 1
		("robz_cf_out")
		else
		{con "ROBZ-ALERT robz_cf_gun_kill_failed: a pierced gun part was set black but does not read black, no wreck, in cannon.inc robz_cf_gun_kill"}
	}
)
(define "robz_cf_gun_red"
	{components "gun" break}
	{damage_report "gun" "<c(FFFF00)>Shell Hit: Gun Damaged<c(FFFFFF)>"}
)
; robz_cf_gun_hit: rule A, a shell pierced the part gun
(define "robz_cf_gun_hit"
	{tags remove "rgb_d rgb_pend_t cf_t1 cf_t2"}	; this pierce takes the big-hit mark: robz_rgb_late does not roll it again
	("robz_cf_rclass")
	{if tagged "cf_r3" {tags add "cf_t1"}
		else tagged "cf_r2"
		{if tagged "rgs_s5" {tags add "cf_t2"}
			else tagged "rgs_s4" {tags add "cf_t2"}
			else {tags add "cf_t1"}
		}
		else tagged "cf_r1"
		{if tagged "rgs_s0" {tags add "cf_t1"}
			else tagged "rgs_s1" {tags add "cf_t1"}
			else {tags add "cf_t2"}
		}
		else tagged "rgs_s0" {tags add "cf_t1"}
	}
	{if tagged "rgs_s0"
		else tagged "rgs_s1"
		else tagged "rgs_s3"
		else tagged "rgs_s4"
		else tagged "rgs_s5"
		else
		{con "ROBZ-ALERT robz_cf_no_class: a shell pierced a gun that has no rgs_ class tag, read as the larger gun classes, in cannon.inc robz_cf_gun_hit"}
	}
	{if destroyed "gun" 1
		else tagged "cf_t1"
		{if rand 0.9 ("robz_cf_gun_kill")
			else work "gun" 1 ("robz_cf_gun_red")
		}
		else tagged "cf_t2"
		{if rand 0.5 ("robz_cf_gun_kill")
			else work "gun" 1 ("robz_cf_gun_red")
		}
		else work "gun" 1 ("robz_cf_gun_red")
		else broken "gun" 1 {if rand 0.5 ("robz_cf_gun_kill")}
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (review W2): alert robz_cf_gun_no_part removed, it could not fire (component gun is true
		;   only when the part exists, and work / broken / destroyed cover every state). Was: else {con robz_cf_gun_no_part}
	}
	{tags remove "cf_r3 cf_r2 cf_r1 cf_t1 cf_t2"}
)
; robz_cf_carr_hit: rule B, a shell pierced the carriage (part body or turret)
(define "robz_cf_carr_hit"
	("robz_cf_rclass")
	{if destroyed "gun" 1
		else work "gun" 1
		{if tagged "cf_r3" {if rand 0.5 ("robz_cf_gun_red")}
			else tagged "cf_r2" {if rand 0.5 ("robz_cf_gun_red")}
			else tagged "cf_r1" {if rand 0.5 ("robz_cf_gun_red")}
			else {if rand 0.3 ("robz_cf_gun_red")}
		}
	}
	{if tagged "cf_r3"
		{if broken "gun" 1 {if rand 0.3 ("robz_cf_gun_kill")}}
	}
	{tags remove "cf_r3 cf_r2 cf_r1"}
)
(define "robz_cf_gun_red_small"
	{components "gun" break}
	{damage_report "gun" "<c(FFFF00)>Bullet Hit: Gun Damaged<c(FFFFFF)>"}
)
; robz_cf_carr_small: a bullet or AT rifle round went through the carriage of a small gun (prop cannon_small: 20 to 50 mm guns, light howitzers, mortars)
; 2026-12-22 owner: "small cannons too resistant to very small AP". Real: sight, recoil gear, breech and laying gear sit behind 7 to 10 mm at most.
;   Chance per round that gets through [E]: AT rifle 0.3, heavy MG 0.15, rifle or MG AP 0.04; ball does nothing. The gun goes red (crew repairs it), never black.
;   Not for rocket launchers (robz_rl_on, robz_rl_cased: own count of hits), MG stands and light mortars (class g0: rgs_s0), fixed MG stands (gw_size_g0). Was: none
;   cf_small = the unit has the prop cannon_small (set on spawn in the second block cannon_small below; the test "tagged" does not see props)
(define "robz_cf_carr_small"
	{if tagged "robz_rl_on"
		else tagged "robz_rl_cased"
		else tagged "rgs_s0"
		else tagged "gw_size_g0"
		else tagged "cf_small"
		{if work "gun" 1
			{if stuff "ptr" {if rand 0.3 ("robz_cf_gun_red_small")}
				else stuff "ptr20" {if rand 0.3 ("robz_cf_gun_red_small")}
				else stuff "hmgun" {if rand 0.15 ("robz_cf_gun_red_small")}
				else stuff "bullet15" {if rand 0.15 ("robz_cf_gun_red_small")}
				else stuff "ap" {if rand 0.04 ("robz_cf_gun_red_small")}
				else stuff "inc" {if rand 0.04 ("robz_cf_gun_red_small")}
			}
		}
	}
)
; robz_cf_carr_once: one carriage roll per shell (a shell through several carriage volumes rolls once)
(define "robz_cf_carr_once"
	{if tagged "cf_ch"
		else
		{tags add "cf_ch"}
		{delay 0 {tags remove "cf_ch"}}
		; 2026-12-22 owner: "small cannons too resistant to very small AP": was ("robz_cf_carr_hit") alone
		{if stuff "bullet" ("robz_cf_carr_small")
			else stuff "ptr" ("robz_cf_carr_small")
			else stuff "ptr20" ("robz_cf_carr_small")
			else
			("robz_cf_carr_hit")
		}
	}
)
; robz_cf_pierce: pierce context, which rule
(define "robz_cf_pierce"
	{if tagged "destroyed"
		else able "exploded"
		; 2026-12-22 owner: "small cannons too resistant to very small AP": bullets and AT rifle rounds no longer stop here. The part gun keeps its own rows
		;   (nothing more here); through the carriage they roll robz_cf_carr_small. Was: else stuff "bullet", else stuff "ptr", else stuff "ptr20" (no effect at all)
		else stuff "fg"
		else stuff "throwable"
		else component "gun"
		{if stuff "bullet"
			else stuff "ptr"
			else stuff "ptr20"
			else tagged "cf_gh"	; one roll per shell: a shell through two volumes of the part gun rolls once
			else
			{tags add "cf_gh"}
			{delay 0 {tags remove "cf_gh"}}
			("robz_cf_gun_hit")
		}
		; rule C: wheels, trail legs, outriggers, supports (the volume list of damage_cannon_process_pierce)
		else volume "standl"
		else volume "standr"
		else volume "wheell"
		else volume "wheelr"
		else volume "wheell1"
		else volume "wheell2"
		else volume "wheell3"
		else volume "wheell4"
		else volume "wheelr1"
		else volume "wheelr2"
		else volume "wheelr3"
		else volume "wheelr4"
		else volume "standl1"
		else volume "standl2"
		else volume "standr1"
		else volume "standr2"
		else volume "stand_back"
		else volume "stand_front"
		else volume "wheel"
		else volume "standl1_1"
		else volume "standl2_1"
		else volume "standr1_1"
		else volume "standr2_1"
		else volume "standl1_a"
		else volume "standl2_a"
		else volume "standr1_a"
		else volume "standr2_a"
		else volume "support01"
		else volume "support02"
		else volume "support03"
		else volume "sup1"
		else volume "sup2"
		else volume "noga_l"
		else volume "noga_r"
		else volume "wheelleft"
		else volume "wheelright"
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": rule C review F3: part trail (trail legs with their own part) is rule C too
		else component "trail"
		else component "wheel"
		else component "body" ("robz_cf_carr_once")
		else component "turret" ("robz_cf_carr_once")
	}
)

; 2026-12-22 owner: "small cannons too resistant to very small AP": tag cf_small tells robz_cf_carr_small above that this is a small gun. Was: none
;   A block of its own down here on purpose: the blocks "cannon flak" and "mortar" have {on spawn overload}, which drops every spawn row
;   that stands before them, so a row in the first block cannon_small never ran on the 20 to 37 mm flak guns.
{"cannon_small"
	{on spawn
		{tags add "cf_small"}
	}
}

{"cannon"
	{on bullet_hit
		; rule E: the direct-hit mark, only for a strike on the gun, carriage or a shield
		{if stuff "bullet"
			else stuff "ptr"
			else stuff "ptr20"
			; rule E: a wheel, trail leg, outrigger or support is no direct hit
			else volume "standl"
			else volume "standr"
			else volume "wheell"
			else volume "wheelr"
			else volume "wheell1"
			else volume "wheell2"
			else volume "wheell3"
			else volume "wheell4"
			else volume "wheelr1"
			else volume "wheelr2"
			else volume "wheelr3"
			else volume "wheelr4"
			else volume "standl1"
			else volume "standl2"
			else volume "standr1"
			else volume "standr2"
			else volume "stand_back"
			else volume "stand_front"
			else volume "wheel"
			else volume "standl1_1"
			else volume "standl2_1"
			else volume "standr1_1"
			else volume "standr2_1"
			else volume "standl1_a"
			else volume "standl2_a"
			else volume "standr1_a"
			else volume "standr2_a"
			else volume "support01"
			else volume "support02"
			else volume "support03"
			else volume "sup1"
			else volume "sup2"
			else volume "noga_l"
			else volume "noga_r"
			else volume "wheelleft"
			else volume "wheelright"
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": rule C review F3: part trail is no direct hit either (rule E)
			else component "trail"
			else component "wheel"
			else component "gun" ("robz_cf_dh")
			else component "body" ("robz_cf_dh")
			else component "turret" ("robz_cf_dh")
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (rule E, coordinator decision 2026-12-11 for the owner rule shield, wheels and legs do not kill
			;   the gun): a small HE strike on a shield is no direct hit, so its burst is held like a near burst (gun red at
			;   most); an AP shell through the shield into the gun is still a gun hit (pierce, rule A). Was: the shield
			;   parts shield shieldl shieldr shieldb shieldbl shieldbr shield_left shield_right shield_front and volume
			;   shield each called robz_cf_dh
		}
		; flag 2: the big-hit mark of robz_gun_bighit_hits.inc for barrels not named gun (that block tests volume "gun")
		{if volume "gun"
			else component "gun"
			{tags remove "rgb_big"}
			("robz_rgb_size")
			{if tagged "rgb_big"
				{tags remove "rgb_big"}
				("robz_rgb_mark" k(t))
				; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): the late roll can set the gun black: robz_cf_black sends it to robz_cf_out. Was: {delay 0 ("robz_rgb_late")}
				{delay 0 ("robz_rgb_late") {call "robz_cf_black"}}
			}
		}
	}
	{on pierce
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 2, low): tag cf_pc for 0.5 s marks a shell that pierced, so its own burst raises no
		;   robz_cf_blast_unknown or robz_cf_near_burst_held (that alert was removed in review 4; cf_pc still quiets
		;   robz_cf_blast_unknown). Was: ("robz_cf_pierce") alone
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F4): cf_pc only for a known shell (no bullet); a round with no known tag keeps robz_cf_blast_unknown.
		;   Was: {tags add "cf_pc"} {delay 0.5 {tags remove "cf_pc"}} on every pierce
		{if stuff "bullet"
			else stuff "shell" ("robz_cf_pc")
			else stuff "gun" ("robz_cf_pc")
			else stuff "weapon" ("robz_cf_pc")
			else stuff "mrl" ("robz_cf_pc")
			else stuff "fg" ("robz_cf_pc")
		}
		("robz_cf_pierce")
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): a black gun on a unit not destroyed goes to robz_cf_out; alert robz_cf_black_live after 3 s. Was: none
		("robz_cf_black_watch")
	}
	{on blast_hit overload
		("robz_cf_sn_mark")
		{inherited}
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): as on pierce. Was: none
		("robz_cf_black_watch")
	}
	; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): robz_cf_black, called after every path that can set the gun black (robz_rb_again, robz_rgb_late,
	;   the AT rifle rows, the watch): a black gun ends the unit by robz_cf_out (rule D; it skips a unit already destroyed or sent).
	;   Only gun units have this event: tanks and cars are unchanged. Was: none
	{on "robz_cf_black"
		{if destroyed "gun" 1 ("robz_cf_out")}
	}
	{on "explosion" overload
		{if tagged "cf_sn"
			{if tagged "cf_dh" {inherited}
				; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 2, H3): a black gun sent to its end by robz_cf_out passes. Was: held
				else tagged "cf_out" {inherited}
				else tagged "sg_bh" {inherited}
				else tagged "sg_dh" {inherited}
				else tagged "bh_hit" {inherited}
				else ("robz_cf_held" w(explosion))
			}
			else
			{inherited}
		}
	}
	{on "destroy_energy_overload" overload
		{if tagged "cf_sn"
			{if tagged "cf_dh" {inherited}
				; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F1): the quiet wreck of a black gun sent by robz_cf_out passes. Was: held (empty, undestroyed gun)
				else tagged "cf_out" {inherited}
				else tagged "sg_bh" {inherited}
				else tagged "sg_dh" {inherited}
				else tagged "bh_hit" {inherited}
				else
				{tags remove "energy_overload"}
				("robz_cf_held" w(quiet_blast_wreck))
			}
			else
			{inherited}
		}
	}
}
