; robz_cookoff.inc - slow cook-off of a burning vehicle and its propellant band (RobZ Realism, hand-written).
; 2026-12-04 owner: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."
;   then: "Handle propellants as well" (job cookoff build 1), then: "Yes, tanks too" (Build 2: tanks above their gate get the tail).
; Included by entity.set after robz_cookoff_gen.inc (generated rows) and before vehicle.inc. Defines only; the
;   handlers come in through ("robz_ck_handlers"), expanded once in the vehicle block of vehicle.inc.
; Design: E:\arsenal-tmp\wave23\cookoff\survey.md section 3. Every number is an estimate [E]; nothing has run in
;   the game [T]. Time scale 1:10 (1 real minute = 6 game seconds), last event by 90 s, end at 100 s.
; 2026-12-11 owner: "The throw sparks up fx during a cook off still continues to happen long after (many minutes) the model died"
;   then: "Do the proposed fixes to the fx." (job wave29 COOK). Cap 90 s [I] (define robz_ck_cut_arm, one number), end 10 s after
;   the cap, every event time below x 0.25; counts and load bands unchanged. Was: last event by 360 s, end at
;   420 s, the times x 4 of the table below.
;
; Who gets it
;   Build 1  robz_ck_start, called at the end of vehicle.inc robz_nx_burnout: every vehicle that burns out (no
;            meaningful explosives, or a tank under its gate). Box intact then: shares and propellant read live.
;            Start fire by propellant band, single events, one roll for the late mass event (block MASS EVENT).
;   Build 2  robz_ck_snap (general_scripts_defines.inc, before the clear_inventory of the fast cook-off) keeps the
;            shares and the propellant band as tags; robz_ck_tail (at the 250 s smoke step) runs single events
;            from that snapshot. No start fire (the fast cook-off burnt), no mass event, nothing if it exploded.
;            The fast cook-off itself (its chances, its explosion, its clear_inventory) is unchanged.
;   Never    guns and mortars (cannon.inc overloads refuse with an alert), defs without robz_ckv.
;
; Events per kind (def tag robz_ck<k>_<n> = n events at a full box, scaled by the share band at the start)
;   kind  what                  first (s)      next (s)    what one event does
;   p     propellant flash      3.75 +-2.5     2.5 +-2     flash, burnup sound, fire r3 t8 (count by band 2/4/6/8)
;   y     small arms cook-off   12.5 +-10      5 +-3.75    sparkles and sound, no damage (6 if robz_cksa)
;   c     20-25 mm round        10 +-7.5       3.75 +-2.5  0.5 own HE blast, else sparkles
;   g     frag grenade          15 +-7.5       5 +-3.75    0.7 own blast, else flash
;   t     AT grenade            15 +-7.5       5 +-3.75    0.5 own blast, else flash + fire r1 t10
;   r     launcher round        9 +-6          3.75 +-2.5  0.5 motor flare, else 0.6 warhead blast, else burn
;   b     mortar bomb           22.5 +-7.5     6.25 +-3.75 flash, then 0.25 own blast
;   s     gun-load shell        30 +-15        6.25 +-3.75 0.3 own HE blast, else flash + fire r2 t10
;   a     AP mine               26.25 +-18.75  7.5 +-5     0.5 own blast, else flash + fire r1 t10
;   m     AT mine               26.25 +-18.75  7.5 +-5     fierce burn, fire r2 t20, no blast
;   d     demolition charge     41.25 +-26.25  10 +-5      fierce burn, fire r2 t20, no blast
;   2026-12-11 (owner "Do the proposed fixes to the fx."): times above x 0.25 so the counts play out inside the 90 s cap.
;   Was: p 15 +-10 / 10 +-8, y 50 +-40 / 20 +-15, c 40 +-30 / 15 +-10, g and t 60 +-30 / 20 +-15,
;   r 36 +-24 / 15 +-10, b 90 +-30 / 25 +-15, s 120 +-60 / 25 +-15, a and m 105 +-75 / 30 +-20, d 165 +-105 / 40 +-20.
;   Own blast = the blastwave layers of the item file (robz_cookoff_gen.inc robz_ck_blast_<k>), unchanged.
;   Share bands 100/75/50/25/10 scale the count: 8 -> 8 6 4 2 1, 6 -> 6 5 3 2 1, 4 -> 4 3 2 1 1, 3 -> 3 2 2 1 1,
;   2 -> 2 2 1 1 1, 1 -> 1. Band 0: none. Kit kinds (g t r b a m d) read ck_kit, gun kinds (c s) ck_gun.
;
; Tags (entity tags only, no flag name)
;   def (generator)  robz_ckv robz_pm_<id> robz_prk_<kg> robz_cksa robz_cktail robz_ck<k>_<n> robz_cki_<k>_<item>
;                    robz_ckk_<kg> robz_ckq_big|mid|small
;   state            ck_on ck_tail ck_snap ck_done ck_mass ck_lt ck_stop ck_cap, shares ck_kit<b> ck_gun<b> ck_now<b>,
;                    propellant copy ck_pb_a..ck_pb_e, counters ck_<k>1..ck_<k>8 ck_<k>on ck_<k>last
;   scratch          ck_go ck_fire ck_mgo pb_* (robz_prop_band_read)
;
; Alerts (notes/robz-script-alerts.md, section "Slow cook-off and propellant")
;   robz_ck_double_start robz_ck_box_tags_missing robz_ck_item_row_missing (generated) robz_ck_on_gate_ok
;   robz_ck_gun_called (cannon.inc) robz_ck_box_looted robz_ck_mass_step_none (generated) robz_ck_event_after_end
;   robz_ck_share_band_none (generated) robz_ck_tail_no_snap robz_ck_tail_refused robz_prop_tag_missing
;   robz_prop_mass_row_missing robz_prop_mass_under_empty robz_prop_load_over_base
;   robz_ck_overrun (2026-12-11)

; ==================================================================== CAP (2026-12-11)
; 2026-12-11 owner: "The throw sparks up fx during a cook off still continues to happen long after (many minutes) the model died"
;   then: "Do the proposed fixes to the fx." (job wave29 COOK)
; robz_ck_cut_arm: the cap of the slow cook-off, the one number to change: no new event after 90 s [I]
;   (robz_ck_cut sets ck_cap, kills the event timers, ends the mode 10 s later). Used by robz_ck_start
;   (Build 1) and robz_ck_tail (Build 2). Was: delay 360 written in both handlers.
(define "robz_ck_cut_arm"
	{delay 90 "robz_ck_cut" {call "robz_ck_cut"}}
)

; ==================================================================== MASS EVENT CHANCES (owner decision)
; 2026-12-04 owner decision: the chance of one late mass event over the whole fire, by the class of the own box
;   (generator tag robz_ckq_): big = AT mines + demolition over 20 kg, mid = over 2 kg (2 kg or less: none),
;   small = grenades, launcher rounds, mortar bombs, AP mines over 2 kg. One roll at the start; the event comes
;   late (big 60 +-15 s, mid 50 +-15 s, small 37.5 +-15 s) and blasts what is left on the 0zzzt step ladder.
;   2026-12-11 (owner "Do the proposed fixes to the fx."): x 0.25 to fit the 90 s cap. Was: big 240 +-60, mid 200 +-60, small 150 +-60.
;   Build 1 only; the Build 2 tail has no mass event.
;      class   chance
;      big     0.25
;      mid     0.10
;      small   0.05
(define "robz_ck_mass_roll"
	{tags remove "ck_mgo"}
	{if tagged "robz_ckq_big"	{if rand 0.25 {tags add "ck_mgo"}}
		else tagged "robz_ckq_mid"	{if rand 0.10 {tags add "ck_mgo"}}
		else tagged "robz_ckq_small"	{if rand 0.05 {tags add "ck_mgo"}}
	}
	{if tagged "ck_mgo"
		{tags remove "ck_mgo"}
		{if tagged "robz_ckq_big"	{delay 60 15 "robz_ck_mx" {call "robz_ck_mass"}}
			else tagged "robz_ckq_mid"	{delay 50 15 "robz_ck_mx" {call "robz_ck_mass"}}
			else	{delay 37.5 15 "robz_ck_mx" {call "robz_ck_mass"}}
		}
	}
)
; ==================================================================== end of the mass event chances

; robz_ck_pb_copy: keeps the propellant band read just before (pb_a..pb_e) as ck_pb_a..ck_pb_e.
(define "robz_ck_pb_copy"
	{tags remove "ck_pb_a ck_pb_b ck_pb_c ck_pb_d ck_pb_e"}
	{if tagged "pb_e" {tags add "ck_pb_e"} else tagged "pb_d" {tags add "ck_pb_d"} else tagged "pb_c" {tags add "ck_pb_c"} else tagged "pb_b" {tags add "ck_pb_b"} else tagged "pb_a" {tags add "ck_pb_a"}}
)

