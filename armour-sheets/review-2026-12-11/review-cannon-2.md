# Review 2: cannon fix, second pass (RobZ Realism 1.31.0, 2026-12-11)

Independent, read only on the mod. Nothing run in the game, no armorview. Tags: [V] read in files or engine code,
[I] inferred, [T] needs a game test. Scratch: E:\arsenal-tmp\wave28\CFIX\review2\ (link.js, link.tsv, parts.tsv,
comp-override.txt, hyg.js, hyg.txt, hyg-sum.tsv, backup-files.txt).

## Verdict per claim

| claim                                                        | verdict | note                                  |
|--------------------------------------------------------------|---------|---------------------------------------|
| F1: 135 volumes in 39 defs now have a part                   | PASS    | 135 of 135 link (own engine-order run)|
| pak38 / pak40 / np_pak40 shieldb -> part shield              | PASS    | all shield plates link to shield      |
| bs3, bs3_guard, pak43, pak43_vet shield1 -> part shield      | PASS    |                                       |
| 203b4 shieldl1 / shieldr1 -> parts shieldl / shieldr         | PASS    | see L3 (tank scripts)                 |
| only bofors wheelleft/right, pak44 standl/r still partless   | PARTIAL | true for the 47 sim units only (L1)   |
| F2: cannon_mgun.ext declares part gun                        | PARTIAL | 6 MG defs use cannon_mgun_1.ext (H2)  |
| two part gun declarations merge (44m_buzoganyveto)           | PASS    | eActorSerialize.cpp:277-299           |
| F3: part trail on the listed defs                            | FAIL    | nebelwerfer42 set back to body (H1)   |
| part trail in robz_cf_pierce and bullet_hit lists            | PASS    | cannon.inc:1906, :1957                |
| shield parts out of the direct-hit list                      | PASS    | but see H3 (MG shield, held wreck)    |
| robz_cf_gun_no_part removed                                  | PASS    | code, header and alerts file agree    |
| naming rows: new volume lines last in the entity             | PARTIAL | right idea; nebelwerfer42 missed it   |
| mk10 / mk10_single shield part shield, no turret volume      | PASS    |                                       |
| maxim mount = part turret                                    | PASS    |                                       |
| tank.inc burn_by_engine commented for 203b4, 280br5          | PASS    | no live sender in set/ (only comments)|
| bs3.def area gun 0, gun 44, gun2 7                           | PASS    | bs3.def:24-26 as bs3_guard.def:22-24  |
| hygiene (CRLF, high bytes, apostrophes, no backups in mod)   | PASS    | 172 files vs backups, all clean       |

Findings: 3 high (H1-H3), 3 medium (M1-M3), 4 low (L1-L4).

## 1. How the engine links a volume to a part [V]

- `{volume "n" ..}` in a def: `m_volumes.Find(name)` by the volume's FIRST TAG; found = the same volume is read again,
  not a new one (eGameEntitySerialize.cpp:416-423, eGameEntityVolumes.cpp:33-40). So a later line MERGES.
- Inside the merge `{component "x"}` sets one string, `m_part = x` (eGameEntityVolumeGeneric.cpp:104-106):
  last write wins. `{tags}` append (eTags.cpp:77-104, `clear` resets), so the first tag stays the name.
- `{Extension "x.mdl"}` is read in place, where the line stands (eResource.cpp:66-75). Order in the def is the
  order of writes: a line after the macro / mdl wins; a line before it loses to a later macro.
- Link happens after the whole read (eVolumes::Build, eGameEntityVolumes.cpp:63-76 -> eVolume::Link
  eGameEntityVolume.cpp:162-176): part = `m_parts.Find(component or first tag)`, and Find compares the part's
  first tag = its name only (eActorComponent.cpp:320-327). So the part may be declared before or after the volume.
- Undeclared part name: Find returns null, the volume has no part, NO warning. Every `component "x"` test on it
  is false; the engine never breaks a part for it.
- `{component "gun" ..}` twice in a raw description: the second finds the part and reads into it (merge; later
  RepairTime wins) (eActorSerialize.cpp:277-299). An instance (mission / save) cannot add parts: an unknown name
  there warns "component 'x' not found" and is skipped (:286-289).
