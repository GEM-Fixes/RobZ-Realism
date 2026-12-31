; safety_spall.inc: what an internal spall does to a tank (RobZ Realism). Shells that do NOT go through.
; Included in tank.inc, block {"tank"}, after safety_fire.inc and before safety_bighe.inc. Called from the define
;   damage_process_bullet_hit in tank.inc. Not run in the game: every number is an estimate [I], [T].
; GENERATED FILE: E:/RobZ Realism/build/offgame/spallgen/gen.js (seat numbers from the pierce rows of tank_light.inc,
;   tank_medium.inc and tank_heavy.inc). When a pierce_*__kill_* number there changes, make this file again.
;
; 2026-12-22 owner: "yes and do the spall plan, just do not break the other systems." (notes/robz-spalling-numbers.md, Proposal)
;   Was: no file. Each class row carried one flat seat chance for every hull place and plate, a second HE seat roll without
;   a spall, a knock-out lottery for HE and the old ammunition ladder (tank.inc, three copies by face).
;
; THE RULE
;   The CHANCE of a spall is not here: it stays in the class rows (hit_tank__inter_spall x face 0.7 / 1.0 / 1.2).
;   A spall does a FRACTION of what the same shell does when it goes through the same place of that tank.
;
;     fraction   = shell base x plate step, never above 0.55
;     shell base = AP by energy class   small .15    medium .25   big .35    very big .45
;                  HE by calibre        89 to 105 mm .25          114 mm and more .45
;     plate step = shell thinner than the plate .85, up to twice the plate 1, more 1.2   (real plate tags sgf_ sgs_ ...)
;
;   effect              when                                      chance
;   ------------------  ----------------------------------------  --------------------------------------------------
;   man killed          hull hit: hull seat row of the pierce     seat chance of the pierce row x fraction, each man
;                       turret hit: turret seat row               engine hit: nobody
;   ammunition fire     hull or turret hit, not AP small          chance of the penetration rule x fraction x 0.4
;   gun damaged         front of the turret or the mantlet        fraction x 0.25, can be repaired
;   turret stuck 30 s   turret hit, AP only                       fraction x 0.4
;   engine stalls 10 s  engine hit, AP only                       fraction x 0.4
;   shock               every spall                               time of the class row (crew_shock_time); a turret hit
;                                                                 stops the turret and the guns, not the driving
;   Burst inside the plate (HE 89 to 128 mm, tag sp_lodged): the crew row and the shock only, always, at the step 1.2.
;   149 mm HE: one crew roll per hit. A spall gives it here (mark sp_men), else safety_bighe.inc gives it; shock there.
;   A turret break of the same hit already rolled its crew (mark sp_tbrk, or a full turret pool wp_turret_10): no seats here.
;   Armoured cars: the old rows, unchanged (robz_spall_car).
;
; HOW IT ROLLS: a script cannot multiply by a tag, so two rolls follow each other. First the fraction, once for each man
;   and part (tags sp_k_*), then the chance of the pierce row for those that stay. Both must hit = the product.
;
; TAGS (entity tags, no flag; cleared by robz_spall_clear at each capture and 1 s later by robz_spall_watch in tank.inc)
;   sp_cap        one capture per shell      sp_pend sp_due  roll waits        sp_hit    the spall chance came true
;   sp_v_*        part hit                   sp_f_*          face              sp_c_*    class row (HE size or AP energy)
;   sp_b_*        shell base, percent        sp_s_*          calibre           sp_r_*    seat row
;   sp_t_*        shock seconds              sp_g_* sp_h_*   plate thicker than the calibre / than half of it
;   sp_q1 q2 q3   plate step                 sp_k_*          fraction roll hit sp_lodged burst inside the plate
;   sp_men        crew roll of a 149 mm hit done             sp_tbrk           turret broke in this hit (0.3 s)
;   sp_okp        kept: alert robz_spall_plate_missing given once
;
; ALERTS (ROBZ-ALERT on the console)
;   robz_spall_after_pierce     a roll runs although a pierce removed sp_pend in the same tick
;   robz_spall_no_class         the hit left no class tag or no face tag
;   robz_spall_wrong_volume     the hit part is not body, turret, mantlet or engine
;   robz_hew_lodged_no_half     a burst inside the plate has no face tag
;   robz_spall_no_seat_row      the shell has no known shell_* size tag: row shell_medium used
;   robz_spall_no_tank_class    the unit has no light, medium or heavy flag: medium seat rows used
;   robz_spall_plate_missing    the unit has no plate tag at all: plate step 1 used (once per unit)
;   robz_spall_no_shock_time    the class row has a shock time without a line here: 8 s used

