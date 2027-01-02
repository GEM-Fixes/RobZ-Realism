; safety_open_inside.inc: open-topped vehicles of RobZ Realism - the block {"opened"} and the inside-burst rule.
; Included at the end of tank.inc (outside every block), so it can use the defines of tank.inc and its safeties:
;   crew_shock (tank/general_scripts_defines.inc), robz_open_burst / robz_open_wound / robz_open_roll_body /
;   robz_open_pick_body (tank/safeties/safety_open.inc), robz_fire_tags / robz_fire_fill_class /
;   robz_fire_ammo_roll (tank/safeties/safety_fire.inc).
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst)
; Contract with the model jobs: E:\arsenal-tmp\wave23\opentop2\contract.md (prop "opened", volume tags op_in, op_bay).
; Plan: robz-safety-redesign-plan.md A9.2 (burst inside: 80 % one killed and one seriously wounded, the rest
;   stunned), robz-blast-redesign-spec.md 4.3. Not run in the game. Every chance below is unsupported [I].
;
; What the player sees
;   A grenade, mortar bomb or shell that bursts INSIDE the open fighting compartment stuns the whole crew for 3 s,
;   and 8 times in 10 kills one man and badly hurts another. It can also set off the ammunition, by the load
;   aboard (the rack-zone table of safety_fire.inc, every zone reached, as a compartment fire). A fire bottle that
;   breaks inside starts a compartment fire half the time. The same burst beside the hull gets only the open-top
;   roll E4 of safety_open.inc.
;
; Which vehicles: every def with the prop "opened", whatever its class block:
;   tank classes and btr with prop "tank"   op_top already from {"opened tank"} (tank.inc); the class blast_hit
;                                           runs robz_open_burst (E4), this block adds the inside rule
;   armoured car without "tank" (np_sdkfz8) the armored_car class block runs robz_open_burst; its roll handlers
;                                           (robz_open_roll, robz_open_pick) are given here
;   car.inc defs (car/universal, wanze)     no class block: this block runs robz_open_burst itself
;
; How an inside burst is told (the engine in_hole state is not visible to the scripts)
;   source                     mark                                               how sure
;   timed grenade, satchel     grenade.inc {on "in_hole"}: an armed grenade lying   [V engine: in_hole is sent to
;   contact grenade, molotov   fully in a hole volume calls robz_open_inside_mark   the grenade with the vehicle as
;                              on the vehicle (with_effector), tag op_in, 6 s       instigator] [T in game]
;                              after the last in_hole
;   mortar bomb, shell,        bullet_hit whose FIRST struck volume of the vehicle   [I]: a falling round meets the
;   rifle grenade              is op_in (any face) or op_bay (top face only):       open bay first; a round that
;                              tag op_in_s for 0.3 s                                bursts after piercing a side
;                                                                                   plate is not caught (pierce path)
;   Then the next blast_hit (energy over 0.3) while op_in or op_in_s is set runs the inside table once and clears
;   the mark. A burst outside while a live grenade lies in the bay would be taken as inside [I, small window].
;   Gap-only models (no hole volume) give no grenade mark: the model jobs add the holes (contract 3, 4).
;
; Tags (entity tags only, no flag name):
;   op_in, op_in_since, op_in_jam   grenade mark, its first-mark time, the pause after a stuck mark
;   op_in_s                         shell / mortar bomb mark (0.3 s)
;   oi_lock                         one inside roll per burst (0.1 s); safety_open robz_open_roll_body skips the
;                                   outside E4 outcome while it is set
;   oi_k, oi_s                      scratch of the seat pick
;
; Alerts (named, plain text on the console):
;   robz_open_inside_no_host   grenade.inc in_hole: an armed grenade lies in the hole of a tank or armoured car
;                              without the prop "opened", so no inside rule runs (a def the open-top marking missed)
;   robz_open_inside_tag_stuck robz_open_inside_mark: the grenade mark is still set 15 s after it was first set (no
;                              live grenade waits that long: a grenade that never bursts lies in the bay); mark
;                              cleared and new marks ignored for 30 s
;   robz_open_inside_no_seat   robz_open_inside_ks: an inside roll on a crewed vehicle found none of the seats
;                              gunner, charger, commander, driver, gunner2, gunner1, gunner3 taken (other seat names): no wound
;   robz_open_inside_dead      robz_open_inside_burst: the inside mark was set on a knocked-out vehicle at a
;                              burst; no roll, mark cleared
; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses" (otfloor)
;   robz_open_floor_hull_tag   opened pierce: a pierced op_in volume also carries body, turret or engine (contract 2
;                              forbids it); its hull rows were skipped
;   robz_open_floor_bullet_burst opened bullet_hit: a round with the bullet tag and the tag grenade or mortar struck an
;                              op_in volume; bullets give no inside mark, so its burst counts as outside
;   Pierce on op_in volumes: {on pierce overload} below runs nothing for them (no thickness needed on the boxes).
;   The shell mark skips solid shot (ap apcr apcbc apc apds apbc) as well as bullets: robz_oi_mark.

