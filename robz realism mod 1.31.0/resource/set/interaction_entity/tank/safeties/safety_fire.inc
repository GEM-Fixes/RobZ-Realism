; safety_fire.inc: fire in RobZ Realism tanks by cause - ammunition, engine, electrical (W7).
; Included in tank.inc, block {"tank"}, after tank/safeties/safety_open.inc (it uses the pool tags and defines of
; safety_pool.inc / safety_rungs.inc, the module define robz_mod_sight of safety_modules.inc, and the fire
; handlers of tank/general_scripts_defines.inc: pre_explosion, pre_cookoff_call, mp_destroy).
; Owner 2026-11-30: "A" (start fire and open tops, W7 + W9). Plan robz-safety-redesign-plan.md A2.1-A2.7, Part 3
; P3.2 (no bail score; ammunition fire = knocked out and dead; an engine fire stays a chance), Part 4 W7.
; Not run in the game. Every chance below is unsupported (plan A2.2-A2.4).
; 2026-11-30 owner: "60.1 is it realistic not to factor shell size/type/hit location? Should half it for now": every ammunition fire chance of the rack-zone rule is halved
;   (0.85 -> 0.425); the instant detonation 0.3 stays. "60.2 c for now, note it": small rounds (row argument fire_old_ammo 1:
;   ptr, 20mm, shell_small_apcr) run the old ammunition_loads line instead (robz_fire_old_body / _turret) and the
;   electrical roll. "60.3 a": the engine fire chance comes from the row (fire_engine).
;
; What the player sees
;   Ammunition fire: only when a pierce reaches a rack zone that holds rounds. More rounds aboard = more zones
;   loaded and a higher chance. The fire is a knock-out: the fire and explosion sequence of today by the load, the
;   crew bails, the vehicle is dead (mp_destroy).
;   2026-12-05 owner: "do the ammunition reload rework if it still needs done" (job ammorework): the fire burns the
;   vehicle out, or on a roll by the load aboard (0.10 to 0.40) it detonates 10 to 90 s later (robz_af_start).
;   Was: the fire and explosion sequence by the load, an explosion in nearly every branch.
;   2026-12-05 owner: "Yes double it" (job ammorework2): a burster shell or HEAT jet in the rack zone doubles that
;   chance, cap 0.8 (robz_af_rack_mark). Was: 0.10 to 0.40 for every cause.
;   Engine fire: a chance on every engine pierce and on a big HE burst on the engine deck; half are put out in
;   10 s, the rest spread into the fighting compartment.
;   Electrical fire: small chance on a hull or turret pierce and once when a wear pool reaches step 8; 70 % are
;   put out in 10 s, the rest spread into the fighting compartment.
;   Fighting compartment fire: the racks can catch by the zone rule (ammunition fire), else the vehicle burns
;   out: knocked out and dead.
;
; Ammunition fire (plan A2.2, halved 2026-11-30): p = 0.425 x share, rolled once for the first loaded rack zone the
;   pierce reaches: the zone is where the rounds are. Not for small rounds (old line, see robz_fire_old_body).
; 2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition is for the most part":
;   the per-unit storage factor (1 / 0.6 / 0.25 by three unit tags), its helper tag and its two alerts are removed;
;   the zone rule stays as it was. Was: p = 0.425 x that factor x share.
; 2026-12-04 owner: "Handle propellants as well" (job cookoff build 1, with "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."):
;   the fill band is the propellant aboard (robz_cookoff.inc robz_prop_band_read, rows of robz_cookoff_gen.inc:
;   min_mass = def mass + kit + rounds). Was: f = explosive_amount / class reference 250 / 300 / 360.
;   fill f = propellant kg / class reference armoured car 40, light 60, medium 190, heavy 275, no class 60 [E]
;   tag   f          zones loaded               share  p
;   fb_a  0-0.15     HF                         0.2    0.085
;   fb_b  0.15-0.5   HF SL SR                   0.5    0.2125
;   fb_c  0.5-1.0    every zone                 0.8    0.34
;   fb_d  1.0-1.5    every zone                 1.0    0.425
;   fb_e  over 1.5   every zone                 1.0    0.425    instant detonation 0.3 (not halved)
;   2026-12-05 owner: "do the ammunition reload rework if it still needs done" (job ammorework): the instant detonation
;   0.3 is gone; what a fire leads to is one roll by the blast step of the load (robz_af_start). Was: as above.
;   Was before "60.1 is it realistic not to factor shell size/type/hit location? Should half it for now": twice these
;   (0.85 x share). The same table serves the fighting compartment spread (robz_fire_spread). The E3 contents roll
;   (robz_fire_contents, plain 0.05) is a separate rule and is NOT halved (asked).
;   No propellant aboard (no fill band): no ammunition fire. Grenades, mines and charges alone burn but do not start
;   an ammunition fire (they cook off in the slow cook-off). Vehicles without propellant tags use the old explosive
;   count bands (robz_prop_fallback). The explosion gate, the blast steps and the fb_e instant chance stay on the
;   explosive count. Was (2026-11-30): "No rounds (explosive_amount 0): no ammunition fire (the propellant tag
;   prop_load is not built, held)."
; Faces to zones (first zone the unit has and the fill loads; hit_side is real in pierce):
;   hull   front FR HF | left SL HF | right SR HF | back HF | top TF SL SR HF | bottom HF
;   turret back TB | left TF TB SL | right TF TB SR | front TF HF | top TF TB HF | bottom TF
;
; Unit tags (W13 safetygen writes them later; read when present):
;   zones fz_tb fz_tf fz_sl fz_sr fz_hf fz_fr, fuel ff_diesel (no tag = petrol). (2026-11-30: the three storage
;   tags are gone, see above.)
; Class fallback until W13 (once per unit, at its first fire roll; marks fz_fb) [I]:
;   class          test                  zones            fuel    reference
;   armoured car   tag armored_car       HF FR            petrol  250
;   light tank     flag light_tank       SL SR HF         petrol  250
;   medium tank    flag medium_tank      SL SR HF TB      petrol  300
;   heavy tank     flag heavy_tank       SL SR HF TB      petrol  360
;   none of these  (alert)               SL SR HF         petrol  250
;
; 2026-11-30 owner: "60.3 a": engine fire per engine pierce = the row argument fire_engine on petrol: 0.10 for
;   bullet, ptr, 20mm, 0.25 for every other class; diesel = petrol x 0.4 (0.04 [I] / 0.10); worn +0.05 as built.
;   Was: petrol 0.25, diesel 0.10 for every class.
; Engine fire (plan A2.3): petrol p, diesel p x 0.4 per engine pierce, +0.05 when either wear pool is at step 6
;   or more; HE band L / H / D (safety_rungs.inc, above E 3.6) on the engine volume 0.05 / 0.10 / 0.20, once per
;   burst. Not while the old fuel chain burns (flag fuel_fire). 50 % out in 10 s, else it spreads.
; Electrical fire (plan A2.4): 0.03 per hull or turret pierce, 0.05 once when a pool reaches step 8 or 9.
;   70 % out in 10 s, else it spreads. Not built: 0.02 per heavy spall, Ferdinand / Elefant x 2 (held).
;
; Tags (entity tags only, no flag name; the flag table stays at 120 of 128):
;   unit (W13 or fallback)  fz_tb fz_tf fz_sl fz_sr fz_hf fz_fr ff_diesel
;   once per unit           fz_ok (tags looked up), fz_fb (class fallback used), fz_oob (fill alert given),
;                           fe8 (step-8 electrical roll done)
;   fire state, kept        fr_ammo fr_eng fr_elec fr_comp fr_spread (fr_eng and fr_elec are removed when put out)
;   scratch of one event    fz_lock fz_go fz_any fb_a fb_b fb_c fb_d fb_e fb_any fe_lock fe6 (fb_any: 2026-12-04, a band is set)

