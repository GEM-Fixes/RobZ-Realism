# RobZ Realism 1.31.0: gun elevation against the real guns

What this is : the gun elevation limits of six RobZ units checked against the real gun on the same mount,
               and the change that set them to the real limits (undo tag elevhist-20261128).
Date         : 2026-11-28
Owner words  : "Yes, all four" (M7, Grille, 76 mm M1943, Skoda 75 mm); the second Grille entity was found in
               the same check and set the same way; owner, asked whether it stays: "Keep it".
Status       : in the loose tree, computed with tools/gunaxis, NOT run in the game.
Sign         : + = gun up, - = gun down, degrees from the horizontal, vehicle on flat ground.
Elevation    : always the whole aim chain (barrel plus aim bone). On the M7 the aim bone turns too.
Paths        : relative to robz realism mod 1.31.0/resource/entity/-vehicle/
Changed only : {limits} lines in def bone blocks. No range, speed, gravity, damage, spread, price or traverse.

## 1. The check (before the change)

| Unit (entity)              | Mod lower / upper (file:line)                                   | Historical lower / upper      | Sources                         | Verdict                                       |
|----------------------------|-----------------------------------------------------------------|-------------------------------|---------------------------------|-----------------------------------------------|
| M7 Priest (`m7`, `m7_eng`) | barrel -5 / +50 (m7.def:232); shot -20 / +65 with foresight1 +-15 (m7.def:228) | -5 / +35         | afvdatabase, Wikipedia, army.mil | mod too high by 15 deg (barrel), by 30 deg (shot) |
| Hummel (`hummel`)          | -3 / +42 (hummel.mdl:407)                                       | -3 / +42                      | onwar, worldwarphotos           | matches                                       |
| Grille (`sdkfz138_1`), Ausf. M/K | -3 / +42 (sdkfz138_1.mdl:197)                             | Ausf. M/K 0 / +73 (Ausf. H -3 / +72) | Quartermaster Section, onwar, Wikipedia sIG 33 | mod too low by 31 deg (upper); 3 deg too much depression |
| 76 mm M1943 (`m43`)        | -8 / +28 (m43.def:83, written `-28 8`, sign flipped)             | -8 / +25                      | Wikipedia, Quartermaster Section | mod too high by 3 deg                        |
| Skoda 75 mm M.15 (`skoda_75mm_gebirgskanone`) | -15 / +25 (skoda_75mm_gebirgskanone.mdl:94, `-20 20` + 5 deg barrel set in the model) | -10 / +50 | Wikipedia, bulgarianartillery.it, Quartermaster Section | mod too low by 25 deg (upper); 5 deg too much depression |

Note on the table you started from: its 42.75 for the M7 is not the M7's limit. gunaxis reports
`limLo/limHi` as the reach of ONE joint (here `foresight1`, +-15) around the pose the solver found at
maximum range (gun_rot near 27.75 deg). The real top of the M7 chain is gun_rot +50 plus foresight1 +15.
For the other four units the elevation joint is `gun_rot` itself, so their table values are the real limits.

### 1.1 M7 Priest, 105 mm M2A1 on Mount M4 (`m7`, `m7_eng`)

