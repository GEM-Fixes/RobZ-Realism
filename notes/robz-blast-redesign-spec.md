# RobZ blast redesign: spec with numbers (blastscale tool, one profile, fixed points, ladder, fragments)

| item       | value                                                                                      |
|------------|--------------------------------------------------------------------------------------------|
| mod        | RobZ Realism 1.31.0, loose tree `E:\RobZ Realism\robz realism mod 1.31.0`                  |
| date       | 2026-11-29                                                                                 |
| version    | v2 2026-11-29 (owner's third answers D1-D9: section 12; sections 0 and 10 rewritten;       |
|            | sections 2.1, 2.2, 2.5, 4.1, 5 and 6 carry a "v2" pointer; the rest is v1 and still holds) |
| part       | wave 1 `redesign` (read-only design; no mod data and no tool code changed)                 |
| owner asks | proposals 1-4 yes; 5 fragments: kill range of artillery about the same, plan cheap far     |
|            | kills and light-armour / subsystem perforation; open-top SP weapons own group; fit cubic   |
| scripts    | `E:\arsenal-tmp\wave1\redesign\` (profile.js, rules.js, step2-6.js, aptags.js, *.txt/.tsv) |
| status     | every number is computed from the engine model in robz-blast-structure.md; not run in game |
| tags       | [V] read in a file, [I] inferred, [T] needs a game run                                     |

--------------------------------------------------------------------------------------------

## 0. One screen (v2 2026-11-29)

- Tool: `blastscale`, a sister of `rangescale` (section 1, unchanged). The rules file now needs the
  projectile mass of every row: 40 generated rows have none (section 12.2).
- Two families of layers, per shell, with no tier buckets:
  - BLAST (core, ring) follows the cube root of the filler, s_b = (K kg)^(1/3). Contact energy
    stays on 5.657 sqrt(K kg) (above 50 kg: 40 (K kg/50)^(1/3)), because that is what the owner's
    blast_safety steps (4 / 5 / 7.5 / 8.5 / 14 / 24) are keyed to.
  - FRAGMENTS (kill, perf, tail) follow the METAL mass, metal = projectile mass - filler, the way
    Gates of Hell sizes its outer ring from weight and filler (12.1), but computed per shell:
    r_k = Q_kind x 3.188 x metal^0.441 m.
    > superseded by section 13.1: exponent 0.35, constant 4.24 (owner 15.8).
    > Corrected 2026-11-29, owner: "the amount of metal should make the chance of damage/kill rings larger. The overall
    > kill range was supposed to stay about the same as when filler was just being factored in". The metal figure is the
    > reach of the chance rings, not the kill radius; the blast rework waits for the owner's choice of option
    > (robz-open-items.md N-42).

  | layer | E                         | flat to              | zero at             | reaches                      |
  |-------|---------------------------|----------------------|---------------------|------------------------------|
  | core  | E_contact                 | max(0.10, 0.03 s_b)  | max(0.20, 0.325 s_b)| tank KO, track, APC (12.3)   |
  | ring  | min(E_contact, 3.5)       | 0.5 s_b              | 2.2 s_b             | soldiers 1.91 s_b, houses    |
  | kill  | 0.62                      | r_k                  | 1.15 r_k            | soldiers; 3 mm plate only    |
  | perf  | min(t_2m / 8, 2.0)        | 0.10                 | min(r_k, 2 d50)     | thin-armour ladder (12.4)    |
  | tail  | 0.30, chance gate         | 1.15 r_k             | 2.0 r_k             | soldiers only, every cannon  |

- Kill radius: fg and fg_medium keep today's mean exactly; the whole roster's mean is 1.06 of
  today; 100 of 202 files move by more than 15 % (48 of 100 shells), mostly where the old tiers
  gave one radius to very different shells (57 mm +56 %, 37 mm Fin / Ita -47 %) (12.2).
- Hard targets (12.3): the bomb miss-distance table is reproduced within 10 % for tank K-kill,
  tank M-kill and APC (Mk 82 0.78 / 1.31 / 1.20 m against 0.7 / 1.3 / 1.1). Field shells then
  reach tanks only by direct hit or touching burst (155 mm track 0.46 m, no hull KO at any
  distance). v1 gave 155 mm 5-6 m. Bunker: own row 16 / 60.
- Thin armour (12.4): 3 / 5 / 6 / 8 / 10 / 14.5 mm rungs at T = 0.625 x mm. Every shell perforates
  what its large fragments would, at the right distance; perf A is capped at 10, under the LT
  roof (raised 10 -> 10.5) and every track and hull plate.
- Subsystems (12.5): optics, antennas, external fuel and stowage, radiators, road wheels and the
  external barrel get their own low rungs, hit mostly by the fragment layers.
- Goliath (12.6): the unit is the SdKfz 303 [V]. The 100 kg charge is the 303b; the 303a carried
  75 kg [I]. K for a charge in a thin hull is 1.8-3 [I], so the curve gives 56-73. Neither input
  is sound enough, so keep the owner's 47 until he picks the model.
- Solid shot (section 7, BUILT 2026-11-29, loose tree, not run in the game): new class tag
  `shell_big_no_filler`, routed in the same places as the small and medium no-filler tags.
  - Its odds are shell_big times the mod's own 75-76 step (internal 0.75 -> 0.68 on a medium
    tank), and its safety counter is 6 (shell_big 7).
  - It is used by the 25-pdr AP and the 3.7-inch AP. 11 other big AP files keep their filler; the
    3.7-inch APCBC is unconfirmed and stays filled.
- Bare charges stay on the curve (D3): they kill by blast to 1.91 s_b (2 kg dynamite 3.5 m, now 12).
- Not run in the game. The part `values` anchor blocks (40 / 18) put hard-target reach 10-20 x
  beyond the miss data. Large blocks should take the v2 core and the ring cap (12.3).

--------------------------------------------------------------------------------------------

## 1. Step 1: tool spec `blastscale` (sister of tools/rangescale)

### 1.1 Files

| file                                          | what                                                   |
|-----------------------------------------------|--------------------------------------------------------|
| tools/blastscale/README.md                    | use, rules format, what it writes, limits rows cited   |
| tools/blastscale/lib.js                       | rules parser, profile (profile.js here), file scanner  |
| tools/blastscale/blastscale.js                | CLI                                                    |
| tools/blastscale/rules/robz.seed.inc          | the RobZ table (seed = rules.tsv of this part)         |
| tools/blastscale/rules/generic.seed.inc       | kinds and defaults only, no file rows                  |
| tools/blastscale/test/run.sh, test.js         | fixture mod under E:\arsenal-tmp\blastscale\t          |
| tools/blastscale/test/truth.md                | seeded defects and the expected findings               |
| mod: resource/properties/robz/blast_scale.rules.inc | the rules file in the mod; read by no game exe   |
| mod: resource/set/stuff/blast_profile.inc     | generated: macro `blast_he` (plain linear arithmetic)  |

### 1.2 Rules file format (one row per HE file; `;` comments; CRLF)

```
;; blast_scale.rules.inc - read by tools/blastscale only (no game exe reads it)
(anchor kg(50) core(40) ring(18))            ; values part anchor, 2026-11-29
(kind shell        K(1)   q(1.0))
(kind mortar       K(1)   q(1.0))
(kind rocket       K(1)   q(0.9))
(kind heat         K(1)   q(0.8))
(kind heat_grenade K(1.5) q(0.5))
(kind at_grenade   K(3)   q(0.6))
(kind charge       K(3)   q(0))
(kind mine         K(3)   q(0))               ; preformed (S-mine) row sets q(1.7)
(kind grenade      K(1)   q(1.0))             ; metal/filler >= 5 -> q(1.45) defensive
(file "shell/bullet105.ger.fg.ammo" kind(shell) kg(1.38) tag(V) mass(14.9) metal(13.52) src(goh))
(file "reactive/goliath.ammo"       kind(charge) kg(100) core(47) ring(18.6) why("owner 2026-11-29"))
(file "bazooka/boom.ammo"           kind(charge) kg(3) hard(off) why("owner: anti-infantry only"))
(keep "shell/bullet75.ger.apcbc.ammo" why("AP, no blast generated"))
(keep "shell/bullet88.eng.ap.ammo" class(shell_big_no_filler) kg(0) why("solid shot, GoH 88mm_qf25 filler 0"))
(gap  "reactive/mortar81/mortar81.fg.ammo" why("no filler figure"))
```

Columns of the seed: file, src, kind, macro_now, value_now, filler_kg, filler_tag, mass_kg,
mass_tag, metal_kg, tier, status (gen / keep / gap), reason. Seed:
`E:\arsenal-tmp\wave1\redesign\rules.tsv` (420 files: gen 202 with filler, keep 185, gap 34).
Gaps are files with no filler figure: dummy / AP rifle grenades, bazooka and panzerfaust (HEAT
done by the pierce, not the blast), generic mortar patterns (mortar.fg, 50/60/76/81/120 .fg),
arl, swg41, 600 mm pattern, 40_hun.zenite.heat, 50.gerl.heat. Gen rows still without a shell
mass (Japanese 57-120, 90_ita, mortar90/120.rus/150, bullet305 [filler 50 is a guess, I]).

No-filler shot in the rules file (v2 2026-11-29): an AP row carries `class(<tag>)` and `kg`. The
tool writes no blast layer for such a row:
- kg 0 gives no `damage blastwave` at all (not even a token one);
- the class tag, through generic.inc, already spawns the hit effect and the small c4 1 spall
  blastwave of its class.
`check` then tests that the class follows the filler:
- kg 0 with "pierce" needs a *_no_filler tag (small / medium / big);
- kg above 0 needs the filled tag;
- *_apcr rows are skipped.
That keeps the tag and the filler from drifting apart again.

### 1.3 What it writes and where the cube root is computed

- The game reads `(define)` as raw text and macro arithmetic as 6-digit floats (SDL-26/27/66), so
  cube roots and square roots are computed in node. Each file gets one line:
  `("blast_he" cr(0.302) sk(1.113) e(6.65) er(5.44))  ; blastscale kg 1.38 shell 2026-11-29`
- `blast_he` in blast_profile.inc is linear in its arguments: core {energy e}{area 3cr 8cr}, ring
  {energy er}{area 8cr 15cr}, kill {energy 1.15}{area 6.2sk 9.74sk} (omitted when sk = 0).
- The old tier macros (fg_minimum_low ... fg_maximum, fg_rocket_*, heat_dmg) stay defined for
  other mods but are no longer called by RobZ files.
- Include line into each stuff folder's `.presets` (SDL-50), as rangescale does.

### 1.4 Commands

| command          | does                                                                   | writes |
|------------------|------------------------------------------------------------------------|--------|
| `groups`         | rows by kind and status, gaps listed                                   | no     |
| `calc <file>`    | the arguments and the radii (killP, house, LT/MT/HT roof, track)       | no     |
| `check`          | every file: call present? arguments = rules? old macro left? exit 1    | no     |
| `macros`         | blast_profile.inc text (preview)                                       | --write|
| `init`           | seed a rules file from the mod (filler from comments, GoH join)        | --write|
| `apply`          | write the calls into the files (latin1 bytes, CRLF, one line each)     | --write|
| `set <file> k=v` | change one rules row                                                   | --write|
| `undo`           | restore from `<mod>.arsenal-undo/blastscale-<yyyymmdd>/`               | --write|
| `doc`            | the radii table of section 2 for every row (markdown)                  | no     |

Report: per file kind, kg, E core, killP now -> new, house, LT roof, MT roof, HT roof, track M,
change flag over 15 %; footer counts per status; exit 1 on drift.

### 1.5 Test plan (fixture under E:\arsenal-tmp\blastscale\t, seeded defects in truth.md)

| case                                  | expect                                              |
|---------------------------------------|-----------------------------------------------------|
| file on an old tier macro             | check: OLD_MACRO                                    |
| argument edited by hand               | check: DRIFT with both values                       |
| rules row for a missing file          | check: NO_FILE                                      |
| cp1251 comment in the ammo file       | apply keeps bytes outside the changed line          |
| LF file                               | apply keeps LF (no whole-file rewrite)              |
| apply twice                           | second run writes nothing                           |
| undo after apply                      | byte-identical to before                            |
| kg 0.01 / 50 / 289                    | calc gives the radii of section 2.4                 |
| exception row (core / ring set)       | literal values kept, check passes                   |

### 1.6 MCP tool and skill (tools repo CLAUDE.md rules)

- `tools/mcp/tools/mod.js`: `mow_blast_scale` (read: groups, calc, check, doc) and
  `mow_blast_scale_set` (write: set, apply, macros, undo; preview unless write: true), group
  `weapons`, next to `mow_range_scale` (mod.js about lines 953-1151).
- `node tools/mcp/catalog.js`; keep `tools/mcp/packs.json` current.
- Skill: `.claude/skills/mow-mod-weapons-damage/blast-scale.md` (sub-file 80 lines or less), one route
  line in SKILL.md; the facts stay in modweb/limits, the skill points at them.
- Tests: `sh tools/blastscale/test/run.sh` plus `sh tools/test-all.sh --changed`.

--------------------------------------------------------------------------------------------

## 2. Step 2: one profile, every ring scales

### 2.1 Formulas (profile.js)

> v2 2026-11-29: superseded by section 0 and 12.2. Contact energy and K stay; the kill layer now comes from metal (r_k), the core and ring from s_b = (K kg)^(1/3), the ring capped at E 3.5.

| symbol | formula                                   | note                                          |
|--------|-------------------------------------------|-----------------------------------------------|
| kg     | filler kg (real, from rules)              | not today's macro value                       |
| K      | blast multiplier by kind (energy only)    | 1 cased; 1.5 shaped grenade; 3 bare (Fano)    |
| q      | fragment quality by kind                  | table 2.2                                     |
| c_r    | (kg / 50)^(1/3)                           | radius scale, 1 at the anchor                 |
| c_e    | (K kg / 50)^(1/3)                         | energy scale                                  |
| s_k    | q kg^(1/3)                                | fragment scale                                |
| E_core | 5.657 sqrt(K kg) up to 50 kg; 40 c_e above| 5.657 = 40 / sqrt(50), continuous at 50       |
| E_ring | min(E_core, 18 c_e)                       |                                               |

Anchor: the owner's 28 cm block 40 @ 3-8 m and 18 @ 8-15 m is exactly core and ring at 50 kg, so
the values part's refits (Sturmtiger 125 kg -> 54.3 / 24.4, Karl 220 -> 65.5, 289 -> 71.8) land on
this curve. A better anchor? None found: the square root below 50 kg is needed to keep the middle
contact energies (75 mm 4.45, 105 mm 6.65, 150 mm 14.8, 203 mm 22.2 against today's 4.0 / 7.5 /
14 / 24.1); a pure cube from the anchor (40 c) would give the 105 mm a core of 12.1 and the 75 mm
9.2, far above today. [I]

Kill ring E 1.15 (not 1.2): A = 5.75 stays under the house / BTR threshold 6, so the fragment ring
no longer scratches buildings and carriers (today's 1.2 gives A = 6, which passes). [V model]

### 2.2 Fragment quality q

> v2 2026-11-29: replaced by Q_kind on metal (12.2).

| kind                          | q    | basis                                                     |
|-------------------------------|------|-----------------------------------------------------------|
| shell, autocannon, mortar     | 1.0  | fits the middle tiers (fg 1.04, fg_medium 0.95 of today)  |
| rocket                        | 0.9  | thin case; today 0.82-0.89 of its radius at q 1           |
| HEAT shell                    | 0.8  | liner and thin body                                       |
| defensive grenade (m/f >= 5)  | 1.45 | M67 lethal 5 m (TC 3-23.30); F1 4.5 m                     |
| offensive grenade             | 1.0  | M24, M39, OTO, Breda                                      |
| AT blast grenade              | 0.6  | thin case, bundle                                         |
| shaped-charge grenade         | 0.5  | jet does the work                                         |
| S-mine (preformed)            | 1.7  | preformed balls (x1.35-1.95 radius, Zecevic 2015)         |
| bare charge, blast mine       | 0    | no fragment ring; kill from the ring layer only           |

### 2.3 Fit and seams (step2.txt)

| kind       | n   | today: exponent  R2   c3   dev | new: exponent  R2   c3   dev |
|------------|-----|--------------------------------|------------------------------|
| shell      | 100 | 0.38  0.93  7.91  17 %         | 0.33  1.00  7.92   0 %       |
| mortar     | 17  | 0.39  0.95  7.71  12 %         | 0.33  1.00  7.92   0 %       |
| rocket     | 14  | 0.32  0.92  7.83  11 %         | 0.33  1.00  7.13   0 %       |
| heat       | 28  | 0.28  0.54  5.98  13 %         | 0.33  1.00  6.33   0 %       |
| grenade    | 16  | -0.19 0.10 10.61  31 %         | 0.24  0.34  8.68  15 % (q split) |
| charge     | 9   | 0.35  0.48  6.01  40 %         | 0.34  1.00  3.96   0 %       |

Seams, shell kind, 1 % below | above, new model (today: seams.txt, jumps up to x3):

| seam kg | killP       | house       | LT roof     | track M     | MT roof     | HT roof     |
|---------|-------------|-------------|-------------|-------------|-------------|-------------|
| 0.3     | 5.28 5.32   | 1.48 1.50   | 1.89 1.91   | - -         | - -         | - -         |
| 0.75    | 7.17 7.22   | 2.52 2.54   | 2.90 2.93   | 1.05 1.07   | 0.85 0.87   | - -         |
| 1.5     | 9.04 9.10   | 3.47 3.50   | 3.86 3.89   | 2.89 2.92   | 1.48 1.50   | - -         |
| 4.5     | 13.03 13.12 | 5.53 5.57   | 5.92 5.96   | 4.94 4.99   | 4.36 4.41   | - 1.36      |
| 10.5    | 17.29 17.40 | 7.71 7.77   | 8.10 8.16   | 7.13 7.19   | 6.55 6.61   | 3.27 3.31   |

(HT roof at 4.5 kg: E_core crosses 12 there, the one place an effect starts; it starts at 0.)

### 2.4 Bottom and top

| item                    | E core | killP | house | LT roof | MT roof | HT roof | today killP |
|-------------------------|--------|-------|-------|---------|---------|---------|-------------|
| 20 mm 0.01 kg           | 0.6    | 1.70  | -     | -       | -       | -       | 4.07 (20x105b) |
| 37 mm 0.075 (min_low)   | 1.5    | 3.34  | 0.37  | -       | -       | -       | 3.27        |
| 47 mm 0.2               | 2.5    | 4.63  | 0.89  | 1.50    | -       | -       | 3.44        |
| 75 mm 0.619             | 4.45   | 6.75  | 2.30  | 2.69    | -       | -       | 5.97        |
| 105 mm 1.38             | 6.65   | 8.82  | 3.36  | 3.75    | 1.41    | -       | 10.84       |
| 150 mm 4.29 (heavy)     | 11.7   | 12.87 | 5.44  | 5.83    | 4.28    | -       | 16.02       |
| 155 mm 6.86 (heavy)     | 14.8   | 15.05 | 6.56  | 6.95    | 5.40    | 2.55    | 17.91       |
| 203 mm 15.36 (maximum)  | 22.2   | 19.69 | 8.95  | 9.34    | 7.78    | 5.45    | 24.21       |
| 28 cm rocket 50         | 40.0   | 26.27 | 13.83 | 14.22   | 12.66   | 10.33   | 30.08       |
| Sturmtiger 125          | 54.3   | 35.65 | 19.19 | 19.58   | 18.02   | 15.69   | 54.10       |
| Karl 60 cm 220 / 289    | 65.5/71.8 | 47.8/52.4 | 23.4/25.8 | 23.8/26.1 | 22.2/24.6 | 19.9/22.3 | 79.1/94.1 |

- Bottom (fg_minimum_low, 20-47 mm): the 37 mm keeps its radius (3.27 -> 3.34); 20-25 mm
  autocannon drop to 1.7-2.7 m (today 4.1, flat), 47-57 mm rise to 4.4-5.0 m (today 3.4-3.6:
  the tier gave a 57 mm the radius of a 37 mm).
- Top (fg_heavy, fg_maximum, 60 cm): soldier kill radius falls 16-25 % for 150-210 mm and 40-44 %
  for the 60 cm, because those tiers sat 21 / 27 / 62-76 % above the cube law. Hard-target reach
  rises at the top (HT roof 2.6 m for 155 mm, today none). See decision D1.

### 2.5 Files whose soldier kill radius changes by more than 15 %: 110 of 202

> v2 2026-11-29: v2 list: 100 of 202, section 12.2 and step2v2.txt.

Five largest (full list in step2.txt):

| change | file                                  | kg    | killP now -> new | why                              |
|--------|---------------------------------------|-------|------------------|----------------------------------|
| +102 % | shell/bullet305.ammo                  | 50 ?  | 14.46 -> 29.19   | filler is a guess [I]; gap       |
| +70 %  | shell/bullet37.ger.heat.ammo          | 2.42  | 5.01 -> 8.51     | Stielgranate 41 had 37 mm values |
| +68 %  | explosive/s_mine.antipersonnel.mine   | 0.18  | 4.52 -> 7.60     | preformed q 1.7                  |
| -67 %  | explosive/dynamite_ladung             | 3     | 17.05 -> 5.71    | bare charge, no fragments        |
| +66 %  | explosive/antitank.mine               | 5.5   | 4.23 -> 7.02     | blast ring of 5.5 kg bare TNT    |

Without the guessed bullet305 the fifth is mortar50.eng (+62 %, 0.3 kg sat on fg_minimum_low).

--------------------------------------------------------------------------------------------

## 3. Step 3: named fixed points

### 3.1 The include (proposal: E:\arsenal-tmp\wave1\redesign\fixed_points.inc)

`define` stores text and a numeric define in `min_energy` is [T] (SDL-26/27/66); the safe path is
literal values with a `; = NAME` tag that `blastscale check` verifies. Raw blast energy E (armour
sees 5E).

| name          | today | proposed | meaning                                           |
|---------------|-------|----------|---------------------------------------------------|
| E_KILL_200    | 0.59  | 0.59     | human flat 200 HP step, soldier dies (human.inc:722) |
| E_KILL_250    | 0.79  | 0.79     | human 250 HP step (human.inc:720)                 |
| E_KILL_300    | 0.99  | 0.99     | human 300 HP step (human.inc:718)                 |
| E_GIB         | 3.5   | 3.5      | gib (human.inc:734)                               |
| E_CAR         | 2     | 2        | car body one hit 5/10; car.inc E>2 lines          |
| E_LT_ROOF     | 2     | 2        | light tank roof 10/10                             |
| E_BRICK       | 3     | 3        | house / brick 6/15                                |
| E_BTR         | 4     | 4        | BTR body 6/20                                     |
| E_CONTUSE_1/2/3 | 4/6/8 | 4/6/8  | crew contusion tiers (tank.inc:1356)              |
| E_TRACK_M     | 4.5   | 4.5      | medium track 18/22.5                              |
| E_CONCRETE    | 5     | 5        | concrete 8/25 and sandbag 6/25 one hit            |
| E_MT_ROOF     | 6     | 6        | medium tank roof 22/30                            |
| E_BUNKER      | 8     | 8        | bunker 20/40                                      |
| E_HT_ROOF     | 12    | 12       | heavy tank roof 45/60                             |
| E_OPEN_TOP    | -     | 1.5      | open-top compartment, crew wound roll (4.3)       |
| E_PERF        | -     | 1.25     | fragment perforation layer (5.3)                  |
| E_PARTS_TEST  | 350   | 15       | construction/parts.inc:49 (W5): 350 never fires   |
> superseded by section 13.3: E_BRICK 9.0, E_CONCRETE 12.0, E_BUNKER 12.0, new E_PILLBOX 60, E_EMBRASURE 6.

Where each value is used today (213 min_energy tests in set/, step3.txt has every line):

| value | uses | files (line numbers in step3.txt)                                         |
|-------|------|---------------------------------------------------------------------------|
| 0.59/0.79/0.99/3.5 | 1 each | human.inc:722/720/718/734                                 |
| 2     | 10   | car.inc (8), construction/special.inc:116, flora.inc:61                    |
| 3     | 18   | cannon.inc (7), car.inc (10), tank.inc:2259                                |
| 4     | 21   | blast_safety.inc (15), fortify.inc:8,57, cannon.inc:1018, car.inc:662, tank.inc |
| 5     | 21   | blast_safety.inc (15), fortify.inc:6,49, cannon.inc:220,614, special.inc:127 |
| 6     | 1    | tank.inc:1937                                                              |
| 7.5   | 16   | blast_safety.inc (15), fortify.inc:41                                      |
| 8 / 8.5 | 3 / 16 | dummy.inc:366, tank.inc:1793,2257 / blast_safety.inc (15), fortify.inc:33 |
| 12    | 1    | tank.inc:2083                                                              |
| 14    | 17   | blast_safety.inc (15), fortify.inc:25, tank.inc:2250                       |
| 24    | 16   | blast_safety.inc (15), fortify.inc:23                                      |
| 350   | 1    | construction/parts.inc:49                                                  |

### 3.2 Step tables per shell tier (fortify.inc:6-57 and the blast_safety table)

Proposed step = 0.95 x E_core of the tier: a contact burst of that shell passes, a near miss
does not. blast_safety.inc itself is studied by part `safety`
(robz-blast-safety-suggestions.md); only the corrected table is given here.

| comment in file | E_core new | today | proposed | rounded |
|-----------------|------------|-------|----------|---------|
| 50 mm           | 2.30       | 4     | 2.19     | 2.2     |
| 75 mm           | 4.45       | 5     | 4.23     | 4.2     |
| 85 mm           | 4.87       | 7.5   | 4.62     | 4.6     |
| 122 mm          | 10.73      | 8.5   | 10.20    | 10      |
| 155 direct hit  | 14.82      | 14    | 14.08    | 14      |
| 203 direct hit  | 22.17      | 24    | 21.06    | 21      |

Today 85 mm (7.5) sat above the 85 mm contact energy and 122 mm (8.5) below its own; the new table
is in order of the shells it names. parts.inc:49: 350 -> 15 (a 150 mm contact). [I]

--------------------------------------------------------------------------------------------

## 4. Step 4: one material ladder

### 4.1 Rungs (thresholds and durability in armour units A = 5E)

> v2 2026-11-29: brick and sandbag go to T 10.5 (12.4); bunker 16 / 60 (12.3); thin-armour rungs 3-14.5 mm and the LT roof 10.5 (12.4).

| rung     | T  | D  | E to pass | E one hit | holds                                                |
|----------|----|----|-----------|-----------|------------------------------------------------------|
| glass    | 1  | 4  | 0.20      | 0.8       | windows, glass parts (H, unchanged)                  |
| wood     | 5  | 10 | 1.00      | 2.0       | fence_wood (D), post (E), fabric (I), stack (J), barrel (M), huts |
| sandbag  | 6  | 25 | 1.20      | 5.0       | every sandbag entity (F, W3)                         |
| brick    | 6  | 15 | 1.20      | 3.0       | house_* (B, as today)                                |
| concrete | 8  | 25 | 1.60      | 5.0       | default armor_medium walls, bridges, rail (A, W1); armor_heavy (C, W4 dot2_v_ruin) |
| bunker   | 20 | 40 | 4.00      | 8.0       | bunkers, pillboxes, hedgehog (K)                     |
| steel    | 40 | 60 | 8.00      | 12.0      | hedgehog_big (L), outside the ladder, unchanged      |
> superseded by section 13.3: wood 5/20, sandbag 10.5/45, brick 12/45, concrete 12/60, bunkers in 3 classes.

### 4.2 One-hit break distance (m), today -> ladder + new profile (step4.txt)

| rule (-> rung)        | Gpat     | M24      | 37       | 75       | 105       | 150g      | 150       | 203        | 28cm       |
|-----------------------|----------|----------|----------|----------|-----------|-----------|-----------|------------|------------|
| A default -> concrete | - -      | - -      | - -      | 0.15 1.43| 2.79 2.58 | 5.68 4.67 | 5.73 5.79 | 11.38 8.17 | 14.30 13.05|
| B house -> brick      | - -      | - 0.80   | - 0.37   | 0.15 2.30| 2.79 3.36 | 5.68 5.44 | 5.73 6.56 | 11.38 8.95 | 14.30 13.83|
| C armor_heavy -> conc.| - -      | - -      | - -      | 0.13 1.43| 2.65 2.58 | 1.79 4.67 | 5.55 5.79 | 10.93 8.17 | 13.91 13.05|
| D fence_wood -> wood  | - 1.05   | - 1.77   | 0.13 1.19| 0.17 3.08| 2.86 4.14 | 5.79 6.22 | 5.82 7.34 | 11.60 9.73 | 14.61 14.61|
| E post -> wood        | - 1.05   | - 1.77   | - 1.19   | 0.13 3.08| 2.65 4.14 | 1.86 6.22 | 5.55 7.34 | 10.93 9.73 | 13.91 14.61|
| F sandbag -> sandbag  | - -      | - -      | - -      | 0.15 1.53| 2.79 2.58 | 5.68 4.67 | 5.73 5.79 | 11.38 8.17 | 14.30 13.05|
| H glass               | 3.90 2.84| 3.85 3.99| 2.78 3.06| 5.38 6.20|10.19 8.10 |15.07 11.82|16.84 13.82| 22.98 18.09| 28.33 24.12|
| I fabric -> wood      | 3.25 1.05| 3.53 1.77| 2.32 1.19| 4.81 3.08| 9.58 4.14 |14.16 6.22 |15.83 7.34 | 21.82 9.73 | 26.66 14.61|
| J stack -> wood       | - 1.05   | 2.38 1.77| 0.15 1.19| 0.19 3.08| 2.94 4.14 | 5.91 6.22 | 5.92 7.34 | 11.87 9.73 | 14.84 14.61|
| K hedgehog -> bunker  | - -      | - -      | - -      | - 0.81   | 0.83 1.50 | 0.99 2.77 | 1.14 4.62 | 9.38 7.01  | 12.66 11.88|
| L hedgehog_big        | - -      | - -      | - -      | - -      | - -       | 0.00 -    | 0.28 2.73 | 1.67 5.45  | 10.33 10.33|
| M barrel -> wood      | 5.85 1.05| 6.50 1.77| 4.17 1.19| 7.08 3.08|12.03 4.14 |17.79 6.22 |19.88 7.34 | 26.48 9.73 | 33.33 14.61|
| tree E>2              | - -      | - 1.32   | - -      | 0.15 2.69| 2.72 3.75 | 5.58 5.83 | 5.64 6.95 | 11.16 9.34 | 14.22 14.22|
| sandbag heap st2 E>5  | - -      | - -      | - -      | - -      | 0.86 2.58 | 1.16 4.67 | 1.28 5.79 | 9.82 8.17  | 13.05 13.05|
| AT mine E>2.5         | - -      | - -      | - -      | 0.13 2.49| 2.65 3.56 | 1.58 5.64 | 5.55 6.76 | 10.93 9.14 | 14.02 14.02|
| trench dmg E>4        | - -      | - -      | - -      | 0.10 1.91| 0.89 2.97 | 1.33 5.06 | 1.42 6.18 | 10.27 8.56 | 13.44 13.44|
| trench 1-hit 24 -> 12 | - -      | - -      | - -      | - -      | - -       | - -       | - 2.03    | 0.01 5.45  | 5.00 10.33 |

Hits needed at 2 m (step4.txt): concrete 3 / 2 / 1 for 75 / 105 / 150+; brick 2 / 1; sandbag 3 /
2 / 1; bunker 2 hits for 105-28 cm, none from 75 mm and under. Every row is now in the order of
the material and of the shell: the D1 inversion (150g under 105 mm) and F2 (wood under concrete)
are gone; F10 (barrel breaks farther than glass) is gone.

### 4.3 Open-top self-propelled weapons: own group `armor_open_top`

Owner: "need to be a different group to make them more vulnerable to indirect overpressure".

Units (name match on the unit list, step units.tsv; [I], finish by hand):

| unit (def)                                      | class today            |
|-------------------------------------------------|------------------------|
| tank_light: grille, m18, m8 (HMC), zsu37        | armor_light            |
| tank_light: ho-ni 1/2/3, su76 (+guard), wespe   | armor_spa_light        |
| tank_light: marder_3h / marder_3m(_ss)          | armor_medium_custom / inherited |
| tank_medium: achilles, m10 (3), m36, m36b1      | armor_medium_advanced  |
| tank_medium: archer, m7518                      | armor_spa_light        |
| tank_medium: hummel, m7 priest, m12gmc, nashorn | armor_spa_heavy        |
| tank_medium: bishop, ostwind, sdkfz138_1, crusaderaa1/2 | armor_medium   |
| btr: m16, m15a1, t19, t48 (3), 251_17           | armor_light_btr        |
| btr: 250_7, 251_9, 251_16, sdkfz8_flak, sdkfz7_2 | armor_medium          |
| car: isuzutx40_aa, isuzutx40_mort, gazaaa4m     | armor_medium (car)     |

The group keeps every hull plate on its present values (plates are thickness-driven) and adds one
thing: a crew-compartment volume `vol_open_top` (no plate, `able blast`, covering the open roof
area over the seats) with:

| item                    | value                 | effect                                         |
|-------------------------|-----------------------|------------------------------------------------|
| threshold / durability  | 5 / 20 (E 1.0 / 4)    | the kill ring (1.15) scratches it; ring breaks it |
| E > 1.5 (E_OPEN_TOP)    | 30 % one crew wounded | near miss                                      |
| E > 2.5                 | crew stun 3 s         | as the contusion handler, tank.inc:1273-1400   |
| E > 4 (E_CONTUSE_1)     | one crew killed       |                                                |
| E > 6                   | gun sight / gun out   | compartment destroyed                          |

Reach of those energies, new profile (opentop.txt): E > 1.5 at 2.9 / 3.9 / 7.2 / 9.5 m and E > 4 at
1.9 / 3.0 / 6.2 / 8.6 m for 75 / 105 / 155 / 203 mm; a closed tank needs the same burst on the
roof plate (MT roof one hit at 5.4 m for 155 mm).

How the engine tells indirect from direct [V model, T in game]:
- Every target takes the best ray (edamageblastwave.cpp:182); an unbroken `able blast` volume
  shields what is behind it (edamageblastwave.cpp:174-195). A side burst reaches the compartment
  volume through or past the side plate; an overhead or near burst above the plate line reaches it
  with nothing in between. So the open roof is the geometry, not a flag.
- A direct hit is the pierce path (the shell class tags, section 7) plus the core layer at d < 3 c_r;
  the compartment script reacts to `blast_hit` only.
- Crew effects run in the volume's blast script (stun and wound as tank.inc contusion does); whether
  the engine also applies blast to seated humans by itself is [T].
- Armoured cars: the contusion handler is commented out (tank_armoredcar.inc:1447, U1); re-enable it
  with the same group logic.

--------------------------------------------------------------------------------------------

## 5. Step 5: fragments (plan only, owner amendment 2026-11-29)

> v2 2026-11-29: the plan is now concrete: kill layer from metal (12.2), perf layer for every HE (12.4), tail on all cannons (12.8), subsystems (12.5).

Owner: "Infantry kill range of artillery should stay about the same. Maybe just low compute chance
of further kills and realistic perforation of light armor and subsystems. Plan only for now."

### 5.1 The soldier kill ring stays on filler (appendix check of sqrt(metal), step5.txt)

| data point     | TNT kg | metal kg | radius m | source                                     |
|----------------|--------|----------|----------|--------------------------------------------|
| M67 grenade    | 0.24   | 0.2      | 5.0      | TC 3-23.30 (lethal radius)                 |
| 105 mm M1      | 2.18   | 12.8     | 12.6     | Zecevic 2015 / Peck 2006, 500 m2           |
| 155 mm M107    | 6.86   | 36.3     | 18.0     | Zecevic 2015 / Lang 2013, 1015 m2          |

- 155 / 105 radius: data 1.42; cube root of filler 1.47; sqrt(metal) 1.68.
- 105 / M67: data 2.52; cube root 2.08; sqrt(metal) 7.81.
- Free fit over the three: r ~ filler^0.39 (R2 0.995). The mod's roster today: killP ~ filler^0.38
  (R2 0.95) against metal^0.43 (R2 0.83). The square-root-of-metal model is rejected.
- Kill ring = 7.92 s_k with q per kind. Middle tiers keep their radius; heavy artillery loses
  16-25 % (decision D1). A 0.38 exponent instead would leave 36 of 131 shells off by more than 15 %
  instead of 61 and keep 150 / 203 at 16.1 / 21.8 m.

### 5.2 (a) Cheap chance of kills beyond the kill ring

| option                                   | cost per burst                       | multiplayer                | verdict |
|------------------------------------------|--------------------------------------|----------------------------|---------|
| tail ring E 0.3 from 9.74 s_k to 1.6x, with a chance gate in human.inc (today 10 % bleed at any E; add e.g. 5 % kill for 0.2 < E < 0.59) | one more layer; the collect sphere grows 1.6x (4x volume) -> more rays per burst | script random in lockstep: safe if it uses the game's synced random [T] | recommended |
| a few real fragment bullets per burst (4-12 rays) | N bullet traces per burst; a 12-gun barrage x 12 = 144 traces | bullets are simulated in lockstep, safe [I] | later, if the canister study (not written yet) finds a cheap spawn |
| scripted roll per soldier in range       | same as the tail ring plus a find-in-radius per burst | as above              | no gain over the tail ring |

The tail ring touches only soldiers: E 0.3 is under every armour threshold (glass needs 0.2 with
D 4: one hit needs 0.8, so windows crack, nothing else).

### 5.3 (b) Realistic perforation of light armour and subsystems

Estimate (Gurney start speed, drag decay, plate law fixed at 10 g / 1000 m/s = 8 mm; [I]):

| shell   | V0 m/s | fragment g | mm steel at 2 / 5 / 10 / 20 / 40 m    |
|---------|--------|------------|---------------------------------------|
| 37 mm   | 847    | 1 / 3      | 2.8 2.5 2.0 1.3 0.6 / 4.1 3.8 3.3 2.5 1.4 |
| 75 mm   | 824    | 2 / 10     | 3.4 3.1 2.7 1.9 1.0 / 6.0 5.7 5.2 4.3 3.0 |
| 105 mm  | 761    | 3 / 20     | 3.6 3.3 2.8 2.2 1.2 / 6.9 6.6 6.1 5.3 3.9 |
| 150 mm  | 1016   | 5 / 40     | 6.2 5.8 5.1 4.1 2.6 / 12.7 12.2 11.5 10.3 8.1 |
| 203 mm  | 995    | 10 / 80    | 7.7 7.3 6.6 5.5 3.8 / 15.6 15.2 14.5 13.2 11.0 |

So: every shell holes soft-skins (1-3 mm) out to its kill radius; only 150 mm and up hole
carrier / halftrack sides and armoured-car plates (6-15 mm), and only with their large fragments;
nothing holes a tank roof or hull.

| target                              | real plate     | in the mod                         | expressed as                                        |
|-------------------------------------|----------------|------------------------------------|-----------------------------------------------------|
| soft-skin body, wheels              | 1-3 mm         | car 5/10                           | kill ring A 5.75 passes: 0.58 per burst (2 bursts)  |
| halftrack / carrier side            | 6-14 mm        | armor_light_btr, btr 6/20          | new E_PERF layer 1.25 (A 6.25) for kg >= 2.5, out to 7.92 s_k: 0.31 per burst |
| armoured car plates                 | 8-15 mm        | btr 6/20                           | same E_PERF layer                                   |
| open-top compartment                | open           | vol_open_top 5/20 (4.3)            | kill ring scratches, ring breaks                    |
| tank optics, periscopes             | glass          | set threshold 2 / 4 (E 0.4 / 0.8)  | kill ring breaks in one burst                       |
| external fuel, jerrycans            | 1-2 mm         | threshold 2 / 6                    | kill ring breaks, fire script                       |
| radiator / engine grille            | grille         | threshold 4 / 15                   | kill ring 0.38 per burst                            |
| gun barrel                          | 15-40 mm wall  | threshold 10 / 30 (E 2)            | ring and core only, not fragments                   |
| tracks, road wheels                 | 15-25 mm       | unchanged (15-20 thr)              | ring and core only                                  |
| tank hull and turret plates         | 10-80 mm       | unchanged (LT roof 10 and up)      | E_PERF 1.25 (A 6.25) stays under 10                 |

To keep fragments off buildings while E_PERF passes 6: brick and sandbag thresholds go 6 -> 6.5
(E to pass 1.3; one-hit E unchanged). The engine has no per-shot chance on a part, so "chance" is
expressed as a small damage fraction per burst (0.31 = about one part in three bursts).

--------------------------------------------------------------------------------------------

## 6. Step 6: contact (innermost) energy against kg, every family

> v2 2026-11-29: unchanged; this curve is the core energy of v2 and matches the blast_safety steps.

Today (mean E / sqrt(kg)): shell 5.59, mortar 4.57, rocket 5.44, HEAT 4.85, grenade 4.30,
at_grenade 5.76 (x sqrt(3) expected 9.8), charge 11.3, mine 11.2, autocannon 21.7.

- Recommendation: one curve, E = 5.66 sqrt(K kg), K 1 / 1.5 / 3 (cased / shaped grenade / bare).
  The cased families already sit on 4.3-5.6 (one curve within 25 %); separate scales would only
  freeze today's scatter. Bare charges are 3x because a tamped contact charge gives its whole
  energy to the target while a shell loses most of it to the case (Fano, C/M 0.15 -> about x3);
  shaped charges kill armour with the jet (the pierce), not with blast, so their K stays low.
  Owner item 7 ("the energy translates") fits: K does it in the energy, the radii stay on filler.
- Off the curve by a factor under 0.6 or over 1.6 (29, step6_outliers.txt):

| factor | file                                    | kg    | E now | E curve | note                         |
|--------|-----------------------------------------|-------|-------|---------|------------------------------|
| 0.06   | bazooka/boom.ammo (lunge mine)          | 3     | 1.0   | 17.0    | owner: anti-infantry only, exception |
| 0.14   | shell/bullet37.ger.heat (Stielgranate)  | 2.42  | 1.2   | 8.8     | 37 mm values on a 2.4 kg bomb |
| 0.17   | mortar120.rus.hefg                      | 1.58  | 1.2   | 7.1     |                              |
| 0.27   | explosive/antitank.mine (Teller)        | 5.5   | 6.1   | 23.0    |                              |
| 0.34-0.36 | AP mine, S-mine, 5cm_grenade, kasapanos 2 kg (2) | | 1.0-5.0 | 2.8-13.9 |                 |
| 0.39-0.59 | mortar50.eng, n73at, m24x5, rpg40, grenade_at.pattern, hohlladung, mortar60.us, m24 | | | |   |
| 0.41   | reactive/goliath                        | 100   | 30    | 72.7    | owner 47 (exception, D5)     |
| 1.77   | explosive/dynamite_ladung               | 3     | 30    | 17.0    |                              |
| 2.06-2.44 | bullet37_fin, 37_ita, 40_hun         | 0.07-0.1 | 3.6 | 1.5-1.7 | fg values on 37-40 mm   |
| 2.25   | bullet150.gers.heat                     | 2     | 18    | 8.0     |                              |
| 2.50   | type3at.grenade                         | 0.85  | 16    | 6.4     |                              |
| 3.2-4.5 | bullet25_fra, 20x105b_hun              | 0.02-0.04 | 3.6 | 0.8-1.1 | autocannon on fg       |
| 3.61   | dynamite_clockwork, mine_antitank_jap   | 2     | 50    | 13.9    |                              |

--------------------------------------------------------------------------------------------

## 7. AP bursters: how class tags turn into internal damage (v2 2026-11-29: shell_big_no_filler BUILT)

- After a pierce, the tank's interaction file picks the block by the shell's class tag. Each class
  is its own `("damage_process_pierce" staff(<tag>) ...)` block (tank.inc:122). The block rolls
  each outcome: internal damage, crew bail, ammo fire, body / turret destroy. The burster acts only
  through which tag the shell carries.
- Built 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"; part `nofiller`,
  loose tree, not run in the game [T]): the class tag `shell_big_no_filler` for 85-105 mm solid shot.

How the odds are derived. The mod's own rule, read off its 8 existing no-filler blocks [V]:
- no-filler = the filled block of the same class times the step of that file;
- the big class holds the 75-76 step (shell_medium_no_filler / shell_medium) per entry;
- a step above 1 counts as 1, and an entry with no medium value keeps the big value;
- turret tear is 0, as in all 8 existing no-filler blocks.
- Why not continue the trend? From 50-57 to 75-76 the step moves toward 1 (internal 0.67 -> 0.90
  on the medium tank). Continuing it would make the big no-filler equal to the filled class, so
  the big class holds the last step.

Medium tank (tank_medium.inc), filled | no filler | ratio:

| class              | internal          | crew bail         | ammo fire (body)  | body destroy       | fuel leak         | safety counter |
|--------------------|-------------------|-------------------|-------------------|--------------------|-------------------|----------------|
| 50-57 (small)      | 0.30 / 0.20 0.67  | 0.50 / 0.35 0.70  | 0.10 / 0.05 0.50  | 0 / 0 -            | 0.50 / 0.20 0.40  | 4 / 3          |
| 75-76 (medium)     | 0.50 / 0.45 0.90  | 0.60 / 0.55 0.92  | 0.13 / 0.10 0.77  | 0.10 / 0.05 0.50   | 0.70 / 0.50 0.71  | 5 / 4          |
| 85-105 (big), new  | 0.75 / 0.68 0.90  | 0.75 / 0.69 0.92  | 0.18 / 0.14 0.77  | 0.15 / 0.075 0.50  | 0.90 / 0.64 0.71  | 7 / 6          |

The other three files follow the same rule. Their full blocks are in tank_armoredcar / light /
heavy.inc, and the list is in E:\arsenal-tmp\wave1\nofiller\odds_big_nf.json.
- On light tanks and armoured cars the medium step also halves the track and turret-brake odds,
  so the big block does too. For example, the armoured-car front / back track goes 1 -> 0.5.

Where each tag is routed (every reader of the class tags in resource/set) [V]:

| reader                                   | small_nf | medium_nf | big_nf (new) | big_nf behaves like             |
|------------------------------------------|----------|-----------|--------------|---------------------------------|
| tank/tank_*.inc pierce blocks (4 files)  | 248      | 431       | 678          | own odds (table above)          |
| tank/safeties/penetration_safety.inc     | 114      | 198       | 310          | counter step 6 (shell_big 7)    |
| generic.inc metal hit (effect + c4 blast)| 87       | 99        | 108          | shell_big hit, c4 1 r0 4 r1 6   |
| cannon.inc turret tear (5 bones)         | -        | -         | 150-174      | shell_big, rand 0.3             |
| tank.inc cut_shield_part (hull / turret / shield) | - | -      | 631, 640, 664| shell_big                       |
| new/tank_sounds_year.inc on pierce       | -        | -         | 111          | shell_big, body break           |

- The small and medium classes have no reader in the last three rows because those rows read
  only shell_big and up, so no-filler and filled are treated the same there.
- The new tag mirrors that: wherever shell_big is read for size, shell_big_no_filler reads the
  same. No tag falls through to no branch.
- set/target/ammo.set reads only "shell_big fg" / "shell_big heat" (AI target choice for HE and
  HEAT), so AP shot is not affected. properties/ and script/ read no class tags.

Rounds: every AP file that carried shell_big, settled by the reference order. 13 files: 2 changed,
11 filled.

| file                       | round                            | filler kg   | source                                          | tag before | tag after        |
|----------------------------|----------------------------------|-------------|-------------------------------------------------|------------|------------------|
| bullet88.eng.ap            | QF 25-pdr AP shot                | none        | GoH base gun/88mm_qf25_mk1 shell(ap) filler(0) [V] | shell_big | shell_big_no_filler |
| bullet94.eng.ap            | QF 3.7-inch AP shot              | none        | GoH base gun/94mm_qf3_7_aa shell(ap) filler(0) [V] | shell_big | shell_big_no_filler |
| bullet94.eng.apcbc         | QF 3.7-inch APCBC                | unconfirmed | no mod or GoH APCBC for the gun; GoH's other 3.7 AP is APHE 0.254 kg; web gave no answer | shell_big | shell_big (unconfirmed) |
| bullet90_ita.ap            | 90/53 AP                         | 0.180       | GoH workshop 2537987794 ita.pak gun/90mm_m90_53 apcbc filler(180) [V] | shell_big | shell_big |
| bullet90.us / usl.apcbc    | 90 mm M82 APC                    | 0.102       | GoH workshop 2537987794 usaf.pak gun/90mm_us-m3 filler(102) [V] | shell_big | shell_big |
| bullet88.ger / gerl.apcbc  | 8.8 cm Pzgr 39 / 39-43           | 0.102 [I]   | GoH filler audits (filler/guns-large)           | shell_big  | shell_big        |
| bullet88.jap.aphe          | 88 mm Type 99 AA APHE            | filled [I]  | APHE by name                                    | shell_big  | shell_big        |
| bullet85.rus.aphe / aphebc | 85 mm BR-365 / BR-365K           | 0.065 / 0.160 | GoH base gun/85mm_zis53 [V]                   | shell_big  | shell_big        |
| bullet100.rus.aphe / aphebc| 100 mm BR-412 / 412B             | 0.088       | GoH base gun/100mm_d10c [V]                     | shell_big  | shell_big        |
| bullet105.ger.apc          | 10.5 cm Pzgr                     | 0.230       | GoH base gun/105mm_sk18 / lefh18 aphe filler(230) [V] | shell_big | shell_big  |
| bullet105.japl.aphe        | 105 mm APHE                      | filled [I]  | APHE by name                                    | shell_big  | shell_big        |

- Not in this class: sub-calibre rounds keep their *_apcr tags. The 122-155 mm AP rounds are the
  verybig / maximum classes (152.rus.ap still to check [T]). The British 76 / 77 mm shot already
  carried shell_medium_no_filler [V].
- v1 proposed shell_verybig_no_filler and shell_maximum_no_filler for later. They are not built:
  no solid shot is confirmed in those classes.
- The 94.eng.apcbc stays filled until a source settles it. British "shot" (as opposed to "shell")
  points to solid [I], but no file or page here confirms it.

--------------------------------------------------------------------------------------------

## 8. Order of implementation

| # | step                                                                           | needs       |
|---|--------------------------------------------------------------------------------|-------------|
| 1 | blastscale tool, check only, rules seed from rules.tsv                         | tools repo  |
| 2 | fixed points as tagged literals; parts.inc:49 350 -> 15 (W5); step tables 3.2  | 1           |
| 3 | ladder: W1 default 2.5 -> 8, W3 sandbags, W4 ruin, W2 classes, brick 6.5       | 2           |
| 4 | profile apply: shells, mortars, rockets (the middle tiers first)               | 1, values part |
| 5 | profile apply: charges, mines, grenades, HEAT; exceptions rows                 | 4           |
| 6 | armor_open_top group and vol_open_top on the units of 4.3                      | 2, 4        |
| 7 | E_PERF layer and subsystem thresholds (5.3)                                    | 4, 6        |
| 8 | tail ring and its chance gate (5.2)                                            | 4           |
| 9 | AP no_filler tags above 76 mm                                                  | none        |

What each step changes for the player:

1. Nothing in game. The modder gets one table of filler, kind and radius per shell and a check that
   fails when a file drifts.
2. Construction parts that never broke from blast now break from a 150 mm contact. The steps in
   fortify and blast safety follow the shells they name.
3. Concrete walls stop taking damage from grenades. Fabric, barrels and fences break at sane
   distances in material order.
4. Soldiers die at the same distance from 75-105 mm; heavy guns kill 16-25 % closer. 47-57 mm HE
   kills farther, 20-25 mm less; big shells reach tank roofs and tracks a little farther.
5. Dynamite and satchels stop killing at 12-17 m (now about 5 m); Teller and S-mines hit harder.
   HEAT grenades lose their oversized blast.
6. Open-top tank destroyers and SPGs lose crew to near misses and air bursts. Their plates are
   unchanged against direct fire.
7. Heavy shells hole halftracks and armoured cars at short range; any shell breaks tank optics and
   external fuel. Tank hulls are untouched.
8. Rare lucky kills just beyond the kill radius. The cost is one layer per burst.
9. 25-pdr and 3.7 inch AP shot do a little less inside a tank. Nothing else changes.

--------------------------------------------------------------------------------------------

## 9. Test list for the blast range (map: E:\RobZ Realism\robz blast test range\)

| # | set-up                                                            | expect (new)                    | tag |
|---|-------------------------------------------------------------------|---------------------------------|-----|
| 1 | soldier rings at 2-26 m, 75 / 105 / 155 / 203 mm ground burst      | killP 6.8 / 8.8 / 15.1 / 19.7 m | [T] |
| 2 | 47 vs 57 vs 37 mm on the same ring                                 | 4.6 / 5.0 / 3.3 m               | [T] |
| 3 | shells at 0.29 / 0.31, 1.49 / 1.51 kg (fixture ammo)               | no jump across the seam         | [T] |
| 4 | brick, concrete, sandbag, wood, glass panels at 0.5 m steps        | table 4.2                       | [T] |
| 5 | LT / MT / HT parked, burst at the roof line, 1-10 m                | LT 3.8 / MT 1.4 / HT - (105)    | [T] |
| 6 | open-top SPG vs closed tank, same 105 mm air burst 3 m above       | SPG crew hit, tank crew not     | [T] |
| 7 | halftrack side at 3 / 6 / 10 m from 155 mm                         | side part damage 0.31 per burst | [T] |
| 8 | tank optics and fuel drum at 5 m from 75 mm                        | broken in one burst             | [T] |
| 9 | 2 kg dynamite, soldiers 2-12 m                                     | kill to about 5 m               | [T] |
| 10 | 100 bursts of 105 mm at a 12-14 m ring with the tail ring          | a few kills, no armour damage   | [T] |
| 11 | 8-player MP replay of test 10                                       | no out-of-sync                  | [T] |
| 12 | 25-pdr AP vs 88 APCBC pierce of a Pz IV, 50 shots each             | internal 0.68 vs 0.75 (built)   | [T] |

--------------------------------------------------------------------------------------------

## 10. Owner decisions (v2 2026-11-29)

| #  | question                                                    | status after the third answers                       |
|----|-------------------------------------------------------------|------------------------------------------------------|
| D1 | Kill radius: cube of filler or something else?              | ANSWERED: blast on the cube of filler, kill radius from metal (12.1, 12.2) |
| D2 | Big shells reach tank roofs farther?                        | ANSWERED no: direct hits only, miss table (12.3); subsystems up (12.5) |
| D3 | Bare charges on the curve?                                  | ANSWERED yes (2 kg dynamite 3.5 m)                   |
| D4 | Tail ring: artillery only or every HE?                      | ANSWERED: all cannons, reach from r_k (12.8)         |
| D5 | Goliath 47 or the curve?                                    | OPEN: model and K not sound; keep 47 until the model is picked (12.6) |
| D6 | Open-top crew roll values (30 % wound at E > 1.5, kill at E > 4)? | not answered; recommend yes, test 6 first [T]  |
| D7 | Perforation of the thinnest armour                          | ANSWERED: ladder 3-14.5 mm, perf layer for every HE (12.4) |
| D8 | Brick and sandbag thresholds                                | RE-DERIVED: T 6 -> 10.5 (was 6.5 in v1) [T] (12.4)    |
| D9 | Big solid shot                                              | ANSWERED "add it": shell_big_no_filler BUILT 2026-11-29 (section 7) [T] |
> superseded by section 13.3 for D8: brick 12 / 45, sandbag 10.5 / 45 (owner 14.4).

New questions from v2:

| #   | question                                                                              | recommend |
|-----|---------------------------------------------------------------------------------------|-----------|
| D10 | Source of the miss-distance table (it could not be found)?                            | owner names it |
| D11 | The kill-radius exponent 0.44 keeps the roster; the real data say 0.24. Keep the roster?  | 0.44 |
| D12 | Fill projectile mass for the 40 rows of 12.2 (GoH masses where they exist)?           | yes, before the tool runs |
| D13 | Part `values` anchor blocks to the v2 core and ring cap?                              | yes |
> superseded by section 13: D10 by 13.3 (owner: "us tests in cold war"), D11 by 13.1 (exponent 0.35).

--------------------------------------------------------------------------------------------

## 12. Version 2: the owner's third answers (v2 2026-11-29)

Scripts: `profile2.js` (layers), `step2v2.js` (fit, roster, hard targets, ladder -> step2v2.txt,
step2v2.tsv), `subsys2.js` (subsystems, bunker, Goliath -> subsys2.txt). Everything is computed on
the engine model of robz-blast-structure.md. Not run in the game.

### 12.1 How Gates of Hell derives fragments (D1) [V]

File: GoH `set/blast.inc` (copy read: E:\arsenal-tmp\filler\guns-large\goh\set\blast.inc, 296 lines).

- Eight macros `he_level_1`..`he_level_8` (lines 4, 18, 51, 70, 89, 108, 127, 146) plus
  `rocket_level_*` (from line 191). Each takes `%weight` (projectile kg) and `%filler` (kg).
- The outer (fragment) layer has energy 0.55..0.75 + (1 - filler / weight) (lines 30, 63, 82,
  101, 120, 139, 158). A heavier case relative to the charge gives a stronger fragment layer.
- Its area is linear in weight and filler, for example he_level_3 (line 64)
  0.1 W + 5.5 + 0.75 F to 0.11 W + 9 + F; he_level_5 (line 102) 0.03 W + 9 + 0.25 F to 0.029 W + 17 + 0.26 F.
- The blast cores use the filler (l1 weight / 2.5 + 0.9 + filler; l3 weight / 20 + 5 + filler).
- The "scaled system" the owner does not want is the bucket choice: each level has its own
  offsets and slopes, so two shells either side of a level edge jump.

RobZ v2 keeps the idea (fragment reach from case metal, blast from filler) and drops the buckets:
one power law per kind, computed per file by the tool.

### 12.2 Fragment kill radius from metal (D1)

Fit (step2v2.txt):
- exponent free over the 90 shells that have mass: B = 0.441;
- C set so that the 38 fg / fg_medium files keep today's mean kill radius: C = 3.188;
- Q per kind = that kind's mean of today / formula, so every kind keeps its mean.

  r_k = Q_kind x 3.188 x metal^0.441 m        (soldier kill radius = 1.007 r_k)
  > superseded by section 13.1: r_k = Q_kind x 4.24 x metal^0.35 m (owner 15.8).
  > Corrected 2026-11-29, owner: "the amount of metal should make the chance of damage/kill rings larger. The overall
  > kill range was supposed to stay about the same as when filler was just being factored in". The metal figure is the
  > reach of the chance rings, not the kill radius; the blast rework waits for the owner's choice of option
  > (robz-open-items.md N-42).

| kind         | Q    | kind          | Q    |
|--------------|------|---------------|------|
| shell        | 1    | grenade       | 2.42 |
| autocannon   | 2.82 | heat_grenade  | 2.58 |
| mortar       | 1.29 | at_grenade    | 2.58 |
| rocket       | 1.8  | mine          | 1.6  |
| heat         | 0.9  | charge        | 0 (blast only, D3) |

Q above 1 means the kind kills farther per kg of metal than a shell (thin cases break into more
small fragments, autocannon and grenades burst at a man's height). It is a fit, not physics [I].
Real anchors for the exponent: M67 0.24 kg metal 5 m, 105 mm M1 12.6 m, 155 mm M107 18 m give
metal^0.24 on three points (step5.txt), so 0.44 is steeper than the real data but keeps the roster.

Roster (202 generated files, mean ratio v2 / today 1.06, mean absolute change 21 %):
> superseded by section 13.2: the v2 column is the 0.441 curve; the 0.35 figures are in 13.2.

| file (today -> v2, m)        | today | v1    | v2    |
|------------------------------|-------|-------|-------|
| 37 mm ger fg                 | 3.27  | 3.34  | 2.53  |
| 50 mm ger fg                 | 3.49  | 4.35  | 4.07  |
| 75 mm ger fg                 | 5.97  | 6.75  | 6.59  |
| 105 mm ger fg                | 10.84 | 8.82  | 10.12 |
| 150 mm ger fg                | 16.02 | 12.87 | 16.17 |
| 155 mm us fg                 | 17.91 | 15.05 | 15.62 |
| 203 mm                       | 24.21 | 19.69 | 22.73 |
| Nebelwerfer 15 cm            | 30.08 | 26.27 | 21.17 |
| Sturmtiger                   | 54.10 | 39.61 | 45.22 |
| 60 cm Karl                   | 94.09 | 52.38 | 89.26 |
| F1 grenade                   | 6.12  | 4.49  | 5.92  |
| M24 grenade                  | 3.36  | 4.34  | 4.21  |
| dynamite 2 kg (bare, D3)     | 12.05 | 4.97  | 3.47  |

Files moving by more than 15 %: 100 of 202 (shell 48 / 100, rocket 12 / 14, mortar 9 / 17,
heat 7 / 28, charge 8 / 9, mine 4 / 4, grenade 6 / 16, heat_grenade 3 / 7, at_grenade 2 / 5,
autocannon 1 / 2). Full list in step2v2.txt. Largest:

| change | file                                  | why                                              |
|--------|---------------------------------------|--------------------------------------------------|
| +212 % | shell/bullet305.ammo                  | no mass; metal guessed 400 kg [I]                |
| +157 % | explosive/antitank.mine               | no mass; 5.5 kg metal guessed [I]                |
| +90 %  | reactive/nebel42.ammo                 | 21 cm rocket, 30 kg metal, tier gave 13.6 m      |
| +85 %  | explosive/s_mine.antipersonnel.mine   | preformed balls, mine Q                          |
| -77 %  | explosive/dynamite_ladung             | bare charge, blast only (D3)                     |
| +70 %  | shell/bullet76.us.fg.ammo             | 5.3 kg metal sat on fg_minimum (3.9 m)           |
| +56 %  | shell/bullet57.fg / 57.rus.fg         | 57 mm had the 37 mm tier                         |
| -47 %  | shell/bullet37_fin / 37_ita .fg       | 37 mm with the 47 mm tier                        |

Rows with no projectile mass (metal = filler x a per-kind ratio [I] until filled): 40.
- Japanese: 57 / 75 / 75s / 88 / 105 / 105l / 120 fg, 57 / 75s / 105 / 120 heat.
- Others: 90_ita fg, 120.fg, 305, 20x105b_hun, 25_fra.
- Mortars: mortar90, mortar120.rus.hefg, mortar150.
- HEAT: 37.ger (Stielgranate), 95.eng, 105_hun, 150.gers, 152.rusl.
- Rifle grenades: k98, m1garand, rifle_grenade, 5cm_grenade.
- Grenades: grenade_ap.pattern, grenade_at.pattern, breda42at.
- Charges and mines: dynamite, dynamite_clockwork, satchel, kasapanos (3 files), goliath,
  antitank.mine, mine_antitank_jap.
- Doubtful masses: dynamite_ladung (metal 0.75, a bundle), hohlladung (1.5), the S-mine (3.0:
  it is the whole mine, not the 360 balls) [I].

### 12.3 Hard targets: direct hits only (D2)

Source of the owner's table: not found. A web search for the Mk 82 / Mk 84 vs T-54 / ZIL-157 /
ZSU-57-2 figures found no match. It reads like a declassified US Air Force or Navy weapons-effects
study. The JMEM terms it uses are standard:
> superseded by section 13.3: the owner's source is US tests in the Cold War (15.7).
- K-kill: the vehicle is destroyed;
- M-kill: it can no longer move;
- effective miss distance: the burst distance that gives the kill.
To confirm with the owner [I].

Scaled distance Z = R / filler^(1/3): Mk 82 (87 kg) and Mk 84 (429 kg), m and m/kg^(1/3):

| target class            | Mk 82 real | Z    | Mk 84 real | Z    | game criterion (v2)          |
|-------------------------|------------|------|------------|------|------------------------------|
| tank K-kill (T-54)      | 0.7        | 0.16 | 1.7        | 0.23 | safety E >= 24 at the hull   |
| tank M-kill (T-54)      | 1.3        | 0.29 | 3.1        | 0.41 | track M one hit (18 / 22.5)  |
| APC / ZSU-57-2 K-kill   | 1.1        | 0.25 | 2.7        | 0.36 | safety E >= 8.5 / BTR 6 / 20 |
| bunker (3 ft concrete)  | 1.8-2.7    | 0.51 | 4.8        | 0.64 | bunker rung 16 / 60          |
| truck (ZIL-157)         | 2.8        | 0.63 | 7.6        | 1.01 | car.inc body E > 2           |
> superseded by section 13.3: bunkers split into field bunker 16/60, pillbox 35/300, embrasure 10.5/30.

The same criteria against v1 and v2, m:

| target class   | Mk 82 v1 | Mk 82 v2 | Mk 84 v1 | Mk 84 v2 | 105 mm v1/v2 | 155 mm v1/v2 | 203 mm v1/v2 |
|----------------|----------|----------|----------|----------|--------------|--------------|--------------|
| tank K-kill    | 6.62     | 0.78     | 21.37    | 1.79     | - / -        | - / -        | - / -        |
| tank M-kill    | 16.29    | 1.31     | 28.95    | 2.32     | 2.78 / 0.18  | 5.98 / 0.46  | 8.37 / 0.66  |
| APC            | 14.73    | 1.20     | 27.40    | 2.22     | - / -        | 4.43 / 0.32  | 6.81 / 0.53  |
| bunker 1 hit   | 13.37    | 1.20     | 26.04    | 2.22     | 0.92 / -     | 3.56 / 0.32  | 5.45 / 0.53  |
| truck          | 17.26    | 5.44     | 29.93    | 9.26     | 3.75 / 1.36  | 6.95 / 2.33  | 9.34 / 3.05  |

Real distances scaled to shells by the fitted power laws (r ~ W^0.55 for K / M / APC), m:
- 105 mm: K 0.07, M 0.14, APC 0.10, truck 0.21.
- 155 mm: K 0.17, M 0.33, APC 0.26, truck 0.58.
So the owner is right: armour needs a direct hit, and v2 gives it. A 155 mm reaches a T-54 track
at 0.46 m and no medium tank KO at any distance (contact E 14.8 < 24). The light-tank and
armoured-car KO at E >= 14 stays a contact event.

How the fixed points are set:
- tank K-kill: blast_safety keeps its steps (part `safety` repairs the script). v2 only moves the
  energy: the core falls to zero at 0.325 s_b, so E 24 sits at about 0.16 s_b, which is the
  table's Z for K-kill.
- M-kill: the track rung keeps 18 / 22.5; only the core passes it, at 0.30 s_b (table 0.29).
- APC: the BTR body keeps 6 / 20. The ring is capped at E 3.5 (A 17.5) so one ring hit is 0.9
  of the body. The safety step E 8.5 decides, at 0.27 s_b (table 0.25).
- Truck: the ring breaks the body (E 2) out to 1.23 s_b, about twice the table's 0.63. The rest
  of the truck table is fragment damage. Keep it, because trucks are also hit by the kill layer [I].
- Bunker: no two-layer model fits it alone, because the bunker dies farther out than an APC but
  must not die from the ring of every shell. Proposal: bunker rung 16 / 60. The core kills it in
  one hit to 0.27 s_b. The ring passes it to 0.65 s_b with 0.29 of the bunker per burst (Mk 82
  2.86 m, Mk 84 4.87 m against 2.25 / 4.8 real), so about four near bursts or one close one [I].
- blast_safety itself: see robz-blast-safety-suggestions.md (part `safety`), which has the same
  scaled table per shell in its section 3. Its design B+ should key on the v2 contact energies.
- Part `values`: its 40 / 18 anchor blocks (Sturmtiger, 28-30 cm rockets, Karl) carry an 18-24
  ring 7-20 m wide, which reaches tank roofs 10-20 x beyond the scaled miss distances. Those blocks
  should take the v2 core (to 0.325 s_b) and the ring cap of 3.5.

### 12.4 Thin armour: perforation down to the smallest shells (D7)

Basis [I], the model of step5 (section 5.3):
- start speed from Gurney, v0 = 2440 sqrt((C/M) / (1 + 0.5 C/M));
- drag decay with Cd 1;
- large-fragment mass 4.5 metal^0.65 g;
- plate law t = 8 (g / 10)^(1/3) (V / 1000)^1.3 mm, set at one point (10 g at 1000 m/s = 8 mm).
These are estimates, not test data. The trend matches the published rules of thumb: 105-155 mm
fragments go through 6-13 mm near the burst and 4-9 mm at 40 m, and hand grenades through only a
few mm.

Perforation of the large fragment, mm:

| item (filler / metal kg)  | 2 m  | 5 m  | 10 m | 20 m | 40 m |
|---------------------------|------|------|------|------|------|
| M24 grenade (0.165 / 0.25)| 8.6  | 7.8  | 6.6  | 4.8  | 2.5  |
| F1 grenade (0.06 / 0.54)  | 3.7  | 3.4  | 3.0  | 2.3  | 1.3  |
| 20 mm (0.01 / 0.1)        | 2.4  | 2.1  | 1.7  | 1.2  | 0.5  |
| 37 mm (0.075 / 0.585)     | 4.2  | 3.8  | 3.4  | 2.6  | 1.5  |
| 50 mm (0.166 / 1.6)       | 4.6  | 4.3  | 3.9  | 3.1  | 2.0  |
| 75 mm (0.619 / 5.12)      | 6.6  | 6.2  | 5.7  | 4.8  | 3.4  |
| 81 mm mortar (0.5 / 2.8)  | 7.3  | 6.8  | 6.2  | 5.1  | 3.5  |
| 105 mm (1.38 / 13.5)      | 7.3  | 7.1  | 6.6  | 5.7  | 4.4  |
| 150 mm (4.29 / 39.1)      | 9.7  | 9.4  | 8.9  | 8.0  | 6.4  |
| 155 mm (6.86 / 36.1)      | 13.3 | 12.9 | 12.2 | 10.9 | 8.7  |
| 203 mm (15.36 / 84.6)     | 15.7 | 15.2 | 14.5 | 13.3 | 11.0 |

The M24 figure is too high: its head is thin sheet with few heavy pieces, and the model does not
know that. Cap offensive grenades (metal / filler under 2) at the F1 line [I].

Ladder (armour units A = 5E; T = 0.625 x mm, D about 2 T):

| rung    | T     | D  | stands for                                                     |
|---------|-------|----|----------------------------------------------------------------|
| 3 mm    | 1.9   | 6  | truck cab and body sheet, motorcycle (car body today 5 / 10)   |
| 5 mm    | 3.25  | 8  | gun shields, open-top plates, armoured truck sides             |
| 6 mm    | 3.75  | 10 | Bren / Universal carrier, light carriers, M3 half-track sides  |
| 8 mm    | 5.0   | 12 | SdKfz 251 / 250 sides, armoured car sides                      |
| 10 mm   | 6.25  | 16 | armoured car fronts, light tank roofs of open tops             |
| 14.5 mm | 9.06  | 22 | 251 front, heavy armoured cars                                 |

Distance (m) at which one burst does at least 1/3 of the part, v2 fragment layers only:

| item        | 3 mm  | 5 mm  | 6 mm  | 8 mm  | 10 mm | 14.5 mm |
|-------------|-------|-------|-------|-------|-------|---------|
| M24 grenade | 4.40  | 1.70  | 1.30  | 0.35  | -     | -       |
| F1 grenade  | 6.15  | -     | -     | -     | -     | -       |
| 20 mm       | 3.40  | -     | -     | -     | -     | -       |
| 37 mm       | 2.65  | -     | -     | -     | -     | -       |
| 50 mm       | 4.10  | -     | -     | -     | -     | -       |
| 75 mm       | 6.85  | 1.40  | 0.65  | -     | -     | -       |
| 81 mm mortar| 6.80  | 1.90  | 1.20  | -     | -     | -       |
| 105 mm      | 10.55 | 3.00  | 1.90  | -     | -     | -       |
| 150 mm      | 16.90 | 7.50  | 6.20  | 2.90  | -     | -       |
| 155 mm      | 16.30 | 9.45  | 8.55  | 6.25  | 3.90  | -       |
| 203 mm      | 23.75 | 15.10 | 13.95 | 11.05 | 8.20  | 1.75    |

The ring (E 3.5, A 17.5) also passes every rung inside 0.5-0.65 s_b. That is the blast of a near
burst, not fragments, and it is correct for thin plates.

Limits of the engine:
- Any layer with A >= 3 also has E >= 0.6 and kills soldiers (E > 0.59). So plate perforation
  cannot reach past the soldier kill radius; the perf layer stops at r_k. Real fragments
  perforate 3-6 mm well beyond the lethal radius for men in the open, and the game will
  under-show that.
- The perf energy is capped at E 2 (A 10, 16 mm). Tank hulls stay safe:
  - light-tank roof rung 10 -> 10.5;
  - medium and heavy roofs (22 / 45) and tracks (15-20) are already above the cap;
  - only the ring and the core of a near burst reach them, as in 12.3.

Brick and sandbag (D8, re-derived after D7):
> superseded by section 13.3: brick 12 / 45, sandbag 10.5 / 45 (owner 14.4).
- The perf layer passes A 6-10 for 105 mm and up, so with today's brick and sandbag thresholds
  (6) the fragments would chip houses out to 10-23 m.
- Raise brick to T 10.5 / D 15 and sandbag to T 10.5 / D 25. Fragments then leave buildings
  alone, and the ring (A 17.5) still breaks houses at about 0.74 s_b as before [T].

### 12.5 Subsystems from fragments (D2)

Low rungs on the external parts only. The volumes must exist as separate parts in each tank
model; which models have them is [T]. Distance (m) at which one burst breaks the part:

| part                     | T    | D    | 37 mm | 75 mm | 105 mm | 150 mm | 155 mm | 203 mm | layer           |
|--------------------------|------|------|-------|-------|--------|--------|--------|--------|-----------------|
| optics, periscope        | 1.9  | 6    | 0.8   | 2.0   | 3.7    | 8.4    | 10.1   | 15.9   | kill + perf     |
| antenna                  | 1.9  | 3    | 2.5   | 6.5   | 10.1   | 16.1   | 15.6   | 22.7   | kill            |
| external fuel, stowage   | 1.9  | 6    | 0.8   | 2.0   | 3.7    | 8.4    | 10.1   | 15.9   | kill + perf     |
| radiator, grille         | 3.25 | 6    | 0.3   | 1.4   | 2.1    | 3.0    | 4.4    | 8.7    | ring, perf      |
| road wheel (rubber)      | 3.75 | 8    | 0.2   | 1.2   | 1.9    | 2.9    | 3.4    | 4.5    | ring + perf     |
| gun barrel (external)    | 6.25 | 12   | 0.1   | 0.9   | 1.2    | 1.7    | 3.0    | 3.9    | ring, perf      |
| track link (unchanged)   | 18   | 22.5 | -     | -     | 0.2    | 0.3    | 0.4    | 0.7    | core            |

Real basis [I]:
- Periscope heads, sights, antennas and jerrycans are unarmoured or 1-3 mm. Accounts of German
  and Soviet tank crews under artillery name lost vision blocks, aerials and stowage first.
- Radiator grilles and road-wheel rubber are the next weak parts.
- A barrel holed by fragments can no longer fire safely.
- A broken track needs the near burst of a heavy shell, which matches the M-kill row of 12.3.
Each burst does partial damage below these distances, so repeated fire wears the parts down. That
is the "more present" damage the owner asked for.

### 12.6 Goliath (D5)

- The unit is `sdkfz303`, "SdKfz 303 'Goliath'" (localization/desc/vanilla/entity.inc), sold in
  the 42 / 43 / 44 / 45 sets (set/multiplayer/units/ger/vehicles_4x.set) [V]. Its charge is
  reactive/goliath.ammo, 100 kg [V].
- Real charges [I, from memory, not checked online]:
  - SdKfz 302 (electric, 1942-44): 60 kg;
  - SdKfz 303a (petrol, from 1944): 75 kg, the most-built petrol model;
  - SdKfz 303b (late 1944): 100 kg.
  So 100 kg is the 303b, a late model, and the mod sells it from 1942.
- K for a charge in a thin steel box:
  - the hull is a few mm of sheet, so the Fano case loss is small (case factor near 1);
  - the burst is on the ground, so reflection gives about x1.8;
  - the effective K is 1.8-2 for blast, and 3 only if the mod's bare-charge K (which includes
    contact) applies.

  | model          | K 1.8 | K 2  | K 3  | soldier kill (K 2) |
  |----------------|-------|------|------|--------------------|
  | 302, 60 kg     | 51.7  | 53.6 | 61.3 | 9.4 m              |
  | 303a, 75 kg    | 55.7  | 57.7 | 66.0 | 10.1 m             |
  | 303b, 100 kg   | 61.3  | 63.5 | 72.7 | 11.2 m             |

- Verdict: neither input is sound enough. The model is ambiguous (the name says 303, the charge
  says 303b, the years say 302 for 1942-43), and K is between 1.8 and 3. Keep the owner's 47 until
  he picks the model. Then use the curve with K 2: 57.7 for a 303a, 63.5 for a 303b [I]. With v2
  the radius matters more than the core: the core reaches 1.7-1.9 m and the ring 11.7-12.9 m.

### 12.7 Solid shot (D9)

> 2026-11-29: built as proposed, with the odds derived from the mod's own steps; see section 7 for
> the odds, the routing lines and the table of rounds. The text below is the finding that led to it.

What exists [V]:
- Tags `shell_small_no_filler` (50-57 mm) and `shell_medium_no_filler` (75-76 mm) are routed in
  interaction_entity/generic.inc:87, 99 (hit effect), tank/safeties/penetration_safety.inc:114,
  198, and the pierce blocks of tank_light / medium / heavy / armoredcar.inc:248, 431.
- Against the filled tag they lower the odds by about 10 % (medium tank: internal 0.50 -> 0.45,
  crew bail 0.60 -> 0.55, ammo fire 0.13 -> 0.10, body destroyed 0.10 -> 0.05).

What does not exist [V]:
- There is no no-filler tag above 76 mm, and no other route to the same effect: no burster check,
  and no "solid" or "shot" tag in penetration_safety.inc (its branches are listed at lines 2-590).
- So these solid shots get the filled `shell_big` odds (medium tank internal 0.75, crew 0.75):
  - bullet88.eng.ap (25-pdr AP shot);
  - bullet94.eng.ap and bullet94.eng.apcbc (3.7-inch AP and APCBC shot);
  - bullet90_ita.ap (filler not checked).
- The British 76 / 77 mm AP and APCBC already carry `shell_medium_no_filler` [V].

Proposal: a new tag `shell_big_no_filler` (85-105 mm solid shot).
- Odds = the `shell_big` row scaled the way medium is: internal and crew x 0.9, fire x 0.75,
  body destroyed x 0.5.
- Add it in the 4 tank_*.inc files, penetration_safety.inc and generic.inc, each before
  `shell_big`, because `else stuff` matches the first tag.
- Then tag the three British files with it.
- Test 12 in section 9 (25-pdr AP against 88 APCBC on a Pz IV) checks it [T].

### 12.8 Tail ring on all cannons (D4)

- The tail layer (E 0.3 from 1.15 r_k to 2 r_k, with the human.inc chance gate) goes on every
  HE with fragments: shells, autocannon, mortars, rockets, grenades.
- Its reach scales with r_k, so a 37 mm tail ends at 5 m and a 155 mm tail at 31 m.
- A 1.5 is below every rung, so it touches soldiers only.
- Canister and buckshot are a separate system (robz-canister-study.md: one carrier per shot with
  chance rings). That is the "real fragment projectile" path if the owner ever wants true far
  fragments; it is not needed for the tail.

### 12.9 Open-top group under v2 (section 4.3) [T]

- The crew bay rung at T 7.5 / D 15 breaks in one burst: 75 mm 0.6 m, 105 mm 0.8, 150 mm 1.2,
  155 mm 1.6, 203 mm 3.6 (ring, plus perf for 155 mm and up).
- The crew is hit through the open roof by the ring to 1.91 s_b (155 mm 3.6 m) and by the kill
  layer to r_k, which is the overpressure vulnerability the owner asked for.
- The roll values of section 4.3 (D6) stand as recommendations [T].

--------------------------------------------------------------------------------------------

## 11. Sources

- Zecevic et al. 2015, DAAAM Scientific Book ch. 20, doi 10.2507/daaam.scibook.2015.20 (lethal
  areas: Peck 2006, Lang 2013, Denel fig. 12; fragment counts).
- TC 3-23.30, Grenades and Pyrotechnic Signals (M67 lethal 5 m, casualty 15 m).
- M107 projectile: 43.2 kg, 6.86 kg TNT, about 1,950 fragments (Jane's via Wikipedia).
- Fano equation and Gurney velocity: Kinney and Graham, Explosive Shocks in Air; Gurney 1943.
- Perforation figures of 5.3 are model estimates [I] (plate law fixed at one point), not test data.
- v2: GoH set/blast.inc (lines cited in 12.1); the owner's bomb miss-distance table (source not found,
  JMEM terms); Goliath charges 60 / 75 / 100 kg from general references [I, not checked online].
- Mod and engine facts: robz-blast-structure.md, robz-blast-units.md, robz-blast-world.md,
  robz-blast-proposals.md; GoH burster grams from the filler audits (goh_weights.tsv).

Not run in the game.

## 13. Version 3: the owner's answers of 2026-11-29 (batch 2)

Written 2026-11-29 (wave 9, notes job). Section 13 wins over sections 0-12 where they differ. The owner's words
are quoted from robz-open-items.md N-27 (letters k, l, s, v, and the 15.9 line) and the stage 1 rules.
Script lines are cited against the 2026-11-29 20:52 snapshot (see robz-safety-redesign-plan.md Part 3 head);
find each place by its handler text. Not run in the game.

| ref  | owner's words                                      | what it changes here                     |
|------|----------------------------------------------------|------------------------------------------|
| 15.8 | "go with 0.35"                                     | the kill-radius exponent (13.1, 13.2)    |
| 14.4 | "yes"                                              | the wall rungs (13.3)                    |
| 14.5 | "yes"                                              | bunkers in three classes (13.3)          |
| 15.7 | "us tests in cold war"                             | the source of the 12.3 miss table (13.3) |
| 15.9 | "move them in to the curve and sjust where needed" | script blast waves onto the curve (13.4) |
| -    | "Add to notes no writing engine work for now."     | no engine step anywhere in this spec     |

### 13.1 Fragment kill radius: exponent 0.35

New rule (replaces the r_k line of section 0 and 12.2):

  r_k = Q_kind x C x metal^0.35 m,   C = 4.24 (the review's constant, taken as given) [I]
  > Corrected 2026-11-29, owner: "the amount of metal should make the chance of damage/kill rings larger. The overall
  > kill range was supposed to stay about the same as when filler was just being factored in". The metal figure is the
  > reach of the chance rings, not the kill radius; the blast rework waits for the owner's choice of option
  > (robz-open-items.md N-42).

C is the figure the review gave with the owner's choice; this note does not refit it. Check on the review's own
example, the 105 mm ger fg (metal 13.52 kg, section 1 seed line :95) [V computed]:
- old: ln 13.52 = 2.6042; x 0.441 = 1.1485; e^1.1485 = 3.153; x 3.188 = 10.05 m (the review's "10.1");
- new: 2.6042 x 0.35 = 0.9115; e^0.9115 = 2.488; x 4.24 = 10.55 m (the review's "10.6").
So C = 4.24 reproduces the review's 105 mm and Karl figures to 0.1 m. Two more rounds worked the same way:
- F1 grenade, metal 0.54 kg, Q 2.42: ln 0.54 = -0.6162; x 0.35 = -0.2157; e^ = 0.806; x 4.24 = 3.42;
  x 2.42 = 8.27 m (old: x 0.441 = -0.2717; e^ = 0.762; x 3.188 x 2.42 = 5.88 m; roster 5.92).
- 60 cm Karl, metal 1881 kg [I, the v2 seed], Q 1: ln 1881 = 7.5396; x 0.35 = 2.6389; e^ = 13.997; x 4.24 =
  59.35 m (old: x 0.441 = 3.325; e^ = 27.80; x 3.188 = 88.6 m; roster 89.26; the review's "89 -> 60").

Where the two curves cross: 4.24 x M^0.35 = 3.188 x M^0.441 at M = (4.24 / 3.188)^(1 / 0.091) = 23.0 kg of
metal. Below 23 kg (everything up to a 150 mm shell) the new radius is LONGER at the same Q; above it shorter.

### 13.2 The table across calibres (grenades, 20 mm and mortars first, as the owner asked)

Q held at the v2 values of 12.2. Metal from the seed (section 1, robz-fragment-inputs.md) [V read]; 20 mm and
the 75 / 150 / 203 mm rows are the v2 inputs as noted [I].

| round                 | metal kg | Q    | v2 r_k (0.441) m | v3 r_k (0.35) m | v3 / v2 | far ring (QF1)        |
|-----------------------|----------|------|------------------|-----------------|---------|-----------------------|
| 20 mm HE (autocannon) | 0.1 [I]  | 2.82 | 3.26             | 5.34            | 1.64    | none (metal < 0.5)    |
| F1 grenade            | 0.54     | 2.42 | 5.88             | 8.27            | 1.41    | one ring              |
| mortar50.fg (50 mm)   | 0.85     | 1.29 | 3.83             | 5.17            | 1.35    | one ring              |
| mortar81.fg (81 mm)   | 2.65     | 1.29 | 6.32             | 7.69            | 1.22    | three rings           |
| mortar120.fg (120 mm) | 13.011   | 1.29 | 12.75            | 13.43           | 1.05    | three rings           |
| 37 mm shell           | 0.585    | 1    | 2.52             | 3.51            | 1.40    | one ring              |
| 75 mm shell           | 5.12     | 1    | 6.55             | 7.51            | 1.15    | three rings           |
| 105 mm ger fg         | 13.52    | 1    | 10.05            | 10.55           | 1.05    | three rings           |
| 150 mm                | 39.11    | 1    | 16.06            | 15.30           | 0.95    | three rings           |
| 203 mm                | 84.6     | 1    | 22.57            | 20.04           | 0.89    | three rings           |
| 60 cm Karl            | 1881 [I] | 1    | 88.62            | 59.35           | 0.67    | three rings, 30 m cap |

What it means [I]: with Q held, small and middle rounds reach farther (20 mm +64 %, F1 +41 %, 81 mm +22 %), big
ones less far (Karl -33 %). The v2 rule set C and each Q so that every kind keeps its mean reach (12.2). If the
blastscale tool refits Q per kind with the new exponent, each kind keeps its mean and only the spread inside a
kind changes: small rounds of a kind a little longer, big ones a little shorter. Which of the two is wanted is
an owner question (Part 4 O6 of the safety plan); the recommendation is the refit. Not run in the game.

### 13.3 Walls and bunkers as decided (14.4, 14.5)

Rungs in armour units (T threshold / D durability). "E to pass" = T / 5 and "E one hit" = D / 5, the ratio of
the 4.1 table [V]. Today = properties/construction_generic.inc as read by the walls job (wave 8) [V].

| class            | today in the data                           | v2 (4.1, 12.4) | v3 (owner) | E to pass | E one hit |
|------------------|---------------------------------------------|----------------|------------|-----------|-----------|
| wood             | fence_wood 5 / 8                            | 5 / 10         | 5 / 20     | 1.0       | 4.0       |
| sandbag          | armor_sandbag 4 / 15                        | 10.5 / 25      | 10.5 / 45  | 2.1       | 9.0       |
| brick            | armor_house_* 6 / 15                        | 10.5 / 15      | 12 / 45    | 2.4       | 9.0       |
| concrete         | armor_medium 2.5 / 15 (roof 2.5 / 10),      | 8 / 25         | 12 / 60    | 2.4       | 12.0      |
|                  | armor_heavy 6 / 20                          |                |            |           |           |
| field bunker     | no class (default armor_medium)             | 16 / 60        | 16 / 60    | 3.2       | 12.0      |
| concrete pillbox | no class                                    | -              | 35 / 300   | 7.0       | 60.0      |
| embrasure part   | no class                                    | -              | 10.5 / 30  | 2.1       | 6.0       |

- They land TOGETHER with the new shell energies (the blastscale write, safety plan Part 4 W10 then W11). On
  today's shells brick at 12 / 45 would never break [owner's reading, I].
- Fixed points of 3.1 that follow: E_BRICK 3 -> 9.0; E_CONCRETE 5 -> 12.0 (sandbag now its own: 9.0);
  E_BUNKER 8 -> 12.0 (field bunker); new E_PILLBOX 60.0 and E_EMBRASURE 6.0 [I, from the ratio].
- The miss table of 12.3 (Mk 82 / Mk 84 against T-54, ZSU-57-2, bunker, ZIL-157) is the owner's figure from US
  tests in the Cold War (15.7); no document is at hand, so it stays [I, owner's source].
- Which models get which bunker class: by folder, to be confirmed by the owner (Part 4 O8):
  entity/new_entity/beton (bunker_01_*, bunker_win_01 / 02, tunnel/*): field bunker or pillbox by model;
  entity/construction/social/fortification (dot_pz_*): pillbox, embrasure parts on the gun opening;
  entity/construction/entourage (dot_sandbags): sandbag. Each with its x/ ruin stages.
- Unchanged: glass 1 / 4, steel (hedgehog_big) 40 / 60; hedgehog 20 / 30 stays as read.

### 13.4 Hand-written big blasts and script blast waves (15.9)

Every `blastwave` with a large c4 in the interaction scripts, as read in the snapshot. Paths are under
set/interaction_entity/. "c4 a r0-r1" = energy, inner and outer radius. Move = onto the v3 curve from the charge
it stands for; keep = leave as it is (muzzle blasts, hit sparks, codes, the joke nuke).

| file:line                      | handler / entity                   | today                              | do        |
|--------------------------------|------------------------------------|------------------------------------|-----------|
| tank.inc :2121                 | armored car `_explosion`           | c4 3 2.5-10                        | move      |
| tank.inc :2251, :2254, :2256   | light tank `_explosion` (+ load)   | c4 5 2.5-10; c4 2 10-20; c4 2 6-12 | move      |
| tank.inc :2397, :2400, :2402   | medium tank `_explosion` (+ load)  | c4 10; c4 2 15-25; c4 2 10-15      | move      |
| tank.inc :2562, :2565, :2567   | heavy tank `_explosion` (+ load)   | c4 15; c4 2 20-30; c4 2 10-20      | move      |
| tank.inc :2762-2764            | sdkfz303 Goliath "explosion"       | c4 30 5-10; c4 15 15-20; c4 1.5    | move      |
|                                |                                    | 25-35                              |           |
| tank.inc :3039, :4174, :4487,  | ot_t34_3, sturmtiger `_explosion`, | c4 5 4-15 each                     | move      |
| :4544, :4580, :4888            | ss-d, churchill_crocodile,         |                                    |           |
|                                | m4a3_zippo, l35lf (flame fuel)     |                                    |           |
| tank.inc :4016-4017            | ha-to `__explosion` (load 50)      | 2 x c4 10 10-25                    | move      |
| tank.inc :4193-4194            | sturmtiger `__explosion` (load 50) | c4 30 8-16; c4 3 20-30             | move      |
| tank.inc :4894-4895            | l35lf `__explosion`                | c4 30 8-16; c4 3 20-30             | move      |
| cannon.inc :776                | mortar fire (muzzle)               | c4 0.6 3-5                         | keep      |
| cannon.inc :1013-1014          | nebelwerfer `__explosion`          | 2 x c4 10 10-25                    | move      |
| car.inc :688                   | katusha                            | c4 20 10-25                        | move      |
| car.inc :746                   | fuel_tank                          | c4 5 4-15                          | move      |
| car.inc :922                   | np_sdkfz251_1w                     | c4 20 10-25                        | move      |
| vehicle.inc :1061-1062         | "explosion_blastwave"              | c4 3 3-8                           | move      |
| explosive.inc :49-50           | kamikaze_bomb                      | c4 25 4-6; c4 1 10-15              | move      |
| explosive.inc :246-247         | rp3_rocket_dropping                | c4 10 1-2.5; c4 1.5 8-16           | move      |
| explosive.inc :270-273         | 240_shell_dropping                 | c4 34 2.5-6.8; 14.5 10.2-17; 1.5   | move      |
|                                |                                    | 26-37; 0.1 50                      |           |
| explosive.inc :296-299         | 155_shell_dropping                 | c4 14 1-2; 2.8 5.5-6; 1.5 13-21;   | move      |
|                                |                                    | 0.1 26                             |           |
| explosive.inc :322-325         | 105_shell_dropping                 | c4 7.5 0.4-0.5; 3.5 4-5; 1.5       | move      |
|                                |                                    | 8-12.5; 0.1 15                     |           |
| explosive.inc :365-367         | mortar_shell_dropping              | c4 3.7 0.1; 1.2 4.1-7.4; 0.1 8.25  | move      |
| explosive.inc :390-391         | 60_mortar_shell_dropping           | c4 1.2 2.5-5.5; 0.1 6.5            | move      |
| explosive.inc :802, :816       | explosive_barrel (+ ground_hit)    | c4 5 4-6; c4 2 4-6                 | move      |
| explosive.inc :839             | balloon                            | c4 10 1-1.5                        | move      |
| construction/special.inc :324  | barrel_fuel effects                | c4 15 6-20                         | move      |
| construction/special.inc :332  | barrel_small                       | c4 7 3-12                          | move      |
| construction/special.inc :339  | barrels_big1                       | c4 5 3-9                           | move      |
| construction/special.inc :346  | fuel_scaled                        | c4 7 5-15                          | move      |
| construction/special.inc :353  | fuel                               | c4 5 3-12                          | move      |
| construction/special.inc :360  | mts-fuel                           | c4 5 3-7                           | move      |
| construction/special.inc :370  | nuke                               | c4 1000000 50-200                  | keep      |
| railway.inc :317               | cistern                            | c4 15 8-12                         | move      |
| railway.inc :383               | tradevan_explosive                 | c4 15 20-30                        | move      |
| new/tank_sounds.inc :68, :187, | np_sdkfz251_16, flammpz38, ot34_2, | c4 5 4-15 each                     | move      |
| :903, :938, :992, :1054, :1077 | pz3_m_flamer, ot-130, wasp, kv8_41 |                                    |           |
| new/tank_sounds.inc :1165      | maus fire gun2 (muzzle)            | c4 0.2 1-1.5                       | keep      |
| human.inc :774                 | kamikaze in "blast_hit_main"       | c4 2 3-4                           | move      |
|                                | (:757)                             |                                    |           |
| dummy.inc :1730                | inventory_box explode_inventory    | 5 ex_arm_sm 3 m .. 1000000         | move rows |
|                                | table                              | train_die 30                       |           |
| generic.inc :95-116            | bullet_hit metal-hit sparks by     | c4 1 (shell_big 4-6)               | keep      |
|                                | class                              |                                    |           |
| dummy.inc :469-702             | canister carrier rings (codes)     | 0.000105-0.000195                  | keep      |

"Where needed" (15.9): a line moves only where it stands for a real charge (fuel, ammunition load, a shell or
bomb, a demolition charge); the cook-off lines of the four tank classes take the load-driven size of safety plan
A2.6 through the curve. The kill rings that the shell-dropping lines add by hand (0.1 c4 outer layers) are
replaced by the far fragment ring of the safety plan A4 where the round has metal. The tank class figures
c4 3 / 5 / 10 / 15 correct the single "c4 5" in safety plan A2.6.

### 13.5 Superseded places (pointer lines added at each)

Section 0 kill line (:28); 3.1 E_BRICK, E_CONCRETE, E_BUNKER (:299, :303, :305); 4.1 rung table (:354); 10 D8
(:683) and D11 (:691); 12.2 rule and roster (:727, :742); 12.3 source (:789) and bunker row (:804); 12.4 brick
and sandbag (:913). Line numbers as before the pointers were added.

Not run in the game.