- A def volume name the model lacks has no bone: AS2_BUGFIX builds drop it, the old exe kept it and crashed
  (eGameEntityVolumes.cpp:77-91). No new line of this pass names a missing volume (link.tsv NOBONE rows from def
  files: 9, all old entourage lines; the other 490 are shared ext names, e.g. cannon.ext standl, unchanged).
- Tool note: armorsim armordata.js partOf (after.js:53-58) also matches part TAGS and reads the model after the
  def, ignoring `{component}` inside .mdl volumes (armordata.js:239-267). Not what the engine does; no result in
  this mod changes by it, but link.js (engine order) is the reference here.

## 2. Recount over all defs (link.js, engine order, sp mode)

210 defs (cannon, mortars, mg_tripods, single_only cannon props, any def including cannon*.ext), 2365 volumes:
1692 linked, 174 no part, 499 no bone (left out by the engine). 22 `{component}` overrides seen, all intended
except nebelwerfer42 (H1). The 174 by kind: stan 28 (MG tripod and dshk legs), glass 16, inventory 15, touch 13,
lafet 9 (M1), gun 6 (H2), noga_l / noga_r 12, ammo boxes 8, others small.

## 3. Findings

### H1 nebelwerfer42: trail part undone by a later macro (F3 claim false for this unit)
nebelwerfer42.def:7-8 `{volume "body1" {component "trail"}}` (and body2) stand BEFORE :22-23
`("vol_body_part_lower" name(body1))`, which expands to `{volume "body1" {tags "body"} {component "body"}}`
(properties\robz\volumes.inc vol_body_part_lower). Last write wins: body1 / body2 are part body; part trail is
declared and unused. Failing case: AP 75 on the nebelwerfer42 trail -> rule B carriage roll; the after2 sim shows
it (cannon-test.tsv nebelwerfer42 has no trail row; "component body, first plate body1, unit destroyed 1/1/1").
The summ-sub "AP 75 on a trail" row does not include this unit.
Fix: move the two lines below :23 (or change the macro calls to `{volume "body1" {tags "body"} {component
"trail"}}`), dated comment; re-run link.js / the sim for nebelwerfer42.

### H2 F2 misses six MG mounts: part gun still undeclared (cannon_mgun_1.ext)
browning_stan_fix, vickers_stan_fix, degtyarev_stan_fix, mg42_stan_fix, type1hmg_stan_fix, mg34_tower include
properties\cannon_mgun_1.ext, which declares only shield (:71) and body (:90). Their barrel volumes say
`{component "gun"}` (e.g. mg42_stan_fix.def:31-32) -> no part. Failing cases: AP 20 through the mg42_stan_fix
barrel does nothing (rule A never fires, cannon.inc:1861 false); every held near burst on these mounts raises
robz_cf_held_no_gun (cannon.inc:1732; sim after2: vickers_stan_fix he75_near1, m81_near1, he105, he150 rows).
Fix: declare `{component "gun" {RepairTime 10}}` in cannon_mgun_1.ext as in cannon_mgun.ext:119 (dated comment),
re-run link.js: no gun row may read NOPART.

### H3 AP with a burst through an MG shield: gun black, wreck held, robz_cf_out_failed fires
The shield decision removed the cf_dh mark for shields (cannon.inc:1962-1966). The AP behind-armour blast opens
the small window cf_sn (robz_cf_sn_mark last else, :1711-1713, it carries no round tag). Rule A then kills the
gun and robz_cf_out sends MG stands to `{call "explosion"}` (:1758-1759), which the overload holds inside cf_sn
without cf_dh (:1987-1997). Result: the MG keeps standing with a black gun; robz_cf_near_burst_held and, 1 s
later, robz_cf_out_failed fire on a normal shot. Sim proof (after2\cannon-test.tsv): maxim, maxim_1910_30,
sg43_goryunov shield ap37 / ap75 / ap88 / ap122: gun black, quiet wreck 0, alerts robz_cf_out_failed:24;
ap20 / ap50 (no burst) wreck normally. summ-sub mg shield: black 0.50-0.54, quiet 0.00 for ap37 and up.
Towed guns are not hit by this (robz_cf_out calls robz_nx_burnout directly). Order of pierce vs burst in the
engine decides it in game [T].
Fix: in robz_cf_out, for cf_sw / mgun_tripod set the direct-hit mark first (`("robz_cf_dh")` before
`{call "explosion"}`), or let the explosion overload pass when the gun part is destroyed
(`else destroyed "gun" 1 {inherited}` before the held else). New alert not needed; robz_cf_out_failed stays.