; ---- all tags of one spall off (sp_cap, sp_tbrk and sp_okp live by their own rules) ----
(define "robz_spall_clear"
	{tags remove "sp_pend sp_due sp_hit sp_lodged sp_men sp_v_body sp_v_turret sp_v_engine sp_v_mant sp_v_ok"}
	{tags remove "sp_c_maximum sp_c_verybig sp_c_big sp_c_hv_verybig sp_c_hv_big sp_c_hv_medium sp_c_hv_small sp_c_fg sp_c_ok"}
	{tags remove "sp_f_front sp_f_back sp_f_left sp_f_right sp_f_top sp_f_bottom sp_f_ok"}
	{tags remove "sp_b_15 sp_b_25 sp_b_35 sp_b_45 sp_s_57 sp_s_76 sp_s_92 sp_s_122 sp_s_152"}
	{tags remove "sp_r_medium sp_r_medium_no_filler sp_r_medium_apcr sp_r_small sp_r_small_no_filler sp_r_small_apcr sp_r_big sp_r_big_no_filler sp_r_big_apcr sp_r_verybig sp_r_maximum"}
	{tags remove "sp_t_5 sp_t_6 sp_t_8 sp_t_9 sp_t_10 sp_t_11"}
	("robz_spall_scratch")
)
(define "robz_spall_scratch"
	{tags remove "sp_q1 sp_q2 sp_q3 sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_g_92 sp_h_92 sp_g_122 sp_h_122 sp_g_152 sp_h_152"}
	{tags remove "sp_k_driver sp_k_gunner sp_k_charger sp_k_commander sp_k_gunner2 sp_k_gunner1 sp_k_gunner3 sp_k_fire sp_k_gun sp_k_stick sp_k_stall"}
)

; ---- at the hit: what the roll needs later (a delay has no shell, part or side) ----
{on "robz_spall_capture"
	("robz_spall_clear")
	{tags add "sp_pend sp_due"}
	{if volume "mantlet" {tags add "sp_v_turret sp_v_mant sp_v_ok"}
		else volume "mantlet2" {tags add "sp_v_turret sp_v_mant sp_v_ok"}
		else volume "mantlet1" {if not volume "gun" {tags add "sp_v_turret sp_v_mant sp_v_ok"}}
		else volume "mantled" {tags add "sp_v_turret sp_v_mant sp_v_ok"}
		else volume "hole_man" {tags add "sp_v_turret sp_v_mant sp_v_ok"}
		else volume "body" {tags add "sp_v_body sp_v_ok"}
		else volume "turret" {tags add "sp_v_turret sp_v_ok"}
		else volume "engine" {tags add "sp_v_engine sp_v_ok"}
		else component "body" {tags add "sp_v_body sp_v_ok"}
		else component "turret" {tags add "sp_v_turret sp_v_ok"}
		else component "engine" {tags add "sp_v_engine sp_v_ok"}
	}
	; class row and shell base: HE by its size, AP by its energy (highvel_* tags)
	{if stuff "fg"
		{tags add "sp_c_fg"}
		{if stuff "shell_maximum" {tags add "sp_c_maximum sp_c_ok sp_b_45"}
			else stuff "shell_verybig" {tags add "sp_c_verybig sp_c_ok sp_b_45"}
			else stuff "shell_big" {tags add "sp_c_big sp_c_ok sp_b_25"}
		}
		else stuff "highvel_verybig" {tags add "sp_c_hv_verybig sp_c_ok sp_b_45"}
		else stuff "highvel_big" {tags add "sp_c_hv_big sp_c_ok sp_b_35"}
		else stuff "highvel_medium" {tags add "sp_c_hv_medium sp_c_ok sp_b_25"}
		else stuff "highvel_small" {tags add "sp_c_hv_small sp_c_ok sp_b_15"}
	}
	; seat row and calibre of this very shell
	{if stuff "shell_medium" {tags add "sp_r_medium sp_s_76"}
		else stuff "shell_medium_no_filler" {tags add "sp_r_medium_no_filler sp_s_76"}
		else stuff "shell_medium_apcr" {tags add "sp_r_medium_apcr sp_s_76"}
		else stuff "shell_small" {tags add "sp_r_small sp_s_57"}
		else stuff "shell_small_no_filler" {tags add "sp_r_small_no_filler sp_s_57"}
		else stuff "shell_small_apcr" {tags add "sp_r_small_apcr sp_s_57"}
		else stuff "shell_big" {tags add "sp_r_big sp_s_92"}
		else stuff "shell_big_no_filler" {tags add "sp_r_big_no_filler sp_s_92"}
		else stuff "shell_big_apcr" {tags add "sp_r_big_apcr sp_s_92"}
		else stuff "shell_verybig" {tags add "sp_r_verybig sp_s_122"}
		else stuff "shell_maximum" {tags add "sp_r_maximum sp_s_152"}
		else
		{con "ROBZ-ALERT robz_spall_no_seat_row: a shell in a spall row has no shell_small to shell_maximum tag, seat row shell_medium used, in safety_spall.inc robz_spall_capture"}
		{tags add "sp_r_medium sp_s_76"}
	}
	{if hit_side front {tags add "sp_f_front sp_f_ok"}
		else hit_side back {tags add "sp_f_back sp_f_ok"}
		else hit_side left {tags add "sp_f_left sp_f_ok"}
		else hit_side right {tags add "sp_f_right sp_f_ok"}
		else hit_side top {tags add "sp_f_top sp_f_ok"}
		else hit_side bottom {tags add "sp_f_bottom sp_f_ok"}
	}
	{call "robz_spall_watch"}
}

