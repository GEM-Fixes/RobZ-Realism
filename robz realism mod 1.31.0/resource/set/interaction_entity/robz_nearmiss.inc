; =====================================================================================================================
; robz_nearmiss.inc - near misses of super large HE (203+ class) and the 150 class: extensive damage, never a wreck
; =====================================================================================================================
; 2026-12-10 owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not
;   cause them to explode or get wrecked immeidatly. Be realistic"
; 2026-12-10 owner: "Double the chart numbers for the remote HE kills" (the distance table below is the chart x 2).
; 2026-12-10 owner: "Every component should have its own wear pool" and "The plan factors in combined wear from
;   multiple different blast sizes yes?" (yes: the 203 and the 150 class add into the same pools).
; Plan: notes/robz-heavy-he-mines-shrapnel-plan.md point 2. Build note: notes/robz-heavy-he-build-H.md (worker H).
; New file, was: none. Holds the defines of the near-miss rule (burst mark, bands, window end) and the LOW block
;   {"vehicle"} (direct-hit mark). entity.set: (include "robz_nearmiss.inc") right after (include "vehicle.inc"):
;   defines before every caller. The gate, the rolls and the wreck guards are in robz_nearmiss_cap.inc (after
;   cannon.inc, above every vehicle block). Every number [I]; nothing here has run in the game [T].
; 2026-12-11 owner: "The near misses do sound harsh. It should be more by chance of degredation" (round 2): the
;   sure class effects and sure pool steps are gone; each near miss rolls a chance of degradation per component
;   (table in robz_nearmiss_cap.inc). Was: the effect table and pool steps of 2026-12-10 (see the build note).
;
; ---- what the player sees ------------------------------------------------------------------------------------------
;   A shell that bursts beside a vehicle (not on it) never blows it up and never wrecks it at once.
;   2026-12-22 (job sumfix): every shell from 75 mm up, trucks too. Was: the 203+ and 150 class.
;   Each near miss may degrade engine, tracks or wheels, turret, gun, cab, shield (worn, red, black) by chance; the
;   chance falls with distance (band) and is higher for the 203 class. Repeated near misses can knock a vehicle out
;   (quietly, no explosion): common for trucks and towed guns, uncommon for light armour, rare for tanks.
;
; ---- TUNING BLOCK [I] (bands here; chances in robz_nearmiss_cap.inc) -----------------------------------------------
;   Distances (chart x 2, scaled by charge: 203 B-4 25 kg = 1, 150 class 6 kg = 0.41):
;     class   truck   light armour K   tank M   tank K
;     c3      3.70    1.45             1.72     0.92    m
;     c2      2.30    0.90             1.07     0.57    m
;   Bands by the blast energy at the first volume (min_energy is strictly greater). A burst has up to 4 layers;
;   "two layers over 1.5" happens only inside the core (fg_maximum core 0 to 2.5 m, fg_heavy 0 to 2 m):
;     band  c3 (E0 24.1)                      c2 (E0 14)                        test
;     k1    core over 15    (0 to 0.94 m)      core over 9   (0 to 0.71 m)       nm_l2 + nm_e15 / nm_e9
;     k2    core over 11    (0.94 to 1.36 m)   core over 5   (0.71 to 1.29 m)    nm_l2 + nm_e11 / nm_e5
;     k3    rest of core    (1.36 to 2.34 m)   rest of core  (1.29 to 1.79 m)    nm_l2
;     close one layer > 1.5 (2.34 to 11.5 m)   one layer > 1.5 (1.79 to 5.7 m)   nm_l1 (nm_e10: c3 under 7.6 m)
;   Window: 1.2 s from the last layer (G rolls 0.5 s after the last part; the front crosses 7 m in 0.5 s).
;
; ---- one burst, one roll (overlap with robz_frag.inc, worker G) ----------------------------------------------------
;   A core burst (nm_l2) adds rf_t0 and rf_g0: the fragment track and fittings tables of robz_frag.inc then skip
;   that burst (their "core or direct hit: no roll" row). The close band rolls in both files, on other parts (G:
;   track, gun; here: wheels, engine, whole-vehicle K of a truck). rf_t0 / rf_g0 are removed by the roll of G, or here at
;   the window end when no G roll is pending (rf_on not set).
;
; ---- tags (entity tags) --------------------------------------------------------------------------------------------
;   rz_nm      near-miss window open: the wreck guards of robz_nearmiss_cap.inc and the caps in car.inc,
;              cannon.inc, tank/general_scripts_defines.inc hold
;   rz_nm_1    this vehicle had a near miss before (permanent): later near misses may knock out quietly
;   rz_nm_kb   a knock-out or explosion was held in this window: the full pool steps back one at the window end
;   rz_dh      direct-hit mark (0.2 s), set by bullet_hit / pierce of a shell (here and worker E); sg_bh, sg_dh of
;              safety_pool.inc and bh_hit of safety_bighe.inc (robz_bighe_direct) count too. A burst seen with one of
;              them is not a near miss (nm_dh): a direct 149+ hit never also runs the near-miss rule.
;   nm_d1 nm_d0  class 105 to 128 mm, class below it (2026-12-22 (job sumfix)); nm_f0..nm_f3 class of one layer
;   nm_on nm_dh nm_c2 nm_c3 nm_l1 nm_l2 nm_e15 nm_e11 nm_e10 nm_e9 nm_e5 nm_k1 nm_k2 nm_k3 nm_cl nm_gk   scratch
;
; ---- classes of shells without a gun class tag ----------------------------------------------------------------------
;   robz_frag_class (robz_frag.inc, worker G): no gun tag = by energy: over 17.5 at the vehicle = c3, over 10.6 = c2,
;   with alert robz_he_class_by_energy. Aircraft bombs (vanilla bomb_dropper, air_bomb E 25, il2 bomb E 20) land in
;   c3 inside their core. The Goliath charge has its own rule, robz_nm_goliath (2026-12-22). Layers under 10.6 of such a burst are not seen
;   as a near miss until a layer over 10.6 arrives (order of layers [T]).
;
; ---- alerts --------------------------------------------------------------------------------------------------------
; ALERT robz_nm_wreck_blocked: a near-miss window held an explosion, a quiet wreck or a pool knock-out (named in the
;   text). The vehicle stays alive with its damage; a full pool steps back one. Costs one tag test per death call.
; ALERT robz_nm_band_gap: a classed near-miss burst ended with no band (no layer over 1.5): nothing applied. Normal
;   for far bursts; said only when a layer over 1.5 was marked but the band chain found none (should never run).
; ALERT robz_nm_family_unknown: robz_nm_apply ran on a vehicle with none of the blocks car, tank, cannon of
;   robz_nearmiss_cap.inc (no handler set nm_ok): the burst did nothing.
; ALERT robz_nm_pool_stuck: the step back found a full pool tag it could not lower.
; =====================================================================================================================

