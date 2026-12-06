#!/usr/bin/env node
// =====================================================================================================================
// vehloads.js : historical on-board loads of vehicles (job vehloads, wave 23, 2026-12-05)
//
// Owner, 2026-12-05: "Use historical loads for the vehicles."
// Follow-up to build/axisminorammo/axisminorammo.js (job axisminorammo).
//
// Usage:   node vehloads.js            print the table: was / now per unit, checks (read only)
//          node vehloads.js --apply    write the rows into the defs (byte safe, re-runnable: a line already at its
//                                      target is skipped), then print the table again
//          node vehloads.js --state u1,u2   print box, loaded rounds and on-board total of the named units (read only)
// Exit:    0 OK; 1 a check failed (anchor not found once, item does not resolve or does not fit the gun, box overflow,
//          on-board total not the target, brace balance or line ends changed).
//
// Counting rule (read from the mod, notes/robz-vehicle-loads.md):
//   on board = rounds in the inventory box + rounds loaded in the vehicle weapons at spawn. A weapon line
//   {weapon "x" filling "tags" N} loads N; {weapon "x" filled} loads the magazine of x ({filling "tags" N} of its
//   stuff file). German defs already follow it: Tiger E box 91 + 1 in the gun = 92, Pz IV H 86 + 1 = 87.
//   Spare machine guns carried as box items ({item "mg42" filled}) are not counted.
//   Targets below are ON-BOARD counts per item; the script takes the loaded rounds off the item they load.
// Rules:   historical stowage of the variant [H] (sources in notes/robz-vehicle-loads.md and
//          notes/robz-axis-minor-ammo.md); split = present proportions when the source gives only a total.
//          Special rounds (APCR, HVAP, HEAT, incendiary, WP) keep their count; none is added; AP / HE (and smoke
//          where carried) take the difference. Towed guns are not touched. No stowage-type factor.
// Tags:    [H] historical source, [W] War Thunder wiki (last resort), [E] estimate, [I] inferred, [T] not run in
//          the game (every row), [G] base Gates of Hell def, [M] MACE GoH mod (both read only, figures only).
// vehloads2 (2026-12-05, rows with own: 2), owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH
//          and mace for the other ammo loads you did not find a source on. Otherwise make an educated guess."
//          German MG totals (MG rows, AP belt 40 % of the on-board total), brummbar gun round (wfix), the {Weapon ...}
//          line of np_sdkfz234_3 (weapon keys read case blind), loads with no source in job vehloads.
//          Changed files get a "(vehloads2 header)" comment line with the owner quote; changed lines a short tag.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');

const ROOT  = path.resolve(__dirname, '../..');
const MODR  = 'robz realism mod 1.31.0/resource';
const MOD   = path.join(ROOT, MODR);
const VEH   = MOD + '/entity/-vehicle/';
const BASEX = 'E:/arsenal-tmp/rounds/axis/base';           // base game set/stuff extract (read only)
const APPLY = process.argv.includes('--apply');
const OWNER = 'Use historical loads for the vehicles.';
const TAG   = '2026-12-05 vehloads, owner: "' + OWNER + '"';
// job vehloads2 (rows with own: 2): German MG ammunition, the two defects, loads with no source so far
const OWNER2 = 'For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other ammo loads you '
  + 'did not find a source on. Otherwise make an educated guess.';
const TAG2  = '2026-12-05 vehloads2, owner: "' + OWNER2 + '"';
const TAG2S = '2026-12-05 vehloads2';                              // line tag in a file that carries the vehloads2 header
const AP_SHARE = 0.4;   // MG AP belt share of the on-board total, owner rule 2026-12-04 ([H2] D5 9. Pz.Div. 1941-42, 40 %)