; ---- first in the delayed roll: alerts, and the burst inside the plate ----
; 2026-11-29 W4 (owner 14.2): an HE hit in band h or d (sg_hd of safety_pool.inc) with no pierce after it burst inside the plate.
{on "robz_spall_sort"
	{if tagged "pc_once" {con "ROBZ-ALERT robz_spall_after_pierce: a spall roll runs although a pierce removed sp_pend in the same tick, in safety_spall.inc robz_spall_sort"}}
	{if not tagged "sp_c_ok" {con "ROBZ-ALERT robz_spall_no_class: a spall roll has no class tag sp_c_*, add the class to robz_spall_capture, in safety_spall.inc robz_spall_sort"}
		else not tagged "sp_f_ok" {con "ROBZ-ALERT robz_spall_no_class: a spall roll has no face tag sp_f_*, the hit gave no side, in safety_spall.inc robz_spall_sort"}
	}
	{if not tagged "sp_v_ok" {con "ROBZ-ALERT robz_spall_wrong_volume: a spall roll runs for a volume outside body, turret, mantlet, engine, in safety_spall.inc robz_spall_sort"}}
	{if tagged "sp_c_fg" {if tagged "sg_hd"
		{tags add "sp_lodged"}
		{if not tagged "sp_f_ok" {con "ROBZ-ALERT robz_hew_lodged_no_half: a burst inside the plate has no face tag, in safety_spall.inc robz_spall_sort"}}
	}}
}

; ---- the plate at the place hit, as marks thicker than a calibre (sp_g_<mm>) and than half of it (sp_h_<mm>) ----
(define "robz_spall_plate"
	{if tagged "%t_5" {tags add "sp_px"}
		else tagged "%t_8" {tags add "sp_px"}
		else tagged "%t_10" {tags add "sp_px"}
		else tagged "%t_13" {tags add "sp_px"}
		else tagged "%t_16" {tags add "sp_px"}
		else tagged "%t_20" {tags add "sp_px"}
		else tagged "%t_25" {tags add "sp_px"}
		else tagged "%t_30" {tags add "sp_px sp_h_57"}
		else tagged "%t_35" {tags add "sp_px sp_h_57"}
		else tagged "%t_40" {tags add "sp_px sp_h_57 sp_h_76"}
		else tagged "%t_45" {tags add "sp_px sp_h_57 sp_h_76"}
		else tagged "%t_50" {tags add "sp_px sp_h_57 sp_h_76 sp_h_92"}
		else tagged "%t_60" {tags add "sp_px sp_g_57 sp_h_57 sp_h_76 sp_h_92"}
		else tagged "%t_70" {tags add "sp_px sp_g_57 sp_h_57 sp_h_76 sp_h_92 sp_h_122"}
		else tagged "%t_80" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_h_92 sp_h_122 sp_h_152"}
		else tagged "%t_90" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_h_92 sp_h_122 sp_h_152"}
		else tagged "%t_100" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_g_92 sp_h_92 sp_h_122 sp_h_152"}
		else tagged "%t_120" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_g_92 sp_h_92 sp_h_122 sp_h_152"}
		else tagged "%t_150" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_g_92 sp_h_92 sp_g_122 sp_h_122 sp_h_152"}
		else tagged "%t_180" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_g_92 sp_h_92 sp_g_122 sp_h_122 sp_g_152 sp_h_152"}
		else tagged "%t_220" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_g_92 sp_h_92 sp_g_122 sp_h_122 sp_g_152 sp_h_152"}
		else tagged "%t_260" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 sp_h_76 sp_g_92 sp_h_92 sp_g_122 sp_h_122 sp_g_152 sp_h_152"}
	}
)
; The places as in safety_pool.inc robz_wp_plate_pick: mantlet = turret front; roof and floor read the rear plate; sg_rf = on this
;   unit the hull label right is the nose; a unit with no turret tag (casemate) reads its hull plate, one with no side tag its rear plate.
(define "robz_spall_step"
	{if tagged "sp_v_mant" ("robz_spall_plate" t(sgtf))
		else tagged "sp_v_turret"
		{if tagged "sp_f_front" ("robz_spall_plate" t(sgtf))
			else tagged "sp_f_left" ("robz_spall_plate" t(sgts))
			else tagged "sp_f_right" ("robz_spall_plate" t(sgts))
			else ("robz_spall_plate" t(sgtr))
		}
	}
	{if not tagged "sp_px"
		{if tagged "sp_f_front" ("robz_spall_plate" t(sgf))
			else tagged "sp_f_left" ("robz_spall_plate" t(sgs))
			else tagged "sp_f_right" {if tagged "sg_rf" ("robz_spall_plate" t(sgf)) else ("robz_spall_plate" t(sgs))}
		}
	}
	{if not tagged "sp_px" ("robz_spall_plate" t(sgr))}
	{if tagged "sp_px"
		{if tagged "sp_s_57" {if tagged "sp_g_57" {tags add "sp_q1"} else tagged "sp_h_57" {tags add "sp_q2"} else {tags add "sp_q3"}}
			else tagged "sp_s_76" {if tagged "sp_g_76" {tags add "sp_q1"} else tagged "sp_h_76" {tags add "sp_q2"} else {tags add "sp_q3"}}
			else tagged "sp_s_92" {if tagged "sp_g_92" {tags add "sp_q1"} else tagged "sp_h_92" {tags add "sp_q2"} else {tags add "sp_q3"}}
			else tagged "sp_s_122" {if tagged "sp_g_122" {tags add "sp_q1"} else tagged "sp_h_122" {tags add "sp_q2"} else {tags add "sp_q3"}}
			else tagged "sp_s_152" {if tagged "sp_g_152" {tags add "sp_q1"} else tagged "sp_h_152" {tags add "sp_q2"} else {tags add "sp_q3"}}
		}
		else
		{tags add "sp_q2"}
		{if not tagged "sp_okp"
			{tags add "sp_okp"}
			{con "ROBZ-ALERT robz_spall_plate_missing: a unit has no plate tag sgf_ sgs_ sgr_ at the place hit, plate step 1 used, run the plate tagger on it, in safety_spall.inc robz_spall_step"}
		}
	}
)