; robz_nm_dh: direct-hit mark for 0.2 s, first line of bullet_hit and pierce of the low block below. Shells only.
(define "robz_nm_dh"
	{if stuff "bullet"
		else stuff "shell"
		{tags add "rz_dh"}
		; 2026-12-22 (job sumfix): a real hit ends an open near-miss window, so its kill is not held; a small HE hit (20 to 57 mm) does not. Was: the kill was held
		{if not stuff "size_minimum" {tags remove "rz_nm"} else not stuff "fg" {tags remove "rz_nm"}}
		{delay 0.2 {tags remove "rz_dh"}}
	}
)

; robz_nm_mark: a layer of a classed (c3, c2) burst that is not a direct hit. Opens the window, counts the layers
;   over 1.5 and marks the highest energy.
(define "robz_nm_mark"
	{if tagged "nm_tw" {tags add "nm_s2"}}	; 2026-12-22: a track was reached 0.08 s ago or longer: this is another shell in the same window
	{tags add "rz_nm nm_on"}
	{if min_energy 1.5 {if tagged "nm_l1" {tags add "nm_l2"} else {tags add "nm_l1"}}}
	{if min_energy 15 {tags add "nm_e15"}}
	{if min_energy 11 {tags add "nm_e11"}}
	{if min_energy 10 {tags add "nm_e10"}}
	{if min_energy 9 {tags add "nm_e9"}}
	{if min_energy 5 {tags add "nm_e5"}}
	{if tagged "nm_l2" {tags add "rf_t0 rf_g0"}}	; core: robz_frag.inc skips its track and fittings roll
)

