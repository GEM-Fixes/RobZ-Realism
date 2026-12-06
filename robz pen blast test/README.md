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
| 1 | 2 | 7276 | 7 |
| 2 | 11 | 2734 | 16 |
| 3 | 2 | 37696 | 16 |
| 4 | 10 | 18636 | 24 |

| mission | batch | kind | game s | entities | cases |
|---------|-------|------|--------|----------|-------|
| b1_01 | 1 | lane | 7226 | 77 | E02-001 E25-001 E32-005 E38-003 E38-005 E38-006 |
| b1_02 | 1 | blast | 50 | 13 | S29-009 |
| b2_01 | 2 | lane | 2234 | 89 | S01-019 S01-026 S01-029 S01-035 S01-047 |
| b2_02 | 2 | blast | 50 | 180 | S17-003 |
| b2_03 | 2 | blast | 50 | 180 | S17-004 |
| b2_04 | 2 | blast | 50 | 204 | S17-005 S18-004 |
| b2_05 | 2 | blast | 50 | 180 | S17-006 |
| b2_06 | 2 | blast | 50 | 180 | S17-007 |
| b2_07 | 2 | blast | 50 | 180 | S17-008 |
| b2_08 | 2 | blast | 50 | 180 | S17-009 |
| b2_09 | 2 | blast | 50 | 180 | S17-010 |
| b2_10 | 2 | blast | 50 | 180 | S17-011 |
| b2_11 | 2 | blast | 50 | 180 | S17-013 |
| b3_01 | 3 | lane | 32576 | 56 | S03-001 S03-003 S03-004 S03-005 S03-006 S03-007 S09-006 S09-031 |
| b3_02 | 3 | lane | 5120 | 54 | S09-036 S09-050 S09-053 S09-060 S09-061 S31-003 S31-006 S31-009 |
| b4_01 | 4 | lane | 9848 | 118 | S07-001 S07-002 S07-003 S07-004 S11-001 S11-003 |
| b4_02 | 4 | lane | 8360 | 92 | S11-004 S30-001 S30-002 S32-001 S32-002 |
| b4_03 | 4 | lane | 78 | 10 | S32-003 |
| b4_04 | 4 | blast | 50 | 180 | S19-001 |
| b4_05 | 4 | blast | 50 | 181 | S19-002 S12-002 |
| b4_06 | 4 | blast | 50 | 3 | S12-003 S12-004 S12-005 |
| b4_07 | 4 | blast | 50 | 10 | S24-002 |
| b4_08 | 4 | blast | 50 | 144 | S25-002 S25-003 |
| b4_09 | 4 | blast | 50 | 144 | S25-004 S25-005 |
| b4_10 | 4 | blast | 50 | 10 | S27-003 |

## Open [T] points the pilot settles

- the def's pre-loaded "filling" round is fired before the case round on the first shot of a lane (check the ammo key of the first HIT line)
- `{xform zl H}` sign: a side-face case shows the right face only if zl turns as the plan assumes (control: pz5g side case, HIT side=)
- the AI aims where it aims: aim volumes (turret, track, engine, fuel, rack zone) are not forced by a mission order; graders count the volume hit
- spawner posts placed as mission entities with no Player fire 5 s after load (as on the test range map)
- crawl stance through actor_state {movement {type crawl}}; men on side 15, all sides neutral in blast missions
- part marks use broken_components / destroyed_components masks "gun*", "track*", "wheel*", "engine*"

## Build notes

- E38-003: item "ammo bullet75 ger fg" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- E38-006: item "ammo bullet37 ger fg" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- S07-003: item "ammo bullet76 rus fg art" is not in the box of t34_2 (ammo bullet76 rus br350b, ammo bullet76 rus br350sp, ammo bullet76 rus fg, ammo bullet76 rus apcr, ammo bullet76 rus heat, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