; ---- the fraction: one roll for each man and each part ----
(define "robz_spall_frac"
	{if rand %f {tags add "sp_k_driver"}}
	{if rand %f {tags add "sp_k_gunner"}}
	{if rand %f {tags add "sp_k_charger"}}
	{if rand %f {tags add "sp_k_commander"}}
	{if rand %f {tags add "sp_k_gunner2"}}
	{if rand %f {tags add "sp_k_gunner1"}}
	{if rand %f {tags add "sp_k_gunner3"}}
	{if rand %f {tags add "sp_k_fire"}}
	{if rand %f {tags add "sp_k_gun"}}
	{if rand %f {tags add "sp_k_stick"}}
	{if rand %f {tags add "sp_k_stall"}}
)
(define "robz_spall_fraction"
	{if tagged "sp_b_15"
		{if tagged "sp_q1" ("robz_spall_frac" f(0.1275)) else tagged "sp_q2" ("robz_spall_frac" f(0.15)) else ("robz_spall_frac" f(0.18))}	; base .15 x 0.85 / 1 / 1.2
		else tagged "sp_b_25"
		{if tagged "sp_q1" ("robz_spall_frac" f(0.2125)) else tagged "sp_q2" ("robz_spall_frac" f(0.25)) else ("robz_spall_frac" f(0.3))}	; base .25 x 0.85 / 1 / 1.2
		else tagged "sp_b_35"
		{if tagged "sp_q1" ("robz_spall_frac" f(0.2975)) else tagged "sp_q2" ("robz_spall_frac" f(0.35)) else ("robz_spall_frac" f(0.42))}	; base .35 x 0.85 / 1 / 1.2
		else tagged "sp_b_45"
		{if tagged "sp_q1" ("robz_spall_frac" f(0.3825)) else tagged "sp_q2" ("robz_spall_frac" f(0.45)) else ("robz_spall_frac" f(0.54))}	; base .45 x 0.85 / 1 / 1.2
	}
)

