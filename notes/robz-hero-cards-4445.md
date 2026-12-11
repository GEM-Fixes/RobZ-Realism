# RobZ Realism 1.31.0: hero cards only in 1944-45 (part 1: 1941, 1942, 1943 done)

Date: 2026-12-11. Owner order: "Also remove hero cards from non 44 to 45".
Coordinator decision: do the part that is certain under every reading now (1941, 1942, 1943 presets);
hold the 1944 and 1945 presets for the owner (open question at the end).
Tags: [V] read from the files and recounted by script; buy panel in a running game is [T] (not run in game).
Scripts: E:\arsenal-tmp\wave28\HERO\ (scan.js count per line, merge.js count with same-name merge,
edit.js the change, verify.js byte compare with the backups).

## 1. What a hero card is in the files

- A buy card whose button is hero: `b(hero)` or `button(hero)` on the card line (one line per card).
  The preset hero budget (`{hero {resource {start 20}} {buttons "hero"}}`) pays these in hero points (SP);
  the card `cost(N)` is the SP price. 251 such lines in resource\set\multiplayer\units\ (army folders).
- What a preset shows = the year list it applies AND the unitset tag filter of the preset
  (a card passes if it carries any listed tag; modweb mission/mp-preset:5 [V]):

| Preset (games\presets_*.inc) | List applied     | unitset tags |
|------------------------------|------------------|--------------|
| 1941                         | units_41.set     | 41           |
| 1942                         | units_42.set     | 42           |
| 1943                         | units_43.set     | 43           |
| 1944                         | units_44-45.set  | 44           |
| 1944-45                      | units_44-45.set  | 44, 45, sf   |
| 1945                         | units_45.set     | 45           |

  There is no 1940 preset. presets_test.inc and frontline.set also use the 44-45 list with 44|45|sf.
- Several card files are read by more than one list (axis_minor\vehicles.set and jap\vehicles_all.set by all
  five; usa\vehicles_43-45.set and rus_guard\vehicles_43-45.set by 43, 44-45, 45; eng\vehicles_43-44.set by
  43 and 44-45), so a hero card there can only leave one preset by its tags, not by removing the line.

## 2. Hero cards a player can buy, per army and preset (before -> after)

| Army       | 1941   | 1942   | 1943   | 1944     | 1944-45   | 1945      |
|------------|--------|--------|--------|----------|-----------|-----------|
| axis_minor | 0 -> 0 | 0 -> 0 | 2 -> 0 | 10 -> 10 | 10 -> 10  | 9 -> 9    |
| eng        | 2 -> 0 | 2 -> 0 | 4 -> 0 | 18 -> 18 | 18 -> 18  | 10 -> 10  |
| ger        | 2 -> 0 | 4 -> 0 | 7 -> 0 | 15 -> 15 | 15 -> 15  | 10 -> 10  |
| ger2       | 0 -> 0 | 0 -> 0 | 0 -> 0 | 13 -> 13 | 14 -> 14  | 14 -> 14  |
| ger_ss     | 4 -> 0 | 5 -> 0 | 6 -> 0 | 14 -> 14 | 14 -> 14  | 12 -> 12  |
| jap        | 0 -> 0 | 2 -> 0 | 4 -> 0 | 47 -> 47 | 47 -> 47  | 47 -> 47  |
| rus        | 3 -> 0 | 3 -> 0 | 6 -> 0 | 13 -> 13 | 14 -> 14  | 13 -> 13  |
| rus_guard  | 0 -> 0 | 0 -> 0 | 1 -> 0 | 12 -> 12 | 13 -> 13  | 12 -> 12  |
| usa        | 0 -> 0 | 3 -> 0 | 8 -> 0 | 13 -> 13 | 16 -> 16  | 16 -> 16  |
| total      | 11 -> 0| 19 -> 0| 38 -> 0| 155 -> 155 | 161 -> 161 | 143 -> 143 |

## 3. Files changed (all under resource\set\multiplayer\units\), 68 lines