; robz_ck_init: event counts from the def tags and the share bands, then the first event of each kind.
(define "robz_ck_init"
	{if tagged "ck_pb_e" {tags add "ck_p8 ck_pon"} else tagged "ck_pb_d" {tags add "ck_p8 ck_pon"} else tagged "ck_pb_c" {tags add "ck_p6 ck_pon"} else tagged "ck_pb_b" {tags add "ck_p4 ck_pon"} else tagged "ck_pb_a" {tags add "ck_p2 ck_pon"}}
	{if tagged "robz_cksa" {tags add "ck_y6 ck_yon"}}
	{if tagged "robz_ckc_8"	{if tagged "ck_gun100" {tags add "ck_c8 ck_con"} else tagged "ck_gun75" {tags add "ck_c6 ck_con"} else tagged "ck_gun50" {tags add "ck_c4 ck_con"} else tagged "ck_gun25" {tags add "ck_c2 ck_con"} else tagged "ck_gun10" {tags add "ck_c1 ck_con"}}
		else tagged "robz_ckc_6"	{if tagged "ck_gun100" {tags add "ck_c6 ck_con"} else tagged "ck_gun75" {tags add "ck_c5 ck_con"} else tagged "ck_gun50" {tags add "ck_c3 ck_con"} else tagged "ck_gun25" {tags add "ck_c2 ck_con"} else tagged "ck_gun10" {tags add "ck_c1 ck_con"}}
		else tagged "robz_ckc_4"	{if tagged "ck_gun100" {tags add "ck_c4 ck_con"} else tagged "ck_gun75" {tags add "ck_c3 ck_con"} else tagged "ck_gun50" {tags add "ck_c2 ck_con"} else tagged "ck_gun25" {tags add "ck_c1 ck_con"} else tagged "ck_gun10" {tags add "ck_c1 ck_con"}}
		else tagged "robz_ckc_3"	{if tagged "ck_gun100" {tags add "ck_c3 ck_con"} else tagged "ck_gun75" {tags add "ck_c2 ck_con"} else tagged "ck_gun50" {tags add "ck_c2 ck_con"} else tagged "ck_gun25" {tags add "ck_c1 ck_con"} else tagged "ck_gun10" {tags add "ck_c1 ck_con"}}
		else tagged "robz_ckc_2"	{if tagged "ck_gun100" {tags add "ck_c2 ck_con"} else tagged "ck_gun75" {tags add "ck_c2 ck_con"} else tagged "ck_gun50" {tags add "ck_c1 ck_con"} else tagged "ck_gun25" {tags add "ck_c1 ck_con"} else tagged "ck_gun10" {tags add "ck_c1 ck_con"}}
		else tagged "robz_ckc_1"	{if tagged "ck_gun100" {tags add "ck_c1 ck_con"} else tagged "ck_gun75" {tags add "ck_c1 ck_con"} else tagged "ck_gun50" {tags add "ck_c1 ck_con"} else tagged "ck_gun25" {tags add "ck_c1 ck_con"} else tagged "ck_gun10" {tags add "ck_c1 ck_con"}}
	}
	{if tagged "robz_ckg_8"	{if tagged "ck_kit100" {tags add "ck_g8 ck_gon"} else tagged "ck_kit75" {tags add "ck_g6 ck_gon"} else tagged "ck_kit50" {tags add "ck_g4 ck_gon"} else tagged "ck_kit25" {tags add "ck_g2 ck_gon"} else tagged "ck_kit10" {tags add "ck_g1 ck_gon"}}
		else tagged "robz_ckg_6"	{if tagged "ck_kit100" {tags add "ck_g6 ck_gon"} else tagged "ck_kit75" {tags add "ck_g5 ck_gon"} else tagged "ck_kit50" {tags add "ck_g3 ck_gon"} else tagged "ck_kit25" {tags add "ck_g2 ck_gon"} else tagged "ck_kit10" {tags add "ck_g1 ck_gon"}}
		else tagged "robz_ckg_4"	{if tagged "ck_kit100" {tags add "ck_g4 ck_gon"} else tagged "ck_kit75" {tags add "ck_g3 ck_gon"} else tagged "ck_kit50" {tags add "ck_g2 ck_gon"} else tagged "ck_kit25" {tags add "ck_g1 ck_gon"} else tagged "ck_kit10" {tags add "ck_g1 ck_gon"}}
		else tagged "robz_ckg_3"	{if tagged "ck_kit100" {tags add "ck_g3 ck_gon"} else tagged "ck_kit75" {tags add "ck_g2 ck_gon"} else tagged "ck_kit50" {tags add "ck_g2 ck_gon"} else tagged "ck_kit25" {tags add "ck_g1 ck_gon"} else tagged "ck_kit10" {tags add "ck_g1 ck_gon"}}
		else tagged "robz_ckg_2"	{if tagged "ck_kit100" {tags add "ck_g2 ck_gon"} else tagged "ck_kit75" {tags add "ck_g2 ck_gon"} else tagged "ck_kit50" {tags add "ck_g1 ck_gon"} else tagged "ck_kit25" {tags add "ck_g1 ck_gon"} else tagged "ck_kit10" {tags add "ck_g1 ck_gon"}}
		else tagged "robz_ckg_1"	{if tagged "ck_kit100" {tags add "ck_g1 ck_gon"} else tagged "ck_kit75" {tags add "ck_g1 ck_gon"} else tagged "ck_kit50" {tags add "ck_g1 ck_gon"} else tagged "ck_kit25" {tags add "ck_g1 ck_gon"} else tagged "ck_kit10" {tags add "ck_g1 ck_gon"}}
	}
	{if tagged "robz_ckt_8"	{if tagged "ck_kit100" {tags add "ck_t8 ck_ton"} else tagged "ck_kit75" {tags add "ck_t6 ck_ton"} else tagged "ck_kit50" {tags add "ck_t4 ck_ton"} else tagged "ck_kit25" {tags add "ck_t2 ck_ton"} else tagged "ck_kit10" {tags add "ck_t1 ck_ton"}}
		else tagged "robz_ckt_6"	{if tagged "ck_kit100" {tags add "ck_t6 ck_ton"} else tagged "ck_kit75" {tags add "ck_t5 ck_ton"} else tagged "ck_kit50" {tags add "ck_t3 ck_ton"} else tagged "ck_kit25" {tags add "ck_t2 ck_ton"} else tagged "ck_kit10" {tags add "ck_t1 ck_ton"}}
		else tagged "robz_ckt_4"	{if tagged "ck_kit100" {tags add "ck_t4 ck_ton"} else tagged "ck_kit75" {tags add "ck_t3 ck_ton"} else tagged "ck_kit50" {tags add "ck_t2 ck_ton"} else tagged "ck_kit25" {tags add "ck_t1 ck_ton"} else tagged "ck_kit10" {tags add "ck_t1 ck_ton"}}
		else tagged "robz_ckt_3"	{if tagged "ck_kit100" {tags add "ck_t3 ck_ton"} else tagged "ck_kit75" {tags add "ck_t2 ck_ton"} else tagged "ck_kit50" {tags add "ck_t2 ck_ton"} else tagged "ck_kit25" {tags add "ck_t1 ck_ton"} else tagged "ck_kit10" {tags add "ck_t1 ck_ton"}}
		else tagged "robz_ckt_2"	{if tagged "ck_kit100" {tags add "ck_t2 ck_ton"} else tagged "ck_kit75" {tags add "ck_t2 ck_ton"} else tagged "ck_kit50" {tags add "ck_t1 ck_ton"} else tagged "ck_kit25" {tags add "ck_t1 ck_ton"} else tagged "ck_kit10" {tags add "ck_t1 ck_ton"}}
		else tagged "robz_ckt_1"	{if tagged "ck_kit100" {tags add "ck_t1 ck_ton"} else tagged "ck_kit75" {tags add "ck_t1 ck_ton"} else tagged "ck_kit50" {tags add "ck_t1 ck_ton"} else tagged "ck_kit25" {tags add "ck_t1 ck_ton"} else tagged "ck_kit10" {tags add "ck_t1 ck_ton"}}
	}
	{if tagged "robz_ckr_8"	{if tagged "ck_kit100" {tags add "ck_r8 ck_ron"} else tagged "ck_kit75" {tags add "ck_r6 ck_ron"} else tagged "ck_kit50" {tags add "ck_r4 ck_ron"} else tagged "ck_kit25" {tags add "ck_r2 ck_ron"} else tagged "ck_kit10" {tags add "ck_r1 ck_ron"}}
		else tagged "robz_ckr_6"	{if tagged "ck_kit100" {tags add "ck_r6 ck_ron"} else tagged "ck_kit75" {tags add "ck_r5 ck_ron"} else tagged "ck_kit50" {tags add "ck_r3 ck_ron"} else tagged "ck_kit25" {tags add "ck_r2 ck_ron"} else tagged "ck_kit10" {tags add "ck_r1 ck_ron"}}
		else tagged "robz_ckr_4"	{if tagged "ck_kit100" {tags add "ck_r4 ck_ron"} else tagged "ck_kit75" {tags add "ck_r3 ck_ron"} else tagged "ck_kit50" {tags add "ck_r2 ck_ron"} else tagged "ck_kit25" {tags add "ck_r1 ck_ron"} else tagged "ck_kit10" {tags add "ck_r1 ck_ron"}}
		else tagged "robz_ckr_3"	{if tagged "ck_kit100" {tags add "ck_r3 ck_ron"} else tagged "ck_kit75" {tags add "ck_r2 ck_ron"} else tagged "ck_kit50" {tags add "ck_r2 ck_ron"} else tagged "ck_kit25" {tags add "ck_r1 ck_ron"} else tagged "ck_kit10" {tags add "ck_r1 ck_ron"}}
		else tagged "robz_ckr_2"	{if tagged "ck_kit100" {tags add "ck_r2 ck_ron"} else tagged "ck_kit75" {tags add "ck_r2 ck_ron"} else tagged "ck_kit50" {tags add "ck_r1 ck_ron"} else tagged "ck_kit25" {tags add "ck_r1 ck_ron"} else tagged "ck_kit10" {tags add "ck_r1 ck_ron"}}
		else tagged "robz_ckr_1"	{if tagged "ck_kit100" {tags add "ck_r1 ck_ron"} else tagged "ck_kit75" {tags add "ck_r1 ck_ron"} else tagged "ck_kit50" {tags add "ck_r1 ck_ron"} else tagged "ck_kit25" {tags add "ck_r1 ck_ron"} else tagged "ck_kit10" {tags add "ck_r1 ck_ron"}}
	}
	{if tagged "robz_ckb_8"	{if tagged "ck_kit100" {tags add "ck_b8 ck_bon"} else tagged "ck_kit75" {tags add "ck_b6 ck_bon"} else tagged "ck_kit50" {tags add "ck_b4 ck_bon"} else tagged "ck_kit25" {tags add "ck_b2 ck_bon"} else tagged "ck_kit10" {tags add "ck_b1 ck_bon"}}
		else tagged "robz_ckb_6"	{if tagged "ck_kit100" {tags add "ck_b6 ck_bon"} else tagged "ck_kit75" {tags add "ck_b5 ck_bon"} else tagged "ck_kit50" {tags add "ck_b3 ck_bon"} else tagged "ck_kit25" {tags add "ck_b2 ck_bon"} else tagged "ck_kit10" {tags add "ck_b1 ck_bon"}}
		else tagged "robz_ckb_4"	{if tagged "ck_kit100" {tags add "ck_b4 ck_bon"} else tagged "ck_kit75" {tags add "ck_b3 ck_bon"} else tagged "ck_kit50" {tags add "ck_b2 ck_bon"} else tagged "ck_kit25" {tags add "ck_b1 ck_bon"} else tagged "ck_kit10" {tags add "ck_b1 ck_bon"}}
		else tagged "robz_ckb_3"	{if tagged "ck_kit100" {tags add "ck_b3 ck_bon"} else tagged "ck_kit75" {tags add "ck_b2 ck_bon"} else tagged "ck_kit50" {tags add "ck_b2 ck_bon"} else tagged "ck_kit25" {tags add "ck_b1 ck_bon"} else tagged "ck_kit10" {tags add "ck_b1 ck_bon"}}
		else tagged "robz_ckb_2"	{if tagged "ck_kit100" {tags add "ck_b2 ck_bon"} else tagged "ck_kit75" {tags add "ck_b2 ck_bon"} else tagged "ck_kit50" {tags add "ck_b1 ck_bon"} else tagged "ck_kit25" {tags add "ck_b1 ck_bon"} else tagged "ck_kit10" {tags add "ck_b1 ck_bon"}}
		else tagged "robz_ckb_1"	{if tagged "ck_kit100" {tags add "ck_b1 ck_bon"} else tagged "ck_kit75" {tags add "ck_b1 ck_bon"} else tagged "ck_kit50" {tags add "ck_b1 ck_bon"} else tagged "ck_kit25" {tags add "ck_b1 ck_bon"} else tagged "ck_kit10" {tags add "ck_b1 ck_bon"}}
	}
	{if tagged "robz_cks_8"	{if tagged "ck_gun100" {tags add "ck_s8 ck_son"} else tagged "ck_gun75" {tags add "ck_s6 ck_son"} else tagged "ck_gun50" {tags add "ck_s4 ck_son"} else tagged "ck_gun25" {tags add "ck_s2 ck_son"} else tagged "ck_gun10" {tags add "ck_s1 ck_son"}}
		else tagged "robz_cks_6"	{if tagged "ck_gun100" {tags add "ck_s6 ck_son"} else tagged "ck_gun75" {tags add "ck_s5 ck_son"} else tagged "ck_gun50" {tags add "ck_s3 ck_son"} else tagged "ck_gun25" {tags add "ck_s2 ck_son"} else tagged "ck_gun10" {tags add "ck_s1 ck_son"}}
		else tagged "robz_cks_4"	{if tagged "ck_gun100" {tags add "ck_s4 ck_son"} else tagged "ck_gun75" {tags add "ck_s3 ck_son"} else tagged "ck_gun50" {tags add "ck_s2 ck_son"} else tagged "ck_gun25" {tags add "ck_s1 ck_son"} else tagged "ck_gun10" {tags add "ck_s1 ck_son"}}
		else tagged "robz_cks_3"	{if tagged "ck_gun100" {tags add "ck_s3 ck_son"} else tagged "ck_gun75" {tags add "ck_s2 ck_son"} else tagged "ck_gun50" {tags add "ck_s2 ck_son"} else tagged "ck_gun25" {tags add "ck_s1 ck_son"} else tagged "ck_gun10" {tags add "ck_s1 ck_son"}}
		else tagged "robz_cks_2"	{if tagged "ck_gun100" {tags add "ck_s2 ck_son"} else tagged "ck_gun75" {tags add "ck_s2 ck_son"} else tagged "ck_gun50" {tags add "ck_s1 ck_son"} else tagged "ck_gun25" {tags add "ck_s1 ck_son"} else tagged "ck_gun10" {tags add "ck_s1 ck_son"}}
		else tagged "robz_cks_1"	{if tagged "ck_gun100" {tags add "ck_s1 ck_son"} else tagged "ck_gun75" {tags add "ck_s1 ck_son"} else tagged "ck_gun50" {tags add "ck_s1 ck_son"} else tagged "ck_gun25" {tags add "ck_s1 ck_son"} else tagged "ck_gun10" {tags add "ck_s1 ck_son"}}
	}
	{if tagged "robz_cka_8"	{if tagged "ck_kit100" {tags add "ck_a8 ck_aon"} else tagged "ck_kit75" {tags add "ck_a6 ck_aon"} else tagged "ck_kit50" {tags add "ck_a4 ck_aon"} else tagged "ck_kit25" {tags add "ck_a2 ck_aon"} else tagged "ck_kit10" {tags add "ck_a1 ck_aon"}}
		else tagged "robz_cka_6"	{if tagged "ck_kit100" {tags add "ck_a6 ck_aon"} else tagged "ck_kit75" {tags add "ck_a5 ck_aon"} else tagged "ck_kit50" {tags add "ck_a3 ck_aon"} else tagged "ck_kit25" {tags add "ck_a2 ck_aon"} else tagged "ck_kit10" {tags add "ck_a1 ck_aon"}}
		else tagged "robz_cka_4"	{if tagged "ck_kit100" {tags add "ck_a4 ck_aon"} else tagged "ck_kit75" {tags add "ck_a3 ck_aon"} else tagged "ck_kit50" {tags add "ck_a2 ck_aon"} else tagged "ck_kit25" {tags add "ck_a1 ck_aon"} else tagged "ck_kit10" {tags add "ck_a1 ck_aon"}}
		else tagged "robz_cka_3"	{if tagged "ck_kit100" {tags add "ck_a3 ck_aon"} else tagged "ck_kit75" {tags add "ck_a2 ck_aon"} else tagged "ck_kit50" {tags add "ck_a2 ck_aon"} else tagged "ck_kit25" {tags add "ck_a1 ck_aon"} else tagged "ck_kit10" {tags add "ck_a1 ck_aon"}}
		else tagged "robz_cka_2"	{if tagged "ck_kit100" {tags add "ck_a2 ck_aon"} else tagged "ck_kit75" {tags add "ck_a2 ck_aon"} else tagged "ck_kit50" {tags add "ck_a1 ck_aon"} else tagged "ck_kit25" {tags add "ck_a1 ck_aon"} else tagged "ck_kit10" {tags add "ck_a1 ck_aon"}}
		else tagged "robz_cka_1"	{if tagged "ck_kit100" {tags add "ck_a1 ck_aon"} else tagged "ck_kit75" {tags add "ck_a1 ck_aon"} else tagged "ck_kit50" {tags add "ck_a1 ck_aon"} else tagged "ck_kit25" {tags add "ck_a1 ck_aon"} else tagged "ck_kit10" {tags add "ck_a1 ck_aon"}}
	}
	{if tagged "robz_ckm_8"	{if tagged "ck_kit100" {tags add "ck_m8 ck_mon"} else tagged "ck_kit75" {tags add "ck_m6 ck_mon"} else tagged "ck_kit50" {tags add "ck_m4 ck_mon"} else tagged "ck_kit25" {tags add "ck_m2 ck_mon"} else tagged "ck_kit10" {tags add "ck_m1 ck_mon"}}
		else tagged "robz_ckm_6"	{if tagged "ck_kit100" {tags add "ck_m6 ck_mon"} else tagged "ck_kit75" {tags add "ck_m5 ck_mon"} else tagged "ck_kit50" {tags add "ck_m3 ck_mon"} else tagged "ck_kit25" {tags add "ck_m2 ck_mon"} else tagged "ck_kit10" {tags add "ck_m1 ck_mon"}}
		else tagged "robz_ckm_4"	{if tagged "ck_kit100" {tags add "ck_m4 ck_mon"} else tagged "ck_kit75" {tags add "ck_m3 ck_mon"} else tagged "ck_kit50" {tags add "ck_m2 ck_mon"} else tagged "ck_kit25" {tags add "ck_m1 ck_mon"} else tagged "ck_kit10" {tags add "ck_m1 ck_mon"}}
		else tagged "robz_ckm_3"	{if tagged "ck_kit100" {tags add "ck_m3 ck_mon"} else tagged "ck_kit75" {tags add "ck_m2 ck_mon"} else tagged "ck_kit50" {tags add "ck_m2 ck_mon"} else tagged "ck_kit25" {tags add "ck_m1 ck_mon"} else tagged "ck_kit10" {tags add "ck_m1 ck_mon"}}
		else tagged "robz_ckm_2"	{if tagged "ck_kit100" {tags add "ck_m2 ck_mon"} else tagged "ck_kit75" {tags add "ck_m2 ck_mon"} else tagged "ck_kit50" {tags add "ck_m1 ck_mon"} else tagged "ck_kit25" {tags add "ck_m1 ck_mon"} else tagged "ck_kit10" {tags add "ck_m1 ck_mon"}}
		else tagged "robz_ckm_1"	{if tagged "ck_kit100" {tags add "ck_m1 ck_mon"} else tagged "ck_kit75" {tags add "ck_m1 ck_mon"} else tagged "ck_kit50" {tags add "ck_m1 ck_mon"} else tagged "ck_kit25" {tags add "ck_m1 ck_mon"} else tagged "ck_kit10" {tags add "ck_m1 ck_mon"}}
	}
	{if tagged "robz_ckd_8"	{if tagged "ck_kit100" {tags add "ck_d8 ck_don"} else tagged "ck_kit75" {tags add "ck_d6 ck_don"} else tagged "ck_kit50" {tags add "ck_d4 ck_don"} else tagged "ck_kit25" {tags add "ck_d2 ck_don"} else tagged "ck_kit10" {tags add "ck_d1 ck_don"}}
		else tagged "robz_ckd_6"	{if tagged "ck_kit100" {tags add "ck_d6 ck_don"} else tagged "ck_kit75" {tags add "ck_d5 ck_don"} else tagged "ck_kit50" {tags add "ck_d3 ck_don"} else tagged "ck_kit25" {tags add "ck_d2 ck_don"} else tagged "ck_kit10" {tags add "ck_d1 ck_don"}}
		else tagged "robz_ckd_4"	{if tagged "ck_kit100" {tags add "ck_d4 ck_don"} else tagged "ck_kit75" {tags add "ck_d3 ck_don"} else tagged "ck_kit50" {tags add "ck_d2 ck_don"} else tagged "ck_kit25" {tags add "ck_d1 ck_don"} else tagged "ck_kit10" {tags add "ck_d1 ck_don"}}
		else tagged "robz_ckd_3"	{if tagged "ck_kit100" {tags add "ck_d3 ck_don"} else tagged "ck_kit75" {tags add "ck_d2 ck_don"} else tagged "ck_kit50" {tags add "ck_d2 ck_don"} else tagged "ck_kit25" {tags add "ck_d1 ck_don"} else tagged "ck_kit10" {tags add "ck_d1 ck_don"}}
		else tagged "robz_ckd_2"	{if tagged "ck_kit100" {tags add "ck_d2 ck_don"} else tagged "ck_kit75" {tags add "ck_d2 ck_don"} else tagged "ck_kit50" {tags add "ck_d1 ck_don"} else tagged "ck_kit25" {tags add "ck_d1 ck_don"} else tagged "ck_kit10" {tags add "ck_d1 ck_don"}}
		else tagged "robz_ckd_1"	{if tagged "ck_kit100" {tags add "ck_d1 ck_don"} else tagged "ck_kit75" {tags add "ck_d1 ck_don"} else tagged "ck_kit50" {tags add "ck_d1 ck_don"} else tagged "ck_kit25" {tags add "ck_d1 ck_don"} else tagged "ck_kit10" {tags add "ck_d1 ck_don"}}
	}
	; 2026-12-11 (owner "Do the proposed fixes to the fx."): first times x 0.25 for the 90 s cap. Was: the old table, 15 +-10 ... 165 +-105.
	{if tagged "ck_pon" {delay 3.75 2.5 "robz_ck_p1" {call "robz_ck_ev_p"}}}
	{if tagged "ck_yon" {delay 12.5 10 "robz_ck_y1" {call "robz_ck_ev_y"}}}
	{if tagged "ck_con" {delay 10 7.5 "robz_ck_c1" {call "robz_ck_ev_c"}}}
	{if tagged "ck_gon" {delay 15 7.5 "robz_ck_g1" {call "robz_ck_ev_g"}}}
	{if tagged "ck_ton" {delay 15 7.5 "robz_ck_t1" {call "robz_ck_ev_t"}}}
	{if tagged "ck_ron" {delay 9 6 "robz_ck_r1" {call "robz_ck_ev_r"}}}
	{if tagged "ck_bon" {delay 22.5 7.5 "robz_ck_b1" {call "robz_ck_ev_b"}}}
	{if tagged "ck_son" {delay 30 15 "robz_ck_s1" {call "robz_ck_ev_s"}}}
	{if tagged "ck_aon" {delay 26.25 18.75 "robz_ck_a1" {call "robz_ck_ev_a"}}}
	{if tagged "ck_mon" {delay 26.25 18.75 "robz_ck_m1" {call "robz_ck_ev_m"}}}
	{if tagged "ck_don" {delay 41.25 26.25 "robz_ck_d1" {call "robz_ck_ev_d"}}}
)

