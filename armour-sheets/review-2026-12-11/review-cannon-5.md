# Cannon fix review 5 (independent, read only) - 2026-12-11

Scope: worker answers to review 4 (G1-G4, lows), notes/robz-cannon-fix.md section 11, robz-script-alerts.md.
Own runs: E:\arsenal-tmp\wave28\CFIX\review5 (nm4.js seeds 4001-4008, tally3.js seeds 5000+, tags4.js, hyg.js).
No mod file changed. No game run, no armorview, no git action besides status/log/diff reads.

## Verdict

G1, G2, G3 and G4 hold. No High. Two Medium: the 44m launcher cook-off is new reach, not only the old path;
mod files are still hard-linked to scratch trees. Three Low.

## G1 - near miss on a gun (robz_cf_nm_gun)

- Byte diff robz_nearmiss_cap.inc vs backups\cannonfix: only 4 comment lines and the 9 rows inside
  robz_nm_roll_gun (`("robz_nm_deg_h" p(gun) n(Gun))` -> `("robz_cf_nm_gun")`). HOLDS.
- robz_nm_roll_gun is used once, robz_nearmiss_cap.inc:762, block {"cannon"}. Cars (roll_soft), tanks
  (lt/md/hv) and SP guns do not reach it. HOLDS.
- One burst cannot count twice: robz_nm_end runs only on rz_nm, the first end removes rz_nm, rz_nm_1 is added
  at the end. Frags and blast of one shell share one window. HOLDS (code). Edge: two shells inside the same
  1.2 s window merge into one near miss (conservative, fine).
- Sim, 8 seeds x 3 bursts, d 3 m, fresh (pre 0) and already red (pre 1):

  | unit         | round | first burst black | black on burst | black and unit alive |
  |--------------|-------|-------------------|----------------|----------------------|
  | pak40        | he203 | 0 / 16            | 2 or 3 (9/16)  | 0                    |
  | 76mm_m1909   | he203 | 0 / 16            | 2 or 3 (9/16)  | 0                    |
  | degtyarev    | he203 | 0 / 12            | 2 or 3 (5/12)  | 0                    |
  | maxim        | he203 | 0 / 12            | 2 or 3 (5/12)  | 0                    |
  | pak40, m1909 | he150 | 0 / 32            | never in 3     | 0                    |
  | pak40, bofors| he105 | 0 / 32            | never in 3     | 0                    |
  | pak40, bofors| he75 1m| 0 / 32           | never in 3     | 0                    |

  Every black came with destroyed at the same burst (out and destroyed match). Already red gun: first burst
  never black. HOLDS.
- Note (not a fail): he150 at 3 m never took a gun black in 3 bursts here; only he203 shows the second-miss
  kill. Fits "may", not "must". The robz_tear_gun_no_link alert on every he75-he150 run is the pre-existing
  tear alert (cannon.inc:737), model has no link1 bone [I] sim; not from these fixes.

## G2 - bullets and AT rifles on the gun part

Class tags (tags4.js): g0/rgs_s0 = mg42_stan, mg34_lafette, degtyarev_stan, zb53_stan, type92_stan, maxim,
ml_3_inch_mk_ii, 44m_buzoganyveto. g1 = dshk_zenit, dshk_stank, 2cm_flak38. g2 = pak40, nebelwerfer42, sig33.

Sim, gun part, 8 seeds x 10 hits:

| unit            | class | rifle red/black | mg red/black | ptrd red/black (dead) |
|-----------------|-------|-----------------|--------------|-----------------------|
| maxim           | g0    | 8 / 0           | 8 / 0        | 8 / 7 (7)             |
| maxim_1910_30   | g0    | 8 / 0           | 8 / 0        | 8 / 7 (7)             |
| ml_3_inch_mk_ii | g0    | 8 / 0           | 8 / 0        | 8 / 8 (8)             |
| dshk_stank      | g1    | 0 / 0           | 0 / 0        | 8 / 0                 |
| 2cm_flak38      | g1    | 0 / 0           | 0 / 0        | 8 / 0                 |
| 37mm_bofors     | g1+   | 0 / 0           | 0 / 0        | 8 / 0                 |
| pak40           | g2    | 0 / 0           | 0 / 0        | 8 / 0                 |

BLACK_LIVE 0 and HELD 0 on every row.
- Plain bullets: never black. They still turn the gun red where they get through (maxim, ml_3_inch 8/8).
  On g1+ they do not pierce the gun armour at all. Skipping robz_rb_again only removes the red -> black
  roll; the engine break still makes red. HOLDS.
- ptr/ptrd: red at most on g1 and up, g0 keeps the kill, and a g0 kill ends the unit (no live black). HOLDS.
- Other bullet paths to black: checked damage_cannon_process_pierce (cannon.inc:105, only stuff "ptr";
  a ptr20 pierce has no black row), break_armor_again (cannon.inc:370-372), robz_cf_pierce and the rule A/B
  gates (1948-1950, 2008-2010, 2078 skip bullet/ptr/ptr20), robz_rgb (needs shell tags), robz_redblack.inc:181
  (car only). None found. HOLDS.
