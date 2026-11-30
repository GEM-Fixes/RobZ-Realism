# RobZ armour split: how to split, the 30 most used tanks, outlines where not sure

Read-only analysis, date 2026-11-29. Planning only. Nothing here was run in the game [T].
No game file, model file or tool file was changed. Scratch data: E:\arsenal-tmp\wave4\splitoutlines\.

| item        | value                                                                                                |
|-------------|------------------------------------------------------------------------------------------------------|
| owner ask   | "split them, give me some outlines of specific models if you aren't 100 percent sure"                |
| date of ask | 2026-11-29                                                                                           |
| follows     | robz-safety-redesign-plan.md, section A3 steps 7-8 (marked "model")                                  |
| mod read    | E:\RobZ Realism\robz realism mod 1.31.0 (base game paks through the repo vfs, read only)             |
| tools used  | armorsim table --json, tools/lib/model mdl.js + vol.js, scratch scripts (node, read only)            |
| status      | plan, not run in the game [T]; Gates of Hell reference added 2026-11-29                              |
| result      | 30 models: 30 SURE after the owner answers of 2026-11-29 (8 before Gates of Hell, 22 after the read) |

Tags for game facts: [V] read in code or data, with path:line. [I] inferred. [T] needs an in-game test.
Tags for real plate values: [R] read in this session, [K] known from a named document (see the list below),
[S] second-hand, [N] no source. A model is NOT SURE when a plate that matters is only [K lo], [S] or [N].
No web page or book was read in this session, so there is no [R] value in this note.
[G] = read in a Gates of Hell file in this session (real mm, see section 3), with file:line.
Owner 2026-11-29: "You can use the gates of hell models and mod models for how to build their armor plates".
Owner 2026-11-29, later: "Assume goh is right"; "Spaced plates are their own thing."; "Build the cast factor in but
comment it"; "If versions are different and the only option in robz then just bring the info over and note it".
So a [G] figure now wins over [K], [S] and the mod value (see 4 intro, 6.3, 6.5, 6.6).
Game or mod data (Gates of Hell included) is never used as the source of a real thickness.

Documents behind the [K] values (title, author, year, my confidence in the figures I give from it):

| id  | document                                                                     | conf |
|-----|------------------------------------------------------------------------------|------|
| D1  | Jentz & Doyle, Germany's Tiger Tanks: D.W. to Tiger I, Schiffer, 2000        | hi   |
| D2  | Jentz & Doyle, Germany's Tiger Tanks: VK45.02 to Tiger II, Schiffer, 1997    | hi   |
| D3  | Jentz & Doyle, Germany's Panther Tank, Schiffer, 1995                        | hi   |
| D4  | Jentz & Doyle, Panzer Tracts No. 4-3, Pz.Kpfw. IV Ausf. H und J, 2001        | med  |
| D5  | Jentz & Doyle, Panzer Tracts No. 9, Jagdpanzer (Jagdpanther, JgPz IV, 38(t)) | med  |
| D6  | Zaloga, T-34/76 Medium Tank 1941-45, Osprey New Vanguard 9, 1994             | hi   |
| D7  | Jentz & Doyle, Panzer Tracts No. 8, Sturmgeschuetz (StuG III, StuH 42)       | lo   |
| D8  | Jentz & Doyle, Panzer Tracts No. 1, 2 and 3 series (Pz I, Pz II, Pz III)     | lo   |
| D9  | Jentz & Doyle, Panzer Tracts No. 18, Pz.Kpfw. 38(t)                          | med  |
| D10 | Zaloga, IS-2 Heavy Tank 1944-73, Osprey New Vanguard 7, 1994                 | med  |
| D11 | Hunnicutt, Stuart: A History of the American Light Tank, Presidio, 1992      | med  |
| D12 | Fletcher, Cromwell Cruiser Tank 1942-50, Osprey New Vanguard 104, 2006       | med  |
| D13 | Fletcher, Matilda Infantry Tank 1938-45, Osprey New Vanguard 8, 1994         | med  |
| D14 | Fletcher, Valentine Infantry Tank 1938-45, Osprey New Vanguard 2?            | lo   |
| D15 | Jentz & Doyle, Panzer Tracts No. 8-? Sturmpanzer (Brummbaer)                 | lo   |

## 1. How a split is done in this game's data

Main finding: the premise "a split needs a new volume" is mostly wrong. Every volume already has six own
thickness slots, and the armour macro only hides them when its area value for that side is not 0.
So most wrong plates (roof against belly, the glacis on the free "right" slot, the turret front roof) are fixed
in DATA. A model change is needed only where ONE .vol side slot carries two real plates of different thickness.

### 1.1 What a volume is

| fact                                            | tag                                                                |
|-------------------------------------------------|--------------------------------------------------------------------|
| A volume is a named hit shape in the .mdl: Box, | [V] eGameEntityVolumeGeneric.cpp:82-100                            |
| Cylinder, Sphere or Polyhedron (.vol file)      |                                                                    |
| Keywords: Thickness, Front..Bottom, Bone,       | [V] VolumeGeneric.cpp:20-39                                        |
| Position, Orientation, Matrix34, Tags,          |                                                                    |
| Component, Density, Material                    |                                                                    |
| Thickness = one base number, then `{side N}`    | [V] VolumeGeneric.cpp:128-150                                      |
| per side; six separate slots                    |                                                                    |
| Side names map to six slots: front, rear, left, | [V] VolumeGeneric.cpp:44-62                                        |
| right, top, bottom (top and bottom apart)       |                                                                    |
| .vol chunks VERT, INDX, SIDE (one byte per      | [V] tools/lib/model/vol.js header, eTraceVolume.cpp:1155,1368,1396 |
| triangle); byte 1 front 2 top 3 left 4 right 5  |                                                                    |
| rear 6 bottom                                   |                                                                    |
| The trace sets the hit side from the triangle's | [V] eTraceVolume.cpp:1396                                          |
| SIDE byte (`spot.side = hit.material`)          |                                                                    |
| So "front" is not a direction: it is whatever   | [V] same                                                           |
| triangles carry byte 1                          |                                                                    |
| The first tag is the volume's name in scripts   | [I] VolumeGeneric.cpp:78                                           |
| The Godny hitbox ports tag both hull sides LEFT | [V] faces.tsv (this session)                                       |
| and use the free RIGHT slot for the glacis, the |                                                                    |
| lower nose or the turret front roof             |                                                                    |

### 1.2 How the armour macro reaches a volume

| step                                                                     | tag                                      |
|--------------------------------------------------------------------------|------------------------------------------|
| armor_* macros (tank_unarmed.ext, mod copy, about :586-660) make areas   | [V] tank_unarmed.ext:586-660             |
| with `{volumes "turret*"}`, `"body*"`, `"gun*"`, `"track*"`, `"engine"`  |                                          |
| An area has 4 numbers (front, side, rear, top); read with 1, 2 or 4      | [V] eGameEntityArmor.cpp:434-447         |
| values; 0 is allowed                                                     |                                          |
| Top and bottom of a volume both read the area's top number               | [V] eGameEntityArmor.cpp:130-133         |
| Left and right both read the area's side number                          | [V] eGameEntityArmor.cpp:89-141          |
| The area value is used only when it is not 0; else the volume's own slot | [V] eGameEntityArmor.cpp:135-136         |
| is used                                                                  |                                          |
| The _advanced macros match body1, body2, body3 by exact name; body4 and  | [V] tank_unarmed.ext (advanced block)    |
| up keep own values                                                       |                                          |
| A new volume named body* falls in the body area (thresholds, durability) | [V] tank_unarmed.ext `{volumes "body*"}` |
| automatically                                                            |                                          |
| Passing 0 as a macro argument gives an area value of 0 (not a default)   | [I] needs armorsim + [T]                 |
| Scripts test volume tags: tank.inc:142-155 (penetration report), :164    | [V] set/interaction_entity/tank.inc      |
| crew kill/fire on "body", :261-262 `{components "body" break}`           |                                          |
| `volume "<tag>"` condition reads the volume's tags                       | [V] eIA_If.cpp:202-214                   |
| Spall: armor_spall :749, turret_armor_spall :796, chance by              | [V] tank.inc                             |
| light/medium/heavy tag :965-969                                          |                                          |
| The exit face is tested as well: two plates in a row both count          | [V] modweb pen-test block                |

### 1.3 What must exist for one more volume (form c only)

| piece                                      | why                                           | tag                     |
|--------------------------------------------|-----------------------------------------------|-------------------------|
| a name body<N> / turret<N>                 | falls in the right area; _advanced: avoid     | [V]                     |
|                                            | body1-3 unless meant                          |                         |
| {tags "body"} / "turret"                   | tank.inc crew kill, fire, penetration report  | [V]                     |
| {component "body"}                         | damage reaches the hull component and the     | [I]                     |
|                                            | damage scheme                                 |                         |
| {bone ...} of the hull                     | moves with the hull (turret plate: the turret | [V]                     |
|                                            | bone)                                         |                         |
| shape: thin Box                            | a box has six slots by itself, no .vol needed | [V]                     |
| own {thickness} per slot, or an area value | else the plate is 0 or the base number        | [V]                     |
| the old face it covers set to 0.1          | else the old face and the new box count in    | [V] exit face test, [T] |
|                                            | series                                        |                         |

### 1.4 Which repo tools read or write each piece

| piece                          | read                                    | write                                    |
|--------------------------------|-----------------------------------------|------------------------------------------|
| macro arguments in the .def    | armorsim table, MCP mow_unit_armor      | armorsim edit (one number), text editor  |
| own volume {thickness} in .mdl | armorsim table (rule column), mdl.js    | model editor vol.setThickness, soedit    |
| SIDE bytes of a .vol           | vol.js, vol.get (side counts), faces.js | model editor vol.volSides (re-tag        |
|                                |                                         | triangles to 1..6 or auto)               |
| new box volume                 | mdl.js, mow_model_info, mow_model_check | model editor vol.add / vol.addFromMesh   |
|                                |                                         | box, setProps (tags, component), setBone |
| world geometry, tilt of faces  | mdl.js volumeWorld, faces.js (scratch)  | -                                        |
| convexity of a .vol            | expcheck readVol                        | -                                        |
| damage scheme                  | structgen                               | structgen                                |
| a test shot                    | armorsim shot / map                     | -                                        |

### 1.5 What today's tools cannot do, and the cheapest workable form

Cannot: no op cuts a polyhedron in two by a plane. soedit vol fit/round skip polyhedra. vol.volSides re-tags whole
triangles, so one triangle that spans two real plates cannot be split. armorsim edit writes one number at a time
(about 13 s per unit read). No tool checks that a zeroed area has an own value on every slot of every volume.

| form | what                                                                    | needs                        | size |
|------|-------------------------------------------------------------------------|------------------------------|------|
| a    | macro side argument 0 + own {thickness} on each slot of each volume in  | data only (.def + .mdl text) | S    |
|      | it                                                                      |                              |      |
| b    | re-tag the triangles of the second plate to a free slot (vol.volSides), | .vol SIDE chunk only         | M    |
|      | then form a                                                             |                              |      |
| c    | thin body-tagged box over the plate, old face to 0.1 through its slot   | new volume, form a too       | L    |

Rule: use (a) first, (b) where a slot holds two plates and a free slot exists, (c) only where all six slots are used
or one triangle spans two plates. A3 step 2 (macro sides 0 where a Godny block exists, 173 defs) is form (a) at scale.
Note for (a): one area side 0 opens that side for every volume of that area (all body* volumes), so each needs an
own value there, or it reads its base number.

## 2. Which tanks come first: the 30 most used

