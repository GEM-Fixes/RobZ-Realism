# Armour sheet review: other-02

List:    other-02 (E:\arsenal-tmp\wave27\R\lists\other-02.txt)
Sheets:  27 of 27 looked at, none failed to open
Date:    2026-12-10
Scope:   review only, nothing changed. No thickness looked up; values judged from the sheets alone.
Bases:   _vet, _guard and _single copies were held against their base sheet where one was read (all matched);
         mk10, p-51mustang and pg1 were judged on the _single sheet alone.

## Summary

| Unit                     | Turret gap               | Findings | Worst finding                                     |
|--------------------------|--------------------------|----------|---------------------------------------------------|
| mg_tripods/zb53_stan     | no turret                | 0        | -                                                 |
| mortars/2_inch_mk_ii     | no turret                | 1        | tube stands straight up (question)                |
| mortars/4_2_inch_mk_ii   | no turret                | 0        | -                                                 |
| mortars/4_2_inch_mortar_m_2 | no turret             | 0        | -                                                 |
| mortars/5_cm_granatwerfer_36 | no turret            | 1        | barrel volume named "goon", not "gun"             |
| mortars/60mm_brandt_usa  | no turret                | 0        | -                                                 |
| mortars/81mm_brandt_usa  | no turret                | 0        | (see type97mortar: gun 5 against 5.5)             |
| mortars/bm_37            | no turret                | 0        | -                                                 |
| mortars/bm_37_guard      | no turret                | 0        | -                                                 |
| mortars/ml_3_inch_mk_ii  | no turret                | 0        | -                                                 |
| mortars/pm_38            | no turret                | 1        | towing carriage telega 7 mm                       |
| mortars/pm_38_vet        | no turret                | 1        | same as pm_38                                     |
| mortars/sgrw_34          | no turret                | 0        | -                                                 |
| mortars/sgrw_34_vet      | no turret                | 0        | -                                                 |
| mortars/sgrw_42          | no turret                | 1        | same as pm_38 (shares pm_38.mdl)                  |
| mortars/sgrw_42_vet      | no turret                | 1        | same as pm_38                                     |
| mortars/type94           | no turret                | 1        | 90 mm piece uses the 81 mm Brandt model           |
| mortars/type97mortar     | no turret                | 1        | gun 5.5 against 5 on the other Brandt copy        |
| single_only/120mm_l50_single | turret, no hull (none) | 1      | 120 mm barrels and whole turret 7 mm              |
| single_only/a6m_m21_86_single | no turret           | 1        | whole fuselage, cockpit and tail read 0           |
| single_only/bf109g_single | no turret               | 1        | engine seen from the right side only              |
| single_only/flak41_single | no turret ring (none)   | 0        | -                                                 |
| single_only/il-2_single  | no turret                | 1        | armoured engine 3 mm, thinner than body 5         |
| single_only/ju-52_single | no turret                | 1        | transport fuselage 5 mm, same as the fighters     |
| single_only/mk10_single  | raised, no ring          | 2        | gun 7 mm; "turret" plate floats over the pedestal |
| single_only/p-51mustang_single | no turret          | 2        | cabine 0.1 mm                                     |
| single_only/pg1_single   | no turret                | 1        | engine and fuel are thin slabs on the deck        |

Turret gap counts: ring 0, uncovered 0, raised 1 (mk10), none 26 (25 no turret, 120mm_l50 a turret with no hull).
Findings: 18 in all; 12 values that feel off, 6 shape or name.

## Findings

Severity: big / small / question. Source: "sheet" = judged from the sheet only, no lookup.

### mortars/2_inch_mk_ii

| Sheet       | Volume | Face  | Seen                 | Expected          | Source | Sure   | Severity | Note          |
|-------------|--------|-------|----------------------|-------------------|--------|--------|----------|---------------|
| 2_inch_mk_ii| gun    | sides | tube stands straight | leaning, like the | sheet  | unsure | question | in game: look |
|             |        |       | up                   | other mortars     |        |        |          | at the tube   |

### mortars/5_cm_granatwerfer_36

| Sheet       | Volume | Face | Seen                 | Expected          | Source | Sure   | Severity | Note           |
|-------------|--------|------|----------------------|-------------------|--------|--------|----------|----------------|
| 5_cm_granat.| goon   | all  | barrel named "goon", | name "gun" (guide | sheet  | likely | big      | scripts that   |
| werfer_36   |        |      | 5 mm                 | part 6 name typo) |        |        |          | test "gun" and |
|             |        |      |                      |                   |        |        |          | the gun* class |
|             |        |      |                      |                   |        |        |          | miss it; in    |
|             |        |      |                      |                   |        |        |          | game hit the   |
|             |        |      |                      |                   |        |        |          | tube, does the |
|             |        |      |                      |                   |        |        |          | gun break?     |

