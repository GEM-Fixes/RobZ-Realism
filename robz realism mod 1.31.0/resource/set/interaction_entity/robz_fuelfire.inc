; ============================================================================================================
; robz_fuelfire.inc - incendiary engine fire and fuel tank fire for soft vehicles (RobZ Realism 1.31.0, AS64)
; ============================================================================================================
; 2026-12-10 owner: "greatly increase fire chance on engine hits via incendiary ammo", then "engine penetrations
;   that is. Go by realistic numbers", "Vehicles should be tagged petrol or diesel" and "fuel tanks should
;   probably have their own fire control since most of them are outside and had controls for this."
;   New file, defines only (heavy HE wave 27, build I). Must be included by entity.set BEFORE car.inc, e.g. right
;   after robz_sa_class.inc. Was: none.
; Users:   car.inc (car: on pierce engine rows sac_rinc / sac_hinc, on break_armor pierce fuel volume)
; Reads:   class tags of robz_sa_class.inc (sac_*), stuff tags ptr zenite shell; vehicle fuel tags ff_diesel
;          (safety_fire.inc, written by safetygen), fuel_diesel and fuel_petrol (worker T, wave 27). No tag = petrol.
; Rule:    only a round that PIERCES the engine or fuel tank volume rolls here (on pierce / break_armor pierce).
;          No stowage-type factor. Shell blast values, ranges and elevation are not touched.
; Sources: notes/robz-heavy-he-build-I.md, section "Sources for incendiary fire chances". Every number is [I]
;          (a pick from thin, mostly secondary figures); tune them in the two blocks below only.
; Alerts:  robz_ff_fuel_tag_missing   a vehicle with no fuel tag rolled a fire chance; petrol used (once per vehicle)
;          robz_ff_fuel_both          a vehicle carries a diesel and a petrol tag; diesel used
;          robz_ff_fuel_stuff_unknown a non-bullet round pierced a fuel tank with none of ptr zenite shell; no fire roll
;          robz_ff_fuel_no_class      a bullet pierced a fuel tank with no calibre class tag; no fire roll
; Tags:    ffx_dsl (scratch: diesel, removed at the end of each define), ffx_warn (once: alert given),
;          ff_fuel_fire (a fuel tank fire burns now; a second one is not started)
; ------------------------------------------------------------------------------------------------------------

; ---- fuel type of the vehicle (scratch tag ffx_dsl) ----
(define "robz_ff_fuel_mark"
	{tags remove "ffx_dsl"}
	{if tagged "ff_diesel" {tags add "ffx_dsl"}
		else tagged "fuel_diesel" {tags add "ffx_dsl"}
		else tagged "fuel_petrol"
		else
		{if not tagged "ffx_warn"
			{tags add "ffx_warn"}
			{con "ROBZ-ALERT robz_ff_fuel_tag_missing: a vehicle with none of ff_diesel fuel_diesel fuel_petrol rolled a fire chance, petrol used, in robz_fuelfire.inc robz_ff_fuel_mark"}
		}
	}
	{if tagged "fuel_petrol" {if tagged "ffx_dsl"
		{con "ROBZ-ALERT robz_ff_fuel_both: a vehicle carries a diesel tag and fuel_petrol, diesel used, in robz_fuelfire.inc robz_ff_fuel_mark"}
	}}
)

; ============================================================================================================
; TUNING BLOCK 1 - engine fire per PENETRATING engine hit, incendiary bullets [I]
;   class      round examples                              today  petrol  diesel (= petrol x 0.4, as safety_fire.inc)
;   sac_rinc   7.62 B-32 API (dt29_mag ap, rus_mg_belt ap)  0.10   0.20    0.08
;   sac_hinc   .50 M8 API (hmgun inc), 12.7 B-32 (dshk)     0.20   0.40    0.16
;   Ball, AP, HMG ball, AT rifle, 20 mm and shells keep their rows in car.inc unchanged.
; ============================================================================================================
(define "robz_ff_engine_rinc"
	("robz_ff_fuel_mark")
	{if tagged "ffx_dsl" {if rand 0.08 {call "_burn"}} else {if rand 0.20 {call "_burn"}}}
	{tags remove "ffx_dsl"}
)
(define "robz_ff_engine_hinc"
	("robz_ff_fuel_mark")
	{if tagged "ffx_dsl" {if rand 0.16 {call "_burn"}} else {if rand 0.40 {call "_burn"}}}
	{tags remove "ffx_dsl"}
)

; ============================================================================================================
; TUNING BLOCK 2 - fuel tank fire per PENETRATING hit on the fuel volume (soft vehicles: the tank is outside) [I]
;   class / stuff        petrol  diesel (= petrol x 0.25)
;   sac_pis              0       0
;   sac_rb  rifle ball   0.03    0.0075
;   sac_rap rifle AP     0.03    0.0075
;   sac_rinc rifle API   0.20    0.05
;   sac_hmg HMG ball/AP  0.06    0.015
;   sac_hinc HMG API     0.45    0.1125
;   ptr  AT rifle        0.06    0.015
;   zenite 20-40 mm      0.15    0.0375
;   shell                0.30    0.075
;   Fire control (the fire is put out or burns itself out on the outside tank): 0.30 contained, 0.70 it reaches the
;   vehicle and burns it out (call burn, as an engine fire). Time from the hit to the outcome 4 to 10 s.
; ============================================================================================================
(define "robz_ff_fuel_go"
	{if not burned {if not tagged "ff_fuel_fire"
		{tags add "ff_fuel_fire"}
		{spawn "tank_die_particle"}
		{volumes "fuel" disable bullet contact blast}
		{delay 7 3
			{tags remove "ff_fuel_fire"}
			{if rand 0.70 {call "burn"}}
		}
	}}
)
(define "robz_ff_fuel_roll"
	{if tagged "ffx_dsl" {if rand (* %p 0.25) ("robz_ff_fuel_go")} else {if rand %p ("robz_ff_fuel_go")}}
)
; bullet branch: after robz_sa_class (class tags set), before robz_sa_class_clear
(define "robz_ff_fuel_bullet"
	("robz_ff_fuel_mark")
	{if tagged "sac_rb" ("robz_ff_fuel_roll" p(0.03))
		else tagged "sac_rap" ("robz_ff_fuel_roll" p(0.03))
		else tagged "sac_rinc" ("robz_ff_fuel_roll" p(0.20))
		else tagged "sac_hmg" ("robz_ff_fuel_roll" p(0.06))
		else tagged "sac_hinc" ("robz_ff_fuel_roll" p(0.45))
		else tagged "sac_pis"
		else
		{con "ROBZ-ALERT robz_ff_fuel_no_class: a bullet pierced a fuel tank with no calibre class tag, no fire roll, in robz_fuelfire.inc robz_ff_fuel_bullet"}
	}
	{tags remove "ffx_dsl"}
)
; every round without the bullet tag
(define "robz_ff_fuel_other"
	("robz_ff_fuel_mark")
	{if stuff "ptr" ("robz_ff_fuel_roll" p(0.06))
		else stuff "zenite" ("robz_ff_fuel_roll" p(0.15))
		else stuff "shell" ("robz_ff_fuel_roll" p(0.30))
		else
		{con "ROBZ-ALERT robz_ff_fuel_stuff_unknown: a round without bullet ptr zenite shell tags pierced a fuel tank, no fire roll, in robz_fuelfire.inc robz_ff_fuel_other"}
	}
	{tags remove "ffx_dsl"}
)
