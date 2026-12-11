# Armour sheet findings: list other-01

List:     other-01 (E:\arsenal-tmp\wave27\R\lists\other-01.txt)
Sheets:   28 of 28 looked at, none failed to open
Date:     2026-12-10
Folders:  airborne (5), marine (2), mg_tripods (21)
Scope:    review only, nothing changed. No thickness looked up; values judged against the sheet and sister sheets.
Columns:  Sure = high / medium / low (sure / likely / unsure). Severity = big / small / question.
Known:    findings marked "first-finds" repeat review-guide/first-finds.md; they are kept so this list is complete.

## Summary

None of the 28 units has a turret. Tripod "turret" boxes are the gun cradle, not a turret on a hull.
Turret gap counts: ring 0 / uncovered 0 / raised 0 / no gap 0 / no turret 28.

| Unit                 | Turret gap | Findings | Worst finding                                                |
|----------------------|------------|----------|--------------------------------------------------------------|
| a6m_m21_86           | no turret  | 2        | whole fuselage, cockpit and tail read 0 mm on every face     |
| bf109g               | no turret  | 3        | whole fuselage 5 mm, same as the Il-2 armoured tub           |
| il-2                 | no turret  | 3        | propeller is one 10 mm bar; propeller1/2 read 0              |
| ju-52                | no turret  | 3        | engine named but not in the model; nacelles only 0.5         |
| p-51mustang          | no turret  | 3        | engine only as an interior part; body 5 on all fuselage      |
| lcvp                 | no turret  | 4        | side gap between body_l/r and body_rear; no floor; 20 mm stern|
| pg1                  | no turret  | 1        | engine and fuel boxes sit at the deck surface                |
| 303_bren_tripod      | no turret  | 0        | -                                                            |
| 303_vickers_mki      | no turret  | 0        | -                                                            |
| 303_vickers_mkiv     | no turret  | 1        | uses the MkI model and sheet unchanged                       |
| 30_browning_m1919a4  | no turret  | 0        | -                                                            |
| 50_browning_m2hb     | no turret  | 1        | same size and figures as the .30 M1919A4 tripod              |
| besa_stan            | no turret  | 1        | one flat slab only, no legs, no gun                          |
| browning_30cal       | no turret  | 0        | -                                                            |
| browning_m2hb        | no turret  | 1        | .50 M2HB on the .30 M1917A1 model                            |
| ds39_degtyaryov      | no turret  | 1        | 6 mm shield on a tripod mount                                |
| maxim_1910_30        | no turret  | 0        | -                                                            |
| mg34_lafette         | no turret  | 0        | -                                                            |
| mg34_lafette_ger2    | no turret  | 0        | -                                                            |
| mg34_lafette_ss      | no turret  | 0        | -                                                            |
| mg42_lafette         | no turret  | 0        | -                                                            |
| mg42_lafette_ger2    | no turret  | 0        | -                                                            |
| mg42_lafette_ss      | no turret  | 0        | -                                                            |
| mg42_lafette_vet     | no turret  | 0        | -                                                            |
| sg43_goryunov        | no turret  | 0        | -                                                            |
| type1_stan           | no turret  | 0        | -                                                            |
| type92_stan          | no turret  | 0        | -                                                            |
| type92_stan_mohpa    | no turret  | 0        | -                                                            |

Total 24 unit findings: holes 2, missing parts 4, values 12, shape 6. Plus 3 patterns at the end.

## airborne/a6m_m21_86

| Sheet  | Volume                     | Face | Seen      | Expected       | Source       | Sure   | Severity | Note    |
|-------|-----------------------------|------|-----------|----------------|--------------|--------|----------|---------|
| a6m_m21_86 | fuselage cockpit tail hatch | all  | 0 mm  | skin, as wings | sister plane | high  | big      | 1       |
| a6m_m21_86 | tail_wingl/r gearl/r   | all  | 0 mm      | 0.5 like flaps | sister plane | medium | small    | 1       |
| a6m_m21_86 | propeller              | all  | 10 mm     | 0.5 (bf109g)   | sister plane | medium | question | 2       |

1. The INDEX lists 8 volumes at 0 on every face. Only wings 3, engine 3 and propeller 10 carry a figure, so a
   shot at the fuselage or tail meets nothing (grey hatch over most of the plane in every view). Other planes give
   the fuselage 5 (bf109g, p-51) or the tail 0.5. Check in game: fire an MG at the A6M fuselage from the side and
   see if hits register or pass through.
2. The propeller is a large square disc at 10 mm, thicker than the 3 mm engine behind it. bf109g and p-51 use 0.5.
   A front shot is stopped by the propeller first. Check in game: AA fire from ahead against an A6M.

## airborne/bf109g

| Sheet  | Volume | Face        | Seen          | Expected      | Source      | Sure   | Severity | Note |
|--------|--------|-------------|---------------|---------------|-------------|--------|----------|------|
| bf109g | body   | all         | 5 mm          | thinner skin  | first-finds | medium | small    | 1    |
| bf109g | engine | RIGHT SIDE  | 3 mm, low     | centred nose  | sheet       | low    | small    | 2    |
| bf109g | wings  | TOP         | chord ~0.65 m | wider         | sheet shape | low    | question | 3    |

