; robz_repair_spots.inc: helper repair spots
; 2026-12-22 owner: "Make sure all repair spots are easily reachable and the vehicle does not obstruct": macros that give a
;   part of a vehicle, gun, mortar or stand one more place where a soldier can repair it. Was: no such macros; 392 parts that a
;   script can break had no volume at all, so no soldier could repair them, and some volumes were blocked by the obstacle
;   zones of the unit itself.
; Included once, by properties/vehicle.ext, so every def that reads vehicle.ext (directly or through tank, car, armoredcar,
;   cannon and so on) knows them. There is no as64 copy of vehicle.ext or of this file: all three game builds read these.
;
; HOW A SOLDIER FINDS THE PLACE (engine, read only)
;   - of all broken parts he takes the volume whose centre is nearest to him, in 3D (eRepair.cpp CheckHands)
;   - the order then names that volume by its FIRST tag, which is always the volume name (eGameEntityVolume.cpp:49, tags are
;     kept in the order given, not sorted), so the tag no_target can never send him to another box
;   - he walks to points on the edge of the flat rectangle of the box, pushed out of the obstacle zones (eOrderBind.cpp)
;
; WHAT THE BOX DOES NOT DO
;   {able clear}  no bullet, no blast, no contact, no obstacle, not visible, not selectable: it can not be hit, it does
;                 not change the obstacle shape and no damage chance
;                 only fire that touches the box still finds it: one more small smoke puff, no damage (eGameEntityBurning.cpp)
;   {Density 0}   no weight, so the mass centre of the vehicle stays
;   no_target     no aim point for guns and AI
;   own bone      (first macro) the part has no other volume: the engine then looks for the broken view on the bone of this
;                 box; on an own empty bone nothing of the model can change
;
; RULES
;   - the centre of an irregular real volume (.vol file) is the mean of 16 random points inside it, drawn new at each load
;     (eTraceVolume.cpp ComputePoints), so one helper below its middle can lose to it: put several helpers around the middle
;   - call it as the LAST line of the def, inside the last closing bracket, after the model and all other volumes: the first volume of a part gives the bone
;     of the broken view, and that must stay the real one
;   - keep the box inside the outer bounds of the unit (every volume counts for the bounds, also this one)
;   - only for a part that has a {component} block; the name of the part without quotes
;   - units: 20 = 1 m; x forward, y to the right (left wheels have a minus y), z up, zero = the origin of the unit

; robz_repair_spot: a place for a part that has NO volume. Fixed to the hull.
;   part - name of the part (text, without quotes)
;   x y z - centre of the box in the unit
;   l w h - length (x), width (y), height (z) of the box
;   e.g. half-track sdkfz251_1, at the gun mount: ("robz_repair_spot" part(turret) x(3.1) y(0) z(10) l(8) w(14) h(2))
(define "robz_repair_spot"
	{skeleton
		{bone "robz_spot_%part"}
	}
	{volume "robz_spot_%part"
		{Box %l %w %h}
		{Bone "robz_spot_%part"}
		{Position %x %y %z}
		{Density 0}
		{tags "no_target"}
		{component "%part"}
		{able clear}
	}
)

; robz_repair_spot_on: a better place for a part that HAS a volume which is blocked or has too few free places.
;   It sits at the same x and y as that volume but lower, so it is the nearer one from every side: on the turret bone when
;   that volume turns with the turret, else on the hull bone (not on the elevating gun bone). One call per blocked volume.
;   part - name of the part (text, without quotes)
;   n - number that makes the name unique in the unit for this part (1, 2, ..)
;   bone - turret bone or hull bone of the model (text, without quotes)
;   x y z - centre of the box ON THAT BONE (from the model: place of the box less the origin of the bone, along the axes of the bone)
;   l w h - length, width, height of the box
;   e.g. towed gun pak40: ("robz_repair_spot_on" part(turret) n(1) bone(turret) x(-2) y(0) z(-10) l(20) w(28) h(2))
(define "robz_repair_spot_on"
	{volume "robz_spot_%part_%n"
		{Box %l %w %h}
		{Bone "%bone"}
		{Position %x %y %z}
		{Density 0}
		{tags "no_target"}
		{component "%part"}
		{able clear}
	}
)