(define "robz_sc_set"	; used by robz_sc_mark below
	{tags add "sc_ct"}
	{delay 0.3 {tags remove "sc_ct"}}
)
; robz_nm_goliath: one layer of the Goliath charge, 100 kg (stuff goliath = file name of reactive/goliath.ammo).
; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine".
;   Was: a near miss at every distance, so the first Goliath never killed.
;   Energy at the vehicle, layers of goliath.ammo:
;     20 and up   (to about 2.8 m)   every vehicle: a kill, no near miss
;     9.5 and up  (to about 8.4 m)   a kill if a plate breaks for light tanks, armoured cars, half-tracks and guns
;     1.6 and up  (to about 14.7 m)  the same for cars and trucks; all others: near miss of the 203 class (tracks, parts)
;     below that  no mark here (the thin outer ring, 1.5 energy)
(define "robz_nm_goliath"
	{tags remove "nm_gk"}
	{call "robz_nm_family"}	; nm_vc car or truck, nm_vl light unit or gun (robz_nearmiss_cap.inc). Was: tagged "car", "light", "cannon", never true (N-859)
	{if min_energy 20 {tags add "nm_gk"}
		else not min_energy 1.6
		else tagged "nm_vc" {tags add "nm_gk"}
		else min_energy 9.5
		{if tagged "nm_vl" {tags add "nm_gk"}}
	}
	{tags remove "nm_vc nm_vl nm_vg"}
	; 2026-12-22 (job sumfix) owner: "goliath kills": inside 20 energy (about 2.8 m) heavy tanks die too. Was: only if a plate broke, so a KV-1 survived every
	;   Goliath and a Tiger the first one at 2 m
	{if min_energy 20 {tags remove "rz_nm"} {call "robz_nm_goliath_ko"}}
	{if tagged "nm_gk"
		{tags remove "nm_gk rz_nm"}
		{tags add "nm_dh nm_on"}
		else tagged "nm_dh"	; a weaker layer of a burst that already counts as a kill
		else min_energy 1.6
		{tags add "nm_c3"}
		("robz_nm_mark")
	}
)

