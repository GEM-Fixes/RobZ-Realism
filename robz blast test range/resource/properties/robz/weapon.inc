; TEST COPY of RobZ properties/robz/weapon.inc + the F-long define copies (blast test range, 2026-11-30)
; robz shared macros (macrostd share): one define per name, included where the copies were
; defines: accuracy_boost, fg_medium_v3, fg_minimum, fg_v3, recoveryTime, speed

; accuracy_boost: {ZeroingAccuracy}
;   e.g. ("accuracy_boost")
(define "accuracy_boost"
	{ZeroingAccuracy 0.9 0.8}
)

; fg_medium_v3: {damage} x3
;   %0 - value in {energy}
;   e.g. ("fg_medium_v3" args 8.1)
(define "fg_medium_v3"
	; anti-tank
	{damage blastwave
		{energy (* %0 1.15)}
		{area 0.4 0.5}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.5}
		{area (* 0.7 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
	{damage add blastwave
		{energy 0.1}
		{area (* 1.3 (+ %0 5)) (* 1.3 (+ %0 5))}
	}
)

; fg_minimum: {damage} x3
;   %0 - value in {energy}
;   e.g. ("fg_minimum" args 3.5)
(define "fg_minimum"
	; anti-tank
	{damage blastwave
		{energy (* %0 1.15)}
		{area 0.1 0.2}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.2}
		{area (* 0.5 (+ %0 5)) (* 0.9 (+ %0 5))}
	}
	{damage add blastwave
		{energy 0.1}
		{area (* 1.1 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
)

; fg_v3: {damage} x3
;   %0 - value in {energy}
;   e.g. ("fg_v3" args 5.7)
(define "fg_v3"
	; anti-tank
	{damage blastwave
		{energy (* %0 1.15)}
		{area 0.4 0.5}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.2}
		{area (* 0.5 (+ %0 5)) (* 0.9 (+ %0 5))}
	}
	{damage add blastwave
		{energy 0.1}
		{area (* 1.1 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
)

; recoveryTime: {recoveryTime}
;   r - value in {recoveryTime}
;   e.g. ("recoveryTime" r(50))
(define "recoveryTime"
	{recoveryTime (/ 60 %r)}
)

; speed: {speed}
;   s - value in {speed}
;   e.g. ("speed" s(30))
(define "speed"
	{speed (* 1.0 %s)}
)

; ==== F-long blast rework (2026-11-30), owner: "Begin implementing the now current version of the blast rework" ====
; Strong-only copies of the blast presets for the rounds that carry the F ladder. The originals above and in the
; .presets files stay as they are (rounds not on the ladder still use them). Every folder whose .presets includes
; this file sees them: set/stuff/shell, reactive, reactive/mortar81, mortar107, mortar120, bazooka.

; fg_f: copy of "fg" (shell/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_f" args 3.5)
(define "fg_f"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.15)}
		{area 0.4 0.5}
	}
	; anti-personel
	{damage add blastwave
		{energy 3.6}
		{area 1.5 2}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.2}
		{area (* 0.5 (+ %0 5)) (* 0.9 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
;("_tr" args (* %0 6))
)

; fg_heavy_f: copy of "fg_heavy" (shell/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_heavy_f" args 3.5)
(define "fg_heavy_f"
	; anti-tank
	{damage add blastwave
		{energy %0}
		{area 0 2}
	}
	; anti-apc
	{damage add blastwave
		{energy (* %0 0.2)}
		{area 5.5 6}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.5}
		{area (* 0.7 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
;("_tr" args (* %0 6))
)

; fg_maximum_f: copy of "fg_maximum" (shell/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_maximum_f" args 3.5)
(define "fg_maximum_f"
	; anti-tank
	{damage add blastwave
		{energy %0}
		{area 0 2.5}
	}
	; anti-apc
	{damage add blastwave
		{energy (* %0 0.45)}
		{area (* %0 0.3) (* %0 0.5)}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.5}
		{area (* 0.65 (+ %0 5)) (* 0.95 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
;("_tr" args (* %0 6))
)

; fg_medium_f: copy of "fg_medium" (shell/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_medium_f" args 3.5)
(define "fg_medium_f"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.15)}
		{area 0.8 1.0}
	}
	; anti-personel
	{damage add blastwave
		{energy 3.6}
		{area 2.5 3}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.5}
		{area (* 0.7 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
;("_tr" args (* %0 6))
)

; fg_medium_v2_f_r: copy of "fg_medium_v2" (reactive/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_medium_v2_f_r" args 3.5)
(define "fg_medium_v2_f_r"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.15)}
		{area 0.8 1.0}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.5}
		{area (* 0.7 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
)

; fg_medium_v3_f: copy of "fg_medium_v3" (robz/weapon.inc) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_medium_v3_f" args 3.5)
(define "fg_medium_v3_f"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.15)}
		{area 0.4 0.5}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.5}
		{area (* 0.7 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
)

; fg_minimum_f: copy of "fg_minimum" (robz/weapon.inc) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_minimum_f" args 3.5)
(define "fg_minimum_f"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.15)}
		{area 0.1 0.2}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.2}
		{area (* 0.5 (+ %0 5)) (* 0.9 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
)

; fg_minimum_low_f: copy of "fg_minimum_low" (shell/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_minimum_low_f" args 3.5)
(define "fg_minimum_low_f"
	; anti-tank
	{damage add blastwave
		{energy (* %0 0.8)}
		{area 0.1 0.2}
	}
	; anti-personel
	{damage add blastwave
		{energy 1}
		{area (* 0.4 (+ %0 4)) (* 0.8 (+ %0 4))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
;("_tr" args (* %0 5))
)

; fg_minimum+_f_mortar81: copy of "fg_minimum+" (mortar81/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_minimum+_f_mortar81" args 3.5)
(define "fg_minimum+_f_mortar81"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.15)}
		{area 0.25 0.35}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.35}
		{area (* 0.6 (+ %0 5)) (* 1 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
)

; fg_rocket_heavy_f_r: copy of "fg_rocket_heavy" (reactive/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_rocket_heavy_f_r" args 3.5)
(define "fg_rocket_heavy_f_r"
	; anti-tank
	{damage add blastwave
		{energy %0}
		{area 2 6}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.2}
		{area (* 0.65 (+ %0 5)) (* 1.05 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
)

; fg_rocket_medium_f_r: copy of "fg_rocket_medium" (reactive/.presets) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_rocket_medium_f_r" args 3.5)
(define "fg_rocket_medium_f_r"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.2)}
		{area 1 3}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.2}
		{area (* 0.6 (+ %0 5)) (* 1.1 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
)

; fg_v3_f: copy of "fg_v3" (robz/weapon.inc) for the F ladder, blast rework 2026-11-30
;   (owner: "Begin implementing the now current version of the blast rework").
;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)
;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("fg_v3_f" args 3.5)
(define "fg_v3_f"
	; anti-tank
	{damage add blastwave
		{energy (* %0 1.15)}
		{area 0.4 0.5}
	}
	; anti-personel
	{damage add blastwave
		{energy 1.2}
		{area (* 0.5 (+ %0 5)) (* 0.9 (+ %0 5))}
	}
	; flat 0.1 ring cut (blast rework 2026-11-30): the F ladder in the round replaces it
)