; ---- the crew: the seat chances of the pierce row of the same shell, tank class and place ----
;   d driver, g gunner, l loader (charger), c commander, s second gunner (gunner2)
; robz_crew_more, 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically":
;   the seats gunner1 and gunner3 (6th and 7th man of a large crew, hull gunner of the Hetzer, StuG III G, Turan, Panther D ...) roll
;   at the chance of gunner2 in every crew row: this file, safety_pool, safety_open, safety_open_inside, tank.inc,
;   general_scripts_defines, robz_mine, robz_nearmiss, robz_nearwear. Was: no row named them, so those men were never hit.
(define "robz_spall_seats"
	{if tagged "sp_k_driver" {if rand %d {kill_crew "driver"}}}
	{if tagged "sp_k_gunner" {if rand %g {kill_crew "gunner"}}}
	{if tagged "sp_k_charger" {if rand %l {kill_crew "charger"}}}
	{if tagged "sp_k_commander" {if rand %c {kill_crew "commander"}}}
	{if tagged "sp_k_gunner2" {if rand %s {kill_crew "gunner2"}}}
	{if tagged "sp_k_gunner1" {if rand %s {kill_crew "gunner1"}}}
	{if tagged "sp_k_gunner3" {if rand %s {kill_crew "gunner3"}}}
)
(define "robz_spall_light_body"
	{if   tagged "sp_r_medium"            ("robz_spall_seats" d(1)     g(0.2)   l(0.35)  c(0.2)   s(0.2))
		else tagged "sp_r_medium_no_filler"  ("robz_spall_seats" d(0.75)  g(0.15)  l(0.2)   c(0.15)  s(0.15))
		else tagged "sp_r_medium_apcr"       ("robz_spall_seats" d(1)     g(0.2)   l(0.3)   c(0.2)   s(0.2))
		else tagged "sp_r_small"             ("robz_spall_seats" d(1)     g(0.15)  l(0.3)   c(0.15)  s(0.15))
		else tagged "sp_r_small_no_filler"   ("robz_spall_seats" d(1)     g(0.15)  l(0.3)   c(0.15)  s(0.15))
		else tagged "sp_r_small_apcr"        ("robz_spall_seats" d(1)     g(0.15)  l(0.3)   c(0.15)  s(0.15))
		else tagged "sp_r_big"               ("robz_spall_seats" d(1)     g(0.25)  l(0.4)   c(0.25)  s(0.25))
		else tagged "sp_r_big_no_filler"     ("robz_spall_seats" d(0.75)  g(0.19)  l(0.23)  c(0.19)  s(0.19))
		else tagged "sp_r_big_apcr"          ("robz_spall_seats" d(1)     g(0.45)  l(0.45)  c(0.4)   s(0.75))
		else tagged "sp_r_verybig"           ("robz_spall_seats" d(1)     g(0.3)   l(0.45)  c(0.3)   s(0.3))
		else tagged "sp_r_maximum"           ("robz_spall_seats" d(1)     g(0.35)  l(0.5)   c(0.35)  s(0.35))
	}
)
(define "robz_spall_light_turret"
	{if   tagged "sp_r_medium"            ("robz_spall_seats" d(0.2)   g(1)     l(0.2)   c(0.35)  s(0.35))
		else tagged "sp_r_medium_no_filler"  ("robz_spall_seats" d(0.15)  g(0.9)   l(0.15)  c(0.2)   s(0.2))
		else tagged "sp_r_medium_apcr"       ("robz_spall_seats" d(0.2)   g(1)     l(0.2)   c(0.35)  s(0.35))
		else tagged "sp_r_small"             ("robz_spall_seats" d(0.15)  g(1)     l(0.15)  c(0.3)   s(0.3))
		else tagged "sp_r_small_no_filler"   ("robz_spall_seats" d(0.15)  g(1)     l(0.15)  c(0.3)   s(0.3))
		else tagged "sp_r_small_apcr"        ("robz_spall_seats" d(0.15)  g(1)     l(0.15)  c(0.3)   s(0.3))
		else tagged "sp_r_big"               ("robz_spall_seats" d(0.25)  g(1)     l(0.25)  c(0.4)   s(0.4))
		else tagged "sp_r_big_no_filler"     ("robz_spall_seats" d(0.19)  g(0.9)   l(0.19)  c(0.23)  s(0.23))
		else tagged "sp_r_big_apcr"          ("robz_spall_seats" d(0.45)  g(1)     l(0.75)  c(0.65)  s(0.45))
		else tagged "sp_r_verybig"           ("robz_spall_seats" d(0.3)   g(1)     l(0.3)   c(0.45)  s(0.45))
		else tagged "sp_r_maximum"           ("robz_spall_seats" d(0.35)  g(1)     l(0.35)  c(0.5)   s(0.5))
	}
)
(define "robz_spall_medium_body"
	{if   tagged "sp_r_medium"            ("robz_spall_seats" d(1)     g(0.2)   l(0.3)   c(0.2)   s(0.2))
		else tagged "sp_r_medium_no_filler"  ("robz_spall_seats" d(0.9)   g(0.15)  l(0.25)  c(0.15)  s(0.15))
		else tagged "sp_r_medium_apcr"       ("robz_spall_seats" d(0.8)   g(0.1)   l(0.2)   c(0.1)   s(0.1))
		else tagged "sp_r_small"             ("robz_spall_seats" d(1)     g(0.15)  l(0.25)  c(0.15)  s(0.15))
		else tagged "sp_r_small_no_filler"   ("robz_spall_seats" d(1)     g(0.15)  l(0.25)  c(0.15)  s(0.15))
		else tagged "sp_r_small_apcr"        ("robz_spall_seats" d(1)     g(0.15)  l(0.25)  c(0.15)  s(0.15))
		else tagged "sp_r_big"               ("robz_spall_seats" d(1)     g(0.25)  l(0.35)  c(0.25)  s(0.25))
		else tagged "sp_r_big_no_filler"     ("robz_spall_seats" d(0.9)   g(0.19)  l(0.29)  c(0.19)  s(0.19))
		else tagged "sp_r_big_apcr"          ("robz_spall_seats" d(0.8)   g(0.15)  l(0.25)  c(0.15)  s(0.15))
		else tagged "sp_r_verybig"           ("robz_spall_seats" d(1)     g(0.3)   l(0.4)   c(0.3)   s(0.3))
		else tagged "sp_r_maximum"           ("robz_spall_seats" d(1)     g(0.35)  l(0.45)  c(0.35)  s(0.35))
	}
)
(define "robz_spall_medium_turret"
	{if   tagged "sp_r_medium"            ("robz_spall_seats" d(0.2)   g(1)     l(0.2)   c(0.3)   s(0.3))
		else tagged "sp_r_medium_no_filler"  ("robz_spall_seats" d(0.15)  g(0.9)   l(0.15)  c(0.25)  s(0.25))
		else tagged "sp_r_medium_apcr"       ("robz_spall_seats" d(0.1)   g(0.8)   l(0.1)   c(0.2)   s(0.2))
		else tagged "sp_r_small"             ("robz_spall_seats" d(0.15)  g(1)     l(0.15)  c(0.25)  s(0.25))
		else tagged "sp_r_small_no_filler"   ("robz_spall_seats" d(0.15)  g(1)     l(0.15)  c(0.25)  s(0.25))
		else tagged "sp_r_small_apcr"        ("robz_spall_seats" d(0.15)  g(1)     l(0.15)  c(0.25)  s(0.25))
		else tagged "sp_r_big"               ("robz_spall_seats" d(0.25)  g(1)     l(0.25)  c(0.35)  s(0.35))
		else tagged "sp_r_big_no_filler"     ("robz_spall_seats" d(0.19)  g(0.9)   l(0.19)  c(0.29)  s(0.29))
		else tagged "sp_r_big_apcr"          ("robz_spall_seats" d(0.15)  g(0.8)   l(0.15)  c(0.25)  s(0.25))
		else tagged "sp_r_verybig"           ("robz_spall_seats" d(0.3)   g(1)     l(0.3)   c(0.4)   s(0.4))
		else tagged "sp_r_maximum"           ("robz_spall_seats" d(0.35)  g(1)     l(0.35)  c(0.45)  s(0.45))
	}
)
(define "robz_spall_heavy_body"
	{if   tagged "sp_r_medium"            ("robz_spall_seats" d(1)     g(0.2)   l(0.25)  c(0.2)   s(0.2))
		else tagged "sp_r_medium_no_filler"  ("robz_spall_seats" d(0.9)   g(0.15)  l(0.2)   c(0.15)  s(0.15))
		else tagged "sp_r_medium_apcr"       ("robz_spall_seats" d(0.8)   g(0.1)   l(0.15)  c(0.1)   s(0.1))
		else tagged "sp_r_small"             ("robz_spall_seats" d(0.8)   g(0.15)  l(0.2)   c(0.15)  s(0.15))
		else tagged "sp_r_small_no_filler"   ("robz_spall_seats" d(0.8)   g(0.15)  l(0.2)   c(0.15)  s(0.15))
		else tagged "sp_r_small_apcr"        ("robz_spall_seats" d(0.8)   g(0.15)  l(0.2)   c(0.15)  s(0.15))
		else tagged "sp_r_big"               ("robz_spall_seats" d(1)     g(0.25)  l(0.3)   c(0.25)  s(0.25))
		else tagged "sp_r_big_no_filler"     ("robz_spall_seats" d(0.9)   g(0.19)  l(0.24)  c(0.19)  s(0.19))
		else tagged "sp_r_big_apcr"          ("robz_spall_seats" d(0.8)   g(0.15)  l(0.2)   c(0.15)  s(0.15))
		else tagged "sp_r_verybig"           ("robz_spall_seats" d(1)     g(0.3)   l(0.35)  c(0.3)   s(0.3))
		else tagged "sp_r_maximum"           ("robz_spall_seats" d(1)     g(0.35)  l(0.4)   c(0.35)  s(0.35))
	}
)
(define "robz_spall_heavy_turret"
	{if   tagged "sp_r_medium"            ("robz_spall_seats" d(0.2)   g(1)     l(0.2)   c(0.25)  s(0.25))
		else tagged "sp_r_medium_no_filler"  ("robz_spall_seats" d(0.15)  g(0.9)   l(0.15)  c(0.2)   s(0.2))
		else tagged "sp_r_medium_apcr"       ("robz_spall_seats" d(0.1)   g(0.8)   l(0.1)   c(0.15)  s(0.15))
		else tagged "sp_r_small"             ("robz_spall_seats" d(0.15)  g(0.8)   l(0.15)  c(0.3)   s(0.2))
		else tagged "sp_r_small_no_filler"   ("robz_spall_seats" d(0.15)  g(0.8)   l(0.15)  c(0.3)   s(0.2))
		else tagged "sp_r_small_apcr"        ("robz_spall_seats" d(0.15)  g(0.8)   l(0.15)  c(0.3)   s(0.2))
		else tagged "sp_r_big"               ("robz_spall_seats" d(0.25)  g(1)     l(0.25)  c(0.3)   s(0.3))
		else tagged "sp_r_big_no_filler"     ("robz_spall_seats" d(0.19)  g(0.9)   l(0.19)  c(0.24)  s(0.24))
		else tagged "sp_r_big_apcr"          ("robz_spall_seats" d(0.15)  g(0.8)   l(0.15)  c(0.2)   s(0.2))
		else tagged "sp_r_verybig"           ("robz_spall_seats" d(0.3)   g(1)     l(0.3)   c(0.35)  s(0.35))
		else tagged "sp_r_maximum"           ("robz_spall_seats" d(0.35)  g(1)     l(0.35)  c(0.4)   s(0.4))
	}
)
(define "robz_spall_crew"
	{if tagged "sp_v_turret"
		{if "light_tank" ("robz_spall_light_turret")
			else "medium_tank" ("robz_spall_medium_turret")
			else "heavy_tank" ("robz_spall_heavy_turret")
			else "super_heavy_tank" ("robz_spall_heavy_turret")
			else
			{con "ROBZ-ALERT robz_spall_no_tank_class: a spall on a unit with no light, medium or heavy tank flag, medium seat rows used, in safety_spall.inc robz_spall_crew"}
			("robz_spall_medium_turret")
		}
		else
		{if "light_tank" ("robz_spall_light_body")
			else "medium_tank" ("robz_spall_medium_body")
			else "heavy_tank" ("robz_spall_heavy_body")
			else "super_heavy_tank" ("robz_spall_heavy_body")
			else
			{con "ROBZ-ALERT robz_spall_no_tank_class: a spall on a unit with no light, medium or heavy tank flag, medium seat rows used, in safety_spall.inc robz_spall_crew"}
			("robz_spall_medium_body")
		}
	}
)