Hero card lines turned into comments (files only the 41 / 42 / 43 lists read), 49 lines:
  eng\vehicles_41.set 2, eng\vehicles_42.set 2, ger\vehicles_41.set 2, ger\vehicles_42.set 4,
  ger\vehicles_43.set 7, ger_ss\vehicles_41.set 4, ger_ss\vehicles_42.set 5, ger_ss\vehicles_43.set 8,
  rus\vehicles_41.set 3, rus\vehicles_42.set 3, rus\vehicles_43.set 6, usa\vehicles_42.set 3.
  Each line now reads `; 2026-12-11 owner: "Also remove hero cards from non 44 to 45". Was: <old line>`.
Year tags 41 / 42 / 43 taken off the hero card (files shared with the 44-45 or 45 lists), 19 lines:
  axis_minor\vehicles.set 2, jap\vehicles_all.set 4, eng\vehicles_43-44.set 4,
  rus_guard\vehicles_43-45.set 1, usa\vehicles_43-45.set 8.
  Each line keeps its card with the tags changed and ends with a comment holding the whole old line.
Not touched: files the 45 list reads (ger, ger_ss, eng vehicles_45; ger2; rus\vehicles_44-45), the
;{price ...} comment lines, games\ presets, sub-mod folders.

Checks: braces and parentheses balanced in all 17 files (same as before); line ends kept (CRLF); only the
68 logged lines differ from the backups; recount with same-name card merge gives the same table.

## 4. Cards that were only in other presets

None. Every hero card shown in 1941, 1942 or 1943 is also offered in 1944-45 (same name and army).
Two hero lines in ger_ss\vehicles_43.set had no 43 tag, so no preset showed them; they were commented out
with the rest of that file's hero lines: sturmpanzer_iv_stupa_early_hero(ger_ss), tiger_ace_hero(ger_ss).

## 5. How to undo

Copy the files back from E:\RobZ Realism\backups\herocards\resource\set\multiplayer\units\<same path>
over the mod tree (17 files; the backups are the files as they were before this change).
By hand: each changed line holds its old text after "Was: ".

## 6. Open owner question: 1944 and 1945 presets

The 1944 preset applies the same list as 1944-45 (units_44-45.set) and shows 155 hero cards; 1945 shows 143.
Should the 1944 preset keep its hero cards, and should the 1945 preset lose them?
Proposal (units files only, held): on hero cards swap the year tags 44 / 45 for the tag "sf". No unit uses
"sf" today and only the 1944-45, test and frontline presets accept it, so 1944-45 keeps 161 while 1944 and
1945 drop to 0 (or swap only 45 to keep the 1944 preset). Risk: tools and price charts that read year tags
from cards would see "sf". The other way is the hero budget in games\presets_44.inc / presets_45.inc
(another owner of those files).

## 7. New since 1.30.10 (owner 2026-12-11: "Keep in all 3 lists. Any added since 1.30.10 should not be in")

Reading [I]: hero cards stay in the 1944, 1944-45 and 1945 presets; a hero card that did not exist in 1.30.10
must be offered by no preset. Result: no clearly new hero card found, so no game file was changed.
Scripts: E:\arsenal-tmp\wave28\HERO2\ (scan2.js lists hero lines in both versions incl. "Was:" lines,
match.js pairs them by name, else by content: vehicle and soldier ids with counts + group, pairs.js / vis.js
year tags and presets). 1.30.10 read from its gamelogic.pak (zip, tools/lib/pak.js), never written.

- 1.30.10: 159 live hero card lines, 159 names, one preset only (1944-45, unitset 44|45|sf, units_44-45.set).
  4 more hero lines there were already comments (toldi1_rocket, heronew3_eng, 25_lb_smoke_8x3, m8drop).
- 1.31.0: 251 hero lines (202 live, 49 commented by part 1), 161 names.
- Same name: 9. Renamed, same soldiers / vehicles / counts and same group: 142 (for example
  hero_ss_sniper -> veteran_sniper_hero, tiger_ace -> tiger_ace_hero, banzai_N -> banzai_N_hero) [V].
