# mantletplate

A thin turret plate behind every mantlet that has no turret (or casemate) volume behind it. The mantlet then
counts as gun only; the turret rows run only when the shell goes on into the turret volume or the plate.

Owner 2026-12-06: "Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box.
Just piercing the mantlet should only damage the gun. It has to go inside what would be the actual turret to damage
the turret. Some models already have a turret piece behind it"

Owner 2026-12-06 (plate armour): "No the plate should be 0.1mm as you should have already added correct thickneses
in that location before"

## Run

    node mantletplate.js                      dry run: survey table, plate plans, files it would change
    node mantletplate.js --write              write the changes into the loose tree
    node mantletplate.js --only is2,kv1       only these defs (file name without .def)
    node mantletplate.js --json out.json      also write rows, plans and changes as JSON
    node mantletplate.js --root <mod tree>    other loose tree (default E:/RobZ Realism/robz realism mod 1.31.0)

The full run loads one model at a time over one shared game view and takes about a minute. Give node room:
`node --max-old-space-size=8192 mantletplate.js`. A second run after `--write` changes 0 files.

## What it does

| Step    | What                                                                                              |
|---------|---------------------------------------------------------------------------------------------------|
| survey  | every vehicle def with a mantlet volume (tag mantlet / mantlet_gun or "mant" in the name); 7 x 7  |
|         | rays from the front over the mantlet outline; first volume behind it: turret, casemate, other     |
| verdict | has turret / has casemate = turret or body behind on 90 % of the rays or more; has plate; needs;  |
|         | skip (with the reason)                                                                            |
| model   | needs: Box volume `plate_<mantlet>` on the turret bone (else the bone of a turret volume, else    |
|         | the mantlet bone), axes of the bone, over the part of the mantlet with nothing behind it, front   |
|         | face 0.1 unit (5 mm) behind the mantlet, 0.6 unit (3 cm) deep. Skipped when the bone is not       |
|         | aligned with forward (11 deg), leak over 15 %, or the plate is outside the model mesh box         |
| def     | `{volume "plate_<m>" {tags "turret" "mantlet_plate"} [{component "turret"}] {thickness 0.1}}`     |
|         | after the def line that last sets the mantlet tags (or the macro call site)                       |
| macros  | properties/tank_unarmed.ext armor_mantlet / armor_spa_mantlet: `{tags "mantlet turret"}` ->       |
|         | `{tags "mantlet" "mantlet_gun"}` (decision 3.1 superseded)                                        |
| scripts | set/interaction_entity/tank.inc: plate gets no shatter roll (`else volume "mantlet_plate"`);      |
|         | alert robz_mantlet_plate_no_turret when a plate_mantlet volume has no turret tag                  |

Every game file change carries a dated comment quoting the owner. Files are read and written latin1, each line
keeps its own line ending.

## Files

| File                | What                                                                             |
|---------------------|----------------------------------------------------------------------------------|
| mantletplate.js     | the tool                                                                         |
| armordata_engine.js | volume tags by the engine rule (eTags.cpp) with the log of the lines that set them |

## Known gaps

- First round (2026-12-06) is kept narrow for a public deploy: wreck entities (x folders) are skipped, and a plate
  is written only on the bone "turret" and only inside the turret volumes. Casemates, open mounts, hull guns, odd
  outlines (leak) and models that are not in the loose tree are listed, not changed (open items N-535).
- A mantlet with no def tag line gets its block after its own {volume "<m>" ...} block in the def, plus the tag
  mantlet_gun.

- Rays go along the forward axis with the gun at rest. A plate covers the frontal outline only.
- Needs the ARSENAL tools at C:/dev/as64/src/tools/lib (model loader, ray tracer).
- Everything it writes is [T]: not run in game yet (see notes/robz-blast-pen-test-plan.md).