// ---- rows -------------------------------------------------------------------------------------------------------------
// u = unit(s); def = def path under entity/-vehicle; tot = on-board main-gun total; t = on-board count per item
// (exact item text of the def); mg = on-board machine-gun total; m = on-board count per MG item; add = MG items
// to add after the first MG item line; why = basis (one line, goes into the header comment).
const ROWS = [
  // ---------------- Axis minor: unsure rows of job axisminorammo ----------------
  { u: 'turan3', def: 'tank_medium/turan3/turan3.def', tot: 52, mg: 1800,
    t: { 'ammo bullet75_hun ap': 31, 'ammo bullet75_hun fg': 16, 'ammo bullet75_hun apcr': 5 },
    m: { 'ammo gabauer_belt': 1800 },
    why: 'prototype, no designed stowage found: [E] nearest production relative Turan II 52 rounds, MG 1800 (QMS)' },
  { u: 'turan3_vet', def: 'tank_medium/turan3/turan3_vet.def', tot: 52, mg: 1800,
    t: { 'ammo bullet75_hun ap': 31, 'ammo bullet75_hun fg': 16, 'ammo bullet75_hun apcr': 5 },
    m: { 'ammo gabauer_belt': 1800 }, why: 'as turan3' },
  { u: 'zrinyi1', def: 'tank_medium/zrinyi1/zrinyi1.def', tot: 52,
    t: { 'ammo bullet75_hun ap': 31, 'ammo bullet75_hun fg': 16, 'ammo bullet75_hun apcr': 5 },
    why: 'prototype, no designed stowage found: [E] nearest production relative Zrinyi II 52 rounds (Wikipedia)' },
  // ---------------- Axis minor: on-board count (box + loaded) of the axisminorammo fixes ----------------
  { u: 'csaba39m', def: 'btr/csaba39m/csaba39m.def', tot: 200, mg: 3000,
    t: { 'ammo bullet20_hun zenite': 120, 'ammo bullet20_hun zenite fg': 80 }, m: { 'ammo gabauer_belt': 3000 },
    why: '[H] Wikipedia 39M Csaba 200 rounds of 20 mm, 3000 of 8 mm (QMS 200 / 8000); box + 4 in the gun' },
  { u: 'panhard_rom', def: 'btr/panhard_rom/panhard_rom.def', tot: 150, mg: 3750,
    t: { 'bullet25_fra ap': 90, 'bullet25_fra fg': 60 }, m: { 'ammo reibel_belt': 2250, 'ammo reibel_belt ap': 1500 },
    add: { 'ammo reibel_belt ap': 1 },
    why: '[H] Wikipedia Panhard 178: 150 rounds of 25 mm, 3750 of 7.5 mm of which 1500 AP' },
  { u: 'ab41', def: 'btr/ab41/ab41.def', tot: 456, mg: 1992,
    t: { 'bullet20_ita zenite': 228, 'bullet20_ita zenite fg': 228 },
    m: { 'ammo bredam38_belt': 1920, 'ammo bredam38_belt ap': 72 },
    why: '[H] Wikipedia, Comando Supremo AB 41: 456 rounds of 20 mm, 1992 of 8 mm; AP belt kept at 72' },
  { u: 'nimrod', def: 'tank_light/nimrod/nimrod.def', tot: 640,
    t: { 'bullet40_hun zenite': 320, 'bullet40_hun zenite fg': 320 },
    why: '[H] 640 = 160 clips of 4 (Bonhardt 2019 via Wikipedia; hu.wikipedia 160 four-round clips); 160 elsewhere = clips' },
  { u: 'm1139', def: 'tank_medium/m1139/m1139.def', tot: 84, mg: 2808,
    t: { 'bullet37_ita ap': 42, 'bullet37_ita fg': 42 }, m: { 'ammo bredam38_belt': 2664, 'ammo bredam38_belt ap': 144 },
    why: '[H] Wikipedia M11/39: 84 rounds of 37 mm, 2808 of 8 mm' },
  { u: 'm7518', def: 'tank_medium/m7518/m7518.def', tot: 44, mg: 1108,
    t: { 'bullet75_ita ap': 14, 'bullet75_ita cu': 5, 'bullet75_ita fg': 25 },
    m: { 'ammo bredam38_belt': 1060, 'ammo bredam38_belt ap': 48 },
    why: '[H] Wikipedia Semovente 75/18: 44 rounds, 1108 of 8 mm' },
  { u: 'bt42', def: 'tank_light/bt42/bt42.def', tot: 50,
    t: { 'ammo bullet114_fin fg': 47, 'ammo bullet114_fin heat': 3 },
    why: '[H] BT-42 manual (Parola museum, via Wikipedia): 50 rounds' },
  { u: 'toldi1', def: 'tank_light/toldi1/toldi1.def', tot: 208, mg: 2400,
    t: { 'bullet20_hun zenite': 120, 'bullet20_hun zenite fg': 88 }, m: { 'ammo gabauer_belt': 2400 },
    why: '[H] Quartermaster Section, Tank Archives: 208 rounds of 20 mm, 2400 of 8 mm' },
  { u: 'toldi2', def: 'tank_light/toldi2/toldi2.def', tot: 55, mg: 3200,
    t: { 'bullet40_hun ap': 28, 'bullet40_hun fg': 27 }, m: { 'ammo gabauer_belt': 3200 },
    why: '[H] Quartermaster Section Toldi IIA: 55 rounds of 40 mm, 3200 of 8 mm (War Thunder 55 [W] agrees)' },
  { u: 'zrinyi2', def: 'tank_medium/zrinyi2/zrinyi2.def', tot: 52,
    t: { 'bullet105_hun fg': 46, 'bullet105_hun heat': 6 },
    why: '[H] Wikipedia 43M Zrinyi: Zrinyi II 52 rounds' },
  { u: 'turan1', def: 'tank_medium/turan1/turan1.def', tot: 101, mg: 3000,
    t: { 'bullet40_hun ap': 52, 'bullet40_hun fg': 49 }, m: { 'ammo gabauer_belt': 3000 },
    why: '[H] Quartermaster Section and AFV table 1941: Turan I 101 rounds of 40 mm, 3000 of 8 mm' },
  { u: 'turan2', def: 'tank_medium/turan2/turan2.def', tot: 52, mg: 1800,
    t: { 'ammo bullet75_hun ap': 26, 'ammo bullet75_hun fg': 26 }, m: { 'ammo gabauer_belt': 1800 },
    why: '[H] Probst, AFV News 1977: 52 rounds (QMS 56); MG 1800 (Quartermaster Section, OnWar)' },
  { u: 'panther5g_hungarian', def: 'tank_medium/pz5g_veteran/panther5g_hungarian.def', tot: 82,
    t: { 'ammo bullet75 gerl apcbc': 37, 'ammo bullet75 gerl fg': 41, 'ammo bullet75 gerl apcr': 4 },
    why: '[H] Panther G 82 rounds (48 turret side + 27 hull + 4 sponson + 3 under the turntable, Wikipedia)' },
  { u: 'tacam_t60', def: 'tank_light/tacam_t60/tacam_t60.def', tot: 44,
    t: { 'bullet76 rus br350b': 13, 'bullet76 rus fg': 31 }, why: '[H] Wikipedia TACAM T-60: 44 rounds' },
  { u: 'tacam_r2', def: 'tank_light/tacam_r2/tacam_r2.def', tot: 30,
    t: { 'bullet76 rus br350b': 9, 'bullet76 rus fg': 21 }, why: '[H] Wikipedia TACAM R-2: 30 rounds, 21 HE and 9 AP' },
  { u: 'm9053', def: 'tank_medium/m9053/m9053.def', tot: 8, t: { 'bullet90_ita ap': 6, 'bullet90_ita fg': 2 },
    why: '[H] Wikipedia Semovente 90/53: 8 rounds on board' },
  { u: 'm9053_vet', def: 'tank_medium/m9053/m9053_vet.def', tot: 8, t: { 'bullet90_ita ap': 6, 'bullet90_ita fg': 2 },
    why: 'as m9053' },
  // ---------------- German vehicles named in the report ----------------
  { u: 'pz2f', def: 'tank_light/pz2f/pz2f.def', tot: 180,
    t: { 'ammo bullet20 ger zenite ap': 60, 'ammo bullet20 ger zenite apcr': 60, 'ammo bullet20 ger zenite fg': 60 },
    why: '[H] Pz II with the 2 cm KwK 30: 180 rounds (Wikipedia Panzer II; Jentz); was 380 + 10 in the gun' },
  { u: 'sdkfz222', def: 'btr/sdkfz222/sdkfz222.def', tot: 180,
    t: { 'ammo bullet20 ger zenite ap': 70, 'ammo bullet20 ger zenite apcr': 40, 'ammo bullet20 ger zenite fg': 70 },
    why: '[H] Sd.Kfz. 222: 18 ten-round magazines = 180 (historyofwar.org; War Thunder 180 [W])' },
  // ---------------- German sweep: clear misses ----------------
  { u: 'pz2l', def: 'tank_light/pz2l/pz2l.def', tot: 330,
    t: { 'ammo bullet20 ger zenite ap': 135, 'ammo bullet20 ger zenite apcr': 60, 'ammo bullet20 ger zenite fg': 135 },
    why: '[H] Luchs: 330 rounds of 20 mm, 2250 of 7.92 mm (Wikipedia Panzer II after militaryfactory)' },
  { u: 'np_sdkfz231', def: 'btr/np_sdkfz231/np_sdkfz231.def', tot: 200,
    t: { 'ammo bullet20 ger zenite ap': 60, 'ammo bullet20 ger zenite apcr': 80, 'ammo bullet20 ger zenite fg': 60 },
    why: '[H] Sd.Kfz. 231 6-Rad: 200 rounds of 20 mm, 1500 of 7.92 mm (Quartermaster Section; WT forum 200)' },
  { u: 'np_sdkfz250_9', def: 'btr/np_sdkfz250_9/np_sdkfz250_9.def', tot: 230,
    t: { 'ammo bullet20 ger zenite ap': 75, 'ammo bullet20 ger zenite apcr': 80, 'ammo bullet20 ger zenite fg': 75 },
    why: '[H] Sd.Kfz. 250/9: 230 rounds, report Jan 1943 (Panzer Tracts 15-1 via forum); data sheet Jan 1944 100' },
  { u: 'pz3', def: 'tank_medium/pz3/pz3.def', tot: 84,
    t: { 'ammo bullet50 gerl apc': 40, 'ammo bullet50 gerl fg': 40, 'ammo bullet50 gerl apcr': 4 },
    why: '[H] Pz III with the 5 cm KwK 39 L/60 (J late, L, M): 84 rounds (de.wikipedia; panzerworld 85)' },
  { u: 'pz3_ger2', def: 'tank_medium/pz3/pz3_ger2.def', tot: 84,
    t: { 'ammo bullet50 gerl apc': 40, 'ammo bullet50 gerl fg': 40, 'ammo bullet50 gerl apcr': 4 }, why: 'as pz3' },
  { u: 'pz3_l', def: 'tank_medium/pz3/pz3_l.def', tot: 84,
    t: { 'ammo bullet50 gerl apc': 40, 'ammo bullet50 gerl fg': 40, 'ammo bullet50 gerl apcr': 4 }, why: 'as pz3' },
  { u: 'pz3_m', def: 'tank_medium/pz3n/pz3_m.def', tot: 84,
    t: { 'ammo bullet50 gerl apc': 40, 'ammo bullet50 gerl fg': 40, 'ammo bullet50 gerl apcr': 4 }, why: 'as pz3' },
  { u: 'pz3_m_ss', def: 'tank_medium/pz3n/pz3_m_ss.def', tot: 84,
    t: { 'ammo bullet50 gerl apc': 40, 'ammo bullet50 gerl fg': 40, 'ammo bullet50 gerl apcr': 4 }, why: 'as pz3' },
  { u: 'pz3e', def: 'tank_medium/pz3f/pz3e.def', tot: 125,
    t: { 'ammo bullet37 ger ap': 59, 'ammo bullet37 ger fg': 58, 'ammo bullet37 ger apcr': 8 },
    why: '[H] Pz III Ausf. E (3.7 cm): 125 rounds (de.wikipedia table; panzerworld 125)' },
  { u: 'pz3f', def: 'tank_medium/pz3f/pz3f.def', tot: 99,
    t: { 'ammo bullet50 ger apc': 47, 'ammo bullet50 ger fg': 47, 'ammo bullet50 ger apcr': 5 },
    why: '[H] Pz III with the 5 cm KwK 38 L/42: 99 rounds (de.wikipedia; panzerworld)' },
  { u: 'pz3j', def: 'tank_medium/pz3/pz3j.def', tot: 99,
    t: { 'ammo bullet50 ger apc': 47, 'ammo bullet50 ger fg': 48, 'ammo bullet50 ger apcr': 4 }, why: 'as pz3f' },
  { u: 'pzkpfw38t_b', def: 'tank_light/pzkpfw38t_b/pzkpfw38t_b.def', tot: 90,
    t: { 'ammo bullet37 ger apcbc': 36, 'ammo bullet37 ger fg': 44, 'ammo bullet37 ger apcr': 10 },
    why: '[H] Pz 38(t): 90 rounds of 37 mm (en and de.wikipedia, Tank Encyclopedia)' },
  { u: 'pz5a', def: 'tank_medium/pz5g/pz5a.def', tot: 79,
    t: { 'ammo bullet75 gerl apcbc': 35, 'ammo bullet75 gerl fg': 40, 'ammo bullet75 gerl apcr': 4 },
    why: '[H] Panther D and A: 79 rounds (36 turret side + 36 hull + 4 + 3, Wikipedia)' },
  { u: 'pz5d', def: 'tank_medium/pz5d/pz5d.def', tot: 79,
    t: { 'ammo bullet75 gerl apcbc': 35, 'ammo bullet75 gerl fg': 40, 'ammo bullet75 gerl apcr': 4 }, why: 'as pz5a' },
  { u: 'pz5g', def: 'tank_medium/pz5g/pz5g.def', tot: 82,
    t: { 'ammo bullet75 gerl apcbc': 37, 'ammo bullet75 gerl fg': 41, 'ammo bullet75 gerl apcr': 4 },
    why: '[H] Panther G: 82 rounds (48 turret side + 27 hull + 4 + 3, Wikipedia)' },
  { u: 'pz5g_ger2', def: 'tank_medium/pz5g/pz5g_ger2.def', tot: 82,
    t: { 'ammo bullet75 gerl apcbc': 37, 'ammo bullet75 gerl fg': 41, 'ammo bullet75 gerl apcr': 4 }, why: 'as pz5g' },
  { u: 'sdkfz182b', def: 'tank_heavy/sdkfz182b/sdkfz182b.def', tot: 80,
    t: { 'ammo bullet88 gerl apcbc': 39, 'ammo bullet88 gerl fg': 36, 'ammo bullet88 gerl heat': 5 },
    why: '[H] Tiger II early (Porsche) turret: 80 rounds (Jentz and Doyle 1993 via Wikipedia); model pz6bp' },
  { u: 'pz6bh_ace', def: 'tank_heavy/pz6bh_vet/pz6bh_ace.def', tot: 86,
    t: { 'ammo bullet88 gerl apcbc': 39, 'ammo bullet88 gerl fg': 38, 'ammo bullet88 gerl apcr': 4, 'ammo bullet88 gerl heat': 5 },
    why: '[H] Tiger II production turret: 86 rounds (Jentz and Doyle 1993 via Wikipedia)' },
  { u: 'pz6bh_vet', def: 'tank_heavy/pz6bh_vet/pz6bh_vet.def', tot: 86,
    t: { 'ammo bullet88 gerl apcbc': 40, 'ammo bullet88 gerl fg': 39, 'ammo bullet88 gerl apcr': 2, 'ammo bullet88 gerl heat': 5 },
    why: 'as pz6bh_ace' },
  { u: 'veteran_tiger', def: 'tank_heavy/veteran_tiger/veteran_tiger.def', tot: 92,
    t: { 'ammo bullet88 ger apcbc': 47, 'ammo bullet88 ger fg': 25, 'ammo bullet88 ger apcr': 10, 'ammo bullet88 ger heat': 10 },
    why: '[H] Tiger E: 92 rounds (as the German pz6e: box 91 + 1 in the gun); special rounds kept' },
  { u: 'hetzer', def: 'tank_medium/hetzer/hetzer.def', tot: 41,
    t: { 'bullet75 ger apcbc': 19, 'bullet75 ger fg': 13, 'bullet75 ger apcr': 4, 'bullet75 ger heatc': 5 },
    why: '[H] Jagdpanzer 38 Hetzer: 41 rounds, MG 1200 (Wikipedia); items in hetzer_body.inc' },
  { u: 'hetzer_ss', def: 'tank_medium/hetzer/hetzer_ss.def', tot: 41,
    t: { 'bullet75 ger apcbc': 19, 'bullet75 ger fg': 13, 'bullet75 ger apcr': 4, 'bullet75 ger heatc': 5 }, why: 'as hetzer' },
  { u: 'hetzer_ger2', def: 'tank_medium/hetzer_ger2/hetzer_ger2.def', tot: 41,
    t: { 'ammo bullet75 ger apcbc': 19, 'ammo bullet75 ger fg': 13, 'ammo bullet75 ger apcr': 4, 'ammo bullet75 ger heatc': 5 },
    why: 'as hetzer' },
  { u: 'jagdpanther', def: 'tank_medium/jagdpanther/jagdpanther.def', tot: 57,
    t: { 'bullet88 gerl apcbc': 25, 'bullet88 gerl fg': 23, 'bullet88 gerl apcr': 4, 'bullet88 gerl heat': 5 },
    why: '[H] Jagdpanther: 57 rounds, MG 600 (Wikipedia)' },
  { u: 'jagdpanther_ss', def: 'tank_medium/jagdpanther/jagdpanther_ss.def', tot: 57,
    t: { 'bullet88 gerl apcbc': 25, 'bullet88 gerl fg': 23, 'bullet88 gerl apcr': 4, 'bullet88 gerl heat': 5 }, why: 'as jagdpanther' },
  { u: 'jagdpanther_vet', def: 'tank_medium/jagdpanther/jagdpanther_vet.def', tot: 57,
    t: { 'ammo bullet88 gerl apcbc': 25, 'ammo bullet88 gerl fg': 22, 'ammo bullet88 gerl apcr': 5, 'ammo bullet88 gerl heat': 5 },
    why: 'as jagdpanther' },
  { u: 'nashorn', def: 'tank_medium/nashorn/nashorn.def', tot: 40,
    t: { 'ammo bullet88 gerl apcbc': 21, 'ammo bullet88 gerl fg': 15, 'ammo bullet88 gerl apcr': 4 },
    why: '[H] Nashorn: 40 rounds, 8 each side of the gun + 24 under the rear floor (tankhistoria; panzerworld 40)' },
  { u: 'nashorn_ss', def: 'tank_medium/nashorn/nashorn_ss.def', tot: 40,
    t: { 'ammo bullet88 gerl apcbc': 21, 'ammo bullet88 gerl fg': 15, 'ammo bullet88 gerl apcr': 4 }, why: 'as nashorn' },
  { u: 'nashorn_ger2', def: 'tank_medium/nashorn/nashorn_ger2.def', tot: 40,
    t: { 'ammo bullet88 gerl apcbc': 21, 'ammo bullet88 gerl fg': 15, 'ammo bullet88 gerl apcr': 4 }, why: 'as nashorn' },
  // vehloads2: the gun loaded "bullet150 ger fg" (the sFH 18 round) while the box holds the gers rounds of the
  // StuH 43; wfix makes the gun load the box round, so the box fg stays 27 and on board stays 38
  { u: 'brummbar', def: 'tank_heavy/brummbar/brummbar.def', tot: 38, own: 2,
    wfix: [{ from: 'filling "ammo bullet150 ger fg"', to: 'filling "ammo bullet150 gers fg"' }],
    t: { 'ammo bullet150 gers fg': 28, 'ammo bullet150 gers sm': 6, 'ammo bullet150 gers heat': 4 },
    why: '[H] Sturmpanzer IV Brummbaer: 38 rounds (Wikipedia Sturmpanzer); gun now loads the gers fg round of the box' },
  { u: 'brummbar_early', def: 'tank_medium/brummbar_early/brummbar_early.def', tot: 38, own: 2,
    wfix: [{ from: 'filling "ammo bullet150 ger fg"', to: 'filling "ammo bullet150 gers fg"' }],
    t: { 'ammo bullet150 gers fg': 28, 'ammo bullet150 gers sm': 6, 'ammo bullet150 gers heat': 4 }, why: 'as brummbar' },
  { u: 'kblitz', def: 'tank_medium/kblitz/kblitz.def', tot: 1200,
    t: { 'bullet30 ger zenite ap': 314, 'bullet30 ger zenite fg': 836, 'bullet30 ger zenite apcr': 50 },
    why: '[H] Kugelblitz: 1200 rounds of 30 mm in belts (valka.cz; War Thunder 1200 [W])' },
  { u: 'stug3e', def: 'tank_medium/stug3e/stug3e.def', tot: 50,
    t: { 'ammo bullet75 gers apc': 16, 'ammo bullet75 gers fg': 24, 'ammo bullet75 gers sm': 4, 'ammo bullet75 gers heat': 6 },
    why: '[H] StuG III Ausf. E: six more rounds, 50 in all (Jentz and Doyle via Wikipedia; A-D 44)' },
  { u: 'stug4g', def: 'tank_medium/stug4g/stug4g.def', tot: 63,
    t: { 'ammo bullet75 ger apcbc': 30, 'ammo bullet75 ger fg': 26, 'ammo bullet75 ger apcr': 2, 'ammo bullet75 ger heatc': 5 },
    why: '[H] StuG IV: 63 rounds, MG 600 (Wikipedia)' },
  { u: 'marder_3h', def: 'tank_light/marder_3h/marder_3h.def', tot: 38,
    t: { 'ammo bullet75 gerp apcbc': 20, 'ammo bullet75 gerp fg': 10, 'ammo bullet75 gerp apcr': 4, 'ammo bullet75 gerp heatb': 4 },
    why: '[H] Marder III Ausf. H: 38 rounds (Jentz and Doyle 2005 via Wikipedia)' },
  { u: 'sdkfz234', def: 'btr/sdkfz234/sdkfz234.def', tot: 55,
    t: { 'ammo bullet50 gerl apc': 28, 'ammo bullet50 gerl fg': 25, 'ammo bullet50 gerl apcr': 2 },
    why: '[H] Sd.Kfz. 234/2 Puma: 55 rounds (de.wikipedia Sd.Kfz. 234)' },
  { u: 'sdkfz234_ger2', def: 'btr/sdkfz234/sdkfz234_ger2.def', tot: 55,
    t: { 'ammo bullet50 gerl apc': 28, 'ammo bullet50 gerl fg': 25, 'ammo bullet50 gerl apcr': 2 }, why: 'as sdkfz234' },
  // vehloads2: the gun line is {Weapon ...} (capital W, read by the game, keys are case blind); the script missed it,
  // so on board was 51; box fg 40 -> 39
  { u: 'np_sdkfz234_3', def: 'btr/np_sdkfz234_3/np_sdkfz234_3.def', tot: 50, own: 2,
    t: { 'ammo bullet75 gers fg': 40, 'ammo bullet75 gers heatc': 10 },
    why: '[H] Sd.Kfz. 234/3: 50 rounds (de.wikipedia Sd.Kfz. 234); 1 of them loaded in the gun' },
  { u: 'sdkfz234_3', def: 'btr/sdkfz234_3/sdkfz234_3.def', tot: 50,
    t: { 'ammo bullet75 gers fg': 35, 'ammo bullet75 gers sm': 5, 'ammo bullet75 gers heatc': 10 }, why: 'as np_sdkfz234_3' },
  { u: 'np_sdkfz234_4', def: 'btr/np_sdkfz234_4/np_sdkfz234_4.def', tot: 36,
    t: { 'ammo bullet75 gerp apcbc': 21, 'ammo bullet75 gerp fg': 7, 'ammo bullet75 gerp apcr': 3, 'ammo bullet75 gerp heatc': 5 },
    why: '[H] Sd.Kfz. 234/4: 36 rounds (Jentz and Doyle; de.wikipedia 30 in two bins of 12 and 18)' },
  { u: 'sdkfz234_4', def: 'btr/sdkfz234_4/sdkfz234_4.def', tot: 36,
    t: { 'ammo bullet75 gerp apcbc': 21, 'ammo bullet75 gerp fg': 7, 'ammo bullet75 gerp apcr': 3, 'ammo bullet75 gerp heatc': 5 },
    why: 'as np_sdkfz234_4' },
  { u: 'wespe', def: 'tank_light/wespe/wespe.def', tot: 40,
    t: { 'ammo bullet105 ger fg': 29, 'ammo bullet105 ger sm': 7, 'ammo bullet105 ger heat': 4 },
    why: '[H] Wespe: 40 rounds (Wikipedia)' },
  { u: 'wespe_ger2', def: 'tank_light/wespe/wespe_ger2.def', tot: 40,
    t: { 'ammo bullet105 ger fg': 29, 'ammo bullet105 ger sm': 7, 'ammo bullet105 ger heat': 4 }, why: 'as wespe' },

  // =================== job vehloads2 (own: 2) ===================
  // ---------------- main-gun loads with no source in job vehloads ----------------
  // [G] base Gates of Hell def (GoH uses real figures: 12 of 14 checked German loads exact, none scaled),
  // [M] MACE GoH mod, [E] estimate from the nearest relative, [W] War Thunder wiki (last resort)
  { u: 'stug3f', def: 'tank_medium/stug3f/stug3f.def', tot: 44, own: 2,
    t: { 'ammo bullet75 ger apcbc': 20, 'ammo bullet75 ger fg': 17, 'ammo bullet75 ger apcr': 2, 'ammo bullet75 ger heatb': 5 },
    why: '[H] StuG III F 44 rounds (ww2db) [G] GoH stug3f 44; Quartermaster Section 54 disagrees' },
  { u: 'stug3f_8', def: 'tank_medium/stug3f_8/stug3f_8.def', tot: 44, own: 2,
    t: { 'ammo bullet75 ger apcbc': 20, 'ammo bullet75 ger fg': 17, 'ammo bullet75 ger apcr': 2, 'ammo bullet75 ger heatb': 5 },
    why: 'as stug3f' },
  { u: 'stuh42', def: 'tank_medium/stuh42/stuh42.def', tot: 36, own: 2,
    t: { 'bullet105 ger apc': 12, 'bullet105 ger fg': 14, 'bullet105 ger heat': 6, 'bullet105 ger sm': 4 },
    why: '[H] StuH 42: 36 rounds (Wikipedia) [G] GoH 36' },
  { u: 'stuh42_vet', def: 'tank_medium/stuh42/stuh42_vet.def', tot: 36, own: 2,
    t: { 'bullet105 ger apc': 12, 'bullet105 ger fg': 14, 'bullet105 ger heat': 6, 'bullet105 ger sm': 4 }, why: 'as stuh42' },
  { u: 'np_sdkfz234_1', def: 'btr/np_sdkfz234_1/np_sdkfz234_1.def', tot: 250, own: 2,
    t: { 'ammo bullet20 ger zenite ap': 87, 'ammo bullet20 ger zenite apcr': 80, 'ammo bullet20 ger zenite fg': 83 },
    why: '[H] Sd.Kfz. 234/1: 250 rounds of 20 mm (de.wikipedia) [G] GoH 250; en.wikipedia 480 disagrees' },
  { u: 'sdkfz234_1', def: 'btr/sdkfz234_1/sdkfz234_1.def', tot: 250, own: 2,
    t: { 'ammo bullet20 ger zenite ap': 87, 'ammo bullet20 ger zenite apcr': 80, 'ammo bullet20 ger zenite fg': 83 },
    why: 'as np_sdkfz234_1' },
  { u: 'np_sdkfz250_7', def: 'btr/np_sdkfz250_7/np_sdkfz250_7.def', tot: 42, own: 2,
    t: { 'ammo mortar81 ger fg': 42 }, why: '[H] Sd.Kfz. 250/7: 42 mortar bombs (Wikipedia Sd.Kfz. 250)' },
  { u: 'np_sdkfz250_10', def: 'btr/np_sdkfz250_11/np_sdkfz250_10.def', tot: 216, own: 2,
    t: { 'bullet37 ger ap': 108, 'bullet37 ger fg': 108 },
    why: '[H] Sd.Kfz. 250/10: 216 rounds of 37 mm (Gander, second hand via tank-afv and Battlefront)' },
  { u: 'np_sdkfz251_10', def: 'btr/np_sdkfz251_1/np_sdkfz251_10.def', tot: 168, own: 2,
    t: { 'bullet37 ger ap': 106, 'bullet37 ger apcr': 8, 'bullet37 ger fg': 54 },
    why: '[W] Sd.Kfz. 251/10: 168 rounds of 37 mm (War Thunder and forum, weak; no [G] or [M] def)' },
  { u: 'np_sdkfz251_17', def: 'btr/np_sdkfz251_17/np_sdkfz251_17.def', tot: 600, own: 2,
    t: { 'ammo bullet20 ger zenite ap': 278, 'ammo bullet20 ger zenite apcr': 80, 'ammo bullet20 ger zenite fg': 242 },
    why: '[H] Sd.Kfz. 251/17: 600 rounds of 20 mm (Panzer Tracts 15-3 via valka.cz) [G] GoH 610' },
  { u: 'np_sdkfz8_flak', def: 'btr/np_sdkfz8_flak/np_sdkfz8_flak.def', tot: 40, own: 2,
    t: { 'bullet88 ger apcbc': 16, 'bullet88 ger fg': 15, 'bullet88 ger apcr': 4, 'bullet88 ger heat': 5 },
    why: '[G] GoH Sd.Kfz. 8 with 8.8 cm Flak: 40 rounds (no historical figure found)' },
  { u: 'sdkfz8', def: 'btr/sdkfz8/sdkfz8.def', tot: 40, own: 2,
    t: { 'bullet88 ger apcbc': 16, 'bullet88 ger fg': 15, 'bullet88 ger apcr': 4, 'bullet88 ger heat': 5 }, why: 'as np_sdkfz8_flak' },
  { u: 'sdkfz7_2', def: 'btr/sdkfz7_2/sdkfz7_2.def', tot: 300, own: 2,
    t: { 'bullet37 ger zenite aphe': 150, 'bullet37 ger zenite fg': 150 },
    why: '[G] GoH Sd.Kfz. 7/2: 300 rounds of 3.7 cm; one fan page gives 120 on the vehicle + 432 in the trailer' },
  { u: 'pz1', def: 'tank_light/pz1/pz1.def', tot: 320, own: 2,
    t: { 'bullet20 ger zenite': 320 }, why: '[M] MACE Flakpanzer I: 300 in the box + 20 in the gun = 320' },
  { u: 'pz1_ger2', def: 'tank_light/pz1/pz1_ger2.def', tot: 320, own: 2,
    t: { 'ammo bullet20 ger zenite ap': 141, 'ammo bullet20 ger zenite apcr': 60, 'ammo bullet20 ger zenite fg': 119 },
    why: 'as pz1 (Flakpanzer I)' },
  { u: 'pzkpfw756', def: 'tank_heavy/pzkpfw756/pzkpfw756.def', tot: 80, own: 2,
    t: { 'ammo bullet75 ger apcbc': 38, 'ammo bullet75 ger fg': 38, 'ammo bullet75 ger apcr': 4 },
    why: '[G] GoH pz756r (KV-1 with 7.5 cm KwK 40): 80 rounds (no historical figure found)' },
  { u: 'pzkpfw38t_aufk', def: 'tank_light/pzkpfw38t_aufk/pzkpfw38t_aufk.def', tot: 330, own: 2,
    t: { 'ammo bullet20 ger zenite ap': 127, 'ammo bullet20 ger zenite apcr': 80, 'ammo bullet20 ger zenite fg': 123 },
    why: '[E] as the Luchs, the same 2 cm KwK 38 recce tank: 330 rounds (no [H], [G] or [M] figure found)' },
  { u: 'grille', def: 'tank_light/grille/grille.def', tot: 15, own: 2,
    t: { 'bullet150 gers fg': 8, 'bullet150 gers heat': 3, 'bullet150 gers sm': 4 },
    why: '[H] Grille H and M: 15 rounds (Wikipedia, Tank Encyclopedia); Ausf. K 18 (Quartermaster Section)' },
  { u: 'sdkfz138_1', def: 'tank_medium/sdkfz138_1/sdkfz138_1.def', tot: 15, own: 2,
    t: { 'bullet150 gers fg': 8, 'bullet150 gers heat': 3, 'bullet150 gers sm': 4 }, why: 'as grille' },
  { u: 'as423', def: 'car/as423/as423.def', tot: 70, own: 2,
    t: { 'bullet47_ita ap': 33, 'bullet47_ita cu': 2, 'bullet47_ita fg': 35 },
    why: '[E] nearest relative Semovente L40 da 47/32, 70 rounds (Wikipedia); no [H], [G] or [M] figure for the AS42 with 47/32' },
  { u: 'm15_contraereo', def: 'tank_light/m15_contraereo/m15_contraereo.def', tot: 640, own: 2,
    t: { 'bullet20_ita zenite': 320, 'bullet20_ita zenite fg': 320 },
    why: '[W] War Thunder M15/42 contraereo 640 rounds of 20 mm (no [H], [G] or [M] figure found)' },

  // ---------------- German machine-gun ammunition (MG rows: mga = on-board total, AP share 40 %) ----------------
  ...MG('pz6e pz6e_ace pz6e_ger2 pz6h veteran_tiger', 4800,
    '[H] Tiger E: 4800 rounds of 7.92 mm (Jentz and Doyle 2000 via Wikipedia; Quartermaster Section) [G] GoH 4800'),
  ...MG('pz6bh pz6bh_ss pz6bh_ger2 pz6bh_ace pz6bh_vet sdkfz182b', 5850,
    '[H] Tiger II: 5850 rounds of 7.92 mm (Jentz and Doyle 1997 via Wikipedia; Quartermaster Section); GoH 4800'),
  ...MG('pz5a pz5d', 5100, '[H] Panther D and A: 5100 rounds of 7.92 mm (panther1944.de, Quartermaster Section) [G] GoH A 5100'),
  ...MG('pz5g pz5g_ger2 pz5g_ace pz5g_veteran', 4800,
    '[H] Panther G: 4800 rounds of 7.92 mm (panther1944.de) [G] GoH 4800; QMS 6900 counts the AA MG'),
  ...MG('pz4d pz4e', 2700, '[H] Pz IV D and E: 2700 rounds of 7.92 mm (Quartermaster Section, historyofwar.org)'),
  ...MG('pz4f pz4g pz4g_42', 3000, '[H] Pz IV F to G: 3000 rounds of 7.92 mm (Quartermaster Section F2; a US report on a G gives 2250)'),
  ...MG('pz4h pz4h_vet pz4j pz4j_vet', 3150, '[H] Pz IV H and J: 3150 rounds of 7.92 mm (de.wikipedia, Quartermaster Section) [G] GoH 3150'),
  ...MG('pz3e', 4500, '[H] Pz III E: 4500 rounds of 7.92 mm (de.wikipedia, Quartermaster Section)'),
  ...MG('pz3f pz3j pz3 pz3_ger2 pz3_l pz3_m pz3_m_ss pz3_m_flamer', 3750,
    '[H] Pz III F to M: 3750 rounds of 7.92 mm (de.wikipedia table) [G] GoH 3750; QMS gives L 4950 and J 2700'),
  ...MG('pz3n pz3n_ss pz3n_42', 3450, '[H] Pz III N: 3450 rounds of 7.92 mm (de.wikipedia, Quartermaster Section)'),
  ...MG('pz2f', 2550, '[H] Pz II F: 2550 rounds of 7.92 mm (de.wikipedia; Quartermaster Section 2700)'),
  ...MG('pz2l', 2250, '[H] Luchs: 2250 rounds of 7.92 mm (Quartermaster Section, Wikipedia)'),
  ...MG('pz1b pz1b_ger2', 1525, '[H] Pz I B: 61 magazines of 25 = 1525 rounds of 7.92 mm (de.wikipedia; QMS 2250)'),
  ...MG('pzkpfw38t_b', 2700, '[H] Pz 38(t): 2700 rounds of 7.92 mm (de.wikipedia; Quartermaster Section 2400)'),
  ...MG('stug3g stug3g_vet stug3g_ace stug4g', 600, '[H] StuG III G and StuG IV: 600 rounds of 7.92 mm (Quartermaster Section, Wikipedia)'),
  ...MG('jagdpanzer_iv jagdpanzer_iv_ss jagdpanzer_iv_vet jagdpanzer_iv_l48 jagdpanzer_iv_l48_ss', 1200,
    '[H] Jagdpanzer IV: 1200 rounds of 7.92 mm (Quartermaster Section, Wikipedia)'),
  ...MG('jagdpanther jagdpanther_ss jagdpanther_vet', 600, '[H] Jagdpanther: 600 rounds of 7.92 mm (Wikipedia)'),
  ...MG('elefant elefant_ger2', 1200, '[H] Elefant with the hull MG: 1200 rounds of 7.92 mm (Quartermaster Section)'),
  ...MG('jagdtiger jagdtiger_ger2', 3300, '[H] Jagdtiger: 3300 rounds of 7.92 mm (Quartermaster Section) [G] GoH 3300'),
  ...MG('marder_3h', 600, '[H] Marder III H: 600 rounds of 7.92 mm (Wikipedia)'),
  ...MG('brummbar', 1200, '[H] Brummbaer: 1200 rounds of 7.92 mm for its MG (Quartermaster Section)'),
  ...MG('sturmtiger', 600, '[H] Sturmtiger: 600 rounds of 7.92 mm (Quartermaster Section)'),
  ...MG('sig33b', 600, '[E] sIG 33 B on the StuG III chassis: 600 as the StuG III'),
  ...MG('ostwind ostwind_ger2 welberwind', 1350, '[H] Ostwind and Wirbelwind: 1350 rounds of 7.92 mm (Quartermaster Section)'),
  ...MG('kblitz', 1350, '[E] Kugelblitz: 1350 as the Ostwind, same Pz IV hull MG'),
  ...MG('sdkfz222 sdkfz223', 1050, '[H] Sd.Kfz. 222 and 223: 1050 rounds of 7.92 mm (Quartermaster Section)'),
  ...MG('np_sdkfz231', 1500, '[H] Sd.Kfz. 231 6-Rad: 1500 rounds of 7.92 mm (Quartermaster Section)'),
  ...MG('np_sdkfz234_1 sdkfz234_1', 2400, '[H] Sd.Kfz. 234/1: 2400 rounds of 7.92 mm (Quartermaster Section)'),
  ...MG('sdkfz234 sdkfz234_ger2', 1050, '[H] Sd.Kfz. 234/2 Puma: 1050 rounds of 7.92 mm (Quartermaster Section); GoH 3000'),
  ...MG('np_sdkfz234_3 sdkfz234_4', 1950, '[H] Sd.Kfz. 234/3 and 234/4: 1950 rounds of 7.92 mm (Quartermaster Section)'),
  { u: 'np_sdkfz250_1', def: 'btr/np_sdkfz250_11/np_sdkfz250_1.def', own: 2, mg: 2100, m: { 'ammo mg_mauser drum': 2050 },
    why: '[H] Sd.Kfz. 250/1: 2100 rounds of 7.92 mm (Quartermaster Section)' },
  { u: 'sdkfz251_1', def: 'btr/sdkfz251_1/sdkfz251_1.def', own: 2, mg: 2010, m: { 'mg_mauser drum ammo': 2010 },
    why: '[H] Sd.Kfz. 251/1: 2010 rounds of 7.92 mm (Quartermaster Section, Ausf. D)' },
  { u: 'sdkfz251_1_late', def: 'btr/sdkfz251_1/sdkfz251_1_late.def', own: 2, mg: 2010, m: { 'mg_mauser drum ammo': 2010 },
    why: 'as sdkfz251_1' },
  { u: 'sdkfz251_1_late_ss', def: 'btr/sdkfz251_1/sdkfz251_1_late_ss.def', own: 2, mg: 2010, m: { 'mg_mauser drum ammo': 2010 },
    why: 'as sdkfz251_1' },
];
// MG rows: one per unit; the items are the belt and AP belt of the def, AP = 40 % of the on-board total (to 50)
function MG(units, mg, why) {
  const ap = Math.round(mg * AP_SHARE / 50) * 50;
  return units.split(/\s+/).map((u, i) => ({ u, own: 2, mg, mgOnly: true,
    m: { 'ammo mg_mauser belt': mg - ap, 'ammo mg_mauser belt ap': ap }, why })); }