; ---- ammunition fire: the penetration rule (zones, load; safety_fire.inc) after the fraction and the share ----
(define "robz_spall_fire"
	{if tagged "sp_k_fire" {if rand 0.4 {if not tagged "fr_ammo"
		("robz_fire_tags")
		("robz_fire_fill_class")
		{if tagged "fb_any"
			{if tagged "sp_v_turret" ("robz_fire_spall_face_turret") else ("robz_fire_spall_face_body")}
			{if tagged "fz_go" ("robz_fire_ammo_roll")}
			{tags remove "fz_go fb_a fb_b fb_c fb_d fb_e fb_any"}
		}
	}}}
)
; ---- gun, turret, engine: the handlers of the wear system (safety_modules.inc, robz_crash.inc), no second ones ----
(define "robz_spall_parts"
	{if tagged "sp_v_engine"
		{if tagged "sp_k_stall" {if not tagged "sp_c_fg" {if rand 0.4
			{if work "engine" 1 {if work "mover" {if not tagged "robz_stall"
				{damage_report "engine" "<c(FFFF00)>Engine stalled<c(FFFFFF)>"}
				("robz_engine_stall" args 10)
			}}}
		}}}
		else
		{if not tagged "sp_c_hv_small" ("robz_spall_fire")}
		{if tagged "sp_v_turret"
			{if tagged "sp_v_mant" {tags add "sp_px"} else tagged "sp_f_front" {tags add "sp_px"} else {tags remove "sp_px"}}	; sp_px used again: front of the turret
			{if tagged "sp_px" {if tagged "sp_k_gun" {if rand 0.25 {if work "gun" 1
				{components "gun" break}
				{damage_report "gun" "component/gun_broken"}
			}}}}
			{if tagged "sp_k_stick" {if not tagged "sp_c_fg" {if rand 0.4 {if work "turret_drive" 1 ("robz_mod_turret_stick")}}}}
		}
	}
)