; robz_nm_small: one layer of a gun or mortar shell below the 105 class (75 to 100 mm; on cars also 37 to 57 mm).
; 2026-12-22 owner rule (job sumfix): a first near miss never knocks a vehicle out, near misses hit running gear and tyres. Such a
;   burst opens the near-miss window too (class mark nm_d0) and rolls the ring table of robz_nearmiss_cap.inc (robz_nm_far).
;   Over 3 energy (88 mm within about 1.7 m) it counts as the 105 class (nm_d1).
;   The guns are known by the words build_in, gun or mrl: gun2.pattern and gun2_art.pattern (105mm_l31_2, 76mm_zis3_2, 88mm_flak36_2 and
;   others) have no word gun. 20 mm (0.8 energy) and tank machine guns never reach it. Towed guns keep their own rule (cannon.inc cf_sn).
;   Was: a hold for 1.2 s (robz_ng_mark, tags rz_ng), only for guns with the word gun, for tanks and light armour, not for trucks: a first
;   burst of the guns without that word still killed (TACAM T-60 67 of 100), a first 105 mm shell near a truck always did.
(define "robz_nm_small"
	{if tagged "rz_dh"	; own burst of a direct hit
		else tagged "sg_bh"
		else tagged "sg_dh"
		else tagged "bh_hit"
		else tagged "nm_dh"
		else stuff "flame_thrower_tank"	; flames
		else stuff "flame_thrower"
		else min_energy 0.9
		{if stuff "build_in" {tags add "nm_f0"} else stuff "gun" {tags add "nm_f0"} else stuff "mrl" {tags add "nm_f0"}}
		{if tagged "nm_f0"
			{tags remove "nm_f0"}
			{call "robz_nm_family"}
			{if tagged "nm_vg"
				else min_energy 3 {tags add "nm_d1"} ("robz_nm_mark")
				else min_energy 1 {tags add "rz_nm nm_on nm_d0"}
				else tagged "nm_vc" {tags add "rz_nm nm_on nm_d0"}
			}
			{tags remove "nm_vc nm_vl nm_vg"}
		}
	}
)
; robz_sc_mark: a hand charge reached hull, engine, transmission, turret, gun or turret bin with over 6 energy, that is from closer than about
;   0.45 m (its inner ring; the ring of 1.5 to 4 m has 5.5): on the deck or under the belly. Read by robz_sc_floor of
;   safety_pool.inc. 2026-12-22 (job sumfix), was: none
; 2027-01-01 owner (close attacks): an explosive that a soldier of AS64 puts on track, side, turret ring or gun (tag as_low, robz_late.inc of the as64 folder)
;   lies on the plate too, but it is no charge on the deck or under the belly: it stops a medium or heavy tank and does not kill it. Was: a kill
(define "robz_sc_mark"
	{if tagged "as_low"
		else min_energy 6
		{if stuff "throwable" {tags add "sc_t"} else stuff "dynamite" {tags add "sc_t"} else stuff "dynamite_ladung" {tags add "sc_t"}}
		{if tagged "sc_t"
			{tags remove "sc_t"}
			{if tagged "sc_ct"
				else component "body" ("robz_sc_set")
				else component "engine" ("robz_sc_set")
				else component "transmission" ("robz_sc_set")
				else component "turret" ("robz_sc_set")
				else component "gun" ("robz_sc_set")	; lies on the gun of a self-propelled gun
				else volume "zip1" ("robz_sc_set")	; turret bin over the engine deck (Pz IV G and H)
			}
		}
	}
)
; robz_sc_track: one satchel beside a tracked vehicle breaks the track it lies at, on heavy tanks too (N-902).
; 2026-12-22 owner: "One satchel" (one satchel about 1 m beside a Panther, Tiger or KV-1 must break the track).
;   Was: none, the engine alone. Track armour lasts to 25 on most tanks and to 40 on heavy ones; the satchel ring gives
;   5 x 5.5 = 27.5, so heavy tracks took 0.69 and broke only at the second satchel.
;   Limit 5 energy = 25, the limit of the other tanks: charge to about 1.7 m from the track. Farther out as before.
;   Only the satchel. Dynamite, Ladung, kasapanos, grenades, mines, Goliath and shells do not come here.
;   The delay lets the engine break the track first: a track that is already red or black is left alone.
;   sc_ct = the charge lies on the hull (robz_sc_mark): results there stay as they were.
(define "robz_sc_track_break"	; p = trackleft or trackright
	{delay 0.1
		{if tagged "destroyed"
			else tagged "sc_ct"
			else work "%p" 1
			{components "%p" break}
			{damage_report "%p" "component/track_broken"}
		}
	}
)
(define "robz_sc_track_skirt"	; the skirt beside the charge stands for the track behind it
	{if volume "shieldl1" ("robz_sc_track_break" p(trackleft))
		else volume "shieldl2" ("robz_sc_track_break" p(trackleft))
		else volume "shieldl3" ("robz_sc_track_break" p(trackleft))
		else volume "shieldr1" ("robz_sc_track_break" p(trackright))
		else volume "shieldr2" ("robz_sc_track_break" p(trackright))
		else volume "shieldr3" ("robz_sc_track_break" p(trackright))
	}
)
(define "robz_sc_track"
	{if stuff "satchel"
		{if min_energy 5
			{if component "trackleft" ("robz_sc_track_break" p(trackleft))
				else component "trackright" ("robz_sc_track_break" p(trackright))
				; side skirts of 10 to 34 mm that hide the whole track from the blast (all other skirts leave it open below)
				else tagged "robz_pm_mk2a" ("robz_sc_track_skirt")
				else tagged "robz_pm_turan1_44" ("robz_sc_track_skirt")
				else tagged "robz_pm_turan2" ("robz_sc_track_skirt")
				else tagged "robz_pm_turan2_vet" ("robz_sc_track_skirt")
				else tagged "robz_pm_turan3" ("robz_sc_track_skirt")
				else tagged "robz_pm_turan3_vet" ("robz_sc_track_skirt")
				else tagged "robz_pm_zrinyi1" ("robz_sc_track_skirt")
			}
		}
	}
)
; robz_nm_shell: one layer of a shell, rocket or bomb burst (2026-12-22: taken out of robz_nm_layer, rows as before)
(define "robz_nm_shell"
	{if tagged "rz_dh" {tags add "nm_dh nm_on"}
		else tagged "sg_bh" {tags add "nm_dh nm_on"}
		else tagged "sg_dh" {tags add "nm_dh nm_on"}
		else tagged "bh_hit" {tags add "nm_dh nm_on"}	; 149+ direct hit of worker E (robz_bighe_direct, 0.05 s)
		else tagged "nm_dh"	; a later layer of the direct-hit burst: still the direct hit
		else min_energy 0.02
		{call "robz_nm_family"}	; nm_vg = a towed gun
		("robz_frag_class" c3(nm_f3) c2(nm_f2) c1(nm_f1) w(robz_nm_layer))
		; 2026-12-22 (job sumfix): the 105 to 128 mm class is a near miss too (nm_d1), and on vehicles the window opens over 1 energy.
		;   Was: 150 and 203 class only, from 0.02 energy: the window of a far burst stopped the fragment rows of robz_frag.inc and rolled
		;   nothing, so a 150 mm shell 6 m away and a 203 mm shell 12 m away never touched a track or tyre
		{if tagged "nm_f3" {if tagged "nm_vg" {tags add "nm_c3"} ("robz_nm_mark") else min_energy 1 {tags add "nm_c3"} ("robz_nm_mark")}
			else tagged "nm_f2" {if tagged "nm_vg" {tags add "nm_c2"} ("robz_nm_mark") else min_energy 1 {tags add "nm_c2"} ("robz_nm_mark")}
			else tagged "nm_f1" {if tagged "nm_vg" else min_energy 1 {tags add "nm_d1"} ("robz_nm_mark")}
			else ("robz_nm_small")
		}
		{tags remove "nm_f1 nm_f2 nm_f3 nm_vc nm_vl nm_vg"}
	}
)