; ---- mesh-screened turrets (Sd.Kfz. 222, 223, 234/1, np 234/1, np 250/9), added by otmesh ----
; 2026-12-04 owner: "no but blast hits and fire to it should approximate the effect internally from the impact there"
;   (asked: should the mesh-screened turrets let grenades fall in). No hole: a grenade still rests on the mesh. A
;   burst ON the mesh, or a fire bottle breaking on it, gets the same outcome as a burst or a fire bottle inside an
;   open bay (the table above; plan A9.6 gives no figures for mesh tops, so the inside numbers are used [E]).
; What each of the five models and defs has
;   mesh_cap      new thin box (2 cm) lying on the turret top, 2 cm inside its edge, bone turret; def: able contact
;                 and blast only (no bullet, no armour), tag op_mesh_cap. Grenades rest on it.
;   turret        tag op_mesh_top (222, 223, 234/1: the mesh is the top slot of turret.vol) or op_mesh_front
;                 (np 234/1, np 250/9: the mesh is the front slot of their turret.vol)
; How a burst on the mesh is told
;   source                         test                                               how sure
;   hand grenade, bundle, satchel, blast_hit whose volume is op_mesh_cap: the first   [V engine: the first blast_hit
;   contact grenade, any burst     blast_hit of an entity comes from its volume       of an entity is its earliest
;   lying on or just above the     nearest to the burst (robz_open_mesh_burst)        target, by distance,
;   mesh                                                                              edamageblastwave.cpp] [T]
;   shell, mortar bomb, rifle      bullet_hit, first struck volume op_mesh_top on      [V hit_side is the struck
;   grenade striking the mesh      its top face or op_mesh_front on its front face    face in bullet_hit] [T]
;   fire bottle                    {on contact} of the vehicle: the bottle touches     [V engine: a contact goes
;                                  op_mesh_cap, runs robz_open_inside_fire            to both sides] [T]
;   Both bursts set op_in_s (0.3 s); robz_open_inside_burst then runs the inside table once.
;   A burst beside the hull or on a turret wall is nearest to the hull or the turret volume: outside, E4 only.
;   Limits [I]: a grenade on the 2 cm edge outside mesh_cap, or on the narrow front of the np turret tops, is
;   nearest to the turret: outside. np 250/9: three rear facets of its turret.vol are front slot too (0.1 mm
;   there already, a shell through them bursts inside anyway).
; Tags: om_f (fire bottle lock, 2 s), om_wk (weak alert pause, 10 s), om_cb (cap bullet alert pause, 30 s)
; Alerts
;   robz_open_mesh_no_op_top    robz_open_mesh_burst: a burst on mesh_cap of a vehicle without the open-top state
;                               op_top (the spawn mark is gone): inside rule still run
;   robz_open_mesh_weak         robz_open_mesh_burst: a burst on mesh_cap with blast energy 0.3 or less (first
;                               wave): no inside roll; a small shell, or a grenade whose charge is too small
;   robz_open_mesh_cap_bullet   {"opened"} bullet_hit: a round struck mesh_cap, so its def line (able contact and
;                               blast only) is missing: shells on the mesh skip the turret top test

; ---- the seat pick: one killed, then one badly hurt, the first two taken seats in a random order ----
(define "robz_oi_one"
	{if not tagged "oi_s"
		{if crew_in_place "%p"
			{if not tagged "oi_k"
				{tags add "oi_k ow_k"}
				("robz_open_wound" place(%p))
				{tags remove "ow_k"}
				else
				{tags add "oi_s ow_s"}
				("robz_open_wound" place(%p))
				{tags remove "ow_s"}
			}
		}
	}
)
(define "robz_oi_rot"
	("robz_oi_one" p(%a))
	("robz_oi_one" p(%b))
	("robz_oi_one" p(%c))
	("robz_oi_one" p(%d))
	("robz_oi_one" p(%e))
)

