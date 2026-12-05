# RobZ Realism: blast safety redesign - plan (hidden wear pool, modules, crew bail, spalling)
Part 2 (owner's answers of 2026-11-29, revised design A1-A9) starts at "# Part 2" near the end of this file.

| item     | value                                                                                        |
|----------|----------------------------------------------------------------------------------------------|
| mod      | RobZ Realism 1.31.0, loose tree `E:\RobZ Realism\robz realism mod 1.31.0`                    |
| date     | 2026-11-29, wave 1 part `safetyplan`                                                         |
| status   | PLAN ONLY. No mod file and no tool changed. Not run in the game.                             |
| builds on| robz-blast-safety-suggestions.md (faults F1-F17, designs A / B+ / C),                         |
|          | robz-blast-redesign-spec.md v2 (sections 0, 10, 12)                                          |
| engine   | C:\dev\as64\src\game (paths below are relative to it)                                        |
| scripts  | E:\arsenal-tmp\wave1\safetyplan\ table.js (bands, table.txt / table25.txt / table28.txt),     |
|          | sets.js (distinct threshold sets -> sets.txt), vols.js (model volumes -> vols.txt)           |
| tags     | [V] read in a file or the engine   [I] inferred   [T] needs a game run   PROPOSAL = a number  |
|          | chosen here, not measured                                                                    |

Owner's words (2026-11-29): the safety system was "designed to handle repeated he hits not killing things and to add
an assumption about armor thickness since I did not know how to calculate it"; wanted: GoH-like energy to health but
hidden and not repairable, fatigue from small rounds too, per-slab wear with semi-localised energy, modules that are
"non repairable as a whole to accurately reflect what would be able to be fixed in the field", a crew that can tell
"it's in a bad spot", spalling aimed at internal modules and crew first, armour fatigue second.


## 0. Summary (one screen)

1. Thickness against filler can be computed. Proposal: a burst in contact defeats a plate of t = c x W^(1/3)
   (W filler kg), c = 28 mm/kg^(1/3). With the v2 contact curve this gives a defeat energy per plate,
   E_def(t) = 5.657 (t/c)^1.5. c = 28 reproduces the owner's Mk 82 AND Mk 84 tank K-kill miss distances on an 80 mm
   side plate (0.70 / 1.71 m against 0.7 / 1.7 m) and fits the one Soviet HE trial read (152 mm HE breached a Panther
   turret). The owner's steps 4 / 5 / 7.5 / 8.5 / 14 / 24 are then plates of 22 / 26 / 34 / 37 / 51 / 73 mm.
2. The engine's own blast armour (threshold thr x t, durability dur x t) already breaks the class-typical plate
   at about E_def (within 15 %) [V numbers, I fit]. What the engine lacks is wear BELOW its threshold, permanence
   (repair wipes the wounds, eActorComponent.cpp:178-186) and effects. The hidden pool fills exactly that gap.
3. Wear bands by r = (defeat mm of the shell) / (slab mm): r < 0.5 nothing structural (fittings and crew shock
   only); 0.5-0.75 light wear by a synced chance; 0.75-1.0 heavy wear plus spall; r >= 1 defeat. PROPOSAL.
4. Pool: one hidden ladder per vehicle HALF (front / back) per component (hull, turret), 10 steps, never repaired.
   On AS64 one small engine change passes the real face to the script and the same data becomes per face.
   > superseded by Part 3, P3.2 item 1: one pool per half (front / rear), not per component (owner 15.1).
5. Thresholds are generated per unit by a tool (`safetygen`, a sister of `blastscale`) from the armour macro
   arguments the mod already has: 285 armoured defs carry 143 distinct mm sets (102-130 distinct rung sets), so
   hand classes cannot hold it; one shared rung table plus spawn tags per unit can.
6. Modules: keep field-repairable what crews and company fitters fixed (track links, road wheels, antenna,
   periscope heads, radio); make permanent (`components X destroy`, never field-repaired, eRepair.cpp:811) what
   needed a workshop: gun barrel / recoil, sight, turret ring, final drive / transmission, engine, torsion-bar
   suspension, hull structure.
7. Crew bail: a "bad spot" score from lost mobility, lost firepower, fire, casualties and structure wear; veterancy
   cannot be read by script (no condition, eIA_If.cpp:189-1161), so it moves only by unit tags or by an AS64 addition.
   > superseded by Part 3, P3.2 item 5: no bail score; bail as RobZ does it today (owner 15.5).
8. Spalling: only on NON-penetrating hits (today the rows also fire on penetrations, F18 below), driven by the same
   r bands; outputs are crew seats and modules near the hit face first, one wear step second.
9. Order: fix the five blocking faults of the old script, build `safetygen`, ship the data-only version (both
   games), then the AS64 face change. Not run in the game; eleven range tests in section 8.
   > superseded by Part 3, P3.2 item 9: no AS64 engine step is planned (owner: no engine work for now).


## 1. The starting frame, checked

| claim told to the owner                                                      | verdict | where |
|------------------------------------------------------------------------------|---------|-------|
| GoH: part health loss (5E - threshold) x modifier, nothing under threshold     | [V] web row; GoH uses it for cars/trucks only, not tanks | gohweb GHDMG-49 (eIA_Actor.cpp:1582-1603 in GoH) |
| AS2 ApplyBlast has the same cutoff                                            | [V] nothing below GetThreshold(); above it damage accumulates as a fraction of durability | entity/eGameEntityArmor.cpp:171-192 |
| AS2 vehicles have no health to drain                                          | [V] parts and wounds only, no vehicle HP | limits DMG-26; eVehiclePart.h:37-69 |
| the engine keeps every blast target with energy above zero                     | [V] targets erased only at energy <= 0 | damage/edamageblastwave.cpp:197-198 |
| so the script sees small blasts                                               | [V] `blast_hit` once per entity (first part reached, :320-329), `{on blast}` once per PART reached (:306-313, :330) | edamageblastwave.cpp:304-330 |
| blast side is front / back only                                               | [V] no bullet in a blast command, side = burst position, x > 0 front | interaction/eIA_If.cpp:922-940; edamageblastwave.cpp:314-317 |
| the engine has the real face                                                  | [V] `target.hit.side = hits[k].material` and the armour test uses it | edamageblastwave.cpp:187, :334-337 |
| scripts have no numbers, only "greater than"                                   | [V] `min_energy` = command value > constant | eIA_If.cpp:392-406 |
| a synced chance roll exists                                                   | [V] `rand` draws in the quant on every machine | eIA_If.cpp:346-363; modweb engine/mplock:6 |
| engine armour wear is localised                                               | [V] wounds are spots with a material damage radius, per part | entity/eGameEntityWound.cpp:272-300 |
| repair removes the engine's wear                                              | [V] part back to working removes the spots of its volumes | entity/eActorComponent.cpp:178-186 |
| c = 22 mm and the bands of the first idea                                     | replaced: c = 28 (section 2), floor 0.5, heavy 0.75 | table28.txt |

New fault found while reading (adds to F1-F17 of the suggestions note):
- F18 [V] `bullet_hit` runs BEFORE the armour test (entity/eBullet.cpp:835 before penetration.Apply at :869), so the
  spall rows of `damage_process_bullet_hit` (tank.inc:724-1290) roll on every hit of their class, penetrating or
  not, while `pierce` (eBullet.cpp:888-890) rolls its own internal damage too. A penetrating 152 mm on a heavy
  front can roll "Internal spalling", crew kills, the 0.3 x 0.75 x 0.7 = 16 % "Knocked out" AND the pierce block.
- F19 [V] the spall "Knocked out" (tank.inc:1111-1130 and copies) is a second non-repairable KO path beside the
  safety ladder, keyed only on the shell class, not on the plate it hit.


## 2. Realistic minimum blast (owner point 1)

### 2.1 What was read and what was not

| source                                                                          | read? | what it gives |
|---------------------------------------------------------------------------------|-------|---------------|
| owner's table "Effective Miss Distances (Feet)", Mk 82 / Mk 84 (brief)           | yes (as given; origin not found, JMEM terms) | K-kill / M-kill / APC distances |
| tankarchives.com 2013-03 "SU/ISU-152 vs German big cats" (transcribes Soviet trials) | yes, second-hand | 152 mm ML-20 HE-frag, direct hit, Panther turret at 1200 m: breach 350 x 370 mm, more breaches in the turret platform and the far side; no crew data |
| tankarchives Tiger I / King Tiger trial posts                                    | search summary only | no HE-only Tiger result found; AP results only |
| Soviet 122 / 152 mm HE trials against Tiger front, NII-48 style reports          | NOT read | the claim "HE cracks plates and bursts welds" stays [I] |
| US / British HE-against-plate firing trials, HESH / squash-head scab data       | NOT read: the web search refused these queries; not worked around | the constant c and the bands rest on the miss table and the one trial |
| contact-charge plate-breach formulas                                             | NOT read (same refusal) | the W^(1/3) form is geometric similitude [I] |

Game data of any game is not used as a source for real effects. GoH appears only as "how GoH does it".

### 2.2 The rule and its fit

- Form: t_def = c x W^(1/3). Basis: Hopkinson similitude (all lengths of a contact burst scale with W^(1/3)) [I].
- c from the owner's table [I]: with the v2 core (flat to 0.03 s_b, zero at 0.325 s_b) the distance at which the
  core still defeats an 80 mm side plate is, for c = 22 / 25 / 28: Mk 82 0.37 / 0.56 / 0.70 m, Mk 84 1.39 / 1.57 /
  1.71 m; the table says 0.7 / 1.7 (T-54 hull side 80 mm). c = 28 fits both bombs.
- Check: 152 mm (6.25 kg) defeats 52 mm at c = 28; the Panther turret side / rear is 45 mm [I which plate the photo
  shows]; consistent for any c >= 24.4.
- The exponent is NOT tested independently: the v2 core is itself cube-root scaled, so the two bombs agreeing
  tests c, not the 1/3. Keep 1/3 until trial data are read [I].

### 2.3 The table (c = 28; r bands: floor 0.5, heavy 0.75; PROPOSAL)

E_def = mod contact energy that defeats the plate; E_floor = least energy that may wear it (r = 0.5, = 0.354 E_def);
E_heavy = start of heavy wear + spall (r = 0.75, = 0.65 E_def). Energies on the v2 contact curve.

| plate mm | filler kg to defeat in contact | E_def | E_floor (any wear) | E_heavy | real shells defeating it in contact (within x1.5) |
|----------|--------------------------------|-------|--------------------|---------|---------------------------------------------------|
|    5     |  0.006                         |  0.43 |  0.15              |  0.28   | 20 mm and up                                      |
|    8     |  0.023                         |  0.86 |  0.31              |  0.56   | 37 mm                                             |
|   10     |  0.046                         |  1.21 |  0.43              |  0.78   | 37 mm                                             |
|   15     |  0.154                         |  2.22 |  0.78              |  1.44   | 50 mm                                             |
|   20     |  0.364                         |  3.42 |  1.21              |  2.22   | 75 mm, 88 mm                                      |
|   30     |  1.23                          |  6.27 |  2.22              |  4.07   | 105 mm, 120 mm mortar, 122 mm                     |
|   45     |  4.15                          | 11.53 |  4.07              |  7.49   | 152 mm, 155 mm                                    |
|   60     |  9.84                          | 17.75 |  6.27              | 11.53   | 203 mm                                            |
|   80     | 23.3                           | 27.32 |  9.66              | 17.75   | 28-30 cm rockets                                  |
|  100     | 45.6                           | 38.18 | 13.50              | 24.80   | Mk 82, Sturmtiger                                 |
|  120     | 78.7                           | 46.53 | 17.75              | 32.60   | Mk 82, Sturmtiger                                 |
|  150     | 154                            | 58.17 | 24.80              | 43.62   | Mk 84                                             |
|  185     | 288                            | 71.74 | 33.97              | 53.80   | Mk 84                                             |

Per shell (filler from the filler audits): defeat mm in contact / thickest plate it can wear at all (r = 0.5):
37 mm 12 / 24, 50 mm 15 / 31, 75 mm 25 / 49, 88 mm 27 / 53, 105 mm 36 / 72, 120 mm mortar 39 / 79, 122 mm 45 / 89,
152 mm 52 / 103, 155 mm 53 / 106, 203 mm 70 / 139, 30 cm rocket 100 / 199, Sturmtiger 140 / 280.
So a Tiger front (100 mm) takes wear from a 152 mm only in contact and only just (r 0.52); a Pz IV side (30 mm) is
defeated by a 105 mm direct hit; a 75 mm never wears a 50 mm plate.

### 2.4 Floors for other things (not plate thickness)

| target                         | least energy that counts            | basis |
|--------------------------------|-------------------------------------|-------|
| external fittings: periscope heads, sights' heads, antenna, stowage, jerrycans | E 0.38 (A 1.9), from fragments too | spec v2 12.5 rungs [I]; owner: subsystems under-represented |
| radiator grille, engine deck louvres | E 0.65 (A 3.25)                  | spec v2 12.5 [I] |
| road wheel rubber, mudguards, skirts | E 0.75 (A 3.75)                  | spec v2 12.5 [I] |
| external gun barrel             | E 1.25 (A 6.25)                     | spec v2 12.5 [I] |
| track link (M-kill)             | E 3.6 to start, 4.5 one hit (18 / 22.5) | spec v2 12.3: Mk 82 M-kill 1.31 m against 1.3 [I] |
| crew shock, closed vehicle      | stun when the hit slab passes its E_floor; long stun at E_heavy | PROPOSAL: shock rides through the plate it hits [I] |
| crew in an open-top bay         | 30 % wound at E 1.5, kill at E 4 (D6)  | spec v2 4.3 / 12.9 [T] |
| hidden structure pool            | E_floor of the slab AND above the ring cap 3.5 unless a direct-hit flag is set (2.5) | section 2.5 |

### 2.5 Why a near miss must not use the contact rule (ring guard)

The thickness law is for a burst touching the plate. A ring layer (capped at E 3.5, spec v2 0) reaches 2.2 s_b; if the
pool took ring energy as "contact", a 20 mm plate (E_floor 1.21) would wear from every 105 mm burst within 2-3 m, far
beyond any real effect. Rule (PROPOSAL): structure wear counts only (a) E above 3.5 (only a core can deliver it), or
(b) a direct-hit flag set for 0.2 s by `bullet_hit` with `stuff "fg"` on that vehicle (the shell struck it, so its
burst is a contact). Plates under 20 mm are left to the engine thin-armour ladder of spec v2 12.4.


## 3. Thresholds computed per unit (owner point 2)

### 3.1 Where the thickness is [V]

- Armour macros: `armor_light / medium / heavy (_advanced, _custom)`, `armor_spa_*` call `armor_tank` with
  body(f s r t), turret(f s r t), engine t(...); left = right = side, bottom = top (properties/tank_unarmed.ext:586-1190;
  limits DMG-06, KEY-16). A nonzero macro side overrides per-volume `{thickness}` (eGameEntityArmor.cpp:89).
- The engine blast test per area: threshold = thr x t, durability = dur x t (A units, A = 5E); light thr 1 dur 1,
  medium 1.1 / 1.5, heavy 1.5 / 2, turret threshold 0.8 t, gun 15 / 3 x gun, track value 15-20 (tank_unarmed.ext).
- Tools: MCP `mow_unit_armor` (plate by plate, from the armour simulator), modweb damage/armor-thickness.

### 3.2 Reconciliation: engine, owner's steps, spec v2, this plan

| plate (class) | engine E to start / to break in one (thr t / 5, dur t / 5) | E_def this plan (c 28) | owner step nearest | spec v2 says |
|---------------|-------------------------------------------------------------|------------------------|--------------------|--------------|
| 20 mm (light) | 4.0 / 4.0                                                    |  3.4                   | >4  (label "50mm") | LT KO E>=14 contact only |
| 30 mm (light) | 6.0 / 6.0                                                    |  6.3                   | >7.5 ("85")        | - |
| 50 mm (medium)| 11.0 / 15.0                                                  | 13.5                   | >14 ("155")        | MT K-kill at E 24 hull |
| 80 mm (medium)| 17.6 / 24.0                                                  | 27.3                   | >24 ("203")        | T-54 side: K-kill table 0.7 m |
| 100 mm (heavy)| 30.0 / 40.0                                                  | 38.2                   | above all steps    | no field shell reaches it |
| 150 mm (heavy)| 45.0 / 60.0                                                  | 58.2                   | -                  | - |

Reading [I]: the engine already defeats the class-typical plate at about E_def; it lacks sub-threshold wear and
permanence. The v2 contact curve and core are kept unchanged (spec v2 0, 12.3); the old flat steps become the
per-slab E_def of the table; spec v2's "K-kill at E 24" becomes "defeat of the hit slab", which is E 24 only for a
~70 mm slab. Track, fittings and thin-armour rungs of spec v2 12.4 / 12.5 are kept as they are.

### 3.3 How a tool makes the thresholds (`safetygen`, sister of `blastscale`)

- Input: every def's armour macro args (body, body2/3, turret, engine) and class; output: a generated include
  `tank/safeties/safety_rungs.inc` (CRLF) plus one spawn line per unit.
- Rungs: one shared ladder of about 16 slab rungs (5, 8, 10, 15, 20, 25, 30, 38, 45, 52, 60, 70, 80, 100, 120, 150 mm).
  Each rung carries four constants: E_floor, E_mid (r 0.62), E_heavy, E_def.
- Per unit: tags set on spawn, e.g. `sr_hf_45` (hull front half rung), `sr_hb_30`, `sr_tf_80`, `sr_tb_45`; the
  script tests `{if tagged "sr_hf_45" {if min_energy 11.53 ...}}` from the shared table. The unit blocks already exist
  per unit in tank.inc (e.g. :2814, :3230) or the def's tags carry them [T which is cleaner].
- Count [V sets.txt]: 285 defs with macro args; 143 distinct mm tuples; 130 distinct tuples on a 10-rung ladder, 102
  on the owner's 7 steps. So hand classes cannot carry it; per-unit tags from one shared table can (4 tags per unit,
  16 x 4 constants).
- Half value (data-only path, PROPOSAL): front half = min(front, side), back half = min(rear, side); roof is used
  only for the open-top group and for mortars tagged as plunging fire [I].


## 4. Where the blast or the hit landed (owner point 3)

### 4.1 What the script is told [V]

| event        | volume | side                                  | energy / value              | other |
|--------------|--------|---------------------------------------|-----------------------------|-------|
| `blast_hit`  | first part reached (nearest), once per entity per blast (edamageblastwave.cpp:320-329) | front/back by position only (eIA_If.cpp:928-940) | E of that volume (`min_energy`) | `stuff` tags of the source (:318-319) |
| `{on blast}` | every part reached, once per part (:306-313, :330) | same                  | E of that volume            | same; lets the script see turret AND hull of one burst |
| `bullet_hit` | volume hit, before the armour test (eBullet.cpp:820-835) | REAL face: value = material, hit_side compares it (eIA_If.cpp:925-927) | no energy, no pierce ratio (value is the face) | stuff tags (calibre classes, fg, no-filler) |
| `pierce`     | volume, only when the shot passed (eBullet.cpp:888-890) | real face        | -                           | the mod sets "penetrated" 0.2 s (tank.inc:134-158) |
| `break_armor`| volume, when an area breaks (eGameEntityArmor.cpp:489-502) | -          | remaining energy            | blast or pierce sender |

Not told: distance, filler, layer, plate thickness, remaining thickness (computed at edamageblastwave.cpp:336 and
not passed), any pierce ratio, crew veterancy.

### 4.2 Paths

| path | what it buys | cost | game |
|------|--------------|------|------|
| D1 data, per component | pools for hull and turret (and engine deck) from `{on blast}`, debounced 0.2 s to the strongest layer | one include, ~200 lines generated | AS2 and AS64 |
| D2 data, per half      | front / back by position on top of D1 (4 pools: hull F/B, turret F/B) | none extra | AS2 and AS64 |
| E1 engine: real face in blasts | `hit_side left/right/top/bottom` true in blasts; per-face pools | ~10 lines: a side field + flag in eEntityCommand, set in HitTarget (edamageblastwave.cpp:314-317), read in eCondition_HitSide (eIA_If.cpp:924-940) | AS64 build; the SAME data loads on AS2 and there the side branches simply fall through to front/back [I] |
| E2 engine: numeric fatigue per armour area | a second value per wound spot that repair does not remove (eActorComponent.cpp:178-186), sub-threshold accumulation like GoH but with a floor, condition `armor_fatigue <x>` | wound struct, save (eGameEntityArmor.cpp:470-474), sync CRC, new armour keys | AS64 only; new keys or conditions are errors on AS2, so the mod must split [I] |
| E3 engine: face thickness or ratio | condition `blast_ratio <r>` (E against E_def of the hit face computed in the engine) | small, but moves the physics into the exe | AS64 only, mod split |

Recommendation: D1 + D2 now (shared by both games), E1 as the AS64 upgrade because it keeps one data set.
> superseded by Part 3, P3.2 item 9: E1 is not planned; it stays idea 5 of robz-as64-engine-ideas.md.
Fallback: D1 alone (per component) if the half split proves noisy on the range. E2 / E3 not now: they split the mod.


## 5. Modules: what the field could fix (owner point 4)

### 5.1 Real practice

Read [V source]: US doctrine had four echelons: crew, unit mechanics, mobile shops (major repair and assembly
replacement), depots (FM 17-76, 1944, section IX; Time, "Army Navy school in four echelons"). The M4 crew inspects
and services tracks (wedge nuts, pins), sights and periscopes, radio and antenna, traverse and elevation, fuel,
cooling, recoil oil; anything else goes on the trip ticket to second echelon (FM 17-76). German divisional workshop
companies did repairs under 12 hours of work; longer jobs went to base workshops (Tactical and Technical Trends 11,
5 Nov 1942). Item placement below is [I] from general knowledge where no source line is given.