; ---- shock: the time of the class row (tag sp_t_<seconds>) ----
(define "robz_spall_shock_by"
	{if tagged "sp_v_turret" ("crew_shock_turret" crew_shock_time(%0)) else ("crew_shock_spall" crew_shock_time(%0))}
)
(define "robz_spall_shock"
	{if tagged "sp_t_5" ("robz_spall_shock_by" args 5)
		else tagged "sp_t_6" ("robz_spall_shock_by" args 6)
		else tagged "sp_t_8" ("robz_spall_shock_by" args 8)
		else tagged "sp_t_9" ("robz_spall_shock_by" args 9)
		else tagged "sp_t_10" ("robz_spall_shock_by" args 10)
		else
		{con "ROBZ-ALERT robz_spall_no_shock_time: a class row has a crew_shock_time without a line in safety_spall.inc robz_spall_shock, 8 s used"}
		{tags add "sp_t_8"}
		("robz_spall_shock_by" args 8)
	}
)

; ---- the spall ----
{on "robz_spall_off" ("robz_spall_clear")}
{on "robz_spall_effect"
	{if not tagged "sp_lodged" {damage_report "spall" "Internal spalling"}}
	("robz_spall_scratch")
	{if tagged "sp_lodged" {tags add "sp_q3"} else ("robz_spall_step")}
	("robz_spall_fraction")
	; nobody at the engine; a turret break or a full turret pool of this hit already rolled the crew
	{if tagged "sp_v_engine" else tagged "sp_tbrk" else tagged "wp_turret_10" else ("robz_spall_crew")}
	{if tagged "sp_c_maximum" {tags add "sp_men"}}	; safety_bighe.inc: no second crew roll
	{if not tagged "sp_lodged" {if not tagged "destroyed" ("robz_spall_parts")}}
	{if not tagged "sp_c_maximum" ("robz_spall_shock")}	; 149 mm HE: safety_bighe.inc gave its own, longer one
	("robz_spall_scratch")
	{tags remove "sp_hit"}
}

