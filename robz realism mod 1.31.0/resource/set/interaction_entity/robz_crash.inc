; ============================================================================================================
; robz_crash.inc - the one crash rule for every vehicle family (RobZ Realism 1.31.0, AS64)
; ============================================================================================================
; 2026-12-04 owner: "Make the vehicle crash more realistic and universal" (after, the same day: "Make the bikes
;   not explode when touching eachother, or way too easily in general"). New file, defines only; included by
;   entity.set before vehicle.inc. Was: a different crash rule in each family (moto.inc, car.inc, tank.inc,
;   railway.inc). Records: E:/arsenal-tmp/wave23/crash.records.md
;
; HOW IT RUNS
;   Each family calls its table from its own {on contact}: moto.inc ("robz_crash_moto"), car.inc
;   ("robz_crash_car"), tank.inc ("robz_crash_armored", "robz_crash_light", "robz_crash_medium",
;   "robz_crash_heavy"), railway.inc cistern ("robz_crash_train"). The engine sends a contact to BOTH vehicles,
;   each with the other one as effector (game/entity/eGameEntityPhysics.cpp:432-434, 627-650), so each side
;   judges only the damage to itself; both sides are reached.
;   Speeds:  closing  = min_speed, the closing speed along the contact normal, either way, km/h
;                       (eGameEntityPhysics.cpp:328, 432; game/interaction/eIA_If.cpp:418-430)
;            striker  = effector_velocity, the striker own speed toward this vehicle, km/h (eIA_If.cpp:583-599)
;   A new vehicle carries the tag robz_crash_grace for 10 s (vehicle.inc, block vehicle, on spawn): no crash
;   damage then, so one group spawned touching can start together unharmed.
;   Guns, ammunition boxes and machine gun stands keep their own rules in cannon.inc (crushed by a tank).
;   Real weapon hits and blasts are not touched here: contact only.
;
; THE RULE (figures in the tables below, the reason for each figure in the records)
;   class ladder, light to heavy: moto 200 kg | car below 2500 kg | truck from 2500 kg | armoured car or
;   halftrack | light tank | medium tank | heavy tank | train. Striker class from its props, this vehicle
;   class from the table its family calls (car or truck by own mass, min_mass).
;   - crush:   striker above 10 km/h toward this vehicle: the touched part is destroyed, a body touch crushes
;              (no blast, flag crush as before). Only train over anything up to an armoured car, a tank over a
;              bike, car or truck, an armoured car over a bike.
;   - 20 km/h: closing above 20: a touched wheel or track breaks when the striker is as heavy or heavier.
;              Bike: any touched part, as the moto rule of the same day. Tank against tank: nothing.
;   - 40 km/h: closing above 40: any touched part breaks when the striker is as heavy or heavier; a wheel or
;              track when it is one class lighter. Tanks: a touched track only, by a tank of the class next
;              below or heavier. The rider of a bike, the crew of an open car (below 1500 kg) are thrown
;              off: each may die, chance 0.25 on a bike, 0.15 in an open car, never a sure kill.
;   - walls:   a construction of concrete or steel (not small debris) counts as heavier than any vehicle.
;   - never:   an explosion or fire from a contact. Bike against bike breaks nothing.
;
; ALERTS (ROBZ-ALERT, console)
;   robz_crash_armored_with_class  striker has armored_car and a tank class: treated as armoured car
;   robz_crash_tank_unclassed      striker has tank but no light, medium or heavy: treated as light tank
;   robz_crash_vehicle_unclassed   striker is a vehicle of no class (not gun, boat or plane): row other
;   robz_crash_car_heavy_self      a car block vehicle weighs over 20 t: uses the truck table
;   robz_crash_old_heavy_contact   the retired moto event test_heavy_contact was called (moto.inc)
; ============================================================================================================

; robz_crash_hit: one row of a table, run on the struck vehicle.
;   args 0 crush - striker above this km/h toward this vehicle crushes it, 999 = never
;        1 light - closing above this km/h breaks a touched wheel or track, 999 = never
;        2 all   - closing above this km/h breaks any touched part, 999 = never
;        3 crew  - closing above this km/h throws the crew off, 999 = never
;        4 die   - chance for each thrown man to die, 0 to 1
;   e.g. ("robz_crash_hit" args 10 20 40 40 0.15)
(define "robz_crash_hit"
	{if effector_velocity %0
		{component destroy}
		{if volume "body"
			{set "crush" 1}
			{call "explosion"}
		}
		else min_speed %2
		{component break}
		else min_speed %1
		{if component "wheel"
			{component break}
			else component "track"
			{component break}
		}
	}
	{if min_speed %3
		{crew_throw_off up 1.5 0.5 dir 2 1 forward 2 1 turn 0 30 rnd_die %4}
	}
)

; robz_crash_chain: picks the row by the striker class, first match wins.
;   rail armored heavy medium light truck car moto other wall - one row each, five figures as robz_crash_hit
(define "robz_crash_chain"
	{if not impregnable
		{if not tagged "robz_crash_grace"
			{if effector "railway"
				("robz_crash_hit" args %rail)
				else effector "armored_car"
				{if effector "light tank"
					{con "ROBZ-ALERT robz_crash_armored_with_class: striker has armored_car and light tank, treated as armoured car, robz_crash.inc robz_crash_chain"}
					else effector "medium tank"
					{con "ROBZ-ALERT robz_crash_armored_with_class: striker has armored_car and medium tank, treated as armoured car, robz_crash.inc robz_crash_chain"}
					else effector "heavy tank"
					{con "ROBZ-ALERT robz_crash_armored_with_class: striker has armored_car and heavy tank, treated as armoured car, robz_crash.inc robz_crash_chain"}
				}
				("robz_crash_hit" args %armored)
				else effector "heavy tank"
				("robz_crash_hit" args %heavy)
				else effector "medium tank"
				("robz_crash_hit" args %medium)
				else effector "light tank"
				("robz_crash_hit" args %light)
				else effector "tank"
				{con "ROBZ-ALERT robz_crash_tank_unclassed: striker has tank but no light, medium or heavy, treated as light tank, robz_crash.inc robz_crash_chain"}
				("robz_crash_hit" args %light)
				else effector "truck"
				("robz_crash_hit" args %truck)
				else effector "car"
				("robz_crash_hit" args %car)
				else effector "moto"
				("robz_crash_hit" args %moto)
				else effector "airborne"
				; a plane: vehicle.inc block vehicle, contact_airborne, as before
				else effector "vehicle"
				{if not effector "cannon"
					{if not effector "marine"
						{con "ROBZ-ALERT robz_crash_vehicle_unclassed: striker is a vehicle of no crash class, row other used, robz_crash.inc robz_crash_chain"}
					}
				}
				("robz_crash_hit" args %other)
				else effector "construction"
				{if not effector "small"
					{if effector "concrete"
						("robz_crash_hit" args %wall)
						else effector "steel"
						("robz_crash_hit" args %wall)
					}
				}
			}
		}
	}
)

; ------------------------------------------------------------------------------------------------------------
; THE TABLES: one per struck class. Columns: crush, light, all, crew, die (see robz_crash_hit).
; 10 = crush speed [E], 20 = medium, 40 = high [E], 999 = never.
; ------------------------------------------------------------------------------------------------------------

; struck: motorcycle (moto.inc). Bike against bike breaks nothing (owner, same day). Any touched part from 20.
(define "robz_crash_moto"
	("robz_crash_chain"
		rail(10   20   20   40   0.25)
		armored(10   20   20   40   0.25)
		heavy(10   20   20   40   0.25)
		medium(10   20   20   40   0.25)
		light(10   20   20   40   0.25)
		truck(999  20   20   40   0.25)
		car(999  20   20   40   0.25)
		moto(999  999  999  40   0.25)
		other(999  40   40   40   0.25)
		wall(999  20   20   40   0.25)
	)
)

; struck: open car below 1500 kg (jeep, kubelwagen, schwimmwagen): crew may be thrown above 40.
(define "robz_crash_car_open"
	("robz_crash_chain"
		rail(10   20   40   40   0.15)
		armored(999  20   40   40   0.15)
		heavy(10   20   40   40   0.15)
		medium(10   20   40   40   0.15)
		light(10   20   40   40   0.15)
		truck(999  20   40   40   0.15)
		car(999  20   40   40   0.15)
		moto(999  40   999  999  0)
		other(999  40   999  999  0)
		wall(999  20   40   40   0.15)
	)
)

; struck: closed car 1500 to 2500 kg: as the open car, crew stays inside.
(define "robz_crash_car_closed"
	("robz_crash_chain"
		rail(10   20   40   999  0)
		armored(999  20   40   999  0)
		heavy(10   20   40   999  0)
		medium(10   20   40   999  0)
		light(10   20   40   999  0)
		truck(999  20   40   999  0)
		car(999  20   40   999  0)
		moto(999  40   999  999  0)
		other(999  40   999  999  0)
		wall(999  20   40   999  0)
	)
)

; struck: truck from 2500 kg. A car is one class lighter: wheels only, from 40.
(define "robz_crash_truck"
	("robz_crash_chain"
		rail(10   20   40   999  0)
		armored(999  20   40   999  0)
		heavy(10   20   40   999  0)
		medium(10   20   40   999  0)
		light(10   20   40   999  0)
		truck(999  20   40   999  0)
		car(999  40   999  999  0)
		moto(999  999  999  999  0)
		other(999  999  999  999  0)
		wall(999  20   40   999  0)
	)
)

; struck: car block (car.inc): truck, closed car or open car by own mass.
(define "robz_crash_car"
	{if min_mass 20000
		{con "ROBZ-ALERT robz_crash_car_heavy_self: a car block vehicle weighs over 20 t, truck table used, robz_crash.inc robz_crash_car"}
	}
	{if min_mass 2500
		("robz_crash_truck")
		else min_mass 1500
		("robz_crash_car_closed")
		else
		("robz_crash_car_open")
	}
)

; struck: armoured car or halftrack (tank.inc block armored_car). Not crushed by tanks, as before.
(define "robz_crash_armored"
	("robz_crash_chain"
		rail(10   20   40   999  0)
		armored(999  20   40   999  0)
		heavy(999  20   40   999  0)
		medium(999  20   40   999  0)
		light(999  20   40   999  0)
		truck(999  40   999  999  0)
		car(999  999  999  999  0)
		moto(999  999  999  999  0)
		other(999  999  999  999  0)
		wall(999  40   999  999  0)
	)
)

; struck: light tank. Tanks: a touched track only, from 40; a train breaks tracks from 20, any part from 40.
(define "robz_crash_light"
	("robz_crash_chain"
		rail(999  20   40   999  0)
		armored(999  40   999  999  0)
		heavy(999  40   999  999  0)
		medium(999  40   999  999  0)
		light(999  40   999  999  0)
		truck(999  999  999  999  0)
		car(999  999  999  999  0)
		moto(999  999  999  999  0)
		other(999  999  999  999  0)
		wall(999  40   999  999  0)
	)
)

; struck: medium tank.
(define "robz_crash_medium"
	("robz_crash_chain"
		rail(999  20   40   999  0)
		armored(999  999  999  999  0)
		heavy(999  40   999  999  0)
		medium(999  40   999  999  0)
		light(999  40   999  999  0)
		truck(999  999  999  999  0)
		car(999  999  999  999  0)
		moto(999  999  999  999  0)
		other(999  999  999  999  0)
		wall(999  40   999  999  0)
	)
)

; struck: heavy tank.
(define "robz_crash_heavy"
	("robz_crash_chain"
		rail(999  20   40   999  0)
		armored(999  999  999  999  0)
		heavy(999  40   999  999  0)
		medium(999  40   999  999  0)
		light(999  999  999  999  0)
		truck(999  999  999  999  0)
		car(999  999  999  999  0)
		moto(999  999  999  999  0)
		other(999  999  999  999  0)
		wall(999  40   999  999  0)
	)
)

; struck: railway car (railway.inc cistern): nothing breaks on a train in a crash.
(define "robz_crash_train"
	("robz_crash_chain"
		rail(999  999  999  999  0)
		armored(999  999  999  999  0)
		heavy(999  999  999  999  0)
		medium(999  999  999  999  0)
		light(999  999  999  999  0)
		truck(999  999  999  999  0)
		car(999  999  999  999  0)
		moto(999  999  999  999  0)
		other(999  999  999  999  0)
		wall(999  999  999  999  0)
	)
)