1. first-finds: the whole fuselage reads 5, the same as the Il-2 armoured tub. Kept for completeness.
2. The engine box shows only in the right side view, low at the nose, and hides in the left view. It may sit off
   centre toward the right. Check in game: shots from the left at the nose, does the engine get hit at all.
3. Wing volumes look narrow front to back for this plane in TOP. Shape only; check the model against the volume.

## airborne/il-2

| Sheet | Volume              | Face  | Seen            | Expected           | Source       | Sure   | Severity | Note |
|----|------------------------|-------|-----------------|--------------------|--------------|--------|----------|------|
| il-2  | propeller           | all   | 10 mm, one bar  | full disc, 0.5     | sister plane | medium | small    | 1    |
| il-2  | propeller1 propeller2  | all  | 0 mm          | same as propeller  | sheet        | medium | small    | 1    |
| il-2  | engine              | FRONT | 3 mm cone ahead | inside the tub     | sheet        | low    | question | 2    |
| il-2  | body, cabin         | all   | 5 mm, cabin 0   | tub above skin     | first-finds  | medium | small    | 3    |

1. The propeller volume is one bar hanging from the hub downward only, at 10 mm; the other two blade volumes read 0.
   A shot meets armour on one side of the hub only. Check in game: AA fire at the hub from ahead, above and below.
2. The engine is a small 3 mm cone ahead of the 5 mm body. The engine of this plane sat inside the armoured tub,
   so an engine figure below the body and outside it feels off. Question.
3. first-finds: armoured tub 5 equals the Bf 109 skin 5; cabin reads 0. Kept for completeness.
   The fuselage also looks narrow in TOP (low sure).

## airborne/ju-52

| Sheet | Volume                 | Face | Seen      | Expected       | Source       | Sure   | Severity | Note |
|-------|------------------------|------|-----------|----------------|--------------|--------|----------|------|
| ju-52 | engine                 | -    | not drawn | in the model   | first-finds  | high   | small    | 1    |
| ju-52 | body vs engine1_1..3_2 | all  | 5 / 0.5   | engine >= skin | sheet        | low    | question | 2    |
| ju-52 | flap1 flap2            | all  | 0 mm      | 0.5 (bf109g)   | sister plane | medium | small    | 3    |

1. first-finds: engine named in the def, not in the model. Kept for completeness.
2. The transport fuselage reads 5, the nacelle volumes only 0.5. The engines are softer than the cabin skin, the
   reverse of every other plane here. Question.
3. Flaps read 0 on every face, while bf109g flaps read 0.5. A shot passes through. Small.

## airborne/p-51mustang

| Sheet       | Volume              | Face  | Seen        | Expected        | Source       | Sure   | Severity | Note |
|-------------|---------------------|-------|-------------|-----------------|--------------|--------|----------|------|
| p-51mustang | body                | all   | 5 mm        | thinner skin    | sister plane | medium | small    | 1    |
| p-51mustang | engine (interior i1)| -     | 3 mm inside | outer volume    | sister plane | medium | question | 2    |
| p-51mustang | rocket00-05 detail01/02 | all | 0 mm      | ?               | sheet        | low    | question | 3    |

1. Same as bf109g: the whole fuselage reads 5 mm. Pattern across the fighters (see patterns).
2. The engine exists only as an interior part i1 at 3 mm (airborne.ext:60); the other planes draw the engine as
   an outer volume. Check in game: does a nose hit on a P-51 damage the engine like on a Bf 109.
3. Rockets and the detail parts read 0. Fine if they are meant to be soft; listed so it is a choice, not a slip.

## marine/lcvp

| Sheet | Volume                 | Face        | Seen          | Expected     | Source      | Sure   | Severity | Note |
|-----|--------------------------|-------------|---------------|--------------|-------------|--------|----------|------|
| lcvp  | body_rear              | all         | 20 mm         | thin stern   | first-finds | high   | big      | 1    |
| lcvp  | (none) under the well  | BOTTOM      | no floor      | floor volume | first-finds | high   | small    | 1    |
| lcvp  | gap body_l/r - body_rear | LEFT, RIGHT | 0.3-0.4 m gap | closed side  | sheet     | medium | big      | 2    |
| lcvp  | body_rear front face   | FRONT       | 20 mm         | thin or none | sheet       | medium | small    | 3    |

1. first-finds: body_rear is one 20 mm block over the rear ~45 % of the boat, thicker than the armoured sides;
   no floor under the troop well. Kept for completeness.
2. New: in both side views there is a gap of about 0.3-0.4 m between the armoured side plates (body_l, body_r) and
   body_rear. Only "no hit" place and ballast boxes show there, so a side shot passes straight into the troop
   well. Check in game: MG fire at the side just ahead of the stern block, do the passengers take hits.
