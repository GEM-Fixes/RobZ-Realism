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
| 1 | 14 | 92070 | 52 |
| 2 | 21 | 32586 | 96 |
| 3 | 16 | 87500 | 119 |
| 4 | 32 | 23350 | 60 |

| mission | batch | kind | game s | entities | cases |
|---------|-------|------|--------|----------|-------|
| b1_01 | 1 | lane | 4988 | 210 | S01-001 S10-001 S10-002 S10-003 |
| b1_02 | 1 | lane | 16856 | 152 | S13-001 S13-002 S29-001 S29-002 |
| b1_03 | 1 | lane | 18156 | 245 | S29-003 S29-004 E01-001 E01-002 |
| b1_04 | 1 | lane | 21436 | 249 | E02-001 E07-001 E09-001 E13-001 |
| b1_05 | 1 | lane | 5936 | 229 | E18-001 E19-001 E20-001 E20-002 |
| b1_06 | 1 | lane | 14026 | 58 | E21-001 E21-002 E24-001 E24-002 E25-001 E25-002 E26-001 E28-001 |
| b1_07 | 1 | lane | 10006 | 51 | E28-002 E29-001 E29-002 E32-001 E32-002 E32-003 E32-004 E32-005 |
| b1_08 | 1 | lane | 366 | 18 | E32-006 E32-007 |
| b1_09 | 1 | blast | 50 | 77 | S17-001 S29-005 S29-006 S29-007 S29-008 S29-009 |
| b1_10 | 1 | blast | 50 | 52 | S29-010 S29-011 S29-012 S29-013 |
| b1_11 | 1 | blast | 50 | 20 | E22-001 |
| b1_12 | 1 | blast | 50 | 30 | E23-001 |
| b1_13 | 1 | blast | 50 | 40 | E30-001 |
| b1_14 | 1 | blast | 50 | 40 | E30-002 |
| b2_01 | 2 | lane | 3620 | 140 | S01-002 S01-003 S01-004 S04-001 S04-002 S04-003 S01-005 S01-006 |
| b2_02 | 2 | lane | 3512 | 176 | S01-007 S04-004 S04-005 S04-006 S01-008 S01-009 S01-010 S04-007 |
| b2_03 | 2 | lane | 3512 | 184 | S04-008 S04-009 S01-011 S01-012 S01-013 S04-010 S04-011 S04-012 |
| b2_04 | 2 | lane | 3512 | 181 | S01-014 S01-015 S01-016 S01-017 S01-018 S01-019 S01-020 S01-021 |
| b2_05 | 2 | lane | 3512 | 187 | S01-022 S01-023 S01-024 S01-025 S01-026 S01-027 S01-028 S01-029 |
| b2_06 | 2 | lane | 3566 | 169 | S01-030 S01-031 S01-032 S01-033 S01-034 S01-035 S01-036 S01-037 |
| b2_07 | 2 | lane | 3602 | 162 | S01-038 S01-039 S01-040 S01-041 S01-042 S01-043 S01-044 S01-045 |
| b2_08 | 2 | lane | 3602 | 181 | S01-046 S01-047 S01-048 S01-049 S02-001 S02-002 S02-003 S02-004 |
| b2_09 | 2 | lane | 3548 | 178 | S02-005 S02-006 S06-001 S06-002 S08-001 S08-002 S21-001 S21-002 |
| b2_10 | 2 | blast | 50 | 264 | S17-002 S18-001 |
| b2_11 | 2 | blast | 50 | 264 | S17-003 S18-002 |
| b2_12 | 2 | blast | 50 | 264 | S17-004 S18-003 |
| b2_13 | 2 | blast | 50 | 264 | S17-005 S18-004 |
| b2_14 | 2 | blast | 50 | 264 | S17-006 S18-005 |
| b2_15 | 2 | blast | 50 | 264 | S17-007 S18-006 |
| b2_16 | 2 | blast | 50 | 264 | S17-008 S18-007 |
| b2_17 | 2 | blast | 50 | 264 | S17-009 S18-008 |
| b2_18 | 2 | blast | 50 | 264 | S17-010 S18-009 |
| b2_19 | 2 | blast | 50 | 264 | S17-011 S18-010 |
| b2_20 | 2 | blast | 50 | 264 | S17-012 S18-011 |
| b2_21 | 2 | blast | 50 | 264 | S17-013 S18-012 |
| b3_01 | 3 | lane | 29936 | 51 | S03-001 S03-002 S03-003 S03-004 S03-005 S03-006 S03-007 |
| b3_02 | 3 | lane | 5816 | 244 | S05-001 S05-002 S05-003 S05-004 |
| b3_03 | 3 | lane | 1250 | 74 | S09-001 S09-002 S09-003 S09-004 S09-005 S09-006 S09-007 S09-008 |
| b3_04 | 3 | lane | 1250 | 70 | S09-009 S09-010 S09-011 S09-012 S09-013 S09-014 S09-015 S09-016 |
| b3_05 | 3 | lane | 1250 | 72 | S09-017 S09-018 S09-019 S09-020 S09-021 S09-022 S09-023 S09-024 |
| b3_06 | 3 | lane | 1244 | 64 | S09-025 S09-026 S09-027 S09-028 S09-029 S09-030 S09-031 S09-032 |
| b3_07 | 3 | lane | 1250 | 66 | S09-033 S09-034 S09-035 S09-036 S09-037 S09-038 S09-039 S09-040 |
| b3_08 | 3 | lane | 1250 | 62 | S09-041 S09-042 S09-043 S09-044 S09-045 S09-046 S09-047 S09-048 |
| b3_09 | 3 | lane | 1244 | 66 | S09-049 S09-050 S09-051 S09-052 S09-053 S09-054 S09-055 S09-056 |
| b3_10 | 3 | lane | 1244 | 74 | S09-057 S09-058 S09-059 S09-060 S09-061 S09-062 S09-063 S09-064 |
| b3_11 | 3 | lane | 1256 | 64 | S09-065 S09-066 S09-067 S09-068 S09-069 S09-070 S09-071 S09-072 |
| b3_12 | 3 | lane | 1256 | 58 | S09-073 S09-074 S09-075 S09-076 S09-077 S09-078 S09-079 S09-080 |
| b3_13 | 3 | lane | 10286 | 34 | S09-081 S31-001 S31-002 S31-003 S31-004 S31-005 S31-006 S31-007 |
| b3_14 | 3 | lane | 11576 | 32 | S31-008 S31-009 S31-010 S31-011 S31-012 S31-013 S31-014 S31-015 |
| b3_15 | 3 | lane | 11576 | 32 | S31-016 S31-017 S31-018 S31-019 S31-020 S31-021 S31-022 S31-023 |
| b3_16 | 3 | lane | 5816 | 16 | S31-024 S31-025 S31-026 S31-027 |
| b4_01 | 4 | lane | 9908 | 166 | S07-001 S07-002 S07-003 S07-004 S11-001 S11-002 |
| b4_02 | 4 | lane | 8936 | 158 | S11-003 S11-004 S30-001 S30-002 |
| b4_03 | 4 | lane | 3056 | 28 | S30-003 |
| b4_04 | 4 | blast | 50 | 240 | S19-001 |
| b4_05 | 4 | blast | 50 | 241 | S19-002 S12-001 |
| b4_06 | 4 | blast | 50 | 4 | S12-002 S12-003 S12-004 S12-005 |
| b4_07 | 4 | blast | 50 | 100 | S20-001 |
| b4_08 | 4 | blast | 50 | 100 | S20-002 |
| b4_09 | 4 | blast | 50 | 100 | S20-003 |
| b4_10 | 4 | blast | 50 | 100 | S20-004 |
| b4_11 | 4 | blast | 50 | 100 | S20-005 |
| b4_12 | 4 | blast | 50 | 54 | S22-001 S22-002 S22-003 |
| b4_13 | 4 | blast | 50 | 54 | S22-004 S22-005 S22-006 |
| b4_14 | 4 | blast | 50 | 54 | S22-007 S22-008 S22-009 |
| b4_15 | 4 | blast | 50 | 72 | S22-010 S22-011 S22-012 |
| b4_16 | 4 | blast | 50 | 5 | S24-001 |
| b4_17 | 4 | blast | 50 | 10 | S24-002 |
| b4_18 | 4 | blast | 50 | 144 | S25-001 S25-002 |
| b4_19 | 4 | blast | 50 | 144 | S25-003 S25-004 |
| b4_20 | 4 | blast | 50 | 144 | S25-005 S25-006 |
| b4_21 | 4 | blast | 50 | 78 | S25-007 S25-008 |
| b4_22 | 4 | blast | 50 | 12 | S25-009 S25-010 |
| b4_23 | 4 | blast | 50 | 12 | S25-011 S25-012 |
| b4_24 | 4 | blast | 50 | 57 | S25-013 S26-001 |
| b4_25 | 4 | blast | 50 | 102 | S26-002 S26-003 |
| b4_26 | 4 | blast | 50 | 10 | S27-001 |
| b4_27 | 4 | blast | 50 | 10 | S27-002 |
| b4_28 | 4 | blast | 50 | 10 | S27-003 |
| b4_29 | 4 | blast | 50 | 10 | S27-004 |
| b4_30 | 4 | blast | 50 | 65 | S28-001 |
| b4_31 | 4 | blast | 50 | 65 | S28-002 |
| b4_32 | 4 | blast | 50 | 65 | S28-003 |