### M1 MG tripod legs and flak platforms: legs counted as carriage, platforms as nothing
- Legs on part body (rule B and direct hit, against C / D / E): mg42_stan(.mdl:134-156 body1-3 on bones
  stan1-3) and _fix, type1hmg_stan and _fix, 303_vickers_mki / mkiv, vickers_mgun (body1-3 on stan1-3),
  ds39_degtyaryov (body1-3 on support1-3); [I] browning / vickers / degtyarev_stan and _fix body1-4 on bone stan.
  Failing case: he37 on an mg42_stan leg = cf_dh -> explosion let through -> MG wrecked. The notes line "MG carriage
  hit by small HE: black 0.77 (a body strike is a direct hit, rule E)" includes these leg strikes [I] (the sim
  carriage pick is "first volume of part body").
- 2cm_flak38 lafet1-5, 2cm_flakvierling38 lafet / lafet1, 37mm_flak_36 lafet / lafet1 have no part: a shell or
  small HE on the mount does nothing (no rule B, no direct hit). Owner call whether lafet is carriage.
Fix: give the leg volumes part trail (new line at the very end of each entity) and lafet volumes part body, or
ask the owner; then re-run the MG rows.

### M2 Whole unit destroyed through rule C parts by repeated AP (not shown by the gun-black tables)
after2 unit_destroyed after 3 AP 75+ hits, gun part not black: bofors trail 0.833, 37mm_bofors wheelright 0.833
and shield 0.875, 76mm_m1909 (+_bul, _fin) wheell 0.792 / wheelr 0.917 (also in the first pass), pak40 /
np_pak40 shield 0.917; these rows also raise robz_cf_near_burst_held and robz_crash_wreck_failed. Path [I]: AP
burst energy -> destroy_energy_overload let through once cf_sn is closed. Against rule C ("wheels, legs do not
kill the gun") unless the owner counts a shot-up carriage as a kill. Fix: trace one case in the sim
(76mm_m1909 wheell ap75, bofors trail ap75) and decide with the owner; add a "unit destroyed" column to summ.js.

### M3 Shrapnel canister sub-mod carries stale whole-file copies of 13 cannon defs
E:\RobZ Realism\robz shrapnel canister\resource\entity\-vehicle\cannon\: 76mm_m1909_fin, cannone7527, m37, m42,
m42_guard, m43, m3cannon, t90_75m, t91_105m, zis3, zis3_41, zis3_42, zis3_guard, dated 2026-12-04, no 2026-12-11
line. With the sub-mod on, these units lose the whole cannon fix (76mm_m1909_fin and cannone7527 trail parts,
zis3 shield link). Fix: re-run `node build/gen_copies.js` in the sub-mod (its own --check first). The blast test
range holds none of the changed files (not run, not edited).

### L1 "only bofors / pak44 partless" is scoped to the 47 sim units
Over all defs, prefix names still partless: noga_l / noga_r (bm37, m1mortar, ml3, sgrw42, solothurn_hun,
type_97_150mm), stan (dshk_stank, besa_stan, zb53_stan, ml_3_inch_mk_ii, MG lafette legs), np_bm31 shield,
trailer / kitchen wheels and shield. All fall to "nothing" (noga in the rule C list), so harmless; word the note.

### L2 Alerts that fire on normal cases
robz_cf_blast_unknown fires on every AP behind-armour burst (726 rows in after2) and the burst opens cf_sn, so
robz_cf_near_burst_held follows AP hits on wheels and trails (928 rows). Known sim gap [I] in notes section 6, but
if the game blastwave also carries no round tag the log floods [T]. robz_tear_gun_no_link 2125 rows (old alert).

### L3 203b4 shields now break as parts shieldl / shieldr
tank.inc break rows test `component "shield"` (part tag) and cut_shield_part `component "shieldl1"`
(general_scripts_defines.inc:235-246); parts shieldl / shieldr carry neither tag, so they only go red / black, no
tear. Harmless; say so in the notes or add `{tags "shield"}` like the tank skirts if a tear is wanted.

### L4 Simulator limits
ct2.js does not load def-level `{Volume}` shapes, so the new MG barrel cylinders (e.g. mg42_stan_fix.def:31) are
never hit: "AP 20 on MG barrel n 5" measures only MGs whose barrel box is in the .mdl. The sim runs sp mode only
(no `(mod "mp")` blocks); link.js too. Pierce order vs burst order (H3) is the sim's, not checked in the engine.

## 4. cannon.inc rule walk (tail :1853-2013) [V]

| hit                       | pierce (AP)                   | bullet_hit (small HE)        | rule    |
|---------------------------|-------------------------------|------------------------------|---------|
| part gun                  | robz_cf_gun_hit tiers         | cf_dh (direct)               | A ok    |
| part body / turret        | robz_cf_carr_once (B)         | cf_dh                        | B ok    |
| part trail                | nothing                       | nothing (held)               | C/E ok  |
| shield parts / volumes    | nothing (shell may go on: A)  | nothing (held)               | C ok    |
| listed wheel / leg names  | nothing                       | nothing                      | C/E ok  |
| part wheel*               | nothing (component wheel)     | nothing                      | C ok    |
| no part, unlisted (lafet) | nothing                       | nothing                      | M1      |
| legs on part body (MG)    | carriage roll                 | cf_dh                        | M1 FAIL |
No double handling found: cf_gh / cf_ch guard one roll per shell; robz_redblack.inc:80-87 skips the gun reroll
on cf_gh and in an open small window. No branch for part mount / shield on mk10 / maxim was lost (volume
"turret" tests at cannon.inc:366 and cannon.ext:93 simply no longer match). No live script tests the old part
names shieldb / shieldbl / shieldbr / shield1 / shieldl1 / shieldr1 on these defs (tank.inc and safety_pool.inc
test tank skirt VOLUME names, unchanged).

## 5. Sim table (summ-sub.tsv) against the rules

- small HE on a shield black 0.00/0.00 (he37, he50, he75): matches the decision; red up to 0.87 over the row is
  allowed (near-burst rule: red, never black).
- AP 75 on a trail, heavy guns 0.00/0.00: true for black gun; the unit can still die (M2), and nebelwerfer42 is
  not a trail (H1).
- small HE on an MG carriage black 0.77: fits rule E only for strikes on the receiver / cradle; leg strikes are in
  it (M1).
- MG shield AP black 0.50-0.54: owner rule (shot through the shield into the gun) kept, but no wreck for ap37 and
  up (H3).
- ap50 on carriage below ap37 (ALL black 0.04 vs 0.16, mg 0.00 vs 0.31): the APC round has no burst, so the MG
  deaths under ap37 come from the burst path, not rule B [I]; worth one line in the notes.

## 6. Hygiene (hyg.js, 170 cannonfix backups + mk10 / mk10_single vs modelfix\05-w2) [V]

Line ends kept in all 172 (CRLF stays CRLF), no added byte 0x80-0xFF, no apostrophe on any added line, cp1251
comment lines kept (pdr25.def leg comments). Added live lines are part declarations, volume component lines,
barrel shapes and the cannon.inc / robz_redblack.inc rows; removed live lines are each kept as a dated "Was"
(bs3.def `{component "shield1"}`, tank.inc burn_by_engine x2). No backup or undo file from this job in the mod.

## Fix orders

1. H1 nebelwerfer42.def: move the trail lines after the vol_body_part_lower calls (dated comment); re-run.
2. H2 cannon_mgun_1.ext: declare part gun; check the six defs read no NOPART gun row.
3. H3 cannon.inc robz_cf_out: mark cf_dh (or pass the explosion when the gun is destroyed) before the MG
   explosion call; re-run maxim / sg43 shield rows: quiet wreck = black, no robz_cf_out_failed.
4. M1 owner question: MG tripod legs to part trail, flak lafet to part body (or leave); then re-run MG rows.
5. M2 owner question with one traced case: may 3 AP hits on a wheel / trail destroy the whole gun?
6. M3 canister sub-mod: gen_copies.js --check, then regenerate.
7. Notes: word L1, add L2-L4 and the ap50 line; correct section 8 F3 (nebelwerfer42) and F2 (35 + 6 users).
8. Game [T]: AP 75 into a maxim shield, small HE on an mg42_stan leg, AP 75 x3 on a 76mm_m1909 wheel; read
   game.log for robz_cf_* lines.