Mod
- m7.mdl:99-101   `bone revolute "gun_rot"` `{limits -10 35}` (the model's own value, overridden)
- m7.def:231-232  `{bone "gun_rot" {limits -5 50}}`      (same in m7_eng.def:230-231)
- m7.def:227-228  `{bone "foresight1" {limits -15 15}}`  (same in m7_eng.def:226-227)
- m7.mdl:114      `foresight1` is a `bone revolute` child of `gun`, same axis as gun_rot (gunaxis: both
                  axis [0,1,0], + = up). It is the aim bone (shot axis), so its turn adds to gun_rot's.
- Result: barrel -5 to +50; shot direction -20 to +65.
- Variant: the model and name are the plain "M7 Priest" (the vanilla unit). M7 and M7B1 differ only in
  the chassis (M4 vs M4A3); both used the same Mount M4/M4A1 and the same elevation, so the variant
  does not change the answer. The +65 deg figure belongs only to the post-war M7B2.

Historical: -5 to +35 deg (WW2 M7 and M7B1)
- afvdatabase.com, https://afvdatabase.com/usa/m7priest.html : M7 and M7B1 both "M4 or M4A1 in hull right
  front", howitzer elevation "+35 deg to -5 deg"; M7B2 raised to "+65 deg".
- Wikipedia, https://en.wikipedia.org/wiki/M7_Priest : "the howitzer elevation had to be restricted to 35 deg";
  "127 M7B1 were modified to permit an elevation of 65 deg" (M7B2).
- U.S. Army, https://www.army.mil/article/66398/Great_guns__M7__Priest__backs_WWII_armor : maximum
  elevation "only reached 35 degrees".
- Sources agree. Trusted: afvdatabase (gives both ends, per variant), backed by the other two.

Verdict: mod too high by 15 deg on the barrel and by 30 deg on the shot; depression of the shot too deep by 15 deg.

### 1.2 Hummel, 15 cm sFH 18/1 (`hummel`)

Mod
- hummel.mdl:405-407 `bone revolute "gun_rot"` `{limits -3 42}`; hummel.def:174-176 sets only `{speed}`.
- gunaxis: elevation joint = gun_rot, + = up: -3 to +42. `gun_rot1` (+-15) is the traverse.

Historical: -3 to +42 deg
- onwar.com, https://onwar.com/wwii/tanks/germany/ge009hummel.html : elevation "-3 deg to +42 deg",
  traverse "Manual (15 deg L - 15 deg R)".
- worldwarphotos.info, https://www.worldwarphotos.info/gallery/germany/artillery/hummel/ : same -3 to +42
  (seen in the search summary only, page not opened).
- Disagreeing: warhistory.org gives -5 to +42; TM-E 30-451 (lonesentry) gives 0 to +39, which looks like
  the towed gun, not the Hummel mount. The -3 / +42 pair is the most repeated and fits the mount.

Verdict: matches.

### 1.3 Sd.Kfz. 138/1 Grille, 15 cm sIG 33 (`sdkfz138_1`)

Mod
- sdkfz138_1.mdl:195-197 `bone revolute "gun_rot"` `{limits -3 42}`; sdkfz138_1.def:193-195 sets only `{speed}`.
- gunaxis: elevation joint = gun_rot, + = up: -3 to +42. `gun_rot1` (+-15) is the traverse.
- Variant: Ausf. M (also called Ausf. K). Shown by the model: headlights at the front (x +48), the crew
  bones (gunner, charger, commander, x -22 to -35) and the gun pivot (x -13.5) in the rear half: fighting
  compartment at the rear = the Ausf. M/K layout (Ausf. H has the gun at the front of the compartment,
  engine at the rear). The unit sits in the ger2 1944-45 roster, which also fits the late Ausf. M/K.
  Name in the game: "SdKfz 138/1 Grille" (localization\vanilla\entity.inc:38).
  (The mod also has a separate entity `grille` in tank_light\grille; not checked here.)

Historical
- Ausf. H: -3 to +72 deg
  - onwar.com, https://mail.onwar.com/wwii/tanks/germany/ge007grilleh.html (sheet for "auf PzKpfw 38(t)
    Ausf. H"): elevation "-3 deg to +72 deg", traverse "Manual (5 deg L - 5 deg R)".
  - Quartermaster Section, https://www.quartermastersection.com/german/afvs/475/GrilleAusfH :
    elevation "-3 deg to +72 deg", gun traverse "10 deg".
- Ausf. M/K: 0 to +73 deg
  - Quartermaster Section, https://www.quartermastersection.com/german/afvs/476/GrilleAusfM :
    elevation "-0 deg to +73 deg", gun traverse "10 deg".
  - Wikipedia sIG 33 (the gun itself), https://en.wikipedia.org/wiki/15_cm_sIG_33 : "0 deg to +73 deg or -4 deg to +75 deg".
- Only one vehicle-level source found for the Ausf. M/K; the gun-level figure supports 0 / +73. Wikipedia's
  Grille article and tanks-encyclopedia give no elevation figures (tanks-encyclopedia refused the fetch, its
  mirror tank-afv.com had none). Treat +73 as likely, not certain; the H and M figures differ by only 1 deg up
  and 3 deg down, so the verdict is the same for either Ausf.

Verdict: mod too low by 31 deg at the top (42 vs 73); 3 deg more depression than the Ausf. M/K had.

### 1.4 Soviet 76 mm regimental gun M1943 (OB-25) (`m43`)

Mod
- m43.mdl:58-63 `bone revolute "gun_rot"` `{limits -10 10}` (overridden)
- m43.def:82-83 `{bone "gun_rot" {limits -28 8}}`
- Sign is flipped on this model (gunaxis: axis [0,-1,0]): `-28 8` = 28 up, 8 down, i.e. -8 to +28.
- Variant: name "M-43" (localization\desc\mod\entity\rus\v2.inc:14), model gun_m43.ply on the M-42
  carriage = the OB-25.

Historical: -8 to +25 deg
- Wikipedia, https://en.wikipedia.org/wiki/76_mm_regimental_gun_M1943 : elevation "-8 deg to 25 deg", traverse "60 deg".
- Quartermaster Section, https://www.quartermastersection.com/russian/artillery/868/76mmM43 :
  elevation "-8 deg to +25 deg", traverse "60 deg".
- Sources agree. (Do not mix with the M1927 regimental gun, -6 to +25.)

Verdict: mod too high by 3 deg.

### 1.5 Skoda 75 mm mountain gun M.15 (7.5 cm Gebirgskanone M.15, Italian 75/13) (`skoda_75mm_gebirgskanone`)

Mod
- skoda_75mm_gebirgskanone.mdl:92-94 `bone revolute "gun_rot"` `{limits -20 20}`
- skoda_75mm_gebirgskanone.mdl:104-107 the `gun` bone is set 5 deg up in the model (0.0871559 = sin 5 deg);
  gunaxis reports aimPitch 5, so the shot range is -15 to +25.
- skoda_75mm_gebirgskanone.def:90-92 `{bone "gun_rot" {speed 0.0005}}` (no limits override).
- Variant: name "75mm Gebirgskanone", card in the Italian (axis_minor, axm_ita crew) roster = the
  Skoda M.15, in Italian service Obice da 75/13.

Historical: -10 to +50 deg
- Wikipedia, https://en.wikipedia.org/wiki/%C5%A0koda_75_mm_Model_15 : elevation "-10 deg to +50 deg", traverse "7 deg".
- bulgarianartillery.it, https://bulgarianartillery.it/Bulgarian%20Artillery%201/Skoda%2075mm%201915_Gb.htm :
  elevation "+50 deg / -10 deg", traverse 7 deg.
- Quartermaster Section, https://www.quartermastersection.com/italian/artillery/784/7513Mod15 and the
  Bulgarian/Hungarian pages: -10 deg to +50 deg (search summary, not opened one by one).
- Sources agree.

Verdict: mod too low by 25 deg at the top (25 vs 50); 5 deg more depression than the real gun.

## 2. What was applied

| unit (file:line)                                                 | old                         | new                | shot before -> after |
|------------------------------------------------------------------|-----------------------------|--------------------|----------------------|
| M7 Priest  tank_medium/m7/m7.def:232, m7_eng.def:231 (gun_rot)    | {limits -5 50}              | {limits -5 35}     | -20/+65 -> -5/+35    |
| M7 Priest  tank_medium/m7/m7.def:228, m7_eng.def:227 (foresight1) | {limits -15 15}             | {limits 0 0}       | (part of the above)  |
| SdKfz 138/1 Grille  tank_medium/sdkfz138_1/sdkfz138_1.def:194     | none (mdl -3 42)            | {limits 0 73}      | -3/+42 -> 0/+73      |
| Grille Ausf. M  tank_light/grille/grille.def:93                   | none (mdl -60 5, flipped)   | {limits -73 0}     | -5/+60 -> 0/+73      |
| 76 mm M1943  cannon/m37/m43.def:83                                | {limits -28 8} (flipped)    | {limits -25 8}     | -8/+28 -> -8/+25     |
| Skoda 75 mm M.15  cannon/skoda_75mm_gebirgskanone/...def:91       | none (mdl -20 20)           | {limits -45 15}    | -15/+25 -> -10/+50   |

Every changed line ends with `; elevhist-20261128: ... (was ...)`. Undo copies:
robz realism mod 1.31.0.arsenal-undo/elevhist-20261128/<mod path>.

Skoda: the joint turns the other way on this model (+ on the joint = gun down, with the barrel built 5 deg up:
shot pitch = 5 - joint). -20 20 gave -15/+25. The first line written, `{limits -15 45}`, gave -40/+20 (gunaxis)
and was corrected the same day to `{limits -45 15}` at skoda_75mm_gebirgskanone.def:91; gunaxis then reads
-10/+50 on both places, no flag.

### 2.1 The M7 aim bone (foresight1)

- Engine: the aim bone is the place's {foresight}, else the weapon's (game/entity/eWeaponAimer.cpp:120-123, :544-553).
  eBone::SolveIK starts at that bone itself when it is a joint (gem/anim/eBoneIK.cpp:142-160, GetIKBase :391-405),
  and the shot leaves along that bone's X axis (GetIKError, eBoneIK.cpp:132-139).
- m7.mdl:114 makes foresight1 a `bone revolute` on the same axis as gun_rot; the mdl gives it no limits
  (= unlimited), the def gave it +-15. So the shot could go 15 deg past the barrel either way: -20/+65.
- Both fire places, `gun` (howitzer) and `gun1_2` (direct), aim with foresight1. The sensor visor "main" also
  names it (m7.def:155); a fixed bone serves it the same.
- The other SPGs of the mod (Hummel, Wespe, SdKfz 138/1, M12, SU-76, M7518) have a plain, fixed foresight1;
  the Grille Ausf. M has a sliding (prizmatic) one that does not turn.
- Chosen: `{limits 0 0}` (not deleting the line, which would leave the bone unlimited). The shot follows the
  barrel; gun_rot alone covers -5/+35, and both places still aim and fire (gunaxis: every target up to the file
  range fires except the 380 m howitzer shot, which needs 43.7 deg).

### 2.2 The second Grille entity (tank_light/grille)

Name in the game "Grille Ausf. M" (localization/desc/mod/entity/ger/v22.inc:11). The model fits the Ausf. M:
engine bone mid-front, crew at the rear. Same gun (150mm_sig33a). The mdl gave -60 5, sign flipped = -5/+60.
Set to 0/+73 like the SdKfz 138/1.

## 3. Reach at the file range (gunaxis, before and after)

Elevation = whole aim chain, deg. "needs" = launch angle at the file range (gunaxis needElev). Reachable after =
range45 x sin(2 x top elevation), flat ground, launch height ignored. Hull tilt needed = needs - top elevation.
Ranges were not changed on purpose (owner rule: limits historical, range = 45 deg range incl. hull tilt).

| unit                     | place  | weapon                     | before  | after   | file range | needs     | reaches before | reaches after | reachable after | hull tilt needed |
|--------------------------|--------|----------------------------|---------|---------|------------|-----------|----------------|---------------|-----------------|------------------|
| m43                      | gun    | 76mm_m43                   | -8/+28  | -8/+25  | 180 m      | 2.95 deg  | yes            | yes           | 180 m           | 0 deg            |
| m43                      | gun1_2 | 76mm_m43_2                 | -8/+28  | -8/+25  | 265 m      | 43.71 deg | no             | no            | 203 m           | 18.7 deg         |
| skoda_75mm_gebirgskanone | gun    | skoda_75mm_gebirgskanone   | -15/+25 | -10/+50 | 180 m      | 1.4 deg   | yes            | yes           | 180 m           | 0 deg            |
| skoda_75mm_gebirgskanone | gun1_2 | skoda_75mm_gebirgskanone_2 | -15/+25 | -10/+50 | 250 m      | 43.71 deg | no             | yes           | 250 m           | 0 deg            |
| grille                   | gun    | 150mm_sig33a               | -5/+60  | 0/+73   | 280 m      | 43.71 deg | yes            | yes           | 280 m           | 0 deg            |
| grille                   | gun1_2 | 150mm_sig33a_2             | -5/+60  | 0/+73   | 190 m      | 3.72 deg  | yes            | yes           | 190 m           | 0 deg            |
| m7                       | gun    | 105mm_m2a1                 | -20/+65 | -5/+35  | 380 m      | 43.71 deg | yes            | no            | 357 m           | 8.7 deg          |
| m7                       | gun1_2 | 105mm_m2a1_2               | -20/+65 | -5/+35  | 190 m      | 0.96 deg  | yes            | yes           | 190 m           | 0 deg            |
| m7_eng                   | gun    | 105mm_m2a1                 | -20/+65 | -5/+35  | 380 m      | 43.71 deg | yes            | no            | 357 m           | 8.7 deg          |
| m7_eng                   | gun1_2 | 105mm_m2a1_2               | -20/+65 | -5/+35  | 190 m      | 0.96 deg  | yes            | yes           | 190 m           | 0 deg            |
| sdkfz138_1               | gun    | 150mm_sig33a               | -3/+42  | 0/+73   | 280 m      | 43.71 deg | no             | yes           | 280 m           | 0 deg            |
| sdkfz138_1               | gun1_2 | 150mm_sig33a_2             | -3/+42  | 0/+73   | 190 m      | 3.72 deg  | yes            | yes           | 190 m           | 0 deg            |

Notes
- Both Grilles now have 0 deg depression: a target at 20 m that needs -0.8 to -3.2 deg is out of reach (real limit).
- The SdKfz 138/1 howitzer mode reached 42 deg before and now reaches its 280 m.
- The Skoda howitzer mode reached 25 deg before and now reaches its 250 m (rows from the re-run after the sign fix).
- gunaxis shows "GA_NEEDS_TILT 0.23" on the M7 gun1_2 after the change: an artefact (it measures the fixed aim
  bone's window, not gun_rot); gun_rot covers the 1 deg it needs.
- Raw: E:/arsenal-tmp/elevcheck/before.json, after.json, after.tsv (these three still show the Skoda with the
  first, wrong line); skoda-after.json is the re-run after the sign fix.

## 4. Checks (2026-11-28)

- Braces balanced and CRLF only in all six defs; no non-ASCII bytes added.
- gunaxis reads each new def line in place of the mdl's (joint source "def" with the new values on every place).
- sdllint and defcheck on the whole mod: no finding in the six files (the existing findings are in other files).

## 5. Not sure

- Skoda at +50: whether the barrel or cradle mesh clips the trail was not looked at.
- Grille Ausf. M/K +73: one vehicle source (Quartermaster Section) plus the gun's own 0/+73 (Wikipedia sIG 33).
- Whether the barrel mesh of either Grille clips the hull at +73 was not looked at; no animation is tied to gun_rot.
- Reach numbers assume flat ground; the game's tilt on slopes can add or take a few degrees.