## Open [T] points the pilot settles

- the def's pre-loaded "filling" round is fired before the case round on the first shot of a lane (check the ammo key of the first HIT line)
- `{xform zl H}` sign: a side-face case shows the right face only if zl turns as the plan assumes (control: pz5g side case, HIT side=)
- the AI aims where it aims: aim volumes (turret, track, engine, fuel, rack zone) are not forced by a mission order; graders count the volume hit
- spawner posts placed as mission entities with no Player fire 5 s after load (as on the test range map)
- crawl stance through actor_state {movement {type crawl}}; men on side 15, all sides neutral in blast missions
- part marks use broken_components / destroyed_components masks "gun*", "track*", "wheel*", "engine*"

## Cases not built

- S32-001: drive-over: no move order written (edrun move pairs cover it)
- S32-002: drive-over: no move order written (edrun move pairs cover it)
- S32-003: drive-over: no move order written (edrun move pairs cover it)

## Build notes

- E32-007: item "ammo bullet122 rus he" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- S02-006: item "ammo bullet122 rusl aphe" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- S09-056: item "ammo bullet122 rusl aphe" is not in the box of is2 (ammo bullet122 rusl aphebc, ammo bullet122 rusl fg, ammo dshk_belt, ammo dshk_belt ap, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
- S07-003: item "ammo bullet76 rus fg art" is not in the box of t34_2 (ammo bullet76 rus br350b, ammo bullet76 rus br350sp, ammo bullet76 rus fg, ammo bullet76 rus apcr, ammo bullet76 rus heat, ammo dt29_mag, ammo dt29_mag ap) [T: the add action may still give it]