; ---- unit tags and the class fallback ----
; ALERT robz_fire_load_class_missing (2026-11-30): a unit of the tank block reached the fire rules with none of
;   armored_car, light_tank, medium_tank, heavy_tank: no class reference. Uses the light zones and 250. Once per unit.
(define "robz_fire_class_zones"
	{if tagged "armored_car" {tags add "fz_hf fz_fr"}
		else "light_tank" {tags add "fz_sl fz_sr fz_hf"}
		else "medium_tank" {tags add "fz_sl fz_sr fz_hf fz_tb"}
		else "heavy_tank" {tags add "fz_sl fz_sr fz_hf fz_tb"}
		else
		{con "ROBZ-ALERT robz_fire_load_class_missing: a vehicle with no armoured car, light, medium or heavy class reached the fire rules, light zones and 250 used, in safety_fire.inc robz_fire_class_zones"}
		{tags add "fz_sl fz_sr fz_hf"}
	}
)

; robz_fire_tags: once per unit. Unit zone tags win; without any, the class fallback sets them (fz_fb).
; 2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition is for the most part":
;   the storage tags and the helper tag are no longer read or set. Both alerts of this define are removed: one
;   checked a zone-tagged unit for a storage tag, the other fired only for a storage tag without zone tags (no other
;   trigger). Was: three storage tests, a helper tag, two alerts; the fallback also set the first storage tag.
(define "robz_fire_tags"
	{if not tagged "fz_ok"
		{tags add "fz_ok"}
		{if tagged "fz_tb" {tags add "fz_any"}
			else tagged "fz_tf" {tags add "fz_any"}
			else tagged "fz_sl" {tags add "fz_any"}
			else tagged "fz_sr" {tags add "fz_any"}
			else tagged "fz_hf" {tags add "fz_any"}
			else tagged "fz_fr" {tags add "fz_any"}
		}
		{if not tagged "fz_any"
			("robz_fire_class_zones")
			{tags add "fz_fb"}
		}
		{tags remove "fz_any"}
	}
)

; ---- the fill band ----
; ALERT robz_fire_fill_out_of_band (2026-11-30): the load is over 3 x the class reference (plan A7 FIRE_FILL_OUT_OF_BAND):
;   a reference or a unit load to check. Counted as over 1.5. Once per unit (fz_oob).
(define "robz_fire_fill"
	{tags remove "fb_a fb_b fb_c fb_d fb_e fb_any"}
	{if explosive_amount (* %ammo 3.0)
		{if not tagged "fz_oob"
			{tags add "fz_oob"}
			{con "ROBZ-ALERT robz_fire_fill_out_of_band: a vehicle carries over 3 times its class reference load, counted as over 1.5, in safety_fire.inc robz_fire_fill"}
		}
		{tags add "fb_e"}
		else explosive_amount (* %ammo 1.5) {tags add "fb_e"}
		else explosive_amount %ammo {tags add "fb_d"}
		else explosive_amount (* %ammo 0.5) {tags add "fb_c"}
		else explosive_amount (* %ammo 0.15) {tags add "fb_b"}
		else explosive_amount 0 {tags add "fb_a"}
	}
)
; 2026-12-04 owner: "Handle propellants as well" (job cookoff build 1, with "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."):
;   robz_fire_fill_class reads the propellant band (fb_x = pb_x) and sets fb_any when a band is set. Was: the
;   explosive count ladder robz_fire_fill above (kept as a reference, no longer called; its band edges live on in
;   robz_cookoff.inc robz_prop_fallback for defs without propellant tags).
(define "robz_fire_fill_class"
	{tags remove "fb_a fb_b fb_c fb_d fb_e fb_any"}
	{call "robz_prop_band_read"}
	{if tagged "pb_e" {tags add "fb_e fb_any"}
		else tagged "pb_d" {tags add "fb_d fb_any"}
		else tagged "pb_c" {tags add "fb_c fb_any"}
		else tagged "pb_b" {tags add "fb_b fb_any"}
		else tagged "pb_a" {tags add "fb_a fb_any"}
	}
)

; ---- zones: fz_go = the first zone reached that the unit has and the fill loads ----
(define "robz_fire_z_c" {if tagged "fb_c" {tags add "fz_go"} else tagged "fb_d" {tags add "fz_go"} else tagged "fb_e" {tags add "fz_go"}})
(define "robz_fire_z_hf" {if not tagged "fz_go" {if tagged "fz_hf" {tags add "fz_go"}}})	; loaded in every band
(define "robz_fire_z_sl" {if not tagged "fz_go" {if tagged "fz_sl" {if not tagged "fb_a" {tags add "fz_go"}}}})
(define "robz_fire_z_sr" {if not tagged "fz_go" {if tagged "fz_sr" {if not tagged "fb_a" {tags add "fz_go"}}}})
(define "robz_fire_z_tb" {if not tagged "fz_go" {if tagged "fz_tb" ("robz_fire_z_c")}})
(define "robz_fire_z_tf" {if not tagged "fz_go" {if tagged "fz_tf" ("robz_fire_z_c")}})
(define "robz_fire_z_fr" {if not tagged "fz_go" {if tagged "fz_fr" ("robz_fire_z_c")}})

