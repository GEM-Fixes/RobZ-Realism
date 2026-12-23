# The 1.3.0 keys as full copies under as64/

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: steps 1 to 6 are BUILT 2026-12-22, not run in the game** (N-852): 439 pairs, 0 faults.

M = `robz realism mod 1.31.0/`. Nothing in the mod, engine or game was changed. No game run.

## Verdict
- **Real layout issue: confirmed.** 431 root files hold a `(mod "as64_enhanced" ...)` or `(mod not ...)` list, 8 more pass only the new include values.
  It works today, but it is not the layout you ordered.
- **The plan is right.** 439 root files get a full copy at `M as64/resource/<same path>`; `set/features.set` moves there. 440 files.
- **Four corrections**, all built into the final edits below:
  1. The `--check --full` guard missed a plain `{Drive ...}` line, lower-case keys, 28 other AS64+ keys and leftover `dpower(...)` values.
     The tool beside this file has the corrected guard.
  2. The lib.js snippet: `cp` is already the `child_process` module there (line 26). No new `require` is needed.
  3. ARSENAL (tools/lib/vfs.js) is **not** part of this batch. The tools do not know the "as64_enhanced" gate today, so they do not see the drive
     keys now either; nothing gets worse. The one-line change in the report is also not enough (see "Later").
  4. The engine offer (`.def+` merged into the Locomotion node) does not fit the engine (see "Engine").

## What was proven
| question | answer |
|---|---|
| All files found? | Own search over the whole resource tree: 439 files, the same list. |
| Both modes read the same as now? | Own reader (includes, macros, parameters, mod lists), 3713 expansions: every vehicle def, all `properties/*.ext`, pather.set, interaction_entity, with and without "mp". 0 differences in Enhanced, 0 in vanilla/Classic. No AS64+ key is reachable in vanilla/Classic. |
| Missing files | 26 base-game includes are not in the repo; they were treated as equal on both sides. |
| Lists | All 445 changed places match the real files and the generator's output. |
| Generator on real bytes | 16 files fetched one by one (7-list pather.set, multi-line `not` lists, .inc, .ext, moto, Churchill, up to 720 non-ASCII bytes, 3 with CRLF): migrate, check, sync pass; non-ASCII bytes and line ends kept. Two edits made on purpose were caught by `--check` and repaired by `--sync`. |
| Pak against loose | AS64+ mounts the mod's `resource/` with its paks and 1.pat, then `as64/` (src/gem/core/eMod.cpp:290-293). The later mount replaces the name (eIORepository.cpp:477-490, 512-516). **The loose as64 copy wins over entity.pak.** |
| Includes from a copy | Names are looked up by the game path, not the disk path (eSDLReader.cpp:339-343). A copy finds root includes; a root def finds a copied .inc. |
| Fewer .def copies through .inc? | No. 59 root files already get the keys only through a copied include and need no copy. The other defs hold their own figures. No vehicle def includes another .def, so _vet and wreck files gain nothing that way. |
| Double entity warnings | None: one index entry for each path (eEntityRaw.cpp:247). |
| Vanilla | Never reads `as64/`. |
| features.set | AS64+ reads the mounted copy after both mounts (eMod.cpp:297). public/MODDING.md names `as64/resource/set/features.set` as its place. |

Side effect to know: from then on a change of a drive value is made in the as64 copy, and every other change of these 439 files is made in the root file,
followed by `--sync --write`. The deploy stops if this was forgotten.

## FINAL edits, in this order
Do this **after** all other fixes that touch vehicle defs, car/armoredcar/tank_unarmed.ext, pather.set, cannon.inc or dummy.inc.

**1. Tool.** Copy `as64twin.js` (beside this file) to `build/as64twin/as64twin.js`.
Set `DAY = '2026-12-22'` (line 21) to the day of the work. Copy `as64-files.tsv` (beside this file) to `build/as64twin/files.txt` (the tool reads its first column).

