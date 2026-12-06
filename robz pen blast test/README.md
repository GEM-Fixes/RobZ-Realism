# RobZ Pen Blast Test (sub-mod, generated)

Made by `node tools/pbtest/pbtest.js build`. Do not edit by hand: change the plan or the tool and build again.
Plan: E:\RobZ Realism\notes\robz-blast-pen-test-plan.md. Case list: cases/cases.md (cases.json for the tool).

## Contents

| file | what |
|------|------|
| mod.info | requires "robz realism mod 1.31.0" and "robz shrapnel canister" |
| resource/map/multi/robz_pbt/ | flat 700 x 700 m map (tools/testmap), combat.mi = b1_01 |
| cases/cases.json, cases.md | the cases with expected values, source tool and tolerance |
| cases/missions/*.mi | one mission per batch part (copied over combat.mi to run) |
| cases/missions.json | mission -> batch, kind, run seconds, cases |
| cases/ids.json | per mission: log entity number -> case, role, n (dbg_blast / dbg_health lines) |

## Map tool

tools/testmap (the map edrun runs on): flat terrain of material "ground" written from code, nothing copied from the game.
700 m is enough: pen tables end at 255 m (lanes from x = -300 m), the blast grid is 4 x 4 posts 150 m apart.

## Preflight for the pilot (batch 1)

Nothing here launches by itself. Launch is the owner's step (ARSENAL_ALLOW_LAUNCH=1, plan 3.5).

1. Stage a COPY of this folder as `<game>\mods\robz_pbt` for instance 2 only (tools/edrun stages the same way), or the mirror of plan section 5.
2. Mod list of instance 2, in this order: `robz realism mod 1.31.0` (the packed role paks as the owner's game has them), `robz shrapnel canister`, `robz_pbt`.
3. The mission to run goes over combat.mi: copy `cases/missions/<mission>.mi` to `combat.mi` in the staged copy (combat.mi is batch 1 part 1 already).
4. Launch (editor build, no editor UI, instance 2):

   `as64_ed.exe -game multi/robz_pbt:combat -instance 2 -control -nosound`

5. Console / pipe right after load: `pipe_events all`, `dbg_blast 1`, `dbg_health 1`, and `dbg_hitReport 1` (only with the hit report exe).
6. Logs land in `Documents\My Games\Men of War - Assault Squad 2 - instance 2\log\`: game.log (RZT marks, BLAST / HEALTH, ROBZ-ALERT) and hitreport.log.
   Copy both to `E:\arsenal-tmp\pbtest\<run id>\<mission>\` after each mission.
7. Grade: `node tools/pbtest/pbtest.js compare --run E:\arsenal-tmp\pbtest\<run id>` (reads every game.log / hitreport.log under it).

Pen missions run at normal speed; blast missions switch to very_fast (about 3.2x) at start. Every mission writes
`RZT mission <name> start` and `... end`; the run can stop after the end mark (no game_over action is written).

## Batches and run time (game seconds after load; add about 20 s load per mission)

| batch | missions | game s (sum) | cases |
|-------|----------|--------------|-------|
| 1 | 10 | 86572 | 55 |
| 2 | 12 | 600 | 12 |

| mission | batch | kind | game s | entities | cases |
|---------|-------|------|--------|----------|-------|
| b1_01 | 1 | lane | 16556 | 138 | S10-001 S10-002 S10-003 S13-001 |
| b1_02 | 1 | lane | 22156 | 120 | S13-002 S29-001 S29-002 S29-003 |
| b1_03 | 1 | lane | 18106 | 148 | S29-004 E01-001 E01-002 E11-001 |
| b1_04 | 1 | lane | 5126 | 144 | E13-001 E18-001 E19-001 E21-001 |
| b1_05 | 1 | lane | 12588 | 66 | E21-002 E24-001 E24-002 E25-001 E25-002 E28-001 E28-002 E32-001 |
| b1_06 | 1 | lane | 6872 | 56 | E32-002 E32-003 E32-004 E32-005 E32-006 E32-007 E38-001 E38-002 |
| b1_07 | 1 | lane | 2132 | 67 | E38-003 E38-004 E38-005 E38-006 E39-001 E39-002 E39-003 E40-001 |
| b1_08 | 1 | lane | 2936 | 66 | E40-002 E42-001 E42-002 E42-003 E41-001 |
| b1_09 | 1 | blast | 50 | 113 | S17-001 S29-005 S29-006 S29-007 S29-008 S29-009 |
| b1_10 | 1 | blast | 50 | 52 | S29-010 S29-011 S29-012 S29-013 |
| b2_01 | 2 | blast | 50 | 240 | S17-002 |
| b2_02 | 2 | blast | 50 | 240 | S17-003 |
| b2_03 | 2 | blast | 50 | 240 | S17-004 |
| b2_04 | 2 | blast | 50 | 240 | S17-005 |
| b2_05 | 2 | blast | 50 | 240 | S17-006 |
| b2_06 | 2 | blast | 50 | 240 | S17-007 |
| b2_07 | 2 | blast | 50 | 240 | S17-008 |
| b2_08 | 2 | blast | 50 | 240 | S17-009 |
| b2_09 | 2 | blast | 50 | 240 | S17-010 |
| b2_10 | 2 | blast | 50 | 240 | S17-011 |
| b2_11 | 2 | blast | 50 | 240 | S17-012 |
| b2_12 | 2 | blast | 50 | 240 | S17-013 |

## Open [T] points the pilot settles

- the def's pre-loaded "filling" round is fired before the case round on the first shot of a lane (check the ammo key of the first HIT line)
- `{xform zl H}` sign: a side-face case shows the right face only if zl turns as the plan assumes (control: pz5g side case, HIT side=)
- the AI aims where it aims: aim volumes (turret, track, engine, fuel, rack zone) are not forced by a mission order; graders count the volume hit
- spawner posts placed as mission entities with no Player fire 5 s after load (as on the test range map)
- crawl stance through actor_state {movement {type crawl}}; men on side 15, all sides neutral in blast missions
- part marks use broken_components / destroyed_components masks "gun*", "track*", "wheel*", "engine*"

## Build notes

- E38-003: item "ammo bullet152 rusl fg" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- E38-004: item "ammo bullet152 rusl fg" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- E38-006: item "ammo bullet152 rusl fg" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- E40-002: item "ammo bullet203" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- E41-001: item "ammo bullet105 ger fg" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
