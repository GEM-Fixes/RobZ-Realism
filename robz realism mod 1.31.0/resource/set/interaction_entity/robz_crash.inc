; ============================================================================================================
; robz_crash.inc - the one crash rule for every vehicle family and every gun (RobZ Realism 1.31.0, AS64)
; ============================================================================================================
; 2026-12-04 owner: "Make the vehicle crash more realistic and universal" (after, the same day: "Make the bikes
;   not explode when touching eachother, or way too easily in general"). New file, defines only; included by
;   entity.set before vehicle.inc. Was: a different crash rule in each family (moto.inc, car.inc, tank.inc,
;   railway.inc). Records: E:/arsenal-tmp/wave23/crash.records.md
; 2026-12-04 owner, second pass: "All cannons and towed guns should all get their own realistic crash rules" and
;   "More damage should probably be done in collisions no? Especially when forced on by a tank. Things like a
;   gun should get wrecked if its in the way"; answers "145.1 all 4 / 145.2 your pick / 145.3 your pick /
;   145.4 your pick". Adds the gun tables, the quiet wreck, crush from 5 km/h, the engine on a front hit, the
;   stall and the push. Records: E:/arsenal-tmp/wave23/crash2.records.md, owner table crash2/rule-table.md
;
; EVERY SPEED AND CHANCE IN THIS FILE IS AN ESTIMATE [E]: km/h figures picked for a realistic feel, not measured.
;
; 2026-12-04 speed23 (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"):
;   every km/h band in the tables below is a REAL speed, entered at 2/3 so the same real event triggers:
;   real 5 / 10 / 20 / 40 km/h = game 3.33 / 6.67 / 13.33 / 26.67 km/h (vehicle MaxSpeed is real x 2/3,
;   Goliath 1:1). The words in this header and in the comments stay in real km/h. Chances and death
;   chances are unchanged. Was: the tables held the real figures 5, 10, 20, 40.
;
; HOW IT RUNS
;   Each family calls its table from its own {on contact}: moto.inc ("robz_crash_moto"), car.inc
;   ("robz_crash_car"), tank.inc ("robz_crash_armored", "robz_crash_light", "robz_crash_medium",
;   "robz_crash_heavy"), railway.inc cistern ("robz_crash_train"), cannon.inc gun class blocks
;   ("robz_crash_gun_g0" to "robz_crash_gun_g4", "robz_crash_gun_fixed"). The engine sends a contact to BOTH
;   sides, each with the other one as effector (game/entity/eGameEntityPhysics.cpp:432-434, 627-650), so each
;   side judges only the damage to itself; both sides are reached.
;   Speeds:  closing  = min_speed, the closing speed along the contact normal, either way, km/h
;                       (eGameEntityPhysics.cpp:328, 432; game/interaction/eIA_If.cpp:418-430)
;            striker  = effector_velocity, the striker own speed toward this side, km/h (eIA_If.cpp:583-599)
;   A new vehicle or gun carries the tag robz_crash_grace for 10 s (vehicle.inc block vehicle, and
;   robz_gun_spawn below for guns): no crash damage then. A wreck (tag destroyed) takes no crash rule.
;   Real weapon hits, blasts and the killzone lines in cannon.inc are not touched here: contact only.
;   2026-12-10 owner: "Make sure the collision script is equipped to handle this."
;   (ram volumes, job crashram). A ram box (volume "ram") is live only on the vehicle that pushes the other (it
;   moves, colliders.set canPush or canPushBroken, eGameEntityPhysics.cpp:565-578), and that vehicle gets volume
;   "ram" as its touched volume. The ram has no part and is not body, so the touched-part steps did nothing to the
;   pushing vehicle. Now a ram contact counts as a hull contact: robz_crash_ram_part (body) and
;   robz_crash_ram_track (one track), once per 3 s. Review: E:/RobZ Realism/notes/robz-crash-ram-review.md
;
; GUN CLASSES (one props word on each gun def, real travelling weight, table crash2/gun_weights.tsv)
;   robz_gun_g0 under 150 kg | g1 150 to 600 kg | g2 0.6 to 2 t | g3 2 to 8 t | g4 over 8 t
;   robz_gun_fixed  emplaced or on a fixed stand: treated as g4
;
; THE RULE (figures in the tables below)
;   class ladder, light to heavy: bike | car below 2500 kg | truck from 2500 kg | armoured car or halftrack |
;   light tank | medium tank | heavy tank | train. Striker class from its props; a gun striker by its gun class.
;   - wreck:   the vehicle or gun dies quietly: no blast, no fire, no ammunition going off (robz_crash_wreck).
;   - crush:   a tank above 5 km/h toward a bike, car or truck (light tank: bike and car only), a train above
;              10: the touched part is destroyed, a body touch wrecks it.
;   - disable: wheels and the touched part break (light tank on a truck, heavy or medium tank on an armoured
;              car, a tank on a gun one step too heavy to wreck).
;   - closing 10 to 20, wheeled of similar weight: a touched wheel breaks; else a hit on the front half may
;              break the engine (chance 0.3: there is no radiator part, the engine stands in for it).
;   - closing 20 to 40: any touched part. Above 40: a bike, car or truck is wrecked, armoured cars lose parts.
;   - tanks:   never crushed. Tank against tank from 20 closing: the touched track breaks; above 40 both
;              engines stall for 6 s. Struck by a tank two classes heavier: any touched part from 20.
;              A tank over a truck or a gun of class g2 or heavier above 20: the touched track breaks, 0.15.
;   - crews:   thrown off from 40 closing and before any wreck, death chance 0.05 in a closed cab or truck,
;              0.15 on a bike or in an open car (below 1500 kg). Gun crews are thrown with no death chance.
;   - guns:    see the gun tables. A linked (limbered) gun takes nothing below 20 closing. Guns, bikes and
;              cars never harm a fixed or g4 gun. A gun striker never crushes (it does not move by itself).
;   - walls:   rock, house, pillbox and heavy steel (row wall) count as heavier than any vehicle. A garden wall, timber house or
;              sheet steel (row brick) and low masonry, an iron fence or a fuel barrel (row soft) hurt cars and trucks less.
;              Posts, wire, plank fences, small pipes, crates: nothing. 2026-12-22 owner: "Things should cause crash damage as they realistically would".
;              Was: a construction of concrete or steel (not small debris) counts as heavier than any vehicle.
;   - never:   an explosion or fire from a contact. Bike against bike breaks nothing.
;
; ALERTS (ROBZ-ALERT, console)
;   robz_crash_armored_with_class      striker has armored_car and a tank class: treated as armoured car
;   robz_crash_tank_unclassed          striker has tank but no light, medium or heavy: treated as light tank
;   robz_crash_vehicle_unclassed       striker is a vehicle of no class (not gun, boat or plane): row other
;   robz_crash_gun_striker_unclassed   striker has cannon but no robz_gun class word: treated as g0
;   robz_crash_car_heavy_self          a car block vehicle weighs over 20 t: uses the truck table
;   robz_crash_wreck_failed            the quiet wreck ran but the vehicle or gun is not tagged destroyed
;   robz_gun_two_classes               a gun def carries two robz_gun class words (robz_gun_spawn)
;   robz_gun_unclassed                 a gun touched something with no class word (cannon.inc, once per gun)
;   robz_crash_old_heavy_contact       the retired moto event test_heavy_contact was called (moto.inc)
;   robz_crash_ram_crush               a crush speed reached a vehicle on its own ram box: wrecked as a body touch
;   robz_crash_gun_ram                 a gun made a contact with its own ram box: the gun tables have no ram rule
; ============================================================================================================


; ------------------------------------------------------------------------------------------------------------
; SHARED ACTIONS
; ------------------------------------------------------------------------------------------------------------

; robz_crash_wreck: the quiet death (2026-12-04 owner: "Things like a gun should get wrecked if its in the way").
;   Crew thrown first, then the energy overload death of vehicle.inc (break_all, crush sound, wreck model): no
;   explosion, no blastwave, no cook-off. Tag energy_overload stops the car death smoke (car.inc cut_parts);
;   flag crush stops the gun death smoke and torn parts (cannon.inc cut_parts). able exploded blocks a later
;   explosion call. Precedent: tank.inc armored_car blast_hit energy overload.
;   args 0 die - chance for each thrown man to die, 0 to 1
(define "robz_crash_wreck"
	{if not tagged "destroyed"
		{crew_throw_off up 1.5 0.5 dir 2 1 forward 2 1 turn 0 30 rnd_die %0}
		{tags add "energy_overload"}
		{set "crush" 1}
		{able "exploded" 1}
		{call "destroy_energy_overload"}
		{if not tagged "destroyed"
			{con "ROBZ-ALERT robz_crash_wreck_failed: the quiet wreck ran but the entity is not tagged destroyed, robz_crash.inc robz_crash_wreck"}
		}
	}
)

; robz_engine_stall: the engine stalls for a number of seconds, then the vehicle drives on by itself.
;   args 0 seconds. A second stall while one runs does nothing (tag robz_stall), so stalls never add up.
;   The end frees the vehicle only if its engine and running gear work and no crew stun holds it (tags stopped, stopped1).
;   A stun that ends first does not cut the stall short: check_work_mover (vehicle.inc, car.inc) keeps the vehicle
;   halted while the tag robz_stall is set.
;   2026-12-22 owner: "I guess we can have an increased engine stall time and turret sticks." One rule for ramming and for hits. Was: the
;   define robz_crash_stall only, 3 s, tag robz_crash_stall, ended early by any stun that ran out.
(define "robz_engine_stall"
	{if not tagged "robz_stall"
		{if work "mover"
			{tags add "robz_stall"}
			{chassis_work 0}
			{delay %0
				{tags remove "robz_stall"}
				{if not tagged "stopped"
					{if not tagged "stopped1"
						{if work "mover"
							{if not tagged "engine_brake"
								{if "engine_on"
									{if not "wheel_teared"
										; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A9): the engine must work too; flag engine_on is not cleared when the
										;   engine dies, so a dead engine was restarted. Was: {chassis_work 1} without the engine test.
										{if work "engine"
											{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {chassis_work 1}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
)

; robz_crash_stall: both tanks stall for 6 s after a hard tank against tank hit.
;   2026-12-22 owner: "I guess we can have an increased engine stall time and turret sticks." Was: 3 s.
(define "robz_crash_stall" ("robz_engine_stall" args 6))

; robz_crash_push: a tank shoves an armoured car aside, once a second while touching. impulse uses the synced
;   shared random, safe in multiplayer; the push follows the contact direction [I]. Precedent: tank.inc
;   armored_car blast_hit {impulse up 0.1 0.1 dir 1 0.2}.
(define "robz_crash_push"
	{if not tagged "robz_crash_pushed"
		{tags add "robz_crash_pushed"}
		{delay 1 {tags remove "robz_crash_pushed"}}
		{impulse up 0.1 0.1 dir 1 0.2}
	}
)

; robz_crash_box: an ammunition box crushed by a truck or heavier: the crate wreck of cannon.inc end, quiet
;   (flag crush: no blastwave in vehicle.inc explosion_sound, no smoke in cannon.inc cut_parts).
(define "robz_crash_box"
	{set "crush" 1}
	{call "end"}
)


; ------------------------------------------------------------------------------------------------------------
; VEHICLES
; ------------------------------------------------------------------------------------------------------------

; 2026-12-10 owner: "Make sure the collision script is equipped to handle this." (ram volumes, job crashram):
;   robz_crash_ram_part and robz_crash_ram_track stand in for the touched part when the touched volume is the ram
;   box of this vehicle. The engine gives the ram no part (no Component in any RobZ ram) and it is not body, so
;   {component break} and {if component ...} did nothing (E:/arsenal-tmp/wave26/ram/recon.md). A ram contact
;   counts as a hull contact: the body for a touched-part step, one track (left or right at random) for a wheel or
;   track step. A wheeled vehicle has no track part, so a wheel step on a ram does nothing, as a body touch does.
;   Once per 3 s per vehicle (tag robz_crash_ram_hit): the many contact events of one crash count once.
;   Was: nothing broke on the pushing vehicle when its ram was the touched volume.
(define "robz_crash_ram_part"
	{if volume "ram"
		{if not tagged "robz_crash_ram_hit"
			{tags add "robz_crash_ram_hit"}
			{delay 3 {tags remove "robz_crash_ram_hit"}}
			{components "body" break}
		}
	}
)

(define "robz_crash_ram_track"
	{if not tagged "robz_crash_ram_hit"
		{tags add "robz_crash_ram_hit"}
		{delay 3 {tags remove "robz_crash_ram_hit"}}
		{if rand 0.5
			{components "trackleft" break}
			else
			{components "trackright" break}
		}
	}
)

; robz_crash_hit: one row of a vehicle table, run on the struck vehicle. First damage step that matches wins.
;   args 0 crush  - striker above this km/h toward this vehicle: touched part destroyed, body touch wrecks
;        1 wreck  - closing above this km/h: the vehicle is wrecked (robz_crash_wreck)
;        2 dis    - striker above this km/h toward this vehicle: all wheels and the touched part break
;        3 all    - closing above this km/h: any touched part breaks
;        4 light  - closing above this km/h: a touched wheel or track breaks, at chance 5
;        5 chance - chance for 4, 0 to 1, rolled once per 2 s of touching
;        6 front  - closing above this km/h: a touched wheel breaks; else a hit on the front half rolls the
;                   engine at chance 0.3 (on a contact hit_side tells only front half from back half, no side,
;                   eIA_If.cpp:922-940, limits INT-07)
;        7 crew   - closing above this km/h: the crew is thrown off
;        8 die    - chance for each thrown man to die, 0 to 1
;        9 stall  - closing above this km/h: the engine stalls for 6 s (robz_crash_stall)
;       10 push   - striker above this km/h toward this vehicle: pushed aside (robz_crash_push)
;   999 = never. e.g. ("robz_crash_hit" args 5 40 999 20 999 1 999 40 0.15 999 999)
(define "robz_crash_hit"
	{if min_speed %7
		{crew_throw_off up 1.5 0.5 dir 2 1 forward 2 1 turn 0 30 rnd_die %8}
	}
	{if effector_velocity %0
		{component destroy}
		; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G3): owner "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": a struck gun part set black ends a gun unit (robz_cf_black, cannon.inc; tanks and
		;   cars have no handler for it, unchanged). Was: black gun, no wreck, no watch
		{if component "gun" {call "robz_cf_black"}}
		{if volume "body"
			("robz_crash_wreck" args %8)
		}
		{if volume "ram"	; 2026-12-10 owner: "Make sure the collision script is equipped to handle this." the own ram box counts as the body (crashram). Was: nothing
			{con "ROBZ-ALERT robz_crash_ram_crush: a crush speed reached this vehicle on its own ram box, wrecked as a body touch, robz_crash.inc robz_crash_hit"}
			("robz_crash_wreck" args %8)
		}
		else min_speed %1
		("robz_crash_wreck" args %8)
		else effector_velocity %2
		{component break}
		{components "wheel" break}
		("robz_crash_ram_part")	; 2026-12-10 owner: "Make sure the collision script is equipped to handle this." on the own ram box the body breaks (crashram). Was: wheels only
		else min_speed %3
		{component break}
		("robz_crash_ram_part")	; 2026-12-10 owner: "Make sure the collision script is equipped to handle this." on the own ram box the body breaks (crashram). Was: nothing
		else min_speed %4
		{if not tagged "robz_crash_rolled"
			{tags add "robz_crash_rolled"}
			{delay 2 {tags remove "robz_crash_rolled"}}
			{if rand %5
				{if component "wheel"
					{component break}
					else component "track"
					{component break}
					else volume "ram"	; 2026-12-10 owner: "Make sure the collision script is equipped to handle this." on the own ram box one track (crashram). Was: nothing
					("robz_crash_ram_track")
				}
			}
		}
		else min_speed %6
		{if component "wheel"
			{component break}
			else hit_side front
			{if not tagged "robz_crash_rolled"
				{tags add "robz_crash_rolled"}
				{delay 2 {tags remove "robz_crash_rolled"}}
				{if rand 0.3
					{components "engine" break}
				}
			}
		}
	}
	{if min_speed %9
		("robz_crash_stall")
	}
	{if effector_velocity %10
		("robz_crash_push")
	}
)

; robz_crash_chain: picks the vehicle row by the striker class, first match wins.
;   rows: rail armored heavy medium light g0 g1 g2 g3 g4 fixed truck car moto other wall brick soft, eleven figures each
;   as robz_crash_hit. Tank rows come before the gun rows: the tracked guns 203b4, 280br5 and karlthor carry
;   tank props and strike as tanks. An ammunition box striker does nothing.
(define "robz_crash_chain"
	{if not impregnable
		{if not tagged "robz_crash_grace"
			{if not tagged "destroyed"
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
					else effector "ammo_box"
					; an ammunition box: nothing
					else effector "robz_gun_g0"
					("robz_crash_hit" args %g0)
					else effector "robz_gun_g1"
					("robz_crash_hit" args %g1)
					else effector "robz_gun_g2"
					("robz_crash_hit" args %g2)
					else effector "robz_gun_g3"
					("robz_crash_hit" args %g3)
					else effector "robz_gun_g4"
					("robz_crash_hit" args %g4)
					else effector "robz_gun_fixed"
					("robz_crash_hit" args %fixed)
					else effector "cannon"
					{con "ROBZ-ALERT robz_crash_gun_striker_unclassed: striker has cannon but no robz_gun class word, treated as g0, robz_crash.inc robz_crash_chain"}
					("robz_crash_hit" args %g0)
					else effector "truck"
					("robz_crash_hit" args %truck)
					else effector "car"
					("robz_crash_hit" args %car)
					else effector "moto"
					("robz_crash_hit" args %moto)
					else effector "airborne"
					; a plane: vehicle.inc block vehicle, contact_airborne, as before
					else effector "vehicle"
					{if not effector "marine"
						{con "ROBZ-ALERT robz_crash_vehicle_unclassed: striker is a vehicle of no crash class, row other used, robz_crash.inc robz_crash_chain"}
					}
					("robz_crash_hit" args %other)
					; 2026-12-22 owner: "Things should cause crash damage as they realistically would": obstacles by what they are.
					;   wall = does not move (rock, house, pillbox, heavy steel); brick = breaks but is heavy (garden wall, timber house, sheet steel);
					;   soft = low masonry, iron or pipe fence, wire gate, fuel barrel or tank. Posts, wire, light wood: nothing.
					;   Was: every concrete or steel construction without the word small took row wall, wire fences and lamp posts too; rocks nothing.
					else effector "post"
					; lamp post, telegraph post: nothing
					else effector "stone"
					("robz_crash_hit" args %wall)
					else effector "construction"
					{if effector "concrete"
						{if effector "small"
							("robz_crash_hit" args %soft)
							else effector "slow_on_crush"
							("robz_crash_hit" args %wall)
							else effector "wall"
							("robz_crash_hit" args %brick)
							else effector "staged"
							("robz_crash_hit" args %brick)
							else effector "bridge"
							("robz_crash_hit" args %wall)
							else effector "fence"
							("robz_crash_hit" args %soft)
							else effector "shed"
							("robz_crash_hit" args %soft)
							else
							("robz_crash_hit" args %wall)
						}
						else effector "small"
						; small steel or wood (pipe, rail, plank fence, crate): nothing
						else effector "steel"
						{if effector "slow_on_crush"
							{if effector "wall"
								("robz_crash_hit" args %wall)
								else effector "burning"
								; trench wire (trench_wire_01, trench_wire_02): nothing
								else
								("robz_crash_hit" args %wall)
							}
							else effector "wall"
							("robz_crash_hit" args %brick)
							else effector "lock"
							("robz_crash_hit" args %soft)
							else effector "staged disable_area"
							; barbed or mesh wire: nothing
							else effector "staged"
							("robz_crash_hit" args %soft)
							else
							("robz_crash_hit" args %wall)
						}
						else effector "shed"
						; sign, poster, cart wheel: nothing
						else effector "flag"
						; clothes line, flag: nothing
						else effector "tree"
						; crushed tree trunk or branch: nothing
						else effector "wood slow_on_crush"
						("robz_crash_hit" args %brick)
					}
					; pillbox, trench concrete. Keep slow_on_crush here: broken pieces of houses are concrete too, without that word
					else effector "concrete slow_on_crush"
					("robz_crash_hit" args %wall)
				}
			}
		}
	}
)

; ------------------------------------------------------------------------------------------------------------
; 2026-12-04 speed23 (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): the speed figures in these tables are game km/h = real x 2/3 (see the note at the top).
; VEHICLE TABLES: one per struck class. 999 = never. Columns as robz_crash_hit:
;   crush wreck dis all light chance front crew die stall push
; 2026-12-22 owner: "Things should cause crash damage as they realistically would": rows brick and soft added to every table; row wall of cars and trucks:
;   20 km/h touched wheel or engine at 0.3, 30 any touched part (a hull touch puts the car out of action).
;   Was: 999 26.67 999 13.33 999 1 999 26.67 0.15 999 999 (open car), the same with 0.05 (closed car, truck).
; Gun rows: g0 nothing; g1 as the car row, g2 as the truck row, g3 as the light tank row, g4 and fixed as the
; wall row (2026-12-04 owner: "145.1 all 4"), with closing speeds only (a gun does not drive into anything);
; a tank over a truck or a g2 or heavier gun: touched track at 0.15 from 20.
; ------------------------------------------------------------------------------------------------------------

; struck: motorcycle (moto.inc). Bike against bike breaks nothing. Rider thrown above 40, dies at 0.15.
(define "robz_crash_moto"
	("robz_crash_chain"
		rail(    6.67   999    999    13.33  999    1      999    26.67  0.15   999    999)
		armored( 6.67   999    999    13.33  999    1      999    26.67  0.15   999    999)
		heavy(   3.33   999    999    13.33  999    1      999    26.67  0.15   999    999)
		medium(  3.33   999    999    13.33  999    1      999    26.67  0.15   999    999)
		light(   3.33   999    999    13.33  999    1      999    26.67  0.15   999    999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		g2(      999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		g3(      999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		g4(      999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		fixed(   999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		truck(   999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		car(     999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		moto(    999    999    999    999    999    1      999    26.67  0.15   999    999)
		other(   999    999    999    26.67  999    1      999    26.67  0.15   999    999)
		wall(    999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		brick(   999    999    999    13.33  999    1      999    26.67  0.15   999    999)
		soft(    999    999    999    13.33  999    1      999    26.67  0.15   999    999)
	)
)

; struck: open car below 1500 kg (jeep, kubelwagen, schwimmwagen): crew thrown above 40, dies at 0.15.
(define "robz_crash_car_open"
	("robz_crash_chain"
		rail(    6.67   26.67  999    13.33  999    1      999    26.67  0.15   999    999)
		armored( 999    26.67  999    13.33  999    1      6.67   26.67  0.15   999    999)
		heavy(   3.33   26.67  999    13.33  999    1      999    26.67  0.15   999    999)
		medium(  3.33   26.67  999    13.33  999    1      999    26.67  0.15   999    999)
		light(   3.33   26.67  999    13.33  999    1      999    26.67  0.15   999    999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    26.67  999    13.33  999    1      6.67   26.67  0.15   999    999)
		g2(      999    26.67  999    13.33  999    1      6.67   26.67  0.15   999    999)
		g3(      999    26.67  999    13.33  999    1      999    26.67  0.15   999    999)
		g4(      999    26.67  999    13.33  999    1      999    26.67  0.15   999    999)
		fixed(   999    26.67  999    13.33  999    1      999    26.67  0.15   999    999)
		truck(   999    26.67  999    13.33  999    1      6.67   26.67  0.15   999    999)
		car(     999    26.67  999    13.33  999    1      6.67   26.67  0.15   999    999)
		moto(    999    999    999    999    26.67  1      999    999    0      999    999)
		other(   999    999    999    999    26.67  1      999    999    0      999    999)
		wall(    999    26.67  999    20     999    1      13.33  26.67  0.15   999    999)
		brick(   999    46.67  999    33.33  999    1      16.67  40     0.15   999    999)
		soft(    999    999    999    40     999    1      23.33  999    0      999    999)
	)
)

; struck: closed car 1500 to 2500 kg: as the open car, crew dies at 0.05.
(define "robz_crash_car_closed"
	("robz_crash_chain"
		rail(    6.67   26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		armored( 999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		heavy(   3.33   26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		medium(  3.33   26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		light(   3.33   26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		g2(      999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		g3(      999    26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		g4(      999    26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		fixed(   999    26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		truck(   999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		car(     999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		moto(    999    999    999    999    26.67  1      999    999    0      999    999)
		other(   999    999    999    999    26.67  1      999    999    0      999    999)
		wall(    999    26.67  999    20     999    1      13.33  26.67  0.05   999    999)
		brick(   999    46.67  999    33.33  999    1      16.67  40     0.05   999    999)
		soft(    999    999    999    40     999    1      23.33  999    0      999    999)
	)
)

; struck: truck from 2500 kg. A light tank disables it (wheels and touched part), heavier tanks crush it.
(define "robz_crash_truck"
	("robz_crash_chain"
		rail(    6.67   26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		armored( 999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		heavy(   3.33   26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		medium(  3.33   26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		light(   999    26.67  3.33   13.33  999    1      999    26.67  0.05   999    999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    999    999    999    26.67  1      999    999    0      999    999)
		g2(      999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		g3(      999    26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		g4(      999    26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		fixed(   999    26.67  999    13.33  999    1      999    26.67  0.05   999    999)
		truck(   999    26.67  999    13.33  999    1      6.67   26.67  0.05   999    999)
		car(     999    999    999    999    26.67  1      999    999    0      999    999)
		moto(    999    999    999    999    999    1      999    999    0      999    999)
		other(   999    999    999    999    999    1      999    999    0      999    999)
		wall(    999    26.67  999    20     999    1      13.33  26.67  0.05   999    999)
		brick(   999    999    999    40     999    1      30     999    0      999    999)
		soft(    999    999    999    999    999    1      999    999    0      999    999)
	)
)

; struck: car block (car.inc): truck, closed car or open car by own mass.
; 2026-12-17 (owner: "Fix all of these", data findings review): a def may name its table with a tag, read before the mass: robz_crash_as_truck,
;   robz_crash_as_closed or robz_crash_as_open. For the few defs whose real weight (2026-12-16, N-820) puts them in the
;   table of another body: GAZ-AAA AA truck 2480 kg (truck), Kfz 15 2700 kg (open car, as at 630 kg before), Dodge
;   WC-55 3200 kg (closed car, as at 2300 kg before). Was: mass only.
(define "robz_crash_car"
	{if min_mass 20000
		{con "ROBZ-ALERT robz_crash_car_heavy_self: a car block vehicle weighs over 20 t, truck table used, robz_crash.inc robz_crash_car"}
	}
	{if tagged "robz_crash_as_truck"
		("robz_crash_truck")
		else tagged "robz_crash_as_closed"
		("robz_crash_car_closed")
		else tagged "robz_crash_as_open"
		("robz_crash_car_open")
		else min_mass 2500
		("robz_crash_truck")
		else min_mass 1500
		("robz_crash_car_closed")
		else
		("robz_crash_car_open")
	}
)

; struck: armoured car or halftrack (tank.inc block armored_car). Never crushed by a tank: a heavy or medium
;   tank breaks the wheels and touched part from 5 and pushes it aside; a light tank breaks parts from 20.
(define "robz_crash_armored"
	("robz_crash_chain"
		rail(    6.67   999    999    26.67  13.33  1      999    999    0      999    999)
		armored( 999    999    999    13.33  999    1      6.67   999    0      999    999)
		heavy(   999    999    3.33   999    999    1      999    999    0      999    3.33)
		medium(  999    999    3.33   999    999    1      999    999    0      999    3.33)
		light(   999    999    999    13.33  999    1      999    999    0      999    3.33)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    999    999    999    999    1      999    999    0      999    999)
		g2(      999    999    999    999    26.67  1      999    999    0      999    999)
		g3(      999    999    999    13.33  999    1      999    999    0      999    999)
		g4(      999    999    999    999    26.67  1      999    999    0      999    999)
		fixed(   999    999    999    999    26.67  1      999    999    0      999    999)
		truck(   999    999    999    999    26.67  1      999    999    0      999    999)
		car(     999    999    999    999    999    1      999    999    0      999    999)
		moto(    999    999    999    999    999    1      999    999    0      999    999)
		other(   999    999    999    999    999    1      999    999    0      999    999)
		wall(    999    999    999    999    26.67  1      999    999    0      999    999)
		brick(   999    999    999    999    999    1      999    999    0      999    999)
		soft(    999    999    999    999    999    1      999    999    0      999    999)
	)
)

; struck: light tank. Any tank from 20: touched track; above 40 both stall; a heavy tank: any touched part.
(define "robz_crash_light"
	("robz_crash_chain"
		rail(    999    999    999    26.67  13.33  1      999    999    0      999    999)
		armored( 999    999    999    999    26.67  1      999    999    0      999    999)
		heavy(   999    999    999    13.33  999    1      999    999    0      26.67  999)
		medium(  999    999    999    999    13.33  1      999    999    0      26.67  999)
		light(   999    999    999    999    13.33  1      999    999    0      26.67  999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    999    999    999    999    1      999    999    0      999    999)
		g2(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		g3(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		g4(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		fixed(   999    999    999    999    13.33  0.15   999    999    0      999    999)
		truck(   999    999    999    999    13.33  0.15   999    999    0      999    999)
		car(     999    999    999    999    999    1      999    999    0      999    999)
		moto(    999    999    999    999    999    1      999    999    0      999    999)
		other(   999    999    999    999    999    1      999    999    0      999    999)
		wall(    999    999    999    999    26.67  1      999    999    0      999    999)
		brick(   999    999    999    999    999    1      999    999    0      999    999)
		soft(    999    999    999    999    999    1      999    999    0      999    999)
	)
)

; struck: medium tank.
(define "robz_crash_medium"
	("robz_crash_chain"
		rail(    999    999    999    26.67  13.33  1      999    999    0      999    999)
		armored( 999    999    999    999    999    1      999    999    0      999    999)
		heavy(   999    999    999    999    13.33  1      999    999    0      26.67  999)
		medium(  999    999    999    999    13.33  1      999    999    0      26.67  999)
		light(   999    999    999    999    13.33  1      999    999    0      26.67  999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    999    999    999    999    1      999    999    0      999    999)
		g2(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		g3(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		g4(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		fixed(   999    999    999    999    13.33  0.15   999    999    0      999    999)
		truck(   999    999    999    999    13.33  0.15   999    999    0      999    999)
		car(     999    999    999    999    999    1      999    999    0      999    999)
		moto(    999    999    999    999    999    1      999    999    0      999    999)
		other(   999    999    999    999    999    1      999    999    0      999    999)
		wall(    999    999    999    999    26.67  1      999    999    0      999    999)
		brick(   999    999    999    999    999    1      999    999    0      999    999)
		soft(    999    999    999    999    999    1      999    999    0      999    999)
	)
)

; struck: heavy tank.
(define "robz_crash_heavy"
	("robz_crash_chain"
		rail(    999    999    999    26.67  13.33  1      999    999    0      999    999)
		armored( 999    999    999    999    999    1      999    999    0      999    999)
		heavy(   999    999    999    999    13.33  1      999    999    0      26.67  999)
		medium(  999    999    999    999    13.33  1      999    999    0      26.67  999)
		light(   999    999    999    999    13.33  1      999    999    0      26.67  999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    999    999    999    999    1      999    999    0      999    999)
		g2(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		g3(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		g4(      999    999    999    999    13.33  0.15   999    999    0      999    999)
		fixed(   999    999    999    999    13.33  0.15   999    999    0      999    999)
		truck(   999    999    999    999    13.33  0.15   999    999    0      999    999)
		car(     999    999    999    999    999    1      999    999    0      999    999)
		moto(    999    999    999    999    999    1      999    999    0      999    999)
		other(   999    999    999    999    999    1      999    999    0      999    999)
		wall(    999    999    999    999    26.67  1      999    999    0      999    999)
		brick(   999    999    999    999    999    1      999    999    0      999    999)
		soft(    999    999    999    999    999    1      999    999    0      999    999)
	)
)

; struck: railway car (railway.inc cistern): nothing breaks on a train in a crash.
(define "robz_crash_train"
	("robz_crash_chain"
		rail(    999    999    999    999    999    1      999    999    0      999    999)
		armored( 999    999    999    999    999    1      999    999    0      999    999)
		heavy(   999    999    999    999    999    1      999    999    0      999    999)
		medium(  999    999    999    999    999    1      999    999    0      999    999)
		light(   999    999    999    999    999    1      999    999    0      999    999)
		g0(      999    999    999    999    999    1      999    999    0      999    999)
		g1(      999    999    999    999    999    1      999    999    0      999    999)
		g2(      999    999    999    999    999    1      999    999    0      999    999)
		g3(      999    999    999    999    999    1      999    999    0      999    999)
		g4(      999    999    999    999    999    1      999    999    0      999    999)
		fixed(   999    999    999    999    999    1      999    999    0      999    999)
		truck(   999    999    999    999    999    1      999    999    0      999    999)
		car(     999    999    999    999    999    1      999    999    0      999    999)
		moto(    999    999    999    999    999    1      999    999    0      999    999)
		other(   999    999    999    999    999    1      999    999    0      999    999)
		wall(    999    999    999    999    999    1      999    999    0      999    999)
		brick(   999    999    999    999    999    1      999    999    0      999    999)
		soft(    999    999    999    999    999    1      999    999    0      999    999)
	)
)


; ------------------------------------------------------------------------------------------------------------
; GUNS (2026-12-04 owner: "All cannons and towed guns should all get their own realistic crash rules")
; ------------------------------------------------------------------------------------------------------------

; robz_gun_spawn: run by each gun class block of cannon.inc on spawn. Marks the gun as classed (read by the
;   robz_gun_unclassed alert), flags a second class word, and gives the gun the 10 s crash grace when no
;   vehicle.inc spawn gave it (the spawn overloads of cannon.inc blocks mortar, cannon flak, small cannon).
;   Arg c = the class word without "robz_gun_" (g0 to g4, fixed). The tag robz_gun_is_<c> stays on the gun: a saved game
;   runs the spawn event of every unit again, and a hidden gun still has robz_gun_class_now then, because its 1 s timer
;   has not run. That is not a second class word. A save made before 2026-12-24 gives the alarm once more.
;   2026-12-24 save test of 12 missions: was without arg c, 17 false alarms after loading one save.
(define "robz_gun_spawn"
	{if not tagged "robz_gun_is_%c"
		{if tagged "robz_gun_class_now"
			{con "ROBZ-ALERT robz_gun_two_classes: a gun def carries two robz_gun class words, both rules run, fix the def, robz_crash.inc robz_gun_spawn"}
		}
		{tags add "robz_gun_is_%c"}
	}
	{tags add "robz_gun_class_now"}
	{delay 1 {tags remove "robz_gun_class_now"}}
	{tags add "robz_gun_classed"}
	{if not tagged "robz_crash_grace"
		{tags add "robz_crash_grace"}
		{delay 10 {tags remove "robz_crash_grace"}}
	}
)

; robz_gun_unclassed_check: run by cannon.inc blocks cannon and cannon_small on contact. A gun with no class
;   word gets no gun crash rule at all: said once per gun. Ammunition boxes carry the cannon prop and are
;   skipped (tag robz_ammo_box, cannon.inc block ammo_box on spawn).
(define "robz_gun_unclassed_check"
	{if not tagged "robz_gun_classed"
		{if not tagged "robz_ammo_box"
			{if not tagged "robz_gun_unclassed_said"
				{tags add "robz_gun_unclassed_said"}
				{con "ROBZ-ALERT robz_gun_unclassed: a gun with the cannon prop has no robz_gun class word, no gun crash rule runs, add one to its def, robz_crash.inc robz_gun_unclassed_check"}
			}
		}
	}
)

; robz_crash_gun_hit: one row of a gun table, run on the struck gun. First damage step that matches wins.
;   args 0 wreck - striker above this km/h toward the gun: the gun is wrecked, crew thrown unharmed
;        1 dis   - striker above this km/h toward the gun: crew thrown unharmed, wheels and touched part break
;        2 all   - closing above this km/h: any touched part breaks
;        3 wheel - closing above this km/h: a touched wheel breaks
;   999 = never. e.g. ("robz_crash_gun_hit" args 5 999 999 999)
(define "robz_crash_gun_hit"
	{if volume "ram"	; 2026-12-10 owner: "Make sure the collision script is equipped to handle this." guns have no live ram (colliders.set: no canPush), said only (crashram)
		{con "ROBZ-ALERT robz_crash_gun_ram: a gun made a contact with its own ram box, the gun tables have no ram rule, robz_crash.inc robz_crash_gun_hit"}
	}
	{if effector_velocity %0
		("robz_crash_wreck" args 0)
		else effector_velocity %1
		{crew_throw_off up 1.5 0.5 dir 2 1 forward 2 1 turn 0 30}
		{component break}
		{components "wheel" break}
		else min_speed %2
		{component break}
		else min_speed %3
		{if component "wheel"
			{component break}
		}
	}
)

; robz_crash_gun_pick: picks the gun row by the striker class, first match wins.
;   rows: rail heavy medium light armored truck car, four figures each as robz_crash_gun_hit.
;   Bikes, guns, ammunition boxes and planes do nothing to a gun.
(define "robz_crash_gun_pick"
	{if effector "railway"
		("robz_crash_gun_hit" args %rail)
		else effector "armored_car"
		("robz_crash_gun_hit" args %armored)
		else effector "heavy tank"
		("robz_crash_gun_hit" args %heavy)
		else effector "medium tank"
		("robz_crash_gun_hit" args %medium)
		else effector "light tank"
		("robz_crash_gun_hit" args %light)
		else effector "tank"
		{con "ROBZ-ALERT robz_crash_tank_unclassed: striker has tank but no light, medium or heavy, treated as light tank, robz_crash.inc robz_crash_gun_pick"}
		("robz_crash_gun_hit" args %light)
		else effector "cannon"
		; a gun or an ammunition box: nothing
		else effector "truck"
		("robz_crash_gun_hit" args %truck)
		else effector "car"
		("robz_crash_gun_hit" args %car)
		else effector "moto"
		; a bike: nothing
		else effector "airborne"
		; a plane: as before
		else effector "vehicle"
		{if not effector "marine"
			{con "ROBZ-ALERT robz_crash_vehicle_unclassed: striker is a vehicle of no crash class, nothing done to the gun, robz_crash.inc robz_crash_gun_pick"}
		}
	}
)

; robz_crash_gun_chain: guards, then the pick. A linked (limbered) gun takes nothing below 20 closing.
(define "robz_crash_gun_chain"
	{if not impregnable
		{if not tagged "robz_crash_grace"
			{if not tagged "destroyed"
				{if linked
					{if min_speed 13.33	; 2026-12-04 speed23 (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): real 20 km/h x 2/3; was min_speed 20
						("robz_crash_gun_pick" rail(%rail) armored(%armored) heavy(%heavy) medium(%medium) light(%light) truck(%truck) car(%car))
					}
					else
					("robz_crash_gun_pick" rail(%rail) armored(%armored) heavy(%heavy) medium(%medium) light(%light) truck(%truck) car(%car))
				}
			}
		}
	}
)

; ------------------------------------------------------------------------------------------------------------
; GUN TABLES: one per gun class. 999 = never. Columns as robz_crash_gun_hit: wreck dis all wheel
;   heavy tank wrecks g0 to g3, disables g4; medium wrecks g0 to g2, disables g3, blocked by g4; light wrecks
;   g0 and g1, disables g2, blocked by g3 and g4. Blocked: nothing below 20 closing, from 20 a touched part.
;   Armoured car, halftrack, truck: g0 crushed from 5, g1 wheel above 20 and any part above 40, g2 wheel
;   above 40. Car: g0 any part above 20, g1 wheel above 40. Train: wrecks every gun from 5.
; ------------------------------------------------------------------------------------------------------------

; struck: gun under 150 kg (tripods, mortars to 81 mm)
(define "robz_crash_gun_g0"
	("robz_crash_gun_chain"
		rail(    3.33   999    999    999)
		heavy(   3.33   999    999    999)
		medium(  3.33   999    999    999)
		light(   3.33   999    999    999)
		armored( 3.33   999    999    999)
		truck(   3.33   999    999    999)
		car(     999    999    13.33  999)
	)
)

; struck: gun 150 to 600 kg
(define "robz_crash_gun_g1"
	("robz_crash_gun_chain"
		rail(    3.33   999    999    999)
		heavy(   3.33   999    999    999)
		medium(  3.33   999    999    999)
		light(   3.33   999    999    999)
		armored( 999    999    26.67  13.33)
		truck(   999    999    26.67  13.33)
		car(     999    999    999    26.67)
	)
)

; struck: gun 0.6 to 2 t
(define "robz_crash_gun_g2"
	("robz_crash_gun_chain"
		rail(    3.33   999    999    999)
		heavy(   3.33   999    999    999)
		medium(  3.33   999    999    999)
		light(   999    3.33   999    999)
		armored( 999    999    999    26.67)
		truck(   999    999    999    26.67)
		car(     999    999    999    999)
	)
)

; struck: gun 2 to 8 t
(define "robz_crash_gun_g3"
	("robz_crash_gun_chain"
		rail(    3.33   999    999    999)
		heavy(   3.33   999    999    999)
		medium(  999    3.33   999    999)
		light(   999    999    13.33  999)
		armored( 999    999    999    999)
		truck(   999    999    999    999)
		car(     999    999    999    999)
	)
)

; struck: gun over 8 t
(define "robz_crash_gun_g4"
	("robz_crash_gun_chain"
		rail(    3.33   999    999    999)
		heavy(   999    3.33   999    999)
		medium(  999    999    13.33  999)
		light(   999    999    13.33  999)
		armored( 999    999    999    999)
		truck(   999    999    999    999)
		car(     999    999    999    999)
	)
)

; struck: emplaced gun or fixed stand: as g4 [E]
(define "robz_crash_gun_fixed"
	("robz_crash_gun_chain"
		rail(    3.33   999    999    999)
		heavy(   999    3.33   999    999)
		medium(  999    999    13.33  999)
		light(   999    999    13.33  999)
		armored( 999    999    999    999)
		truck(   999    999    999    999)
		car(     999    999    999    999)
	)
)
