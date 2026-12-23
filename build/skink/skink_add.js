// build/skink/skink_add.js
// DO NOT RUN AGAIN: the meshes, textures and pictures are those of the v23 pack since 2026-12-23 (N-909); this script copies
// the first pack over them.
// Adds the Skink AA (4 x 20 mm Polsten on the Grizzly / M4A1 hull) to the loose 1.31 tree.
// Source: the two downloaded packs (made for 1.30.10), used as reference: binary files are copied,
// text files are written in the 1.31 form. Owner 2026-12-11: "Integrate the skink from the two downloaded files."
// usage: node skink_add.js <pack part 1 "1_copy_into_robz_mod"> <pack part 2 "1_copy_into_robz_mod"> <mod folder>
'use strict';
const fs = require('fs'), path = require('path');
const [P1, P2, MOD] = process.argv.slice(2);
if (!P1 || !P2 || !MOD) { console.error('usage: node skink_add.js <part1> <part2> <mod>'); process.exit(2); }
const R = path.join(MOD, 'resource');
const crlf = s => s.replace(/\r?\n/g, '\r\n');
const rd = f => fs.readFileSync(f, 'latin1');
const wr = (f, s) => { fs.mkdirSync(path.dirname(f), { recursive: true }); fs.writeFileSync(f, crlf(s), 'latin1'); };
let copied = 0;
function copyDir(src, dst, skip) {
  for (const e of fs.readdirSync(src, { withFileTypes: true })) {
    const s = path.join(src, e.name), d = path.join(dst, e.name);
    if (e.isDirectory()) copyDir(s, d, skip);
    else if (!(skip && skip(e.name))) { fs.mkdirSync(dst, { recursive: true }); fs.copyFileSync(s, d); copied++; }
  }
}

// ---------------------------------------------------------------- 1. files copied as they are
const V = 'entity/-vehicle/tank_medium';
copyDir(path.join(P1, 'resource', V, 'skink'), path.join(R, V, 'skink'), n => n === 'skink.def');
copyDir(path.join(P2, 'resource', V, 'x/skink_x'), path.join(R, V, 'x/skink_x'));
copyDir(path.join(P2, 'resource', V, 'x/skink_xx'), path.join(R, V, 'x/skink_xx'), n => n === 'skink_xx.def');
copyDir(path.join(P1, 'resource/entity/fx'), path.join(R, 'entity/fx'));
copyDir(path.join(P1, 'resource/interface/scene/structure/skink'), path.join(R, 'interface/scene/structure/skink'));
// card pictures: 1.31 card name is skink_hero, picture name skink_hero(eng)_NN
for (const n of ['00', '01', '02', '03']) {
  fs.copyFileSync(path.join(P1, 'resource/interface/scene/unit_icon', `hero_eng_skink(eng)_${n}.tga`), path.join(R, 'interface/scene/unit_icon', `skink_hero(eng)_${n}.tga`));
  fs.copyFileSync(path.join(P1, 'resource/interface/scene/unit_icon_small', `skink_${n}.tga`), path.join(R, 'interface/scene/unit_icon_small', `skink_${n}.tga`));
  copied += 2;
}
wr(path.join(R, 'set/interaction_entity/skink_muzzle.inc'), rd(path.join(P1, 'resource/set/interaction_entity/skink_muzzle.inc')));