- MG stand gun / shield parts the sim cannot aim at (def-level shaped volumes): every MG stand listed is g0
  rgs_s0, the same script rows as maxim / maxim_1910_30 / ml_3_inch, whose gun volume the sim does reach.
  Script outcome is the same; only geometry differs. A shield black never calls robz_cf_black (it reads the
  gun part only), so rule C holds there. [I] by proxy + code; in-game check still [T].

## G3 - crush path

robz_crash.inc:208-210 adds `{if component "gun" {call "robz_cf_black"}}` after the struck gun step; diff
against the backup shows only that and its comment. Cars have no robz_cf_black handler (silent no-op,
INT-04), so they are unchanged. HOLDS (code).

## G4 - launcher quiet window

robz_rocket_launchers.inc:187-190 adds rl_ckw for 8 s in robz_rl_cook_try; cannon.inc:1854-1859 reads
rl_ckw instead of rl_cooked. robz_rl_wreck at 7.5 s calls robz_cf_black inside the window. HOLDS.
Low: a second cook-off cannot happen (rl_cooked blocks it), so the single 8 s delay cannot be cut short.

## Held direct hit - is anything left to tell us?

No. With robz_cf_near_burst_held gone, cf_held (1.5 s) is read only by robz_gw_ko to keep its alert quiet,
and robz_cf_held_no_gun fires only when no gun part exists. A real direct hit whose cf_dh mark arrives after
the explosion / destroy_energy_overload call (event order) would be held with no trace. See L1.

## Launcher cook-off (44m by one rifle bullet, nebelwerfer42 by MG)

Path: pierce on part gun -> robz_rl_hit_round -> robz_rl_cook_try. This is the N-511 / N-513 rule
(2026-12-06 owner "yes": any round that pierces the tube cooks off). Not a new effect in the cook-off code.
BUT the reach is new for 44m:
- Backup robz_rocket_launchers.inc tested `{if volume "gun"` on bullet_hit, pierce and blast. Review 3 F2
  flag 2 changed all three to `{if component "gun"`.
- nebelwerfer42 has a volume named gun (gun.ply, 5 mm): it took the tube row before too. Pre-existing.
- 44m_buzoganyveto has no volume named gun: its tubes are gun2 (vol_gun_part) and rocket_a00 / rocket_a01
  (2 mm, part gun, committed in the wave 27/28 snapshot). With the backup script none of them ran the tube
  row; now a rifle pierce of a 2 mm rocket volume cooks the launcher off. [I] code; not re-simmed with the
  backup scripts.

## Hygiene

- hyg.js, fresh backup list (186 files + 2 mk10 pairs = 188 pairs): EOL 0, HIGH 0, APOS 0.
- Alerts list: robz_cf_near_burst_held marked REMOVED (line 1400), rl_ckw and robz_cf_nm_gun recorded
  (1431-1443). Holds.
- Canister sub-mod: git status 0, stash 0, no file newer than 2026-12-05. Untouched.
- mk10_single.def: edit present (part shield, shield 12.7 mm, area gun 0, dated quotes).
- Backups: no new backup-named file inside the mod (old pre-existing *backup* files there are untouched).
- Hard links (count only, nothing changed): 48396 files under resource\ have a link count above 1.
  Changed script files have 1 (cannon.inc, robz_nearmiss_cap.inc, robz_crash.inc, robz_rocket_launchers.inc).
  But 176 of the 186 cannonfix-changed files (the defs) still have 2 or more. fsutil on a sample
  (bf109g.def) shows links in E:\arsenal-tmp\wave27\F\ovl3 and E:\arsenal-tmp\wave28\CFIX\beforemod.
  So beforemod is not a before copy: it mirrors the live files. FAILS the "link count 1" check (see M2).
  List: E:\arsenal-tmp\wave28\CFIX\review5\links-now.txt.

## Fix orders by severity

M1 (Medium, owner call): 44m_buzoganyveto now cooks off from one rifle bullet through a 2 mm rocket volume.
   That is new reach from F2 flag 2 (component "gun" instead of volume "gun"), not only the old path. Ask the
   owner whether a rifle bullet may cook off the 44M; if not, gate robz_rl_hit_round on the pierce handler
   with `{if stuff "bullet" else ...}` (or raise the rocket volume thickness). Nebelwerfer42 MG cook-off is
   pre-existing (volume gun 5 mm).
M2 (Medium, hygiene): 48396 mod files are still hard-linked, from at least wave27\F\ovl3 and
   wave28\CFIX\beforemod, among them 176 of the 186 changed defs. A write in either scratch tree, or a tool
   without the editlib guard, silently edits the mod. beforemod is also not a usable before copy for these
   files. Fix: break the links from the scratch side (copy, then delete the scratch link, or delete the
   scratch trees), never touch the mod copies; rerun `find resource -type f -links +1 | wc -l` until it is 0.
L1 (Low): add a cheap detector for a wrongly held direct hit: in robz_cf_held add
   `{delay 0.1 {if tagged "cf_dh" {con "ROBZ-ALERT robz_cf_held_dh_late: ..."}}}` with an alerts row. Fires
   only when the direct-hit mark came after the hold.
L2 (Low): cannon.inc header still lists robz_cf_near_burst_held (line 1679) and the comment at 2075 names it;
   mark both as removed.
L3 (Low, test): MG stand gun and shield parts are [I] by proxy; one in-game check (mg42_stan, PTRD and MG on
   the gun) would make it [V].
