# Buy lists and card texts

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: groups A, B, C, D, G and S are BUILT 2026-12-22, not run in the game** (N-850).
Not applied, on the owner's word: E1, E2 and F.

M = `E:/RobZ Realism/robz realism mod 1.31.0`. Nothing was changed, compiled or run in the game.
**Line edits: `cards-edits.tsv`** (group, path from the repo root, line, old line, new line).
- Every old line was compared again by script with the mod as it is now (with the L/48 names built): all rows match at the line given.
- Groups G rows that are built already and group H (Ha-Go trial) are taken out.
- Old and new line are JSON strings: `\t` is a real tab, `\"` is a quote. Files are CRLF.
- Line numbers are from before any edit. Do the .tsv rows first, then the inserts below.
- Groups G and S change text lines: put a dated comment with the old value on its own line above (from the bottom of the file up).

| Item | Verdict | Do |
|---|---|---|
| A Axis minor cards missing in 1945 | real | group A, 48 rows |
| B German mortars overwritten | real | group B, 7 rows |
| C Karl overwritten | real | group C, 1 row + 3 extras |
| D American M4A3M overwritten | real | group D, 1 row (corrected) + 2 extras |
| E IS-2 / ISU-122 missing in 1945 | switched off by the owner on purpose | **nothing** (owner 2026-12-22: do not bring them back) |
| F Five commented axis minor units | already off in 1.30.10 | **nothing** (the yardstick is 1.30.10, owner 2026-12-22) |
| Ha-Go side armour | plate is right, the track box was too solid | nothing here: the hollow track volumes (built 2026-12-22) replace the trial |
| Panzer IV 133 v StuG III 135 | not an issue | names BUILT 2026-12-22; the figure slips are left: group G |
| SS Fallschirmjager card | card is right | text slips: group S, 3 rows |

Do not apply E1, E2 or F (owner 2026-12-22). Their rows stay in the table only as a record.

## A. Axis minor in 1945

Cause confirmed. The 1945 preset shows only cards with the tag 45. 46 of the 102 cards (all trucks, most guns, all armour) have only 44.
My own count of visible cards:

| | 41 | 42 | 43 | 44 | 45 | 44-45 |
|---|---|---|---|---|---|---|
| RobZ 1.30.10 | 4 | 7 | 9 | 102 | 56 | 102 |
| now | 4 | 7 | 7 | 102 | 56 | 102 |
| after A to C | 2 | 4 | 4 | 102 | 102 | 102 |

Looked for a second cause and found none in the as2 code: the buy panel shows every card of a category (no pages, no limit), and a missing picture or text never hides a card.
Two open points:
- 1.30.10 had the same gap. If the user means an older version (1.28.6), it is not on this PC and was not compared.
- A sub-mod that changes the interface could hide cards. Not proven.

## B. German mortars

Two cards with one name are one card. The axis minor card is read later and overwrites the German one, so the German mortar gets a Romanian crew in 1941-43 and 1945.
The fix uses the names already used in 1944. Their texts and pictures exist.

## C. Karl

Same fault: the German Karl becomes a 12 point hero card with an axis minor crew. After the row, also:

1. `M/localization/desc/mod/hero/axis_minor.inc`, insert after line 24:
```
; 2026-12-22 card karlthor of axis_minor renamed to karlthor_hero(axis_minor)
{"karlthor_hero(axis_minor)" "Karl Gerat 'Thor'"}
```
2. `M/localization/info/mod/hero/axis_minor.inc` line 37. Change only the key, keep the rest of the line:
```
old start:  {"karlthor" "Karl-Ger
new start:  {"karlthor_hero(axis_minor)" "Karl-Ger
```
The German card keeps its own info text (it reads the vehicle text).
3. New file `M/resource/interface/scene/unit_icon/karlthor_hero(axis_minor).ebm`:
```
{bitmap
	{frame "karlthor_00.tga"}
	{frame "karlthor_01.tga"}
	{frame "karlthor_02.tga"}
	{frame "karlthor_03.tga"}
}
```

## D. M4A3M mine roller

Same fault: the American card has a British crew in 1943, 1944 and 44-45.
Correction: use the existing macro `unit_tank_info_sided`. It gives the same crew and also sets the info text, so the extra info line of the first report is **not** needed. After the row, also:

1. `M/localization/desc/mod/squad/unlisted.inc`, insert after line 41:
```
; 2026-12-22 British M4A3M card, own name
{"m4a3m_eng_single(eng)" "M4A3M"}
```
2. New file `M/resource/interface/scene/unit_icon/m4a3m_eng_single(eng).ebm`:
```
{bitmap
	{frame "m4a3m_eng_single_00.tga"}
	{frame "m4a3m_eng_single_01.tga"}
	{frame "m4a3m_eng_single_02.tga"}
	{frame "m4a3m_eng_single_03.tga"}
}
```

## E. IS-2 and ISU-122

Cause confirmed. Commit 7477b3666 (2026-12-13, "small fixes") put a `;` in front of the four 1945 cards (USSR and Guards). The commit text does not say why.
Four bot entries ask for these cards: `bot.data.lua` lines 457, 460, 586 and 588. The first report missed 588.

Correction: the first report bases its 8 edits on the owner's words "Take out the split cards with the lesser shells for now". Those words were applied to the two **hero** cards. The note lists these four as "not hero, not changed". So the ruling does not cover them.

- **E1 (default, 4 rows):** only make the four lines active again. 1944 keeps BR-471, 1945 has BR-471B, as it was before the commit. The 44-45 preset shows both versions.
- **E2 (owner choice, 8 rows):** one card per tank with BR-471B in 1944 and 1945. No double cards, but 1944 gets the later shell.

## F. Five units that are only comment lines

Solothurn (Hungary), 44M Buzoganyveto, L3/35, L3/35c and the Finnish T-34 (`t34_3_fin`). Files, crews, texts and pictures exist. They were off in 1.30.10 too. Prices are the old ones: run the price tool first. Leave out `toldi1_rocket` (line 148): its crew name has a typing error.

Optional picture for the `botond` card, which shows the empty picture now. New file `M/resource/interface/scene/unit_icon/botond.ebm`:
```
{bitmap
	{frame "botond2_00.tga"}
	{frame "botond2_01.tga"}
	{frame "botond2_02.tga"}
	{frame "botond2_03.tga"}
}
```

## Ha-Go side armour

The plate is right: 12 mm, as on the real tank. Do not change it.
What stops rounds is the track box in front of the lower hull. It counts as 15 mm (an owner decision), so a round needs 27 mm in all. A .50 AP round has 23 mm at close range.

The track box is now shaped after the drawn track (built 2026-12-22, see CHANGES.md), so a round between the wheels meets the 12 mm plate alone.
The trial with a lower box (group H of the first draft) is not needed any more.

## Panzer IV 133 and StuG III 135

Two different barrels: L/43 = 133, L/48 = 135. Panzer IV H/J and StuG III G both read 135. Panzer IV F2/G and StuG III F both read 133.
The names are built. Group G has the figures that are left, texts only. All new figures were checked against the gun files:
- L/43 ends at 85, not 84. "L/48" is added to the StuK 40 and PaK 39 names.
- 88 mm Flak 41: 250 m, 212 - 146 mm, 980 m/s. Flak 36 veteran: 240 m. ZiS-3: 91 - 48 mm.

## SS Fallschirmjager card

The card, its years, squad and price are right. The skills come from the owner's sheet.
Group S corrects two info texts (two leaders, not four; only four men start at rank 5) and one comment.
The squad has the MG 34, while the Luftwaffe para MG breed has the MG 42. Both are historical, so it stays unless the owner wants the change. That would also need a new price.

## Test in the game

1. Preset 1945, axis minor: trucks, guns and tanks show. Buy a Turan and the Karl.
2. Preset 1945, Germany: German mortar crew, Karl costs 1600 MP, no Karl under heroes.
3. Preset 1945, USSR and Guards: IS-2 and ISU-122 do not show (as the owner wants).
4. Preset 44-45, USA and Britain: M4A3M has the right crew, name, picture and info text.

## Engine

No engine change is needed. Useful later: a log warning in `loadUnits` (mp_unit.cpp:249-312) when a second block sets the content of a card that belongs to another army.
A "coverage" value for track boxes would need its own keyword under `as64/` only, and a fixed hash of the hit point, not a free random number, to keep multiplayer in step.

## Questions for the owner

1. Which preset, and which older RobZ version, does the user compare with?
2. E: answered 2026-12-22, the cards stay off.
3. F: answered 2026-12-22, compare with 1.30.10 only; the five were off there too.
