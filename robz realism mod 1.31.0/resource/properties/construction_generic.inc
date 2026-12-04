; declare_fire_volume: {Volume "fire%0" {able} {tags}} {Volume "smoke%0" {able} {tags}}
;   %0 - text in {Volume}
;   e.g. ("declare_fire_volume" args 0)
(define "declare_fire_volume"
	{Volume "fire%0"
		{able clear}
		{tags "fire"}
	}
	{Volume "smoke%0"
		{able clear}
		{tags "fire"}
	}
)
; declare_fire_volumes: {props "burning_old"}, calls "declare_fire_volume"
;   e.g. none in the mod (called from vanilla files)
(define "declare_fire_volumes"
	{props "burning_old"}
	("declare_fire_volume" args 0)	("declare_fire_volume" args 1)
	("declare_fire_volume" args 2)	("declare_fire_volume" args 3)
	("declare_fire_volume" args 4)	("declare_fire_volume" args 5)
	("declare_fire_volume" args 6)	("declare_fire_volume" args 7)
	("declare_fire_volume" args 8)	("declare_fire_volume" args 9)
)
; armor_construction: {armor {setting}}
;   calibre - {calibre}, [?]
;   e.g. ("armor_construction" calibre(5))
(define "armor_construction"
	{armor
		{setting "body"
			{threshold {pierce {calibre %calibre}}}
			{ray_cast_thickness}
			{volumes "body*"}
			{volumes "box*" "wire*" "wires*" "wood*" "door*"}	; 2026-12-03 owner 107.5 "do it": added, was body* only; Gates of Hell construction_generic.inc covers these names [G]
			{volumes "wall*"}	; 2026-12-03 owner "Fix set 126 and 127": added, was body* box* wire* wires* wood* door*; base game wall* volumes had no figure and read 0, now ray cast like body [E]
		}
		{setting "roof"
			{threshold {pierce {calibre %calibre}}}
			{ray_cast_thickness}
			{volumes "roof*"}
			{volumes "floor*"}	; 2026-12-03 owner 107.5 "do it": added, was roof* only; floors read path x the props material [G] Gates of Hell roof area
		}
		; 2026-12-03 owner 107.5 "do it": window area added, windows were on no area and read their own Thickness (vanilla 0.2).
		; A window is a glass pane of 3-4 mm: at glass steelEquivalent 0.001 that is about 0.004 mm, so it stops nothing.
		; The area gives that as a flat figure; 0.01 is the least figure the mod uses (no zero: the engine warns on 0) [E].
		; Not ray cast: an area cannot name a material, and the props material (concrete, wood) would read the opening as wall.
		{setting "window"
			{volumes "window*"}
			{thickness 0.01}
		}
	}
)

; blast_protection: {armor {setting}}
;   dmg - {value}, [?]
;   e.g. ("blast_protection" dmg(6))
(define "blast_protection"
	{armor
		{setting "body"
			{threshold {blast {value %dmg}}}
		}
		{setting "roof"
			{threshold {blast {value %dmg}}}
		}
	}
)

; frag_grenade_protection: calls "blast_protection"
;   e.g. ("frag_grenade_protection")
(define "frag_grenade_protection"
	("blast_protection" dmg(6))
)

; armor_light: calls "armor_construction"
;   e.g. ("armor_light" args 0.5)
(define "armor_light"
	("armor_construction" calibre(5))   ; rifles+
)
; armor_medium: {armor {setting}}, calls "armor_construction"
;   e.g. ("armor_medium" args 1.0)
(define "armor_medium"
	("armor_construction" calibre(12))	; at rifles+
	{armor
		{setting "body"
			{threshold
				{blast {value 2.5}}	; = blast energy 0.5 (armour sees 5 x E): any frag ring passes, no 57mm protection (comment fixed 2026-11-29)
			}
			{durability
				{blast {value 15}}	; one direct 75mm fg_minimum hit (core 4.0 -> 20) breaks it; a near miss in the 1.2 ring (6) needs 3 (comment fixed 2026-11-29)
				{pierce {value 350}}
			}
		}
		{setting "roof"
			{threshold
				{blast {value 2.5}}
			}
			{durability
				{blast {value 10}}	; will broke down after 1 hit by 75mm fg
				{pierce {value 50}}
			}
		}
	}
)
; armor_heavy: {armor {setting}}, calls "armor_construction"
;   e.g. ("armor_heavy" args 0.8)
(define "armor_heavy"
	("armor_construction" calibre(30))	; guns only
	{armor
		{setting "body"
			{threshold
				{blast {value 6}}	; = blast energy 1.2: stops the 57mm frag ring (1.0) but not a direct 57mm hit (core 1.9 -> 9.6) (comment fixed 2026-11-29)
			}
			{durability
				{blast {value 20}}	; one direct 75mm fg_minimum hit (core 4.03 -> 20.1) just breaks it; a near miss in the 1.2 ring (6) needs 4 (comment fixed 2026-11-29)
				{pierce {value 800}}
			}
		}
		{setting "roof"
			{threshold
				{blast {value 6}}
			}
			{durability
				{blast {value 10}}	; will broke down after 1 hit by mortar
				{pierce {value 100}}
			}
		}
	}
)