- Renamed with a content fix logged on the line (2026-11-29 cardfix, owner words in the comment), kept as old [V]:
  paratrooper_platoon_hero(eng) <- hero_eng_para, sturmkampfgruppe_hero(ger) <- hero7_ger,
  volksgrenadier_sturm_platoon_hero(ger) <- hero_ger_volks, beutepanzer_t_34_85_hero(ger2) <- hero8_ost,
  at_riflegrenade_squad_hero(jap) <- hero1_jap, elite_200mm_rocket_hero(jap) <- hero7_jap,
  ptr_anti_tank_detachment_hero(rus) <- hero_rus_at_squad, veteran_m4a3e2_76_w_jumbo_hero(usa) <- hero8_usa.
- Every 1.30.10 hero card has a 1.31.0 partner; 1.31.0 has 2 names more.
- Doubtful, NOT removed (owner to decide): isu_122_hero_44(rus) and elite_is_2_hero_44(rus_guard).
  Both are the 1944 half of an old card split by year on 2026-11-29 (rounds audit X10: BR-471 in 1944,
  BR-471B from 1945, cost one SP lower). Old hero_rus_isu152 / hero_guard_is2 were 44 45; their 1.31.0
  partners isu_122_hero / elite_is_2_hero are now 1945 only. Removing the _44 cards would leave the 1944
  preset without the ISU-122 and IS-2 elite hero cards that 1.30.10 offered in its 1944-45 preset.
  Files: rus\vehicles_44-45.set:149, rus_guard\vehicles_43-45.set:131.
- Old cards whose year availability was widened (not changed): 10 ger cards were t(44) in 1.30.10, now 44 45,
  so the 1945 preset shows them: two_flak_18_artillery_guns_hero (also tag 40), sturmkampfgruppe_hero,
  goliath_hero, marder_iii_ausf_m_hero, stuh_42_hero, pak_44_w_sdkfz_8_hero, veteran_tiger_hero,
  dual_pzkpfw_ivh_hero, veteran_panther_hero, sturmtiger_hero. Several rus cards gained tag 43, but no
  preset shows them in 1943 now (part 1).
- Hero cards per preset are unchanged by this part: 1941 0, 1942 0, 1943 0, 1944 155, 1944-45 161, 1945 143
  (army table in section 2). If the owner says the two _44 cards go: 1944 155 -> 153, 1944-45 161 -> 159.
- Nothing run in game; check.js not rerun at this point (no file changed).
- Owner 2026-12-11: "Take out the split cards with the lesser shells for now". Done: isu_122_hero_44(rus)
  (rus\vehicles_44-45.set:149) and elite_is_2_hero_44(rus_guard) (rus_guard\vehicles_43-45.set:131) are now
  comment lines `; 2026-12-11 owner: "...": 1944 half of the year split, taken out. Was: <old line>`.
  Their 1945 partners isu_122_hero / elite_is_2_hero are unchanged (tags 45 only). Script edit2.js,
  backups in E:\RobZ Realism\backups\herocards2\resource\set\multiplayer\units\ (2 files).
  Checks: only the 2 logged lines differ, CRLF kept, braces/parens 0/0 before and after [V].
- Hero cards per preset now: 1941 0, 1942 0, 1943 0, 1944 153, 1944-45 159, 1945 143
  (rus 12 / 13 / 13 and rus_guard 11 / 12 / 12 for 1944 / 1944-45 / 1945; other armies as section 2).
- No ISU-122 or IS-2 hero card is left in the 1944 preset (both are 1945 only now). Not hero, same X10 split,
  not changed: is2_44, isu122_44 (rus\vehicles_44-45.set:111, 119), is2_guard_44, isu122_guard_44
  (rus_guard\vehicles_43-45.set:89, 97). Older lesser-shell year copies, not hero: kv1_42, kv1s_42
  (rus\vehicles_42.set:80, 81; audit X9), m30_1938_41 (rus\vehicles_41.set:41, vehicles_42.set:46; X11).
- check.js: before 994 findings (5 crash), after 992 (3 crash). The 2 gone (lcvp.mdl BLOCK_UNCLOSED,
  bt7a.def MACRO_UNDEFINED) are entity files changed by another worker meanwhile, not by this edit.
  Nothing run in game.