; robz_ck_live: may a box event still happen? Build 2 tail: yes (the box was cleared on purpose, the snapshot
;   counts). Build 1: the own box now (ck_now) against the start (ck_kit); if items were taken the event runs with
;   the chance now / start.
; ALERT robz_ck_box_looted: the explosive count of the own box fell under its start band during the cook-off
;   (items taken from the burning wreck); later events run with the chance now / start. Once per vehicle (ck_lt).
(define "robz_ck_looted"
	{if not tagged "ck_lt"
		{tags add "ck_lt"}
		{con "ROBZ-ALERT robz_ck_box_looted: items were taken from a cooking-off box, later events cut to the share left, in robz_cookoff.inc robz_ck_live"}
	}
)
(define "robz_ck_live"
	{if tagged "ck_tail" {tags add "ck_go"}
		else
		{call "robz_ck_live_read"}
		{if tagged "ck_kit100"	{if tagged "ck_now100" {tags add "ck_go"} else tagged "ck_now75" ("robz_ck_looted") {if rand 0.75 {tags add "ck_go"}} else tagged "ck_now50" ("robz_ck_looted") {if rand 0.5 {tags add "ck_go"}} else tagged "ck_now25" ("robz_ck_looted") {if rand 0.25 {tags add "ck_go"}} else tagged "ck_now10" ("robz_ck_looted") {if rand 0.1 {tags add "ck_go"}} else tagged "ck_now0" ("robz_ck_looted") else {tags add "ck_go"}}
			else tagged "ck_kit75"	{if tagged "ck_now100" {tags add "ck_go"} else tagged "ck_now75" {tags add "ck_go"} else tagged "ck_now50" ("robz_ck_looted") {if rand 0.67 {tags add "ck_go"}} else tagged "ck_now25" ("robz_ck_looted") {if rand 0.33 {tags add "ck_go"}} else tagged "ck_now10" ("robz_ck_looted") {if rand 0.13 {tags add "ck_go"}} else tagged "ck_now0" ("robz_ck_looted") else {tags add "ck_go"}}
			else tagged "ck_kit50"	{if tagged "ck_now100" {tags add "ck_go"} else tagged "ck_now75" {tags add "ck_go"} else tagged "ck_now50" {tags add "ck_go"} else tagged "ck_now25" ("robz_ck_looted") {if rand 0.5 {tags add "ck_go"}} else tagged "ck_now10" ("robz_ck_looted") {if rand 0.2 {tags add "ck_go"}} else tagged "ck_now0" ("robz_ck_looted") else {tags add "ck_go"}}
			else tagged "ck_kit25"	{if tagged "ck_now100" {tags add "ck_go"} else tagged "ck_now75" {tags add "ck_go"} else tagged "ck_now50" {tags add "ck_go"} else tagged "ck_now25" {tags add "ck_go"} else tagged "ck_now10" ("robz_ck_looted") {if rand 0.4 {tags add "ck_go"}} else tagged "ck_now0" ("robz_ck_looted") else {tags add "ck_go"}}
			else tagged "ck_kit10"	{if tagged "ck_now100" {tags add "ck_go"} else tagged "ck_now75" {tags add "ck_go"} else tagged "ck_now50" {tags add "ck_go"} else tagged "ck_now25" {tags add "ck_go"} else tagged "ck_now10" {tags add "ck_go"} else tagged "ck_now0" ("robz_ck_looted") else {tags add "ck_go"}}
		}
	}
)