; robz_nm_charge: a mine or charge ends the marks of a small HE hit and an open near-miss window (2026-12-22 (job sumfix))
(define "robz_nm_charge"
	{if tagged "sm_bh" {tags remove "sm_bh sg_bh rz_dh"}}
	{tags remove "rz_nm"}
)

; robz_nm_layer: the one call of the low blast_hit (once per layer).
(define "robz_nm_layer"
	{if tagged "destroyed"
		; 2026-12-22 (job sumfix): mines, charges, anti-tank grenades and the Goliath end an open near-miss window, so their kill is not held, and end the
		;   marks of a small HE hit just before (sm_bh, sg_bh), so that a satchel on the deck kills after a 20 mm hit too. Was: nothing
		else stuff "mine" ("robz_nm_charge")	; mines: robz_mine.inc (worker F)
		else stuff "mine_heavy" ("robz_nm_charge")
		else stuff "mine_light" ("robz_nm_charge")
		else stuff "lunge_mine" ("robz_nm_charge")
		else stuff "throwable" {if min_energy 1.9 ("robz_nm_charge")}	; 2026-12-22 owner: "81 survived satchel charge?": thrown and placed charges are no near miss. Was: near miss over 10.6 energy
		else stuff "goliath" {if tagged "sm_bh" {tags remove "sm_bh sg_bh rz_dh"}} ("robz_nm_goliath")	; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine": own rule above. Was: near miss by energy
		; 2026-12-22 (job sumfix): gun.pattern gives every direct-fire gun the tag bullet, so the 150 and 203 mm guns among them (StuH 43, sIG 33,
		;   ML-20 and others) never came to this rule: a first StuH 43 shell at 1 m wrecked a T-70 always. The class tag is now asked first.
		;   Was: else stuff bullet, nothing, for all of them
		else stuff "gc_he203" ("robz_nm_shell")
		else stuff "gc_he150" ("robz_nm_shell")
		else stuff "gc_he105" ("robz_nm_shell")
		else stuff "bullet" {if stuff "build_in" ("robz_nm_small")}	; build_in = a gun, not a machine gun
		else ("robz_nm_shell")
	}
	{if tagged "nm_on" {call "robz_nm_arm"}}
)

; robz_nm_part: first line of the {on blast} gate (once per part and layer). The first part a layer meets can lie behind a plate
;   and get little energy (truck: cab 0.4, hull 1.2), then robz_nm_layer sees too little; here the window is opened, or ended by a
;   charge, from any part. 2026-12-22 (job sumfix). Was: none
(define "robz_nm_part"
	{if min_energy 0.9
		{if tagged "destroyed"
			else stuff "throwable" {if min_energy 1.9 ("robz_nm_charge")}
			else stuff "mine" ("robz_nm_charge")
			else stuff "mine_heavy" ("robz_nm_charge")
			else stuff "mine_light" ("robz_nm_charge")
			else stuff "lunge_mine" ("robz_nm_charge")
			else stuff "goliath" {if tagged "sm_bh" {tags remove "sm_bh sg_bh rz_dh"}}
			else tagged "rz_nm"
			else tagged "nm_dh"
			else stuff "gc_he203" ("robz_nm_shell") {if tagged "nm_on" {call "robz_nm_arm"}}
			else stuff "gc_he150" ("robz_nm_shell") {if tagged "nm_on" {call "robz_nm_arm"}}
			else stuff "gc_he105" ("robz_nm_shell") {if tagged "nm_on" {call "robz_nm_arm"}}
			else stuff "build_in" ("robz_nm_small") {if tagged "nm_on" {call "robz_nm_arm"}}
			else stuff "gun" ("robz_nm_small") {if tagged "nm_on" {call "robz_nm_arm"}}
			else stuff "mrl" ("robz_nm_small") {if tagged "nm_on" {call "robz_nm_arm"}}
		}
	}
)

