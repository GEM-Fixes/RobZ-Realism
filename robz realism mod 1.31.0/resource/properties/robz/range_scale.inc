; range_scale.inc: GENERATED from range_scale.rules.inc by tools/rangescale (rangescale.js macros). Do not edit by hand: edit the rules file and run macros again.
; rules version 2; 20 game units = 1 m. Arithmetic results are floats, read back with 6 digits (SDL-26, SDL-27).

; scale_barrage: {range} {speed} {gravity} of a direct-aim gun of group barrage from its real data (real max range at 45 deg, barrage mode of field and AA guns (direct aim))
;   real_m - real max range at 45 deg, m (game range = 0.033333 x real_m) (the mod's hand values are rounded to 10 m; the macro is exact)
;   mps - real muzzle velocity, m/s (game speed = 0.33 x mps)
;   e.g. ("scale_barrage" real_m(13290) mps(680))
(define "scale_barrage"
	{range (* 0.033333 %real_m) (* 0.033333 %real_m)}
	{speed (* 0.33 %mps)}
	{gravity (/ (* (* 0.33 %mps) (* 0.33 %mps)) (* 9.82 (* 0.033333 %real_m)))}	; max range reached just under 45 deg (9.82, not 9.81)
)

; scale_howitzer: {range} {speed} {gravity} of a direct-aim gun of group howitzer from its real data (real max range at 45 deg, howitzers and heavy guns (direct aim))
;   real_m - real max range at 45 deg, m (game range = 0.033333 x real_m) (the mod's hand values are rounded to 10 m; the macro is exact)
;   mps - real muzzle velocity, m/s (game speed = 0.33 x mps)
;   e.g. ("scale_howitzer" real_m(13290) mps(680))
(define "scale_howitzer"
	{range (* 0.033333 %real_m) (* 0.033333 %real_m)}
	{speed (* 0.33 %mps)}
	{gravity (/ (* (* 0.33 %mps) (* 0.33 %mps)) (* 9.82 (* 0.033333 %real_m)))}	; max range reached just under 45 deg (9.82, not 9.81)
)

; scale_infantry_gun: {range} {speed} {gravity} of a direct-aim gun of group infantry_gun from its real data (real max range at 45 deg, infantry guns in barrage mode (direct aim))
;   real_m - real max range at 45 deg, m (game range = 0.066667 x real_m) (the mod's hand values are rounded to 5 m; the macro is exact)
;   mps - real muzzle velocity, m/s (game speed = 1 x mps)
;   e.g. ("scale_infantry_gun" real_m(13290) mps(680))
(define "scale_infantry_gun"
	{range (* 0.066667 %real_m) (* 0.066667 %real_m)}
	{speed (* 1 %mps)}
	{gravity (/ (* (* 1 %mps) (* 1 %mps)) (* 9.82 (* 0.066667 %real_m)))}	; max range reached just under 45 deg (9.82, not 9.81)
)

; scale_mortar_heavy: {range} of a curved-aim weapon (85 -> 50 deg launch) of group mortar_heavy from its real max range (effective range of crew mortars (curved aim) against an area target, set from the real max range on the heavy-mortar line); the launch angle runs 85 -> 50 deg with the speed and gravity below
;   real_m - real max range at 45 deg, m (game aim and max range = 226.5 + 0.01233 x real_m) (the mod's hand values are rounded to 5 m; the macro is exact)
;   e.g. ("scale_mortar_heavy" real_m(14600))
(define "scale_mortar_heavy"
	{range (+ 226.5 (* 0.01233 %real_m)) (+ 226.5 (* 0.01233 %real_m))}
	{speed 220}
	{gravity 10}
)

; scale_mortar_direct: {range} {speed} {gravity} of a direct-aim gun of group mortar_direct from its real data (effective range of the Type 4 Ha-To 30 cm heavy mortar against an area target (direct aim), set from the real max range on the heavy-mortar line)
;   real_m - real max range at 45 deg, m (game range = 226.5 + 0.01233 x real_m) (the mod's hand values are rounded to 5 m; the macro is exact)
;   mps - real muzzle velocity, m/s (game speed = 0.33 x mps)
;   e.g. ("scale_mortar_direct" real_m(13290) mps(680))
(define "scale_mortar_direct"
	{range (+ 226.5 (* 0.01233 %real_m)) (+ 226.5 (* 0.01233 %real_m))}
	{speed (* 0.33 %mps)}
	{gravity (/ (* (* 0.33 %mps) (* 0.33 %mps)) (* 9.82 (+ 226.5 (* 0.01233 %real_m))))}	; max range reached just under 45 deg (9.82, not 9.81)
)

; scale_rocket: {range} {speed} {gravity} of a direct-aim gun of group rocket from its real data (effective range of rocket launchers against an area target, set from the real max range on the rocket line)
;   real_m - real max range at 45 deg, m (game range = 204 + 0.0146 x real_m) (the mod's hand values are rounded to 5 m; the macro is exact)
;   mps - real muzzle velocity, m/s (game speed = 0.33 x mps)
;   e.g. ("scale_rocket" real_m(13290) mps(680))
(define "scale_rocket"
	{range (+ 204 (* 0.0146 %real_m)) (+ 204 (* 0.0146 %real_m))}
	{speed (* 0.33 %mps)}
	{gravity (* 3 (/ (* (* 0.33 %mps) (* 0.33 %mps)) (* 100 100)))}	; the arc of speed 100 with gravity 3: gravity x (speed / 100)^2
)

; scale_canister: {range} of the {parameters "canister"} ammo block of a weapon (per-ammo range, called inside that block) of group canister from its real max range (effective range of canister rounds against men, on the small-arms line (real effective canister range)); only {range} is set
;   real_m - the real range the title names, m (game range of that ammo = 45 + 0.166667 x real_m)
;   e.g. ("scale_canister" real_m(14600))
(define "scale_canister"
	{range (+ 45 (* 0.166667 %real_m)) (+ 45 (* 0.166667 %real_m))}
)