; ALERT robz_fire_zone_none (2026-11-30): a pierce has no face (hit_side), so no zone can be reached (the face map
;   has a gap). No ammunition roll. A pierce always carries its side, so this should never run.
(define "robz_fire_face_body"
	{if hit_side front ("robz_fire_z_fr")("robz_fire_z_hf")
		else hit_side left ("robz_fire_z_sl")("robz_fire_z_hf")
		else hit_side right ("robz_fire_z_sr")("robz_fire_z_hf")
		else hit_side back ("robz_fire_z_hf")
		else hit_side top ("robz_fire_z_tf")("robz_fire_z_sl")("robz_fire_z_sr")("robz_fire_z_hf")
		else hit_side bottom ("robz_fire_z_hf")
		else {con "ROBZ-ALERT robz_fire_zone_none: a hull pierce has no face, no ammunition roll, in safety_fire.inc robz_fire_face_body"}
	}
)
(define "robz_fire_face_turret"
	{if hit_side back ("robz_fire_z_tb")
		else hit_side left ("robz_fire_z_tf")("robz_fire_z_tb")("robz_fire_z_sl")
		else hit_side right ("robz_fire_z_tf")("robz_fire_z_tb")("robz_fire_z_sr")
		else hit_side front ("robz_fire_z_tf")("robz_fire_z_hf")
		else hit_side top ("robz_fire_z_tf")("robz_fire_z_tb")("robz_fire_z_hf")
		else hit_side bottom ("robz_fire_z_tf")
		else {con "ROBZ-ALERT robz_fire_zone_none: a turret pierce has no face, no ammunition roll, in safety_fire.inc robz_fire_face_turret"}
	}
)
; 2026-12-22 owner: "do the spall plan, just dont break the other systems.": the same two face maps for a spall, which
;   rolls in a delay and reads the face from the tags sp_f_* (safety_spall.inc robz_spall_fire). Change both maps together. Was: none
(define "robz_fire_spall_face_body"
	{if tagged "sp_f_front" ("robz_fire_z_fr")("robz_fire_z_hf")
		else tagged "sp_f_left" ("robz_fire_z_sl")("robz_fire_z_hf")
		else tagged "sp_f_right" ("robz_fire_z_sr")("robz_fire_z_hf")
		else tagged "sp_f_back" ("robz_fire_z_hf")
		else tagged "sp_f_top" ("robz_fire_z_tf")("robz_fire_z_sl")("robz_fire_z_sr")("robz_fire_z_hf")
		else tagged "sp_f_bottom" ("robz_fire_z_hf")
	}
)
(define "robz_fire_spall_face_turret"
	{if tagged "sp_f_back" ("robz_fire_z_tb")
		else tagged "sp_f_left" ("robz_fire_z_tf")("robz_fire_z_tb")("robz_fire_z_sl")
		else tagged "sp_f_right" ("robz_fire_z_tf")("robz_fire_z_tb")("robz_fire_z_sr")
		else tagged "sp_f_front" ("robz_fire_z_tf")("robz_fire_z_hf")
		else tagged "sp_f_top" ("robz_fire_z_tf")("robz_fire_z_tb")("robz_fire_z_hf")
		else tagged "sp_f_bottom" ("robz_fire_z_tf")
	}
)

; ---- direct rack hit (job ammorework2, 2026-12-05) ----
; 2026-12-05 owner: "Yes double it" (asked: should a direct hit on the ammunition rack by a burster shell or H
;   EAT double the detonation chance, capped at 0.8; plan point 4 of the ammunition fire rework). Was: none, every cause used the plain chance.
; robz_af_rack_mark: on a pierce that reached an ammunition zone (fz_go), tag af_rack when the round bursts inside:
;   a HEAT jet (heat pattern tag heat_shell, cumulative of the cu pattern and the launcher rounds, heat_small /
;   heat_medium / heat_big) or a shell with a burster (pattern tags aphe aphe2 aphe3 aphebc, and ap apbc apc apcbc when
;   the round has no shell_*_no_filler tag; fg = HE). Plain chance: APCR and APDS, solid shot (*_no_filler), 20 mm,
;   anti-tank rifles, bullets, smoke and WP. Tags read from the ammo files and their patterns [I]. Known gap [I]: a
;   few small solid AP rounds carry no no_filler tag (bullet40.eng.ap, bullet37.us.ap) and count as bursting.
;   The tag lives for this pierce only: robz_af_roll reads it (the call chain is synchronous) and the pierce defines
;   remove it after. A fire from the old small-round line, a spall, an engine fire or a burst outside: plain chance.
; ALERT robz_af_rack_round_unknown: a round that reached an ammunition zone carries none of the tags above (a new
;   ammo file or pattern); plain chance used. Costs nothing on a normal round (the chain stops at its tag).
(define "robz_af_rack_mark"
	{tags remove "af_rack"}
	{if stuff "heat_shell" {tags add "af_rack"}
		else stuff "cumulative" {tags add "af_rack"}
		else stuff "heat_small" {tags add "af_rack"}
		else stuff "heat_medium" {tags add "af_rack"}
		else stuff "heat_big" {tags add "af_rack"}
		else stuff "medium_smoke"
		else stuff "big_smoke"
		else stuff "smoke"
		else stuff "wp"
		else stuff "apcr"
		else stuff "apds"
		else stuff "20mm"
		else stuff "ptr"
		else stuff "bullet"
		else stuff "shell_small_no_filler"
		else stuff "shell_medium_no_filler"
		else stuff "shell_big_no_filler"
		else stuff "aphe" {tags add "af_rack"}
		else stuff "aphe2" {tags add "af_rack"}
		else stuff "aphe3" {tags add "af_rack"}
		else stuff "aphebc" {tags add "af_rack"}
		else stuff "apcbc" {tags add "af_rack"}
		else stuff "apc" {tags add "af_rack"}
		else stuff "apbc" {tags add "af_rack"}
		else stuff "ap" {tags add "af_rack"}
		else stuff "fg" {tags add "af_rack"}
		else
		{con "ROBZ-ALERT robz_af_rack_round_unknown: a round reached an ammunition zone with no known burster, HEAT or solid tag, plain chance used, in safety_fire.inc robz_af_rack_mark"}
	}
)