; robz_nm_light_class: a burst of the 105 class (nm_d1): it rolls the 150 class table one step weaker, so it is never worse than a 150 mm
;   shell at the same distance. 2026-12-22 (job sumfix). Was: the direct blast rows, worse than 150 and 203 mm on engine and crew of light tanks.
;     two layers over 1.5, one over 5   (to about 0.85 m)   150 class, band k3
;     two layers over 1.5               (to about 2.8 m)    150 class, close band, 75 of 100 bursts
;     one layer over 1.5                (to about 4.6 m)    150 class, close band, 45 of 100 bursts
;   Every other burst, and out to about 9 m: the ring table (robz_nm_far).
(define "robz_nm_light_class"
	{if tagged "nm_l2"
		{if tagged "nm_e5" {tags add "nm_c2 nm_k3"} else rand 0.75 {tags add "nm_c2 nm_cl"}}
		else tagged "nm_l1"
		{if rand 0.45 {tags add "nm_c2 nm_cl"}}
	}
)

; robz_nm_band: the band of the burst (one of nm_k1 nm_k2 nm_k3 nm_cl), by the table above.
(define "robz_nm_band"
	{if tagged "nm_c3"
		{if tagged "nm_l2"
			{if tagged "nm_e15" {tags add "nm_k1"} else tagged "nm_e11" {tags add "nm_k2"} else {tags add "nm_k3"}}
			else tagged "nm_l1" {tags add "nm_cl"}
		}
		else tagged "nm_c2"
		{if tagged "nm_l2"
			{if tagged "nm_e9" {tags add "nm_k1"} else tagged "nm_e5" {tags add "nm_k2"} else {tags add "nm_k3"}}
			else tagged "nm_l1" {tags add "nm_cl"}
		}
	}
	{if tagged "nm_l1"
		{if not tagged "nm_k1" {if not tagged "nm_k2" {if not tagged "nm_k3" {if not tagged "nm_cl"
			{con "ROBZ-ALERT robz_nm_band_gap: a near-miss burst with a layer over 1.5 found no band, nothing applied, in robz_nearmiss.inc robz_nm_band"}
		}}}}
	}
)

; robz_nm_step_back: a held knock-out leaves its pool full (a full pool never steps again): one step back.
(define "robz_nm_step_back"
	{if tagged "wp_body_10" {tags remove "wp_body_10"} {tags add "wp_body_9"}}
	{if tagged "wp_turret_10" {tags remove "wp_turret_10"} {tags add "wp_turret_9"}}
	{if tagged "gw_8" {tags remove "gw_8"} {tags add "gw_7"}
		else tagged "gw_7" {tags remove "gw_7"} {tags add "gw_6"}
		else tagged "gw_6" {tags remove "gw_6"} {tags add "gw_5"}
		else tagged "gw_5" {tags remove "gw_5"} {tags add "gw_4"}
		else tagged "gw_4" {tags remove "gw_4"} {tags add "gw_3"}
		else tagged "gw_3" {tags remove "gw_3"} {tags add "gw_2"}
	}
	{if tagged "wp_body_10"
		{con "ROBZ-ALERT robz_nm_pool_stuck: the body pool is still full after the step back, in robz_nearmiss.inc robz_nm_step_back"}
	}
)

; ---- what the blast reached (2026-12-22) ------------------------------------------------------------------------
; 2026-12-22 owner: "Engine, turret, and transmission are probably a too common. Especially without direct line
;   of sight from the blast to those parts", "Question it realistically".
;   Was: no marks, every part rolled the same chance from every direction. The energy at a part is what is left after the
;   plates in front of it. Used by the rolls lt, md, hv of robz_nearmiss_cap.inc. All marks are cleared by robz_nm_end.
;   raw marks    nm_xen engine box over 4, nm_rib inside the hull over 4, nm_rit inside the turret over 4 (the fighting
;                room of a casemate tank, volume incasemate, counts as both)
;                nm_s2 a second shell in the window: the burst side is unknown
;                nm_tl nm_tr track reached, nm_t2 both, nm_tw a track was reached 0.08 s ago (the blast runs 1.2 m)
;   used by rolls nm_ren engine, nm_rtr transmission, nm_rtu turret, nm_rdr drives, nm_rgu gun, nm_rcr crew,
;                nm_sl / nm_sr burst on the left / right side
; ALERT robz_nm_two_sides: both sides were marked as the burst side; the burst counts as "side unknown" (never seen).