; robz_oi_pick: one killed and one badly hurt (A9.2). 2027-01-01 owner (close attacks): moved here unchanged from {on "robz_open_inside_ks"}, so that a
;   grenade dropped into the open hatch of a closed tank uses it too (robz_late.inc of the as64 folder)
(define "robz_oi_pick"
	{tags remove "oi_k oi_s"}
	; 2026-12-31: gunner1 and gunner3 (robz_crew_more, safety_spall.inc): 1 in 4 to come first, else after the other five. Was: never picked
	{if rand 0.25 ("robz_oi_one" p(gunner1))}
	{if rand 0.25 ("robz_oi_one" p(gunner3))}
	{if rand 0.2 ("robz_oi_rot" a(gunner) b(charger) c(commander) d(driver) e(gunner2))
		else rand 0.25 ("robz_oi_rot" a(charger) b(commander) c(driver) d(gunner2) e(gunner))
		else rand 0.3333 ("robz_oi_rot" a(commander) b(driver) c(gunner2) d(gunner) e(charger))
		else rand 0.5 ("robz_oi_rot" a(driver) b(gunner2) c(gunner) d(charger) e(commander))
		else ("robz_oi_rot" a(gunner2) b(gunner) c(charger) d(commander) e(driver))
	}
	("robz_oi_one" p(gunner1))
	("robz_oi_one" p(gunner3))
	{if not tagged "oi_k"
		{if operatable
			{con "ROBZ-ALERT robz_open_inside_no_seat: an inside roll on a crewed vehicle found no taken seat among gunner charger commander driver gunner2 gunner1 gunner3, no wound, in safety_open_inside.inc robz_open_inside_ks"}
		}
	}
	{tags remove "oi_k oi_s"}
)