; ---- armoured cars: the rows of before 2026-12-22, unchanged (values of tank_armoredcar.inc) ----
;   the old rows by class were the same for no class and for light: old ammunition ladder with 250.
(define "robz_spall_car"
	{if tagged "sp_c_maximum"
		else tagged "sp_c_fg"
		{if rand (* %kill_charger 0.7) {kill_crew "charger"}}
		{if rand (* %kill_gunner 0.7) {kill_crew "gunner"}}
		{if rand (* %kill_driver 0.7) {kill_crew "driver"}}
		{if rand (* %kill_commander 0.7) {kill_crew "commander"}}
		{if rand (* %kill_gunner2 0.7) {kill_crew "gunner2"}}
		{if rand (* %kill_gunner2 0.7) {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
		{if rand (* %kill_gunner2 0.7) {kill_crew "gunner3"}}
	}
	{if tagged "sp_hit"
		{tags remove "sp_hit"}
		{damage_report "spall" "Internal spalling"}
		{if rand %kill_charger {kill_crew "charger"}}
		{if rand %kill_gunner {kill_crew "gunner"}}
		{if rand %kill_driver {kill_crew "driver"}}
		{if rand %kill_commander {kill_crew "commander"}}
		{if rand %kill_gunner2 {kill_crew "gunner2"}}
		{if rand %kill_gunner2 {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
		{if rand %kill_gunner2 {kill_crew "gunner3"}}
		{if "ammo_cooked"
			{if rand %ammo_fire
				{tags remove "ammo_overload"}
				{tags remove "ammo_normal_load"}
				{call "explosion"}
			}
		}
		("crew_shock" crew_shock_time(%shock))
		("ammunition_loads_spall" rand(%ammo_fire) ammo(250))
		{if tagged "sp_c_fg"
			{if tagged "sp_c_maximum"
				else rand (* %spall 0.3)
				{if not "internal_damage"
					{set "internal_damage" 1}
					{reset_manual_control}
					{able select 0}
					{able repaired 0}
					{call "notify_break"}
					{tags add "destroyed"}
					("robz_end_ko")
					{delay 3 1
						{call "engine stop view"}
						{crew_emit}
						{delay 2 {crew_emit}}
						{delay 4 {crew_emit}}
						{delay 6 {crew_emit}}
						{delay 7 {call "mp_destroy"}}
					}
				}
			}
		}
	}
)