; robz_nm_reach: one part, one layer, from the gate in {on blast} of robz_nearmiss_cap.inc
(define "robz_nm_reach"
	{if component "roller" {call "robz_roller_wear"}	; 2026-12-30 owner: "How would you handle the other items that lack wear": mine rollers wear by near bursts too (tank.inc, block mine_exploder). Was: nothing
		else component "engine" {if min_energy 4 {tags add "nm_xen"}}
		else volume "engine" {if min_energy 4 {tags add "nm_xen"}}
		else component "turret" {if min_energy 5 {tags add "nm_rtu"}}
		else component "gun" {if min_energy 1.5 {tags add "nm_rgu"}}
		else volume "inbody" {if min_energy 4 {tags add "nm_rib"}}
		else volume "inturret" {if min_energy 4 {tags add "nm_rit"}}
		else volume "incasemate" {if min_energy 4 {tags add "nm_rib nm_rit"}}	; StuG, Hetzer, SU-85 and other casemate tanks
		else tagged "nm_t2"	; both tracks timed already: a later layer must not turn the side round
		else component "trackleft"
		{if tagged "nm_tr" {tags add "nm_t2"} {if tagged "nm_tw" {tags add "nm_sr"}}
			else not tagged "nm_tl" {tags add "nm_tl"} {delay 0.08 {tags add "nm_tw"}}
		}
		else component "trackright"
		{if tagged "nm_tl" {tags add "nm_t2"} {if tagged "nm_tw" {tags add "nm_sl"}}
			else not tagged "nm_tr" {tags add "nm_tr"} {delay 0.08 {tags add "nm_tw"}}
		}
	}
)

; robz_nm_through: the blast broke a plate, from the gate in {on break_armor} and {on break_armor_again}. The outer
;   hull of some tanks (Sherman) is the engine box itself: touching that plate is not reaching the engine.
(define "robz_nm_through"
	{if component "engine" {if tagged "nm_xen" {tags add "nm_ren"}}
		else volume "engine" {if tagged "nm_xen" {tags add "nm_ren"}}
		else component "turret" {if tagged "nm_rtu" {tags add "nm_rit"}}
	}
)

; robz_nm_face: at the window end, before the rolls: burst side of the tracks, thick side plates, marks for the rolls
(define "robz_nm_face"
	{if tagged "nm_s2" {tags remove "nm_sl nm_sr"}	; two shells in one window: side unknown
		else not tagged "nm_t2"	; only one track was reached: that is the burst side
		{if tagged "nm_tl" {tags add "nm_sl"} else tagged "nm_tr" {tags add "nm_sr"}}
	}
	{if tagged "nm_sl"
		{if tagged "nm_sr"
			{tags remove "nm_sl nm_sr"}
			{con "ROBZ-ALERT robz_nm_two_sides: a near miss marked both sides as the burst side, taken as side unknown, in robz_nearmiss.inc robz_nm_face"}
		}
	}
	{if tagged "sgs_60" {tags add "nm_th"}	; side plate 60 mm and more: splinters and blast stay outside
		else tagged "sgs_70" {tags add "nm_th"}
		else tagged "sgs_80" {tags add "nm_th"}
		else tagged "sgs_90" {tags add "nm_th"}
		else tagged "sgs_100" {tags add "nm_th"}
		else tagged "sgs_120" {tags add "nm_th"}
		else tagged "sgs_150" {tags add "nm_th"}
		else tagged "sgs_180" {tags add "nm_th"}
		else tagged "sgs_220" {tags add "nm_th"}
		else tagged "sgs_260" {tags add "nm_th"}
	}
	{if tagged "nm_th" {tags remove "nm_ren nm_rib nm_rit"}}
	{if tagged "nm_ren" {tags add "nm_rtr"} else tagged "nm_rib" {tags add "nm_rtr"}}
	{if tagged "nm_rit" {tags add "nm_rdr nm_rcr"}}
	{if tagged "nm_rib" {tags add "nm_rcr"} else tagged "op_top" {tags add "nm_rcr"}}	; op_top = open vehicle (safety_open_inside.inc)
)