; ---- the inside burst, in {on blast_hit} of the block below ----
(define "robz_open_inside_burst"
	{if tagged "op_in" {tags add "oi_go"}
		else tagged "op_in_s" {tags add "oi_go"}
	}
	{if tagged "oi_go"
		{tags remove "oi_go"}
		{if tagged "destroyed"
			{con "ROBZ-ALERT robz_open_inside_dead: an inside mark was set on a knocked-out vehicle at a burst, no roll, mark cleared, in safety_open_inside.inc robz_open_inside_burst"}
			{tags remove "op_in op_in_since op_in_s"}
			else min_energy 0.3
			{if not tagged "oi_lock"
				{tags add "oi_lock"}
				{delay 0.1 {tags remove "oi_lock"}}
				{tags remove "op_in op_in_since op_in_s"}
				{damage_report "crew" "<c(FF1F00)>Burst inside the fighting compartment<c(FFFFFF)>"}
				("crew_shock" crew_shock_time(3))
				{if rand 0.8 {call "robz_open_inside_ks"}}
				; ammunition: every zone of the open compartment is reached, by the load aboard (no stowage factor)
				{if not tagged "fr_ammo"
					("robz_fire_tags")
					("robz_fire_fill_class")
					{if tagged "fb_any"	; 2026-12-04 owner: "Handle propellants as well" (job cookoff build 1, with "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): propellant aboard (fb_any), was explosive_amount 0
						("robz_fire_ammo_roll")
						{tags remove "fb_a fb_b fb_c fb_d fb_e fb_any"}
					}
				}
			}
		}
	}
)

; ---- the shell / mortar bomb mark of {on bullet_hit} in the block below: the first struck volume is inside the bay ----
; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses"
;   (otfloor): moved here unchanged from {on bullet_hit}, so the round test there can call it from more than one row
(define "robz_oi_mark"
	{if volume "op_in"
		{tags add "op_in_s"}
		{delay 0.3 {tags remove "op_in_s"}}
		else volume "op_bay"
		{if hit_side top
			{tags add "op_in_s"}
			{delay 0.3 {tags remove "op_in_s"}}
		}
		; 2026-12-04 owner: "no but blast hits and fire to it should approximate the effect internally from the impact there" (otmesh): the mesh face of a mesh-screened turret, struck first
		else volume "op_mesh_top"
		{if hit_side top
			{tags add "op_in_s"}
			{delay 0.3 {tags remove "op_in_s"}}
		}
		else volume "op_mesh_front"
		{if hit_side front
			{tags add "op_in_s"}
			{delay 0.3 {tags remove "op_in_s"}}
		}
	}
)

; ---- burst on the wire mesh of a mesh-screened turret: taken as a burst inside, in {on blast_hit} before
;      robz_open_inside_burst (otmesh) ----
; 2026-12-04 owner: "no but blast hits and fire to it should approximate the effect internally from the impact there"
(define "robz_open_mesh_burst"
	{if volume "op_mesh_cap"
		{if not tagged "destroyed"
			{if not tagged "op_top"
				{con "ROBZ-ALERT robz_open_mesh_no_op_top: a burst on the turret mesh of a vehicle without the open-top tag op_top, inside rule still run, in safety_open_inside.inc robz_open_mesh_burst"}
			}
			{if min_energy 0.3
				{tags add "op_in_s"}
				{delay 0.3 {tags remove "op_in_s"}}
				else
				{if not tagged "oi_lock"
					{if not tagged "om_wk"
						{tags add "om_wk"}
						{delay 10 {tags remove "om_wk"}}
						{con "ROBZ-ALERT robz_open_mesh_weak: a burst on the turret mesh had blast energy 0.3 or less, no inside roll, in safety_open_inside.inc robz_open_mesh_burst"}
					}
				}
			}
		}
	}
)

{"opened"
	; op_top (state E4 of safety_open.inc) for every open def; the "tank" ones also get it from {"opened tank"}
	{on spawn
		{tags add "op_top"}
	}

	; the roll handlers of safety_open.inc for the defs outside the "tank" block (overload: one copy runs, the same body)
	{on "robz_open_roll" overload ("robz_open_roll_body")}
	{on "robz_open_pick" overload ("robz_open_pick_body")}

	; grenade mark, called from grenade.inc {on "in_hole"} with this vehicle as target and the grenade as effector;
	;   smoke and training grenades (props of the grenade) give no mark
	{on "robz_open_inside_mark"
		{if effector "smoke"
			else effector "training"
			else effector "smoke_shell"
			else effector "smoke_launcher_grenade"
			else effector "dummy_smoke"
			else tagged "op_in_jam"
			else tagged "destroyed"
			else
			{tags add "op_in"}
			{delay 6 {tags remove "op_in op_in_since"}}
			{if not tagged "op_in_since"
				{tags add "op_in_since"}
				{delay 15
					{if tagged "op_in"
						{con "ROBZ-ALERT robz_open_inside_tag_stuck: the inside grenade mark was still set 15 s after it was first set, cleared and paused 30 s, in safety_open_inside.inc robz_open_inside_mark"}
						{tags remove "op_in op_in_since"}
						{tags add "op_in_jam"}
						{delay 30 {tags remove "op_in_jam"}}
					}
				}
			}
		}
	}

	; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses"
	;   (otfloor): a round piercing an op_in volume (floor box ot_floor, ot_floor2, bay_floor, interior boxes inbody,
	;   inventory, inturret, crew, sticky ...) runs no pierce rows: no hull, engine, crew, fire or ammunition roll, no
	;   spall blast (generic.inc), no destroyed beyond repair. The engine carries a passed round on to the next volume
	;   with its energy less what the box took (eBullet.cpp:876-911, HIT_SPENT), so what lies behind the box is hit as
	;   before. Every other pierce runs the whole lower chain unchanged ({inherited}, eInteractionInfo.cpp:91-97,
	;   eInteractionEntityInfo.cpp:136-148). This block is the last one with {on pierce} for the open defs except the
	;   name blocks {"wasp tank"} (new/tank_sounds.inc, body only) and {"np_sdkfz8_flak tank"} (new/tank_sounds_year.inc,
	;   guarded there). Replaces the thickness 27 of otfinal on the floor boxes.
	{on pierce overload
		{if volume "op_in"
			{if volume "body"
				{con "ROBZ-ALERT robz_open_floor_hull_tag: a pierced op_in volume also carries body, turret or engine, its hull pierce rows were skipped, in safety_open_inside.inc opened pierce"}
				else volume "turret"
				{con "ROBZ-ALERT robz_open_floor_hull_tag: a pierced op_in volume also carries body, turret or engine, its hull pierce rows were skipped, in safety_open_inside.inc opened pierce"}
				else volume "engine"
				{con "ROBZ-ALERT robz_open_floor_hull_tag: a pierced op_in volume also carries body, turret or engine, its hull pierce rows were skipped, in safety_open_inside.inc opened pierce"}
			}
			else
			{inherited}
		}
	}

	; shell / mortar bomb mark: the first struck volume is inside the open bay
	{on bullet_hit
		; 2026-12-04 owner: "no but blast hits and fire to it should approximate the effect internally from the impact there" (otmesh): mesh_cap must not take rounds (def: able contact and blast only)
		{if volume "mesh_cap"
			{if not tagged "om_cb"
				{tags add "om_cb"}
				{delay 30 {tags remove "om_cb"}}
				{con "ROBZ-ALERT robz_open_mesh_cap_bullet: a round struck the mesh_cap box, its def line is missing, in safety_open_inside.inc opened bullet_hit"}
			}
		}
		; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses"
		;   (otfloor): the mark is for rounds that burst. Rifle and MG bullets (tag bullet) and solid shot (tags ap apcr
		;   apcbc apc apds apbc) give none: solid shot piercing steel makes the spall blast of generic.inc, which came as a
		;   blast_hit inside the 0.3 s and ran the inside table. Bursting rounds that carry a solid-shot tag are kept by the
		;   rows before it: fg (heavy HE on pattern ap), rocketlauncher (HEAT rifle grenades tagged ap), mortar_flame
		;   (ampulomet), sm (smoke on pattern ap), size_maximum (bullet305). Tags read from the ammo files, mod over base [V].
		;   Was: {if not stuff "bullet" <the volume tests now in robz_oi_mark>}
		{if stuff "bullet"
			{if volume "op_in"
				{if stuff "grenade"
					{con "ROBZ-ALERT robz_open_floor_bullet_burst: a round with the bullet tag and a bursting tag (grenade or mortar) struck an op_in volume and gave no inside mark, in safety_open_inside.inc opened bullet_hit"}
					else stuff "mortar"
					{con "ROBZ-ALERT robz_open_floor_bullet_burst: a round with the bullet tag and a bursting tag (grenade or mortar) struck an op_in volume and gave no inside mark, in safety_open_inside.inc opened bullet_hit"}
				}
			}
			else stuff "fg"
			("robz_oi_mark")
			else stuff "rocketlauncher"
			("robz_oi_mark")
			else stuff "mortar_flame"
			("robz_oi_mark")
			else stuff "sm"
			("robz_oi_mark")
			else stuff "size_maximum"
			("robz_oi_mark")
			else stuff "ap"
			else stuff "apcr"
			else stuff "apcbc"
			else stuff "apc"
			else stuff "apds"
			else stuff "apbc"
			else
			("robz_oi_mark")
		}
	}

	{on blast_hit
		; car.inc defs and others without a class block: the E4 roll of safety_open.inc runs here
		{if tagged "armored_car"
			else "light_tank"
			else "medium_tank"
			else "heavy_tank"
			else ("robz_open_burst")
		}
		; 2026-12-04 owner: "no but blast hits and fire to it should approximate the effect internally from the impact there" (otmesh): a burst on the turret mesh counts as inside
		("robz_open_mesh_burst")
		("robz_open_inside_burst")
	}

	; one killed and one badly hurt (A9.2)
	{on "robz_open_inside_ks"
		("robz_oi_pick")
	}

	; 2026-12-04 owner: "no but blast hits and fire to it should approximate the effect internally from the impact there"
	;   (otmesh): a fire bottle breaking on the wire mesh of a mesh-screened turret: the inside fire rule below
	;   (the burning liquid runs through the mesh). Once per 2 s (om_f); op_in is the mark the rule reads.
	{on contact
		{if volume "op_mesh_cap"
			{if effector "molotov_coctail"
				{if not tagged "om_f"
					{tags add "om_f"}
					{delay 2 {tags remove "om_f"}}
					{tags add "op_in"}
					{call "robz_open_inside_fire"}
				}
			}
		}
	}

	; fire bottle broken inside the bay, called from grenade.inc {"molotov_coctail"} contact_detonate
	{on "robz_open_inside_fire"
		{if tagged "op_in"
			{tags remove "op_in op_in_since"}
			{if tagged "destroyed"
				else tagged "fr_comp"
				else
				{damage_report "crew" "<c(FF1F00)>Fire bottle broke inside the fighting compartment<c(FFFFFF)>"}
				("crew_shock" crew_shock_time(3))
				{if rand 0.5 {call "robz_fire_spread"}}
			}
		}
	}
}