**2. Split** (clean git tree, repo root). The first line is a dry run and must say `439 pair(s), 0 changed, 0 fault(s)`:
```
node build/as64twin/as64twin.js --migrate --list build/as64twin/files.txt
node build/as64twin/as64twin.js --migrate --list build/as64twin/files.txt --write
```
"no gate found" means another fix removed the gate; look at that file before going on.

**3. features.set.**
```
git mv "robz realism mod 1.31.0/resource/set/features.set" "robz realism mod 1.31.0/as64/resource/set/features.set"
```
In the moved file, line 3, current text:
```
; (as64/plus/resource/set/features.set). The console's "features" lists every feature with what it does.
```
new text:
```
; (as64/plus/resource/set/features.set). The console's "features" lists every feature with what it does.
; 2026-12-22 (owner: the 1.3.0 keys belong under the mod's as64 folder, same path): moved here from resource/set/.
```

**4. Check.** Must say `439 pair(s), 0 changed, 0 fault(s)`:
```
node build/as64twin/as64twin.js --check --full
```

**5. `build/deploy/lib.js` line 405**, current text:
```
    say(`  source  ${fwd(o.src)}\n  target  ${fwd(target)}${o.out ? '  (--out)' : '  (game mod folder)'}`);
```
new text (alert name AS64TWIN):
```
    say(`  source  ${fwd(o.src)}\n  target  ${fwd(target)}${o.out ? '  (--out)' : '  (game mod folder)'}`);
    // 2026-12-22 alert AS64TWIN: a root file was changed without its as64/ copy, or an AS64+ key is in a root file
    const tw = cp.spawnSync(process.execPath, [path.join(__dirname, '..', 'as64twin', 'as64twin.js'), '--check', '--full', '--src', o.src], { encoding: 'utf8' });
    if (tw.status !== 0) throw new Stop(1, 'AS64TWIN: root files and as64 copies do not agree; run node build/as64twin/as64twin.js --sync --write\n' + (tw.stdout || '') + (tw.stderr || ''));
```
No packer change is needed: it copies `as64/` loose, and the verify step accepts it.
`pakpatch.js` patches only paks: after it, copy the changed as64 file into the game's mod folder by hand.

**6. Notes.** CHANGES.md: new entry on top (keys moved, no value changed, not run in the game). BALANCE.md: one line, same content.
notes/robz-drive-model-2026-12-16.md and robz-open-items.md: say that the keys are now in the as64 copies; add one open item "not run in the game".
build/deploy/README.md: name the AS64TWIN stop. The old generators in E:/arsenal-tmp/oc-accel must not be rerun as they are.

## Later, separate job: ARSENAL
To show RobZ's Enhanced data, tools/lib/vfs.js needs three changes:
- line 441: a mod with a valid `as64/mod.info` counts as Enhanced (today RobZ is refused when as64+ is in the list);
- after `mountRoot(root, L, ...)` (line 493) and after `mountRoot(dir, id, ...)` (line 531): mount `<mod>/as64` with 0 patches, for the as64 game only;
- tools that write must then choose between the root file and the copy. That needs its own tests, so it does not belong in this batch.

## Engine
No engine change is needed. If one is ever wanted: a def is read as a stream (`eEntityDescriptions::ReadEntity`, src/game/entity/eEntityRaw.cpp:197-236),
so there is no node tree to merge into. The extra file would have to be read into the same entity between `raw->Read(reader)` (:227) and
EVENT_REFRESH (:231), and ReadEntity would have to be given the file name.

## Still open: game test
1. Vanilla 3.262: IS-2, Sd.Kfz. 251, M-72 load and drive as before; no new game.log lines.
2. AS64+ 1.3.0: the same three and a Churchill; no unknown-token lines; `sp_drive` shows the same figures as before the move.
3. AS64+: a light tractor keeps the BS-3 in tow; in vanilla it still drops it.