| item                         | real fix                                                  | where      | game rule (PROPOSAL)  |
|------------------------------|-----------------------------------------------------------|------------|-----------------------|
| track (broken links)         | crew, spare links, 0.5-2 h                                | field      | repairable            |
| road wheels, bogie (bolt-on) | crew / company fitters                                    | field      | repairable            |
| torsion-bar suspension unit  | bars and arms changed in workshop (interleaved wheels: long) | workshop | permanent (virtual)   |
| idler, sprocket              | company / battalion fitters                               | field-ish  | repairable (in track) |
| antenna                      | crew spare                                                | field      | repairable            |
| periscope heads, vision blocks | crew spare heads (FM 17-76: crew checks, cleans)        | field      | repairable            |
| gun sight (telescope)        | replacement and boresight by ordnance                      | workshop   | permanent             |
| turret ring jam / traverse   | freed by crew if debris; a distorted ring needs workshop  | both       | break = repairable; ring distort = permanent |
| elevation gear               | adjusted by unit mechanics; broken = shop                 | both       | break repairable, second break permanent |
| gun barrel, recoil system    | barrel change needs crane (shop); recoil oil top-up crew  | workshop   | holed or bulged barrel permanent |
| radio                        | set swapped by unit                                       | field      | repairable            |
| engine                       | assembly change, crane, mobile shop                       | workshop   | destroyed = permanent |
| cooling, radiator            | patched by unit; holed core changed in shop               | both       | break repairable once |
| fuel tanks, lines            | leaks patched by unit; ruptured internal tank = shop      | both       | external tank lost = permanent loss of range |
| transmission, final drives   | assembly change at shop / depot                           | workshop   | permanent             |
| hull and turret structure    | cracked plates, burst welds: base workshop or write-off   | depot      | permanent (the pool)  |
| internal fire, ammunition fire | write-off                                               | -          | KO                    |

### 5.2 What models have today [V vols.txt, 115 medium, 39 heavy, 55 light, 70 btr models]

- Every tank model: body, engine, track (left / right), gun, mantlet (most), turret (most), inventory (ammo racks),
  shields / skirts (many), inbody / inturret (about half), hole_* (about half).
- No tank model has road-wheel, idler, optics, antenna, radiator or fuel volumes (wheel 1 of 115 mediums, fuel 0).
  Wheels and fuel exist on cars and btr (wheel 63 / 70 btr, fuel 26 / 44 cars).
- RobZ already adds virtual parts to every tank: internal_components, turret_drive, vertical_drive, gun_breech,
  transmission (small boxes on bone additional_components; transmission blast threshold 10000)
  (properties/tank_unarmed.ext:187-296, 297-341, 343-360) [V].

### 5.3 Which modules are real and which virtual

| module            | real volume / part today         | how hit                         | effect action (engine)                                  |
|-------------------|----------------------------------|---------------------------------|---------------------------------------------------------|
| track             | trackleft / trackright           | engine (rung 18 / 22.5)          | part broken = immobile (engine)                          |
| suspension        | none                             | virtual tag from hull-half wear  | `movement_limit` (eIA_Actor.cpp:1350) to a slower mode   |
| engine            | engine                           | engine + pool (back half)        | `components "engine" destroy`                            |
| cooling           | none                             | virtual from E >= 0.65 on back half | delayed engine break, `movement_limit`                |
| transmission      | transmission (virtual box)       | virtual: pool front half, spall front | `components "transmission" destroy`                  |
| turret ring       | turret_drive (virtual)           | pool turret / hull top, spall turret | `components "turret_drive" break / destroy`          |
| elevation         | vertical_drive (virtual)         | spall turret front              | same                                                    |
| gun, recoil       | gun (real), gun_breech (virtual) | engine (gun rung) + spall        | `components "gun" destroy`; `weapon_work` (:1334)        |
| sight, optics     | none                             | virtual from fittings floor      | `view` / `add_view` (eIA_Skeleton.cpp:114, 208) to a worse visor [T effect] |
| antenna, radio    | none                             | virtual                          | no radio rule in AS2 [I]; report only                    |
| fuel              | none on tanks                    | virtual, back half               | `clear_inventory` empties fuel AND inventory (eIA_Actor) [V], too blunt; no partial fuel action [I] |
| fire              | -                                | spall / pool                     | `burn`, `fire` (eIA_GameEntity.cpp:747, 449)             |
| crew wound / kill | seats                            | spall, open-top bay              | `kill_crew` (eIA_Actor.cpp:1337), `stunned` (:1335)       |
| immobilise        | -                                | any                              | `chassis_work` (:1333)                                   |
| structure         | none (hidden pool)               | pool                             | at pool full: KO with `{able repaired 0}` (tank.inc:43-59) |

Permanence [V]: `{components "X" destroy}` sets DAMAGE_DESTROYED (eIA_Actor.cpp:767-771); the repair order and the
field rule only take DAMAGE_BROKEN parts (eRepair.cpp:272, :811), so a destroyed part stays destroyed. Marking a
break as blast-made: set a 0.1 s tag in `blast_hit`; `{on break}` runs inside the same HitTarget after it
(edamageblastwave.cpp:327 then :336-350; eActorComponent.cpp:188-190) [V order, T effect].

Cannot be done by data [V/I]: accuracy change (no action [I]), partial fuel loss, reading crew rank, a part "half
repaired", any arithmetic on energy, knowing the hit face in a blast (AS2).


## 6. Crew bail: knowing the vehicle is in a bad spot (owner point 5)

### 6.1 Real data

- Read (second-hand, Dupuy Institute summary of T. N. Dupuy, Attrition, 1990, US First Army June 1944 - May 1945,
  797 medium and 101 light tanks): about one crewman killed or wounded per tank lost; 40 % of lost tanks burned;
  1.28 casualties per burned tank, 0.78 per tank that did not burn; casualties spread evenly over the seats.
- Not read: British ORS 2 final report (DTIC ADA951850, server refused) and Report No. 12 on 75 mm Sherman
  casualties (Canadian Military History 7(1), 1998, server refused). A forum summary of WO 205/1165 says one hit
  often took a Sherman out of the fight even without a penetration: lead only, unsourced.
- [I] reading: most crews left a tank because it burned, could not move under fire, or had lost men; a crew did not
  wait for structural failure.

### 6.2 Rule (PROPOSAL; unary tag score, checked after every change)
> superseded by Part 3, P3.2 item 5: this score is dropped; bail as RobZ does it today (owner 15.5).

| state                                                       | points |
|-------------------------------------------------------------|--------|
| fire inside, or ammunition fire                              | bail now |
| immobile (track / transmission / engine) AND blast or hit within 10 s | 3 |
| immobile, quiet                                             | 1      |
| main gun out (gun, gun_breech, vertical_drive destroyed) or turret ring permanent | 3 |
| each crew casualty (`crew_in_place`, eIA_If.cpp:1088-1107)    | 2      |
| structure pool at 7-8 of 10                                  | 2      |
| structure pool at 9                                          | 4      |
| bail at                                                      | 6 (AI); 8 for heroes (`personage`, eIA_If.cpp:725) and veteran defs |

- Veterancy: no condition reads crew rank [V conditions eIA_If.cpp:189-1161]. Data path: the veteran unit defs
  (e.g. tank.inc:2814 "pz5g_veteran", :3230) carry a tag that raises the bail line; AS64 path: a `crew_rank`
  condition (AS64 only, mod split).
- Player-controlled (`user_control`, eIA_If.cpp:973): bail only on fire, pool 10 or a single crewman left, so the
  player is not robbed of a choice [I].
- Beside the present level-10 bail: the level-10 "Early Bailing" becomes the "pool 9" line; bail is temporary
  (crew may re-board, the vehicle stays repairable) unless the pool is full [T re-board].


## 7. Spalling (owner point 6)

### 7.1 When real plates spall [I; no test report read]

- AP near the ballistic limit (about 0.7-1.0 of it) bulges the back face and throws scabs; well above the limit the
  shell punches a plug and the burst inside dominates.
- Brittle or very hard plate and poor late-war plate spall more readily.
- Large calibre against thin plate (overmatch) holes rather than spalls; small calibre against thick plate spalls
  little.
- HE in contact scabs the back face when the charge is large for the plate (the r 0.75-1.0 band); squash head is the
  designed extreme. Fragments go to crew and to whatever sits behind that face.

### 7.2 Inputs the script has [V]

- On a non-penetrating hit: `bullet_hit` with volume, real face, stuff tags (shell_maximum / verybig / big,
  highvel_*, fg, shell_*_no_filler incl. shell_big_no_filler), then the absence of "penetrated" 0.05-0.1 s later
  (set in the pierce handler, tank.inc:134-158). No energy, no ratio.
- On a blast: `blast_hit` / `{on blast}` energy against the unit's slab rung tags = the r band.
- Proxy for AP (PROPOSAL): the tool gives each calibre class a mm figure (its typical penetration at 500 m) and
  writes, per unit and face, which classes are "near the limit" (0.7-1.0) as tags; AP spall rolls only for those.

### 7.3 Outputs (PROPOSAL)

| hit face (component, half) | crew seats first           | modules first                                | wear |
|----------------------------|----------------------------|----------------------------------------------|------|
| hull front                 | driver, gunner2 (bow MG)   | transmission (internal_components), driver's vision | +1 hull front |
| hull back                  | none                       | engine, cooling, fuel                        | +1 hull back |
| turret front / mantlet     | gunner, commander          | sight, vertical_drive, gun_breech            | +1 turret front |
| turret back                | charger, commander         | radio, turret ammunition                     | +1 turret back |
| side (AS64 E1) / either half by position (AS2) | nearest seats; ammo rack (inventory explosive volume) | ammunition fire roll (`ammunition_loads_spall`) | +1 that half |

Rolls (PROPOSAL): light band 15 % one seat, heavy band 35 % one seat + 20 % one module; class weight x1.5 for
shell_maximum, x0.6 for no-filler AP.

### 7.4 No double counting

- Spall runs only when the shot did NOT penetrate: wrap today's rows in `{delay 0.05 {if not "penetrated" ...}}`;
  the pierce block keeps all behind-armour damage of a penetration (fixes F18).
- Drop the spall "Knocked out" (F19); its place is taken by the pool (structure) and by modules.
- The `armor_damage` / `armor_heavydamage` / `armor_spall` hit ladder (tank.inc:749-795) merges into the same
  pool, so a vehicle has ONE structure counter fed by blasts and by non-penetrating hits.


## 8. Fit with what is decided (owner point 7) and the range test