### mortars/pm_38, pm_38_vet, sgrw_42, sgrw_42_vet (one block, same model pm_38.mdl, same values)

| Sheet    | Volume | Face  | Seen                 | Expected            | Source | Sure   | Severity | Note           |
|----------|--------|-------|----------------------|---------------------|--------|--------|----------|----------------|
| all four | telega | all   | towing carriage 7 mm | soft part, a few mm | sheet  | likely | small    | known "plate   |
|          |        |       | (gun 7, base 5,      | like the wheels 0.5 |        |        |          | figure on a    |
|          |        |       | wheels 0.5)          |                     |        |        |          | soft part"     |
|          |        |       |                      |                     |        |        |          | pattern; in    |
|          |        |       |                      |                     |        |        |          | game: rifle    |
|          |        |       |                      |                     |        |        |          | fire on it     |

### mortars/type94 and type97mortar

| Sheet       | Volume | Face | Seen               | Expected            | Source | Sure   | Severity | Note           |
|-------------|--------|------|--------------------|---------------------|--------|--------|----------|----------------|
| type94      | all    | -    | uses type97mortar/ | own, larger model   | sheet  | unsure | question | same span 1.1 x|
|             |        |      | brandt.mdl (81 mm) | for a 90 mm piece   |        |        |          | 0.51 x 1.2 m;  |
|             |        |      |                    |                     |        |        |          | check the def  |
| type97mortar| gun    | all  | 5.5 mm             | 5 like 81mm_brandt_ | sheet  | unsure | question | same gun copy, |
|             |        |      |                    | usa                 |        |        |          | two figures    |

### single_only/120mm_l50_single (matches cannon/120mm_l50)

| Sheet     | Volume | Face | Seen                 | Expected            | Source | Sure   | Severity | Note           |
|-----------|--------|------|----------------------|---------------------|--------|--------|----------|----------------|
| 120mm_l50 | gun1,  | all  | 7 mm barrels; turret | barrels near other  | sheet  | likely | small    | pak40 barrel   |
| _single   | gun2,  |      | one box, 7 on every  | big guns; turret    |        |        |          | 33, ml20 52;   |
|           | turret |      | face                 | front above rear    |        |        |          | in game: does a|
|           |        |      |                      |                     |        |        |          | rifle stop the |
|           |        |      |                      |                     |        |        |          | guns?          |

### single_only/a6m_m21_86_single (matches airborne/a6m_m21_86)

| Sheet       | Volume      | Face | Seen             | Expected         | Source | Sure   | Severity | Note           |
|-------------|-------------|------|------------------|------------------|--------|--------|----------|----------------|
| a6m_m21_86  | fuselage,   | all  | 0 on every face  | skin figure like | sheet  | sure   | big      | whole fuselage |
| _single     | cockpit,    |      |                  | the wings (3) or |        |        |          | and tail take  |
|             | tail,       |      |                  | other bodies (5) |        |        |          | no hit; in     |
|             | tail_wingl, |      |                  |                  |        |        |          | game shoot the |
|             | tail_wingr, |      |                  |                  |        |        |          | fuselage       |
|             | hatch,      |      |                  |                  |        |        |          |                |
|             | gearl,      |      |                  |                  |        |        |          |                |
|             | gearr       |      |                  |                  |        |        |          |                |

### single_only/bf109g_single (matches airborne/bf109g)

| Sheet       | Volume      | Face | Seen             | Expected         | Source | Sure   | Severity | Note           |
|-------------|-------------|------|------------------|------------------|--------|--------|----------|----------------|
| bf109g      | engine      | left | 3 mm seen in     | seen from both   | sheet  | unsure | question | may sit on one |
| _single     |             |      | RIGHT SIDE only  | sides            |        |        |          | side; check    |
|             |             |      |                  |                  |        |        |          | the model      |
Known already (guide first-finds, not counted): body 5 equal to the Il-2 tub.

### single_only/il-2_single (matches airborne/il-2)

| Sheet       | Volume      | Face | Seen             | Expected         | Source | Sure   | Severity | Note           |
|-------------|-------------|------|------------------|------------------|--------|--------|----------|----------------|
| il-2        | engine      | all  | 3 mm, body 5     | armoured engine  | sheet  | unsure | question | engine sits in |
| _single     |             |      |                  | at least the     |        |        |          | the nose ahead |
|             |             |      |                  | body figure      |        |        |          | of the tub     |
Known already (not counted): propeller 10 against 0.5 on bf109g; cabin, body1, body_back1, propeller1-2 at 0.

### single_only/ju-52_single (matches airborne/ju-52)