; robz_nm_end: the window end (delay, no hit context). Applies the class effects once, then clears the scratch.
(define "robz_nm_end"
	{if tagged "rz_nm"
		{if tagged "nm_dh"	; a direct hit in the same window: the direct-hit rules own it
			else tagged "destroyed"
			else
			{if tagged "nm_c3" ("robz_nm_band") else tagged "nm_c2" ("robz_nm_band") else tagged "nm_d1" ("robz_nm_light_class")}
			("robz_nm_face")
			{tags remove "nm_ok"}
			{if tagged "nm_k1" {call "robz_nm_apply"}
				else tagged "nm_k2" {call "robz_nm_apply"}
				else tagged "nm_k3" {call "robz_nm_apply"}
				else tagged "nm_cl" {call "robz_nm_apply"}
				else {tags add "nm_ok"} {call "robz_nm_far"}	; 2026-12-22 (job sumfix): no band: running gear by the ring table. Was: nothing
			}
			{if not tagged "nm_ok"
				{con "ROBZ-ALERT robz_nm_family_unknown: a near miss reached a vehicle without a car, tank or cannon near-miss handler, nothing applied, in robz_nearmiss.inc robz_nm_end"}
			}
		}
		{if tagged "rz_nm_kb" ("robz_nm_step_back")}
		; 2026-12-22 (job sumfix): a burst that only reached the ring does not count as the first near miss. Was: every burst counted
		{if tagged "nm_l1" {tags add "rz_nm_1"} else tagged "nm_d0" {tags add "rz_nm_1"}}
	}
	{if not tagged "rf_on" {tags remove "rf_t0 rf_g0 rf_c1 rf_c2 rf_c3"}}	; no fragment roll pending: its burst scratch would leak into the next burst
	{tags remove "rz_nm rz_nm_kb nm_on nm_ok nm_dh nm_d0 nm_d1 nm_c2 nm_c3 nm_l1 nm_l2 nm_e15 nm_e11 nm_e10 nm_e9 nm_e5"}
	{tags remove "nm_k1 nm_k2 nm_k3 nm_cl"}
	{tags remove "nm_xen nm_ren nm_rtr nm_rtu nm_rdr nm_rgu nm_rcr nm_rib nm_rit nm_tl nm_tr nm_t2 nm_tw nm_s2 nm_sl nm_sr nm_th nw_win nw_cr"}	; 2026-12-26: nw_win nw_cr of robz_nearwear.inc
)

; robz_nm_held: a death call inside the window is held (w = what was held). Used by the guards.
(define "robz_nm_held"
	{tags add "rz_nm_kb"}
	{con "ROBZ-ALERT robz_nm_wreck_blocked: a near miss held %w, the vehicle stays alive with its damage, in robz_nearmiss.inc"}
)

; robz_nm_crew: each crew seat dies at chance k.
(define "robz_nm_crew"
	{if tagged "nw_cr" else rand %k {kill_crew "driver"}}	; 2026-12-26: nw_cr = robz_nearwear.inc rolled this crew. Was: rand %k alone
	{if tagged "nw_cr" else rand %k {kill_crew "gunner"}}
	{if tagged "nw_cr" else rand %k {kill_crew "commander"}}
	{if tagged "nw_cr" else rand %k {kill_crew "charger"}}
	{if tagged "nw_cr" else rand %k {kill_crew "gunner2"}}
	{if tagged "nw_cr" else rand %k {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
	{if tagged "nw_cr" else rand %k {kill_crew "gunner3"}}
)

; robz_nm_break: part p red when it works, black when it is red already (robz_redblack.inc rule). n = report name.
(define "robz_nm_break"
	{if work "%p" 1
		{components "%p" break}
		{damage_report "%p" "<c(FFFF00)>Near Miss: %n Damaged<c(FFFFFF)>"}
		else broken "%p" 1
		{components "%p" destroy}
		{damage_report "%p" "<c(FF1F00)>Near Miss: %n Destroyed<c(FFFFFF)>"}
	}
)

; =====================================================================================================================
; LOW BLOCK: the direct-hit mark. Below the car, tank and gun blocks (included right after vehicle.inc).
; =====================================================================================================================
{"vehicle"
	; 2026-12-11 round 2: the burst mark moved to the blast_hit overload of robz_nearmiss_cap.inc (it must run before
	;   the gate there). Was: {on blast_hit ("robz_nm_layer")}
	{on "robz_nm_arm" {delay 1.2 ("robz_nm_end")}}	; one timer for both callers, restarted by every layer (2026-12-22 (job sumfix))
	{on bullet_hit
		("robz_nm_dh")
	}
	{on pierce
		{tags remove "rz_nm"}	; 2026-12-22 (job sumfix): a round that went through ends the window, its kill is not held. Was: held
		("robz_nm_dh")
	}
}
