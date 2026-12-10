# Armour sheet review page

`../review.html` is a one-file page for checking the armour sheets in `../current/` by eye. It shows each sheet,
walks through the tick list for that kind of vehicle plus a shape list for every sheet, takes notes and
feedback, and saves one file the reviewer sends back. It runs from the folder with a double-click: no server,
no install, no network. Nothing is sent anywhere; no analytics.

## For a reviewer

1. Unzip the folder anywhere. Keep `review.html`, `review-data/`, `current/` and `review-guide/` together.
2. Double-click `review.html`. Type a name or handle (optional) and tick the folders you take.
3. Per sheet: answer each check OK, Problem or Not sure. Problem and Not sure open a note: part, view, what you
   see, what you expected, source. Add sheet feedback, how sure, and severity. "?" shows the help text.
4. Keys: j / k or arrows move, 1 / 2 / 3 set the answer, ? help, n next sheet not done, + / - zoom.
5. Compare shows a sheet of the same family or folder beside this one, for variant checks.
6. Answers are kept in the browser as you go. If the page says it cannot keep them, save a file often.
7. Press "Save file to send back": `armour-review-<name>-<date>.json` lands in your downloads. Send that file.
   "Save as text" gives the same as a findings table (`.md`, columns of `review-guide/findings-template.md`).
8. On another PC: "Load a saved file" merges a saved file in (sheets in the file replace the same sheets).

## For the maintainer

- `sheets.js` is generated. After the sheets change, run `node build-sheets.js` (re-runnable). It reads
  `../current/<folder>/*.png` and `../current/INDEX.md` and guesses the kind of each sheet from the folder and
  name. A reviewer can change the checklist of one sheet in the page when the guess is wrong.
- `checks.js` is edited by hand: one list per kind, plus `shape`, `readSheet` (ten lines) and `glossary`.
  Each check has `id`, `q`, `help`, `src`. Never reuse an id; saved files refer to it.
- `node test.js` checks: every picture exists, every kind has a list, ids unique, the page has no http(s)
  URL and no fetch, and its script parses.

## What the saved file holds

JSON, `format: "armour-sheet-review"`, `formatVersion: 1`: reviewer (optional name), date, savedAt, page and
checks version, folders taken, counts (total, done, in progress, not started, with findings, Problem and
Not sure answers), general feedback, and per sheet touched (key = picture path): name, folder, kind,
state, answers (per check id: state, question, note with part, view, seen, expected, source), feedback,
sure, severity. Sheets never touched are left out.