3. The front face of body_rear faces the troop well and reads 20 mm, so it acts as a thick bulkhead between the
   well and the engine. Feels off for a wooden boat.

## marine/pg1

| Sheet | Volume        | Face      | Seen               | Expected      | Source | Sure   | Severity | Note |
|-------|---------------|-----------|--------------------|---------------|--------|--------|----------|------|
| pg1   | engine, fuel  | TOP, REAR | 1 mm at deck level | inside 1.5 hull | sheet | medium | small    | 1    |

1. The engine and fuel boxes (1 mm) reach the deck surface; they show from TOP and as a strip in REAR, so a shot
   from above meets them before the 1.5 mm body. Check in game: an HE or MG hit on the deck, does it go straight
   to the engine.

## mg_tripods

| Sheet          | Volume      | Face | Seen               | Expected          | Source       | Sure | Severity | Note |
|----------------|-------------|------|--------------------|-------------------|--------------|------|----------|------|
| 303_vickers_mkiv | all       | -    | MkI model and figs | MkIV model?       | sheet header | low  | question | 1    |
| 50_browning_m2hb | all       | -    | 0.89x0.44x0.42 m   | larger than .30   | sister sheet | low  | question | 2    |
| browning_m2hb  | model       | -    | m1917a1 .30 model  | .50 model         | sheet header | low  | question | 3    |
| besa_stan    | stan        | all  | one 5 mm slab      | legs, cradle      | sheet        | medium | question | 4    |
| ds39_degtyaryov  | shield    | FRONT| 6 mm               | no shield?        | sheet        | low  | question | 5    |

1. 303_vickers_mkiv uses 303_vickers_mki.mdl; the sheet is the same as the MkI. Fine if meant; check the def.
2. 50_browning_m2hb has the same size and figures as 30_browning_m1919a4 on a different model file. A .50 tripod the
   size of the .30 one feels off. Shape question.
3. browning_m2hb uses 30_browning_m1917a1.mdl: name and model do not match. browning_30cal on the same model is fine.
4. besa_stan has one volume only: a flat slab "stan" 0.62 x 0.48 x 0.063 m at 5 mm, on the zb53 model. No legs,
   no gun. A shot at the gun or the legs meets nothing. Check in game whether the mount can be hit at all.
5. A 6 mm shield on the DS-39 tripod mount; check a photo whether the fielded mount carried a shield.

No findings:
- 303_bren_tripod: no findings (cover and cartridge_belt at 0 are soft parts)
- 303_vickers_mki: no findings (beyond pattern 1 and 3)
- 30_browning_m1919a4: no findings (beyond pattern 1)
- browning_30cal: no findings (beyond pattern 1)
- maxim_1910_30: no findings (wheels on the right sides, shield centred; stanina 7 as the mod norm)
- mg34_lafette, mg34_lafette_ger2, mg34_lafette_ss: no findings (beyond pattern 1)
- mg42_lafette, mg42_lafette_ger2, mg42_lafette_ss, mg42_lafette_vet: no findings (beyond pattern 1; all 7 lafette
  sheets identical, mg34_lafette.mdl, body 3, stan1-3 5)
- sg43_goryunov: no findings (shield 6, mgun1/2 6, wheels 3, looks right)
- type1_stan, type92_stan, type92_stan_mohpa: no findings (beyond pattern 1; all three on type92_stan.mdl, turret 7,
  body1-4 5, no shield as on the real gun)

## Patterns across units

1. Tripod guns have no gun or barrel volume. Only maxim_1910_30 (gun 6) and sg43_goryunov (mgun1/2 6) have one;
   on the other 19 mounts the "turret" or gun_rot box (7 mm) is the only gun part, and some have none (besa_stan,
   mg34/mg42 lafette). A shot at the barrel or water jacket meets nothing. Question: is that wanted?
2. Propeller figures differ by plane: a6m 10, il-2 10 (one bar, other blades 0), bf109g 0.5, p-51 0.5. A rule is
   needed (one figure, full disc or blades).
3. Tripod legs read thicker than the body they hold: supports, stan or body legs 5 against body 3 (vickers, browning,
   mg34/mg42 lafette); type92 has body1-4 all 5. Under the mod norm "legs and body about 5 or less" this is allowed,
   but leg tubes thicker than the receiver feels backward. Question.
4. Fighter fuselages read 5 mm all round (bf109g, p-51) while the a6m fuselage reads 0: three fighters, three
   rules. Plane skin needs one figure.
5. Engines on planes are drawn three ways: outer volume (bf109g, il-2, a6m), interior part only (p-51), named but
   missing (ju-52).

Not covered by the guide:
- The guide has no rule for propellers, plane flaps or tail surfaces at 0, or for a gun with no barrel volume on
  an MG mount.
- "no hit" place and ballast boxes on boats can sit where a plate should be (lcvp gap); the guide does not say how
  to read a gap that is filled only by no-hit volumes.
- View captions say "tank" on planes, boats and tripods (already in first-finds).