; ALERT robz_ck_event_after_end: an event or the mass event ran after the end or after the mass event (a
;   kill_delay missed one). Nothing happens.
(define "robz_ck_late"
	{con "ROBZ-ALERT robz_ck_event_after_end: a cook-off event ran after the end, nothing done, in robz_cookoff.inc robz_ck_ev"}
)
; ALERT robz_ck_overrun (2026-12-11, owner "Do the proposed fixes to the fx."): a cook-off event or the mass event came due after the
;   90 s cap (tag ck_cap, a timer the cut did not kill). The event is dropped and the mode ends (robz_ck_end).
(define "robz_ck_overrun"
	{con "ROBZ-ALERT robz_ck_overrun: a cook-off event came due after the cap, dropped, mode ended, in robz_cookoff.inc robz_ck_ev"}
)
; robz_prop_fallback: a vehicle without propellant tags: the old explosive count bands of safety_fire.inc
;   (references armoured car / light 250, medium 300, heavy 360, else 250) give the band. Was the only rule.
(define "robz_prop_fallback"
	{if tagged "armored_car" {if explosive_amount 375 {tags add "pb_e"} else explosive_amount 250 {tags add "pb_d"} else explosive_amount 125 {tags add "pb_c"} else explosive_amount 37.5 {tags add "pb_b"} else explosive_amount 0 {tags add "pb_a"}}
		else "light_tank" {if explosive_amount 375 {tags add "pb_e"} else explosive_amount 250 {tags add "pb_d"} else explosive_amount 125 {tags add "pb_c"} else explosive_amount 37.5 {tags add "pb_b"} else explosive_amount 0 {tags add "pb_a"}}
		else "medium_tank" {if explosive_amount 450 {tags add "pb_e"} else explosive_amount 300 {tags add "pb_d"} else explosive_amount 150 {tags add "pb_c"} else explosive_amount 45 {tags add "pb_b"} else explosive_amount 0 {tags add "pb_a"}}
		else "heavy_tank" {if explosive_amount 540 {tags add "pb_e"} else explosive_amount 360 {tags add "pb_d"} else explosive_amount 180 {tags add "pb_c"} else explosive_amount 54 {tags add "pb_b"} else explosive_amount 0 {tags add "pb_a"}}
		else {if explosive_amount 375 {tags add "pb_e"} else explosive_amount 250 {tags add "pb_d"} else explosive_amount 125 {tags add "pb_c"} else explosive_amount 37.5 {tags add "pb_b"} else explosive_amount 0 {tags add "pb_a"}}
	}
)