; ---- the ammunition roll (needs the fb_* tag of this event) ----
(define "robz_fire_try" {if rand %p {call "robz_fire_ammo"}})
; 2026-11-30 owner: "60.1 is it realistic not to factor shell size/type/hit location? Should half it for now": every p below halved (base 0.85 -> 0.425).
;   Was: 0.85 / 0.85, then 0.68 / 0.425 / 0.17 for the full factor (smaller with the other two factors).
; 2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition is for the most part":
;   one row, no storage branches. Was: two more branches on storage tags (factor 0.6 and 0.25).
(define "robz_fire_ammo_roll"
	{if tagged "fb_e" ("robz_fire_try" p(0.425))
		else tagged "fb_d" ("robz_fire_try" p(0.425))
		else tagged "fb_c" ("robz_fire_try" p(0.34))
		else tagged "fb_b" ("robz_fire_try" p(0.2125))
		else ("robz_fire_try" p(0.085))
	}
)

; ---- knocked out by fire (P3.2: crew bails as today, then the vehicle is dead), the same steps as the pool ----
(define "robz_fire_ko"
	{if not tagged "destroyed"
		{reset_manual_control}
		{able select 0}
		{able repaired 0}
		{call "notify_break"}
		{tags add "destroyed"}
		{delay 3 1
			{call "engine stop view"}
			{crew_emit}
			{delay 2 {crew_emit}}
			{delay 4 {crew_emit}}
			{delay 6 {crew_emit}}
			{delay 7 {call "mp_destroy"}}	; after the last crew_emit, as safety_pool.inc robz_pool_ko [T]
		}
	}
)

; ---- gates: one fire of each kind at a time, none on a dead or exploding vehicle ----
(define "robz_fire_engine_go"
	{if not tagged "fr_eng" {if not "fuel_fire" {if not tagged "fr_ammo" {if not tagged "destroyed"
		{call "robz_fire_engine"}
	}}}}
)
(define "robz_fire_engine_try" {if rand %p ("robz_fire_engine_go")})
(define "robz_fire_elec_go"
	{if not tagged "fr_elec" {if not tagged "fr_comp" {if not tagged "fr_ammo" {if not tagged "destroyed"
		{call "robz_fire_elec"}
	}}}}
)

; robz_fire_step8: once per unit, the first time the body or turret wear pool is at step 8 or 9: electrical fire 0.05.
; 2026-12-10 owner: "Every component should have its own wear pool" (heavy HE plan point 5, build CD): the body and turret pools of safety_pool.inc.
;   Was: pf_8 pf_9 pr_8 pr_9 ps_8 ps_9 (front, rear and side hull pools).
(define "robz_fire_step8"
	{if not tagged "fe8"
		{if tagged "wp_body_8" {tags add "fe8"}
			else tagged "wp_body_9" {tags add "fe8"}
			else tagged "wp_turret_8" {tags add "fe8"}
			else tagged "wp_turret_9" {tags add "fe8"}
		}
		{if tagged "fe8" {if rand 0.05 ("robz_fire_elec_go")}}
	}
)

