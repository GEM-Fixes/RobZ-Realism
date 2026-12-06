# mantlettags - one string per tag in tag blocks with a removal

Written 2026-12-06 (job mantletfix, wave 23). Node only. Rerun safe: a second run finds nothing to change.

## Why

The engine reads a tags block that holds ONE string into a new, empty set first (eTags::Read,
as2/src/gem/core/eTags.cpp:103-120). A "-tag" word inside that one string removes nothing; only the other
words are added. A removal works only as its own string (eTags.cpp:121-131, Apply -> Remove):

| block                                | result on a volume that already has turret  |
|--------------------------------------|---------------------------------------------|
| {tags "-turret mantlet_gun"}         | turret kept, mantlet_gun added (the fault)  |
| {tags "-turret" "mantlet_gun"}       | turret removed, mantlet_gun added           |

Owner 2026-11-29: "move the mantlet to gun group , remove it from the spalling". The 2026-11-29 blocks used the
one-string form, so 169 mantlet volumes (169 vehicle defs) stayed tagged turret (alert
robz_mantlet_gun_turret_tag, test S33).

## What it does

- Scans every .def .inc .ext .set .mdl .mi .txt under <mod>/resource.
- Rewrites each one-string {tags "..."} with two or more words and at least one "-" word into one string per
  word, same order. A plain word that the same string removes again later is dropped (same net result):

| old (count on 2026-12-06)                 | new                                   |
|-------------------------------------------|---------------------------------------|
| {tags "-turret mantlet_gun"}         196  | {tags "-turret" "mantlet_gun"}        |
| {tags "turret -turret mantlet_gun"}   32  | {tags "-turret" "mantlet_gun"}        |
| {tags "-turret mantlet mantlet_gun"}  23  | {tags "-turret" "mantlet" "mantlet_gun"} |

- One dated ";" comment line per file, above the first changed line (same indent and line ending).
- Reports, does not change: lone one-word removals such as {tags "-body"} (ju-52.def:53,
  ju-52_single.def:53; one string, so they remove nothing either; a fix needs a second string, owner call),
  and multi-string blocks with a space inside a string.
- Byte safe: latin1 in and out (cp1251 bytes kept), each line keeps its own line ending; stops a file with an
  ALERT when the line count drifts.

## Run

    node mantlettags.js                       dry run, counts per form
    node mantlettags.js --write               write
    node mantlettags.js --list out.txt        also list files (path, blocks, comment or not)
    node mantlettags.js --root <mod tree>     another tree (default E:/RobZ Realism/robz realism mod 1.31.0)

## 2026-12-06 run

245 files, 251 blocks, all CRLF, all with the comment. Checked against git HEAD: only the tags lines and the one
comment line differ, line endings unchanged (E:/arsenal-tmp/wave23/mantletfix/verify.js). Census with the
engine rule after the run: 258 mantlet_gun volumes, 0 still tagged turret. Not run in the game [T].