Rule: cards. A card is one line in the faction vehicles_*.set files (`("unit_...` side() name() vehicleN()); it counts
for each entity in vehicle1.., or for name() if there is none. Cards are summed per model file name (the .mdl in the
def's `{extension}` or its includes), so copies of one model in several folders count once. Open tops (regex OPEN)
and gun tractors (m4a3m 13 cards, t34m 12 cards: they tow guns, no turret armour to split) are left out.
Ties: cards, then army/year sets, then defs, then name. stug3e and stug3f (5 cards, 5 sets, 1 def each) end at 31-32.
Counts: 1728 cards, 1376 vehicle defs, 169 tank models. Lists: cards.tsv, models.tsv, hulls.tsv in scratch.

| #  | cards | sets | defs | def (entity/-vehicle/<class>/...)   | model folder(s)                                 |
|----|-------|------|------|-------------------------------------|-------------------------------------------------|
| 1  | 15    | 15   | 4    | pz6e/pz6e.def                       | tank_heavy/pz6e, veteran_tiger, pz6e_ace        |
| 2  | 11    | 8    | 3    | stug3g/stug3g.def                   | tank_medium/stug3g, stug3g_ace                  |
| 3  | 10    | 7    | 2    | brummbar_early/brummbar_early.def   | tank_medium/brummbar_early, tank_heavy/brummbar |
| 4  | 10    | 7    | 2    | stuh42/stuh42.def                   | tank_medium/stuh42                              |
| 5  | 10    | 6    | 2    | pz4h/pz4h.def                       | tank_medium/pz4h                                |
| 6  | 10    | 5    | 4    | hetzer/hetzer.def                   | tank_medium/hetzer, hetzer_ger2                 |
| 7  | 8     | 8    | 4    | pz5g/pz5g.def                       | tank_medium/pz5g, pz5g_veteran                  |
| 8  | 8     | 8    | 2    | pz1b/pz1b.def                       | tank_light/pz1b                                 |
| 9  | 8     | 8    | 2    | pzkpfw38t_b/pzkpfw38t_b.def         | tank_light/pzkpfw38t_b, pzkpfw38t_aufk          |
| 10 | 8     | 5    | 3    | t34_2/t34_2.def                     | tank_medium/t34_2, t34_2_ger                    |
| 11 | 7     | 7    | 2    | pz1/pz1.def                         | tank_light/pz1                                  |
| 12 | 7     | 7    | 1    | pz2f/pz2f.def                       | tank_light/pz2f                                 |
| 13 | 7     | 7    | 1    | pz2l/pz2l.def                       | tank_light/pz2l                                 |
| 14 | 7     | 5    | 3    | jagdpanther/jagdpanther.def         | tank_medium/jagdpanther                         |
| 15 | 6     | 6    | 3    | pz3n/pz3n.def                       | tank_medium/pz3n                                |
| 16 | 6     | 6    | 2    | pz3n/pz3_m.def                      | tank_medium/pz3n (own .mdl name)                |
| 17 | 6     | 5    | 1    | t60/t60.def                         | tank_light/t60                                  |
| 18 | 6     | 4    | 3    | jagdpanzer_iv/jagdpanzer_iv.def     | tank_medium/jagdpanzer_iv                       |
| 19 | 6     | 2    | 6    | is2/is2.def                         | tank_heavy/is2                                  |
| 20 | 6     | 2    | 4    | isu122/isu122.def                   | tank_heavy/isu122                               |
| 21 | 6     | 2    | 2    | cromwell_mk_vi/cromwell_mk_vi.def   | tank_medium/cromwell_mk_vi                      |
| 22 | 6     | 2    | 2    | cromwell_mk_vii/cromwell_mk_vii.def | tank_medium/cromwell_mk_vii                     |
| 23 | 5     | 5    | 3    | pz6bh/pz6bh.def                     | tank_heavy/pz6bh                                |
| 24 | 5     | 5    | 2    | m5a1/m5a1.def                       | tank_light/m5a1                                 |
| 25 | 5     | 5    | 2    | mk3/mk3.def                         | tank_medium/mk3                                 |
| 26 | 5     | 5    | 2    | mk7/mk7.def                         | tank_light/mk7                                  |
| 27 | 5     | 5    | 2    | pz3/pz3.def                         | tank_medium/pz3                                 |
| 28 | 5     | 5    | 2    | pz4g/pz4g.def                       | tank_medium/pz4g                                |
| 29 | 5     | 5    | 1    | mk2a/mk2a.def                       | tank_medium/mk2a                                |
| 30 | 5     | 5    | 1    | pz6h/pz6h.def                       | tank_heavy/pz6h                                 |

Excluded above rank 30 (cards): m4a3m 13, t34m 12 (tractors); marder_2 8, nashorn 7, wespe 7, m7 7, ss-d 7,
hummel 6, marder_3h 6, m10wolverine 5, bm_8_24 5 (open tops). Defs per model: column "defs" (all share the model).

## 3. Reference: how Gates of Hell builds armour plates

Read from the Gates of Hell install through the repo vfs (text files extracted to scratch goh\, nothing copied into the
RobZ tree; the split is rebuilt in RobZ's own volumes and data). Owner 2026-11-29 permission quoted in the header.
Thickness, how Gates of Hell states it:
- Each armour volume has `{volume "name" {thickness BASE {front N}{top N}...}}` in the unit's own .ext; BASE fills
  every slot without an override (goh tiger1e.ext:41-79) [V].
- The armour settings hold no thickness, only thresholds (blast koef 0.5, pierce 0.8, `{volumes "body*"}`):
  goh properties/armor.ext:2-9, :30-66; the tier defines set only durability (armor.ext:606-609) [V].
- Engine: T = slot x armorScale (1 unless a modifier) x difficulty armour (gohweb damage/goh-plate-factors-wear:4-5,
  modweb damage/armor-thickness:7,11); pierce adds overmatch x flaw x CastSteel x hardness (:8-12), none on as64 [V].
- Unit = real nominal mm: British and US plates are inch figures (12.7, 25.4, 44.4, 63.5, 76.7, 101.4), file notes say
  "tracks and wheels 30mm", "mud guards 4mm" (m5a1_stuart.ext:25-75, cromwell6.ext:30-107, tiger1e.ext:3-7) [V];
  no hidden scale elsewhere [I]. Cast parts get CastSteel 0.8063 (Cromwell 0.76-0.85) in the engine, not in the file.
- Game values, not plates: mantlet fronts 200-250, Tiger driver visor 130 (tiger1e.ext:107), hidden inner blocks
  (T-34 body3 100/90, JgPz IV body5 100). These are never used as plate figures.
- Conversion: [G] mm -> real mm 1:1 -> RobZ mm 1:1 (RobZ writes real mm, range scale does not touch thickness) [I];
  CastSteel not carried over (as64 has no such factor, DMG-20). Settles E-22.
How Gates of Hell cuts a tank into plates (all 29 models read):
- Hull 4 to 6 volumes: body1 lower hull (nose, lower front, lower sides, belly), body2 superstructure (driver plate,
  upper sides, roof), engine1/engine2 rear hull and engine deck; casemates add body3/body4.
- Each volume: base = its side plate, overrides front / rear / top / bottom; left and right nearly always equal.
- The glacis often rides on the top slot (Panther, Jagdpanther, Tiger II) or a free side slot (T-60 and Tetrarch
  right; Tiger H lower nose plate left; JgPz IV lower front on rear), the same trick the Godny port uses in RobZ.
- Turret = shell + turret2/3 (front plate, ring), mantlet (often two volumes), cupola and hatch as own volumes.
- Small plates are own volumes: visor, MG port, spaced plates (Pz III armor_hull 20), applique boxes (Cromwell VII
  body5 102, body6 82.4, turret5 101.4), skirts and track guards: Gates of Hell does form c for applique.
- Two plates on one slot also occur (Tiger E nose + lower nose plate 102; StuG side + belly edge 30; Pz IV nose +
  lower nose 80); a shared slot is no figure for the second plate.
- Layout: 0 of 30 RobZ armour .vol byte-identical, names match 2 to 7 per model: nothing is a table copy, every split
  stays form a / b / c. Data: scratch goh_layout.tsv, goh_faces.tsv, goh_digest.txt.
Other mods: godnymod (AS2 mods folder, packed) not opened; none read, Gates of Hell covers all 30 (3 near, see 4.0).

## 4. The 30 models, one block each

How to read: "today" is the mm the armour tool gives for that slot [V armorsim table]. "plate" is the real plate the
slot's exposed faces stand for, from the RobZ model geometry: tilt from vertical, exposed >= 50 %, >= 0.15 m2
[V faces.tsv]. [K] = recalled from a named document (list at the top). [G] = read in the Gates of Hell file named
(real mm, see section 3). Where [G] and [K] differ both are listed; the proposed value says which one and why.
Form a / b / c as in 1.5. SURE = every plate of 1 m2 or more is settled by [G] (or by [G] and [K] agreeing).
Owner answers 2026-11-29 (quoted in the header): the proposed figure is the [G] figure wherever Gates of Hell gives
one; [K] and [S] stay only as history. Spaced plates (skirts, turret skirts, spaced front plates, add-on plates) are
own volumes with their own thickness, never added into the plate behind (form c where RobZ has no volume). Cast
parts get nominal x factor with a comment (6.6). A figure from a different Gates of Hell version carries a version
note. Headings keep their earlier status words so links stay stable; the "Now" line of a block wins. All changes: 6.5.

### 4.0 Counterparts and layout

| #  | RobZ model      | GoH entity (resource/entity/-vehicle/) | found    | vols RobZ / GoH | names / bytes same |
|----|-----------------|----------------------------------------|----------|-----------------|--------------------|
| 1  | pz6e            | germany/tank_heavy/tiger1e             | yes      | 7 / 11          | 3 / 0              |
| 2  | stug3g          | germany/tank_medium/stug3g             | yes      | 11 / 9          | 7 / 0              |
| 3  | brummbar        | germany/tank_medium/sturmpanzer4       | yes      | 4 / 7           | 3 / 0              |
| 4  | stuh42          | germany/tank_medium/stuh42             | yes      | 12 / 9          | 7 / 0              |
| 5  | pz4h            | germany/tank_medium/panzer4h           | yes      | 7 / 9           | 4 / 0              |
| 6  | hetzer          | germany/tank_light/hetzer              | yes      | 5 / 12          | 2 / 0              |
| 7  | pz5g            | germany/tank_medium/panzer5g           | yes      | 7 / 13          | 5 / 0              |
| 8  | pz1b            | germany/tank_light/panzer1b            | yes      | 7 / 7           | 3 / 0              |
| 9  | pz38t (B)       | germany/tank_light/pz38t_f             | near (F) | 5 / 11          | 3 / 0              |
| 10 | t34-76          | ussr/tank_medium/t3476_42              | yes      | 8 / 12          | 5 / 0              |
| 11 | pz1 (A)         | germany/tank_light/panzer1b            | near (B) | 6 / 7           | 3 / 0              |
| 12 | pz2f            | germany/tank_light/panzer2f            | yes      | 5 / 7           | 2 / 0              |
| 13 | pz2l            | germany/tank_light/panzer2l            | yes      | 9 / 7           | 5 / 0              |
| 14 | jagdpanther     | germany/tank_medium/jagdpanther        | yes      | 5 / 9           | 4 / 0              |
| 15 | pz3n            | germany/tank_medium/panzer3n           | yes      | 7 / 9           | 4 / 0              |
| 16 | pz3_m           | germany/tank_medium/panzer3m           | yes      | 7 / 10          | 5 / 0              |
| 17 | t60             | ussr/tank_light/t60                    | yes      | 8 / 9           | 4 / 0              |
| 18 | jagdpanzer_iv   | germany/tank_medium/jagdpanzer4_l48    | yes      | 9 / 9           | 6 / 0              |
|    |                 | (early also exists, not                |          |                 |                    |
|    |                 | read)                                  |          |                 |                    |
| 19 | is2             | ussr/tank_heavy/is2_43                 | yes      | 6 / 9           | 2 / 0              |
|    |                 | (is2_44, is2_45 exist)                 |          |                 |                    |
| 20 | isu122          | ussr/tank_heavy/isu122s                | near (S) | 7 / 10          | 4 / 0              |
| 21 | cromwell_mk_vi  | eng/tank_medium/cromwell6              | yes      | 9 / 16          | 4 / 0              |
| 22 | cromwell_mk_vii | eng/tank_medium/cromwell7              | yes      | 9 / 21          | 6 / 0              |
| 23 | pz6bh           | germany/tank_heavy/tiger2h             | yes      | 6 / 10          | 3 / 0              |
| 24 | m5a1            | usa/tank_light/m5a1_stuart             | yes      | 8 / 12          | 5 / 0              |
| 25 | mk3             | eng/tank_medium/valentine_mk3          | yes      | 8 / 13          | 4 / 0              |
| 26 | mk7             | eng/tank_light/tetrarch_mk7            | yes      | 7 / 17          | 5 / 0              |
| 27 | pz3j            | germany/tank_medium/panzer3j           | yes      | 7 / 8           | 5 / 0              |
| 28 | pz4g            | germany/tank_medium/panzer4g           | yes      | 7 / 9           | 4 / 0              |
| 29 | mk2a            | eng/tank_medium/matilda2_mk3           | yes      | 7 / 18          | 4 / 0              |
| 30 | pz6h            | germany/tank_heavy/tiger1h             | yes      | 7 / 10          | 4 / 0              |

Found 27 exact, 3 near (Pz I B for the Pz I A, 38(t) F for the 38(t) B, ISU-122S for the ISU-122: hull and casemate
armour of the near ones is the same family; the 38(t) B front differs, see 4.9). Not found: none.
Volume layout: no model has the same layout (0 byte-identical .vol); every split below stays form a / b / c.

### 1 pz6e Tiger I E - SURE - GoH tiger1e.ext:41-81

| volume  | slot   | plate (tilt)             | today | [K]       | [G]           | proposed                  |
|---------|--------|--------------------------|-------|-----------|---------------|---------------------------|
| body1   | front  | lower nose (21)          | 102   | 100 D1 hi | 102 body1     | keep 102                  |
|         |        |                          |       |           | front :41     |                           |
| body1   | right  | lower nose plate (65)    | 82    | 60 D1 hi  | 102 (shared   | 82 [G] H, DECIDED (Q1)    |
|         |        |                          |       |           | slot, E); 82  |                           |
|         |        |                          |       |           | own slot      |                           |
|         |        |                          |       |           | (tiger1h:40)  |                           |
| body1   | left   | lower side + glacis (80) | 82    | 60 / 60   | 62 side, 62   | own 62, form a            |
|         |        |                          |       |           | glacis :41    |                           |
| body1   | bottom | belly                    | 25    | 25        | 25            | keep                      |
| body2   | front  | driver plate (9)         | 62    | 100 D1 hi | 102 body2     | own 102, form a           |
|         |        |                          |       |           | front :49     |                           |
| body3/4 | left   | upper hull side          | 62/82 | 80        | 82 body2 base | own 82 both               |
|         |        |                          |       |           | :49           |                           |
| body4   | top    | hull roof                | 20    | 25        | 26 :49        | own 26                    |
| body4   | rear   | rear                     | 82    | 80        | 82 engine1    | keep                      |
|         |        |                          |       |           | rear :57      |                           |
| turret  | right  | turret front roof (83)   | 82    | 25 D1 hi  | roof 40 (late | own 40, DECIDED (Q2)      |
|         |        |                          |       |           | E) :72; 26 on |                           |
|         |        |                          |       |           | H             |                           |
| turret  | left   | turret side              | 82    | 80        | 82 :72        | keep                      |
| mantlet | all    | mantlet                  | 130   | 100-145   | 130, cast     | 104.8 cast (130 x 0.8063) |
|         |        |                          |       |           | 0.8063 :81    |                           |
Change from the first plan: driver plate 102 (was 100), side 62/82, roof 26. All form a. Size S.
Q1 DECIDED ("Assume goh is right"): lower nose plate 82, tiger1h.ext:40 (own slot; the plate is the same on E and H, the
E
file only shares a slot at 102). Q2 DECIDED: turret roof 40, tiger1e.ext:72 (same version, late E).
Now: SURE. Mantlet cast (tiger1e.ext:83 `{CastSteel 0.8063}`): enter 104.8 with `; cast: nominal 130 mm x 0.8063
(Gates of Hell cast-steel factor) = 104.8`. No spaced plate in Gates of Hell (mud guards 4 and spare track, left out).

### 2 stug3g StuG III G - SURE (was NOT SURE) - GoH stug3g.ext:31-77

| volume  | slot   | plate (tilt)                 | today | [K]        | [G]           | proposed                     |
|---------|--------|------------------------------|-------|------------|---------------|------------------------------|
| body1   | front  | lower nose (22) + upper (52) | 80    | 80 / ? lo  | 80 both (15   | keep 80, no re-tag           |
|         |        |                              |       |            | and 55) :31   |                              |
| body1   | left   | side + belly edge            | 30    | 30 / 16-20 | 30 both       | keep 30 (GoH lumps it too)   |
|         |        |                              |       |            | (shared) :31  |                              |
| body1   | bottom | belly                        | 30    | 16-20      | 15 :31        | own 15                       |
| body3/4 | top    | casemate roof                | 30    | 10-17      | 10 body3 :46; | own 10 flat, 30 sloped front |
|         |        |                              |       |            | 30 sloped     |                              |
|         |        |                              |       |            | front roof    |                              |
|         |        |                              |       |            | body4 :52     |                              |
| body7/8 | left   | casemate side (10)           | 30    | 30         | 30 :39        | keep                         |
| engine  | top    | engine deck                  | ?     | [N]        | 16 :58        | own 16                       |
| engine  | rear   | rear                         | 30    | 30-50      | 50 :58        | own 50                       |
| mantlet | front  | mantlet                      | 80    | 50-80      | 80 front, 50  | keep                         |
|         |        |                              |       |            | base :66-70   |                              |
Form a only (the planned re-tag is not needed). Size S. Outline 5.1: both questions answered.
Now: SURE. Side skirts 5 (stug3g.ext:14-21) are own volumes: form c, a thin box per side at 5, never added into the
hull side 30 (step 8 of 6.1). No cast part.

### 3 brummbar Sturmpanzer IV - SURE (was NOT SURE) - GoH sturmpanzer4.ext:33-73

| volume  | slot   | plate (tilt)            | today | [K]        | [G]                    | proposed                  |
|---------|--------|-------------------------|-------|------------|------------------------|---------------------------|
| body1   | front  | hull front + glacis     | 100   | 80 / 20-25 | 80 front :33; 20       | form b:                   |
|         |        | roof (73)               |       |            | glacis on              |                           |
|         |        |                         |       |            | top :33                | glacis                    |
|         |        |                         |       |            |                        | triangles to              |
|         |        |                         |       |            |                        | top, then                 |
|         |        |                         |       |            |                        | own 80 / 20               |
| body1   | left   | hull side               | 50    | 30         | 30 :33                 | own 30                    |
| body1   | bottom | belly                   | 10    | 10         | 10                     | keep                      |
| body2   | front  | casemate front (38.6)   | 100   | 100        | 100 :42                | keep                      |
| body2   | top    | casemate roof           | 10    | 20         | 20 :42                 | own 20                    |
| body2   | left   | casemate side           | 50    | 50         | 50 base, 60 left cheek | keep 50                   |
|         |        |                         |       |            | :42                    |                           |
| engine  | left   | engine deck (roof slot) | 45    | 10-16      | 10-15 :57-65           | own 10 flat (:65); 15     |
|         |        |                         |       |            |                        | sloped front deck (:57)   |
|         |        |                         |       |            |                        | if a slot is free         |
| mantlet | all    | mantlet                 | 110   | -          | 250 (game value) :73   | 88.7 cast (RobZ 110 x     |
|         |        |                         |       |            |                        | 0.8063)                   |
Form a + one form b. Size M. Outline 5.2: Q1 and Q2 answered.
Now: SURE. Mantlet cast (sturmpanzer4.ext:73, CastSteel 0.8063); the Gates of Hell 250 is a game value, so the
nominal is RobZ's 110: `; cast: nominal 110 mm (RobZ; Gates of Hell 250 is a game value) x 0.8063 = 88.7` (A1).
Casemate front cheek 60 (body2 left :42) if a slot is free, else 50. Side skirts 5 (:13-22) own volumes, form c.
Plates shield1/2 20 (:10-11) not identified, left out [I] (A2).

### 4 stuh42 StuH 42 - SURE (was NOT SURE) - GoH stuh42.ext:21-67

Same plates as stug3g in Gates of Hell (engine front 5 the only difference). RobZ own values already 10 bottom, 10-16
roofs; set belly 15, flat roof 10, engine deck 16, rear 50. Form a, no re-tag. Size S. Shares outline 5.1.
Now: SURE. No skirts in Gates of Hell stuh42 (spare tracks only); no cast part.

### 5 pz4h Panzer IV H - SURE - GoH panzer4h.ext:47-93

| volume  | slot   | plate (tilt)       | today | [K]       | [G]                        | proposed                   |
|---------|--------|--------------------|-------|-----------|----------------------------|----------------------------|
| body1   | front  | lower nose (14)    | 80    | 80        | 80 (and lower nose 45) :47 | keep                       |
| body1   | right  | glacis (73)        | 30    | 25 D4 med | 20 top :47                 | own 20 [G], DECIDED        |
| body1   | left   | side + small belly | 30    | 30 / 10   | 30 / belly 10 :47          | form b: belly triangles to |
|         |        |                    |       |           |                            | bottom                     |
| body1   | rear   | rear + belly edge  | 20    | 20 / 10   | 20 engine rear :62         | form b: belly triangles to |
|         |        |                    |       |           |                            | bottom                     |
| body1   | bottom | belly              | 22    | 10        | 10 :47                     | own 10                     |
| body2   | front  | driver plate (10)  | 80    | 80        | 80 :55                     | keep                       |
| body3   | top    | hull roof / deck   | 22    | 11-16     | 12 roof :55, 10 deck :69   | own 12                     |
| turret  | front  | turret front (11)  | 50    | 50        | 50 :76                     | keep                       |
| turret  | top    | turret roof        | 10    | 10-16     | 16 :76                     | own 16                     |
| turret  | left   | turret side (25)   | 30    | 30        | 30 :76                     | keep                       |
| mantlet | all    | mantlet            | 50    | 50        | 50 :83                     | keep                       |
Size M (two re-tags).
Now: SURE. Hull skirts 5 (panzer4h.ext:14-23) and turret skirts 5 (:25-35) are own volumes, form c (file note :7
"Schuerzen 5mm"); shield1/2 20 (:11-12) not identified, left out [I] (A2). No cast part.

### 6 hetzer Jagdpanzer 38(t) - SURE - GoH hetzer.ext:33-104

| volume  | slot   | plate (tilt)              | today | [K]     | [G]         | proposed                              |
|---------|--------|---------------------------|-------|---------|-------------|---------------------------------------|
| body2   | front  | lower (44.5) + upper (59) | 60    | 60 / 60 | 60 / 60     | 48.4 cast (60 x 0.8063)               |
|         |        |                           |       |         | :33-49      |                                       |
| body2   | left   | side (40)                 | 15    | 20      | 20 :33-56   | 16.1 cast (20)                        |
| body2   | bottom | belly                     | 6     | 10      | 10 :39      | 8.1 cast (10)                         |
| body    | top    | roof                      | 6     | 8       | 8 :56       | 6.5 cast (8)                          |
| all     | rear   | rear                      | 15    | 20      | 20 lower    | 20 lower (not cast); 6.5 upper (8     |
|         |        |                           |       |         |             | cast) if a slot is                    |
|         |        |                           |       |         | (engine1    | free                                  |
|         |        |                           |       |         | :70), 8     |                                       |
|         |        |                           |       |         | upper (:39, |                                       |
|         |        |                           |       |         | :56)        |                                       |
| mantlet | all    | mantlet                   | 60    | 60      | 60 cast     | 48.4 cast (60)                        |
|         |        |                           |       |         | :86-104     |                                       |
Upper rear 8 [G] DECIDED ([K] 20 dropped). Form a. Size S.
Now: SURE. Gates of Hell marks the hull cast: CastSteel 0.8063 in body2 :39, body4 :56, body5 :66, mantlet1-4
:86-104 (the real hull is welded; Gates of Hell uses the factor as its figure for this hull; carried over per owner).
Comment each entry, e.g. `; cast: nominal 60 mm x 0.8063 (Gates of Hell cast-steel factor) = 48.4`. Lower rear 20
(engine1 :70) is not cast. Schuerzen 5 (hetzer.ext:12-17) own volumes, form c; spare tracks and MG shield left out.

### 7 pz5g Panther G - SURE - GoH panzer5g.ext:41-100

| volume  | slot   | plate (tilt)      | today | [K]     | [G]                           | proposed        |
|---------|--------|-------------------|-------|---------|-------------------------------|-----------------|
| body1   | front  | upper glacis (55) | 82    | 80      | 82 (top :41, body2 front :49) | keep 82         |
| body1   | right  | lower glacis (55) | 50    | 50      | 52 front :41                  | own 52          |
| body1   | left   | lower side        | 50    | 40      | 40 :41                        | own 40          |
| body1   | bottom | belly             | 17    | 16-30   | 25 front :41, 16 rear :61     | own 25          |
| body2   | left   | upper side (30)   | 40    | 50      | 50 :49                        | own 50          |
| body2/3 | top    | hull roof         | 17/25 | 16 / 40 | 16 :49                        | own 16          |
| turret1 | top    | turret roof       | 30    | 16 / 30 | 30 :76                        | keep 30         |
| turret1 | left   | turret side (24)  | 45    | 45      | 45 :76                        | keep            |
| mantlet | all    | mantlet           | 110   | 100-110 | 110 / 100 cast :88-94         | 88.7 cast (110) |
Form a. Size S.
Now: SURE. Mantlet cast (panzer5g.ext:88, CastSteel 0.8063): `; cast: nominal 110 mm x 0.8063 = 88.7`; the gun
mount mantlet2 100 x 0.8063 = 80.6 only if RobZ gets a second mantlet volume. Side skirts 5 (:15-26) own, form c.

### 8 pz1b Panzer I B - SURE (was NOT SURE) - GoH panzer1b.ext:16-58

| volume  | slot   | plate (tilt)        | today | [K] | [G]                     | proposed    |
|---------|--------|---------------------|-------|-----|-------------------------|-------------|
| body1   | front  | nose (25)           | 13    | 13  | 13 :16                  | keep        |
| body1   | right  | glacis (72)         | 10    | 6-8 | 8 body2 front :30       | own 8       |
| body1   | left   | hull side           | 10    | 13  | 13 :16                  | own 13      |
| body1   | bottom | belly               | 6     | 5   | 5 :16                   | own 5       |
| -       | top    | roof                | 6     | 6-8 | 8 :16, 5 front deck :23 | own 8       |
| turret  | all    | turret front / side | 15    | 13  | 14 front, 13 side :51   | own 14 / 13 |
| turret  | top    | turret roof         | 15    | 8   | 8 :51                   | own 8       |
| mantlet | all    | mantlet             | -     | -   | 15 :58                  | -           |
Form a. Size S. Outline 5.3: Q1 answered.

### 9 pz38t 38(t) B - NOT SURE - GoH pz38t_f.ext:28-89 (Ausf F, not B)

| volume | slot   | plate (tilt)     | today | [K] D9 med (B) | [G] (F)                  | proposed                    |
|--------|--------|------------------|-------|----------------|--------------------------|-----------------------------|
| body2  | front  | nose / front     | 30    | 25             | 50 (25+25 on F) :28-36   | 50 [G] F, DECIDED, version  |
|        |        |                  |       |                |                          | note                        |
| body2  | front  | glacis roof (74) | 30    | 10-12          | 12 top :28               | form b to top, own 12       |
| body2  | front  | belly front (71) | 30    | 8              | 8 bottom :28             | form b to bottom, own 8     |
| body2  | left   | side             | 15    | 15             | 15 lower, 30 upper (F)   | 15 lower; 30 upper if a     |
|        |        |                  |       |                | :36                      | slot (F)                    |
| body2  | bottom | belly            | 8     | 8              | 8                        | keep                        |
| turret | front  | turret front     | 25    | 25             | 50 (F) :60               | 50 [G] F                    |
| turret | top    | turret roof      | 10    | 10             | 12 :60-75                | own 12                      |
Q3 DECIDED ("If versions are different and the only option in robz then just bring the info over and note it"). Status
now: SURE.
Version note (build comment): figures from Gates of Hell 38(t) Ausf F (pz38t_f; G also exists, no earlier version),
a different version: F has the 50 mm front (25+25), 30 mm upper side and 50 mm turret front where B had 25 / 15 / 25
[K D9]. Common plates: glacis 12, belly front 8, belly 8, lower side 15, turret roof 12. No cast, no skirt.
Size M. Outline 5.4.

### 10 t34_2 T-34/76 1942 - SURE - GoH t3476_42.ext:30-101

| volume  | slot   | plate (tilt)             | today | [K] D6 hi | [G]                     | proposed                |
|---------|--------|--------------------------|-------|-----------|-------------------------|-------------------------|
| body1   | front  | glacis (60) + lower (53) | 45    | 45 / 45   | 45 / 45 :30             | keep                    |
| body1   | bottom | belly                    | 20    | 13-16     | 20 front :30, 13 rear   | keep 20 front           |
|         |        |                          |       |           | :67                     |                         |
| body2/3 | left   | upper side (40)          | 45    | 40        | 40 :38                  | own 40                  |
| body    | rear   | rear (47)                | 45    | 40        | 40 engine1 :67          | own 40                  |
| body    | top    | hull roof                | 20    | 16-20     | 16 :38, :75             | own 16                  |
| turret  | front  | turret front             | 70    | 45-52     | 53 cast :88-96, mantlet | 42.7 cast (53 x 0.8063) |
|         |        |                          |       |           | 45 :101                 |                         |
| turret  | left   | turret side (21)         | 52    | 52        | 53 cast :88             | 42.7 cast (53)          |
| turret  | top    | turret roof              | 20    | 16-20     | 15 :88                  | 12.1 cast (15)          |
| mantlet | top    | mantlet                  | 45    | 45        | 45 :101                 | keep                    |
Change: turret front 70 -> 53 (owner: 70 was maybe meant for the mantlet block). Form a. Size S.
Now: SURE. Turret cast (t3476_42.ext:88 turret2, :96 turret3, CastSteel 0.8063): front and side 42.7, roof 12.1,
each with the cast comment. Mantlet 45 (:101) not cast. Hidden inner blocks body3-5 (:47-62) are game values, not
used. Belly front 20 DECIDED ([K] 13-16 dropped). Fenders 5 (:9-15) and spare track left out (not spaced armour).

### 11 pz1 Panzer I A - SURE (was NOT SURE) - GoH panzer1b.ext (Ausf B: same plates as A [K D8])

Today body1 right 13 on the glacis, turret front 8, roof 6. [G] glacis 8, hull 13, roof 8, belly 5, turret front 14,
side 13, roof 8. Proposed: own glacis 8, turret front 14 (was 8), turret roof 8. Form a. Size S. Outline 5.5: answered.
Now: SURE. Version note (build comment, owner rule): figures from Gates of Hell Panzer I Ausf B (panzer1b), a
different version: B has the longer hull with five road wheels and a new engine deck; the plates are the same
13 / 8 / 5 mm [K D8 lo]. Gates of Hell also has the Ausf F (panzer1f), a different tank, not used.

### 12 pz2f Panzer II F - SURE (was NOT SURE) - GoH panzer2f.ext:23-58

Today: body1 top 15 (roof), right 20 on the glacis, turret front 35, turret right 15 on the front roof.
[G]: hull front 35, superstructure 30, side 14.5, glacis 14.5 (top :23), roof 10, belly 5, rear 5 / 14.5;
turret front 30, side 14.5, roof 10. Proposed: glacis 14.5 (was 20), belly 5, roof 10, turret front 30 (was 35),
turret front roof 10. [K] D8 lo agreed except the glacis (20?). Form a. Size S. Outline 5.6: answered.

### 13 pz2l Luchs - SURE (was NOT SURE) - GoH panzer2l.ext:22-54

Today: body1 right 15 on the glacis (76), sides 15, turret right 15 on the front roof.
[G]: front 30, side 20, glacis 20 (top :22), roof 10, belly 5.5, rear 20 (engine :37), turret front 30, side 20,
roof 10. Proposed: sides 20, glacis 20, roof 10, belly 5.5, turret side 20, turret front roof 10. Form a. Size S.
Outline 5.7: answered.

### 14 jagdpanther - SURE - GoH jagdpanther.ext:38-81

| volume  | slot   | plate (tilt)       | today | [K] D5 med | [G]                       | proposed                    |
|---------|--------|--------------------|-------|------------|---------------------------|-----------------------------|
| body1   | front  | upper glacis (55)  | 80    | 80         | 80 :38-53                 | keep                        |
| body1   | right  | lower glacis (55)  | 50    | 50         | 50 :38                    | keep                        |
| body1   | left   | lower side         | 50    | 40         | 40 :38                    | own 40                      |
| body1   | bottom | belly              | 25    | 16         | 25 front :38, 16 rear :60 | keep 25 [G], DECIDED        |
| body2   | left   | casemate side (30) | 50    | 50         | 50 :46                    | keep                        |
| body2   | top    | roof               | 25    | 25         | 25 :53                    | keep                        |
| body    | rear   | rear               | 40    | 40         | 40 :53, :66               | keep                        |
| mantlet | all    | mantlet            | 100   | 100-120    | 120, 70 collar :73-78     | 120 all but front; front    |
|         |        |                    |       |            |                           | keep 100 (A1)               |
Form a. Size S.
Now: SURE. Mantlet base 120 (jagdpanther.ext:73) on every slot but the front; the Gates of Hell front 250 is a game
value, so the front keeps RobZ 100 (A1). Not cast in Gates of Hell. Collar 70 (mantlet1 :78) only if RobZ has a
collar volume. Side skirts 5 (:14-23) own volumes, form c.

### 15-16, 27 pz3n, pz3_m, pz3 (J) Panzer III - SURE (was NOT SURE) - GoH panzer3n.ext:46-97, panzer3m.ext, panzer3j.ext

| volume | slot   | plate (tilt)      | today | [K] D8 lo | [G]                          | proposed                    |
|--------|--------|-------------------|-------|-----------|------------------------------|-----------------------------|
| body1  | front  | lower nose (22) + | 50    | 50 / 25?  | 50 both, plus belly front 50 | keep 50, no re-tag          |
|        |        |                   |       |           | :46                          |                             |
|        |        | upper (53)        |       |           |                              |                             |
| body1  | right  | glacis (84)       | 30    | 25        | 25 top :46                   | own 25                      |
| body1  | left   | side + belly      | 30    | 30 / 16   | 30 side, belly 16 bottom     | form b: belly to bottom     |
| body1  | bottom | belly             | 22    | 16        | 16 (J 15) :46                | own 16                      |
| body2  | front  | driver plate (10) | 50    | 50        | 50 :54                       | keep                        |
| body   | top    | roof              | 22    | 16-18     | 16 :54, :61                  | own 16                      |
| body   | rear   | rear              | 50    | 50        | 50 engine :61                | keep                        |
| -      | -      | spaced plate on   | none  | 20        | armor_hull box 20 :97        | pz3n: box 20 (c), DECIDED;  |
|        |        |                   |       |           |                              | pz3_m: has it               |
|        |        | driver plate      |       |           |                              |                             |
|        |        | (M/N)             |       |           |                              |                             |
| turret | front  | turret front      | 50    | 50-57     | 50 :69-75                    | keep                        |
| turret | top    | turret roof       | 10    | 10        | 10 :69                       | keep                        |
pz3_m: body2 left 30 holds side and glacis roof: form b, glacis to its own slot at 25.
Q10 DECIDED ("Spaced plates are their own thing."). Now: SURE. pz3n gets the 20 mm driver-plate spaced plate as its
own volume (form c box, panzer3n.ext:97). pz3_m already has both as own boxes in RobZ (armor_hull 20, armor_turret
20 [V faces.tsv]) = Gates of Hell armor_hull :94 and armor_mantlet :90: keep, no form c. Hull skirts 5 and turret
skirts 5 are own volumes on pz3n (:17-35) and pz3_m (:14-32), form c. pz3 (J): no spaced plate or skirt in Gates of
Hell (spare tracks and wheel shields only). No cast part. Size M each (+ skirts at step 8). Outline 5.8.

### 17 t60 T-60 - NOT SURE - GoH t60.ext:16-65

| volume  | slot   | plate (tilt)       | today | [S]   | [G]                            | proposed               |
|---------|--------|--------------------|-------|-------|--------------------------------|------------------------|
| body1   | right  | glacis roof (70.6) | 15    | 15    | 15 right :16 (same trick)      | keep                   |
| body1   | front  | lower front        | 20    | 35    | 20 :16                         | keep 20, DECIDED       |
| body2   | front  | driver plate (26)  | -     | -     | 20 :25                         | 20                     |
| body1   | bottom | belly + rear deck  | 10    | 7-10  | 10 belly; deck 10 (engine1 top | keep, no re-tag needed |
|         |        |                    |       |       | :33)                           |                        |
| body    | top    | roof               | -     | 10-13 | 13 :16, :25                    | own 13                 |
| turret  | all    | turret             | 15    | 25-35 | 15, roof 10 :47-54             | keep 15, DECIDED       |
| mantlet | all    | mantlet            | -     | -     | 20 :61                         | 20                     |
Q4 DECIDED ("Assume goh is right"): turret 15 and lower front 20 (t60.ext:16, :47); [S] dropped. Gates of Hell has one
T-60 (plus the BM-8-24 carrier), the same vehicle as RobZ. Status now: SURE. No cast, no skirt. Form a only.
Size S. Outline 5.9.

### 18 jagdpanzer_iv - NOT SURE (version) - GoH jagdpanzer4_l48.ext:40-83

| volume  | slot   | plate (tilt)           | today | [K] D5 med | [G] (L48)                 | proposed                |
|---------|--------|------------------------|-------|------------|---------------------------|-------------------------|
| body1/3 | front  | casemate front (43-50) | 80    | 60 / 80    | 80 :40-54                 | 80 [G] L48, DECIDED     |
| body4   | front  | lower front (54)       | 80    | 50 / 60    | 50 (rear slot of body1)   | own 50                  |
|         |        |                        |       |            | :40                       |                         |
| body    | left   | side                   | 40/30 | 30 / 40    | 30 lower, 40 casemate     | keep                    |
|         |        |                        |       |            | :40,                      |                         |
|         |        |                        |       |            | :54                       |                         |
| body    | top    | roof                   | 22    | 20         | 20                        | own 20                  |
| body    | bottom | belly                  | 22    | 10         | 20 :40-48                 | own 20 [G]              |
| body    | rear   | rear                   | 20    | 20         | 22 / 30 :54, :69          | keep                    |
| mantlet | all    | gun mount              | 80    | -          | 75 cast :83               | 60.5 cast (75 x 0.8063) |
Change: lower front 80 -> 50. Q5 DECIDED ("If versions are different and the only option in robz then just bring the
info over and note it").
RobZ has one Jagdpanzer IV; Gates of Hell has the L48 (80 front, jagdpanzer4_l48.ext:40-54) and the L48 early (60
front, 50 lower front, jagdpanzer4_l48_early.ext:31-36). RobZ today 80 is the late figure, so the L48 is used.
Version note (build comment): figures from Gates of Hell jagdpanzer4_l48 (late, 80 mm front; the early vehicle had
60). Mantlet cast (:83, CastSteel 0.8063): 60.5 with the cast comment. Side skirts 5 (:13-26) own volumes, form c.
Status now: SURE. Form a. Size S. Outline 5.10.

### 19 is2 IS-2 - NOT SURE - GoH is2_43.ext:26-81

| volume | slot   | plate (tilt)           | today  | [K] D10 med | [G]                     | proposed                 |
|--------|--------|------------------------|--------|-------------|-------------------------|--------------------------|
| body1  | front  | lower nose (30)        | 100    | 100         | 100 cast :26            | 80.6 cast (100)          |
| body1  | right  | stepped upper nose     | 90     | 120 / 100   | 120 body2 front :36     | 96.8 cast (120)          |
|        |        | (60)                   |        |             |                         |                          |
| body1  | left   | side                   | 90     | 90          | 90 :26                  | 72.6 cast (90)           |
| body2  | left   | upper side (20), 2.3   | 90     | 90          | 120 (base of body2) :36 | 96.8 cast (120), DECIDED |
|        |        | m2                     |        |             |                         |                          |
| body1  | bottom | belly                  | 30     | 20          | 20 :26                  | 16.1 cast (20)           |
| body3  | top    | roof                   | 30     | 30          | 30                      | keep                     |
| body   | rear   | rear                   | 60     | 60          | 60 :45-54               | keep                     |
| turret | all    | turret / mantlet       | 100/90 | 100 / 90    | 100 cast all round, 110 | turret 80.6, roof 24.2   |
|        |        |                        |        |             |                         | cast; mantlet face 110   |
|        |        |                        |        |             | mantlet face :63-75     |                          |
Q6 DECIDED ("Assume goh is right"): upper side 120 (is2_43.ext:36). Gates of Hell has the IS-2 1943, 1944 and 1945; the
RobZ stepped nose is the 1943 hull, so is2_43 is the matching version. Cast (CastSteel 0.8063): hull body1 :26,
body2 :36, turret1 :63 (roof 30 -> 24.2), turret2 :70; each entry gets the cast comment. Mantlet face 110 (turret3
:75) is not cast. Roof 30 and rear 60 stay (not cast volumes in the RobZ split). Fenders 5 (:9-12) left out.
Status now: SURE. Form a. Size S. Outline 5.11.

### 20 isu122 ISU-122 - NOT SURE - GoH isu122s.ext:35-81

| volume | slot   | plate (tilt)           | today | [S]   | [G]                      | proposed                   |
|--------|--------|------------------------|-------|-------|--------------------------|----------------------------|
| body2  | front  | lower nose (30)        | 90    | 90    | 90 :35                   | keep                       |
| body2  | top    | upper nose (57) + roof | 30    | 90    | 60 upper nose (top :35), | form b, own 60, DECIDED    |
|        |        |                        |       |       | roof 30 :43              |                            |
| body4  | front  | casemate front (30)    | 90    | 90    | 90 + mantlet 100 cast    | keep 90; mantlet 80.6 cast |
|        |        |                        |       |       | :70                      |                            |
| body4  | left   | casemate side          | 75    | 75-90 | 75 :43, cheek 65 :51     | keep                       |
| body   | bottom | belly                  | 30    | 20    | 20                       | own 20                     |
| body   | rear   | rear                   | 60    | 60    | 60                       | keep                       |
Q7 DECIDED ("Assume goh is right"): upper nose 60 (isu122s.ext:35). Version note (build comment, owner rule): figures
from
Gates of Hell ISU-122S, a different version: the S has the D-25S gun in a new mantlet; the hull and casemate plates
are the same, the mantlet 100 (cast, :70) is the S part and is brought over with this note (80.6 with the cast
comment). Track links 30, fenders 5 and mud guards 4 (:23-33) left out (A2). Status now: SURE. Form b. Size M.
Outline 5.12.

### 21-22 cromwell_mk_vi / mk_vii - NOT SURE - GoH cromwell6.ext:30-135, cromwell7.ext:24-149

| volume | slot   | plate (tilt)          | today       | [K] D12 med | [G]              | proposed                    |
|--------|--------|-----------------------|-------------|-------------|------------------|-----------------------------|
| body1  | front  | nose (20)             | 64/102      | 57-64 / 101 | 57 nose, 63.5    | 57 nose; 63.5 driver plate  |
|        |        |                       |             |             |                  | (b if one slot)             |
|        |        |                       |             |             | driver plate;    |                             |
|        |        |                       |             |             | VII box 102 +    |                             |
|        |        |                       |             |             | 82.4 nose :24-62 |                             |
| body1  | top    | glacis roof (73)      | 14          | 25-30       | 30 :30           | form b, own 30              |
| body1  | top    | belly front (68)      | 14          | 8-14        | 25.4 bottom (75) | to bottom slot, own 25.4    |
|        |        |                       |             |             | :30              |                             |
| body1  | left   | side                  | 44          | 32          | 39 lower, 44-46  | 39 lower; 44 / 46 upper,    |
|        |        |                       |             |             |                  | DECIDED                     |
|        |        |                       |             |             | upper :30-54     |                             |
| body   | bottom | belly                 | 14          | 6-8         | 10 :46-85        | own 10                      |
| body   | rear   | rear                  | 32          | 32          | 20 hull, 38      | 20 hull; 38 engine (30.0    |
|        |        |                       |             |             |                  | cast engine3)               |
|        |        |                       |             |             | engine :66-85    |                             |
| turret | all    | turret                | 76/64/57/20 | 76/63/57/20 | 76.7 (VII 101.4) | cast 0.85: 65.2 / 54.1 /    |
|        |        |                       |             |             |                  | 48.2 / 17.0 (VII front      |
|        |        |                       |             |             |                  | 86.2)                       |
|        |        |                       |             |             | / 63.7 / 56.7 /  |                             |
|        |        |                       |             |             | 20 :91-118       |                             |
| -      | -      | track guards / skirts | none        | -           | armor1-5 25 / 14 | own volumes, form c (step   |
|        |        |                       |             |             |                  | 8)                          |
|        |        |                       |             |             | / 6 :115-135     |                             |
Q8 DECIDED ("Assume goh is right"): lower side 39, upper side 44 (body2 :38) and 46 (body3 :46); [K] 32 dropped.
Versions: RobZ has two models with four defs (cromwell_mk_vi folder: mk_vi, mk_viii; cromwell_mk_vii folder: mk_vii,
mk_iv); Gates of Hell has cromwell4 to cromwell8, so each def takes its own (owner: each uses its own). Only
cromwell6 and cromwell7 were read: mk_iv and mk_viii need cromwell4.ext / cromwell8.ext read at build time [T].
Cast, each volume with its own factor: body4 0.79 (:54, upper side 46 -> 36.3), engine3 0.79 (:82, side 39 -> 30.8,
rear 38 -> 30.0), turret1 0.85 (:91, 76.7 / 63.7 / 56.7 / 20 -> 65.2 / 54.1 / 48.2 / 17.0); VII turret1 front
101.4 x 0.85 = 86.2 (cromwell7.ext:94). VII add-on plates are own volumes (form c): body5 102 x 0.77 = 78.5 on the
driver plate (:57), body6 82.4 x 0.81 = 66.7 on the nose (:62), turret5 101.4 x 0.76 = 77.1 on the turret front
(:118); check in armorsim that the VII turret front is meant as two plates in series (turret1 and turret5) [T].
Track guard plates armor1-5 (cromwell6.ext:115-135) / armor1-7 (cromwell7.ext:123-149) own volumes, form c.
Status now: SURE. Form b (+ c at step 8). Size M. Outline 5.13.

### 23 pz6bh Tiger II (Henschel) - SURE - GoH tiger2h.ext:43-112

| volume  | slot   | plate (tilt)           | today | [K] D2 hi | [G]                  | proposed                      |
|---------|--------|------------------------|-------|-----------|----------------------|-------------------------------|
| body1   | front  | upper glacis (50)      | 150   | 150       | 150 (top :43, body2  | keep                          |
|         |        |                        |       |           | :52)                 |                               |
| body1   | right  | lower glacis (50)      | 80    | 100       | 100 :43              | own 100                       |
| body1   | bottom | belly                  | 40    | 40 / 25   | 25 :43-70            | own 25 [G], DECIDED           |
| body2   | left   | upper side (25)        | 80    | 80        | 80 :52               | keep                          |
| body    | rear   | rear                   | 80    | 80        | 80 :61-70            | keep                          |
| turret  | front  | turret front (9)       | 185   | 180       | 185 :79-87           | keep 185                      |
| turret  | right  | turret front roof (77) | 80    | 40        | 40 roof :79          | own 40                        |
| turret  | top    | turret roof            | 40    | 40        | 40                   | keep                          |
| mantlet | all    | mantlet                | 150   | -         | 110 base, 200 front, | 88.7 cast all but front;      |
|         |        |                        |       |           |                      | front 120.9 cast (RobZ 150)   |
|         |        |                        |       |           | cast :96             |                               |
Form a. Size S.
Now: SURE. Mantlet cast (tiger2h.ext:96, CastSteel 0.8063): every slot but the front 110 x 0.8063 = 88.7. The Gates
of Hell front 200 is a game value, so the front keeps RobZ 150 as the nominal: 120.9 with `; cast: nominal 150 mm
(RobZ; Gates of Hell 200 is a game value) x 0.8063 = 120.9` (A1). Side skirts 5 (shield_tear, :20-29) own volumes,
form c; turret spare track links 30 (:11-18) left out.

### 24 m5a1 Stuart - NOT SURE - GoH m5a1_stuart.ext:25-75

| volume  | slot   | plate (tilt)     | today | [K] D11 med | [G]           | proposed          |
|---------|--------|------------------|-------|-------------|---------------|-------------------|
| body1   | front  | lower front (37) | 29    | 29-44       | 63.5 :25      | own 63.5, DECIDED |
| body1   | right  | upper front (48) | 25    | 29          | 28.5 :25-33   | own 28.5          |
| body1   | left   | side             | 25    | 25-29       | 28.5 :25      | own 28.5          |
| body    | top    | hull roof        | 29    | 13          | 12.7 :33-52   | own 12.7          |
| body    | bottom | belly            | 29    | 6-12        | 12.7 :25      | own 12.7          |
| body    | rear   | rear             | 25    | 25          | 25.4 / 10 :45 | own 25.4          |
| turret  | front  | turret front     | 38    | 38          | 44.4 :63      | own 44.4 [G]      |
| turret  | top    | turret roof      | 38    | 13          | 12.7 :63      | own 12.7          |
| mantlet | all    | mantlet          | 51    | 51          | 50.8 :75      | own 50.8          |
Q9 DECIDED ("Assume goh is right"): lower front 63.5 (m5a1_stuart.ext:25). No cast part. Sand shields 5 (shield_tear
:9-14)
own volumes, form c. Status now: SURE. Form a. Size S. Outline 5.14.

### 25 mk3 Valentine III - SURE (was NOT SURE) - GoH valentine_mk3.ext:16-88

Today: sides 60, roof 22, belly 22, turret roof 20. [G]: front 60, lower side 50, sloped pannier 30 (body2 left :23),
roof 20, belly 20, rear 60 / 17, turret front 65, side 60-65, roof 15-20. [K] D14 lo had side 60.
Proposed: side 50 [G], roof 20, belly 20; turret cast (valentine_mk3.ext:68 turret2, :88 turret6, CastSteel 0.8063):
front 65 -> 52.4, side 60 -> 48.4, roof 20 -> 16.1, each with the cast comment. Form a. Size S. Outline 5.15: answered
(Gates of Hell names this model valentine_mk3).

### 26 mk7 Tetrarch - SURE (was NOT SURE) - GoH tetrarch_mk7.ext:18-98

Today 16 / 16 / 14 / 8 on both areas. [G]: front 16, side 14, rear 6-10, roof 7, belly 6, glacis 10 (right slot :25),
turret 14 side, 16 front, 10 rear, roof 7; track guards 4. Proposed: side 14, rear 10, roof 7, belly 6. Form a.
Size S. Outline 5.16: answered.

### 28 pz4g Panzer IV G - SURE - GoH panzer4g.ext:20-65

Gates of Hell models the late G: nose and driver plate 80, glacis 20, side 30, belly 10, roof 12, turret front 50,
side 30, roof 16 (all as pz4h). RobZ today 80 matches. Proposed: as pz4h (two re-tags plus own values). Size M.
Outline 5.18: decided. Version note (build comment): figures from Gates of Hell panzer4g, the late G (80 front); an
early G had 50. No skirts and no cast part in Gates of Hell panzer4g.

### 29 mk2a Matilda II - SURE (was NOT SURE) - GoH matilda2_mk3.ext:22-117

| volume | slot  | plate (tilt)       | today | [K] D13 med | [G]                         | proposed                   |
|--------|-------|--------------------|-------|-------------|-----------------------------|----------------------------|
| body1  | front | nose               | 78    | 78          | 78 cast :22                 | 62.9 cast (78)             |
| body1  | top   | glacis (70)        | 22    | 47          | 47 :22; upper glacis 35 :48 | 37.9 cast (47); upper      |
|        |       |                    |       |             |                             | glacis 35 not cast         |
| body1  | rear  | front part of side | 55    | 65-70       | 70 :39, :60                 | form b to left, 56.4 cast  |
|        |       |                    |       |             |                             | (70)                       |
| body1  | left  | side               | 70    | 70 (+25)    | 40 lower hull + skirt 22-40 | lower 32.3 cast (40),      |
|        |       |                    |       |             |                             | skirt own box; upper 56.4  |
|        |       |                    |       |             |                             | cast (70)                  |
|        |       |                    |       |             | :111-117, 70 upper :39      |                            |
| body   | rear  | rear               | 55    | 55          | 55 :53, :69                 | keep                       |
| body3  | top   | roof               | 22    | 20          | 20 :30-69                   | 16.1 cast (20)             |
| turret | all   | turret             | 75    | 75          | 75 cast, roof 18, ring 60   | 60.5 / roof 14.5 / ring    |
|        |       |                    |       |             |                             | 48.4 cast                  |
|        |       |                    |       |             | :75-105                     |                            |
Now: SURE. Gates of Hell marks nearly the whole tank cast (CastSteel 0.8063 in body1 :22, body2 :30, body3 :39,
engine2 :60, turret1-6 :75-101, cupola :105, skirts armor1/2 :111-117); upper glacis 35 (body4 :48) is not cast;
rear 55 (:53, :69): check the cast key at build time [T]. Skirts armor1/2 are own volumes, form c: 22 -> 17.7, side
slot 40 -> 32.3, each with the cast comment; the lower side stays 32.3 and is never raised to stand in for the skirt.
shield1/2 25 (:9-10) not identified, left out [I] (A2). Form b (+ c at step 8). Size M. Outline 5.17: answered.

### 30 pz6h Tiger I H - SURE - GoH tiger1h.ext:40-106

As pz6e with: turret front 130 (mantlet area, :72), turret roof 26 (:72), and the lower nose plate on its own left slot
at 82 (:40). RobZ body3 front 100 holds nose and lower nose plate: form b, lower plate to a free slot at 82
([G], Q1 DECIDED as pz6e). Other plates match RobZ today. Mantlet cast (tiger1h.ext:81, CastSteel 0.8063): 130 ->
104.8 with the cast comment. Now: SURE. Size M.

SURE now (30, after the owner answers of 2026-11-29): all 30 models. Before Gates of Hell 8, after the read 22.
The 8 that were NOT SURE (pz38t, t60, jagdpanzer_iv, is2, isu122, cromwell_mk_vi, cromwell_mk_vii, m5a1) are
settled by "Assume goh is right" and the version rule; their headings keep the old word, their "Now" lines win.

## 5. Outlines

Views are rough (not to scale), front to the left. Letters name plates. "today" is [V tool]. Each outline keeps its
questions; a question Gates of Hell answers is marked "answered by [G] file:line".

The plate letters and the "real" column are from the first plan ([K]); the Gates of Hell figures for every
letter are in the model's block in section 4. The final figure (owner answers 2026-11-29) is the block's "proposed"
column and its "Now" line; table 6.5 lists every change. Questions below are marked DECIDED.

### 5.1 stug3g / stuh42 (StuG III G, StuH 42)

```
side view
              ____________________
     C ->    /  casemate roof  D  |____
     B ->   /|                    |    |____ G engine deck
   A ->  __/ |  casemate side E   |         |
        |    |____________________|_________|
        |__________ hull side F _____________|  H rear
         \______________ belly J ___________/
```

| letter | plate              | real [tag]       | today | proposed volume      | what is unsure                  |   |
|--------|--------------------|------------------|-------|----------------------|---------------------------------|---|
| A      | lower nose (22)    | 50+30 [K D7 lo]  | 80    | body1 front          | 80 single plate or 50+30 bolted |   |
| B      | upper nose (52)    | 50? / 80? [K lo] | 80    | body1 front or right | real thickness                  |   |
| C      | casemate front     | 50+30 [K D7 lo]  | 80    | body2 front          | -                               |   |
| D      | casemate roof      | 10-17 [K lo]     | 30    | body3/4 top          | roof figure                     |   |
| E      | casemate side (10) | 30 [K D7 lo]     | 30    | body7/8 left         | -                               |   |
| F      | hull side          | 30 [K D7 lo]     | 30    | body1 left           | belly edge shares this slot     |   |
| G      | engine deck        | 16? [N]          | ?     | engine top           | no source                       |   |
| H      | rear               | 30-50 [K lo]     | 30    | body rear            | rear figure                     |   |
| J      | belly              | 16-20 [K lo]     | 30    | body1 bottom         | figure                          |   |

Q1 answered by [G] stug3g.ext:31: the upper nose is 80, no re-tag of body1 front.
Q2 answered by [G] stug3g.ext:31-58: belly 15, flat roof 10, engine deck 16 (StuH 42 the same).

### 5.2 brummbar (Sturmpanzer IV)

```
side view
           _______________________
   C ->   /     casemate roof D   |_______
  B ->   /   casemate side E      | G eng |
 A -> __/_________________________|_______|
     |  glacis roof K (73)                |  H rear
     |_______ hull side F ________________|
      \_______________ belly J __________/
```

| letter | plate                 | real [tag]     | today | proposed volume         | what is unsure           |   |
|--------|-----------------------|----------------|-------|-------------------------|--------------------------|---|
| A      | hull front (vertical) | 80 [K D15 lo]  | 100   | body1 front             | 80 or 100 on this series |   |
| K      | glacis roof (73)      | 20-25 [K lo]   | 100   | body1 right (form b)    | figure                   |   |
| C      | casemate front (38.6) | 100 [K D15 lo] | 100   | body2 front             | -                        |   |
| D      | casemate roof         | 20 [K lo]      | 10    | body2 top               | figure                   |   |
| E      | casemate side         | 50 [K lo]      | 50    | body2 left              | -                        |   |
| F      | hull side             | 30 (+5 skirt)  | 50    | body1 left              | does side arg 50 hit it  |   |
| G      | engine deck           | 10-16 [K lo]   | 45    | engine left (roof slot) | figure                   |   |
| J      | belly                 | 10 [K lo]      | 10    | body1 bottom            | -                        |   |

Q1 answered by [G] sturmpanzer4.ext:33: hull front 80.
Q2 answered by [G] sturmpanzer4.ext:33-42: hull side 30, casemate side 50.

### 5.3 pz1b (Panzer I B)

```
side view
              ___
          ___| T |____   T turret (roof R)
   A -> _/ G glacis   |______
       |  hull side S        |  H rear
       |_____________________|
        \______ belly J ____/
```

| letter | plate        | real [tag]   | today | proposed volume | what is unsure      |
|--------|--------------|--------------|-------|-----------------|---------------------|
| A      | nose (25)    | 13 [K D8 lo] | 13    | body1 front     | -                   |
| G      | glacis (72)  | 6-8 [K lo]   | 10    | body1 right     | figure              |
| S      | hull side    | 13 [K D8 lo] | 10    | body1 left      | 13 or 10 lower side |
| J      | belly        | 5 [K lo]     | 6     | body1 bottom    | -                   |
| T      | turret front | 13 [K D8 lo] | 15    | turret front    | -                   |
| R      | turret roof  | 8 [K lo]     | 15    | turret top      | figure              |

Q1 answered by [G] panzer1b.ext:51: turret front 14, side 13, roof 8.

### 5.4 pz38t (38(t) B)

```
side view                         top view of the front
        ___                          ______________
   ____| T |________                |  G glacis    |
A ->|G  ___________ |__  H rear      |______________|
    |  hull side S     |            A nose  (all on body2 front)
 B ->\_____ belly J ___/
```

| letter | plate            | real [tag]    | today | proposed volume       | what is unsure             |   |
|--------|------------------|---------------|-------|-----------------------|----------------------------|---|
| A      | nose / front     | 25 [K D9 med] | 30    | body2 front           | 25 (B) or 50 (E and later) |   |
| G      | glacis roof (74) | 10-12 [K med] | 30    | body2 right (form b)  | figure                     |   |
| B      | belly front (71) | 8 [K med]     | 30    | body2 bottom (form b) | figure                     |   |
| S      | side             | 15 [K D9 med] | 15    | body2 left            | -                          |   |
| J      | belly            | 8 [K D9 med]  | 8     | body2 bottom          | -                          |   |
| T      | turret front     | 25 [K D9 med] | 25    | turret front          | -                          |   |

Q1 DECIDED (6.3 Q3, "If versions are different and the only option in robz then just bring the info over and note it"):
Gates of Hell 38(t) F figures with a version note: front 50, upper side 30, turret front 50, glacis 12, belly 8,
turret roof 12 (pz38t_f.ext:28-75).

### 5.5 pz1 (Panzer I A)

```
side view
              ___
          ___| T |____   T turret (front F, roof R)
   A -> _/ G glacis   |______
       |  hull side S        |  H rear
       |_____________________|
        \______ belly J ____/
```

| letter | plate        | real [tag]   | today | proposed volume | what is unsure |
|--------|--------------|--------------|-------|-----------------|----------------|
| A      | nose         | 13 [K D8 lo] | 13    | body1 front     | -              |
| G      | glacis (68)  | 8-13 [K lo]  | 13    | body1 right     | figure         |
| S      | side         | 13 [K D8 lo] | 13    | body1 left      | -              |
| J      | belly        | 5 [K lo]     | 6     | body1 bottom    | -              |
| F      | turret front | 13 [K D8 lo] | 8     | turret front    | -              |
| R      | turret roof  | 8 [K lo]     | 6     | turret top      | figure         |

Q1 answered by [G] panzer1b.ext:51 (Ausf B, same plates as A): turret front 14, roof 8.

### 5.6 pz2f (Panzer II F)

```
side view
              _____
          ___|  T  |______   T turret (front F, front roof P)
   A -> _/ G glacis (70)  |______
       |  hull side S            |  H rear
       |_________________________|
        \_______ belly J _______/
```

| letter | plate             | real [tag]   | today | proposed volume | what is unsure           |
|--------|-------------------|--------------|-------|-----------------|--------------------------|
| A      | nose / front      | 35 [K D8 lo] | 35    | body1 front     | -                        |
| G      | glacis (70)       | 20? [K lo]   | 20    | body1 right     | figure                   |
| S      | side              | 15-20 [K lo] | 20    | body1 left      | 15 or 20                 |
| J      | belly             | 5 [K lo]     | 15    | body1 bottom    | belly shares area top 15 |
| F      | turret front      | 30 [K D8 lo] | 35    | turret front    | -                        |
| P      | turret front roof | 10 [K lo]    | 15    | turret right    | figure                   |

Q1 answered by [G] panzer2f.ext:52-58: turret front 30.

### 5.7 pz2l (Luchs)

```
side view
              ______
          ___|  T   |_______   T turret (front roof P on right slot)
   A -> _/ G glacis (76)    |_______
       |  hull side S               |  H rear
       |____________________________|
        \________ belly J _________/
```

| letter | plate             | real [tag]   | today | proposed volume | what is unsure |
|--------|-------------------|--------------|-------|-----------------|----------------|
| A      | front             | 30 [K D8 lo] | 30    | body1 front     | -              |
| G      | glacis (76)       | 10-20? [N]   | 15    | body1 right     | no figure      |
| S      | side              | 20 [K D8 lo] | 15    | body1 left      | -              |
| H      | rear              | 20 [K lo]    | 15    | body rear       | -              |
| J      | belly             | 10 [K lo]    | 8     | body1 bottom    | -              |
| P      | turret front roof | 12 [K lo]    | 15    | turret right    | figure         |

Q1 answered by [G] panzer2l.ext:22-44: sides 20 on hull and turret, rear 20, glacis 20.

### 5.8 pz3n / pz3_m / pz3 (Panzer III J, M, N)

```
side view
                  ________
            _____|   T    |______     T turret
   C ->  __|  driver plate C     |_______
  B ->  / G glacis (84)                  |  H rear
 A ->  |______ hull side S ______________|
        \__________ belly J ____________/
 (M/N: spaced 20 mm plate V in front of C)
```

| letter | plate              | real [tag]      | today | proposed volume      | what is unsure        |
|--------|--------------------|-----------------|-------|----------------------|-----------------------|
| A      | lower nose (22)    | 50 [K D8 lo]    | 50    | body1 front          | -                     |
| B      | upper nose (53)    | 25? / 50 [K lo] | 50    | body1 top (form b)   | figure                |
| G      | glacis (84)        | 25 [K lo]       | 30    | body1 right          | figure                |
| C      | driver plate (10)  | 50 [K D8 lo]    | 50    | body2 front          | -                     |
| V      | spaced plate (M/N) | 20 [K lo]       | none  | box body<N> (form c) | add or skip           |
| S      | side               | 30 [K D8 lo]    | 30    | body1 left           | belly shares the slot |
| H      | rear               | 50 [K lo]       | 50    | body rear            | -                     |
| J      | belly              | 16 [K lo]       | 22    | body1 bottom         | -                     |

Q1 answered by [G] panzer3n.ext:46: the upper nose is 50, no re-tag of body1 front.
Q2 DECIDED (6.3 Q10, "Spaced plates are their own thing."): pz3n gets the 20 mm spaced plate as its own box
(panzer3n.ext:97); pz3_m has both boxes already (armor_hull, armor_turret 20). Skirts 5 are own volumes too.

### 5.9 t60 (T-60)

```
side view
               ____
         _____| T  |________________
  G ->  /   glacis roof (70.6)      |__ K rear deck
 A ->  |___________ hull side S ______|
        \___________ belly J ________/   (J and K on the bottom slot)
```

| letter | plate              | real [tag] | today | proposed volume    | what is unsure     |
|--------|--------------------|------------|-------|--------------------|--------------------|
| G      | upper front (70.6) | 15 [S]     | 15    | body1 right        | -                  |
| A      | lower front        | 35 [S]     | 20    | body1 front        | figure             |
| S      | side               | 15 [S]     | 15    | body1 left         | -                  |
| K      | rear deck          | 10-13 [S]  | 10    | body1 top (form b) | which slot is free |
| J      | belly              | 7-10 [S]   | 10    | body1 bottom       | -                  |
| T      | turret             | 25-35 [S]  | 15    | turret front/side  | figure             |

Q1 DECIDED (6.3 Q4, "Assume goh is right"): turret 15 and lower front 20 (t60.ext:16-47), as RobZ today.

### 5.10 jagdpanzer_iv

```
side view
          ___________________________
  B ->   /  casemate front (43-50)   |_______
 A ->   /__ lower front (54) ________| eng   |
       |________ hull side S ________________|  H rear
        \______________ belly J ____________/
```

| letter | plate            | real [tag]         | today | proposed volume | what is unsure      |
|--------|------------------|--------------------|-------|-----------------|---------------------|
| B      | casemate front   | 60 / 80 [K D5 med] | 80    | body1/3 front   | early 60 or late 80 |
| A      | lower front (54) | 50 / 60 [K D5 med] | 80    | body4 front     | figure              |
| S      | side             | 30 / 40 [K D5 med] | 40/30 | body left       | -                   |
| H      | rear             | 20 [K D5 med]      | 20    | body rear       | -                   |
| J      | belly            | 10 [K D5 med]      | 22    | body bottom     | -                   |

Q1 DECIDED (6.3 Q5): late L48 figures, 80 front, 50 lower front (jagdpanzer4_l48.ext:40-54), matching RobZ
today; the early entity (60 front, jagdpanzer4_l48_early.ext:33) is named in the version note.

### 5.11 is2 (IS-2)

```
side view
                 _______
           _____|   T   |______________
  B ->    / stepped upper nose (60)    |
 A ->    /__ lower nose (30) __________|   H rear
         |________ hull side S ________|
          \__________ belly J ________/
```

| letter | plate               | real [tag]            | today  | proposed volume | what is unsure      |   |
|--------|---------------------|-----------------------|--------|-----------------|---------------------|---|
| B      | upper nose (60)     | 120 / 100 [K D10 med] | 90     | body1 right     | stepped or straight |   |
| A      | lower nose (30)     | 100 [K D10 med]       | 100    | body1 front     | -                   |   |
| S      | side (15)           | 90 [K D10 med]        | 90     | body1 left      | -                   |   |
| H      | rear                | 60 [K D10 med]        | 60     | body rear       | -                   |   |
| J      | belly               | 20 [K D10 med]        | 30     | body1 bottom    | -                   |   |
| T      | turret front / side | 100 / 90 [K med]      | 100/90 | turret          | -                   |   |

Q1 answered by [G] is2_43.ext:36: the upper nose is 120.
Q2 DECIDED (6.3 Q6, "Assume goh is right"): upper hull side 120 (is2_43.ext:36); cast, enter 96.8 (6.6).

### 5.12 isu122 (ISU-122)

```
side view
         __________________________
  C ->  /  casemate front (30)     |____________
 B ->  / upper nose (57)  [top slot]            |
A ->  |__ lower nose (30) ______________________|  H rear
       \_____________ belly J _________________/
```

| letter | plate           | real [tag] | today | proposed volume      | what is unsure    |
|--------|-----------------|------------|-------|----------------------|-------------------|
| C      | casemate front  | 90 [S]     | 90    | body4 front          | -                 |
| B      | upper nose (57) | 90 [S]     | 30    | body2 right (form b) | figure, free slot |
| A      | lower nose (30) | 90 [S]     | 90    | body2 front          | -                 |
| S      | casemate side   | 75-90 [S]  | 75    | body4 left           | figure            |
| R      | roof            | 20-30 [S]  | 30    | body2/4 top          | -                 |
| J      | belly           | 20 [S]     | 30    | body bottom          | -                 |

Q1 DECIDED (6.3 Q7): re-tag the upper nose to its own slot at 60 (isu122s.ext:35); hull common to 122 and 122S.

### 5.13 cromwell_mk_vi / cromwell_mk_vii

```
side view
                ________
          _____|   T    |_______________
  G ->   / glacis roof (73) [top slot]  |
 A ->   |__ nose (20) __________________|   H rear
 B ->    \ belly front (68) [top slot]  |
          \__________ belly J _________/
```

| letter | plate              | real [tag]           | today  | proposed volume       | what is unsure |
|--------|--------------------|----------------------|--------|-----------------------|----------------|
| A      | nose / front       | 64 / 101 [K D12 med] | 64/102 | body1 front           | -              |
| G      | glacis roof (73)   | 25-30 [K D12 med]    | 14     | body1 top             | figure         |
| B      | belly front (68)   | 8-14 [K lo]          | 14     | body1 bottom (form b) | figure         |
| S      | side               | 32 [K D12 med]       | 44     | body1 left            | -              |
| H      | rear               | 32 [K D12 med]       | 32     | body rear             | -              |
| J      | belly              | 6-8 [K lo]           | 14     | body1 bottom          | -              |
| T      | turret 76/63/57/20 | [K D12 med]          | same   | turret                | -              |

Q1 DECIDED (6.3 Q8): sides 39 lower, 44 / 46 upper (cromwell6.ext:30-54); [K] 32 dropped.

### 5.14 m5a1 (Stuart)

```
side view
              _______
         ____|   T   |_________     T turret (roof R)
  B ->  / upper front (48)     |___
 A ->  |__ lower front (37) _______|  H rear
        \_________ belly J _______/
```

| letter | plate            | real [tag]     | today | proposed volume | what is unsure |
|--------|------------------|----------------|-------|-----------------|----------------|
| B      | upper front (48) | 29 [K D11 med] | 25    | body1 right     | -              |
| A      | lower front (37) | 29-44 [K med]  | 29    | body1 front     | figure         |
| S      | side             | 25-29 [K med]  | 25    | body1 left      | -              |
| -      | hull roof        | 13 [K D11 med] | 29    | body top        | -              |
| R      | turret roof      | 13 [K D11 med] | 38    | turret top      | -              |
| J      | belly            | 6-12 [K med]   | 29    | body1 bottom    | -              |

Q1 answered by [G] m5a1_stuart.ext:25-63: roofs and belly 12.7; top argument 0 + own values.
Q2 DECIDED (6.3 Q9): lower front 63.5 (m5a1_stuart.ext:25).

### 5.15 mk3 (Valentine, assumed Mk III)

```
side view
              _______
         ____|   T   |__________
  A ->  |  front (vertical)     |___
        |______ hull side S _______|  H rear
         \_______ belly J ________/
```

| letter | plate        | real [tag]      | today | proposed volume | what is unsure    |
|--------|--------------|-----------------|-------|-----------------|-------------------|
| A      | front        | 60 [K D14 lo]   | 60    | body1 front     | -                 |
| S      | side         | 60 / 30-60 [lo] | 60    | body left       | lower side figure |
| H      | rear         | 60? [K lo]      | 60    | body rear       | figure            |
| R      | roof         | 10-20 [K lo]    | 22    | body top        | figure            |
| J      | belly        | 7-20 [K lo]     | 22    | body bottom     | figure            |
| T      | turret 65/60 | [K D14 lo]      | 65/60 | turret          | -                 |

Q1 answered by [G] valentine_mk3.ext:16-88: belly 20, roof 20, side 50 (Gates of Hell model
of the same mark).

### 5.16 mk7 (Tetrarch)

```
side view
             _____
        ____|  T  |______
  A -> |  front          |__
       |___ hull side S ____|  H rear
        \____ belly J _____/
```

| letter | plate | real [tag] | today | proposed volume | what is unsure |
|--------|-------|------------|-------|-----------------|----------------|
| A      | front | 14-16 [S]  | 16    | body front      | -              |
| S      | side  | 14 [S]     | 16    | body left       | -              |
| H      | rear  | 10 [S]     | 14    | body rear       | figure         |
| R      | roof  | 4-8 [S]    | 8     | body top        | -              |
| J      | belly | 4 [S]      | 8     | body bottom     | figure         |

Q1 answered by [G] tetrarch_mk7.ext:18-61: side 14, rear 10, roof 7, belly 6.

### 5.17 mk2a (Matilda II)

```
top view of the hull                       side view
   ______________________________                ______
  | front part of side [rear slot]|          ___|  T   |____
A |                               | H     A |  side S + skirt|
  |______________________________|          \___ belly J ___/
```

| letter | plate              | real [tag]     | today | proposed volume     | what is unsure       |
|--------|--------------------|----------------|-------|---------------------|----------------------|
| A      | nose               | 78 [K D13 med] | 78    | body1 front         | -                    |
| S1     | front part of side | 65-70 [K med]  | 55    | body1 left (form b) | -                    |
| S      | side               | 70 [K D13 med] | 70    | body1 left          | skirt own volume (c) |
| H      | rear               | 55 [K D13 med] | 55    | body1 rear          | -                    |
| R      | roof               | 20 [K D13 med] | 22    | body3 top           | -                    |
| T      | turret             | 75 [K D13 med] | 75    | turret              | bottom face exposed  |

Q1 answered by [G] matilda2_mk3.ext:39-60: the front part of the side is 70; re-tag at 70.

### 5.18 pz4g (Panzer IV G)

Same outline as pz4h (section 4 block 5). The one question:
Q1 DECIDED: late G figures (panzer4g.ext:20, 80) with a version note (owner version rule).

## 6. Closing

Owner answers 2026-11-29, word for word: "Assume goh is right"; "Spaced plates are their own thing."; "Build the cast
factor in but comment it"; "If versions are different and the only option in robz then just bring the info over and
note it". This closing is rewritten for them; 6.5 lists every plate they change, 6.6 the cast rule.

### 6.1 Order of work and size

| order | model(s)                         | form      | size                       | why                              |
|-------|----------------------------------|-----------|----------------------------|----------------------------------|
| 1     | pz6e                             | a         | S                          | rank 1; first in-game test; add  |
|       |                                  |           |                            | the cast mantlet 104.8           |
| 2     | pz6h, pz6bh, pz5g, pz4h,         | a (+b)    | S-M each                   | in build now: apply table 6.5    |
|       | jagdpanther, hetzer, t34_2       |           |                            | (cast values, mantlet split,     |
|       |                                  |           |                            | decided figures)                 |
| 3     | pz4g, brummbar, mk2a             | a + b     | M each                     | one or two re-tags               |
| 4     | stug3g + stuh42, pz1b, pz1,      | a         | S each                     | data only                        |
|       | pz2f, pz2l, mk3, mk7             |           |                            |                                  |
| 5     | t60, jagdpanzer_iv, is2, m5a1    | a         | S each                     | SURE since the owner answers     |
| 6     | pz38t, isu122, cromwell_mk_vi +  | a + b     | M each                     | version notes as build comments; |
|       | mk_vii                           |           |                            | read cromwell4.ext and           |
|       |                                  |           |                            | cromwell8.ext first for the      |
|       |                                  |           |                            | mk_iv / mk_viii defs             |
| 7     | pz3n, pz3_m, pz3                 | a + b + c | M each                     | pz3n spaced driver plate box 20  |
|       |                                  |           |                            | (pz3_m has its boxes)            |
| 8     | spaced plates as own volumes:    | c         | M each, L for Cromwell VII | new model volumes (1.3); each    |
|       | skirts on pz4h (hull + turret),  |           |                            | with its own thickness, never    |
|       | stug3g, brummbar, pz5g,          |           |                            | added into the plate behind      |
|       | jagdpanther, jagdpanzer_iv,      |           |                            |                                  |
|       | hetzer, pz3n and pz3_m (hull +   |           |                            |                                  |
|       | turret), pz6bh, m5a1; mk2a       |           |                            |                                  |
|       | skirts; Cromwell track guard     |           |                            |                                  |
|       | plates; Cromwell VII add-on      |           |                            |                                  |
|       | boxes                            |           |                            |                                  |

### 6.2 What to test in the game on the first model (pz6e)

1. armorsim table pz6e on a changed copy: every body*/turret* slot shows the own value, none reads 0 or the base
   number by mistake.
2. armorsim shot: driver plate 102, lower side 62, upper side 82, turret roof 40, mantlet 104.8 (a decimal value
   must read back as 104.8, not 104 or 105).
3. In game (a test mod copy, never the live mod): a fixed gun 500 m in front fires AP at the driver plate; a gun that
   went through 62 before must now fail.
4. A shell from above on the turret front roof: the result must follow 40, not 82.
5. A hit on the hull side behind the wheels reads 62, not 82.
6. Read game.log after each run: no volume or armour warnings, no "unknown" keys.
7. Crew kill, fire and the penetration report still fire on body hits (tank.inc:142-164 tags unchanged).
8. First form c model (step 8): a shot through a skirt meets the skirt (5) first and then the side at its own value;
   the side value is unchanged.

### 6.3 Questions that still need the owner

All eleven earlier questions are DECIDED by the owner answers of 2026-11-29.

| #   | model(s)          | outcome                                                                                    |
|-----|-------------------|--------------------------------------------------------------------------------------------|
| Q1  | pz6e, pz6h        | DECIDED "Assume goh is right": lower nose plate 82, tiger1h.ext:40 (plate common to E and  |
|     |                   | H)                                                                                         |
| Q2  | pz6e              | DECIDED "Assume goh is right": turret roof 40, tiger1e.ext:72 (same version, late E)       |
| Q3  | pz38t             | DECIDED "...just bring the info over and note it": 38(t) F figures, front 50, upper side   |
|     |                   | 30, turret front 50 (pz38t_f.ext:28-36, :60); note: Gates of Hell 38(t) F, a different     |
|     |                   | version (B had 25 / 15 / 25). Glacis 12, belly 8, lower side 15, turret roof 12 are common |
|     |                   | plates                                                                                     |
| Q4  | t60               | DECIDED "Assume goh is right": turret 15, lower front 20 (t60.ext:16, :47); same vehicle   |
| Q5  | jagdpanzer_iv     | DECIDED "...bring the info over and note it": late L48, 80 front, 50 lower front           |
|     |                   | (jagdpanzer4_l48.ext:40-54), matching RobZ today; note: the early vehicle had 60           |
|     |                   | (jagdpanzer4_l48_early.ext:33)                                                             |
| Q6  | is2               | DECIDED "Assume goh is right": upper side 120 (is2_43.ext:36), same version (1943 stepped  |
|     |                   | nose); cast, enter 96.8                                                                    |
| Q7  | isu122            | DECIDED "Assume goh is right": upper nose 60 (isu122s.ext:35); the hull is common to       |
|     |                   | ISU-122 and ISU-122S                                                                       |
| Q8  | cromwell vi / vii | DECIDED "Assume goh is right": side 39 lower, 44 / 46 upper (cromwell6.ext:30-54)          |
| Q9  | m5a1              | DECIDED "Assume goh is right": lower front 63.5 (m5a1_stuart.ext:25)                       |
| Q10 | pz3n, pz3_m       | DECIDED "Spaced plates are their own thing.": own volume. pz3n gets the 20 box             |
|     |                   | (panzer3n.ext:97); pz3_m has armor_hull and armor_turret 20 already. Rule for all: skirts, |
|     |                   | turret skirts, spaced front plates and add-on plates are own volumes                       |
| Q11 | all cast parts    | DECIDED "Build the cast factor in but comment it": nominal x the volume's CastSteel        |
|     |                   | factor, one decimal, with a comment; see 6.6                                               |

Open, because Gates of Hell data cannot give them (each with a recommendation):

| #  | model(s)                     | open point                                 | recommendation                      |
|----|------------------------------|--------------------------------------------|-------------------------------------|
| A1 | pz6bh, jagdpanther, brummbar | the mantlet front in Gates of Hell is a    | keep RobZ today as the nominal (150 |
|    |                              | game value (200 / 250 / 250), not a plate  | / 100 / 110), cast factor where     |
|    |                              |                                            | Gates of Hell marks the part cast   |
|    |                              |                                            | (as 6.5)                            |
| A2 | most                         | mud guards, fenders, spare track links, MG | leave them out; they are not spaced |
|    |                              | and wheel shields are Gates of Hell        | armour; add later as form c if      |
|    |                              | "shield" volumes too (vehicle.ext:645-718; | wanted                              |
|    |                              | spare tracks CastSteel 0.5 at :663), and a |                                     |
|    |                              | few 20-25 mm "shield" plates are not       |                                     |
|    |                              | identified (pz4h, brummbar shield1/2 20;   |                                     |
|    |                              | mk2a shield1/2 25) [I]                     |                                     |

### 6.4 Named alerts a split would need (listed only, not written)

| alert                        | description                                                                           |
|------------------------------|---------------------------------------------------------------------------------------|
| robz_split_area_nonzero      | a volume has an own slot value but its area side is not 0, so the own value is hidden |
| robz_split_slot_unset        | an area side is 0 and a volume of that area has no own value on that slot             |
| robz_split_series_face       | a plate behind a spaced or add-on box also carries the box's thickness, so it counts  |
|                              | twice                                                                                 |
| robz_split_name_unmatched    | a new volume name matches no area (body*, turret*), so it has no thresholds           |
| robz_split_tag_missing       | a new hull or turret volume lacks {tags "body"} / "turret"; tank.inc skips it         |
| robz_split_component_missing | a new volume lacks {component "body"}; no hull damage, no damage scheme part          |
| robz_split_side_count        | a .vol SIDE chunk count differs from its triangle count after a re-tag                |
| robz_split_godny_hidden      | a def has a Godny hitbox block and nonzero macro sides (A3 step 2, 173 defs)          |
| robz_split_goh_value_raw     | a thickness was taken from Gates of Hell without the unit check of section 3          |
|                              | (game-value mantlets)                                                                 |
| robz_split_cast_uncommented  | a cast entry has no `; cast: nominal N mm x F ... = V` comment, or V is not N x F to  |
|                              | one decimal                                                                           |
| robz_split_version_unnoted   | a figure from a different Gates of Hell version has no version note comment           |

### 6.5 Plates where Gates of Hell replaces the earlier figure

"earlier" = the proposed figure before the owner answers. "[G]" = the Gates of Hell figure (game values marked).
"enter" = what the build writes. "cast" = the CastSteel factor applied (6.6), "-" = not cast. (c) = new own volume.
The first 30 rows are the 8 models being built.

| model         | plate       | earlier   | [G]      | enter             | cast         | file:line                    |
|---------------|-------------|-----------|----------|-------------------|--------------|------------------------------|
| pz6e          | lower nose  | 82 or 60  | 82       | 82                | -            | tiger1h.ext:40               |
|               | plate       | (Q1)      |          |                   |              |                              |
| pz6e          | turret      | 40 or 26  | 40       | 40                | -            | tiger1e.ext:72               |
|               | front roof  | (Q2)      |          |                   |              |                              |
| pz6e          | mantlet     | 130       | 130      | 104.8             | 0.8063       | tiger1e.ext:81-83            |
| pz6h          | lower nose  | 82 or 60  | 82       | 82                | -            | tiger1h.ext:40               |
|               | plate       | (Q1)      |          |                   |              |                              |
| pz6h          | mantlet     | 130       | 130      | 104.8             | 0.8063       | tiger1h.ext:81               |
| pz6bh         | belly       | 25 ([K]   | 25       | 25                | -            | tiger2h.ext:43-70            |
|               |             | 40 open)  |          |                   |              |                              |
| pz6bh         | mantlet,    | 150       | 110      | 88.7              | 0.8063       | tiger2h.ext:96               |
|               | all but     |           |          |                   |              |                              |
|               | front       |           |          |                   |              |                              |
| pz6bh         | mantlet     | 150       | 200 game | 120.9 (RobZ 150)  | 0.8063       | tiger2h.ext:96               |
|               | front       |           | value    |                   |              |                              |
| pz6bh         | side skirts | none      | 5        | 5 (c)             | -            | tiger2h.ext:20-29            |
| pz5g          | mantlet     | 110       | 110      | 88.7              | 0.8063       | panzer5g.ext:88              |
| pz5g          | side skirts | none      | 5        | 5 (c)             | -            | panzer5g.ext:15-26           |
| pz4h          | glacis      | 20 ([K]   | 20       | 20                | -            | panzer4h.ext:47              |
|               |             | 25 open)  |          |                   |              |                              |
| pz4h          | hull skirts | none      | 5        | 5 (c)             | -            | panzer4h.ext:14-23           |
| pz4h          | turret      | none      | 5        | 5 (c)             | -            | panzer4h.ext:25-35           |
|               | skirts      |           |          |                   |              |                              |
| jagdpanther   | belly       | 25 ([K]   | 25       | 25                | -            | jagdpanther.ext:38           |
|               |             | 16 open)  |          |                   |              |                              |
| jagdpanther   | mantlet,    | 100 (or   | 120      | 120               | -            | jagdpanther.ext:73           |
|               | all but     | 120)      |          |                   |              |                              |
|               | front       |           |          |                   |              |                              |
| jagdpanther   | mantlet     | 100       | 250 game | 100 (RobZ)        | -            | jagdpanther.ext:73           |
|               | front       |           | value    |                   |              |                              |
| jagdpanther   | side skirts | none      | 5        | 5 (c)             | -            | jagdpanther.ext:14-23        |
| hetzer        | front,      | 60        | 60       | 48.4              | 0.8063       | hetzer.ext:39, :56, :66      |
|               | lower +     |           |          |                   |              |                              |
|               | upper       |           |          |                   |              |                              |
| hetzer        | side        | 20        | 20       | 16.1              | 0.8063       | hetzer.ext:39, :56           |
| hetzer        | belly       | 10        | 10       | 8.1               | 0.8063       | hetzer.ext:39                |
| hetzer        | roof        | 8         | 8        | 6.5               | 0.8063       | hetzer.ext:56                |
| hetzer        | upper rear  | 8 ([K] 20 | 8        | 6.5               | 0.8063       | hetzer.ext:39, :56           |
|               |             | open)     |          |                   |              |                              |
| hetzer        | mantlet     | 60        | 60       | 48.4              | 0.8063       | hetzer.ext:86-104            |
| hetzer        | Schuerzen   | none      | 5        | 5 (c)             | -            | hetzer.ext:12-17             |
| t34_2         | belly front | 20 ([K]   | 20       | 20                | -            | t3476_42.ext:30              |
|               |             | open)     |          |                   |              |                              |
| t34_2         | turret      | 53        | 53       | 42.7              | 0.8063       | t3476_42.ext:88-96           |
|               | front       |           |          |                   |              |                              |
| t34_2         | turret side | 53        | 53       | 42.7              | 0.8063       | t3476_42.ext:88              |
| t34_2         | turret roof | 15        | 15       | 12.1              | 0.8063       | t3476_42.ext:88              |
| (8 models)    | lower rear  | as before | as       | as before         | -            | section 4 blocks             |
|               | hetzer 20,  |           | before   |                   |              |                              |
|               | all other   |           |          |                   |              |                              |
|               | plates of   |           |          |                   |              |                              |
|               | the 8       |           |          |                   |              |                              |
| stug3g        | side skirts | none      | 5        | 5 (c)             | -            | stug3g.ext:14-21             |
| brummbar      | engine deck | 12        | 10 flat  | 10; 15 if a slot  | -            | sturmpanzer4.ext:57, :65     |
|               |             |           | / 15     | is free           |              |                              |
|               |             |           | sloped   |                   |              |                              |
| brummbar      | casemate    | 50        | 60       | 60 if a slot is   | -            | sturmpanzer4.ext:42          |
|               | front cheek |           |          | free              |              |                              |
| brummbar      | mantlet     | 110       | 250 game | 88.7 (RobZ 110)   | 0.8063       | sturmpanzer4.ext:73          |
|               |             |           | value    |                   |              |                              |
| brummbar      | side skirts | none      | 5        | 5 (c)             | -            | sturmpanzer4.ext:13-22       |
| pz38t         | front       | 25 B / 50 | 50 (F)   | 50, version note  | -            | pz38t_f.ext:28-36            |
|               |             | F (Q3)    |          |                   |              |                              |
| pz38t         | upper side  | 15        | 30 (F)   | 30 if a slot,     | -            | pz38t_f.ext:36               |
|               |             |           |          | version note      |              |                              |
| pz38t         | turret      | 25        | 50 (F)   | 50, version note  | -            | pz38t_f.ext:60               |
|               | front       |           |          |                   |              |                              |
| pz3n          | spaced      | none      | 20       | 20 (c)            | -            | panzer3n.ext:97              |
|               | driver      | (Q10)     |          |                   |              |                              |
|               | plate       |           |          |                   |              |                              |
| pz3n          | hull +      | none      | 5        | 5 (c)             | -            | panzer3n.ext:17-35           |
|               | turret      |           |          |                   |              |                              |
|               | skirts      |           |          |                   |              |                              |
| pz3_m         | spaced hull | none      | 20       | keep RobZ boxes   | -            | panzer3m.ext:90, :94         |
|               | + mantlet   | (Q10)     |          | 20                |              |                              |
| pz3_m         | hull +      | none      | 5        | 5 (c)             | -            | panzer3m.ext:14-32           |
|               | turret      |           |          |                   |              |                              |
|               | skirts      |           |          |                   |              |                              |
| t60           | turret,     | 15 / 20   | 15 / 20  | 15 / 20           | -            | t60.ext:16, :47              |
|               | lower front | (Q4)      |          |                   |              |                              |
| jagdpanzer_iv | casemate    | 80 if     | 80 (L48) | 80, version note  | -            | jagdpanzer4_l48.ext:40-54    |
|               | front       | late (Q5) |          |                   |              |                              |
| jagdpanzer_iv | mantlet     | 80        | 75       | 60.5              | 0.8063       | jagdpanzer4_l48.ext:83       |
| jagdpanzer_iv | side skirts | none      | 5        | 5 (c)             | -            | jagdpanzer4_l48.ext:13-26    |
| is2           | lower nose  | 100       | 100      | 80.6              | 0.8063       | is2_43.ext:26                |
| is2           | upper nose  | 120       | 120      | 96.8              | 0.8063       | is2_43.ext:36                |
| is2           | side        | 90        | 90       | 72.6              | 0.8063       | is2_43.ext:26                |
| is2           | upper side  | 90 or 120 | 120      | 96.8              | 0.8063       | is2_43.ext:36                |
|               |             | (Q6)      |          |                   |              |                              |
| is2           | belly       | 20        | 20       | 16.1              | 0.8063       | is2_43.ext:26                |
| is2           | turret      | 100?      | 100      | 80.6              | 0.8063       | is2_43.ext:63-70             |
| is2           | turret roof | 30        | 30       | 24.2              | 0.8063       | is2_43.ext:63                |
| is2           | mantlet     | 90        | 110      | 110               | -            | is2_43.ext:75                |
|               | face        |           |          |                   |              |                              |
| isu122        | upper nose  | 60 or 90  | 60       | 60                | -            | isu122s.ext:35               |
|               |             | (Q7)      |          |                   |              |                              |
| isu122        | mantlet     | 100       | 100 (S)  | 80.6, version     | 0.8063       | isu122s.ext:70               |
|               |             |           |          | note              |              |                              |
| cromwell both | nose        | VI 63.5 / | 57       | 57                | -            | cromwell6.ext:30,            |
|               |             | VII 102   |          |                   |              | cromwell7.ext:24             |
| cromwell both | driver      | in the    | 63.5     | 63.5              | -            | cromwell6.ext:38             |
|               | plate       | nose slot |          |                   |              |                              |
| cromwell both | lower side  | 44 (Q8)   | 39       | 39                | -            | cromwell6.ext:30             |
| cromwell both | upper side  | 44        | 44 / 46  | 44; 46; 36.3      | 0.79 (body4) | cromwell6.ext:38-54          |
|               |             |           | / 46     | (body4)           |              |                              |
|               |             |           | cast     |                   |              |                              |
| cromwell both | belly front | 25        | 25.4     | 25.4              | -            | cromwell6.ext:30             |
| cromwell both | rear        | 32        | 20 hull  | 20; 38; 30.0      | 0.79         | cromwell6.ext:30, :66, :82   |
|               |             |           | / 38     | (engine3)         | (engine3)    |                              |
|               |             |           | engine   |                   |              |                              |
| cromwell vi   | turret      | 76 / 64 / | 76.7 /   | 65.2 / 54.1 /     | 0.85         | cromwell6.ext:91             |
|               | front,      | 57 / 20   | 63.7 /   | 48.2 / 17.0       |              |                              |
|               | side, rear, |           | 56.7 /   |                   |              |                              |
|               | roof        |           | 20       |                   |              |                              |
| cromwell vii  | turret      | 76        | 101.4    | 86.2              | 0.85         | cromwell7.ext:94             |
|               | front       |           |          | (side/rear/roof   |              |                              |
|               |             |           |          | as VI)            |              |                              |
| cromwell vii  | add-on      | none      | 102      | 78.5 (c)          | 0.77         | cromwell7.ext:57             |
|               | driver      |           |          |                   |              |                              |
|               | plate       |           |          |                   |              |                              |
| cromwell vii  | add-on nose | none      | 82.4     | 66.7 (c)          | 0.81         | cromwell7.ext:62             |
| cromwell vii  | add-on      | none      | 101.4    | 77.1 (c)          | 0.76         | cromwell7.ext:118            |
|               | turret      |           |          |                   |              |                              |
|               | front       |           |          |                   |              |                              |
| cromwell both | track guard | none      | 25 / 14  | own volumes (c)   | -            | cromwell6.ext:115-135,       |
|               | plates      |           | / 6      |                   |              | cromwell7.ext:123-149        |
| m5a1          | lower front | 29-44     | 63.5     | 63.5              | -            | m5a1_stuart.ext:25           |
|               |             | (Q9)      |          |                   |              |                              |
| m5a1          | rear        | 25        | 25.4     | 25.4              | -            | m5a1_stuart.ext:45           |
| m5a1          | mantlet     | 51        | 50.8     | 50.8              | -            | m5a1_stuart.ext:75           |
| m5a1          | sand        | none      | 5        | 5 (c)             | -            | m5a1_stuart.ext:9-14         |
|               | shields     |           |          |                   |              |                              |
|               | (skirts)    |           |          |                   |              |                              |
| mk3           | turret      | 65        | 65       | 52.4              | 0.8063       | valentine_mk3.ext:68         |
|               | front       |           |          |                   |              |                              |
| mk3           | turret side | 60        | 60       | 48.4              | 0.8063       | valentine_mk3.ext:88         |
| mk3           | turret roof | 15        | 20       | 16.1              | 0.8063       | valentine_mk3.ext:68         |
| mk2a          | nose        | 78        | 78       | 62.9              | 0.8063       | matilda2_mk3.ext:22          |
| mk2a          | glacis      | 47        | 47       | 37.9              | 0.8063       | matilda2_mk3.ext:22          |
| mk2a          | front part  | 70        | 70       | 56.4              | 0.8063       | matilda2_mk3.ext:39, :60     |
|               | of side     |           |          |                   |              |                              |
| mk2a          | upper side  | 70        | 70       | 56.4              | 0.8063       | matilda2_mk3.ext:39          |
| mk2a          | lower side  | 70        | 40       | 32.3              | 0.8063       | matilda2_mk3.ext:22, :30     |
| mk2a          | roof        | 20        | 20       | 16.1              | 0.8063       | matilda2_mk3.ext:30-39       |
| mk2a          | turret /    | 75 / 18   | 75 / 18  | 60.5 / 14.5 /     | 0.8063       | matilda2_mk3.ext:75-101      |
|               | roof / ring |           | / 60     | 48.4              |              |                              |
| mk2a          | skirts      | none      | 22, side | 17.7 / 32.3 (c)   | 0.8063       | matilda2_mk3.ext:111-117     |
|               |             |           | slot 40  |                   |              |                              |
| pz1, pz4g     | (all)       | as before | as       | as before,        | -            | panzer1b.ext,                |
|               |             |           | before   | version note      |              | panzer4g.ext:20              |

On the 8 models being built: 16 plate values change (pz6e turret roof decided at 40, 2 Tiger I mantlets, 2 Tiger II
mantlet entries, Panther and Jagdpanther mantlets, 6 Hetzer cast plates, 3 T-34 turret plates), 6 [G] figures are
confirmed with the [K] figure dropped, and 6 spaced plates become new own volumes. Largest: Tiger II mantlet sides
150 -> 88.7, Tiger II mantlet front 150 -> 120.9, Tiger I E / H mantlet 130 -> 104.8; Hetzer front 60 -> 48.4.

### 6.6 Cast parts: how Gates of Hell marks them and what to enter

- Mark: a `{CastSteel F}` key inside the volume block, e.g. tiger1e.ext:81-83 `{volume "mantlet" {thickness 130}
  {CastSteel 0.8063} ...}`; the defines carry it too (vehicle.ext:663, `shield_track` 0.5 for spare track links).
- Engine use in Gates of Hell: pierce T_eff = overmatch x T x flaw x CastSteel x hardness
  (gohweb damage/goh-plate-factors-wear:8-12). as64 has no such key (DMG-20), so the factor goes into the value.
  [I] In Gates of Hell it weakens the plate against pierce only; baked into the as64 thickness it also lowers the blast
  check. Listed, not a question.
- Factor: the volume's own value. 0.8063 on every cast volume of the 30 models except the Cromwell: 0.79 (hull body4,
  engine3), 0.85 (turret1), 0.77 / 0.81 / 0.76 (VII add-on boxes body5, body6, turret5).
- Value to enter: nominal mm x factor, one decimal (half up). RobZ already writes decimal thickness values
  (brummbar.def:116 `{thickness 7.5}`; 324 decimal thickness entries in 62 tank defs) [V]; that the engine keeps the
  decimal is [I], checked by 6.2 step 2.
- Comment on every such entry, for example: `; cast: nominal 130 mm x 0.8063 (Gates of Hell cast-steel factor,
  tiger1e.ext:83) = 104.8`. Where the nominal is RobZ's own (game-value mantlet front): `; cast: nominal 150 mm (RobZ;
  Gates of Hell 200 is a game value) x 0.8063 = 120.9`.
- Cast parts per model (Gates of Hell volume, line): pz6e mantlet :81; pz6h mantlet :81; pz6bh mantlet :96; pz5g
  mantlet :88 (gun mount mantlet2 :94); brummbar mantlet :73; hetzer body2 :39, body4 :56, body5 :66, mantlet1-4
  :86-104; t34_2 turret2 :88, turret3 :96; jagdpanzer_iv mantlet :83; is2 body1 :26, body2 :36, turret1 :63,
  turret2 :70; isu122 mantlet :70; cromwell_mk_vi body4 :54, engine3 :82, turret1 :91; cromwell_mk_vii body4 :48,
  engine3 :85, turret1 :94, body5 :57, body6 :62, turret5 :118; mk3 turret2 :68, turret6 :88; mk2a body1 :22,
  body2 :30, body3 :39, engine2 :60, turret1-6 :75-101, cupola :105, armor1/2 :111-117.
- Cast parts with no RobZ volume (left out): cupolas, hatches and MG ports (Tiger I, Tiger II, IS-2), isu122 armor1.
  Hidden inner blocks (t34_2 body3-5) are game values and not used.
- Not cast in Gates of Hell: stug3g, stuh42, pz4h, pz4g, pz1b, pz1, pz2f, pz2l, pz38t, jagdpanther, pz3n, pz3_m,
  pz3, t60, m5a1, mk7.

### 6.7 Owner rule on mantlets (2026-11-29, after this note was written; it replaces open point A1)

Owner: "The mantlet should assume the full thickness over both sections. Otherwise things like heat over
perform. This should be noted where the mantlet gains thickness"

Coordinator's reading: where Gates of Hell gives a mantlet a base figure and a larger figure on a face (where the
mantlet and the plate behind it overlap), the RobZ mantlet takes the larger, full figure on the whole mantlet
(every slot), then the cast factor if the part is marked cast. A comment stands wherever the mantlet gains
thickness. Examples: Jagdpanther 250; Tiger II 200 x 0.8063 = 161.3; Brummbar 250.
Where Gates of Hell has one mantlet figure and a separate turret front plate behind it (Tiger I H), the two are
not added up; that case is an open question (open items Q-18).

Also decided the same day: the Tiger II veteran and ace are split too ("3 split them"); the gun barrel value in
the shared class macros goes to the Gates of Hell figure ("4 change it").

### 6.8 Owner rule on layered mantlets (2026-11-29, later; it changes 6.7 where a plate sits behind the mantlet)

Background: an engine read showed that every volume a shell meets is tested, nearest first, each costing energy,
HEAT included (eBullet.cpp:696-720, :800-806, :893). A mantlet and the plate behind it already count one after
the other.

Owner: "Okay if heat is not an issue  and there is a plate behind the mantlet then use layered plates and move the
mantlet to gun group , remove it from the spalling."

Coordinator's reading:
- Mantlet WITH a plate behind it (turret front, casemate front, gun housing): layered plates. The mantlet takes
  its own Gates of Hell base figure (cast factor if cast), not the full figure of 6.7 and not a sum. It counts as
  gun, not turret, in the damage scripts and is left out of the spalling. Data comment:
  `layered: mantlet N in front of <volume> M (owner 2026-11-29: "use layered plates")`.
  So: Jagdpanther 250 -> 120, Tiger II 161.3 -> 88.7 (110 x 0.8063), IS-2 stays 100, ISU-122 80.6.
- Mantlet with NO plate behind it: 6.7 stays (full figure on the whole mantlet); it stays turret and stays in
  the spalling.
- This replaces, for the first group only, the earlier rule that the mantlet always counts as the turret
  (BALANCE.md topic 0zq).
The table of models (plate behind yes / no, figure, group) comes from the mantlet job: open items N-21.
