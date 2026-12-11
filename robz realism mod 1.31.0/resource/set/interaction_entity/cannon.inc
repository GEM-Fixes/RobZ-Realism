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
			else volume "gun"
			; 2026-12-05 owner: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause a chance for the gun to be destroyed permanetly" (job gunrocket): the destroy roll now needs the unit tag robz_gun_bighit (robz_gun_bighit.inc, same chance);
			;   was: the destroy roll of the row value x 0.5 on every pierce of the towed barrel, tagged or not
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
			{if rand %pierce_turret__gun_brake
				; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken gun pierced again: 0.5 destroy (robz_redblack.inc).
				;   Was: {components "gun" break} alone.
				{if broken "gun" 1 ("robz_rb" p(gun) k(0.5) r(gun_destroyed)) else {components "gun" break}}
			}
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
		("robz_rb_again")
		{call "do_armor_break"}
	}
	{on "do_armor_break"
		{if name "blast"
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
		{if volume "wheel"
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
		{if effector "tow_checker"
			{unlink_trailer}
		}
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
	{on pierce
		{if stuff "shell"
			{call "explosion"}
		}
		{if stuff "zenite"
			{call "explosion"}
		}
	}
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
	{on pierce
		{if stuff "shell"
			{call "explosion"}
		}
		{if stuff "zenite"
			{call "explosion"}
		}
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
	{on break
		{if component "shield"
			{call "explosion"}
		}
	}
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
		{add_view	"smoke_zenite"		"smkafire"	"Foresight1"}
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
					{weapon_work "gun" 1}
					{tags remove "burst_stop"}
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
		{link_sound "rotate_turret" "turret.flak"}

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
	{on "spawn_shellhole"
		{if "big_explosion"
			{spawn "crater_extra_big" "basis" terrain_texmod}
			{spawn "shellhole_big_dead" "basis"}
		}
	}
	{on blast
		{if volume "body"
			{if min_energy 4
				{delay 0.1
					{call "explosion"}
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
					{weapon_work "gun" 1}
					{tags remove "burst_stop"}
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
		("robz_gun_spawn")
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
		("robz_gun_spawn")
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
		("robz_gun_spawn")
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
		("robz_gun_spawn")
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
		("robz_gun_spawn")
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
		("robz_gun_spawn")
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
		("robz_gw_size_check")
		{tags add "gw_size_g0"}
	}
}
{"robz_gun_wear_g1"
	{on spawn
		("robz_gw_size_check")
		{tags add "gw_size_g1"}
	}
}
{"robz_gun_wear_g2"
	{on spawn
		("robz_gw_size_check")
		{tags add "gw_size_g2"}
	}
}
{"robz_gun_wear_g3"
	{on spawn
		("robz_gw_size_check")
		{tags add "gw_size_g3"}
	}
}
{"robz_gun_wear_g4"
	{on spawn
		("robz_gw_size_check")
		{tags add "gw_size_g4"}
	}
}