| Sheet       | Volume      | Face | Seen             | Expected         | Source | Sure   | Severity | Note           |
|-------------|-------------|------|------------------|------------------|--------|--------|----------|----------------|
| ju-52       | body        | all  | 5 mm centre      | transport skin,  | sheet  | likely | small    | same figure as |
| _single     |             |      | fuselage         | at or below      |        |        |          | the fighters;  |
|             |             |      |                  | cabin 2          |        |        |          | rest 0.5 to 2  |
Known already (not counted): engine named in the def, not in the model; flap1, flap2, glass at 0.

### single_only/mk10_single

| Sheet       | Volume      | Face | Seen             | Expected         | Source | Sure   | Severity | Note           |
|-------------|-------------|------|------------------|------------------|--------|--------|----------|----------------|
| mk10        | gun         | all  | 7 mm; pedestal   | barrel near      | sheet  | likely | small    | same 7 as the  |
| _single     |             |      | body 10          | other guns, not  |        |        |          | 120mm_l50 guns |
|             |             |      |                  | below the        |        |        |          |                |
|             |             |      |                  | pedestal         |        |        |          |                |
| mk10        | turret      | -    | flat plate, thin | plate down to    | sheet  | likely | question | raised, no     |
| _single     |             |      | in length,       | the pedestal, or |        |        |          | ring; a low    |
|             |             |      | floats above the | a ring piece; is |        |        |          | shot passes    |
|             |             |      | body with a gap  | it a shield?     |        |        |          | between; check |
|             |             |      |                  |                  |        |        |          | model          |

### single_only/p-51mustang_single

| Sheet       | Volume      | Face | Seen             | Expected         | Source | Sure   | Severity | Note           |
|-------------|-------------|------|------------------|------------------|--------|--------|----------|----------------|
| p-51mustang | cabine      | all  | 0.1 mm           | skin 0.5 like    | sheet  | likely | small    | 0.1 looks like |
| _single     |             |      |                  | the rest         |        |        |          | a typing slip  |
| p-51mustang | body1,      | all  | 0 on every face  | skin 0.5, or     | sheet  | unsure | question | rocket00-05 at |
| _single     | detail01,   |      | (body 5, wings   | meant as         |        |        |          | 0 is likely    |
|             | detail02,   |      | 3)               | non-armour       |        |        |          | meant          |
|             | flap1-2,    |      |                  |                  |        |        |          |                |
|             | lamp1       |      |                  |                  |        |        |          |                |

### single_only/pg1_single

| Sheet      | Volume | Face | Seen                | Expected            | Source | Sure   | Severity | Note           |
|------------|--------|------|---------------------|---------------------|--------|--------|----------|----------------|
| pg1_single | engine,| top  | thin slabs lying on | boxes inside the    | sheet  | unsure | question | a shot from    |
|            | fuel   |      | the deck top, front | hull at the engine  |        |        |          | above meets    |
|            |        |      | half of the boat    | place               |        |        |          | them first;    |
|            |        |      |                     |                     |        |        |          | check model    |

### Units with nothing to report

- mg_tripods/zb53_stan: no findings (one box stan 5 mm, no gun volume, same as mg42_lafette)
- mortars/4_2_inch_mk_ii: no findings
- mortars/4_2_inch_mortar_m_2: no findings
- mortars/60mm_brandt_usa: no findings
- mortars/81mm_brandt_usa: no findings (gun figure noted under type97mortar)
- mortars/bm_37: no findings
- mortars/bm_37_guard: no findings
- mortars/ml_3_inch_mk_ii: no findings
- mortars/sgrw_34: no findings
- mortars/sgrw_34_vet: no findings
- single_only/flak41_single: no findings (cross base 10 fits the carriage pattern, shapes face forward)

## Patterns

- Every _vet, _guard and _single copy matches its base sheet; no copy drift in this list.
- Mortars mostly carry one figure (5 to 7 mm) on every part, base plate, tube and legs alike; within the guide's
  "5 mm or less, over 10 is a fault" rule, so not reported, but 7 mm tubes (pm_38 family) sit at the top.
- Aircraft have no common rule: fuselage 0 (a6m) against 5 (bf109g, il-2, p-51, ju-52); propeller 0.5 against 10;
  cockpit 0, 0.1 or 2. One aircraft skin rule would settle most of the plane rows.
- Coastal / single-player guns (120mm_l50, mk10) give big barrels 7 mm, well below the field guns.

## Not covered by the guide

- Pedestal guns whose "turret" is a thin shield plate floating over a pedestal (mk10): the gap rule is written for
  hulls with a roof; is a gap between the plate and the pedestal a fault?
- A turret with no hull at all (120mm_l50): no gap category fits; recorded as none.
- Mortars on one shared model for different calibres (type94 on the 81 mm Brandt): size checks are not in the guide.