// ---- stuff index (mod over base), item resolution and weapon filling ----------------------------------------------
const walk = (d, o = []) => { let e; try { e = fs.readdirSync(d, { withFileTypes: true }); } catch { return o; }
  for (const x of e) { const p = path.join(d, x.name); x.isDirectory() ? walk(p, o) : o.push(p); } return o; };
const strip = s => s.replace(/;[^\n]*/g, '');
const stuff = new Map();
for (const [root, src] of [[BASEX + '/set/stuff', 'base'], [MOD + '/set/stuff', 'mod']])
  for (const f of walk(root)) { const b = path.basename(f); if (b.startsWith('.') || /\.(pattern|inc|presets)$/i.test(b)) continue;
    const rel = path.relative(root, f).split(path.sep).join('/').toLowerCase(); stuff.set(rel, { rel, f, src, tags: b.toLowerCase().split('.') }); }
const items = [...stuff.values()].sort((a, b) => a.rel < b.rel ? -1 : 1);
const isW = it => /^(gun|mgun|reactive|bazooka|mortar|special|smokegun|flame|missile)\//.test(it.rel) && !it.tags.includes('ammo');
const match = s => { const w = s.toLowerCase().replace(/^ammo\s+/, '').split(/\s+/).filter(Boolean); return items.filter(it => w.every(x => it.tags.includes(x))); };
const res = s => match(s).filter(x => !isW(x))[0] || null;                     // item text -> stuff entry
function fill(it, d = 0) { const t = strip(fs.readFileSync(it.f, 'latin1')); const m = t.match(/\{filling\s+"([^"]+)"\s*(\d*)/);
  if (m) return { tags: m[1], n: +m[2] || 1 };
  const fr = (t.match(/\{from\s+"([^"]+)"/) || [])[1]; if (fr && d < 6) { const p = match(fr).filter(x => x !== it && isW(x)); if (p[0]) return fill(p[0], d + 1); }
  return null; }
function invOf(it) { const t = strip(fs.readFileSync(it.f, 'latin1')); const m = t.match(/\{inventory([\s\S]*?)\n\s*\}/);
  if (m) { const s = m[1].match(/\{size\s+(\d+)\s+(\d+)\}/i), w = m[1].match(/\{weight\s+([\d.]+)\}/i);
    if (s || w) return { w: s ? +s[1] : 1, h: s ? +s[2] : 1, wt: w ? +w[1] : 100 }; }   // weight 100 = shell pattern default
  return null; }
const isShell = it => /^(shell|reactive|mortar)\//.test(it.rel);

// ---- defs and their local includes -------------------------------------------------------------------------------
const defMap = new Map();
for (const f of walk(VEH)) if (/\.def$/i.test(f)) { const b = path.basename(f, '.def').toLowerCase(); if (!defMap.has(b)) defMap.set(b, f); }
const cache = new Map();                                       // abs file -> current text (latin1); edits land here
const rd = f => { if (!cache.has(f)) cache.set(f, fs.readFileSync(f, 'latin1')); return cache.get(f); };
const orig = new Map();
function filesOf(f, d = 0, o = []) { if (o.includes(f)) return o; o.push(f);
  for (const m of strip(rd(f)).matchAll(/\(include\s+"([^"]+)"[^)]*\)/g)) {
    if (m[1].startsWith('/') || d > 5) continue; const g = path.join(path.dirname(f), m[1]); if (fs.existsSync(g)) filesOf(g, d + 1, o); }
  return o; }
function defOf(r) { const a = r.def ? path.join(VEH, r.def) : null; if (a && fs.existsSync(a)) return a;
  const g = defMap.get(r.u.toLowerCase()); if (!g) throw new Error(r.u + ': def not found'); return g; }

// state of one def: box items (shell / mg), loaded rounds per stuff rel, weapons
function state(def) {
  const fl = filesOf(def); const st = { files: fl, box: {}, mg: {}, loaded: {}, weapons: [], lines: [] };
  for (const f of fl) { const t = strip(rd(f));
    for (const m of t.matchAll(/\{weapon\s+"([^"]+)"([^{}\n]*)/gi)) {   // keys are case blind in the game ({Weapon ...})
      const w = m[1]; st.weapons.push(w); let tags = null, n = 0;
      const fm = m[2].match(/filling\s+"([^"]+)"\s*(\d*)/);
      if (fm) { tags = fm[1]; n = +fm[2] || 1; }
      else if (/\bfilled\b/.test(m[2])) { const g = match(w).filter(isW)[0]; const x = g ? fill(g) : null; if (x) { tags = x.tags; n = x.n; } }
      if (tags) { const it = res(tags); const k = it ? it.rel : tags; st.loaded[k] = (st.loaded[k] || 0) + n; } }
    for (const m of t.matchAll(/\{item\s+"([^"]+)"\s*(\d*)\s*(filled)?\s*\}/g)) {
      if (m[3]) continue;                                       // spare weapon carried in the box, not counted
      const it = res(m[1]); if (!it) continue; const n = +m[2] || 1;
      if (isShell(it)) st.box[it.rel] = (st.box[it.rel] || 0) + n;
      else if (/^(bullet|ammo)\//.test(it.rel) || /belt|mag/.test(m[1])) st.mg[it.rel] = (st.mg[it.rel] || 0) + n; } }
  return st; }
const sum = o => Object.values(o).reduce((a, b) => a + b, 0);
const onb = (st, o) => { let s = 0; for (const k of Object.keys(o)) s += o[k] + (st.loaded[k] || 0);
  for (const k of Object.keys(st.loaded)) if (!(k in o) && (st.box === o ? stuff.get(k) && isShell(stuff.get(k)) : stuff.get(k) && !isShell(stuff.get(k)))) s += st.loaded[k];
  return s; };
const short = k => k.split('/').pop().replace(/^[^.]*\./, '').replace(/\./g, ' ');
const fmt = (st, o) => sum(o) ? onb(st, o) + ' = box ' + sum(o) + ' (' + Object.entries(o).map(([k, v]) => short(k) + ' ' + v).join(' / ') + ')'
  + ' + loaded ' + (onb(st, o) - sum(o)) : '-';
function braces(t) { const s = strip(t); return (s.match(/\{/g) || []).length - (s.match(/\}/g) || []).length; }
function eolOk(a, b) { const f = t => { const n = (t.match(/\r\n/g) || []).length, l = t.split('\n').length; return n === l - 1 ? 'crlf' : n === 0 ? 'lf' : 'mixed'; };
  return f(a) === f(b); }

// ---- checks: resolve, gun loads the shell, box fit ------------------------------------------------------------------
function check(def) {
  const errs = []; const st = state(def); const all = st.files.map(f => strip(rd(f))).join('\n');
  const fills = [...new Set(st.weapons.map(w => w.toLowerCase()))].map(w => { const g = match(w).filter(isW)[0]; return g ? fill(g) : null; }).filter(Boolean);
  const box = /tank\.ext/.test(all) ? 15000 : 10000;
  let cells = 0;
  for (const m of all.matchAll(/\{item\s+"([^"]+)"\s*(\d*)\s*(filled)?\s*\}/g)) {
    if (m[3]) continue; const it = res(m[1]);
    if (!it) { if (/^(ammo |bullet|mortar|shell)/i.test(m[1])) errs.push('item does not resolve: "' + m[1] + '"'); continue; }
    if (isShell(it) && !fills.some(f => f.tags.toLowerCase().replace(/^ammo\s+/, '').split(/\s+/).every(x => it.tags.includes(x))))
      errs.push('no gun loads "' + m[1] + '" (' + it.rel + ')');
    const inv = invOf(it); if (inv) { const per = Math.max(1, Math.floor(box / inv.wt)); cells += Math.ceil((+m[2] || 1) / per) * inv.w * inv.h; }
  }
  if (cells > 60) errs.push('box items need ' + cells + ' cells, box has 60');
  return { errs, cells };
}

// ---- edit helpers -----------------------------------------------------------------------------------------------------
const esc = s => s.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
const itemRe = name => new RegExp('\\{item\\s+"(?:ammo\\s+)?' + esc(name.replace(/^ammo\s+/, '')).replace(/\\? /g, '\\s+') + '"\\s*(\\d*)\\s*\\}');
function findItem(files, name) { const re = itemRe(name); const hits = [];
  for (const f of files) rd(f).split(/(?<=\n)/).forEach((l, i) => { const m = l.replace(/;.*$/, '').match(re); if (m) hits.push({ f, i, was: +m[1] || 1 }); });
  return hits; }
function setLine(h, n, unit, lineTag) {
  const lines = rd(h.f).split(/(?<=\n)/); const l = lines[h.i]; const eol = (l.match(/\r?\n$/) || [''])[0];
  const body = l.slice(0, l.length - eol.length); const ci = body.indexOf(';');
  const code = ci >= 0 ? body.slice(0, ci) : body; const old = ci >= 0 ? body.slice(ci + 1).trim() : '';
  const code2 = code.replace(/(\{item\s+"[^"]+")\s*\d*\s*\}/, '$1 ' + n + '}');
  lines[h.i] = code2.replace(/\s+$/, '') + '\t; ' + lineTag + ': was ' + h.was + (old ? '; earlier: ' + old : '') + eol;
  cache.set(h.f, lines.join('')); }
function addLine(after, name, n, lineTag) {
  const lines = rd(after.f).split(/(?<=\n)/); const l = lines[after.i]; const eol = (l.match(/\r?\n$/) || [''])[0];
  const ind = (l.match(/^[ \t]*/) || [''])[0];
  lines.splice(after.i + 1, 0, ind + '{item "' + name + '" ' + n + '}\t; ' + lineTag + ': added' + eol);
  cache.set(after.f, lines.join('')); }

// ---- --state ------------------------------------------------------------------------------------------------------------
function pad(s, n) { s = String(s); return s.length >= n ? s + ' ' : s + ' '.repeat(n - s.length); }
const si = process.argv.indexOf('--state');
if (si > 0) {
  for (const u of (process.argv[si + 1] || '').split(',').filter(Boolean)) {
    const d = defOf({ u }); const st = state(d);
    console.log(pad(u, 22) + path.relative(VEH, d).split(path.sep).join('/'));
    console.log('   gun  ' + fmt(st, st.box)); console.log('   mg   ' + fmt(st, st.mg));
    console.log('   loaded ' + JSON.stringify(st.loaded) + ' | files ' + st.files.map(f => path.basename(f)).join(', ')); }
  process.exit(0);
}

// ---- plan and apply ---------------------------------------------------------------------------------------------------
let bad = 0; const out = []; const touched = new Set();
const inv1 = f => (strip(rd(f)).match(/\{extender "inventory"/g) || []).length === 1;
const tagOf = (r, f) => r.own === 2 ? (inv1(f) ? TAG2S : TAG2) : TAG;   // short tag only where the header can go
const mgOn = (st, names) => names.reduce((s, n) => { const it = res(n); return s + (it ? (st.mg[it.rel] || 0) + (st.loaded[it.rel] || 0) : 0); }, 0);
// vehloads2 MG total: the row items (box + loaded) + other MG ammunition loaded in the weapons (a belt in the MG of a
// halftrack whose box holds drums); fuel, grenades and flares loaded in other weapons are not MG ammunition
const mgTot = (r, st) => { if (r.own !== 2) return onb(st, st.mg); const names = Object.keys(r.m || {});
  const rels = names.map(n => (res(n) || {}).rel); let s = mgOn(st, names);
  for (const [k, v] of Object.entries(st.loaded)) if (k.startsWith('ammo/magazines/') && !rels.includes(k)) s += v;
  return s; };
for (const r of ROWS) {
  const def = defOf(r); r.rel = path.relative(VEH, def).split(path.sep).join('/');
  let st0 = state(def); r.was = { gun: fmt(st0, st0.box), mg: fmt(st0, st0.mg), gt: onb(st0, st0.box), mt: mgTot(r, st0) };
  r.errs = []; r.pre = []; r.chk0 = check(def);
  for (const f of st0.files) if (!orig.has(f)) orig.set(f, rd(f));
  // weapon line fixes (vehloads2): text `from` -> `to` on the one code line that holds it; skipped when already done
  for (const w of r.wfix || []) {
    const hits = [], done = [];
    for (const f of st0.files) rd(f).split(/(?<=\n)/).forEach((l, i) => { const c = l.replace(/;.*$/, '');
      if (c.includes(w.from)) hits.push({ f, i }); if (c.includes(w.to)) done.push(f); });
    if (hits.length === 0 && done.length === 1) continue;
    if (hits.length !== 1) { r.errs.push('weapon fix anchor "' + w.from + '" found ' + hits.length + ' times'); continue; }
    const h = hits[0]; const lines = rd(h.f).split(/(?<=\n)/); const l = lines[h.i]; const eol = (l.match(/\r?\n$/) || [''])[0];
    const body = l.slice(0, l.length - eol.length); const ci = body.indexOf(';');
    const code = ci >= 0 ? body.slice(0, ci) : body; const old = ci >= 0 ? body.slice(ci + 1).trim() : '';
    lines[h.i] = code.replace(w.from, w.to).replace(/\s+$/, '') + '\t; ' + tagOf(r, h.f) + ': gun loaded the box round, was '
      + w.from.replace(/^filling\s+/, '') + (old ? '; earlier: ' + old : '') + eol;
    cache.set(h.f, lines.join('')); touched.add(h.f); }
  if (r.wfix) st0 = state(def);
  for (const [grp, tgt] of [['t', r.t], ['m', r.m]]) {
    if (!tgt) continue;
    for (const [name, onBoard] of Object.entries(tgt)) {
      const it = res(name); if (!it) { r.errs.push('target item does not resolve: ' + name); continue; }
      const n = onBoard - (st0.loaded[it.rel] || 0);
      if (n < 1) { r.errs.push(name + ': box would be ' + n); continue; }
      const hits = findItem(st0.files, name);
      if (hits.length === 0 && r.add && r.add[name]) {
        const base = findItem(st0.files, name.replace(/\s+ap$/, ''));
        if (base.length !== 1) { r.errs.push(name + ': add anchor found ' + base.length + ' times'); continue; }
        addLine(base[0], name, n, tagOf(r, base[0].f)); touched.add(base[0].f); continue; }
      if (hits.length !== 1) { r.errs.push(name + ': item line found ' + hits.length + ' times'); continue; }
      if (hits[0].was === n) continue;
      setLine(hits[0], n, r.u, tagOf(r, hits[0].f)); touched.add(hits[0].f); } }
  // header once per touched file of this unit that holds the inventory extender (vehloads2: its own header)
  const hdr = r.own === 2 ? 'vehloads2 header' : 'vehloads header', HT = r.own === 2 ? TAG2 : TAG;
  for (const f of st0.files) {
    if (!touched.has(f) || rd(f) === orig.get(f) || new RegExp(hdr).test(rd(f)) || !inv1(f)) continue;
    const t = rd(f); const eol = t.includes('\r\n') ? '\r\n' : '\n';
    const txt = r.own === 2
      ? [r.tot ? 'main gun on board ' + r.tot : '', r.mg ? 'MG on board ' + r.mg : ''].filter(Boolean).join(', ')
        + ' (box + loaded in the weapons' + (r.mg ? '; MG AP belt 40 %' : '') + '); ' + r.why
      : 'on board ' + r.tot + (r.mg ? ', MG ' + r.mg : '') + ' (box + loaded in the weapons); ' + r.why;
    cache.set(f, t.replace(/^([ \t]*)\{extender "inventory"/m, (m, ind) => ind + '; ' + HT + ' (' + hdr + '): ' + txt.replace(/'/g, '') + eol + m)); }
  const st1 = state(def); r.now = { gun: fmt(st1, st1.box), mg: fmt(st1, st1.mg), gt: onb(st1, st1.box), mt: mgTot(r, st1) };
  if (r.tot !== undefined && r.now.gt !== r.tot) r.errs.push('gun on board ' + r.now.gt + ', target ' + r.tot);
  if (r.mg && r.now.mt !== r.mg) r.errs.push('MG on board ' + r.now.mt + ', target ' + r.mg);
  r.chk = check(def); for (const e of r.chk.errs) if (r.chk0.errs.includes(e)) r.pre.push(e); else r.errs.push(e);
}
// file level guards, then write
const written = [];
for (const f of touched) {
  const a = orig.get(f), b = rd(f);
  if (a === b) continue;
  if (braces(a) !== braces(b)) { out.push('CHECK ' + f + ': brace balance changed'); bad++; continue; }
  if (!eolOk(a, b)) { out.push('CHECK ' + f + ': line ends changed'); bad++; continue; }
  if (APPLY) {
    if (fs.readFileSync(f, 'latin1') !== a) { out.push('CHECK ' + f + ': changed on disk since read, not written; rerun'); bad++; continue; }
    fs.writeFileSync(f, b, 'latin1'); }
  written.push(path.relative(ROOT, f).split(path.sep).join('/'));
}

// ---- table --------------------------------------------------------------------------------------------------------------
out.unshift('vehloads (' + (APPLY ? '--apply' : 'read only, nothing written') + '); on board = box + loaded; every row [T]');
out.push(pad('unit', 20) + pad('target', 12) + pad('was', 70) + 'now');
for (const r of ROWS) {
  if (r.tot !== undefined) out.push(pad(r.u, 20) + pad(r.tot, 12) + pad(r.was.gun, 70) + r.now.gun);
  if (r.mg) out.push(pad(r.tot !== undefined ? '  MG' : r.u + ' MG', 20) + pad(r.mg, 12) + pad(r.was.mt + ' | ' + r.was.mg, 70) + r.now.mt + ' | ' + r.now.mg);
  for (const e of r.errs) { out.push('    CHECK ' + r.u + ': ' + e); bad++; }
  for (const e of r.pre) out.push('    before ' + r.u + ': ' + e + ' (as before this job, not counted)');
}
out.push('');
out.push('rows ' + ROWS.length + ' | files ' + (APPLY ? 'written ' : 'to write ') + written.length + ' | checks ' + (bad ? bad + ' FAIL' : 'OK'));
for (const w of written) out.push('  ' + w);
console.log(out.join('\n'));
process.exit(bad ? 1 : 0);