| decision                                     | fit |
|----------------------------------------------|-----|
| hidden, non-repairable pool (owner's first message) | yes: unary tags, no repair handler touches them (tank.inc:1447-1471 [V]); no report percentages shown, only module and bail messages |
| fatigue from small rounds                     | yes, by chance in the light band, above the slab floor; below r 0.5 none (realism) |
| blast spec v2: contact curve, core, ring cap 3.5 | kept; ring guard (2.5) |
| v2 thin-armour ladder (3-14.5 mm), subsystem rungs | kept in the engine; the pool starts at 20 mm slabs |
| open-top group (`armor_open_top`)              | bay volume and crew rolls of spec v2 4.3; its slabs are thin so r is large; roof counts |
| canister rings (tiny energies)                 | must never add wear: floors start at E 1.21 for 20 mm and the ring guard needs E > 3.5 or a direct-hit flag; also exclude `stuff "canister"` explicitly [T canister E] |
| captured-round rule                            | unrelated |
| old faults F1-F17                              | F2 lock, F4-F8 arithmetic, F9 layers, F10 first volume, F11 class pre-kill, F14 no effects are removed by the rebuild |

Test range (E:\RobZ Realism\robz blast test range\), tag dump after each shot [all T]:
1. `{on blast}` reaches hull and turret of one burst; `blast_hit` once.
2. 152 mm in contact on a Tiger front: no wear or light wear only; on a Pz IV side: defeat.
3. 105 mm at 2 m and 4 m from a Stuart side: no structure wear (ring guard).
4. Mk 82 / Mk 84 stand-ins at 0.5-2 m from a T-54-class hull: defeat distance against 0.7 / 1.7 m.
5. ten 75 mm hits on a T-34 side: pool count against the expected ~4-6 steps.
6. repair truck on a vehicle with a destroyed gun_breech and pool 7: part stays destroyed, pool stays.
7. bail score: immobile plus a hit within 10 s; fire; two casualties; AI against player.
   > superseded by Part 3, P3.2 item 5: no bail score; test today's bail only.
8. spall on a non-penetrating 122 mm against a penetrating one: rows fire only in the first case.
9. canister burst next to a carrier: no wear.
10. open-top Wespe and a closed StuG under the same barrage.
11. two clients, a barrage on four tanks: tags equal, no desync.


## 9. Options, order, decisions (owner point 8)

| version         | contents                                                                    | runs on |
|-----------------|-----------------------------------------------------------------------------|---------|
| shared core     | `safetygen` + generated rung table and unit tags; pool include; modules; bail score; spall rework | both |
| data-only       | pools per component per half (D1 + D2)                                     | AS2 and AS64 |
| AS64 upgrade    | E1 real face (same data, side branches come alive)                          | AS64 exe |
| later, optional | E2 engine fatigue value, E3 ratio condition, `crew_rank` condition          | AS64, mod split |
> superseded by Part 3, P3.2 items 1, 5, 9: one pool per half, no bail score, no AS64 upgrade step.

Build order:
1. Repair the five blocking faults (lock, register leak, add-N typos, empty register) only if the old system must
   live during the build; otherwise switch it off when the new pool lands.
2. `safetygen` in tools/ (rules, fixture with seeded defects, test/run.sh), MCP tool and the `mow-robz` sub-file.
3. Pool include + rung table; range tests 1-5.
4. Modules (permanent rules of 5.1), bail score; tests 6-7, 10.
   > superseded by Part 3, P3.2 item 5: modules without a bail score; build order in Part 4.
5. Spall rework (F18, F19); test 8-9, 11.
6. AS64 E1 change in edamageblastwave.cpp / eIA_If.cpp; per-face tests on AS64.
   > superseded by Part 3, P3.2 item 9: no engine step (owner); build order in Part 4 P4.2.

Owner decisions (recommendation first):

| #  | question                                                          | recommend |
|----|-------------------------------------------------------------------|-----------|
| S1 | One pool per vehicle, per half, or per slab?                      | per component per half (4); per face on AS64 |
| S2 | Fully hidden, or a visible bail stage?                            | hidden pool, visible module and bail messages |
| S3 | Floor for small rounds: r 0.5 (no wear below), or lower?          | r 0.5 |
| S4 | Constant c = 28 mm/kg^(1/3) from the miss table?                  | yes, until trial data are read |
| S5 | Which modules are permanent?                                      | gun barrel / recoil, sight, ring distortion, transmission / final drive, engine, torsion suspension, structure |
| S6 | Engine additions wanted?                                          | E1 (real face) yes; E2 / E3 not now |
| S7 | Spall only on non-penetrating hits, and drop the spall KO?        | yes |
| S8 | Bail temporary (re-board) unless the pool is full?                | yes |
| S9 | Player vehicles bail only on fire, pool full or one man left?      | yes |
| S10| Towed guns and mortars in the pool (small table)?                  | later; first tanks and btr |
> superseded by Part 3, P3.1: S1 one pool per half (15.1); S6 no engine work (owner); S10 "no" (15.6).
> S10 reversed 2026-12-05 (owner: "Add the wear pool"): built, see Part 5.


## 10. Sources

Read:
- Owner's miss-distance table, Mk 82 / Mk 84 (brief; origin unknown, JMEM terms).
- tankarchives.com, 2013-03, "SU/ISU-152 vs German big cats" (transcribed Soviet trial photos; 152 mm HE on Panther
  turret) - second-hand.
- Dupuy Institute, 2016-08-26, "U.S. Tank Losses and Crew Casualties in World War II" (summary of T. N. Dupuy,
  Attrition, 1990, pp. 80-81) - second-hand.
- FM 17-76, Crew Drill and Service of the Piece, Medium Tank M4 (105 mm Howitzer), War Department, 15 Sep 1944,
  section IX (lonesentry.com).
- Tactical and Technical Trends No. 11, 5 Nov 1942, German divisional maintenance (lonesentry.com).
- Time, "Army Navy school in four echelons" (search summary only).
Not read (refused or blocked; not worked around): DTIC ADA951850 (ORS 2 final report, HTTP 403); Canadian
Military History 7(1) Report No. 12 (HTTP 403); every search on HE-against-plate, HESH scabbing and contact-charge
breaching (search refused). The thickness constant, the bands and section 7.1 are therefore [I].
Mod and engine: files and lines cited in the text; earlier notes robz-blast-safety-suggestions.md,
robz-blast-redesign-spec.md v2, robz-blast-structure.md.

Not run in the game.

# Part 2: the owner's answers of 2026-11-29 and the revised design

| item    | value                                                                                      |
|---------|--------------------------------------------------------------------------------------------|
| date    | 2026-11-29, wave 3 part `design2`                                                          |
| status  | PLAN ONLY. No mod file, no tool and no git state changed. Not run in the game.             |
| answers | E:\arsenal-tmp\wave3\BRIEF.md (owner's words in A8.1), coordinator notes of the same day   |
| reviews | robz-deep-dive-review.md; wave 2 reviews in E:\arsenal-tmp\wave2\ (after-pen, armour-data, |
|         | blast-plate, crew-repair, fragments, light-open, redteam, spall, subsystems)               |
| scripts | E:\arsenal-tmp\wave3\design2\ r.js (blast ratio table A5), op.js (overpressure radii A9)   |
| mod     | paths below under `set/interaction_entity/` are in the loose tree 1.31.0                   |
| engine  | engine paths are relative to C:\dev\as64\src\game                                          |
| AS64    | AS64 engine changes are dropped for now (owner 2026-11-29); every section works on its     |
|         | data-only path; the ideas (also Part 1 E1-E3) are in robz-as64-engine-ideas.md             |

Tags as in Part 1: [V] path:line, [I] inferred, [T] needs a game run; real-world claims [R] / [K] / [S] / [N] /
"unsupported" as the reviews give them. Every percentage marked "unsupported" is a starting value for the test
range, not a fact. Every handler named here gets the alerts of A7 (standing rule: alerts never add a flag name and
cost nothing on the normal path).

## A1. Crew injuries as an abstract system

### A1.1 What the engine tracks today

| where           | what exists                                           | source                                     |
|-----------------|-------------------------------------------------------|--------------------------------------------|
| crew in a seat  | a full human in `seat.occupant`, health kept, but no  | [V] eActor.cpp:1005-1046                   |
|                 | effect of health                                      |                                            |
| crew death      | only `kill_crew <role>`: DestroyOccupant per seat,    | [V] eIA_Actor.cpp:1168-1187                |
|                 | the vehicle is the source                             |                                            |
| gun accuracy    | best weapon ability of seated, non-passenger,         | [V] eAbility_Weapon.cpp:87-123             |
|                 | non-disabled crew + veterancy                         |                                            |
| abilities       | no script action adds or removes an ability           | [V] eAbilities.h:210                       |
| `stunned`       | UI text only (crew view, vehicle panel); nothing else | [V] eActor.h:237, eCrewView.cpp:113        |
|                 | reads it                                              |                                            |
| seat switches   | `crew_enable place|group "x" 0/1` (disabled seat      | [V] eIA_Actor.cpp:1083-1110                |
|                 | skipped for accuracy, refill)                         |                                            |
| other levers    | `weapon_work`, `chassis_work`, `movement_limit        | [V] eIA_Actor.cpp:871-967                  |
|                 | <mode>`, `view`, `add_view`                           |                                            |
| the man himself | `with_linked_entity "<role>" {..}`, `for_each_link    | [V] eIA_GameEntity.cpp:876-889, :1160-1182 |
|                 | {..}` run on the occupant                             |                                            |
| health damage   | `health_damage_count N`, a null source harms anyone   | [V] eIA_Actor.cpp:140-200, :779-791        |
| seat events     | `crew` on/off on the host when a man takes or leaves  | [V] eHuman.cpp:270-303                     |
|                 | a seat                                                |                                            |
| shot events     | `fire "<place>"` on the vehicle per shot, value =     | [V] eWeaponShooterBullet.cpp:543-556       |
|                 | calibre                                               |                                            |
| seat refill     | the engine moves a man of the same seat group into a  | [V] eGameEntitySeatGroups.cpp:80-106       |
|                 | free seat                                             |                                            |

Outside a vehicle health does matter: below 0.7 the AI counts the man badly hurt and seeks a bandage
[V eHumanState.cpp:1882-1885]; below 0.3 he moves slower [V eChassisFoot.cpp:995-998] and boards with a wounded
animation [V eHumanFsm.cpp:145]; a medic heals [V eHuman.cpp:491-500]. No accuracy or reload penalty comes from
health [I]. Inside a vehicle a crewman is therefore alive or dead and nothing between: the owner's point.
The mod's `crew_shock` define already stops chassis, turret and guns for a time and restores them
[V tank/general_scripts_defines.inc:314-340]; that is a stun, not an injury.

### A1.2 Three abstractions

| option | where the wound lives    | survives a seat swap      | engine needs              | verdict                  |
|--------|--------------------------|---------------------------|---------------------------|--------------------------|
| I-a    | seat tags on the vehicle | no: it stays with the     | none                      | simple, wrong owner rule |
|        | (`inj_g_l`, `inj_g_s`)   | seat                      |                           |                          |
| I-b    | tag on the man (`wnd_l`  | yes: it is his            | none for writing; reading | right rule               |
|        | / `wnd_s`) + health      |                           | it back [T]               |                          |
| I-c    | AS64: a per-seat         | yes                       | AS64 change               | dropped for now (idea 13)|
|        | "fitness" scale read by  |                           |                           |                          |
|        | the accuracy and reload  |                           |                           |                          |
|        | code                     |                           |                           |                          |

PROPOSAL: I-b, with a mirror seat tag on the vehicle for the effects (fast to read in every handler). The man
carries the truth, the vehicle carries a copy that is rebuilt on every `crew` event.
DECIDED Q3, owner 2026-11-29: "yes". If the game cannot read the wound back from the man, the wound is kept on the
seat (I-a fallback, A1.4) until a game test shows the read-back works.

### A1.3 Ten injury levels (owner 2026-11-29: "give it 10, death is not needed")

Ten levels per man, 0 = fit, 1-10 = injured; the stun stays separate and short (today's `crew_shock`).
My reading: the injury system never kills; level 10 is its worst state, and deaths stay with the paths that kill
today (engine KO, ammunition explosion, burning, `kill_crew` rows). Other reading: crew hits should no longer kill
at all, so every old kill row becomes level 10; that would retire the kill rows and is not assumed here.
Until the injury system is built, today's no-roll HE seat kills and the after-penetration crew rows stay as they are.

| band | levels | driver                  | gunner / loader          | commander               | bow MG / radio        |
|------|--------|-------------------------|--------------------------|-------------------------|-----------------------|
| B1   | 1-2    | none                    | none                     | none                    | none                  |
| B2   | 3-4    | none                    | reload +15 %             | none; bail score +1     | bursts cut short      |
| B3   | 5-6    | one movement mode lower | reload +30 %             | ducks 2 s longer        | weapon_work off 2 s   |
|      |        |                         |                          |                         | after each burst      |
| B4   | 7-8    | lowest mode; 10 % per   | reload +60 %; turret     | cannot turn out         | MG off                |
|      |        | 20 s of a 3 s stall     | stops 2 s after a shot   | (com_mode forced down)  |                       |
| B5   | 9      | lowest mode; stall 25 % | reload +100 %            | as B4; bail score +2    | MG off                |
|      |        | per 20 s                |                          |                         |                       |
| B6   | 10     | out of action: the seat | out of action: seat off  | out of action: seat off | out of action         |
|      |        | is switched off         |                          |                         |                       |
> superseded by Part 3, P3.2 item 5: the "bail score" entries of this table are dropped (owner 15.5).

Routes: movement mode by `movement_limit`, stalls by `chassis_work 0`, reload by `weapon_work` 0 / delay / 1 on
`fire "<gun>"` [T], turret stop by `ik_enable`, commander by the com_mode tags [V eIA_Actor.cpp:871-967]. All
percentages unsupported. Accuracy cannot be touched by data (no ability actions); I-c is dropped (ideas note 13).

How a hit moves a man up the scale: each cause adds steps, rolled per event, capped at 10 (no kill):

| cause (A1.5, A6, A9)           | steps added, chance per event (unsupported)                               |
|--------------------------------|---------------------------------------------------------------------------|
| spall event, one seat          | stun 0.60; +1-2 0.20; +3-5 0.12; +6-8 0.08                                |
| AP / APCR / HEAT penetration   | per seat near the volume: +2-4 0.30; +5-7 0.30; +8-10 0.40 (old K share)  |
| ammunition fire                | everyone not out: +8-10 (K share), else +5-7                              |
| engine or electrical fire      | per seat +1-2 0.10                                                        |
| pressure, falling fragments    | per A9 bands: L = +2-4, S = +5-7, K = +8-10                               |

Old shares map onto steps: L to +2-4, S to +5-7, K to +8-10, so a man the old rows would kill now ends at 8-10.
Repeated hits add up: two +5 events put a man at 10.

Mapping onto data (tags only; the flag table is full, R1):
Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.
- On the man: one tag per level, `wnd_1` .. `wnd_10`, exactly one at a time. Adding n steps calls a define `inj_step`
  n times; each call is one else-if ladder that swaps `wnd_k` for `wnd_k+1` and stops at `wnd_10`.
- On the vehicle: one mirror tag per role and band, `inj_<role>_b1` .. `_b6` (effects follow the band, not the
  level), rebuilt on every `crew` event (A1.4). INJ_LEVEL_BOTH becomes "a man holds two `wnd_*` tags".
- Health on the man: level n takes him to about 1 - 0.075 n of full health (level 10 = 0.25) through
  `with_linked_entity "<role>" {health_damage_count N}` [V eIA_GameEntity.cpp:1160-1182]; never to 0
  (INJ_HEALTH_ZERO). Inside it changes nothing; outside he is hurt (bandage below 0.7, slow below 0.3).

Level 10, out of action: the system does not kill. The seat is switched off with `crew_enable place "<role>" 0`
[V eIA_Actor.cpp:1083-1110], so it is skipped for accuracy and refill and its job stops (driver: chassis_work 0 while
no other driver; gunner: weapon_work 0). The man stays seated and alive; more hits keep him at 10. He can still die
by the paths that kill today. The seat comes back only when another man replaces him (owner rule, A1.4): he leaves
by bail or order, and a fit man takes the seat; if the player can swap men while the seat is off is [T].

### A1.4 How an injury ends: only when the man is replaced

Owner rule: no healing in the vehicle, no medic, no timer. The wound ends for the seat when a different man sits in
it. The chain:

| step | event                                  | action                                      | tag                    |
|------|----------------------------------------|---------------------------------------------|------------------------|
| 1    | wound roll                             | tag the man (`wnd_1` .. `wnd_10`, one       | [V] actions            |
|      |                                        | swapped tag), health damage, seat mirror on |                        |
|      |                                        | the vehicle                                 |                        |
| 2    | `crew` off on the vehicle (man leaves) | clear all seat mirrors, then rebuild them   | [V] event, rebuild [T] |
|      |                                        | from the men still seated                   |                        |
| 3    | `crew` on (new man, or engine refill)  | rebuild: per role `with_linked_entity       | [T]                    |
|      |                                        | "<role>" {if tagged "wnd_s" ..}`            |                        |
| 4    | the wounded man outside                | keeps his tag and his health; a medic heals | [I]                    |
|      |                                        | the health, not the tag                     |                        |
| 5    | he boards again                        | step 3 finds his tag: the wound comes back  | [T]                    |
|      |                                        | with him                                    |                        |

The open point is step 3: inside `with_linked_entity` the commands run on the occupant [V], and a way to set the
mirror tag back on the vehicle from there is not known. Two routes, both [T]: (a) an action that targets the host
from the occupant's command; (b) the man's own `board` on handler, which fires on the man when he is seated, with the
vehicle as instigator [V eGameEntityBoarderWalker.cpp:614-618]. If neither works, fallback: the injury is held by
the seat only (I-a) and any `crew` event for that seat clears it, so a wounded man who leaves and boards again comes
back fit. That gap is documented as INJ_REBUILD_FAIL (A7); the owner accepted this fallback until the game test
(Q3, "yes").
Seat swaps inside the vehicle (the loader moves to the gun when the gunner dies) move the wound with the man, by
the same rebuild. Bots never re-crew on purpose (AI-13), so for bots a wound lasts until the man dies or bails.

### A1.5 Causes and shares

| cause                                | roll per event                        | evidence                              |
|--------------------------------------|---------------------------------------|---------------------------------------|
| AP / APCR penetration, seats near    | casualties about 1.0 per penetrating  | about 1 casualty per penetrated tank  |
| the volume hit                       | hit: K 0.40, S 0.30, L 0.30           | [K low]; Dupuy 1.28 burned / 0.78     |
|                                      |                                       | unburned, spread evenly over seats    |
|                                      |                                       | [S]; split unsupported                |
| HEAT, rocket penetration             | as AP or above, never below (K8)      | K8                                    |
| spall event (A6), one seat           | stun 0.60, L 0.15, S 0.10, K 0.15     | shape: spall C7 (wounds > kills [N]); |
|                                      |                                       | numbers unsupported                   |
| fire (A2): ammunition                | everyone not out at once: K 0.5, S    | 1.28 per burned tank [S]; split       |
|                                      | 0.3 each                              | unsupported                           |
| fire: engine or electrical, not      | L 0.1 per seat                        | unsupported                           |
| spread                               |                                       |                                       |
| pressure / falling fragments (A9)    | per A9 bands                          | A9                                    |

With ten levels (Q2) the K / S / L shares above are read as steps: K = +8-10, S = +5-7, L = +2-4 (A1.3); the
system itself never kills. Until it is built, the rows that kill today stay as they are.
Finding 1 replacement: the no-roll HE seat kills (0.7 x the row rate on every HE hit, penetrated or not) go. A
non-penetrating HE hit on body, turret or engine hurts the crew only through the spall event of A6 (band H and D of
A5, and the engine's near-limit band) and through A9 when hatches are open. A penetrating HE hit uses the AP row
above at x 0.8 (unsupported). Per-pierce AP kill 1.00 -> about 0.5-0.6 (after-pen C4) is what the K 0.40 + share of
S that later dies amounts to.

### A1.6 Bail score, display, bots

- Bail score (Part 1 section 6, casualty events per R9): stun +0, B1 0, B2-B3 +1, B4-B5 +2, B6 (level 10) +3.
  Events, not empty seats; a kill by the old paths stays +3.
  > superseded by Part 3, P3.2 item 5: no bail score (owner 15.5); the display and bot lines stay.
- Display: `damage_report "crew" "<role> wounded"` (B2-B3), "badly wounded" (B4-B5), "out of action" (B6); the crew
  view cannot show it (only stunned).
- Bots: no bot API reads tags (R12), but every effect above is an engine effect (movement mode, weapon work), so
  bots feel the injury the same way. One bail rule for players and bots (R13).
- State: tags only (flag table 127 of 128, R1). One swapped tag per level (`wnd_1` .. `wnd_10`), one mirror per
  role and band.
  Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
  126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.

PROPOSAL A1: option I-b, ten levels in six bands (DECIDED Q2), no kill by the system, effects through
movement_limit / weapon_work / com_mode / crew_enable, the end only on replacement, seat-held fallback (DECIDED Q3).
Engine limit: data cannot change accuracy; I-c is dropped with the AS64 changes (ideas note).

## A2. Fire: three causes

The owner's words settle the reading: "where the ammo came from" is the HIT LOCATION. Ammunition fire depends on
where the rounds are stowed and whether the shot reached them. The ammunition-origin reading (nation, propellant,
case type) is withdrawn; no nation or propellant factor is planned. Two more causes get their own chance: engine
(engine and fuel) and electrical.

### A2.1 Today

| row                                 | what it does                          | source                                 |
|-------------------------------------|---------------------------------------|----------------------------------------|
| `ammunition_loads`                  | p x fill factor (0 empty, 0.75 at     | [V] general_scripts_defines.inc:       |
|                                     | 15-25 %, 2.0 full, 5.0 over 200 %;    | 1088-1130 (tank/)                      |
|                                     | blow-up from 110 %)                   |                                        |
| body pierce ammo fire               | `%pierce_body__ammo_fire` with fill   | [V] tank.inc:170-186                   |
|                                     | reference 250 / 300 / 360             |                                        |
| turret pierce ammo fire             | `%pierce_turret__ammo_fire`           | [V] tank.inc:406                       |
| non-penetrating hit ammo fire       | `%hit_body__ammo_fire`,               | [V] tank.inc:755-765, :808             |
|                                     | `%hit_turret__ammo_fire`              |                                        |
| engine pierce burn                  | `%pierce_engine__engine_burn` is      | [V] tank.inc:621-625                   |
|                                     | rolled, but the `_burn` call is       |                                        |
|                                     | commented out: engine fire does       |                                        |
|                                     | nothing today                         |                                        |
| odds (spec 7, medium, filled/solid) | small 0.10/0.05, medium 0.13/0.10,    | spec 7                                 |
|                                     | big 0.18/0.14; full rack big          |                                        |
|                                     | 0.36/0.28                             |                                        |

The filler step (solid shot x 0.77, fuel x 0.71, destroy x 0.50) has no real basis (C2, C3) and is removed.

### A2.2 Ammunition fire by hit location

Per vehicle the generator writes rack-zone tags. A zone is reached when the pierced volume and the real face of the
hit (`hit_side` is real in pierce and bullet_hit, Part 1 section 4) match it.

| zone | where                                | reached by (volume + face)                         |
|------|--------------------------------------|----------------------------------------------------|
| TB   | turret bustle / turret wall racks    | turret* rear, turret* side (rear half [T])         |
| TF   | turret floor, basket                 | turret* front or side, deep pierce; body side high |
| SL   | hull sponson left                    | body* left, turret* left from above                |
| SR   | hull sponson right                   | body* right                                        |
| HF   | hull floor bins                      | body* front lower, body* side low, belly           |
| FR   | hull front racks (beside the driver) | body* front                                        |

Per pierce: p = base x zone_fill, rolled once for the first loaded zone reached: the zone is where the rounds are.
2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition is
for the most part" - the storage-type factor is removed; the rule goes by rack position and load.

| factor    | values                                             | evidence                                            |
|-----------|----------------------------------------------------|-----------------------------------------------------|
| base      | 0.85 when a zone is reached and holds rounds;      | high end of burns per penetration 60-80 % [S]       |
|           | halved to 0.425 (owner 2026-11-30, 60.1: "Should   | over a zone-reach share of about 0.7-0.9 [I]        |
|           | half it for now")                                  |                                                     |
| zone_fill | 1 while the zone holds rounds, 0 when the fill     | fill-order abstraction [I]                          |
|           | order emptied it                                   |                                                     |
| full load | over 100 % fill (rounds in the open): every zone   | about 90 % fire with a full load [S]; fires rare    |
|           | 1.0                                                | with none aboard [S]                                |

Fill order (the mod knows the live total, A2.6): ready racks (TB, FR) empty first, sponsons next, floor bins (HF)
last. Owner: "The amount of filler can also be assumed to load more racks thus increasing the chance." So the load
decides how many zones hold rounds, and the chance rises with the load through the zones, not through a flat
multiplier. With f = explosive_amount / class reference (today's 250 / 300 / 360):

| f (load) | zones assumed loaded              | share of zone-reaching hits that  | extra                             |
|          |                                   | find rounds                       |                                   |
|----------|-----------------------------------|-----------------------------------|-----------------------------------|
| 0        | none                              | 0 (fire from propellant only,     |                                   |
|          |                                   | A2.6)                             |                                   |
| 0-0.15   | HF floor bins                     | 0.2                               |                                   |
| 0.15-0.5 | HF + sponsons SL, SR              | 0.5                               |                                   |
| 0.5-1.0  | every stowed zone                 | 0.8                               |                                   |
| 1.0-1.5  | every zone + rounds loose on the  | 1.0                               |                                   |
|          | floor                             |                                   |                                   |
| over 1.5 | as above                          | 1.0                               | instant detonation chance 0.3     |
|          |                                   |                                   | (today from 1.1)                  |

Values unsupported; the shape (more rounds, more of the hull holds them, more hits find them) rests on "about 90 %
fire with a full load" and "fires rare with no ammunition aboard" [S]. The steps are today's `ammunition_loads`
steps [V tank/general_scripts_defines.inc:1092-1130], kept as thresholds; the 0.75 / 2.0 / 5.0 multipliers go.
A non-penetrating hit reaches a rack only through the spall heavy band (A6): p x 0.1 (unsupported).
"Where the shot came from" in the third sense (the direction) is covered by the face rule.

First rack table (zones for the generator, where the rounds are; all [K low] from standard references, not
re-checked in this wave; each row is a [T] item for the rack sheet):

| family                          | rack zones                                          |
|---------------------------------|-----------------------------------------------------|
| M4 Sherman (early, applique)    | SL, SR sponsons, TB ready rounds                    |
| M4 Sherman (W variants)         | HF floor bins; small TB ready rack                  |
| T-34-76                         | HF floor bins, wall racks SL/SR                     |
| T-34-85                         | HF, TB bustle rack, SL/SR                           |
| Panzer III / IV                 | SL, SR side bins, HF                                |
| Panther                         | SL, SR sponsons, TF few                             |
| Tiger I                         | SL, SR sponson bins, HF                             |
| Tiger II                        | TB bustle (large share), SL, SR                     |
| KV-1 / KV-85, IS-2              | HF, SL/SR walls; IS-2 separate rounds, TB rear      |
| Churchill, Cromwell             | SL, SR, HF                                          |
| open-top SPG (M10, M36, Marder) | TB bustle or hull walls, open                       |

### A2.3 Engine fire (engine and fuel)

| item     | design                                                                                                    |
|----------|-----------------------------------------------------------------------------------------------------------|
| trigger  | engine volume pierced; HE band L, H or D (A5) on the engine deck or rear; fuel-tank zone tags for         |
|          | vehicles with fuel beside the crew (T-34 side tanks [K low])                                              |
| chance   | petrol 0.25, diesel 0.10 per pierce; +0.05 when the engine pool is at step 6 or more; HE L/H/D on the     |
|          | deck 0.05 / 0.10 / 0.20; all unsupported                                                                  |
| outcome  | engine-bay fire: bail score +4; 50 % out in 10 s (fixed extinguisher or crew), else it spreads to the     |
|          | fighting compartment and counts as a fighting-compartment fire (bail now)                                 |
| evidence | crew-repair C5 (engine-bay fire +4, 50 % out in 10 s, else spreads); Sherman engine bay had a fixed CO2   |
|          | system [K high on the fitting, N on how often it worked]; ammunition, not petrol, was the main cause of   |
|          | Sherman fires [K medium]                                                                                  |
| defect   | today's `_burn` call is commented out (tank.inc:621-625): this row restores an engine fire                |
> superseded by Part 3, P3.2 items 4-5: no bail score; an engine fire stays a chance (owner 15.4, 15.5).

### A2.4 Electrical fire

| item    | design                                                                                                     |
|---------|------------------------------------------------------------------------------------------------------------|
| trigger | turret* or body* pierce (wiring, traverse motor, radio, batteries); spall heavy band; any pool reaching    |
|         | step 8                                                                                                     |
| chance  | 0.03 per pierce, 0.02 per heavy spall, 0.05 once at step 8; petrol-electric drives (Ferdinand / Elefant) x |
|         | 2; unsupported, no review source [N]                                                                       |
| outcome | 70 % put out in 10 s by the crew (no bail, score +1); else it spreads as a fighting-compartment fire,      |
|         | which can then reach the racks by the zone rule                                                            |
> superseded by Part 3, P3.2 item 5: no bail score (owner 15.5).

DECIDED Q8, owner 2026-11-29: "yes". The small chance stays, marked unsupported.

### A2.5 How today's odds map

| today                                                    | new                                                       |
|----------------------------------------------------------|-----------------------------------------------------------|
| light / medium / heavy class + fill reference 250 / 300  | kept as the fill reference only                           |
| / 360                                                    |                                                           |
| `%pierce_body__ammo_fire` small/medium/big               | one base x zone reach (0.85, halved to 0.425 by 60.1);    |
|                                                          | shell size no longer counts (a size / type factor is      |
|                                                          | proposed, not built)                                      |
| no-filler step 0.77                                      | removed (finding 2)                                       |
| full rack big filled 0.36 per body pierce                | zone reached, full load: 0.425; zone missed: 0            |
| `%hit_*__ammo_fire` on non-pen hits                      | only via the spall heavy band, x 0.1                      |
| engine burn (dead row)                                   | A2.3                                                      |

Per penetration across all hit spots this gives about 0.3-0.38 at a full load [I] (0.6-0.75 before the halving,
against 60-80 % [S]). The zone reach share is the [T] number to set on the range.

### A2.6 The load and the explosion: what the mod already computes

Owner: "Robz already calculates total explosives load via scripts" and "Explosion size is determined by the total
explosives in the vehicle." What exists:

| piece                                | what it does                          | source                                |
|--------------------------------------|---------------------------------------|---------------------------------------|
| engine `explosive_amount X`          | true when the sum over the vehicle's  | [V] eIA_If.cpp:1150-1161,             |
|                                      | inventory of count x every blastwave  | eIA_GameEntity.cpp:1053-1072,         |
|                                      | layer's `energy` exceeds X; boxes     | edamageblastwave.cpp:93-94            |
|                                      | inside are summed too                 |                                       |
| when it is read                      | at the moment of each call, from the  | [V] same                              |
|                                      | live inventory: firing and resupply   |                                       |
|                                      | change it at once                     |                                       |
| `ammunition_check`                   | steps 125 / 100 / 90 / 50 / 15 % of   | [V]                                   |
|                                      | the class reference -> tags           | general_scripts_defines.inc:1062-1086 |
|                                      | `ammo_overload`, `ammo_normal_load`,  |                                       |
|                                      | `instant_explosion`                   |                                       |
| `ammunition_loads`, `_spall`,        | 10 % steps from 0 to 200-225 %; the   | [V] :1092-1160; vehicle.inc:970-990   |
| `ammunition_loads2`                  | same tags; on pierce, spall and at    |                                       |
|                                      | death                                 |                                       |
| references                           | 250 / 300 / 360 (pierce, death), 250  | [V] tank.inc:170-186, :755-765;       |
|                                      | / 290 / 340 (non-pen hit)             | vehicle.inc:992-1000                  |
| fire sequence `pre_explosion`        | instant tag -> explosion; else fire 4 | [V]                                   |
|                                      | s, sounds and smoke over about 6-8 s, | general_scripts_defines.inc:924-1036  |
|                                      | then explosion; `kill_crew` at the    |                                       |
|                                      | start                                 |                                       |
| `cookoff`                            | 20 % crew killed + small blast; 20 %  | [V] :824-873                          |
|                                      | burn-out 24 s, `clear_inventory`,     |                                       |
|                                      | destroyed, no explosion; else smoke   |                                       |
|                                      | only; `crew_bail` first               |                                       |
| `pre_cookoff_call`                   | 60 % cookoff if the turret is on,     | [V] :1038-1056                        |
|                                      | else explosion or pre_explosion       |                                       |
| explosion blast (tanks)              | fixed: c4 5 r0 2.5 r1 10, plus c4 2   | [V] tank.inc:1977-1990                |
|                                      | to 20 m (overload) or 12 m (normal);  |                                       |
|                                      | turret thrown high or low by the same |                                       |
|                                      | tag                                   |                                       |
| others                               | armoured car: min_energy 8 / 5 / 4    | see the row                           |
|                                      | and explosive_amount 1 -> explosion   |                                       |
|                                      | [V tank.inc:1813-1835]; Ha-To:        |                                       |
|                                      | explosive_amount 50 -> two c4 10      |                                       |
|                                      | blasts to 25 m [V :3736-3745];        |                                       |
|                                      | inventory box: engine                 |                                       |
|                                      | `explode_inventory`, 0.4-0.9 of the   |                                       |
|                                      | total, radius by an amount table [V   |                                       |
|                                      | dummy.inc:873-884,                    |                                       |
|                                      | eIA_GameEntity.cpp:1074-1115]         |                                       |
> superseded by Part 3, P3.4 item 6: the class blasts are c4 3 / 5 / 10 / 15, not c4 5; spec 13.4.

What counts: every item with a blastwave layer: HE, APHE filler layer, HEAT, rockets, grenades, mines, charges in the
vehicle's inventory. What does not: solid shot, smoke and other rounds without a blastwave, empty racks, rounds
loaded in the gun [I/T], the passengers' own kit (their inventories are separate entities) [I]. Propellant is not
counted at all. Rule for the design: filler detonates (blast, turret thrown); propellant burns (fire, crew loss,
burn-out, no blast) [K low, general; the after-pen evidence says ammunition fires were mostly propellant fires].

Where it falls short for the new design, and the smallest change:

| gap                                                      | smallest change                                           |
|----------------------------------------------------------|-----------------------------------------------------------|
| the sum is in blast-energy units, not kg; each v2 layer  | one kg-per-unit factor per class, computed once from      |
| counts; the Panther 75 mm carries an extra layer only to | robz-shell-masses.tsv over the standard loads [I]; drop   |
| raise it [V bullet75.gerl.fg.ammo:7-10]                  | the Panther layer when the factor exists                  |
| the v2 layer rewrite changes every unit's total and so   | re-derive the three references after the rewrite (alert   |
| every fill step                                          | FIRE_REF_SHIFT)                                           |
| explosion size is fixed (c4 5, plus 2 by one tag)        | pick the blast from the explosive_amount step: kg =       |
|                                                          | amount x factor, s_b = (K kg)^(1/3), core and ring per    |
|                                                          | spec 12.2 with the ring cap E 3.5 (12.3) and radius cap   |
|                                                          | 30 m (R16)                                                |
| a solid-shot load (total 0) never burns                  | propellant fire from a per-unit `prop_load` tag (light /  |
|                                                          | medium / heavy, from the standard load); burns, never     |
|                                                          | blasts                                                    |
| 10 % steps above 25 %, nothing finer below               | add 5 % steps below 25 % for the HF-only band             |
| scripted blastwaves are off the v2 profile and skip the  | every cook-off blast goes through blastscale, or is       |
| guards (R10: a burning neighbour gives contact-grade     | capped at E 3.5 outside the core radius                   |
| wear at 6 m)                                             |                                                           |
> superseded by Part 3, P3.1 (15.9): script blasts move onto the curve; list in spec 13.4.

### A2.7 Edge cases (owner: "Add more edge cases to this")

| case                       | today / design              | really                      | fix, kind                   |
|----------------------------|-----------------------------|-----------------------------|-----------------------------|
| fired off all ammunition   | total 0: no explosion;      | an empty tank rarely burns  | correct; engine and         |
|                            | design: no ammo fire,       | from ammo [S]               | electrical fire still roll; |
|                            | propellant 0                |                             | data                        |
| solid shot only            | total 0: never cooks off    | propellant fires still      | `prop_load` tag: fire,      |
|                            |                             | burned tanks                | burn-out, no blast; data    |
| HE-heavy loads (StuG,      | high total: high fill, big  | heavy HE loads did detonate | the step picks a bigger     |
| Sturmpanzer, M7, SU-122)   | blast                       |                             | s_b; data                   |
| Sturmtiger 14 x 125 kg     | about 1750 kg: far over     | a detonation that wrecks    | cap: ring E 3.5, radius 30  |
| filler                     | every step                  | everything near             | m (R16); alert              |
|                            |                             |                             | FIRE_TOTAL_OVER_CAP; data   |
| Karl, rocket carriers      | huge totals                 | as above                    | same cap; data              |
| rockets outside the armour | not in the inventory if     | frames were hit and burned  | own small "frame" rule on   |
| (Calliope, Wurfrahmen      | loaded on the launcher [T]  | outside the hull            | any hit to the rack volume; |
| frames)                    |                             |                             | armour does not shield      |
|                            |                             |                             | them; data [T]              |
| Goliath carriers,          | charge item counts in the   | carried charges detonated   | correct; cap applies; data  |
| demolition vehicles        | total                       | when hit                    |                             |
| ammunition carriers,       | soft-skin rules, total read | trucks of shells blew up or | same rule, every zone       |
| supply trucks              | at death                    | burned                      | loaded, no armour; data     |
| ammunition crates          | `inventory_box`             | crates burn, sometimes      | keep; put its blast through |
|                            | explode_inventory           | detonate                    | the same cap; data          |
| towed guns with ready      | rounds in the gun's         | ready rounds near the gun   | small explosion rule on the |
| rounds                     | inventory [I]               | did go up                   | gun; data [T]               |
| flamethrower fuel          | separate flame rules        | fuel fires, not detonations | engine-fire branch with     |
|                            |                             |                             | "burns out" and a fire      |
|                            |                             |                             | radius; data                |
| passengers with grenades,  | not counted (their kit)     | it went up with the vehicle | accept; engine idea 14 in   |
| mines, satchels            |                             |                             | robz-as64-engine-ideas.md   |
| captured or mixed loads    | summed by blast energy      | same physics                | correct (the origin reading |
|                            | whatever the nation         |                             | is withdrawn); data         |
| resupplied mid-fight       | the total rises at once     | the racks fill as rounds    | correct (read is live); the |
|                            |                             | are stowed                  | fill-order zones follow;    |
|                            |                             |                             | data                        |
| burn-out vs a detonation   | `cookoff` 20 % burn-out;    | most fires burned out;      | detonation only from over   |
| throwing the turret        | explosion tears turret by   | detonation needs much       | 1.0 fill or HE-heavy; else  |
|                            | tag                         | filler                      | burn-out; data              |
| delay between fire and     | `pre_explosion` kills the   | crews often got out in the  | move `kill_crew` to the     |
| explosion                  | crew at the start, then 6-8 | first seconds               | end; crew bails in the      |
|                            | s                           |                             | delay (A1 fire rolls); data |
| abandoned tank, hatches    | not handled                 | fragments in through        | E3 contents roll, A9; data  |
| open (A9 E3)               |                             | hatches                     |                             |
| neighbours set off, chains | scripted blasts reach       | dumps and parks did chain   | cap and blastscale; one     |
|                            | neighbours off-profile      |                             | chain step per 0.5 s via    |
|                            | (R10)                       |                             | the existing delays; alert  |
|                            |                             |                             | FIRE_CHAIN_DEPTH; data      |
| very large blast in a      | cost N^2 traces per layer   | -                           | radius cap 30 m; at most    |
| crowd                      |                             |                             | two layers; data            |
| on a bridge or in a        | the blast hits the bridge   | a bridge could drop         | accept; structures are      |
| building                   | or house as any other       |                             | finding 10 (open)           |
| the wreck after            | burn-out: smoke and 24 s    | gutted hull, turret off     | keep; tie the turret toss   |
|                            | fire; detonation: turret    |                             | to detonation only; data    |
|                            | thrown                      |                             |                             |
| bots parking beside a      | bots do not see the fire    | crews kept away             | accept (no bot API, R12);   |
| burning tank               | state                       |                             | the cap limits the harm     |
| an old tank full of HE as  | step picks a big blast      | real but rare               | cap and the real explosive  |
| a bomb                     |                             |                             | total limit the exploit;    |
|                            |                             |                             | price unchanged             |

PROPOSAL A2: rack zones by volume + face + fill order (where the rounds are), the zones loaded by the live
`explosive_amount` total; explosion size from that total through the spec curve with caps; engine fire 50 % out;
electrical fire small and mostly put out. Engine limits: the fill per zone is not stored, so fill order is an
abstraction; the total is in blast-energy units and misses passengers' kit.

## A3. Armour data fix path

Engine facts that bound every fix: 4 numbers per area and top = bottom [V eGameEntityArmor.cpp:117-136]; the side
is the .vol triangle side byte; a nonzero macro value beats the volume's own value [V :134].

| step | corrects                              | units         | kind          | tool                                  |
|------|---------------------------------------|---------------|---------------|---------------------------------------|
| 1    | audit report: per def every face,     | all 548 calls | read          | armorsim `table` over all defs (new   |
|      | rule, def file:line; flags the 440 of |               |               | `audit` loop)                         |
|      | 548 calls with several plates in one  |               |               |                                       |
|      | area                                  |               |               |                                       |
| 2    | macro sides set to 0 where a Godny    | 173 defs      | data          | armorsim `edit --dry`, then write     |
|      | per-volume block exists (173          |               |               |                                       |
|      | overwritten maps)                     |               |               |                                       |
| 3    | `_advanced` macro for the 40 calls    | 40 calls      | data          | armorsim `edit`                       |
|      | that drop body2 / body3               |               |               |                                       |
| 4    | open tops: `open_top` tag, top 0 (M10 | about 40-60   | data          | armorsim `edit` + tag list            |
|      | roof 19 where it is open)             |               |               |                                       |
| 5    | internal faces 0.1 mm, plus a lint    | 181 + rest    | data          | armorsim lint (new)                   |
|      | that flags any other value            |               |               |                                       |
| 6    | per-variant tuples (78 tuples shared  | about 140     | data          | armorsim `edit --shared` off          |
|      | by two or more defs; 62 single-tuple  |               |               |                                       |
|      | SPG calls)                            |               |               |                                       |
| 7    | own roof and belly: top = bottom      | about 230     | model         | see below                             |
|      | inside one area                       |               |               |                                       |
| 8    | lower glacis takes the side value;    | most tanks    | model         | see below                             |
|      | mantlet a box on six faces            |               |               |                                       |
| 9    | `cast` tag for cast plates (brittle / | about 60 [I]  | data          | tag list                              |
|      | tough factors of A6)                  |               |               |                                       |
| 10   | threshold generator: reads the traced | all armoured  | data out      | armorsim tracer -> generator          |
|      | faces after steps 2-8, writes the A5  |               |               |                                       |
|      | band tags per unit and face (K9)      |               |               |                                       |

Steps 7 and 8 cannot be done in armour data alone. AS64 engine changes are dropped for now (owner 2026-11-29), so
the per-face table is only an idea (robz-as64-engine-ideas.md, idea 3). The working path:
- Split model volumes: a roof slab volume and a lower-glacis volume per hull. Model work per unit (.vol edit),
  each to be re-checked; it works on the original game and on AS64 alike. Worst cases first (the lower glacis and
  roof of the 30 most used tanks); the rest keep roof = belly for now.

DECIDED Q5, owner 2026-11-29: "split them, give me some outlines of specific models if you aren't 100 percent
sure". Model outlines per unit: robz-armour-split-outlines.md (another job; not written here).

PROPOSAL A3: steps 1-6 and 9 now in data; steps 7-8 by split volumes, worst cases first (Q5). Each unit is checked
by: armorsim `table` against a per-unit
reference sheet of real plates (thickness, slope, cast or rolled, [K] tag per row), `shot` at the four main faces,
then in game with `ingame/shottable.js` [T] for a sample of 10 units per step.

Do this first:
1. The audit report (step 1): a list, no change.
2. Steps 2 and 3: automatic, `--dry` first, 213 defs.
3. Step 4, open tops (feeds A9).
4. The reference sheet for the 30 most used tanks.
5. Split volumes, worst cases first, from the outlines in robz-armour-split-outlines.md (Q5 decided).

## A4. Far fragment ring as a chance by dummy entity

DECIDED Q4, owner 2026-11-29, word for word: "Dummy only for the fragment system, it applied it all he based
directly on their mass - filler". My reading (mine, not the owner's words): (1) the far fragment ring is done by
the dummy entity only, no hybrid; (2) it applies to ALL HE rounds, not only the big ones; (3) its strength comes
straight from the metal that becomes fragments, M_c = m_round - m_filler (the casing mass).
Canister is a separate thing: it stays as built, soft code only (owner: "This is just soft code for now"), and is
not part of this fragment system. The fragment carrier only reuses the same entity pattern.

### A4.1 The rule: casing mass sets everything

```
M_c = m_round - m_filler            kg, real masses
r_k = 3.188 x M_c^0.441 m           the v2 kill layer from metal (robz-blast-redesign-spec.md section 0)
rings: R1 1.15-1.6 r_k, R2 1.6-2.2 r_k, R3 2.2-3.0 r_k, each cut at 30 m (R16)
floor (QF1): M_c < 0.5 kg no carrier; 0.5-2 kg R1 only; 2 kg and up R1-R3
chance per man per ring: R1 0.26, R2 0.14, R3 0.07 (0.5 x (r_k / R)^2 at the ring middle), same for every round
```
> superseded by Part 3, P3.1 (15.8): r_k = Q x 4.24 x M_c^0.35 (robz-blast-redesign-spec.md 13.1).
> Corrected 2026-11-29, owner: "the amount of metal should make the chance of damage/kill rings larger. The overall kill
> range was supposed to stay about the same as when filler was just being factored in". The metal figure is the reach of
> the chance rings, not the kill radius; the blast rework waits for the owner's choice of option (robz-open-items.md
> N-42).

What M_c sets, plainly:
- Number of effective fragments: in proportion to M_c (more metal, more fragments) [I, Mott-type rule].
- Ring radii: through r_k, so a round with 10 x the metal throws its rings about 2.8 x as far (10^0.441).
- Chance per ring: fixed. Fragments grow as M_c, ring area as r_k^2 = M_c^0.88, so the density on a ring moves only
  as M_c^0.12 (x 1.7 from 0.5 kg to 40 kg) [I]. Keeping the chance fixed is the direct reading of the owner's line.
- No other factor: the spec's q per kind (rocket 0.9, grenade 1.0, mortar 1.0) is left out of the rings; none is
  needed to follow the owner's sentence. No mortar or air-burst factor (no fuze, Q9).

Entity pattern (the same as the canister carrier, robz-canister-study.md, built, not run in the game): one carrier
emitted at the burst by the round's explosion fx `entitygenerator` [V eStuffBullet.cpp:27-46;
eParticleGeneratorEntity.cpp:60-134], gravity 0, a delay per ring, sourceless blastwaves with a coded tiny energy
in the 0.0001-0.0002 band, below the min_energy 0.0002 line of the 8 ring-energy guards (soldiers only), read by the
human.inc dispatcher that rolls once per man per ring. Result: a wound (health to about 0.5-0.7; crew in the open:
+2-4 steps, A1.3), never a kill. It replaces today's fixed 200 E tail, which costs an AI soldier 60 HP and a
player-controlled one about 13 HP [V human.inc:786-793; eIA_Actor.cpp:692-704]: finding 4.
Carriers by class, not per round: the generator puts each round into an M_c class (steps of x 1.5) and its fx
names that class's carrier; one carrier def per class holds its ring radii and codes [design, T].
The fragment ring codes must not reuse the canister codes 0.000105-0.000195 [V human.inc:725-748]: the two share
one code list.

Where the inputs come from (read in the mod, not guessed):

| input    | mod data today                                                | what the generator uses                  |
|----------|---------------------------------------------------------------|------------------------------------------|
| m_round  | `{mass}` in each .ammo file (BALANCE.md 0zo) is the COMPLETE  | the projectile alone: `mass_kg` of the   |
|          | round (projectile + case + charge for fixed rounds), e.g.     | rules seed (E:\arsenal-tmp\wave1\        |
|          | shell/bullet75.fg.ammo:7 {mass 8.71}, bullet105.us.fg.ammo:7  | redesign\rules.tsv, "projectile or item  |
|          | {mass 19.08} [V]                                              | kg")                                     |
| m_filler | no key: no file under shell/ or reactive/ has a filler key    | `filler_kg` of the rules seed (from the  |
|          | (grep, 0 files) [V]; the game sees filler only through the    | filler audits robz-filler-audit-*.md and |
|          | blast layer energies that explosive_amount sums [V            | the GoH join; tag V or I per row)        |
|          | eIA_GameEntity.cpp:1053-1072]                                 |                                          |
| M_c      | not in the mod                                                | `metal_kg` of the seed = mass - filler   |

Nothing reads a mass at run time: the generator bakes the class into each round's fx. Using the complete-round
{mass} instead would count the brass case and propellant as fragments (75 mm: 8.71 - 0.62 = 8.09 kg against a
casing of 5.12 kg, +58 %). DECIDED QF2 (owner: "2 projectile only"): the input is the projectile alone; the
mod's `{mass}` key is NOT the input. GoH figures in the seed are masses in kg and are used as masses only.

### A4.2 Census: all HE rounds

"All HE" = every round whose burst throws a metal case: gun HE shells, autocannon HE, mortar bombs, rockets, hand
and rifle frag grenades, aircraft bombs and the off-map barrage stand-ins (bombing/). Left out: AP, APHE and APCR
(no burst in the open, or the burst is inside the target), HEAT and AT grenades (the jet does the work, the case is
thin), satchel and demolition charges and mines (little case), incendiary and smoke, and two seed rows that are not
HE (ammo/dshk_belt.ammo, ammo/shotgun.ammo). Source: the rules seed (420 rows), read-only; script
E:\arsenal-tmp\wave3\design2\census.js.

| kind             | rounds | both inputs | one missing | both missing | M_c range kg         |
|------------------|--------|-------------|-------------|--------------|----------------------|
| gun shells       | 101    | 90          | 10          | 1            | 0.585 (37 mm) - 1881 |
|   37-40 mm       | 8      | 8           |             |              | 0.585-1.003          |
|   45-57 mm       | 13     | 12          |             |              | 1.32-3.55            |
|   60-90 mm       | 34     | 30          |             |              | 4.45-10.5            |
|   100-128 mm     | 21     | 17          |             |              | 8.2-23.1             |
|   149-160 mm     | 13     | 13          |             |              | 29.6-42.3            |
|   170 mm up      | 12     | 10          |             |              | 60.7-1881            |
| autocannon       | 26     | 0           | 2           | 24           | -                    |
| mortar bombs     | 26     | 14          | 3           | 9            | 0.72-226             |
| rockets          | 16     | 14          | 0           | 2            | 1-30                 |
| grenades         | 17     | 11          | 5           | 1            | 0.118-0.708          |
| bombs, stand-ins | 11     | 0           | 0           | 11           | -                    |
| all              | 197    | 129         | 20          | 48           |                      |

Rounds that lack an input (68):
- autocannon, both: 20 mm zenite / fg (eng, ger, jap, rus, hun, ita, pol, generic, airplane), 25 mm zenite / fg,
  28 mm fg, 30 mm ger zenite, 37 mm zenite (ger, rus, us, generic), 40 mm zenite (hun x 2, us, generic x 2),
  ammo/ptr.fg; mass only: bullet20x105b_hun.fg, bullet25_fra.fg.
- gun shells, mass: Japanese 57, 75, 75s, 88, 105, 105l, 120; bullet90_ita.fg, bullet120.fg, bullet305; both:
  bullet600.ammo (pattern).
- mortars, both: mortar.fg, mortar50 / 60 / 76 / 81 / 120 .fg, mortar120.wgr42, bombing/mortar_explosion and
  mortar_explosion_60; mass: mortar90.fg, mortar120.rus.hefg, mortar150.fg.
- rockets, both: reactive/arl, reactive/swg41.
- grenades, both: ammo/dummy_grenade; mass: k98_grenade.fg, m1garand_grenade.fg, rifle_grenade, 5cm_grenade.fg,
  grenade/grenade_ap.pattern.
- bombs and stand-ins, both: air_bomb, air_bomb.small, air_bomb.stuff, air_bomb_il2, artillery_explosion (plain,
  small, 240, flaer, mega), outburst_nc, outburst_small_nc.
The off-map stand-ins have no real round: they take the inputs of the round they stand for (QF3, decided).

Split by the floor (QF1, decided), seed metal_kg:

| kind             | no carrier (< 0.5) | one ring (0.5-2) | three rings (>= 2) | input missing |
|------------------|--------------------|------------------|--------------------|---------------|
| gun shells       | 0                  | 13               | 77                 | 11            |
| autocannon       | 0                  | 0                | 0                  | 26            |
| mortar bombs     | 0                  | 3                | 11                 | 12            |
| rockets          | 0                  | 2                | 12                 | 2             |
| grenades         | 8                  | 3                | 0                  | 6             |
| bombs, stand-ins | 0                  | 0                | 0                  | 11            |
| all (197)        | 8                  | 21               | 100                | 68            |

No carrier: the hand grenades oto_mod35, type99, breda35, type97, hungarian_36m, hungarian_42m, m39, m24
(M_c 0.118-0.385). Of the 68 without an input, 19 need nothing [I]:
- 17 are below the floor anyway: every 20, 25, 28 and 30 mm autocannon row (casing well under 0.5 kg),
  ammo/ptr.fg, bullet20x105b_hun.fg and bullet25_fra.fg;
- 2 are not real rounds: ammo/dummy_grenade and grenade/grenade_ap.pattern.
Inputs to find before a build (49): 37 mm zenite x 4 and 40 mm zenite x 5 (just above the floor [I]); gun shells
x 11 (Japanese 57, 75, 75s, 88, 105, 105l, 120, bullet90_ita, bullet120.fg, bullet305, bullet600); mortars x 12;
rockets arl, swg41; rifle grenades k98_grenade.fg, m1garand_grenade.fg, rifle_grenade, 5cm_grenade.fg (may fall
below the floor once known [I]); bombs and stand-ins x 11.

Worked rings for five rounds (seed masses; rings in m, cut at 30 m):

| round           | m_round | m_filler | M_c   | r_k  | R1 (0.26) | R2 (0.14) | R3 (0.07)  |
|-----------------|---------|----------|-------|------|-----------|-----------|------------|
| F1 hand grenade | 0.60    | 0.06     | 0.54  | 2.4  | 2.8-3.9   | 3.9-5.3   | 5.3-7.3    |
| 50 mm Ger HE    | 1.88    | 0.166    | 1.71  | 4.0  | 4.6-6.5   | 6.5-8.9   | 8.9-12.1   |
| 75 mm HE        | 5.74    | 0.619    | 5.12  | 6.6  | 7.5-10.5  | 10.5-14.4 | 14.4-19.7  |
| 105 mm US HE    | 14.95   | 2.09     | 12.86 | 9.8  | 11.3-15.7 | 15.7-21.6 | 21.6-29.5  |
| 150 mm Ger HE   | 43.4    | 4.29     | 39.11 | 16.1 | 18.5-25.7 | 25.7-30.0 | cut (30 m) |

20 mm has no input in the seed (autocannon rows above); with a casing near 0.1 kg [I] r_k would be about 1.2 m and
the rings 1.3-3.5 m. The spec fit is made on shells: for small grenades r_k comes out short of the published hand
grenade radii [I]; that is a spec matter, not changed here.

### A4.3 Cost

| case                      | entities, blasts                   | note                                                |
|---------------------------|------------------------------------|-----------------------------------------------------|
| one HE burst              | 1 carrier, 2-3 sourceless blasts   | a ring at 2 r_k costs about 16 x the traces of a    |
|                           |                                    | kill-radius layer                                   |
| 10-gun 105 mm volley      | 10 carriers, 20-30 blasts in 1 s   | a 10-gun canister volley is about 380 [T]           |
| Wirbelwind, 4 x 20 mm     | 30 carriers, 60-90 blasts per s    | recoveryTime r(1800) [V gun/20mm_flak38_x4:4], read |
|                           | while firing                       | as rounds per minute [I]                            |
| single 20 mm Flak 38      | 7.5 carriers, 15-22 blasts per s   | recoveryTime r(450) [V gun/20mm_flak38:7] [I]       |
| busy match, worst case    | about 200 bursts per s: 4 quad and | about 200 carriers and 400-600 extra blasts per s,  |
|                           | 8 single autocannons plus 20 guns  | more than one canister volley every second [I, T]   |
|                           | and mortars                        |                                                     |
| busy match, floor 0.5 kg  | about 20-40 bursts per s, about    | DECIDED floor (QF1): 20-30 mm out; one blast for    |
|                           | 40-100 extra blasts per s          | 0.5-2 kg rounds; 37-40 mm fire rates [T]            |

So "all HE" is affordable for guns, mortars, rockets and grenades, but the 20-30 mm autocannons would carry most of
the cost for rings of 1-3.5 m that barely reach past their own burst. The floor (QF1, decided) takes them out:
the worst case drops from about 200 to about 20-40 bursts per second.

### A4.4 Consequences of a sourceless carrier

- Harms every side, friendly fire on or off, and gives no kill credit (R15 [V eInflictor.cpp:38-70;
  eIA_GameEntity.cpp:335-345]). Data cannot give the carrier a player. Since the ring only wounds, the lost credit
  is small; the friendly-fire part is real (own infantry 25 m from its own barrage rolls).
- A nearer man shields those behind on the same ray (R14 [V edamageblastwave.cpp:174-195]): bodies do stop
  fragments, so this is close to real.
- Windows break and the tank commander ducks (com_mode blast_hit row, tank.inc:1910-1930). The owner ruled for
  canister that these happen on purpose (no guard); the fragment ring follows the same ruling unless the owner says
  otherwise.
- rand crash about 1 in 4.3e9 per roll (R20): accepted.

Considered, not chosen (Q4): a hybrid with a coded tiny layer on the shell itself to 2 r_k (kill credit and friendly
fire through the gun's source [V eBullet.cpp:436-446; credit I/T]) and the carrier beyond. Its negatives: two
mechanisms with a hand-over radius where a man must not be rolled twice or missed; its gains are [I/T]; one more
layer in every HE file; a new branch in the human.inc dispatcher's `stuff ""` arm [V human.inc:716-723] that must
not collide with the canister codes or the 8 ring-energy guards; the far part keeps the carrier's drawbacks; no air
burst; and the owner asked for dummy entities.

Decided, owner 2026-11-29, word for word: "Fragments / 1 yes / 3 yes / 2 projectile only":
- QF1 yes: no carrier below 0.5 kg of metal, one ring for 0.5-2 kg, three rings above.
- QF2 projectile only: metal = projectile mass - filler, from the rules seed; the mod's {mass} is not the input.
- QF3 yes: air bombs and off-map artillery stand-ins are in the fragment system, with the same 30 m cap.

PROPOSAL A4 (Q4, QF1-QF3 DECIDED): dummy carrier only, for all HE incl. bombs and stand-ins, rings from the
projectile's metal, floor 0.5 / 2 kg, carriers by M_c class, a fixed chance per ring, cap 30 m.

## A5. HE against thick armour

### A5.1 Rule and recalibration

Plate rule: t_def = c x W^(1/3) (W filler kg); r = t_def / t_plate on the nominal plate. The old floor r 0.5 (S3)
gave nothing below it; the owner's points need damage at r about 0.2 (105 mm on a 180 mm front) and 0.3-0.35 (75 mm
on a Panther). New floor: r 0.15.

c = 32, DECIDED Q1 (owner 2026-11-29: "Plate constant, lets go with 32"); c 28 was considered, not chosen.
What c does in play, in plain words (c 28 kept only for comparison):
- c says how strong every HE shell counts against armour. A higher c makes each shell count as able to hurt a
  thicker plate, so its hits land in a higher band below: more broken fittings and more hidden wear per hit.
- c 32 is 14 % stronger than c 28 for every shell and every plate; it never turns a plate into a defeat by itself.
- 105 mm US HE (2.18 kg) on a 180 mm front: r 0.23 at c 32, 0.20 at c 28; both F1, the same in play (0.10 fittings,
  0.05 wear per hit). 75 mm HE (0.65 kg) on the Panther glacis 80 mm: r 0.35 at c 32 (0.346, on the F2 / F3 edge),
  0.30 at c 28 (F2): at c 32 a hit breaks fittings 0.25-0.40 and wears 0.15-0.30 by the edge, at c 28 0.25, 0.15.

| band | r         | fitting loss chance | wear step               | ceiling of the pool |
|------|-----------|---------------------|-------------------------|---------------------|
| F1   | 0.15-0.25 | 0.10                | 0.05 chance of one step | step 8 of 10        |
| F2   | 0.25-0.35 | 0.25                | 0.15                    | step 8              |
| F3   | 0.35-0.5  | 0.40                | 0.30                    | step 8              |
| L    | 0.5-0.6   | 0.60                | 0.5                     | step 9              |
| L    | 0.6-0.75  | 0.60                | 1 (sure)                | step 9              |
| H    | 0.75-1.0  | 0.80                | 2 steps                 | 10                  |
| D    | >= 1      | defeat              | defeat + 3              | 10                  |

Fittings: welds, bolts, hatch, MG ball, cupola, vision blocks, periscopes; turret ring jam from r 0.4. K5 sets the
fittings reference (HE 0.25, AP 0.45, riveted 0.05 lower, ring jam 0.4).

### A5.2 Table: r and band, c 32 decided (c 28, considered, not chosen, in brackets)

Fillers: 37 mm 0.075 kg, 50 mm 0.166, 75 mm 0.65 (M48 0.67 [K medium]), 105 mm US M1 2.18, 122 mm OF-471 3.6,
152 mm OF-540 5.9 ([K medium]); 105 mm German 1.38 (spec 12.4) is listed for the owner's point.

| shell      | t_def c32 (c28) | 30 mm          | 50 mm          | 80 mm          | 100 mm         | 180 mm         |
|------------|-----------------|----------------|----------------|----------------|----------------|----------------|
| 37 mm      | 13.5 (11.8)     | 0.45 (0.39) F3 | 0.27 (0.24) F2 | 0.17 (0.15) F1 | 0.13 (0.12) -  | 0.07 (0.07) -  |
| 50 mm      | 17.6 (15.4)     | 0.59 (0.51) L  | 0.35 (0.31) F3 | 0.22 (0.19) F1 | 0.18 (0.15) F1 | 0.10 (0.09) -  |
| 75 mm      | 27.7 (24.3)     | 0.92 (0.81) H  | 0.55 (0.49) L  | 0.35 (0.30) F3 | 0.28 (0.24) F2 | 0.15 (0.13) F1 |
| 105 mm US  | 41.5 (36.3)     | 1.38 (1.21) D  | 0.83 (0.73) H  | 0.52 (0.45) L  | 0.41 (0.36) F3 | 0.23 (0.20) F1 |
| 105 mm Ger | 35.6 (31.2)     | 1.19 (1.04) D  | 0.71 (0.62) L  | 0.45 (0.39) F3 | 0.36 (0.31) F3 | 0.20 (0.17) F1 |
| 122 mm     | 49.0 (42.9)     | 1.63 (1.43) D  | 0.98 (0.86) H  | 0.61 (0.54) L  | 0.49 (0.43) F3 | 0.27 (0.24) F2 |
| 152 mm     | 57.8 (50.6)     | 1.93 (1.69) D  | 1.16 (1.01) D  | 0.72 (0.63) L  | 0.58 (0.51) L  | 0.32 (0.28) F2 |

Bands are given for c 32 (decided); at c 28 (not chosen) a cell would drop one band (for example
75 mm on 100 mm F2 -> F1 border).
Rounding note: 75 mm on 80 mm is 0.346 at c 32 (just under the 0.35 edge, F2; 0.350 with the M48 0.67 kg), so
that cell is an ARM_BAND_EDGE case (A7).
Chances and wear steps per band: A5.1. Panther with 75 mm (c 32 / c 28): glacis 80 mm r 0.35 / 0.30 (F3 / F2),
front 100 mm 0.28 / 0.24, side 45 mm 0.62 / 0.54; on line of sight the glacis gives r about 0.17-0.2 (F1).

| what                                | rests on                                                                       |
|-------------------------------------|--------------------------------------------------------------------------------|
| floor 0.15, F1 covering r 0.20-0.23 | fitted to the owner's point 105 mm vs 180 mm                                   |
| F2 / F3 covering 0.28-0.35          | fitted to the owner's point 75 mm vs Panther                                   |
| fittings fail from about r 0.3      | trials [S]: 76 mm F-34 HE tore hatches, bolts, cupolas, rings; 75 mm HE tore   |
|                                     | StuG welds; 122 mm HE on Tiger II front burst a seam and the MG ball and       |
|                                     | started a fire (r 0.29 c28, 0.35 c34)                                          |
| sure light wear from 0.6            | lab bulge every time at r 0.65 [R] (He et al. 2023), blast-plate C5            |
| fitting and wear percentages        | unsupported                                                                    |
| c 32                                | DECIDED Q1 (owner 2026-11-29); c 28 considered, not chosen (finding 8, S4, K1) |

### A5.3 What breaks at low r and the guard

- F bands break fittings and add hidden wear by chance; they never kill a crewman directly and never give spall
  (spall starts at H and the engine's near-limit band, A6). A stun (crew_shock) may follow at F3.
- Guard 1, a single small shell never kills: an F hit adds at most one step and stops at step 8; L stops at 9; only
  H and D reach 10 (KO through the engine kill, R12).
- Guard 2, repeated HE wears a tank down: expected hits to step 8 at c 32: 75 mm on the Panther front (F2, p 0.15
  per hit plus fittings) about 50 hits, at F3 about 27; 105 mm US on a Tiger II front (F1, p 0.05) about 160.
  The pool is per component per half (S1), so the hits must land on the same half.
  > superseded by Part 3, P3.2 item 1: one pool per half for the whole vehicle (owner 15.1).
- Build: rate direct HE hits in `bullet_hit`, which has the shell class tag, the real face and the volume on AS2
  and AS64. The generator (A3 step 10) writes per unit and face which HE class falls in which band. A one-tick
  direct-hit tag (0.05 s) on every HE class from 75 mm up makes the blast path skip that tick (no double count);
  the blast path stays for near misses (E > 3.5 or the flag) and big blasts. This revises R4 (shell_big only).
- Class granularity: the big class 88-105 mm spans W 0.9-2.2, a t_def ratio of 1.34: one class can straddle a band.
  The generator takes the class's middle filler; an alert marks cells within 10 % of a band edge (A7).

PROPOSAL A5: floor r 0.15, bands F1-F3 by chance with ceiling 8, direct-hit rating in bullet_hit. Engine limit: the
nominal plate is per area (A3), so the face values are only as right as the A3 fixes.

## A6. Spall: body, engine and turret hits only

Owner: "Spall should be limited to body, engine, and turret hits". Part `spallgate` applied the volume limit to the
spall and crew-kill rows (data). Mantlet, owner 2026-11-29: "The mantlet is not excluded it should be always
considered the turret". Built, not run in the game: the gate counts mantlet, mantlet2, mantled and hole_man, and
the three older "turret_armor_spall" pool blocks run on every mantlet too (tag "spall_turret").
The planned `{delay 0.05 {if not "penetrated"}}` cannot work: a delay runs with
an empty command [V eInteractionEntity.cpp:166-168], and delay_ex keeps only the last call
[V eIA_Generic.cpp:103-127]. `pierce` fires per volume passed, a lodged burst gives no pierce event
[V eBullet.cpp:878-892], and bullet_hit runs before the armour test [V eBullet.cpp:835].

Tag-capture construction (spall C1, C8, C9, C34; K6, K7):

| step | where        | what                                                                                           |
|------|--------------|------------------------------------------------------------------------------------------------|
| 1    | bullet_hit   | only for volumes body*, turret*, mantlet, engine: tags `sp_pend`, `sp_c_<class>`,              |
|      |              | `sp_f_<face>`, `sp_v_<body|turret|engine>`                                                     |
| 2    | pierce       | remove `sp_pend` (also break_armor from sender "pierce"); a one-tick `pc_once` guard           |
| 3    | `{delay 0}`  | if `sp_pend` still there: roll from the tags, then clear all `sp_*`                            |
| 4    | lodged burst | its own state: heavy band once, no second internal roll                                        |
| skip |              | `shell_shattered`, ricochet, canister, bullet classes; failed HEAT gives no spall (K18)        |
> decided in Part 3, P3.2 item 7 (owner 14.2): step 4 is built as Part 4 W4.

Outputs: one seat per event, stun 0.60 / L 0.15 / S 0.10 / K 0.15 into A1 (unsupported); brittle plate x 1.4, tough
x 0.8 (`cast` tag, A3 step 9); d/t weight; +0.1 per pool step; the spall KO is dropped (F19). Bands: engine
near-limit 0.77-0.91 [V]; HE band H and D of A5. The band guess stays (an engine ratio event is ideas note 9).
Track, barrel, wheel and ricochet hits give no spall and no crew roll.

## A7. Alerts this design needs

Each alert: a name and a description; part `alerts` lists them in robz-script-alerts.md. Until then each place gets
`; ALERT-TODO <name>: <description>`. No flag name; only on the abnormal path.

| name                     | mechanism | fires when                                                                    |
|--------------------------|-----------|-------------------------------------------------------------------------------|
| INJ_NO_OCCUPANT          | A1        | a wound roll picks a role whose seat is empty                                 |
| INJ_LEVEL_BOTH           | A1        | a man or seat holds both `wnd_l` and `wnd_s` (the swap failed)                |
| INJ_MIRROR_ORPHAN        | A1        | a seat mirror tag stays while no man is seated in that role                   |
| INJ_REBUILD_FAIL         | A1        | after a `crew` event the rebuild did not reach a seated man (host route [T])  |
| INJ_HEALTH_ZERO          | A1        | health damage of a wound killed the man (the wound must never kill)           |
| INJ_FIRE_HOOK_MISS       | A1        | a reload hook (`fire "<place>"`) ran for a place the unit does not have       |
| INJ_MOVE_LIMIT_STUCK     | A1        | movement_limit still set while the driver seat has a fit man                  |
| INJ_COM_FORCED_OUT       | A1        | a seriously wounded commander is turned out (com_mode state disagrees)        |
| FIRE_ZONE_NONE           | A2        | a pierce reached no zone on a unit that has zone tags (face map gap)          |
| FIRE_FILL_OUT_OF_BAND    | A2        | fill fraction below 0 or above 3 x the reference                              |
| FIRE_DOUBLE_START        | A2        | a second fire starts while one burns (two handlers)                           |
| FIRE_ENGINE_ON_NO_ENGINE | A2        | engine fire on a unit without an engine volume                                |
| FIRE_OUT_BUT_BURNING     | A2        | the put-out branch ran while the burn effect still plays                      |
| FIRE_SPREAD_LOOP         | A2        | electrical -> compartment -> electrical spread ran twice                      |
| FIRE_EXPLODE_ZERO_LOAD   | A2        | an explosion is asked for while explosive_amount is 0 and no `prop_load` tag  |
| FIRE_LOAD_CLASS_MISSING  | A2        | a unit that carries ammunition has no class reference (light / medium /       |
|                          |           | heavy)                                                                        |
| FIRE_PROP_TAG_MISSING    | A2        | a unit with a gun has no `prop_load` tag                                      |
| FIRE_TOTAL_OVER_CAP      | A2        | the load asks for a blast above the ring cap or the 30 m radius (cut to the   |
|                          |           | cap)                                                                          |
| FIRE_REF_SHIFT           | A2        | a unit's standard load falls outside 0.5-1.5 of its class reference (v2       |
|                          |           | layers)                                                                       |
| FIRE_CHAIN_DEPTH         | A2        | a cook-off chain passes three steps (neighbour set off a neighbour ...)       |
| FIRE_KILL_BEFORE_BAIL    | A2        | crew killed by a fire before the bail window ended (old order still in place) |
| ARM_FACE_UNKNOWN         | A3, A5    | `hit_side` gave a value outside 0-5                                           |
| ARM_BAND_TAG_MISSING     | A5        | a direct HE hit found no band tag for its class and face                      |
| ARM_BAND_EDGE            | A5        | the generator put a cell within 10 % of a band edge (class straddle)          |
| HEW_POOL_OVER            | A5        | an F or L hit raised the pool above its ceiling (8 / 9)                       |
| HEW_DOUBLE_COUNT         | A5        | blast path and direct-hit path both counted one burst (tick tag missed)       |
| HEW_TICK_STUCK           | A5        | the one-tick direct-hit tag is still set a second later                       |
| SPALL_PEND_STUCK         | A6        | `sp_pend` still set after the `{delay 0}` roll                                |
| SPALL_NO_CLASS           | A6        | `sp_pend` without a `sp_c_*` or `sp_f_*` tag                                  |
| SPALL_WRONG_VOLUME       | A6        | a spall roll ran for a volume outside body, turret, mantlet, engine           |
| SPALL_AFTER_PIERCE       | A6        | a spall roll ran although pierce removed `sp_pend` in the same tick           |
| FRAG_CODE_OUT_OF_BAND    | A4        | a sourceless blast in the 0.0001-0.0002 band carries an unknown ring code     |
| FRAG_GUARD_LEAK          | A4        | a vehicle or fortify handler ran on a coded tail blast (guard missed)         |
| FRAG_CARRIER_LIVES       | A4        | a tail carrier still exists 1 s after its last ring                           |
| FRAG_RING_RADIUS_CAP     | A4        | a ring was asked for beyond 30 m and cut                                      |
| FRAG_MC_MISSING          | A4 gen    | ALERT-TODO: an HE round in scope has no projectile mass or no filler          |
| FRAG_MC_NOT_POSITIVE     | A4 gen    | ALERT-TODO: filler >= projectile mass (M_c 0 or below)                        |
| FRAG_MASS_COMPLETE_ROUND | A4 gen    | ALERT-TODO: M_c taken from the complete-round {mass} where a projectile mass  |
|                          |           | exists                                                                        |
| FRAG_CLASS_UNKNOWN       | A4        | ALERT-TODO: a round's fx names a carrier class that has no carrier def        |
| FRAG_BELOW_FLOOR         | A4        | ALERT-TODO: a carrier spawned for a round below the floor (QF1)               |
| FRAG_CODE_CANISTER_CLASH | A4        | ALERT-TODO: a fragment ring code equals a canister code (shared code list)    |
| FRAG_RING_NO_MAN_ROLL    | A4        | ALERT-TODO: a fragment ring reached a man and matched no fragment band        |
| OP_STATE_BOTH            | A9        | two exposure states set at once where only one may be (for example E0 and E3) |
| OP_STATE_STUCK_DOOR      | A9        | the boarding / leaving tag is still set 5 s after the `crew` event            |
| OP_EVAC_WITH_CREW        | A9        | evacuated state while a man is seated (operatable on)                         |
| OP_COM_UNKNOWN           | A9        | com_mode unit with neither `commander_down` nor a turned-out state readable   |
| OP_NO_CLASS              | A9        | a near burst reached an exposed vehicle without a shell class tag             |
| OP_DOUBLE_ROLL           | A9        | pressure and falling fragments both rolled for one man from one burst         |
| OP_INSIDE_NO_BAY         | A9        | an inside-burst roll on a unit without an open bay or open hatch              |
| OP_DEAD_VEHICLE          | A9        | an exposure roll ran on a burning or destroyed vehicle                        |

## A8. Decisions

### A8.1 The owner's words of 2026-11-29

Brief: "For the blast stuff / 1 that's fine but here needs to be a whole new system for injuries which were common
and the game does not track them. So abstractions are needed. / 2 fire had to do with where the ammo was loaded and
where the ammo came from / 3 how would we fix / 4 generate a dummy entity or multiple then. / Spall should be limited
to body, engine, and turret hits / No decision on the rest. / Thicker armor needs to be able to take damage from
smaller he rounds. 105 he can damage frontal 180 for reference and 75 damages things like panthers. / Give me a high
level overview / Also add to rules and for this to add error alerts to any scripts where something unexpected could
happened. All named and described, be thorough."
Later: "Where the ammo came from refere to hit location / Fire also still needs a percent chance from electrical and
engine fires. / We also need a realistic over pressure system for open topped and commander opened hatches to allow
pressure wave damage from indirect blast hits / Crew injuries only end when that person is replaced."
Later still: "Add it chance of falling fragments as well"; on what that was for: "For the open top vehicles"; then:
"Also vehicles that have been evacuated are considered to have their hatches opened up and thus more vulnerable. Same
case when the crew board or deboard animation plays".
On the explosion: "Explosion size is determined by the total explosives in the vehicle. Add more edge cases to this.
The amount of filler can also be assumed to load more racks thus increasing the chance." Then: "Robz already
calculates total explosives load vias s ripts" (via scripts).
On the A8.3 questions (2026-11-29), verbatim: "1) I don't understand / 2) give it 10, death is not needed / 3) yes /
4 what are the negatives I hybrid / 5 split them, give me some outlines of specific models if you aren't 100 percent
sure / 6 not relevant / 7 commander has his own vision which appears when he is up no? / 8 yes / 9 they can, but no
timed or proximity air burst yet exists so it's by chance. / 10 if they deboard from severe damage anyone can reboard
if it's not dead / Canister / This is just soft code for now".
Later the same day, after the plain explanation of Q1: "Plate constant, lets go with 32". On Q4: "Dummy only for
the fragment system, it applied it all he based directly on their mass - filler". On the fragment questions:
"Fragments / 1 yes / 3 yes / 2 projectile only".

### A8.2 What today's answers settle

| item                   | settled as                                                                                  |
|------------------------|---------------------------------------------------------------------------------------------|
| S7 (spall rule)        | spall only on body, engine, turret hits (volume limit, `spallgate`); spall KO dropped       |
| S3 (floor r 0.5)       | replaced by r 0.15 with the F bands (A5)                                                    |
| finding 1              | accepted; injury system A1 replaces the no-roll HE seat kills                               |
| finding 2              | settled: fire by rack position (hit location) and load; the ammunition-origin reading is    |
|                        | withdrawn;                                                                                  |
|                        | filler step removed                                                                         |
| finding 3              | fix path A3                                                                                 |
| finding 4              | chance by dummy entity A4                                                                   |
| Q4 far fragment ring   | "Dummy only for the fragment system ...": dummy carrier only, all HE, from M_c (A4); my     |
|                        | reading in A4; hybrid considered, not chosen                                                |
| QF1-QF3 fragments      | "Fragments / 1 yes / 3 yes / 2 projectile only": floor 0.5 / 2 kg, projectile metal, bombs  |
|                        | and stand-ins in (A4)                                                                       |
| explosion size         | from the live explosive_amount total through the spec curve, capped (A2.6); more load, more |
|                        | racks loaded (A2.2)                                                                         |
| finding 7              | absorbed into A5 (fittings fail in F bands)                                                 |
| S2 (hidden or visible) | partly: pool hidden, injuries and fires reported by damage_report                           |
| S5 (permanent modules) | unchanged; injuries add a crew side that ends only on replacement                           |
| open tops              | A9: pressure and falling fragments, one exposure scale incl. evacuated and boarding         |
| Q1, finding 8          | "Plate constant, lets go with 32": c = 32 for the A5 bands; c 28 considered, not chosen;    |
|                        | Part 1 S4 (c 28) is superseded by this, Part 1 left as written                              |
| Q2 injuries            | "give it 10, death is not needed": ten levels, the system never kills (A1.3)                |
| Q3 seat-held fallback  | "yes": wound kept on the seat if the man cannot be read back, until the game test (A1.4)    |
| Q5 roof, belly, glacis | "split them": split model volumes; outlines in robz-armour-split-outlines.md (A3)           |
| Q6 healed man          | "not relevant": dropped                                                                     |
| Q8 electrical fire     | "yes": small chance, marked unsupported (A2.4)                                              |
| Q9 tree and air bursts | "they can, but no timed or proximity air burst yet exists so it's by chance": A9.3          |
| Q10, finding 9         | "anyone can reboard if it's not dead": closed with today's behaviour (A9.1, A9.6); S8 reads |
|                        | as re-board by any side while not dead (pool full counts as dead [I]); S9 stays as proposed |
| canister               | "This is just soft code for now": data and scripts only                                     |

Still open, one line each:
- Finding 5 (scripts that cannot work): fixed only where A1-A9 use them (A6 delay, R2 latch).
- Finding 6 (flag table 127 of 128): a hard limit; everything here is tags.
  Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
  126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.
- Finding 10 (structures D8, C17, C18): untouched.
- S1, S6, S10, D10-D13: untouched.
> superseded by Part 3, P3.1: S1, S6, S10 answered (15.1, no engine work, 15.6); D10 by 15.7, D11 by 15.8.

### A8.3 Questions for the owner (after the answers of 2026-11-29)

| #   | state   | question or outcome                                                         | recommendation         |
|-----|---------|-----------------------------------------------------------------------------|------------------------|
| Q1  | DECIDED | c = 32 ("Plate constant, lets go with 32"); c 28 considered, not chosen     |                        |
|     |         | (A5.1)                                                                      |                        |
| Q2  | DECIDED | ten levels, the system never kills (A1.3)                                   |                        |
| Q3  | DECIDED | seat-held wound until the game test (A1.4)                                  |                        |
| Q4  | DECIDED | dummy carrier only, all HE, strength from M_c = projectile - filler (A4)    |                        |
| QF1 | DECIDED | "1 yes": no carrier below M_c 0.5 kg, one ring 0.5-2 kg, three from 2 kg    |                        |
| QF2 | DECIDED | "2 projectile only": metal = projectile - filler (seed); {mass} not used    |                        |
| QF3 | DECIDED | "3 yes": bombs and off-map stand-ins in, 30 m cap                           |                        |
| Q5  | DECIDED | split model volumes; outlines in robz-armour-split-outlines.md              |                        |
| Q6  | DROPPED | "not relevant" (healed man and his tag)                                     |                        |
| Q7  | OPEN    | "commander has his own vision which appears when he is up no?" Partly yes   | accept it as it is     |
|     |         | (A8.4): the man who turns out (gunner2, top MG) has his own wide view, but  | for now                |
|     |         | it is on while his seat is filled, up or down. Should going down take that  |                        |
|     |         | wide view away (a data change, [T]), or is it fine as it is?                |                        |
| Q8  | DECIDED | electrical fire at a small chance, unsupported (A2.4)                       |                        |
| Q9  | DECIDED | tree bursts happen in the engine; no fuze, air bursts by chance (A9.3)      |                        |
| Q10 | DECIDED | after a severe-damage bail anyone of any side may re-board if not dead;     |                        |
|     |         | finding 9 closed with today's behaviour (A9.1)                              |                        |

### A8.4 Q7 fact check: the man who turns out and his vision

Corrected 2026-11-29 (coordinator): the first check read the place "commander". The man who comes up through the
hatch is the place "gunner2" (the top MG man); the seat named "commander" does not move.

| fact                                                                                 | source                       |
|--------------------------------------------------------------------------------------|------------------------------|
| a tank gets tag "com_mode" when it has a place gunner2 (spawn) or crew in it (crew   | [V] tank/general_scripts_    |
| event); the com_mode define is called with anm(pose_mgun_pz6) mgun(mgun)             | defines.inc:111, :114, :159  |
| hatch up / down plays the animation on `with_linked_entity "gunner2"` and switches   | [V] vehicle.inc:57-83        |
| `weapon_work "%mgun"`; no sensor, visor or vision action                             | (define at :47-89)           |
| `crew_human_gunner` / `gunner_visible` give gunner2 its own visor "top", vision      | [V] tank_crew.ext:210-227    |
| "vehicle_top_mgun", on the MG bone; it overrides visor(main) of crew_human_visible   |                              |
| vehicle_top_mgun: h_fov 90, v_fov 180, vision_human; the gun sight tank_main-m:      | [V] vision_main.inc:104-108, |
| uncover 30, h_fov 25, v_fov 180, vision_optic (light tank_main-l, heavy -h)          | :148-153; tank_addon.ext:592 |
| a seat's visor counts its occupant on Link (`m_occupants++`) and drops it on Unlink  | [V] eGameEntityPlacer.cpp:   |
|                                                                                      | 248-252, :181-185            |
| a visor with seats and 0 occupants is not active; the sensor skips inactive visors   | [V] eActorVisor.cpp:29-31;   |
| for what it collects and for its sight range                                         | eSensor.cpp:585, :610        |
| the man's own sensor is off in this visible seat (turnoff sensor), so he sees only   | [V] tank_crew.ext:31;        |
| through "top"                                                                        | eGameEntityPlacer.cpp:279-281|
| `crew_51_human` and `crew_61_human` give gunner2 visor "tur3" instead: a second-     | [V] tank_crew.ext:289-297,   |
| turret gun sight (tank_main-l on bone foresight5, tank_multyturret.ext), e.g. on   | :309; tank_multyturret.ext:  |
| M3 Grant, Challenger A30 (split not read); crew_52 gives "tur3" to gunner3          | 15-18; tank_crew.ext:299-302 |

Counts in entity/-vehicle (grep, files incl. .inc): 122 name gunner_visible or crew_human_gunner ("top"); 5 name
crew_51 / 52 / 61 ("tur3"); 45 name place gunner2 directly by other macros or blocks, visor not split [I].

Answer: partly yes. The man who turns out (gunner2) has his own, much wider view ("top": 90 degrees, human vision,
against the gun sight's 25 degree optic) on the tanks that use that seat macro. But it is tied to the seat being
filled, not to the hatch being up: going down does not take it away [V data and engine]. Multi-turret tanks with
crew_51 / 61 give gunner2 a gun sight instead.

What it means for the design, data-only options:
- Accept it as it is: buttoning up costs only the top MG; the wide view stays (no work, no risk).
- Two seats: a closed gunner2 seat (visor main or none) and the visible seat with "top"; hatch up / down moves the
  man between them. Needs seat moves from script, which no known action does [T].
- Turn the view off when down: no script action touches a visor or sensor, so not possible in data [V by the
  coordinator's grep of game/interaction/*.cpp, not repeated here].
Only the first option needs no game test.

## A9. Open tops, open hatches: pressure wave and falling fragments

The owner asked for a realistic overpressure system for open-topped vehicles and commander-opened hatches, then a
chance of falling fragments, and then that evacuated vehicles and the board / leave animation count as hatches open.
"Realistic" binds the numbers: the light-open review found that lethal overpressure reaches only 2-3 m for 105 mm
and 3-5 m for 155 mm, where fragments already kill, and that most open-top crew losses came from fragments over the
rim (air and tree bursts, mortars, grenades) [K medium/high]. So the system has two mechanisms, and the fragments
one carries most of the effect.

### A9.1 Exposure states: one scale

| state | meaning                        | how the script knows           | pressure            | falling frag         |
|-------|--------------------------------|--------------------------------|---------------------|----------------------|
| E0    | closed, crewed                 | none of the below              | 0                   | 0                    |
| E1    | commander turned out           | tagged `com_mode`, not         | 0.3, commander only | 0.15, commander only |
|       |                                | `commander_down`, not          |                     |                      |
|       |                                | `hatch_mode_down` [V           |                     |                      |
|       |                                | vehicle.inc:47-89]             |                     |                      |
| E2    | crew boarding or leaving       | `crew` event on the host [V    | 0.5                 | 0.3                  |
|       |                                | eHuman.cpp:270-303] sets tag   |                     |                      |
|       |                                | `ex_door`, a delay of 2 s      |                     |                      |
|       |                                | clears it [T length]           |                     |                      |
| E3    | evacuated (no crew, hatches    | `operatable off` [V            | contents only       | 0.3, contents only   |
|       | open)                          | eActor.cpp:904-913] sets       |                     |                      |
|       |                                | `ex_evac`; `operatable on`     |                     |                      |
|       |                                | clears it                      |                     |                      |
| E4    | open-topped                    | `armor_open_top` group tag     | 1.0                 | 1.0                  |
|       |                                | (spec 4.3), always             |                     |                      |

All factors unsupported. E1 to E3 are the owner's "hatches open" states; E4 is the open fighting compartment.

Engine lines behind the states:
- com_mode: three player states, `hatch_mode_up` (always out), `hatch_mode_down` (always in), neither (out, ducks
  for 10 s on a hit) [V vehicle.inc:47-89]; tank.inc ducks on blast_hit with chance 0.8 [V tank.inc:1910-1930].
  Only units with the com_mode define have a readable state (6 uses in vehicle.inc, 3 in tank.inc; unit count [T]);
  other tanks count as E0, or get a per-unit tag `ex_com_out` if their model shows the commander out [I].
- The `board` events fire on the man, not the vehicle: board off when he starts out through a door
  [V eGameEntityBoarderWalker.cpp:301-308], board on when he is seated [V :614-618]. The vehicle sees only `crew`
  on/off. So E2 is a stand-in: a tag set on `crew`, cleared by a delay. A delay runs with an empty command
  [V eInteractionEntity.cpp:166-168], so the clearing delay must only remove a tag (no condition on the target);
  delay_ex keeps only the last call [V eIA_Generic.cpp:103-127], which is right here (a new crew event restarts).
- Re-boarding, owner Q10 (2026-11-29): "if they deboard from severe damage anyone can reboard if it's not dead".
  That is today's behaviour: CanCrew checks the owner only while the vehicle is operatable, so an emptied tank can
  be crewed by any side [V eActorFSM.cpp:133-140]. It refuses only a tank tagged `abandoned` [V :134], which the
  mod sets 15 s after the `leave_unit` path and with it makes the tank a wreck (broken, not repairable, player -1)
  [V vehicle.inc:1175-1215]; the severe-damage bails (crew_emit, e.g. turret destroyed) do not set it
  [V tank/general_scripts_defines.inc:425-438]. No bail lock is added (crew-repair C1 dropped; finding 9 and the
  re-board part of S8 closed with today's behaviour; S9, when a player tank bails, is unchanged). An evacuated
  tank stays E3 until any crew is seated and the E2 tag has cleared.

### A9.2 Pressure wave (real thresholds)

Incident overpressure, Kinney-Graham, ground burst taken as 1.8 x charge, bare TNT = upper bound (cased shells give
less) [K high method, I values]; thresholds Bowen et al. DASA-2113: eardrum from about 35 kPa, lung injury threshold
about 200-400 kPa, 50 % lethal several hundred kPa for shell-length pulses [K medium].

| shell (TNT kg)      | 35 kPa | 100 kPa | 200 kPa | 500 kPa |
|---------------------|--------|---------|---------|---------|
| 50 mm (0.17)        | 3.0 m  | 1.8 m   | 1.4 m   | 0.9 m   |
| 75 mm (0.65)        | 4.8 m  | 2.9 m   | 2.1 m   | 1.4 m   |
| 81 mm mortar (0.6)  | 4.7 m  | 2.8 m   | 2.1 m   | 1.4 m   |
| 105 mm (2.18)       | 7.2 m  | 4.3 m   | 3.2 m   | 2.2 m   |
| 120 mm mortar (3.0) | 8.0 m  | 4.8 m   | 3.6 m   | 2.4 m   |
| 155 mm (6.6)        | 10.4 m | 6.3 m   | 4.6 m   | 3.1 m   |

Effect on an exposed man (factor 1.0); the roll is factor x chance:

| band        | effect                      | numbers     |
|-------------|-----------------------------|-------------|
| >= 500 kPa  | K 0.5, else S               | unsupported |
| 200-500 kPa | S 0.4, L 0.4, else stun 3 s | unsupported |
| 100-200 kPa | L 0.3, stun 3 s             | unsupported |
| 35-100 kPa  | stun 2 s (deafened), L 0.05 | unsupported |

A closed hatch stops it: E0 is 0 (a buttoned tank is not hurt by these pressures through its roof [I]). E3 has no
pressure effect on contents (pressure does not light ammunition). The script knows distance only through the blast
energy at the vehicle: the generator turns each radius into a min_energy threshold per shell class from the mod's
blast curves [I], or the coded ring of A4 gives the band directly.

Burst inside (a grenade or mortar bomb into an open bay or open hatch, or HE that burst after penetrating): the
reflected pressure in a closed space is far higher than in free air [K medium, general]; light-open C6: 80 % one
killed and one seriously wounded, the rest stunned (figures unsupported). Detection: the core layer
(d < 0.2 m) inside the bay volume `vol_open_top` [T]; for E1 a hatch volume does not exist, so E1 has no inside case.

### A9.3 Falling fragments

A chance that fragments of a near burst come down into the vehicle over the rim or through an open hatch and hurt
the crew (and, for E3, the contents).

| band (layer of the burst) | 105 mm   | 155 mm    | chance at factor 1.0   |
|---------------------------|----------|-----------|------------------------|
| E >= 1.5 (ring)           | to 3.9 m | to 7.2 m  | K 0.15, S 0.25, L 0.15 |
| kill layer (r_k)          | to 10 m  | to 15.5 m | S 0.05, L 0.10         |
| tail (A4 rings)           | to 20 m  | to 31 m   | L 0.05                 |

Shape from light-open C2 [I; shape on K medium], values unsupported. Modifiers: metal mass by class (fragment count
grows with case mass: x W_case / W_case(105), capped 0.5-2.0 [I]); mortar bombs x 2 (C5: 0.15 -> 0.30, higher side
spray, plunging) [K medium, factor N]. E3 contents: per near burst in the kill layer, ammunition fire 0.05, one
module (radio, sight) 0.10; unsupported.

Air bursts, owner Q9 (2026-11-29): "they can, but no timed or proximity air burst yet exists so it's by chance."
- Shells can burst in trees; there is no timed or proximity fuze, so an air burst is a chance event, not a fuze
  model. No raised carrier and no air-burst factor in the script: the earlier x 3 and the mortar emulation are gone.
- What sets the chance: whether the shell meets a tree on its path, so the map's trees around the target, the
  angle of fall (mortar bombs and howitzer shells come down steeply into the crowns, flat guns rarely do) and the
  trees' collision for shells [I, T].
- The script cannot tell a tree burst from a ground burst (no height or source position test). A tree burst is
  rolled like any burst by its band at the vehicle; its real extra effect over an open top is not modelled [I].

Engine limits and what the chance does about them:
- Ground-burst rays may not get in over the rim [T] (light-open sect. 3, C3). The chance roll does not trace into
  the bay: it rolls on the vehicle's own blast_hit (any volume of the vehicle that the burst reaches), so the rim
  geometry no longer decides it.

### A9.4 One roll per man per burst

Per burst and exposed vehicle: one rand. The pressure bands take the first part of [0, 1), the fragment bands the
next part, the rest is nothing. So one burst gives one man one outcome, never two (OP_DOUBLE_ROLL). The man is drawn
among the exposed seats: E1 the commander only; E2 the man in the door and the seat nearest it [I]; E4 all seats.
At most one K per burst outside the inside-burst case.

### A9.5 Cost

One tag check (`if tagged ex_*` or the open-top group) at the top of the vehicle's blast_hit: closed, crewed tanks
pay that alone. An exposed vehicle within a band pays one rand and one branch per burst. No new entity, no new blast,
no flag name. The E2 delay is one per crew event.

### A9.6 Exploits and edge cases

| case                                       | what happens                                                            |
|--------------------------------------------|-------------------------------------------------------------------------|
| player keeps hatches shut for free         | today buttoning up costs only the commander MG (weapon_work off) [V     |
|                                            | vehicle.inc:54-59]; no vision cost: E1 is a free choice. No data lever  |
|                                            | for vision exists: the gunner2 "top" view stays on up and down (A8.4);  |
|                                            | left free for now, A8.3 Q7 (engine: ideas note 4)                       |
| player empties a tank to dodge crew losses | the men outside are soldiers and take full blast; the tank goes E3 and  |
|                                            | its contents roll; re-boarding is E2                                    |
| crew ordered out and in under fire         | E2 twice per cycle: two exposed windows                                 |
| bots that never re-board                   | E3 holds until the tank is destroyed or taken; contents rolls only      |
| enemy re-crews a bailed tank (Q10)         | allowed while not dead (today's behaviour); E2 on boarding, then E0     |
| wounded men re-board (A1.4)                | they bring their level back with them; seat-held fallback: fit (Q3)     |
| burning or knocked-out vehicle             | no exposure rolls (OP_DEAD_VEHICLE)                                     |
| open-topped vehicle                        | always E4; E1 not used; E2 still adds nothing (already 1.0)             |
| half-tracks, carriers, open armoured cars  | belong in E4 (light-open C4); the group list is an A3 step 4 item       |
| SdKfz 222 with mesh roof                   | E4 for fragments, no inside-burst case (mesh stops grenades)            |
| commander out on a unit without com_mode   | E0 unless the unit gets `ex_com_out` [I]                                |

Alerts: OP_* rows in A7. PROPOSAL A9: one exposure scale E0-E4, pressure by the real kPa radii, falling fragments as
the main cause, one roll per burst. Engine limits that forced choices: board events go to the man, so E2 is a timed
tag; rim rays [T] and no fuze (air bursts only by chance in trees, Q9), so fragments are a chance on the vehicle's
blast_hit, not a trace. Re-boarding by anyone while not dead is today's behaviour (Q10).

Not run in the game.

# Part 3: the owner's answers of 2026-11-29 (batch 2) and what they change

Written 2026-11-29 (wave 9, notes job). Part 3 wins over Parts 1 and 2 where they differ. Source of the answers:
robz-open-items.md N-27 (letters i, k to v) and N-28, and the stage 1 rules of the safety rework. Script lines
are cited against a snapshot of the mod taken 2026-11-29 20:52 (tank.inc 5112 lines then, md5
e0786e603c9d65169ccbee1f124c19be; other jobs are writing tank.inc, it had 5174 lines at 21:00). Each line number
comes with its handler name: the build finds the place by the handler text, not by the number.
Not run in the game.

## P3.1 The answers, and what each replaces

| ref  | owner's words                                      | replaces (part, section, line as read)                   |
|------|----------------------------------------------------|----------------------------------------------------------|
| 14.1 | "no keep double damage"                            | nothing removed: a shot through two volumes counts       |
|      |                                                    | twice; no once-per-shot tag is added (Part 1 7.4 stays   |
|      |                                                    | as a note only)                                          |
| 14.2 | "sure"                                             | A6 step 4 (:1273) is decided: a shell that bursts inside |
|      |                                                    | the plate gets its own state, one roll of the heavy band |
| 14.4 | "yes"                                              | the wall ladder: spec 4.1 table and 3.1 fixed points     |
|      |                                                    | (spec 13)                                                |
| 14.5 | "yes"                                              | bunkers split in three classes (spec 13.3)               |
| 15.1 | "one per half"                                     | Part 1 0 item 4 (:36), S1 (:423, "per component per half |
|      |                                                    | (4)"), A5.3 guard 2 (:1243): ONE pool per half, 2 per    |
|      |                                                    | vehicle                                                  |
| 15.2 | "It should be treated as dead"                     | the KO of the pool and of today's counters becomes an    |
|      |                                                    | engine kill of the body (`mp_destroy`), not a tag only   |
| 15.3 | "yes"                                              | module breaks and bail-outs go into the damage report;   |
|      |                                                    | the pool stays hidden (Part 1 S2 :424 was already this)  |
| 15.4 | "yes"                                              | Part 1 5.1 list: permanent parts as proposed, with the   |
|      |                                                    | exceptions of P3.2 item 4                                |
| 15.5 | "bail as they already do in robz"                  | Part 1 0 item 7 (:45), 6.2 (:309-330), test 7 (:394), 9  |
|      |                                                    | step 4 (:415); A1.3 B2 / B5 "bail score" (:540, :545);   |
|      |                                                    | A1.6 (:638); A2.3 (:757), A2.4 (:772): no bail score at  |
|      |                                                    | all                                                      |
| 15.6 | "no"                                               | Part 1 S10 (:432, "later"): towed guns and mortars are   |
|      |                                                    | out of the pool system for good                          |
| 15.7 | "us tests in cold war"                             | spec 12.3 source line (:789): the Mk 82 / Mk 84 miss     |
|      |                                                    | table is the owner's figure from US Cold War tests; no   |
|      |                                                    | document at hand                                         |
| 15.8 | "go with 0.35"                                     | A4.1 r_k line (:1004); spec 0 (:28), 12.2 (:727), D11    |
|      |                                                    | (:691)                                                   |
| 15.9 | "move them in to the curve and sjust where needed" | A2.6 explosion rows (:826, :856) and every hand-written  |
|      |                                                    | big blast or script blast wave (spec 13.4 lists them)    |
| -    | "Add to notes no writing engine work for now."     | Part 1 0 item 9 (:49), 4.2 (:222, E1), 9 step 6 (:417),  |
|      |                                                    | S6 (:428): no AS64 engine step is planned. The face      |
|      |                                                    | change is already idea 5 of robz-as64-engine-ideas.md;   |
|      |                                                    | nothing is added                                         |

## P3.2 The design on one screen (scripts and data only, both games)

1. POOL. One hidden ladder per vehicle half: FRONT and REAR. Hull, turret and engine hits all feed the half the
   blast came from (`hit_side` front / back, the only two sides the engine gives in a blast, F1). 10 rungs per
   half, never repaired, rung thresholds per unit from `safetygen`. Not on towed guns, mortars or soft vehicles.
2. KO = DEAD. Rung 10 of either half: damage report "Knocked Out" (red, as today), crew out as today
   (`crew_emit`), then `{call "mp_destroy"}` (tank/general_scripts_defines.inc near :1187: components body
   break, stat_break, components body destroy). The engine then counts the vehicle dead, so bots stop firing at
   it [I from the define, T]. The same call goes into today's two tag-only KOs (P3.4 items 1 and 2).
3. REPORTS. Every module break and every bail-out writes one damage report line (the owner's red text style).
   The pool is never shown: no rung, no per cent.
4. PARTS THAT STAY BROKEN (Part 1 5.1, 15.4): gun barrel / recoil, sight, turret ring, final drive and
   transmission, engine, torsion-bar suspension, hull structure: `components X destroy`, never field-repaired.
   Exceptions as decided: periscope heads and vision visors stay repairable; an ammunition fire is a knock-out
   (KO = dead, item 2); an engine fire is a chance (A2.3 odds without the bail score). Track links, road
   wheels, antenna and radio stay repairable as Part 1 said.
5. BAIL. Today's RobZ bail stays as it is: combat_capable_check.inc "Early Bailing" at 10_dam and the counter
   rows that call `crew_emit`. No bail score, no new bail rule, no veterancy line. The 6.2 table, the A1.3 score
   column, the A1.6 score bullet and the A2 score numbers are dropped.
6. OUT OF SCOPE. Towed guns and mortars: no pool, no rungs, no module rules. They keep today's scripts.
7. BURST INSIDE THE PLATE (14.2). A shell that gets into the plate and bursts there (no `pierce` event, A6) has
   its own state: one roll of the heavy band (A5 band H) on the struck half; no spall roll and no blast-wound
   roll on top. Built as package 4 of Part 4.
8. DOUBLE COUNTING STAYS (14.1). A round that passes two volumes counts in both; no once-per-shot tag.
9. NO ENGINE STEP. All of the above is scripts and data. Per-face pools wait on idea 5 of the engine ideas note.

## P3.3 What did not change

- Part 2 A1 (injuries, 10 levels, the system never kills), A2 fire causes and the load-driven explosion size,
  A3 armour data path, A4 fragment ring by dummy entity (now with exponent 0.35), A5 HE against thick armour
  (c 32), A6 spall on non-penetrating hits only, A9 open tops and hatches.
- Ranges: nothing in this work changes a range.

## P3.4 Facts read for this part [V read in the snapshot unless tagged]

1. tank.inc :43-62, `{on "delay_tag"` branch "cumulative_damage_blast_to_armor": the blast-counter KO writes
   "Knocked Out From Armor Fatigue", sets able select 0 and able repaired 0, notify_break, tags add "destroyed",
   crew_emit. No `mp_destroy`: the vehicle is not dead to the engine [V read, I effect, T].
2. tank/safeties/combat_capable_check.inc :1-21 "cumulative_damage_knockout": the same tag-only KO.
3. `mp_destroy` is already called at tank.inc :477, :961, :1579 and vehicle.inc :1107.
4. tank.inc :20-64 includes damage_counter_blast_add1..10 and combat_capable_check_blast; :66-74 include
   penetration_safety, damage_counter, combat_capable_check, blast_safety, contact_safety (0 lines, empty) and
   general_scripts_defines.
5. tank/safeties/blast_safety.inc, 3089 lines: volumes body :3, turret :1030, engine :2057; sides front / back /
   left / right / top, of which left, right and top never fire from a blast (F1). Locks `blasted_<vol>_<side>`
   are set and never removed (F2). Ring guard `min_energy 0.0002`, alert robz_ring_guard_sourced at :3085.
6. The tank explosion blasts are fixed per class, not one c4 5 (A2.6 :826 holds for light tanks only): armored
   car c4 3, light c4 5, medium c4 10, heavy c4 15 (tank.inc `_explosion` handlers :2121, :2251, :2397, :2562),
   each with a c4 2 layer picked by the load. Spec section 13.4 lists every such place.

Not run in the game.

# Part 4: build sheet (stage 2 work packages)

Written 2026-11-29 (wave 9, notes job). For separate build jobs. Not run in the game.

Rules that hold for every package:
- Paths are under the mod's `resource\` folder (E:\RobZ Realism\robz realism mod 1.31.0\resource) unless they
  start with `tools/` (C:\dev\as64\src) or `notes/` (E:\RobZ Realism\notes). NEW = the file does not exist today.
- Script lines are from the 2026-11-29 20:52 snapshot (P3 head). Find each place by its handler text.
- Tags only: the script flag table is at 127 of 128 names, so no package adds a flag name. Tag counts below are
  new tag NAMES (a name used on many units counts once) [I, estimates until written].
  Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
  126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.
- Alerts follow robz-script-alerts.md: `{con "ROBZ-ALERT robz_<name>: <sentence>, in <file> <handler>"}`, one
  dated comment, one row in section 6.1 (run-time) or 6.2 (static) of that note, cost at most one test or one
  timer on the normal path. The A7 names (upper case, Part 2) map to this scheme: INJ_ -> robz_injury_,
  FIRE_ -> robz_fire_, ARM_ -> robz_armour_, HEW_ -> robz_hew_, SPALL_ -> robz_spall_, FRAG_ -> robz_frag_,
  OP_ -> robz_open_; the rest lower case (INJ_NO_OCCUPANT -> robz_injury_no_occupant).
- Static proof for every script package: `mow_script_lint` / tools/ialint on the changed files (0 new errors),
  `mow_script_check`, and the ialint flag table still at 127 or less. Text files stay CRLF; cp1251 comment bytes
  kept.
  Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
  126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.
- Every change line in RobZ notes: CHANGES.md and BALANCE.md at the git root, plus robz-open-items.md (main
  session).

## P4.1 The packages

### W1. Old blast counters off, and what is dead already

- Player sees: no more "Knocked Out From Armor Fatigue" from the old blast counter; blasts no longer stack the
  old 1_dam_b .. 22_dam_b steps. Until W2 lands a vehicle takes no blast wear beyond the engine's own.
- Writes: set/interaction_entity/tank.inc (`{on "delay_tag"` :20-64: drop the includes of
  tank/safeties/damage_counter_blast_add1..10.inc and combat_capable_check_blast.inc; :66-74 drop the
  blast_safety.inc and contact_safety.inc includes). The 12 files in tank/safeties (blast_add1..10,
  combat_capable_check_blast.inc, blast_safety.inc) are left on disk, unreferenced, with a header line
  "retired 2026-11-29, see notes/robz-safety-redesign-plan.md Part 4 W1" (keeps the history; delete later).
  1 file changed, 12 headers.
- Dead already (nothing to do but note it): damage_counter_blast_add7.inc is never called; the checks for
  0_dam_b and 22_dam_b in combat_capable_check_blast.inc :631 / :677 test tags nothing adds; the left / right /
  top branches of blast_safety.inc (F1); contact_safety.inc is empty.
- Reads: tank.inc, tank/safeties/*.inc.
- Needs first: nothing. MUST ship in the same release as W2 (or W2 ships first), else blasts wear nothing.
- Alerts: none added. Retire in robz-script-alerts.md 6.1: the blast half of robz_damage_counter_no_row and of
  robz_damage_check_no_total (status "retired" for the blast files); robz_ring_guard_sourced keeps its other 7
  places and loses the blast_safety one.
- Tags: 0 new; frees the 22 `N_dam_b` tags and the `blasted_<vol>_<side>` locks.
- Static proof: no `damage_counter_blast_add` or `blast_safety` include left in tank.inc; tank.inc still parses.
- Game tests: plan 8 test 1 (blast reaches hull and turret, no old KO report); test 9 (canister: no wear).

### W2. Pool include and rung table, one per half, KO = dead

- Player sees: HE wear builds up unseen; a vehicle worn through on one half is knocked out and DEAD (burning
  wreck rules of the engine, bots stop shooting it [T]).
- Writes: NEW set/interaction_entity/tank/safeties/safety_pool.inc (the `{on blast_hit}` feed: half from
  `hit_side`, band from the r bands of A5, rung steps up, rung 10 = KO); NEW
  NEW set/interaction_entity/tank/safeties/safety_rungs.inc (the shared rung table, from `safetygen`);
  set/interaction_entity/tank.inc (one include line where blast_safety.inc was; add `{call "mp_destroy"}` after
  `crew_emit` in the two tag-only KOs: tank.inc `{on "delay_tag"` "cumulative_damage_blast_to_armor" :43-62 if
  W1 keeps it, and tank/safeties/combat_capable_check.inc :1-21 "cumulative_damage_knockout").
  2 NEW, 2 changed.
- Reads: A5 bands (Part 2), Part 1 3.3, tank/general_scripts_defines.inc `mp_destroy` (near :1187).
- Needs first: tools `safetygen` (tools/safetygen, being built by stage 1) for the rung table; W13 for the unit tags
  (until then the pool runs on class tags, a fallback table in safety_rungs.inc).
- Alerts: robz_pool_half_unknown (hit_side neither front nor back: final `else`, none on the normal path);
  robz_pool_rung_tag_missing (a tracked armoured unit with no rung tag reached the feed: final `else` of the
  rung chain); robz_pool_ko_twice (a KO branch ran on a unit already tagged "destroyed": one test per KO).
- Tags: 20 rung tags (`pf_1`..`pf_10`, `pr_1`..`pr_10`, unary, swapped) + the rung-set tags from safetygen
  (102-130 sets, Part 1 0 item 5) = about 125-150 names [I]. Tags have no name table limit like flags [I, the
  flag limit is the only one read].
- Static proof: safetygen --check on the mod (every armoured def has one rung-set tag; no unit in two sets);
  no towed gun or mortar def carries a rung tag (15.6).
- Game tests: plan 8 tests 2-5 (152 mm on Tiger front / Pz IV side, 105 mm ring guard, Mk 82 / Mk 84 stand-ins,
  ten 75 mm on a T-34 side), test 11 (two clients, tags equal). New: a KO by the pool, then check the engine
  counts it dead (bots switch target; the unit is not selectable; score shows a kill).

### W3. Module rules with reports

- Player sees: a red damage report line for every broken module and every bail-out; gun barrel, sight, turret
  ring, final drive / transmission, engine, torsion bar and hull structure stay broken after a repair truck;
  periscope heads, visors, track links, road wheels, antenna and radio still repair.
- Writes: NEW set/interaction_entity/tank/safeties/safety_modules.inc (module break rules and report lines);
  set/interaction_entity/tank.inc (one include; the repair hooks :1447-1471 read, not changed if the permanent
  parts use `components X destroy`, eRepair.cpp:811). 1 NEW, 1 changed.
- Reads: Part 1 5.1-5.3, properties/robz/volumes.inc, the volume census of Part 1 5.2.
- Needs first: W2 (the pool rung decides when a module breaks from wear).
- Alerts: robz_module_volume_unknown (a module rule asked for a component the unit lacks: final `else`);
  robz_module_destroyed_repaired (a permanent module is whole again after a repair: one test in the repair
  hook).
- Tags: about 8 (`mod_<part>_gone` for the permanent parts that have no engine component) [I].
- Static proof: every component name in safety_modules.inc exists in at least one vehicle def (census script).
- Game tests: plan 8 test 6 (repair truck on destroyed gun_breech and pool 7: part stays, pool stays); spec 9
  test 8 (optics and fuel drum at 5 m from 75 mm).

### W4. The burst-inside-the-plate state

- Player sees: a shell that sticks in the plate and bursts there hurts like one heavy hit: one heavy-band roll,
  not spall plus blast wounds.
- Writes: set/interaction_entity/tank/safeties/safety_pool.inc (W2's file, one branch); set/interaction_entity/
  tank.inc `damage_process_bullet_hit` (:935-1023, the tag capture of A6 step 1). 0 NEW, 2 changed.
- Reads: A6 (Part 2), A5 band H.
- Needs first: W2 and W5 (same handler as the spall tag capture).
- Alerts: robz_hew_lodged_no_half (a lodged burst with no half tag: final `else`).
- Tags: 1 (`sp_lodged`) [I].
- Static proof: lint; the lodged branch is reached only when `sp_pend` is still set (A6 step 3 order).
- Game tests: NEW, not in the old lists: 50 mm HE on a Tiger front at contact, 20 shots: one heavy roll each,
  no spall roll in the tag dump.

### W5. Spall only on hits that do not penetrate

- Player sees: spall casualties only from hits that did not go through; a penetration no longer rolls spall on
  top of its own kill odds.
- Writes: set/interaction_entity/tank.inc `damage_process_bullet_hit` (:935-1023: the armor_spall /
  turret_armor_spall ladder, its spall rows :1151-1179 and :1203-1207), the A6 tag capture in bullet_hit and
  pierce, and the `{delay 0}` roll. 0 NEW, 1 changed.
- Reads: A6, F18, F19.
- Needs first: nothing; W4 after it. tank.inc is shared: see P4.3.
- Alerts: robz_spall_pend_stuck, robz_spall_no_class, robz_spall_wrong_volume, robz_spall_after_pierce (A7).
- Tags: the A6 set: `sp_pend`, `sp_c_<class>` (about 6), `sp_f_<face>` (5), `sp_v_<vol>` (3), `pc_once` = about
  16 [I]. Frees the flag names of the old ladder (armor_damage, armor_heavydamage, armor_spall, turretarmor_*,
  armor_hit) if the owner drops its third step (needs the owner, O7).
- Static proof: no spall row runs before the pierce test; the flag count falls or stays.
- Game tests: plan 8 test 8 (non-penetrating against penetrating 122 mm); spec 9 test 12 (internal 0.68 vs
  0.75).

### W6. Crew injuries (A1)

- Player sees: wounded crew work slower (reload, aim, drive) by ten levels; a wound never kills.
- Writes: NEW set/interaction_entity/tank/safeties/safety_injury.inc; set/interaction_entity/tank.inc (include,
  the `crew` event rebuild); set/interaction_entity/human.inc (the seat mirror on the man, A1.4). 1 NEW, 2
  changed.
- Reads: A1.1-A1.6 (without the bail score bullet of A1.6, 15.5).
- Needs first: W5 (spall is a main cause and feeds the wound roll).
- Alerts: robz_injury_no_occupant, robz_injury_level_both, robz_injury_mirror_orphan, robz_injury_rebuild_fail,
  robz_injury_health_zero, robz_injury_fire_hook_miss, robz_injury_move_limit_stuck,
  robz_injury_com_forced_out (A7).
- Tags: `wnd_1`..`wnd_10`, `wnd_l`, `wnd_s`, `inj_<role>_b1` mirrors (about 6 roles) = about 18 [I].
- Static proof: lint; every role named in the injury table is a seat name of at least one def.
- Game tests: NEW: spall casualties on a T-34 crew, level read by a tag dump; replace the man, the wound goes.

### W7. Fire (A2)

- Player sees: fires by cause (ammunition by rack zone, engine, electrical); ammunition fire = knock-out and
  dead; engine fire a chance to put out; the explosion grows with the load carried.
- Writes: NEW set/interaction_entity/tank/safeties/safety_fire.inc; set/interaction_entity/tank.inc (include;
  the four class `_explosion` handlers :2121, :2251, :2397, :2562 take their blast from the load, W12 sets the
  curve); properties/robz/vehicle.inc (rack zone tags, if the generator writes them there).
  1 NEW, 2 changed.
- Reads: A2.1-A2.7, without the bail score numbers of A2.3 / A2.4 (15.5).
- Needs first: W2 (KO = dead path), W13 (zone tags per unit) for the full version.
- Alerts: the 13 FIRE_ rows of A7 as robz_fire_* (drop FIRE_KILL_BEFORE_BAIL's bail-window wording: bail is
  today's).
- Tags: zone tags (TB, FR, HF and the rest of A2.2, about 8), `prop_load` steps, fire state 4 = about 17 [I].
- Static proof: every tracked armoured def has at least one zone tag (static check
  robz_static_fire_zone_none).
- Game tests: plan 8 test 10 (open-top Wespe and closed StuG under one barrage); NEW: 20 pierces into the ready
  rack of a Sherman, ammunition fire = dead in every case.

### W8. Far fragment ring by dummy entity (A4), exponent 0.35

- Player sees: men farther from a big shell die by chance; small shells reach a little farther than today,
  very big ones less far (spec 13.1).
- Writes: set/interaction_entity/dummy.inc (the carrier blocks, beside the canister carriers :469-702, codes
  kept apart from canister codes); NEW entity/service/slicer/frag_carrier_<class>.def (one per carrier class,
  about 6); NEW entity/fx/weapon/frag_tail_<class>.def (about 6); set/interaction_entity/human.inc (the ring
  dispatcher band for fragment codes, next to {on "canister_ring"}); ammo fx lines through `blastscale --write`
  (set/stuff/shell, set/stuff/reactive, set/stuff/grenade, set/stuff/bombing). about 12 NEW, 2 changed,
  the ammo family through W10.
- Reads: A4.1-A4.4, spec 13.1 (0.35), QF1-QF3.
- Needs first: `blastscale` (tools/blastscale, being built by stage 1); the fragment codes chosen against the 19
  canister codes.
- Alerts: robz_frag_code_out_of_band, robz_frag_guard_leak, robz_frag_carrier_lives (one timer per shot),
  robz_frag_ring_radius_cap, robz_frag_ring_no_man_roll; static robz_static_frag_mc_missing,
  robz_static_frag_mc_not_positive, robz_static_frag_class_unknown, robz_static_frag_code_canister_clash.
- Tags: 0 new on units (the carriers are sourceless blasts; codes are energies, not tags).
- Static proof: robz_static_canister_code_off_band still 0; no fragment code equals a canister code; every
  round above M_c 0.5 kg has a carrier class (QF1).
- Game tests: spec 9 tests 1, 2, 3, 10, 11.

### W9. Open tops and hatches (A9)

- Player sees: crews of open-top vehicles and men turned out get hurt by near bursts and falling fragments.
- Writes: NEW set/interaction_entity/tank/safeties/safety_open.inc; set/interaction_entity/tank.inc (include;
  the com_mode duck handler, `blast_hit` near :2249). 1 NEW, 1 changed.
- Reads: A9.1-A9.6.
- Needs first: W6 (the roll gives wounds).
- Alerts: robz_open_state_both, robz_open_state_stuck_door, robz_open_evac_with_crew, robz_open_com_unknown,
  robz_open_no_class, robz_open_double_roll, robz_open_inside_no_bay, robz_open_dead_vehicle (A7).
- Tags: exposure states E0-E3 and the door tag = about 5 [I].
- Static proof: every `armor_open_top` def has an open-bay state tag.
- Game tests: spec 9 test 6; plan 8 test 10.

### W10. Blast profile through `blastscale --write`

- Player sees: blasts sized by real filler: shells, mortars, rockets first; then charges, mines, grenades.
- Writes: ammo files in set/stuff/shell, set/stuff/reactive, set/stuff/bombing (first run), then
  set/stuff/explosive and set/stuff/grenade (second run). 202 files generated (spec 12.2 roster) [V spec].
  Written only by the tool, with its undo copy.
- Reads: tools/blastscale rules (NEW), E:\arsenal-tmp\wave1\redesign\rules.tsv seed.
- Needs first: the owner's choice O6 (how the per-kind factor follows the new exponent); the jobs now writing
  ammo and gun files are done (the tool writes the same files).
- Alerts: static only (the tool's own checks; one row in 6.2 per check it adds).
- Tags: 0.
- Static proof: `blastscale --check` 0 faults; no `range` key changed (diff shows blast lines only).
- Game tests: spec 9 tests 1, 2, 3, 7, 9.

### W11. Fixed points and the material ladder (walls, bunkers)

- Player sees: brick and concrete hold against small HE, break to medium and big shells; field bunkers and
  pillboxes need heavy guns; embrasures are the weak part.
- Writes: properties/construction_generic.inc (the armor_* classes, spec 13.3 figures; new classes for field
  bunker, pillbox, embrasure); entity defs in entity/new_entity/beton (bunker_01_*, bunker_win_01/02, tunnel),
  entity/construction/social/fortification (dot_pz_*), entity/construction/entourage (dot_sandbags) and their
  x/ ruin stages: each gets its new class name (the sort is O8). 1 changed + about 20-40 defs [I].
- Reads: spec 4, 13.3; walls.records.md (wave 8).
- Needs first: W10 (the figures and the new shell energies land together, 14.4 / 14.5).
- Alerts: static robz_static_wall_class_missing (a fortification def with no armor class of the ladder).
- Tags: 0.
- Static proof: every def in the three folders has one ladder class; no class keeps the old figures.
- Game tests: spec 9 test 4 (panels at 0.5 m steps); NEW: 75 / 105 / 150 mm at a field bunker and a pillbox.

### W12. Hand-written big blasts and script blast waves onto the curve

- Player sees: script explosions (tank cook-offs, fuel barrels, demolition charges, falling shells) sized like
  the shells and charges they stand for.
- Writes: set/interaction_entity/tank.inc, cannon.inc, car.inc, vehicle.inc, explosive.inc, railway.inc,
  human.inc, construction/special.inc, new/tank_sounds.inc (every `blastwave` line of spec 13.4). 9 changed.
- Reads: spec 13.4 list, the curve from tools/blastscale.
- Needs first: W10 (the curve in use); W7 for the four class `_explosion` handlers.
- Alerts: none run-time (fixed numbers); static robz_static_blast_off_curve (a blastwave line in the scripts
  not on the curve and not in the keep list of spec 13.4).
- Tags: 0.
- Static proof: the static check above; the keep list (muzzle blasts, metal-hit blasts, canister rings, nuke).
- Game tests: spec 9 test 9 (2 kg dynamite); NEW: a heavy tank cook-off, men at 5-30 m.

### W13. Unit tags from `safetygen --write`

- Player sees: nothing by itself; every vehicle gets its own rung set and zone tags.
- Writes: vehicle defs (entity/-vehicle/** families; the tool lists them), or one generated include
  properties/robz/safety_tags.inc (NEW) if the defs take a tag block by include [I, the tool decides].
  285 armoured defs (Part 1 0 item 5).
- Reads: tools/safetygen (NEW) output.
- Needs first: the jobs now writing vehicle defs are done; W2 table format fixed.
- Alerts: static robz_static_pool_rung_none, robz_static_fire_zone_none.
- Tags: counted in W2 and W7.
- Static proof: safetygen --check 0 faults after the write; undo copy present.
- Game tests: through W2 and W7.

## P4.2 Order and what runs in parallel

| wave | packages              | why this order                                                                   |
|------|-----------------------|----------------------------------------------------------------------------------|
| A    | W10 (first run), W5   | W10 is the tool run on ammo files; W5 is tank.inc damage_process_bullet_hit only |
| B    | W1 + W2 (one release) | the pool replaces the old counters; W13 not needed for the class fallback        |
| C    | W3, W4, W8            | W3 and W4 after W2; W8 needs only W10's fx lines and dummy.inc                   |
| D    | W6, W11, W12          | W6 after W5; W11 and W12 after W10                                               |
| E    | W7, W9, W13           | W7 after W2 and W13 data; W9 after W6; W13 when the def jobs are done            |

Parallel within a wave only where the files differ (P4.3). W10 second run (charges, mines, grenades) can go any
time after the owner sees the small-round table (O6).

## P4.3 Shared files that force a sequence

| file                                                  | packages touching it         | rule                          |
|-------------------------------------------------------|------------------------------|-------------------------------|
| set/interaction_entity/tank.inc                       | W1, W2, W3, W4, W5, W6, W7,  | one job at a time; order W5,  |
|                                                       | W9, W12                      | W1+W2, W3, W4, W6, W9, W7,    |
|                                                       |                              | W12                           |
| set/interaction_entity/human.inc                      | W6, W8, W12                  | W8 (dispatcher), W6 (mirror), |
|                                                       |                              | W12                           |
| set/interaction_entity/dummy.inc                      | W8 (W12 reads the inventory  | W8 alone                      |
|                                                       | box table :1730)             |                               |
| set/interaction_entity/tank/safeties/blast_safety.inc | W1 (retire)                  | W1 only; nothing else edits   |
|                                                       |                              | it                            |
| properties/construction_generic.inc                   | W11                          | W11 alone, after W10          |
| tank/safeties/safety_pool.inc (NEW)                   | W2, W4                       | W2 then W4                    |

## P4.4 Needs the owner (plain questions; recommendation first)

| #   | question                               | what happens in the game                | recommend                   |
|-----|----------------------------------------|-----------------------------------------|-----------------------------|
| O1  | "One per half": two pools for the      | two pools: a turret hit and a hull hit  | two pools (front / rear)    |
|     | whole vehicle (front and rear, hull    | from the front wear the same pool, KO   |                             |
|     | and turret share), or front and rear   | comes sooner; four pools: hull and      |                             |
|     | for the hull and again for the turret? | turret wear apart, KO needs more hits   |                             |
|     |                                        | on one part                             |                             |
| O2  | The pierce counter (penetration_safety | keep: penetrations still add their own  | keep                        |
|     | and damage_counter, the 0_dam ..       | steps and "Early Bailing" stays as RobZ |                             |
|     | 30_dam steps and the early bail): keep | does it today; fold: one wear total for |                             |
|     | it beside the new pool, or fold it     | all hits, but the present bail trigger  |                             |
|     | into the pool?                         | has to be rebuilt                       |                             |
| O3  | Switch off the old blast counter the   | same day: no gap and no double wear;    | same day                    |
|     | day the new pool arrives, or earlier?  | old first: a release where HE wears     |                             |
|     |                                        | nothing but engine damage               |                             |
| O4  | When a vehicle is knocked out by wear, | bail out: men run out and can fight on  | bail out                    |
|     | does the crew bail out alive, or die   | (as today); die: no crew left to        |                             |
|     | with it?                               | recover the wreck                       |                             |
| O5  | Does "keep double damage" also cover   | yes: a direct HE hit adds its hit step  | no, one count per path pair |
|     | one shell counted twice by two paths   | and its blast step; no: a one-tick tag  |                             |
|     | on the same part (its direct hit and   | makes it count once (the two-volume     |                             |
|     | its own blast)?                        | case still counts twice)                |                             |
| O6  | With 0.35, should each kind (grenades, | refit: each kind keeps its average      | refit                       |
|     | autocannon, mortars) be rebalanced so  | reach, big shells shorter, small ones a |                             |
|     | its average reach stays, or keep       | little longer; hold: an F1 grenade      |                             |
|     | today's factors?                       | kills to 8.3 m, 20 mm HE to 5.3 m       |                             |
| O7  | The old armour-hit ladder in tank.inc  | drop: penetrations follow only the new  | drop                        |
|     | (1st hit report, 2nd body break, 3rd   | rules and flag names are freed; keep: a |                             |
|     | dead): drop it with the old spall      | third hit on the same vehicle still     |                             |
|     | rows, or keep it?                      | kills it regardless of armour           |                             |
| O8  | Which bunker class does each bunker    | a pillbox class on a field bunker makes | the list as sorted          |
|     | model get (the list in spec 13.3 sorts | it almost proof against field guns; the |                             |
|     | them by folder)?                       | reverse makes a pillbox fall to a 75 mm |                             |
| O9  | The Goliath: script blast c4 30 or the | c4 30: smaller than its ammo file; the  | the ammo file               |
|     | 47 core of its ammo file?              | core: one figure for both               |                             |
| O10 | Injury level 10: no death (as you      | no death: level 10 is the worst state,  | no death                    |
|     | said), or death? One open item says    | the man lives; death: the wound can     |                             |
|     | level 10 can kill.                     | kill at the cap                         |                             |
| O11 | Shells that shatter on thick armour:   | open since the shatter job; it decides  | settle it before W5         |
|     | the rule for "thick" is still open.    | whether a shattered shell rolls spall   |                             |
|     | Settle it before the spall work?       | or not                                  |                             |

## P4.5 Found while reading (snapshot lines)

| where                                                 | what happens                                                 |
|-------------------------------------------------------|--------------------------------------------------------------|
| tank.inc :43-62 "cumulative_damage_blast_to_armor"    | KO by tag only, no mp_destroy: not dead to the engine [I, T] |
| tank/safeties/combat_capable_check.inc :1-21          | the same tag-only KO for the pierce counter                  |
| tank.inc :72, tank/safeties/contact_safety.inc        | included but empty (0 lines)                                 |
| tank.inc :33-34, damage_counter_blast_add7.inc        | the add7 branch is never reached; the file is never called   |
| combat_capable_check_blast.inc :631, :677             | test 0_dam_b and 22_dam_b, which nothing adds                |
| blast_safety.inc, all `blasted_<vol>_<side>` locks    | set, never removed (F2): a part takes its blast step once    |
|                                                       | per game                                                     |
| blast_safety.inc left / right / top blocks            | never run from a blast (F1): about 9 of 15 blocks are dead   |
| blast_safety.inc class chains, `else "light_tank"`    | a bare string, not `tagged "light_tank"`; what the engine    |
|                                                       | does with it is [I, T]                                       |
| tank.inc :935-1023 damage_process_bullet_hit          | the armor_spall ladder uses flag names; its 3rd step calls   |
|                                                       | mp_destroy on a third hit by class (F19)                     |
| tank.inc :1151-1179, :1203-1207                       | spall rows roll before the pierce test (F18)                 |
| tank.inc sound rows `{delay 0.1 {if not "penetrated"` | the delay test already runs in the mod; A6 says such a delay |
|                                                       | "cannot work" because penetrated is a set flag. Which is     |
|                                                       | right is [T]                                                 |
| tank.inc `_explosion` :2121, :2251, :2397, :2562      | c4 3 / 5 / 10 / 15 by class; A2.6 :826 says c4 5 for all     |
| tank.inc sdkfz303 "explosion" :2762-2764              | Goliath c4 30, not the 47 core of                            |
|                                                       | set/stuff/reactive/goliath.ammo                              |
| fortify/damage_counter_fortify.inc                    | a separate copy of the counter; nothing in Part 1-3 covers   |
|                                                       | fortify                                                      |
| parts.inc :49 (E:\arsenal-tmp\wave8\walls.records.md) | a dead branch (350), read by the walls job                   |

Not run in the game.

# Part 5: S10 done, the gun blast wear pool (2026-12-05)

Owner question: "Old robz had a safety with cannons for blast it make sure they still died and they also worse are
those still in?" Owner decision: "Add the wear pool". This reverses P3.1 15.6 ("no", towed guns and mortars out of
the pool). Built by job gunwear: set/interaction_entity/robz_gun_wear.inc (new), entity.set (include), cannon.inc
(one blast_hit feed per gun class block). Not run in the game: every figure below is [T].

## P5.1 What was there before [V read]

- One-blast kills in cannon.inc: small_weapons above E 1.1, medium_weapons 2.2, big_weapons 3.3, mgun_tripod 1.1,
  flak18a / flak36a 3.3 off the shield, nebelwerfer body 4. All call explosion.
- Engine armour wear (eGameEntityArmor.cpp): a layer breaks body or turret when 5E / durability reaches 1:
  armor_mortar E 1.6, armor_light 2.0, armor_medium 3.0, armor_heavy 4.0 (properties/cannon_armor.ext). Wear sums
  per damage spot within the damage radius only, so blasts from different points rarely add up [I].
- So a gun hit by many blasts each below its line never died. The old RobZ blast safety was tanks only.

## P5.2 Design

- Class basis: the crash classes robz_gun_g0..g4 and robz_gun_fixed (props on every one of the 180 live gun defs,
  census E:/arsenal-tmp/wave23/gunwear/census.tsv). The small/medium/big_weapons props are not used: many guns
  carry none (leFH 18, MG tripods).
- Feed: each class block of cannon.inc runs ("robz_gw_feed_<class>") on blast_hit. blast_hit fires once per
  layer, so every layer of a shell counts by its own energy [I].
- Gates per layer: ring guard min_energy 0.0002 (canister ring codes); dead gun (tag destroyed, able exploded);
  source: stuff weapon, gun, mrl, fg, grenade or throwable. Script blastwaves (muzzle blasts of the own gun and of
  neighbours, crate and vehicle explosions) carry no source and wear nothing [I].
- Bands: the tank edges E_k x r^1.5 (r 0.15 0.25 0.35 0.5 0.6 0.75 1), wear as the tank pool: f1 0.05, f2 0.15,
  f3 0.30 chance of one step (ceiling N-2); l1 0.5 chance, l2 one step, h two, d three steps (to the knock-out).
  Change from the tank pool: l1 and l2 have no ceiling below the knock-out. A gun has no closed hull; sight,
  recoil system, tyres and crew are open to fragments [E].
- Knock-out at step N: {call "explosion"}, the path of today: through the nx gate a quiet wreck for guns without a
  meaningful HE load (small guns, mortars, MG stands), the explosion otherwise. No damage report. Never repaired.
- Tags: gw_1..gw_8 (one, swapped up), gw_go scratch, gw_unspawned_said. No flag names.
- No intermediate rungs: the existing gun part outcomes (robz_tear.inc shield, wheel, stand, turret; pierce rows)
  are bound to the volume a blast hits and already fire by energy; hanging them on rungs would count them twice.

## P5.3 The table [E]

| class | E_k | N | f1     | f2     | f3     | l1     | l2     | h      | d   | members (defs)                      |
|-------|-----|---|--------|--------|--------|--------|--------|--------|-----|-------------------------------------|
| g0    | 1.1 | 4 | 0.0639 | 0.1375 | 0.2278 | 0.3889 | 0.5112 | 0.7145 | 1.1 | MG tripods, stands, mortars (46)    |
| g1    | 2.0 | 5 | 0.1162 | 0.25   | 0.4141 | 0.7071 | 0.9295 | 1.299  | 2.0 | Pak 36, leIG 18, 20 mm flak (31)    |
| g2    | 3.0 | 6 | 0.1743 | 0.375  | 0.6212 | 1.061  | 1.394  | 1.949  | 3.0 | Pak 40, ZiS-3, 25 pdr, leFH 18 (40) |
| g3    | 4.0 | 7 | 0.2324 | 0.5    | 0.8283 | 1.414  | 1.859  | 2.598  | 4.0 | Pak 43, 17 pdr, sFH 18, ML-20 (35)  |
| g4    | 4.0 | 8 | 0.2324 | 0.5    | 0.8283 | 1.414  | 1.859  | 2.598  | 4.0 | Long Tom, 8 inch, Morser 18 (16)    |
| fixed | 2.0 | 5 | as g1  |        |        |        |        |        |     | MG stands, flak, Karl (12)          |

Reasoning [E]:
- E_k is the one-blast kill line of the class today: g0 the small_weapons / mgun_tripod line 1.1, g1 armor_light 2.0,
  g2 armor_medium 3.0, g3 and g4 armor_heavy 4.0. Band d starts at E_k, so the pool never undercuts today's kill.
- N: the tank pool has 10 steps behind a closed hull. A gun has its working parts in the open, so fewer steps; one
  more step per heavier class (4 to 8) for the larger, stiffer carriage. Fragments hurt the same sight and recoil
  parts on a heavy gun, so g3 and g4 share the band edges and differ only in N.
- fixed uses g1: the class holds MG stands (would fit g0), 20 and 37 mm flak (g1) and Karl (would fit g4).

## P5.4 Worked examples (shells to the wear knock-out; "kill" = the one-blast kill of today comes first)

Layers at the gun (shell presets, set/stuff/shell/.presets and properties/robz/weapon.inc):
81 mm at 3 m 1.2 + 0.1, at 6 m 0.531 + 0.1; 75 mm at 3 m 1.2 + 0.1, at 6 m 0.582 + 0.1; 105 mm at 3 m 3.5 + 1.5
+ 0.1, at 6 m 1.5 + 0.1; 150 mm at 3 m 2.14 + 1.5 + 0.1, at 6 m 1.5 + 0.1. Mean of 20000 runs (sim.js), min.

| gun                | 81 @3 | 81 @6 | 75 @3 | 75 @6 | 105 @3          | 105 @6 | 150 @3           | 150 @6 |
|--------------------|-------|-------|-------|-------|-----------------|--------|------------------|--------|
| 37 mm Pak 36 (g1)  | 5     | never | 5     | never | kill (3.5>2.2)  | 3      | 1 (engine break  | 3      |
|                    |       |       |       |       |                 |        | 2.14 [I] or pool)|        |
| Pak 40 (g2)        | 12 (6)| never | 12 (6)| never | kill (3.5>3.3)  | 6      | 2                | 6      |
| leFH 18 (g2)       | 12 (6)| never | 12 (6)| never | engine break    | 6      | 2                | 6      |
|                    |       |       |       |       | [I]; else 2     |        |                  |        |
| 81 mm mortar (g0)  | kill  | 4 (3) | kill  | 4 (3) | kill            | kill   | kill             | kill   |
| MG tripod (g0)     | kill  | 4 (3) | kill  | 4 (3) | kill            | kill   | kill             | kill   |

"never" = fringe band only (ceiling N-2): light shells at 6 m wear a gun down but never finish it alone. A light gun
survives one medium-HE near miss but not many: the Pak 36 survives two 105 mm at 6 m and dies on the third.

## P5.5 Open points

- Engine spot wear stays as it is and runs beside the pool; a gun may die by either.
- Script blasts (crates, vehicles) do not wear guns [I]. A blast with stuff tests in the game decides [T].
- Game checks: open items N-235.

Not run in the game.