; robz_ck_handlers: every handler of the mode; expanded once in the vehicle block (vehicle.inc).
(define "robz_ck_handlers"
; ALERT robz_ck_double_start: a start or tail was asked while the mode runs on this vehicle (a second burn-out
;   or cook-off path). No second start.
; ALERT robz_ck_on_gate_ok: Build 1 start on a vehicle that passed the explosion gate (nx_ok): a caller skipped
;   the gate. Runs anyway.
; ALERT robz_ck_box_tags_missing: start or tail on a vehicle without robz_ckv (generator not rerun after an
;   inventory edit, or a def outside the main mod). No slow cook-off.
	{on "robz_ck_start"
		{if tagged "ck_on"
			{con "ROBZ-ALERT robz_ck_double_start: the slow cook-off was asked twice, no second start, in robz_cookoff.inc robz_ck_start"}
			else tagged "robz_ckv"
			{tags add "ck_on"}
			{if tagged "nx_ok"
				{con "ROBZ-ALERT robz_ck_on_gate_ok: slow cook-off started on a vehicle that passed the explosion gate, runs anyway, in robz_cookoff.inc robz_ck_start"}
			}
			{call "robz_ck_share_read"}
			{call "robz_prop_band_read"}
			("robz_ck_pb_copy")
			; start fire of the compartment by the propellant band [E]
			{if tagged "ck_pb_e" {fire radius 6 time 40 heating 0.5}
				else tagged "ck_pb_d" {fire radius 6 time 40 heating 0.5}
				else tagged "ck_pb_c" {fire radius 5 time 30 heating 0.4}
				else tagged "ck_pb_b" {fire radius 4 time 20 heating 0.3}
				else tagged "ck_pb_a" {fire radius 3 time 10 heating 0.2}
			}
			("robz_ck_init")
			("robz_ck_mass_roll")
			; 2026-12-11 owner "Do the proposed fixes to the fx.": the cap define (90 s). Was: {delay 360 "robz_ck_cut" {call "robz_ck_cut"}}
			("robz_ck_cut_arm")
			else
			{con "ROBZ-ALERT robz_ck_box_tags_missing: a burning vehicle has no cook-off tags, no slow cook-off, rerun build/loadgate/loadgate_gen.js, in robz_cookoff.inc robz_ck_start"}
		}
	}
; robz_ck_snap (Build 2): the shares and the propellant band, kept before the fast cook-off clears the box.
	{on "robz_ck_snap"
		{if not tagged "ck_snap"
			{tags add "ck_snap"}
			{call "robz_ck_share_read"}
			{call "robz_prop_band_read"}
			("robz_ck_pb_copy")
		}
	}
; robz_ck_tail (Build 2, at the 250 s smoke step of the fast cook-off): single events from the snapshot.
; ALERT robz_ck_tail_no_snap: the tail found no snapshot (a fast cook-off path cleared the box without
;   robz_ck_snap): a full box and the base propellant band are assumed.
; ALERT robz_ck_tail_refused: the tail was asked for a def without robz_cktail (its gate can not open, so it
;   should have burnt out): no tail.
; ALERT robz_ck_tail_after_vent (2026-12-06, job scrfix1): the tail was asked for a tank that already cooked off
;   at the hatches (tag af_burn, robz_af_vent): refused, no second cook-off on the wreck.
	{on "robz_ck_tail"
		; 2026-12-06 owner: "The amunition cook off keeps happening." and "same tank cook off fx multiple times" (job scrfix1, diagnosis cook1): a tank tagged af_burn gets no slow tail (its rounds burnt in the fast cook-off). Was: the first test was if not able exploded, with no af_burn test
		{if tagged "af_burn" {con "ROBZ-ALERT robz_ck_tail_after_vent: a slow tail was asked for a tank that already cooked off at the hatches, refused, in robz_cookoff.inc robz_ck_tail"}
			else not able "exploded"
			{if tagged "ck_on"
				{con "ROBZ-ALERT robz_ck_double_start: the slow cook-off tail was asked while the mode runs, no second start, in robz_cookoff.inc robz_ck_tail"}
				else tagged "robz_cktail"
				{tags add "ck_on ck_tail"}
				{if not tagged "ck_snap"
					{con "ROBZ-ALERT robz_ck_tail_no_snap: the tail found no snapshot of the box, full box and base propellant assumed, in robz_cookoff.inc robz_ck_tail"}
					{tags add "ck_snap ck_kit100 ck_gun100"}
					{tags remove "pb_a pb_b pb_c pb_d pb_e pb_base"}
					("robz_prop_base_band")
					("robz_ck_pb_copy")
				}
				("robz_ck_init")
				; 2026-12-11 owner "Do the proposed fixes to the fx.": the cap define (90 s). Was: {delay 360 "robz_ck_cut" {call "robz_ck_cut"}}
				("robz_ck_cut_arm")
				else tagged "robz_ckv"
				{con "ROBZ-ALERT robz_ck_tail_refused: the tail was asked for a vehicle whose gate can not open, no tail, in robz_cookoff.inc robz_ck_tail"}
				else
				{con "ROBZ-ALERT robz_ck_box_tags_missing: a cooking-off vehicle has no cook-off tags, no tail, rerun build/loadgate/loadgate_gen.js, in robz_cookoff.inc robz_ck_tail"}
			}
		}
	}
; read helpers (one expansion each of the generated rows)
	{on "robz_ck_share_read"
		{tags remove "ck_kit100 ck_kit75 ck_kit50 ck_kit25 ck_kit10 ck_kit0 ck_gun100 ck_gun75 ck_gun50 ck_gun25 ck_gun10 ck_gun0"}
		("robz_ck_share_gen")
	}
	{on "robz_ck_live_read"
		{tags remove "ck_now100 ck_now75 ck_now50 ck_now25 ck_now10 ck_now0"}
		("robz_ck_live_gen")
	}
; robz_prop_band_read: pb_a..pb_e = live propellant band (safety_fire.inc fill bands, the start fire, event
;   counts). Rows of the def (min_mass, robz_cookoff_gen.inc); fallbacks below.
; ALERT robz_prop_load_over_base: live propellant over 1.5 x the base load (rounds picked up); counted as pb_e.
;   Once per vehicle (ck_poa).
; ALERT robz_prop_mass_under_empty: the mass read under the def mass (the engine mass differs from the def):
;   the base band of robz_prk_ is used, as a full load. Once per vehicle (ck_pua).
; ALERT robz_prop_mass_row_missing: a tagged def found no min_mass row (generator drift): base band used.
; ALERT robz_prop_tag_missing: a vehicle with explosives aboard has no propellant tags (def outside the main mod
;   or generator not rerun): the old explosive count ladder (references 250 / 300 / 360) is used.
	{on "robz_prop_band_read"
		{tags remove "pb_a pb_b pb_c pb_d pb_e pb_over pb_under pb_norow pb_base pb_none"}
		("robz_prop_band_gen")
		{if tagged "pb_over"
			{if not tagged "ck_poa"
				{tags add "ck_poa"}
				{con "ROBZ-ALERT robz_prop_load_over_base: a vehicle carries over 1.5 times its base propellant, counted as the top band, in robz_cookoff.inc robz_prop_band_read"}
			}
		}
		{if tagged "pb_under"
			{if not tagged "ck_pua"
				{tags add "ck_pua"}
				{con "ROBZ-ALERT robz_prop_mass_under_empty: vehicle mass reads under its def mass, base propellant band used, in robz_cookoff.inc robz_prop_band_read"}
			}
			("robz_prop_base_band")
			else tagged "pb_norow"
			{if not tagged "robz_prk_0"
				{if tagged "robz_ckv"
					{con "ROBZ-ALERT robz_prop_mass_row_missing: a tagged vehicle found no propellant row, base band used, rerun build/loadgate/loadgate_gen.js, in robz_cookoff.inc robz_prop_band_read"}
					("robz_prop_base_band")
					else explosive_amount 0
					{if not tagged "ck_pta"
						{tags add "ck_pta"}
						{con "ROBZ-ALERT robz_prop_tag_missing: a vehicle with rounds aboard has no propellant tags, the old explosive count bands used, in robz_cookoff.inc robz_prop_band_read"}
					}
					("robz_prop_fallback")
				}
			}
		}
		{tags remove "pb_over pb_under pb_norow pb_base pb_none"}
	}
; robz_ck_ev_p: one propellant flash event, then the next in 2.5 +-2 s while the count lasts (2026-12-11 x 0.25, was 10 +-8).
	{on "robz_ck_ev_p"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_p8" {tags remove "ck_p8"} {tags add "ck_p7 ck_fire"} else tagged "ck_p7" {tags remove "ck_p7"} {tags add "ck_p6 ck_fire"} else tagged "ck_p6" {tags remove "ck_p6"} {tags add "ck_p5 ck_fire"} else tagged "ck_p5" {tags remove "ck_p5"} {tags add "ck_p4 ck_fire"} else tagged "ck_p4" {tags remove "ck_p4"} {tags add "ck_p3 ck_fire"} else tagged "ck_p3" {tags remove "ck_p3"} {tags add "ck_p2 ck_fire"} else tagged "ck_p2" {tags remove "ck_p2"} {tags add "ck_p1 ck_fire"} else tagged "ck_p1" {tags remove "ck_p1"} {tags add "ck_plast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				{tags add "ck_go"}
				{if tagged "ck_go" {tags remove "ck_go"} {spawn "fire_cooking_explosion" "basis"} {start_sound "detonation/burnup_ammo"} {fire radius 3 time 8 heating 0.2}}
				{if not tagged "ck_plast" {delay 2.5 2 "robz_ck_p" {call "robz_ck_ev_p"}}}
			}
		}
	}