// ---------------------------------------------------------------- 2. model: the three hull volumes 1.31 added to the M4A1
const mdlF = path.join(R, V, 'skink/skink.mdl');
let mdl = rd(mdlF);
if (!/\{Volume "ram"/i.test(mdl)) {
  mdl = mdl.replace(/\s*$/, '') + '\n' + [
    '; 2026-12-11 Skink added to 1.31: the three hull volumes the 1.31 M4A1 model carries (same hull, same bones),',
    ';   copied from tank_medium/m4a1/m4a1.mdl: turret ring band, hull MG barrel, ram box.',
    '{Volume "ring"', '\t{Cylinder 17.5 3.6}', '\t{Bone "body"}', '\t{Position 4.56\t0.74\t13.06}', '}',
    '{Volume "mgun1"', '\t{Cylinder 0.45 5.25}', '\t{Bone "mgun1"}', '\t{Matrix34', '\t\t0\t0\t-1', '\t\t0\t1\t0', '\t\t1\t0\t0', '\t\t5.18\t-0.01\t0', '\t}', '}',
    '{Volume "ram"', '\t{Box 126.58 53.34 37.7}', '\t{Bone "body"}', '\t{Position 4.992 0.465 -4.152}', '\t{Density 0}', '}', ''].join('\n');
  wr(mdlF, mdl);
}

// ---------------------------------------------------------------- 3. skink.def in the 1.31 form
const D = '2026-12-11 Skink added (owner: "Integrate the skink from the two downloaded files")';
wr(path.join(R, V, 'skink/skink.def'), `; Skink AA (Canada, 1944): Grizzly (M4A1) hull, cast turret with four 20 mm Polsten guns.
; ${D}.
;   Reference: the Skink pack made for 1.30.10. Hull, chassis, crew, seats = m4a1.def of this mod (same hull bones).
;   Quad gun layout = welberwind.def (gun1-4). Closed cast turret: no props "opened".
(include "/properties/robz/volumes.inc")
{entity
	(include "/properties/tank.ext")
	(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.2817) sy(0.5373) ox(-1))	; selection box of the M4A1 (same hull)
	{props "medium" "turret_rotator" "flak" "turret" "vision_vehicle_high" "muzzle_skink"}

	{extender "enumerator"}

	{Extension "skink.mdl"}

	; ---------------------------------------------------------------- volumes
	{Volume "body"
		{component "body"}
		{tags "body"}
	}
	{Volume "body2"
		{component "body"}
		{tags "body"}
	}
	{Volume "body3"
		{component "body"}
		{tags "body"}
	}
	{Volume "body4"
		{component "body"}
		{tags "body"}
	}
	{volume "ring"	; turret ring band, as on the M4A1
		{component "body"}
		{tags "body"}
		{thickness 15.9}
	}
	{Volume "turret1"
		{tags "turret"}
		{component "turret"}
	}
	{volume "gun1"
		{tags "gun"}
		{component "gun"}
	}
	{volume "gun2"
		{tags "gun"}
		{component "gun"}
	}
	{volume "gun3"
		{tags "gun"}
		{component "gun"}
	}
	{volume "gun4"
		{tags "gun"}
		{component "gun"}
	}

	; ---------------------------------------------------------------- armour
	; breech box 0.3 x 0.25 x 0.25 m, the 20 mm norm (as the Wirbelwind); read by the gun_breech block of new_components
	(define "robz_breech_box" {Box 6 5 5})
	("armor_medium" turret(0 0 0 0) body(0 0 0 0) body2(0 0 0 0))	; class sides 0, so the own plates below are read
	{armor {setting "gun" {thickness 0}}}	; barrel wall rule: area "gun" 0, each barrel carries its own figure
	{volume "gun1" {thickness 10}}	; 20 mm barrel wall, figure of the Wirbelwind barrels [I]
	{volume "gun2" {thickness 10}}
	{volume "gun3" {thickness 10}}
	{volume "gun4" {thickness 10}}
	{volume "gun_breech" {thickness 25}}
	{volume "gun_breech" {Bone "gun_rot"} {Position -4 0 0}}	; behind the trunnion between the four guns [I], not measured on the mesh
	{volume "mgun1" {thickness 6}}	; hull MG barrel, MG barrel rule
	; Hull = the M4A1 figures of this mod (Gates of Hell m4a1_75_early.ext, cast parts = nominal x (0.7866 + 0.0016 x mm)).
	{volume "body"	; upper hull (crew compartment)
		{thickness 32.3	; upper sides, cast: nominal 38.1
			{front	44.1}	; glacis, cast: nominal 50.8
			{rear	0.1}	; inner face against the engine volume
			{top	15.9}	; hull roof, cast: nominal 19.5
			{bottom	25.4}	; sponson floor
		}
	}
	{volume "body2"	; lower hull
		{thickness 38.1	; lower sides and lower rear
			{front	44.1}	; nose, cast: nominal 50.8
			{top	0.1}	; inner face under body and engine
			{bottom	25.4}	; belly
		}
	}
	{volume "body3"	{thickness 96.4}}	; final drive housing, cast: nominal 101.6
	{volume "body4"	{thickness 96.4}}	; final drive housing, cast: nominal 101.6
	; Turret = the Skink cast turret as ordered (Tank Archives 2023, from the pack): nominal 57 front, 50 sides,
	;   25 rear and roof; written cast-reduced by the same rule (rule A1). [T] not run in the game.
	{volume "turret1"
		{thickness 43.3	; sides, cast: nominal 50 x 0.8666
			{front	50.0}	; front, cast: nominal 57 x 0.8778
			{rear	20.7}	; rear, cast: nominal 25 x 0.8266
			{top	20.7}	; roof, cast: nominal 25 x 0.8266
			{bottom	20.7}	; turret floor on the ring, kept equal to the roof
		}
	}
	("armor_engine"  t(10 38.1 38.1 19.5))	; engine compartment, as the M4A1

	; ---------------------------------------------------------------- crew
	("crew_4_human")

	("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor1))
	("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor))
	("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor))
	("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

	{boarder
		{anm "left"
			{forward	{begin	"board_Kv"}}
			{reverse 	{end	"emit_tank_1_hold"}}
		}
		{anm "right"
			{forward	{begin	"board_tank_right"} {end "pose_mgun_pz6"}}
			{reverse 	{end	"emit_tank_2_hold"}}
		}
		{anm "armor"
			{forward	{begin	"board_HighArmor"} 	{end "seat_armor"}}
			{reverse 	{end	"emit_tank_2"}}
		}
		{anm "armor1"
			{forward	{begin	"board_HighArmor"} {end "seat_armor"}}
			{reverse 	{end	"emit_body"}}
		}
	}

	; ---------------------------------------------------------------- loads and weapons
	{extender "inventory"
		{box
			{item "bullet20 eng zenite ap" 1200}	; pack figure, marked there as a placeholder [T]: owner to confirm (open items)
			{item "bullet20 eng zenite fg" 1200}	; pack figure, placeholder [T]
			{item "ammo springfield_belt" 2050}	; hull MG load of the M4A1 of this mod
			{item "ammo springfield_belt ap" 300}
		}
	}
	{Weaponry
		("restore_ik_time")
		{place "gun"
			{RestoreIKAfterAim}
			{weapon "20mm_polsten_x4" filling "bullet20 eng zenite ap" 120}
			("abm_zenite")
			{charger "gunner"}
			{Barrels 4}
		}
		{place "mgun1"
			{type "mgun_hull"}
			{weapon "browning_m19" filled}
			{foresight "foresight4"}
			{gunner "driver"}
			{charger "driver"}
			("abm_mgun")
			{basic}	; as on the Wirbelwind (quad 20 mm + hull MG)
		}
	}

	; ---------------------------------------------------------------- chassis: the M4A1 of this mod (Grizzly = M4A1), mass from the pack
	{mass 29500}
	{Chassis
		("tank_trace" fx("tracks_sm") step(0.3) len(0.6))
		{Locomotion ("locomotion")
			{MaxSpeed 26}	; 2/3 x real 39 km/h (speed rule of 2026-12-04, M4A1)
			{maxSpeedAtMaxTurn 4}
			{StartTime 22.1}	; M4A1 figure
			{TurnTime   20}
			{TurnStart  1.6}
			{TurnRadius 8}
			{TurnStop   0.8}
			{BrakeTime  1.5}
			{StopTime   2.5}
			{Gears 0.098 0.236 0.41 0.657 1}	; Spicer synchromesh 5F 1R (M3/M4 medium family)
			{RearGears 0.129}
			{MaxSlope 31}
		}
		{FuelBag
			{volume 660 }
			{rate	34 }
			{remain 660 }
			{fuel "fuel"}
		}
		{speed {Normal 26} {Fast 26}}
	}
	{bone "turret"
		{speed 0.005}
	}
	{bone "gun_rot"
		{speed 0.003}
		{limits -5 80}
	}
	; fuel type of the real vehicle: petrol (Continental R-975). Read by robz_fuelfire.inc.
	{tag "fuel_petrol"}
}
`);

// ---------------------------------------------------------------- 4. wreck def with the living figures (1.31 rule for xx wrecks)
wr(path.join(R, V, 'x/skink_xx/skink_xx.def'), `; Skink AA destroyed wreck. ${D}: wreck takes the living skink figures (same volumes).
{game_entity
	{Extension "skink_xx.mdl"}
	{Volume "body"
		{thickness 32.3
			{front 44.1}
			{top 15.9}
			{rear 0.1}
			{bottom 25.4}
		}
	}
	{Volume "body2"
		{thickness 38.1
			{front 44.1}
			{top 0.1}
			{bottom 25.4}
		}
	}
	{Volume "body3"
		{thickness 96.4}
	}
	{Volume "body4"
		{thickness 96.4}
	}
	{Volume "engine"
	}
	{Volume "trackleft"
	}
	{Volume "trackright"
	}
	{Volume "turret1"
		{thickness 43.3
			{front 50.0}
			{rear 20.7}
			{top 20.7}
			{bottom 20.7}
		}
	}
	{Volume "gun1"
		{thickness 10}
	}
	{Volume "gun2"
		{thickness 10}
	}
	{Volume "gun3"
		{thickness 10}
	}
	{Volume "gun4"
		{thickness 10}
	}
}
`);

// ---------------------------------------------------------------- 5. gun
wr(path.join(R, 'set/stuff/gun/20mm_polsten_x4'), `{from "20mm_oerlikon"		; "skink": 4 x 20 mm Polsten, built like 20mm_flak38_x4 ; ${D}
	{filling "bullet20 eng zenite" 120}	; 4 x 30 round magazines
	{RechargeTime 10}
	("recoveryTime" r(1800))

	("accuracy_zenite_low")
	{spreading 1
		{SpreadPower	1}
		{BurstAccuracy 100 97.5 95 92.5 90 80 65 50 35}
	}
}
`);

// ---------------------------------------------------------------- 6. include line for the muzzle flash
const esF = path.join(R, 'set/interaction_entity/entity.set');
let es = rd(esF);
if (!es.includes('skink_muzzle.inc')) {
  const a = '\t(include "robz_test_blast.inc")';
  const i = es.indexOf(a); if (i < 0) throw new Error('entity.set anchor');
  const eol = es.indexOf('\n', i);
  es = es.slice(0, eol + 1) + '\t(include "skink_muzzle.inc")\t; ' + D + ': half-size muzzle flash of the Skink (muzzle_skink)\r\n' + es.slice(eol + 1);
  fs.writeFileSync(esF, es, 'latin1');
}

// ---------------------------------------------------------------- 7. hero card, before the Cromwell hero card, both year files
for (const [f, vet] of [['vehicles_43-44.set', 'vet_tankman2'], ['vehicles_45.set', 'tankman2']]) {
  const cf = path.join(R, 'set/multiplayer/units/eng', f);
  let t = rd(cf);
  if (t.includes('name(skink_hero)')) continue;
  const i = t.indexOf('("unit_vehicle_members_sided" side(eng) name(cromwell_mk_vi_hero)'); if (i < 0) throw new Error('card anchor ' + f);
  const line = '; ' + D + ': Skink hero card, 3 special points; first at 15:00 (360 x (1 + 1.5) = 900 s), then every 360 s; before the Cromwell hero card.\r\n' +
    `("unit_vehicle_members_sided" side(eng) name(skink_hero) vehicle1(skink) member1(tankman:3) member2(${vet}:1) charge(360) tags(all hero 44 45) group(h_skink) button(hero) level(1) cost(3.0) fore(-1.5))\t;900sec\r\n`;
  fs.writeFileSync(cf, t.slice(0, i) + line + t.slice(i), 'latin1');
}
console.log('copied', copied, 'files; def, wreck def, gun, include and cards written');
