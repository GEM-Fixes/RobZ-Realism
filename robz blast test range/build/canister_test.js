// ============================================================================================================
// canister_test.js: the test-only canister files of the RobZ blast test range (canister build 2026-11-29)
//   node canister_test.js   -> writes, inside this sub-mod only:
//     resource/set/stuff/shell/bullet37.us.g1test.ammo     G1 variant of the 37 mm canister (study 8.3): the shell bursts
//                                                          and its own blast carries three constant layers
//     resource/set/stuff/gun/37mm_m3                       copy of the RobZ file + a {parameters "g1test"} block
//     resource/set/interaction_entity/human.inc            copy of the RobZ file + the G1 bands in the blast_hit dispatcher
//     resource/entity/fx/weapon/canister_tail_37.def       copy of the RobZ tail with a visible smoke trail on the carrier
//   The copies go stale when RobZ changes those files: run this script again after any change there.
//   Nothing here is in RobZ itself. Not run in the game [T].
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const ROBZ = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/';
const SUB = 'E:/RobZ Realism/robz blast test range/resource/';
const D = '2026-11-29';
const rd = f => fs.readFileSync(ROBZ + f, 'latin1').replace(/\r\n/g, '\n');
function wr(f, text) {
  fs.mkdirSync(path.dirname(SUB + f), { recursive: true });
  fs.writeFileSync(SUB + f, Buffer.from(text.replace(/\r\n/g, '\n').replace(/\n/g, '\r\n'), 'latin1'));
  console.log('wrote ' + f);
}
function once(t, find, repl, what) {
  const n = t.split(find).length - 1;
  if (n !== 1) throw new Error(`${what}: find occurs ${n} times`);
  return t.replace(find, () => repl);
}

// ---------------------------------------------- G1 layers (study 8.3, 37 mm): radius m, energy code, chance
const G1 = [
  { r: 2, e: 0.00101, p: 0.67, gt: 0.001005 },
  { r: 4, e: 0.00102, p: 0.50, gt: 0.001015 },
  { r: 7, e: 0.00103, p: 0.40, gt: 0.001025 },
];

// 1. the G1 round: tags bullet37 us (file name) so the US 37 mm filling takes it; "bazooka" so human.inc on bullet_hit
//    bursts it on the man it strikes (bullet_detonate); detonationThickness 1 so it bursts at walls
wr('set/stuff/shell/bullet37.us.g1test.ammo',
`; bullet37.us.g1test.ammo: TEST ONLY, G1 variant of the 37 mm canister (study 8.3), blast test range (${D}).
; Item "bullet37 us g1test". The shell bursts at the first man, wall or ground it strikes; its blast has three layers
; of constant energy (r0 = r1 - 0.01) whose codes human.inc (sub-mod copy) reads back as kill chances.
{bullet
	{tag "ammo small stackable shell_minimum bazooka"}	; bazooka: human.inc on bullet_hit calls bullet_detonate
	{inventory
		{size 3 1}
	}
	{mass 4}
	{entity "shell_canister_37"}
	{detonationThickness 1}
${G1.map((l, i) => `	{damage ${i ? 'add ' : ''}blastwave	; layer ${i + 1}: radius ${l.r} m, chance ${l.p}
		{energy ${l.e}}
		{area ${(l.r - 0.01).toFixed(2)} ${l.r}}
	}`).join('\n')}
}
`);

// 2. the gun: the RobZ 37mm_m3 + a g1test block (same range, speed and pierce as the canister block, no carrier tail)
{
  let t = rd('set/stuff/gun/37mm_m3');
  t = '; TEST COPY of RobZ set/stuff/gun/37mm_m3 + {parameters "g1test"} (blast test range, ' + D + ')\n' + t;
  t = once(t, '\t("accuracy_low")\n}', `\t{parameters "g1test"\t; TEST ONLY: G1 canister, as the canister block without the carrier tail (${D})
		("scale_canister" real_m(200))
		{speed 762}
		{healthDamage 500}
		{projectileDamage 4}
		{projectileDamageTable {0 4} {20 2} {39 1}}
		{bullet_view "howitzer_shell"}
	}
	("accuracy_low")
}`, '37mm_m3');
  wr('set/stuff/gun/37mm_m3', t);
}

// 3. human.inc: G1 codes first in the dispatcher (they come with the gun as source, so stuff "" is true for them)
{
  let t = rd('set/interaction_entity/human.inc');
  t = '; TEST COPY of RobZ set/interaction_entity/human.inc + the G1 bands (blast test range, ' + D + ')\n' + t;
  t = once(t, '\t\t{if stuff ""\t{call "blast_hit_main"}',
    `\t\t{if min_energy 0.00104\t{call "blast_hit_main"}\t; TEST ONLY: above the G1 codes
			else min_energy 0.001\t{call "canister_g1"}\t; TEST ONLY: G1 codes 0.00101-0.00103
			else stuff ""\t{call "blast_hit_main"}`, 'human.inc dispatcher');
  t = once(t, '\t{on "canister_kill"\n', `\t; TEST ONLY: G1 bands (study 8.3), one roll per layer that holds the man
	{on "canister_g1"
		{if min_energy ${G1[2].gt} {if rand ${G1[2].p} {call "canister_kill"}}	; code ${G1[2].e}, outer ${G1[2].r} m
			else min_energy ${G1[1].gt} {if rand ${G1[1].p} {call "canister_kill"}}	; code ${G1[1].e}, mid ${G1[1].r} m
			else min_energy ${G1[0].gt} {if rand ${G1[0].p} {call "canister_kill"}}	; code ${G1[0].e}, inner ${G1[0].r} m
		}
	}
	{on "canister_kill"
`, 'human.inc canister_kill');
  wr('set/interaction_entity/human.inc', t);
}

// 4. visible carrier: the RobZ tail with a smoke trail fx on the spawned carrier (to see its flight and where it stops)
{
  let t = rd('entity/fx/weapon/canister_tail_37.def');
  t = '; TEST COPY of RobZ entity/fx/weapon/canister_tail_37.def: the carrier trails smoke (blast test range, ' + D + ')\n' + t;
  t = once(t, '\t\t\t{entity "canister_carrier_37"}\n', '\t\t\t{entity "canister_carrier_37"\n\t\t\t\t{fx "rocket_smoke_rp3"}\t; TEST ONLY: visible trail\n\t\t\t}\n', 'tail');
  wr('entity/fx/weapon/canister_tail_37.def', t);
}