; robz_ck_ev_y: one small arms cook-off event, then the next in 5 +-3.75 s while the count lasts (2026-12-11 x 0.25, was 20 +-15).
	{on "robz_ck_ev_y"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_y8" {tags remove "ck_y8"} {tags add "ck_y7 ck_fire"} else tagged "ck_y7" {tags remove "ck_y7"} {tags add "ck_y6 ck_fire"} else tagged "ck_y6" {tags remove "ck_y6"} {tags add "ck_y5 ck_fire"} else tagged "ck_y5" {tags remove "ck_y5"} {tags add "ck_y4 ck_fire"} else tagged "ck_y4" {tags remove "ck_y4"} {tags add "ck_y3 ck_fire"} else tagged "ck_y3" {tags remove "ck_y3"} {tags add "ck_y2 ck_fire"} else tagged "ck_y2" {tags remove "ck_y2"} {tags add "ck_y1 ck_fire"} else tagged "ck_y1" {tags remove "ck_y1"} {tags add "ck_ylast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				{tags add "ck_go"}
				{if tagged "ck_go" {tags remove "ck_go"} {spawn "fire_cooking_sparkles" "basis"} {start_sound "detonation/burnup_ammo"}}
				{if not tagged "ck_ylast" {delay 5 3.75 "robz_ck_y" {call "robz_ck_ev_y"}}}
			}
		}
	}
; robz_ck_ev_c: one 20-25 mm round event, then the next in 3.75 +-2.5 s while the count lasts (2026-12-11 x 0.25, was 15 +-10).
	{on "robz_ck_ev_c"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_c8" {tags remove "ck_c8"} {tags add "ck_c7 ck_fire"} else tagged "ck_c7" {tags remove "ck_c7"} {tags add "ck_c6 ck_fire"} else tagged "ck_c6" {tags remove "ck_c6"} {tags add "ck_c5 ck_fire"} else tagged "ck_c5" {tags remove "ck_c5"} {tags add "ck_c4 ck_fire"} else tagged "ck_c4" {tags remove "ck_c4"} {tags add "ck_c3 ck_fire"} else tagged "ck_c3" {tags remove "ck_c3"} {tags add "ck_c2 ck_fire"} else tagged "ck_c2" {tags remove "ck_c2"} {tags add "ck_c1 ck_fire"} else tagged "ck_c1" {tags remove "ck_c1"} {tags add "ck_clast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				{tags add "ck_go"}
				{if tagged "ck_go" {tags remove "ck_go"} {if rand 0.5 {spawn "ex_grenade_sm" "basis"} ("robz_ck_blast_c") else {spawn "fire_cooking_sparkles" "basis"}}}
				{if not tagged "ck_clast" {delay 3.75 2.5 "robz_ck_c" {call "robz_ck_ev_c"}}}
			}
		}
	}