; ---- hooks in tank.inc ----
; robz_fire_pierce_body / _turret: in damage_process_pierce, in place of the old ammunition_loads rows. One
;   ammunition roll per shell (fz_lock 0.1 s [T]), then the step-8 check and the electrical roll.
(define "robz_fire_pierce_body"
	("robz_fire_tags")
	{if not tagged "fz_lock"
		{if not tagged "fr_ammo"
			{tags add "fz_lock"}
			{delay 0.1 {tags remove "fz_lock"}}
			("robz_fire_fill_class")
			{if tagged "fb_any"	; 2026-12-04 owner: "Handle propellants as well" (job cookoff build 1, with "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): propellant aboard (fb_any), was explosive_amount 0
				("robz_fire_face_body")
				; 2026-12-05 owner: "Yes double it" (job ammorework2): a burster or HEAT round in the ammunition zone tags af_rack
				;   (robz_af_rack_mark) before the roll. Was: {if tagged "fz_go" ("robz_fire_ammo_roll")} and no af_rack in the remove.
				{if tagged "fz_go" ("robz_af_rack_mark")("robz_fire_ammo_roll")}
				{tags remove "fz_go fb_a fb_b fb_c fb_d fb_e fb_any af_rack"}
			}
		}
	}
	("robz_fire_step8")
	{if rand 0.03 ("robz_fire_elec_go")}
)
(define "robz_fire_pierce_turret"
	("robz_fire_tags")
	{if not tagged "fz_lock"
		{if not tagged "fr_ammo"
			{tags add "fz_lock"}
			{delay 0.1 {tags remove "fz_lock"}}
			("robz_fire_fill_class")
			{if tagged "fb_any"	; 2026-12-04 owner: "Handle propellants as well" (job cookoff build 1, with "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): propellant aboard (fb_any), was explosive_amount 0
				("robz_fire_face_turret")
				; 2026-12-05 owner: "Yes double it" (job ammorework2): a burster or HEAT round in the ammunition zone tags af_rack
				;   (robz_af_rack_mark) before the roll. Was: {if tagged "fz_go" ("robz_fire_ammo_roll")} and no af_rack in the remove.
				{if tagged "fz_go" ("robz_af_rack_mark")("robz_fire_ammo_roll")}
				{tags remove "fz_go fb_a fb_b fb_c fb_d fb_e fb_any af_rack"}
			}
		}
	}
	("robz_fire_step8")
	{if rand 0.03 ("robz_fire_elec_go")}
)

; ---- small rounds: the old ammunition line ("60.2 c for now, note it") ----
; 2026-11-30 owner: "60.2 c for now, note it": new defines, was none. A small round (row argument fire_old_ammo 1)
;   keeps the ammunition fire of before W7: ("ammunition_loads" rand(chance) ammo(class reference)), the same
;   references as the old rows (hull 250 / 300 / 360, turret 250 / 290 / 340 by light / medium / heavy, 250 else).
;   The old line does not set fr_ammo and does not knock out by robz_fire_ko (as before W7) [I]. The electrical
;   roll and the step-8 check of the new rule still run (robz_fire_pierce_elec).
; ALERT robz_fire_small_row_mismatch (2026-11-30): a row with fire_old_ammo 1 ran for a round with none of the
;   stuff tags ptr, 20mm, shell_small_apcr, bullet (bullet added 2026-12-04, review fixes A5): the argument sits on the wrong row of a class file. The old line still
;   runs. Costs up to three stuff tests per small-round pierce.
(define "robz_fire_small_check"
	{if stuff "ptr"
		else stuff "20mm"
		else stuff "shell_small_apcr"
		; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A5): the bullet rows of tank/tank_armoredcar.inc (sac_pis, sac_rb, sac_rap,
		;   sac_rinc, sac_hmg, sac_hinc) pass fire_old_ammo 1 on purpose; a rifle or MG round is accepted here. Was: they
		;   raised robz_fire_small_row_mismatch on every pierce. Behaviour unchanged (the old line ran before too).
		else stuff "bullet"
		else
		{con "ROBZ-ALERT robz_fire_small_row_mismatch: a pierce row with fire_old_ammo 1 ran for a round that is not ptr, 20mm or shell_small_apcr, old ammunition line used, in safety_fire.inc robz_fire_small_check"}
	}
)
(define "robz_fire_pierce_elec"
	("robz_fire_step8")
	{if rand 0.03 ("robz_fire_elec_go")}
)
(define "robz_fire_old_body"
	("robz_fire_small_check")
	{if "light_tank"
		("ammunition_loads" rand(%chance) ammo(250))
		else "medium_tank"
		("ammunition_loads" rand(%chance) ammo(300))
		else "heavy_tank"
		("ammunition_loads" rand(%chance) ammo(360))
		else
		("ammunition_loads" rand(%chance) ammo(250))
	}
	("robz_fire_pierce_elec")
)
(define "robz_fire_old_turret"
	("robz_fire_small_check")
	{if "light_tank"
		("ammunition_loads" rand(%chance) ammo(250))
		else "medium_tank"
		("ammunition_loads" rand(%chance) ammo(290))
		else "heavy_tank"
		("ammunition_loads" rand(%chance) ammo(340))
		else
		("ammunition_loads" rand(%chance) ammo(250))
	}
	("robz_fire_pierce_elec")
)

; robz_fire_engine_pierce: first line of the engine branch of damage_process_pierce (the dead _burn row is gone).
;   petrol - {if rand}, the petrol chance of the row (fire_engine), e.g. ("robz_fire_engine_pierce" petrol(0.25))
(define "robz_fire_engine_pierce"
	{tags remove "fe6"}
	; 2026-12-10 owner: "Every component should have its own wear pool" (heavy HE plan point 5, build CD): worn = the body or engine pool at step 6 to 9.
	;   Was: pf_6..9 pr_6..9 ps_6..9 (front, rear and side hull pools).
	{if tagged "wp_body_6" {tags add "fe6"} else tagged "wp_body_7" {tags add "fe6"} else tagged "wp_body_8" {tags add "fe6"}
		else tagged "wp_body_9" {tags add "fe6"} else tagged "wp_engine_6" {tags add "fe6"} else tagged "wp_engine_7" {tags add "fe6"}
		else tagged "wp_engine_8" {tags add "fe6"} else tagged "wp_engine_9" {tags add "fe6"}
	}
	; 2026-11-30 owner: "60.3 a": chance from the row, petrol(%fire_engine): petrol p, diesel p x 0.4,
	;   worn (fe6) +0.05. Was: diesel 0.10 / 0.15, petrol 0.25 / 0.30 for every class.
	; ALERT robz_fire_engine_chance_high (2026-11-30): the row gives fire_engine over 0.5 (a typo, for example 25 for
	;   0.25). Rolled as given. Costs one rand per engine pierce.
	{if rand (* (- %petrol 0.5) 1000)
		{con "ROBZ-ALERT robz_fire_engine_chance_high: a pierce row gives fire_engine over 0.5, rolled as given, check the class file row, in safety_fire.inc robz_fire_engine_pierce"}
	}
	; 2026-12-10 (merge for worker I) owner: "Vehicles should be tagged petrol or diesel": fuel type through robz_ff_fuel_mark
	;   (robz_fuelfire.inc: ff_diesel or fuel_diesel = diesel). Was: the test tagged ff_diesel
	("robz_ff_fuel_mark")
	{if tagged "ffx_dsl"
		{if tagged "fe6" {if rand (+ (* %petrol 0.4) 0.05) ("robz_fire_engine_go")} else {if rand (* %petrol 0.4) ("robz_fire_engine_go")}}
		else
		{if tagged "fe6" {if rand (+ %petrol 0.05) ("robz_fire_engine_go")} else {if rand %petrol ("robz_fire_engine_go")}}
	}
	{tags remove "ffx_dsl"}
	{tags remove "fe6"}
)

; robz_fire_burst: second line of {on blast_hit} in each class block of tank.inc (after robz_open_burst). The pool
;   of safety_pool.inc ran first (tank block, inherit order) and removed its band tags, so the band of an HE burst
;   on the engine volume is looked up again here (same rung and band defines). Once per burst (fe_lock 0.1 s [T]).
(define "robz_fire_burst"
	{if tagged "destroyed"
		else tagged "fr_ammo"
		else
		; 2026-12-22: the step-8 check of a burst runs only over 0.02 (as robz_frag.inc and robz_nearmiss.inc): a badly worn tank does not
		;   roll its electrical fire on a muzzle blast (muzzle.inc, layers of 0.01). Pierces call robz_fire_step8 as before.
		;   Was: ("robz_fire_step8") on every blast
		{if min_energy 0.02 ("robz_fire_step8")}
		{if volume "engine"
			{if min_energy 3.6
				{if not tagged "fe_lock"
					{tags add "fe_lock"}
					{delay 0.1 {tags remove "fe_lock"}}
					{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
					{if hit_side front ("robz_pool_rung_front")("sg_blast_front")
						else hit_side back ("robz_pool_rung_rear")("sg_blast_rear")
					}
					{if tagged "sg_b_d" ("robz_fire_engine_try" p(0.20))
						else tagged "sg_b_h" ("robz_fire_engine_try" p(0.10))
						else tagged "sg_b_l2" ("robz_fire_engine_try" p(0.05))
						else tagged "sg_b_l1" ("robz_fire_engine_try" p(0.05))
					}
					{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
				}
			}
		}
	}
)

; ---- the fires ----
; ALERT robz_fire_double_start (2026-11-30): a fire of one kind was asked to start while one of the same kind
;   burns: a caller skipped its gate. No second fire. Costs one tag test per start.
; ALERT robz_fire_explode_zero_load (2026-11-30): an ammunition fire started with no rounds aboard
;   (no propellant band; 2026-12-04, was: explosive_amount 0 and no prop_load tag): no explosion is asked; the vehicle burns out.
{on "robz_fire_ammo"
	{if tagged "fr_ammo"
		{con "ROBZ-ALERT robz_fire_double_start: a second ammunition fire was asked for, none started, in safety_fire.inc robz_fire_ammo"}
		else
		{tags add "fr_ammo"}
		("robz_fire_fill_class")
		; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the cause stays as the detail line Ammunition on fire (component/ammo_fire, part tag ammo) on a vehicle without an end line, then the fire knock-out line of robz_endstate.inc (orange Knocked Out: On Fire, Crew Bailing, part tag end); and "knocked out can pop up after hull destroyed": on a wreck only Wreck On Fire. Was: {damage_report "ammo" "<c(FF1F00)>Ammunition fire: knocked out<c(FFFFFF)>"}
		{if not tagged "robz_end" {damage_report "ammo" "component/ammo_fire"}}
		("robz_end_fire")
		; 2026-12-05 owner: "do the ammunition reload rework if it still needs done" (job ammorework; plan of the answer to
		;   "Plan a rework of the ammo load system then based on what you stated in 162 - 1. Extrapolate
		;   based on loads of various tanks causing more risk."): one roll decides the outcome (robz_af_start below):
		;   burn-out by default, detonation on a chance that grows with the blast step of the load aboard.
		;   Was: by the propellant band: fb_e tags ammo_overload, instant detonation 0.3 when the gate was open
		;   (robz_nx_check nx_ok), then pre_explosion; fb_d ammo_overload, fb_c ammo_normal_load, fb_b and fb_a: then
		;   pre_cookoff_call. Their old sequences ended in an explosion in nearly every branch.
		{if tagged "fb_any"
			{call "robz_af_start"}
			else
			{con "ROBZ-ALERT robz_fire_explode_zero_load: an ammunition fire started with no propellant aboard, no explosion, burns out, in safety_fire.inc robz_fire_ammo"}
			{view start "fire_test"}
		}
		("robz_fire_ko")
		{tags remove "fb_a fb_b fb_c fb_d fb_e fb_any"}
	}
}

; ---- ammunition fire outcome (job ammorework, 2026-12-05) ----
; 2026-12-05 owner: "do the ammunition reload rework if it still needs done" (job ammorework). The plan it carries out
;   was the answer to the owner: "Plan a rework of the ammo load system then based on what you stated in 162 - 1.
;   Extrapolate based on loads of various tanks causing more risk." (Set 162 point 1: burn out by default, detonate
;   on a roll that grows with the load). Was: none; an ammunition fire over the explosion gate ran the old
;   pre_explosion / pre_cookoff_call sequences (general_scripts_defines.inc), which ended in an explosion in nearly
;   every branch.
; What it does (nothing here has run in the game [T]; every chance is an estimate [E])
;   1 One roll per ammunition fire, made once when the fire starts (robz_af_start), from both lines: the zone rule of
;     this file (robz_fire_ammo) and the old small-round and spall line (general_scripts_defines.inc pre_explosion and
;     pre_cookoff_call come here when the gate is open). The chance that a pierce starts an ammunition fire at all
;     stays on the propellant band (above); this only decides what the fire leads to.
;   2 The roll reads the explosive aboard at that moment through the blast step of the load gate (robz_loadgate.inc,
;     tags nx_step1..7, picked again from the live load). A half-empty vehicle sits on a lower step: less risk.
;   3 Chance by step (explosive aboard, about; examples at full load):
;       step  kg aboard     chance  examples at full load
;       1     2 to 8        0.10    M5A1 (2.7 kg)
;       2     8 to 15       0.15    Pz III J (8)
;       3     15 to 31      0.20    StuG III G (17), Panther G (23), Pz IV H (28)
;       4     31 to 62      0.25    M4A1 (32), Tiger I (44), KV-1 (56)
;       5     62 to 123     0.30    IS-2 (66), SU-152 (90), M4A3 105 (115)
;       6     123 to 246    0.35    KV-2 and Brummbaer (198)
;       7     over 246      0.40    Sturmtiger
;     Ammunition trucks and crates (robz_he_stock, robz_ammo_box): always (owner rule). Gate shut: burn-out
;     (vehicle.inc robz_nx_burnout), as before. The same chances: build/loadgate/loadgate_gen.js AF_CHANCE (table
;     column "det p" of notes/robz-vehicle-load-gates.md); keep both in step.
;   4 The outcome is kept as a tag: af_det or af_burn (af_roll = the roll was made).
;   5 Detonation: the crew bails (robz_fire_ko), the rounds burn at the hatches (robz_af_vent), and 10 to 90 s later
;     the vehicle explodes (vehicle.inc explosion: blast of the step aboard then; the turret is thrown as before).
;   6 Burn-out: the crew bails, the fast cook-off burns at the hatches (no explosion in it); at 11 s the rounds are gone
;     (robz_ck_snap, then the box is cleared), the wreck is a burnt hull with its turret on; at 250 s the slow tail of
;     single rounds (robz_cookoff.inc robz_ck_tail). vehicle.inc explosion does nothing on such a wreck (af_burn).
;   7 Direct rack hit (plan point 4; 2026-12-05 owner: "Yes double it", job ammorework2): a burster shell or HEAT jet
;     that pierces into an ammunition zone doubles the chance, cap 0.8 (robz_af_rack_mark, robz_af_roll_rack).
;     Was: not built, plain chance for every cause until the owner answered.
; Tags (entity tags only, no flag name): af_roll af_det af_burn, scratch af_go af_rack. Delays: robz_af_dt robz_af_bo
;   robz_af_tl.
; ALERT robz_af_rack_round_unknown (robz_af_rack_mark, above the ammunition roll section): a round in an ammunition
;   zone with no known burster, HEAT or solid tag; plain chance.
; ALERT robz_af_roll_twice: the outcome roll was asked a second time for one vehicle; the first outcome stays.
; ALERT robz_af_step_none: the gate is open but no blast step tag is set (a def without generated load tags, or a
;   tag-pass vehicle that is not a truck or crate): chance 0.25 used.
; ALERT robz_af_det_gate_shut: a detonation came due on a vehicle whose explosion gate is not open (af_det without
;   nx_ok); it burns out instead (robz_nx_burnout).
; ALERT robz_af_det_on_burnt (vehicle.inc explosion): an explosion was asked of a vehicle that burnt out after its
;   ammunition fire (af_burn); nothing happens.

; robz_af_roll: sets af_det or af_burn from the step tag of the live load.
; 2026-12-05 owner: "Yes double it" (job ammorework2): with af_rack (a direct rack hit, robz_af_rack_mark) every chance
;   is doubled, cap 0.8: s1 0.20, s2 0.30, s3 0.40, s4 0.50, s5 0.60, s6 0.70, s7 0.80, no step 0.50 [E]. Trucks and
;   crates stay at 1. Was: the plain chances below for every cause; af_rack did not exist.
(define "robz_af_roll_plain"
	{if tagged "nx_step7" {if rand 0.40 {tags add "af_go"}}
		else tagged "nx_step6" {if rand 0.35 {tags add "af_go"}}
		else tagged "nx_step5" {if rand 0.30 {tags add "af_go"}}
		else tagged "nx_step4" {if rand 0.25 {tags add "af_go"}}
		else tagged "nx_step3" {if rand 0.20 {tags add "af_go"}}
		else tagged "nx_step2" {if rand 0.15 {tags add "af_go"}}
		else tagged "nx_step1" {if rand 0.10 {tags add "af_go"}}
		else
		{con "ROBZ-ALERT robz_af_step_none: ammunition fire over the gate but no blast step is set, chance 0.25 used, in safety_fire.inc robz_af_roll"}
		{if rand 0.25 {tags add "af_go"}}
	}
)
(define "robz_af_roll_rack"
	{if tagged "nx_step7" {if rand 0.80 {tags add "af_go"}}
		else tagged "nx_step6" {if rand 0.70 {tags add "af_go"}}
		else tagged "nx_step5" {if rand 0.60 {tags add "af_go"}}
		else tagged "nx_step4" {if rand 0.50 {tags add "af_go"}}
		else tagged "nx_step3" {if rand 0.40 {tags add "af_go"}}
		else tagged "nx_step2" {if rand 0.30 {tags add "af_go"}}
		else tagged "nx_step1" {if rand 0.20 {tags add "af_go"}}
		else
		{con "ROBZ-ALERT robz_af_step_none: ammunition fire over the gate but no blast step is set, chance 0.50 used (direct rack hit), in safety_fire.inc robz_af_roll"}
		{if rand 0.50 {tags add "af_go"}}
	}
)
(define "robz_af_roll"
	{tags remove "af_go"}
	{if tagged "robz_he_stock" {tags add "af_go"}
		else tagged "robz_ammo_box" {tags add "af_go"}
		else tagged "af_rack" ("robz_af_roll_rack")
		else ("robz_af_roll_plain")
	}
	{if tagged "af_go" {tags add "af_det"} else {tags add "af_burn"}}
	{tags remove "af_go af_rack"}
)

; robz_af_vent: the fast cook-off at the hatches, the burning part of cookoff_hatch (general_scripts_defines.inc)
;   without its clear_inventory, kill_crew and explosion paths. Both outcomes start with it.
(define "robz_af_vent"
	{link_sound "cook_off" "detonation/cook_off"}
	{link_sound "burnup_ammo" "detonation/burnup_ammo"}
	{view start "fire_test"}
	{fire radius 4 time 20 heating 0.2}
	{if rand 0.35 {view start "smoke4_7"} {play_sound "cook_off" 1}
		else rand 0.30 {view start "smoke_cook_high_1a"} {play_sound "cook_off" 1} {play_sound "burnup_ammo" 1}
		else {view start "smoke_cook_high_1b"} {play_sound "cook_off" 1} {play_sound "burnup_ammo" 1}
	}
	{if rand 0.5 {view start "smoke4_turret"} {set "turret_flame" 1}}
	{if rand 0.3 ("small_expl_rand_cookoff")}
	{delay 8 3 ("small_expl_rand_cookoff")}
	{delay 15 5
		{view stop "smoke4_7"}
		{view stop "smoke_cook_high_1a"}
		{view stop "smoke_cook_high_1b"}
		{view stop "smoke4_turret"}
		{view start "smoke4_5"}
		{if "turret_flame" {view start "smoke4_15"}}
		{stop_sound "burnup_ammo"}
		{stop_sound "cook_off"}
		{delay 9 {view start "smoke4_9"}}
	}
)

; robz_af_start: the one roll and its outcome. Callers: robz_fire_ammo (above), pre_explosion and pre_cookoff_call
;   (general_scripts_defines.inc, gate open, not yet rolled).
{on "robz_af_start"
	{if tagged "af_roll"
		{con "ROBZ-ALERT robz_af_roll_twice: the ammunition fire outcome was asked twice, the first outcome stays, in safety_fire.inc robz_af_start"}
		else
		{tags add "af_roll"}
		{if not tagged "fr_ammo"	; the old small-round and spall line comes here without robz_fire_ammo
			{tags add "fr_ammo"}
			; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the cause stays as the detail line Ammunition on fire (component/ammo_fire, part tag ammo) on a vehicle without an end line, then the fire knock-out line of robz_endstate.inc (orange Knocked Out: On Fire, Crew Bailing, part tag end); and "knocked out can pop up after hull destroyed": on a wreck only Wreck On Fire. Was: {damage_report "ammo" "<c(FF1F00)>Ammunition fire: knocked out<c(FFFFFF)>"}
			{if not tagged "robz_end" {damage_report "ammo" "component/ammo_fire"}}
			("robz_end_fire")
		}
		("robz_nx_check")
		{if tagged "nx_ok"
			{if tagged "nx_gen" {if not tagged "nx_cap" ("robz_nx_step_repick")}}	; the step of the load aboard now
			("robz_af_roll")
			("robz_fire_ko")
			("robz_af_vent")
			{if tagged "af_det"
				{delay 50 40 "robz_af_dt" {call "robz_af_detonate"}}	; 10 to 90 s
				else
				{delay 11 "robz_af_bo" {call "robz_af_burnt"}}	; after the last crew_emit of robz_fire_ko (9 s)
				{delay 250 "robz_af_tl"
					{view stop "smoke4_9"}
					{view start "smoke4_13"}
					; 2026-12-06 owner: "The amunition cook off keeps happening." and "same tank cook off fx multiple times" (job scrfix1, diagnosis cook1): no slow tail after the fast cook-off at the hatches, the rounds burnt at 11 s (robz_af_burnt). Was: {call "robz_ck_tail"}
				}
			}
			else
			{call "robz_nx_burnout"}
		}
	}
}
; robz_af_detonate: the detonation, 10 to 90 s after the fire started.
{on "robz_af_detonate"
	{if able "exploded"	; exploded meanwhile (an outside blast): nothing more
		else not tagged "nx_ok"
		{con "ROBZ-ALERT robz_af_det_gate_shut: a detonation came due but the explosion gate is not open, burns out instead, in safety_fire.inc robz_af_detonate"}
		{call "robz_nx_burnout"}
		else
		{stop_sound "cook_off"}
		{stop_sound "burnup_ammo"}
		{call "explosion"}
	}
}
; robz_af_burnt: the burnt hull, 11 s after the fire started: the rounds are gone, the turret stays on.
{on "robz_af_burnt"
	{kill_crew}
	{call "robz_ck_snap"}
	{clear_inventory}
	{set "ammo_cooked" 1}
	{tags add "destroyed"}
	{damage_report "body" "<c(FF8C00)>Burnt out<c(FFFFFF)>"}
	{call "engine fullstop"}
	{components destroy}
	{set "no_burn_volumes" 1}
	{set_skeleton "_xx" sync}
}

; ALERT robz_fire_out_but_burning (2026-11-30): the engine fire was put out while the old fuel chain
;   (general_scripts_defines.inc fuel_leak / fuel_fire, flag fuel_fire) burns the same view "fuel_fire": the view
;   is kept, so the old fire still shows. Costs one flag test per put-out.
{on "robz_fire_engine"
	{if tagged "fr_eng"
		{con "ROBZ-ALERT robz_fire_double_start: a second engine fire was asked for, none started, in safety_fire.inc robz_fire_engine"}
		else
		{tags add "fr_eng"}
		{damage_report "engine" "<c(FF8C00)>Engine fire<c(FFFFFF)>"}
		{view start "fuel_fire"}
		{delay 10
			{if tagged "destroyed"	; knocked out meanwhile: it burns on, no roll
				else rand 0.5
				{tags remove "fr_eng"}
				{if "fuel_fire"
					{con "ROBZ-ALERT robz_fire_out_but_burning: the engine fire was put out while the old fuel fire burns the same view, view kept, in safety_fire.inc robz_fire_engine"}
					else
					{view stop "fuel_fire"}
				}
				{damage_report "engine" "<c(00FF00)>Engine fire put out<c(FFFFFF)>"}
				; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken engine that burned: 0.5 destroyed (a working engine is not touched).
				;   Was: the fire never touched the engine part.
				{if broken "engine" 1 ("robz_rb" p(engine) k(0.5) r(engine_destroyed))}
				else
				{call "robz_fire_spread"}
			}
		}
	}
}

{on "robz_fire_elec"
	{if tagged "fr_elec"
		{con "ROBZ-ALERT robz_fire_double_start: a second electrical fire was asked for, none started, in safety_fire.inc robz_fire_elec"}
		else
		{tags add "fr_elec"}
		{damage_report "body" "<c(FF8C00)>Electrical fire<c(FFFFFF)>"}
		{view start "fire_test"}
		{delay 10
			{if tagged "destroyed"	; knocked out meanwhile: it burns on, no roll
				else rand 0.7
				{tags remove "fr_elec"}
				{if not tagged "fr_comp" {view stop "fire_test"}}
				{damage_report "body" "<c(00FF00)>Electrical fire put out<c(FFFFFF)>"}
				else
				{call "robz_fire_spread"}
			}
		}
	}
}

; robz_fire_spread: an engine or electrical fire not put out becomes a fighting compartment fire: the racks catch
;   by the zone rule (every compartment fire reaches the loaded zones [I]), else the vehicle burns out. Both = dead.
; ALERT robz_fire_spread_loop (2026-11-30): a second spread on a vehicle that is not knocked out (plan A7
;   FIRE_SPREAD_LOOP). Every spread ends in a knock-out, so this should never run. No second spread.
{on "robz_fire_spread"
	{if tagged "destroyed"	; already knocked out (both fires failed, or another cause): nothing more
		else tagged "fr_spread"
		{con "ROBZ-ALERT robz_fire_spread_loop: a fire spread twice on a vehicle not knocked out, no second spread, in safety_fire.inc robz_fire_spread"}
		else
		{tags add "fr_spread fr_comp"}
		; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the fire knock-out line of robz_endstate.inc, part tag end, orange Knocked Out: On Fire, Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": on a wreck only Wreck On Fire (part tag end_fire), on a vehicle already knocked out nothing. Was: {damage_report "crew" "<c(FF1F00)>Fire in the fighting compartment: knocked out<c(FFFFFF)>"}
		("robz_end_fire")
		{view start "fire_test"}
		("robz_fire_tags")
		("robz_fire_fill_class")
		{if tagged "fb_any"	; 2026-12-04 owner: "Handle propellants as well" (job cookoff build 1, with "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): propellant aboard (fb_any), was explosive_amount 0
			("robz_fire_ammo_roll")
			{tags remove "fb_a fb_b fb_c fb_d fb_e fb_any"}
		}
		("robz_fire_ko")
	}
}

; robz_fire_contents: the E3 contents roll of safety_open.inc (plan A9.3): an evacuated vehicle under a near
;   burst. One rand: ammunition fire 0.05, else one module 0.10 (the gun sight, robz_mod_sight of
;   safety_modules.inc; no radio module exists).
; 2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition is for the most part":
;   one plain 0.05 line. Was: 0.0125 / 0.03 / 0.05 by storage tag (0.05 = the plain case kept here).
{on "robz_fire_contents"
	{if tagged "fr_ammo"
		else tagged "destroyed"
		else
		("robz_fire_tags")
		("robz_fire_fill_class")
		{if tagged "fb_any"	; 2026-12-04 owner: "Handle propellants as well" (job cookoff build 1, with "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): propellant aboard (fb_any), was explosive_amount 0
			{tags remove "fb_a fb_b fb_c fb_d fb_e fb_any"}
			{if rand 0.05 {call "robz_fire_ammo"} else rand 0.1053 ("robz_mod_sight")}
			else
			{if rand 0.1 ("robz_mod_sight")}
		}
	}
}
