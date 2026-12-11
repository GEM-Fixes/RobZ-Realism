# Cannon fix review 6 (short, independent, read only) - 2026-12-11

Scope: review 5 orders. Worker report: notes/robz-cannon-fix.md section 12. My own checks are in
E:\arsenal-tmp\wave28\CFIX\review5: scan6.js (whole-tree stat), rl6.js (launcher volumes, seeds 6001+),
rlvols.js (launcher part-gun volumes and their tags), nm4.js and tally3.js reruns (r6-nm.txt, r6-b.txt).
No mod file changed. No commit, no game run, no build script, canister not touched.

| item | check                                              | result |
|------|----------------------------------------------------|--------|
| 1    | M2 hard links, no unlink side effects, no temp     | PASS   |
| 2    | M1 44m bullet cook-off                             | PASS   |
| 3    | L1 robz_cf_held_dh_late                            | PASS   |
| 4    | L2 stale alert name                                | PASS   |
| 5    | Regression G1-G4                                   | PASS   |
| 6    | File form                                          | PASS   |

## 1. Hard links - PASS

- scan6.js (node statSync, every file): 102336 mod files, 0 with a link count above 1 (0 under resource\).
  fsutil on bf109g.def (which had 3 names in review 5) now lists only the mod name.
- Review 5's bash find gave 48396. That count was correct then. It is now 0.
- unlink-all.js only copies, unlinks and renames the SCRATCH name. It checks after each step that the mod
  file's size and mtime are unchanged. It never opens a mod path for writing.
- Mod files with mtime after 11:20 (the unlink ran 11:24-12:05):
  - cannon.inc and robz_rocket_launchers.inc: the apply-r5 edits, 11:28;
  - p40 (P40.def 11:52, plus untracked fill_mantlet*.vol) and stug3f_8 .def/.mdl (11:30): other model
    work, tracked as M in git, not from the unlink;
  - C2p1#8*.DDS: an mtime of 2097, an old bad timestamp, not new.
- No *.cfix-new, .tmp, .bak or .orig file in the mod. The two old *backup* files in interaction_entity are
  pre-existing.
- Not fixed at the source: build\deploy\strip.js (fs.linkSync) will make links again on the next deploy.
  Owner or worker decision; not changed here (build script).

## 2. M1 44m_buzoganyveto - PASS, and my review-5 premise was wrong

- Edit present in robz_rocket_launchers.inc, block robz_rl {on pierce}, lines 231-244:
  `{if stuff "bullet" {if volume "gun" ("robz_rl_hit_round")} else component "gun" ("robz_rl_hit_round")}`.
  It is dated and quotes the owner. The m4calliope block (volume "guns") is untouched.
- `volume "t"` tests the volume TAGS, not only the name (modweb interaction/conditions.md: "command's volume
  has tag (first tag = name)"). Review 5 assumed a name test. That was my error.
- HEAD 809495198 already has rocket_a00 / rocket_a01 with {thickness 2} {tags "gun"} {component "gun"}
  (git show HEAD:...44m_buzoganyveto.def lines 17-18). gun2 also comes from vol_gun_part, which gives it
  {tags "gun"}. So the pre-review-3 test `volume "gun"` already matched all three 44m tube volumes. The rifle
  and MG cook-off is NOT new reach from this work.
- rlvols.js over all 17 robz_rl defs: each part-gun volume the sim sees also carries the tag gun (44m,
  bm8-48, bm_8_24, sdkfz251_1_stuka, np_sdkfz251_1w). The part test (component "gun") therefore reaches
  nothing that the tag test did not. 11 defs show no part-gun volume in the sim (model-only volumes) [I].
- rl6.js, 44m rocket_a00, 6 seeds x 10 hits: rifle 6/6, MG 6/6 and PTRD 6/6 cook off. This is the owner rule
  N-513 ("any round that pierces the tube"), reached through tag gun. gun2: no aim ray.
- Plain answer: no bullet cook-off path that this work added still exists. The remaining rifle / MG
  cook-off on the 44m comes from the HEAD defs (W1042 / W1043, 2 mm, tag gun) and N-513. Whether a rifle
  bullet may cook off the 44M stays an owner question: thicker rocket volumes, a tag other than gun, or no
  bullet cook-off.
- Side note: ptr.ammo has the tags "small zenite ptr pierce ptr20", with no tag bullet. AT rifles therefore
  take the component branch. Same reach as above, so nothing new.

## 3. L1 robz_cf_held_dh_late - PASS

- cannon.inc:1754-1756 is inside the `else` of `{if tagged "cf_kb"` in robz_cf_held, so there is one timer
  per small-HE window. cf_kb is cleared at window end (1696).
- robz_cf_held is called only on the last else of the explosion / destroy_energy_overload overloads. That is
  when cf_dh was NOT set. A cf_dh seen 0.1 s later was therefore set after the hold.
- A normal direct hit (cf_dh set first) never reaches robz_cf_held, so it cannot fire there.
- The alert is a single delay plus con, with no call or event, so it cannot loop.
- Possible noise [I]: a second shell's direct hit on gun, body or turret within 0.1 s of another shell's hold
  would fire it. That is rare and harmless.
- Alerts row present: robz-script-alerts.md:1404.

## 4. L2 - PASS

cannon.inc:1679 marks robz_cf_near_burst_held as removed in review 4. 1680 lists the new alert. The comment
at 2079 says "that alert was removed in review 4".

## 5. Regression - PASS (own sims on the current files)

- Near miss (nm4.js, 8 seeds x 3 bursts, d 3 m), runs: pak40 he203 pre 0/1, maxim he203 pre 0/1, bofors
  he105 pre 1.
  - 40 seed-runs: 24 with no black, 10 black at burst 2, 6 black at burst 3. First burst black: 0.
  - Every black came with out and destroyed at the same burst. Black on a live unit: 0.
- Bullets (tally3.js, 8 seeds x 10 hits on the gun), BLACK_LIVE 0 and HELD 0 on all 12 rows:
  - maxim and ml_3_inch_mk_ii (g0):
    - rifle and MG: red 8/8, black 0;
    - PTRD: black 7/8 and 8/8, every kill ends the unit.
  - pak40 (g2) and dshk_stank (g1):
    - rifle and MG: no red, black 0;
    - PTRD: red 8/8, black 0.
- G3 (robz_crash.inc) and G4 (rl_ckw) are unchanged since review 5 (no mtime change, not in apply-r5.log).

## 6. File form - PASS

- cannon.inc 2136/2136 lines CRLF, robz_rocket_launchers.inc 334/334 CRLF. Both have a link count of 1.
- hyg.js over 188 backup pairs: EOL 0, HIGH 0, APOS 0. The review-5 comment lines have no apostrophe.
- Each change has a dated owner-quote comment with a "Was:" line.
- No backup or temp file was added inside the mod. Backups stay in backups\cannonfix.
- Canister sub-mod: git status 0. Build and blast test range: git status 0.

## Open (not fails)

- Owner: whether a rifle or MG bullet may cook off the 44M through the 2 mm rocket volumes (and the same for
  the bm8-48, bm_8_24 and sdkfz251 2-5 mm tubes).
- build\deploy\strip.js still hard-links on deploy. It should copy, or the deploy tree should sit outside
  scratch reach.
- In game: none of rounds 1-5 has run in the game yet [T].