; robz_ck_ev_g: one frag grenade event, then the next in 5 +-3.75 s while the count lasts (2026-12-11 x 0.25, was 20 +-15).
	{on "robz_ck_ev_g"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_g8" {tags remove "ck_g8"} {tags add "ck_g7 ck_fire"} else tagged "ck_g7" {tags remove "ck_g7"} {tags add "ck_g6 ck_fire"} else tagged "ck_g6" {tags remove "ck_g6"} {tags add "ck_g5 ck_fire"} else tagged "ck_g5" {tags remove "ck_g5"} {tags add "ck_g4 ck_fire"} else tagged "ck_g4" {tags remove "ck_g4"} {tags add "ck_g3 ck_fire"} else tagged "ck_g3" {tags remove "ck_g3"} {tags add "ck_g2 ck_fire"} else tagged "ck_g2" {tags remove "ck_g2"} {tags add "ck_g1 ck_fire"} else tagged "ck_g1" {tags remove "ck_g1"} {tags add "ck_glast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				("robz_ck_live")
				{if tagged "ck_go" {tags remove "ck_go"} {if rand 0.7 {spawn "ex_grenade_sm" "basis"} ("robz_ck_blast_g") else {spawn "fire_cooking_explosion" "basis"}}}
				{if not tagged "ck_glast" {delay 5 3.75 "robz_ck_g" {call "robz_ck_ev_g"}}}
			}
		}
	}
; robz_ck_ev_t: one AT grenade event, then the next in 5 +-3.75 s while the count lasts (2026-12-11 x 0.25, was 20 +-15).
	{on "robz_ck_ev_t"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_t8" {tags remove "ck_t8"} {tags add "ck_t7 ck_fire"} else tagged "ck_t7" {tags remove "ck_t7"} {tags add "ck_t6 ck_fire"} else tagged "ck_t6" {tags remove "ck_t6"} {tags add "ck_t5 ck_fire"} else tagged "ck_t5" {tags remove "ck_t5"} {tags add "ck_t4 ck_fire"} else tagged "ck_t4" {tags remove "ck_t4"} {tags add "ck_t3 ck_fire"} else tagged "ck_t3" {tags remove "ck_t3"} {tags add "ck_t2 ck_fire"} else tagged "ck_t2" {tags remove "ck_t2"} {tags add "ck_t1 ck_fire"} else tagged "ck_t1" {tags remove "ck_t1"} {tags add "ck_tlast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				("robz_ck_live")
				{if tagged "ck_go" {tags remove "ck_go"} {if rand 0.5 {spawn "ex_grenade_big" "basis"} ("robz_ck_blast_t") else {spawn "fire_cooking_explosion" "basis"} {fire radius 1 time 10 heating 0.3}}}
				{if not tagged "ck_tlast" {delay 5 3.75 "robz_ck_t" {call "robz_ck_ev_t"}}}
			}
		}
	}
; robz_ck_ev_r: one launcher round event, then the next in 3.75 +-2.5 s while the count lasts (2026-12-11 x 0.25, was 15 +-10).
	{on "robz_ck_ev_r"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_r8" {tags remove "ck_r8"} {tags add "ck_r7 ck_fire"} else tagged "ck_r7" {tags remove "ck_r7"} {tags add "ck_r6 ck_fire"} else tagged "ck_r6" {tags remove "ck_r6"} {tags add "ck_r5 ck_fire"} else tagged "ck_r5" {tags remove "ck_r5"} {tags add "ck_r4 ck_fire"} else tagged "ck_r4" {tags remove "ck_r4"} {tags add "ck_r3 ck_fire"} else tagged "ck_r3" {tags remove "ck_r3"} {tags add "ck_r2 ck_fire"} else tagged "ck_r2" {tags remove "ck_r2"} {tags add "ck_r1 ck_fire"} else tagged "ck_r1" {tags remove "ck_r1"} {tags add "ck_rlast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				("robz_ck_live")
				{if tagged "ck_go" {tags remove "ck_go"} {if rand 0.5 {spawn "fire_cooking_explosion" "basis"} {fire radius 2 time 5 heating 0.3} else rand 0.6 {spawn "ex_grenade_big" "basis"} ("robz_ck_blast_r") else {spawn "fire_cooking_explosion" "basis"} {fire radius 1 time 10 heating 0.3}}}
				{if not tagged "ck_rlast" {delay 3.75 2.5 "robz_ck_r" {call "robz_ck_ev_r"}}}
			}
		}
	}
; robz_ck_ev_b: one mortar bomb event, then the next in 6.25 +-3.75 s while the count lasts (2026-12-11 x 0.25, was 25 +-15).
	{on "robz_ck_ev_b"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_b8" {tags remove "ck_b8"} {tags add "ck_b7 ck_fire"} else tagged "ck_b7" {tags remove "ck_b7"} {tags add "ck_b6 ck_fire"} else tagged "ck_b6" {tags remove "ck_b6"} {tags add "ck_b5 ck_fire"} else tagged "ck_b5" {tags remove "ck_b5"} {tags add "ck_b4 ck_fire"} else tagged "ck_b4" {tags remove "ck_b4"} {tags add "ck_b3 ck_fire"} else tagged "ck_b3" {tags remove "ck_b3"} {tags add "ck_b2 ck_fire"} else tagged "ck_b2" {tags remove "ck_b2"} {tags add "ck_b1 ck_fire"} else tagged "ck_b1" {tags remove "ck_b1"} {tags add "ck_blast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				("robz_ck_live")
				{if tagged "ck_go" {tags remove "ck_go"} {spawn "fire_cooking_explosion" "basis"} {if rand 0.25 {spawn "ex_grenade_big" "basis"} ("robz_ck_blast_b")}}
				{if not tagged "ck_blast" {delay 6.25 3.75 "robz_ck_b" {call "robz_ck_ev_b"}}}
			}
		}
	}
; robz_ck_ev_s: one gun-load shell event, then the next in 6.25 +-3.75 s while the count lasts (2026-12-11 x 0.25, was 25 +-15).
	{on "robz_ck_ev_s"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_s8" {tags remove "ck_s8"} {tags add "ck_s7 ck_fire"} else tagged "ck_s7" {tags remove "ck_s7"} {tags add "ck_s6 ck_fire"} else tagged "ck_s6" {tags remove "ck_s6"} {tags add "ck_s5 ck_fire"} else tagged "ck_s5" {tags remove "ck_s5"} {tags add "ck_s4 ck_fire"} else tagged "ck_s4" {tags remove "ck_s4"} {tags add "ck_s3 ck_fire"} else tagged "ck_s3" {tags remove "ck_s3"} {tags add "ck_s2 ck_fire"} else tagged "ck_s2" {tags remove "ck_s2"} {tags add "ck_s1 ck_fire"} else tagged "ck_s1" {tags remove "ck_s1"} {tags add "ck_slast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				{tags add "ck_go"}
				{if tagged "ck_go" {tags remove "ck_go"} {if rand 0.3 {spawn "tank_small_ammo_explosion" "basis"} ("robz_ck_blast_s") else {spawn "fire_cooking_explosion" "basis"} {fire radius 2 time 10 heating 0.3}}}
				{if not tagged "ck_slast" {delay 6.25 3.75 "robz_ck_s" {call "robz_ck_ev_s"}}}
			}
		}
	}
; robz_ck_ev_a: one AP mine event, then the next in 7.5 +-5 s while the count lasts (2026-12-11 x 0.25, was 30 +-20).
	{on "robz_ck_ev_a"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_a8" {tags remove "ck_a8"} {tags add "ck_a7 ck_fire"} else tagged "ck_a7" {tags remove "ck_a7"} {tags add "ck_a6 ck_fire"} else tagged "ck_a6" {tags remove "ck_a6"} {tags add "ck_a5 ck_fire"} else tagged "ck_a5" {tags remove "ck_a5"} {tags add "ck_a4 ck_fire"} else tagged "ck_a4" {tags remove "ck_a4"} {tags add "ck_a3 ck_fire"} else tagged "ck_a3" {tags remove "ck_a3"} {tags add "ck_a2 ck_fire"} else tagged "ck_a2" {tags remove "ck_a2"} {tags add "ck_a1 ck_fire"} else tagged "ck_a1" {tags remove "ck_a1"} {tags add "ck_alast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				("robz_ck_live")
				{if tagged "ck_go" {tags remove "ck_go"} {if rand 0.5 {spawn "ex_grenade_sm" "basis"} ("robz_ck_blast_a") else {spawn "fire_cooking_explosion" "basis"} {fire radius 1 time 10 heating 0.3}}}
				{if not tagged "ck_alast" {delay 7.5 5 "robz_ck_a" {call "robz_ck_ev_a"}}}
			}
		}
	}