; light_concrete: {armor {setting}}
;   e.g. ("light_concrete")
(define "light_concrete"
	{armor
		{setting "body"
			{durability {pierce {koef 5}}}
		}
		{setting "roof"
			{durability {pierce {koef 5}}}
		}
	}
)

; armor_adjustable: {armor {setting}}
;   thresh_fg - {value}, [?]
;   thresh_ap - {value}, [?]
;   calibre - {calibre}, [?]
;   dur_fg - {value}, [?]
;   dur_ap - {value}, [?]
;   e.g. ("armor_adjustable" thresh_fg(4) thresh_ap(10) dur_fg(2) dur_ap(50) calibre(0))
(define "armor_adjustable"
	{armor
		{setting "body"
			{threshold  {blast 	{value %thresh_fg}}
				{pierce {value %thresh_ap} {calibre %calibre}}}

			{durability {blast 	{value %dur_fg}}
				{pierce {value %dur_ap}}}
		}
		{setting "roof"
			{threshold {blast {value 6}}}
			{durability {blast {value 10}}}
		}
	}
)

; armor_house_wood: calls "armor_medium" "frag_grenade_protection"
;   e.g. ("armor_house_wood")
(define "armor_house_wood"
	("armor_medium")
	("frag_grenade_protection")
)

; armor_house_concrete: calls "armor_medium" "frag_grenade_protection" "light_concrete"
;   e.g. none in the mod (called from vanilla files)
(define "armor_house_concrete"
	("armor_medium")
	("frag_grenade_protection")
	("light_concrete")
)

; armor_house_concrete_light: calls "armor_medium" "frag_grenade_protection" "light_concrete"
;   e.g. none in the mod (called from vanilla files)
(define "armor_house_concrete_light"
	("armor_medium")
	("frag_grenade_protection")
	("light_concrete")
)

; armor_house_wood_heavy: calls "armor_heavy" "frag_grenade_protection"
;   e.g. none in the mod (called from vanilla files)
(define "armor_house_wood_heavy"
	("armor_heavy")
	("frag_grenade_protection")
)


; armor_hedgehog_big: calls "armor_adjustable"
;   e.g. ("armor_hedgehog_big")
(define "armor_hedgehog_big"
	("armor_adjustable" thresh_fg(40) thresh_ap(100) dur_fg(60) dur_ap(300) calibre(85))
)
; armor_hedgehog: calls "armor_adjustable"
;   e.g. ("armor_hedgehog")
(define "armor_hedgehog"
	("armor_adjustable" thresh_fg(20) thresh_ap(60) dur_fg(30) dur_ap(150) calibre(50))
)

; armor_fabric: calls "armor_adjustable"
;   e.g. ("armor_fabric")
(define "armor_fabric"
	("armor_adjustable" thresh_fg(2) thresh_ap(0.5) dur_fg(5) dur_ap(10) calibre(0))
)

; armor_stack: calls "armor_adjustable"
;   e.g. none in the mod (called from vanilla files)
(define "armor_stack"
	("armor_adjustable" thresh_fg(2) thresh_ap(0.5) dur_fg(8) dur_ap(30) calibre(0))
)

; armor_glass: calls "armor_adjustable"
;   e.g. none in the mod (called from vanilla files)
(define "armor_glass"
	("armor_adjustable" thresh_fg(1) thresh_ap(0.2) dur_fg(4) dur_ap(30) calibre(0))
)

; armor_sandbag: calls "armor_adjustable"
;   e.g. none in the mod (called from vanilla files)
(define "armor_sandbag"
	("armor_adjustable" thresh_fg(4) thresh_ap(5) dur_fg(15) dur_ap(90) calibre(5))
)
; armor_sandbag_woodbeam: calls "armor_adjustable"
;   e.g. none in the mod (called from vanilla files)
(define "armor_sandbag_woodbeam"
	("armor_adjustable" thresh_fg(4) thresh_ap(5) dur_fg(15) dur_ap(100) calibre(5))
)
; armor_post: calls "armor_adjustable"
;   e.g. none in the mod (called from vanilla files)
(define "armor_post"
	("armor_adjustable" thresh_fg(4) thresh_ap(5) dur_fg(20) dur_ap(20) calibre(10))
)
; armor_wires: calls "armor_adjustable"
;   e.g. none in the mod (called from vanilla files)
(define "armor_wires"
	("armor_adjustable" thresh_fg(4) thresh_ap(5) dur_fg(12) dur_ap(20) calibre(0))
)
; armor_fence_wood: calls "armor_adjustable"
;   e.g. ("armor_fence_wood")
(define "armor_fence_wood"
	("armor_adjustable" thresh_fg(5) thresh_ap(3) dur_fg(8) dur_ap(15) calibre(0))
)

; armor_use_volume_thickness: {armor {setting}}
;   e.g. ("armor_use_volume_thickness")
(define "armor_use_volume_thickness"
	{armor
		{setting "body"
			{ray_cast_thickness 0}
		}
		{setting "roof"
			{ray_cast_thickness 0}
		}
	}
)

; armor_disable_damage_acc: {armor {setting}}
;   e.g. ("armor_disable_damage_acc")
(define "armor_disable_damage_acc"
	{armor
		{setting "body"
			{disable_damage_acc}
		}
		{setting "roof"
			{disable_damage_acc}
		}
	}
)

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

(include "texmod.inc")

("armor_medium" args(1.0))