; robz_ck_ev_m: one AT mine event, then the next in 7.5 +-5 s while the count lasts (2026-12-11 x 0.25, was 30 +-20).
	{on "robz_ck_ev_m"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_m8" {tags remove "ck_m8"} {tags add "ck_m7 ck_fire"} else tagged "ck_m7" {tags remove "ck_m7"} {tags add "ck_m6 ck_fire"} else tagged "ck_m6" {tags remove "ck_m6"} {tags add "ck_m5 ck_fire"} else tagged "ck_m5" {tags remove "ck_m5"} {tags add "ck_m4 ck_fire"} else tagged "ck_m4" {tags remove "ck_m4"} {tags add "ck_m3 ck_fire"} else tagged "ck_m3" {tags remove "ck_m3"} {tags add "ck_m2 ck_fire"} else tagged "ck_m2" {tags remove "ck_m2"} {tags add "ck_m1 ck_fire"} else tagged "ck_m1" {tags remove "ck_m1"} {tags add "ck_mlast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				("robz_ck_live")
				{if tagged "ck_go" {tags remove "ck_go"} {spawn "tank_fuel_die" "basis"} {fire radius 2 time 20 heating 0.5}}
				{if not tagged "ck_mlast" {delay 7.5 5 "robz_ck_m" {call "robz_ck_ev_m"}}}
			}
		}
	}
; robz_ck_ev_d: one demolition charge event, then the next in 10 +-5 s while the count lasts (2026-12-11 x 0.25, was 40 +-20).
	{on "robz_ck_ev_d"
		{if tagged "ck_tail" {if able "exploded" {tags add "ck_stop"}}}
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else tagged "ck_stop" {call "robz_ck_end"}
			else
			{if tagged "ck_d8" {tags remove "ck_d8"} {tags add "ck_d7 ck_fire"} else tagged "ck_d7" {tags remove "ck_d7"} {tags add "ck_d6 ck_fire"} else tagged "ck_d6" {tags remove "ck_d6"} {tags add "ck_d5 ck_fire"} else tagged "ck_d5" {tags remove "ck_d5"} {tags add "ck_d4 ck_fire"} else tagged "ck_d4" {tags remove "ck_d4"} {tags add "ck_d3 ck_fire"} else tagged "ck_d3" {tags remove "ck_d3"} {tags add "ck_d2 ck_fire"} else tagged "ck_d2" {tags remove "ck_d2"} {tags add "ck_d1 ck_fire"} else tagged "ck_d1" {tags remove "ck_d1"} {tags add "ck_dlast ck_fire"}}
			{if tagged "ck_fire"
				{tags remove "ck_fire"}
				("robz_ck_live")
				{if tagged "ck_go" {tags remove "ck_go"} {spawn "tank_fuel_die" "basis"} {fire radius 2 time 20 heating 0.5}}
				{if not tagged "ck_dlast" {delay 10 5 "robz_ck_d" {call "robz_ck_ev_d"}}}
			}
		}
	}
; robz_ck_cut: no new event after the cap (robz_ck_cut_arm, 90 s); the end 10 s later.
; 2026-12-11 owner: "The throw sparks up fx during a cook off still continues to happen long after (many minutes) the model died"
;   then: "Do the proposed fixes to the fx." Sets ck_cap (every event tests it first). Was: cut at 360 s, end 60 s later, no tag.
	{on "robz_ck_cut"
		{tags add "ck_cap"}
		{kill_delay "robz_ck_p1"}{kill_delay "robz_ck_p"}{kill_delay "robz_ck_y1"}{kill_delay "robz_ck_y"}{kill_delay "robz_ck_c1"}{kill_delay "robz_ck_c"}{kill_delay "robz_ck_g1"}{kill_delay "robz_ck_g"}{kill_delay "robz_ck_t1"}{kill_delay "robz_ck_t"}{kill_delay "robz_ck_r1"}{kill_delay "robz_ck_r"}{kill_delay "robz_ck_b1"}{kill_delay "robz_ck_b"}{kill_delay "robz_ck_s1"}{kill_delay "robz_ck_s"}{kill_delay "robz_ck_a1"}{kill_delay "robz_ck_a"}{kill_delay "robz_ck_m1"}{kill_delay "robz_ck_m"}{kill_delay "robz_ck_d1"}{kill_delay "robz_ck_d"}
		{kill_delay "robz_ck_mx"}
		{delay 10 "robz_ck_endd" {call "robz_ck_end"}}
	}
; robz_ck_mass: the late mass event (Build 1): what is left of the own box, on the 0zzzt steps.
	{on "robz_ck_mass"
		; 2026-12-11 owner "Do the proposed fixes to the fx.": after the cap (ck_cap) the mass event is dropped and the mode ends. Was: no cap test.
		{if tagged "ck_cap" ("robz_ck_overrun") {call "robz_ck_end"}
			else tagged "ck_done" ("robz_ck_late")
			else tagged "ck_mass" ("robz_ck_late")
			else
			{tags add "ck_mass"}
			{kill_delay "robz_ck_p1"}{kill_delay "robz_ck_p"}{kill_delay "robz_ck_y1"}{kill_delay "robz_ck_y"}{kill_delay "robz_ck_c1"}{kill_delay "robz_ck_c"}{kill_delay "robz_ck_g1"}{kill_delay "robz_ck_g"}{kill_delay "robz_ck_t1"}{kill_delay "robz_ck_t"}{kill_delay "robz_ck_r1"}{kill_delay "robz_ck_r"}{kill_delay "robz_ck_b1"}{kill_delay "robz_ck_b"}{kill_delay "robz_ck_s1"}{kill_delay "robz_ck_s"}{kill_delay "robz_ck_a1"}{kill_delay "robz_ck_a"}{kill_delay "robz_ck_m1"}{kill_delay "robz_ck_m"}{kill_delay "robz_ck_d1"}{kill_delay "robz_ck_d"}
			{kill_delay "robz_ck_cut"}
			("robz_nx_step_clear")
			("robz_ck_mass_step_gen")
			{if tagged "nx_step1" {spawn "tank_small_ammo_explosion" "basis"}
				else tagged "nx_step2" {spawn "ex_grenade_big" "basis"}
				else tagged "nx_step3" {spawn "ex_grenade_big" "basis"}
				else {spawn "tank_die" "basis"}
			}
			{start_sound "detonation/cook_off"}
			("robz_nx_blast_gen")
			; 2026-12-11 owner "Do the proposed fixes to the fx.": own timer name, so a kill_delay of robz_ck_endd can not hit the wrong one. Was: "robz_ck_endd".
			{delay 20 "robz_ck_endm" {call "robz_ck_end"}}
		}
	}
; robz_ck_end: the box is burnt (clear_inventory), the mode is over.
	{on "robz_ck_end"
		{if not tagged "ck_done"
			{tags add "ck_done"}
			{kill_delay "robz_ck_p1"}{kill_delay "robz_ck_p"}{kill_delay "robz_ck_y1"}{kill_delay "robz_ck_y"}{kill_delay "robz_ck_c1"}{kill_delay "robz_ck_c"}{kill_delay "robz_ck_g1"}{kill_delay "robz_ck_g"}{kill_delay "robz_ck_t1"}{kill_delay "robz_ck_t"}{kill_delay "robz_ck_r1"}{kill_delay "robz_ck_r"}{kill_delay "robz_ck_b1"}{kill_delay "robz_ck_b"}{kill_delay "robz_ck_s1"}{kill_delay "robz_ck_s"}{kill_delay "robz_ck_a1"}{kill_delay "robz_ck_a"}{kill_delay "robz_ck_m1"}{kill_delay "robz_ck_m"}{kill_delay "robz_ck_d1"}{kill_delay "robz_ck_d"}
			{kill_delay "robz_ck_cut"}
			{kill_delay "robz_ck_mx"}
			{clear_inventory}
		}
	}
)
