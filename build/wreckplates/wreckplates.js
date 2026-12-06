#!/usr/bin/env node
// =====================================================================================================================
// wreckplates.js : job wreckplates (2026-12-05). Wreck and soft-object plates that made shots stop or bounce.
// Owner 2026-12-05: "Some wreck or look like wreck entities like the truck on medvedovka would bounce shots. Is that
// fixed now?" then "check other issues like this".
//
// What it does (same treatment as dtruck1, commit b0ff7ae45 of 2026-12-03):
//   A. Vehicle wrecks (_xx) of soft units (cars, trucks, half-tracks, armoured cars, guns) whose plate is thicker
//      than the same volume of the live unit: the wreck volume gets the live figure. A wreck is the same metal.
//   B. Soft scenery read as a solid block by the ray cast of the construction armour area "body" (path length x
//      steel equivalent, properties/construction_generic.inc armor_medium): ray cast off for area "body" with
//      {armor {setting "body" {ray_cast_thickness 0}}} and each listed volume gets a real sheet or board figure.
//      Plus two broken states (x) far thicker than their intact object.
// Engine (all [V] from code): ePenetration::GetThickness game/entity/eGameEntityArmor.cpp:89 (ray cast = path x
// steelEquivalent x 1000, else area side, else the volume own side); a {setting} with an existing name merges into
// that area (eAreas::Read :310); {thickness N} sets all six sides (eGameEntityVolumeGeneric.cpp:128).
//
// Usage:  node wreckplates.js            dry run: prints the table object / volume / old / new / reason
//         node wreckplates.js --write    applies. Re-runnable: a second run reports every row as done.
// Edits are byte-safe: latin1 in and out, each line keeps its own line ending, cp1251 bytes kept, every anchor is
// matched exactly once or the script stops with FAIL. The old thickness line is kept as a comment.
// A def with no mod copy is copied as text from the base game (resource/entity paks) to the same mod path first,
// with a two-line header; no models or textures are copied.
// =====================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const argv = process.argv.slice(2);
const WRITE = argv.includes('--write');
const MOD = path.resolve(__dirname, '../../robz realism mod 1.31.0');
const ENT = path.join(MOD, 'resource/entity');
// base game defs, extracted read only from the base entity paks by the audit (scratch, not shipped)
const VANS = ['E:/arsenal-tmp/wave23/sweep/van/entity', 'E:/arsenal-tmp/wave23/wreckplates/van/entity'];
const OWNER = 'check other issues like this';
const STAMP = '2026-12-05 owner "' + OWNER + '" (job wreckplates)';

// ---- A. soft wrecks: [def under entity/-vehicle, volume, new mm = live, old mm (audit), live def] --------------------
const LIVE = 'wreck plate follows the live unit, same volume in ';
const A = [
// def under entity/-vehicle                                          volume       new   old   live def
  ['btr/x/ba64_xx/ba64_xx.def',                                                'wheelleft1',    2.0,   5.0, 'btr/ba64/ba64.def'],
  ['btr/x/m16_xx/m16_xx.def',                                                  'wheelleft1',    2.0,   8.0, 'btr/m16/m16.def'],
  ['btr/x/m16_xx/m16_xx.def',                                                  'wheelright1',   2.0,   8.0, 'btr/m16/m16.def'],
  ['btr/x/m3_eng_xx/m3_eng_xx.def',                                            'wheelleft1',    2.0,   6.0, 'btr/m3_eng/m3_eng.def'],
  ['btr/x/m3_eng_xx/m3_eng_xx.def',                                            'wheelright1',   2.0,   6.0, 'btr/m3_eng/m3_eng.def'],
  ['btr/x/m3_usa_xx/m3_usa_xx.def',                                            'wheelleft1',    2.0,   6.0, 'btr/m3_usa/m3_usa.def'],
  ['btr/x/m3_usa_xx/m3_usa_xx.def',                                            'wheelright1',   2.0,   6.0, 'btr/m3_usa/m3_usa.def'],
  ['btr/x/m3_xx/m3_xx.def',                                                    'wheelleft1',    2.0,   6.0, 'btr/m3/m3.def'],
  ['btr/x/m3_xx/m3_xx.def',                                                    'wheelright1',   2.0,   6.0, 'btr/m3/m3.def'],
  ['btr/x/sdkfz234_xx/sdkfz234_xx.def',                                        'wheelleft1',    2.0,   5.0, 'btr/sdkfz234/sdkfz234.def'],
  ['btr/x/sdkfz234_xx/sdkfz234_xx.def',                                        'wheelleft2',    2.0,   5.0, 'btr/sdkfz234/sdkfz234.def'],
  ['btr/x/sdkfz234_xx/sdkfz234_xx.def',                                        'wheelleft3',    2.0,   5.0, 'btr/sdkfz234/sdkfz234.def'],
  ['btr/x/sdkfz234_xx/sdkfz234_xx.def',                                        'wheelleft4',    2.0,   5.0, 'btr/sdkfz234/sdkfz234.def'],
  ['btr/x/sdkfz234_xx/sdkfz234_xx.def',                                        'wheelright2',   2.0,   5.0, 'btr/sdkfz234/sdkfz234.def'],
  ['btr/x/sdkfz234_xx/sdkfz234_xx.def',                                        'wheelright3',   2.0,   5.0, 'btr/sdkfz234/sdkfz234.def'],
  ['btr/x/sdkfz234_xx/sdkfz234_xx.def',                                        'wheelright4',   2.0,   5.0, 'btr/sdkfz234/sdkfz234.def'],
  ['btr/x/sdkfz4_xx/sdkfz4_xx.def',                                            'gun',           3.0,   8.0, 'btr/sdkfz4/sdkfz4.def'],
  ['btr/x/type93scout_xx/type93scout_xx.def',                                  'gun',           6.0,  10.0, 'btr/type93scout/type93scout.def'],
  ['cannon/x/155gpf_xx/155gpf_xx.def',                                         'wheelleft',     6.0,  10.0, 'cannon/155gpf/155gpf.def'],
  ['cannon/x/155gpf_xx/155gpf_xx.def',                                         'wheelright',    6.0,  10.0, 'cannon/155gpf/155gpf.def'],
  ['cannon/x/bl6_xx/bl6_xx.def',                                               'wheelleft',     0.5,  14.0, 'cannon/bl6/bl6.def'],
  ['cannon/x/bl6_xx/bl6_xx.def',                                               'wheelright',    0.5,  14.0, 'cannon/bl6/bl6.def'],
  ['cannon/x/Flak41_xx/Flak41_xx.def',                                         'body1',        10.0,  40.0, 'cannon/flak41/flak41.def'],
  ['cannon/x/Flak41_xx/Flak41_xx.def',                                         'body2',        10.0,  40.0, 'cannon/flak41/flak41.def'],
  ['cannon/x/Flak41_xx/Flak41_xx.def',                                         'turret',        7.0,  40.0, 'cannon/flak41/flak41.def'],
  ['cannon/x/k18_xx/k18_xx.def',                                               'turret',        7.0,  50.0, 'cannon/k18/k18.def'],
  ['cannon/x/sfh18_xx/sfh18_ger2_xx.def',                                      'body',         10.0,  15.0, 'cannon/sfh18/sfh18_ger2.def'],
  ['cannon/x/sfh18_xx/sfh18_ger2_xx.def',                                      'turret',        7.0,  15.0, 'cannon/sfh18/sfh18_ger2.def'],
  ['cannon/x/sfh18_xx/sfh18_ger2_xx.def',                                      'wheelright',    4.0,  15.0, 'cannon/sfh18/sfh18_ger2.def'],
  ['cannon/x/sfh18_xx/sfh18_ger2_xx.def',                                      'wheelleft',     4.0,  15.0, 'cannon/sfh18/sfh18_ger2.def'],
  ['cannon/x/sfh18_xx/sfh18_xx.def',                                           'body',         10.0,  15.0, 'cannon/sfh18/sfh18.def'],
  ['cannon/x/sfh18_xx/sfh18_xx.def',                                           'turret',        7.0,  15.0, 'cannon/sfh18/sfh18.def'],
  ['cannon/x/sfh18_xx/sfh18_xx.def',                                           'wheelright',    4.0,  15.0, 'cannon/sfh18/sfh18.def'],
  ['cannon/x/sfh18_xx/sfh18_xx.def',                                           'wheelleft',     4.0,  15.0, 'cannon/sfh18/sfh18.def'],
  ['car/x/blitz3_6_xx/blitz3_6art_ger2_xx.def',                                'body',          2.0,   5.0, 'car/blitz3_6/blitz3_6art_ger2.def'],
  ['car/x/blitz3_6_xx/blitz3_6art_xx.def',                                     'body',          2.0,   5.0, 'car/blitz3_6/blitz3_6art.def'],
  ['car/x/blitz3_6_xx/blitz3_6inf_xx.def',                                     'body',          2.0,   5.0, 'car/blitz3_6/blitz3_6inf.def'],
  ['car/x/blitz3_6_xx/blitz3_6_ger2_xx.def',                                   'body',          2.0,   5.0, 'car/blitz3_6/blitz3_6_ger2.def'],
  ['car/x/blitz3_6_xx/blitz3_6_xx.def',                                        'body',          2.0,   5.0, 'car/blitz3_6/blitz3_6.def'],
  ['car/x/gaz67_xx/gaz67_xx.def',                                              'body',          4.0,   5.0, 'car/gaz67/gaz67.def'],
  ['car/x/willysmb_xx/willysmb_eng_xx.def',                                    'body',          1.5,   5.0, 'car/willysmb/willysmb_eng.def'],
  ['car/x/willysmb_xx/willysmb_xx.def',                                        'body',          1.5,   5.0, 'car/willysmb/willysmb.def'],
  ['car/x/zis5_xx/zis5art_xx.def',                                             'body',          2.0,   7.0, 'car/zis5/zis5art.def'],
  ['car/x/zis5_xx/zis5art_xx.def',                                             'engine',        1.5,   6.0, 'car/zis5/zis5art.def'],
  ['car/x/zis5_xx/zis5inf_xx.def',                                             'body',          2.0,   7.0, 'car/zis5/zis5inf.def'],
  ['car/x/zis5_xx/zis5inf_xx.def',                                             'engine',        1.5,   6.0, 'car/zis5/zis5inf.def'],
  ['car/x/zis5_xx/zis5_xx.def',                                                'body',          2.0,   7.0, 'car/zis5/zis5.def'],
  ['car/x/zis5_xx/zis5_xx.def',                                                'engine',        1.5,   6.0, 'car/zis5/zis5.def'],
  ['btr/x/ho-ha3mgun_xx/ho-ha3mgun_single_xx.def',                             'wheelleft1',    0.5,   5.0, 'btr/ho-ha3mgun/ho-ha3mgun_single.def'],
  ['btr/x/ho-ha3mgun_xx/ho-ha3mgun_single_xx.def',                             'wheelright1',   0.5,   5.0, 'btr/ho-ha3mgun/ho-ha3mgun_single.def'],
  ['btr/x/m2halftrack_xx/m2halftrack_2_xx.def',                                'wheelleft1',    2.0,   5.0, 'btr/m2halftrack/m2halftrack_2.def'],
  ['btr/x/m2halftrack_xx/m2halftrack_2_xx.def',                                'wheelright1',   2.0,   5.0, 'btr/m2halftrack/m2halftrack_2.def'],
  ['btr/x/m2halftrack_xx/m2halftrack_xx.def',                                  'wheelleft1',    2.0,   5.0, 'btr/m2halftrack/m2halftrack.def'],
  ['btr/x/m2halftrack_xx/m2halftrack_xx.def',                                  'wheelright1',   2.0,   5.0, 'btr/m2halftrack/m2halftrack.def'],
  ['btr/x/m2halftrack_xx/m4halftrack_xx.def',                                  'wheelleft1',    2.0,   5.0, 'btr/m2halftrack/m4halftrack.def'],
  ['btr/x/m2halftrack_xx/m4halftrack_xx.def',                                  'wheelright1',   2.0,   5.0, 'btr/m2halftrack/m4halftrack.def'],
  ['btr/x/m3_eng_xx/m3_eng_single_xx.def',                                     'wheelleft1',    2.0,   5.0, 'btr/m3_eng/m3_eng_single.def'],
  ['btr/x/m3_eng_xx/m3_eng_single_xx.def',                                     'wheelright1',   2.0,   5.0, 'btr/m3_eng/m3_eng_single.def'],
  ['btr/x/m3_usa_xx/m3_usa_single_xx.def',                                     'wheelleft1',    2.0,   5.0, 'btr/m3_usa/m3_usa_single.def'],
  ['btr/x/m3_usa_xx/m3_usa_single_xx.def',                                     'wheelright1',   2.0,   5.0, 'btr/m3_usa/m3_usa_single.def'],
  ['btr/x/m3_xx/m3_rus_single_xx.def',                                         'wheelleft1',    2.0,   5.0, 'btr/m3/m3_rus_single.def'],
  ['btr/x/m3_xx/m3_rus_single_xx.def',                                         'wheelright1',   2.0,   5.0, 'btr/m3/m3_rus_single.def'],
  ['btr/x/m3_xx/m3_rus_xx.def',                                                'wheelleft1',    2.0,   5.0, 'btr/m3/m3_rus.def'],
  ['btr/x/m3_xx/m3_rus_xx.def',                                                'wheelright1',   2.0,   5.0, 'btr/m3/m3_rus.def'],
  ['btr/x/m3_xx/m3_single_xx.def',                                             'wheelleft1',    2.0,   5.0, 'btr/m3/m3_single.def'],
  ['btr/x/m3_xx/m3_single_xx.def',                                             'wheelright1',   2.0,   5.0, 'btr/m3/m3_single.def'],
  ['btr/x/m3_xx/np_t15_xx.def',                                                'gun_rot',       7.0,  10.0, 'btr/m3/np_t15.def'],
  ['btr/x/m3_xx/np_t19_xx.def',                                                'gun_rot',       7.0,  10.0, 'btr/m3/np_t19.def'],
  ['btr/x/m3_xx/np_t48_xx.def',                                                'gun_rot',       7.0,  10.0, 'btr/m3/np_t48.def'],
  ['btr/x/np_sdkfz231_xx/np_sdkfz231_xx.def',                                  'wheelleft1',    0.5,   5.0, 'btr/np_sdkfz231/np_sdkfz231.def'],
  ['btr/x/np_sdkfz234_1_xx/np_sdkfz234_1_xx.def',                              'wheelleft1',    2.0,   5.0, 'btr/np_sdkfz234_1/np_sdkfz234_1.def'],
  ['btr/x/np_sdkfz234_1_xx/np_sdkfz234_1_xx.def',                              'wheelleft2',    2.0,   5.0, 'btr/np_sdkfz234_1/np_sdkfz234_1.def'],
  ['btr/x/np_sdkfz234_1_xx/np_sdkfz234_1_xx.def',                              'wheelleft3',    2.0,   5.0, 'btr/np_sdkfz234_1/np_sdkfz234_1.def'],
  ['btr/x/np_sdkfz234_1_xx/np_sdkfz234_1_xx.def',                              'wheelleft4',    2.0,   5.0, 'btr/np_sdkfz234_1/np_sdkfz234_1.def'],
  ['btr/x/np_sdkfz234_1_xx/np_sdkfz234_1_xx.def',                              'wheelright2',   2.0,   5.0, 'btr/np_sdkfz234_1/np_sdkfz234_1.def'],
  ['btr/x/np_sdkfz234_1_xx/np_sdkfz234_1_xx.def',                              'wheelright3',   2.0,   5.0, 'btr/np_sdkfz234_1/np_sdkfz234_1.def'],
  ['btr/x/np_sdkfz234_1_xx/np_sdkfz234_1_xx.def',                              'wheelright4',   2.0,   5.0, 'btr/np_sdkfz234_1/np_sdkfz234_1.def'],
  ['btr/x/np_sdkfz234_3_xx/np_sdkfz234_3_xx.def',                              'wheelleft1',    2.0,   5.0, 'btr/np_sdkfz234_3/np_sdkfz234_3.def'],
  ['btr/x/np_sdkfz234_3_xx/np_sdkfz234_3_xx.def',                              'wheelleft2',    2.0,   5.0, 'btr/np_sdkfz234_3/np_sdkfz234_3.def'],
  ['btr/x/np_sdkfz234_3_xx/np_sdkfz234_3_xx.def',                              'wheelleft3',    2.0,   5.0, 'btr/np_sdkfz234_3/np_sdkfz234_3.def'],
  ['btr/x/np_sdkfz234_3_xx/np_sdkfz234_3_xx.def',                              'wheelleft4',    2.0,   5.0, 'btr/np_sdkfz234_3/np_sdkfz234_3.def'],
  ['btr/x/np_sdkfz234_3_xx/np_sdkfz234_3_xx.def',                              'wheelright2',   2.0,   5.0, 'btr/np_sdkfz234_3/np_sdkfz234_3.def'],
  ['btr/x/np_sdkfz234_3_xx/np_sdkfz234_3_xx.def',                              'wheelright3',   2.0,   5.0, 'btr/np_sdkfz234_3/np_sdkfz234_3.def'],
  ['btr/x/np_sdkfz234_3_xx/np_sdkfz234_3_xx.def',                              'wheelright4',   2.0,   5.0, 'btr/np_sdkfz234_3/np_sdkfz234_3.def'],
  ['btr/x/np_sdkfz234_4_xx/np_sdkfz234_4_xx.def',                              'wheelleft1',    2.0,   5.0, 'btr/np_sdkfz234_4/np_sdkfz234_4.def'],
  ['btr/x/np_sdkfz234_4_xx/np_sdkfz234_4_xx.def',                              'wheelleft2',    2.0,   5.0, 'btr/np_sdkfz234_4/np_sdkfz234_4.def'],
  ['btr/x/np_sdkfz234_4_xx/np_sdkfz234_4_xx.def',                              'wheelleft3',    2.0,   5.0, 'btr/np_sdkfz234_4/np_sdkfz234_4.def'],
  ['btr/x/np_sdkfz234_4_xx/np_sdkfz234_4_xx.def',                              'wheelleft4',    2.0,   5.0, 'btr/np_sdkfz234_4/np_sdkfz234_4.def'],
  ['btr/x/np_sdkfz234_4_xx/np_sdkfz234_4_xx.def',                              'wheelright2',   2.0,   5.0, 'btr/np_sdkfz234_4/np_sdkfz234_4.def'],
  ['btr/x/np_sdkfz234_4_xx/np_sdkfz234_4_xx.def',                              'wheelright3',   2.0,   5.0, 'btr/np_sdkfz234_4/np_sdkfz234_4.def'],
  ['btr/x/np_sdkfz234_4_xx/np_sdkfz234_4_xx.def',                              'wheelright4',   2.0,   5.0, 'btr/np_sdkfz234_4/np_sdkfz234_4.def'],
  ['btr/x/np_sdkfz251_1_xx/np_sdkfz251_1_late_single_xx.def',                  'wheelleft1',    0.5,   5.0, 'car/np_sdkfz251_1/np_sdkfz251_1_late_single.def'],
  ['btr/x/np_sdkfz251_1_xx/np_sdkfz251_1_late_single_xx.def',                  'wheelright1',   0.5,   5.0, 'car/np_sdkfz251_1/np_sdkfz251_1_late_single.def'],
  ['btr/x/np_sdkfz251_1_xx/np_sdkfz251_4_xx.def',                              'wheelleft1',    0.5,   5.0, 'btr/np_sdkfz251_1/np_sdkfz251_4.def'],
  ['btr/x/np_sdkfz251_1_xx/np_sdkfz251_4_xx.def',                              'wheelright1',   0.5,   5.0, 'btr/np_sdkfz251_1/np_sdkfz251_4.def'],
  ['btr/x/sdkfz251_1_xx/sdkfz251_1_late_single_xx.def',                        'wheelleft1',    0.5,   5.0, 'btr/sdkfz251_1/sdkfz251_1_late_single.def'],
  ['btr/x/sdkfz251_1_xx/sdkfz251_1_late_single_xx.def',                        'wheelright1',   0.5,   5.0, 'btr/sdkfz251_1/sdkfz251_1_late_single.def'],
  ['btr/x/sdkfz251_1_xx/sdkfz251_1_late_ss_xx.def',                            'wheelleft1',    0.5,   5.0, 'btr/sdkfz251_1/sdkfz251_1_late_ss.def'],
  ['btr/x/sdkfz251_1_xx/sdkfz251_1_late_ss_xx.def',                            'wheelright1',   0.5,   5.0, 'btr/sdkfz251_1/sdkfz251_1_late_ss.def'],
  ['btr/x/sdkfz251_1_xx/sdkfz251_1_single_xx.def',                             'wheelleft1',    0.5,   5.0, 'btr/sdkfz251_1/sdkfz251_1_single.def'],
  ['btr/x/sdkfz251_1_xx/sdkfz251_1_single_xx.def',                             'wheelright1',   0.5,   5.0, 'btr/sdkfz251_1/sdkfz251_1_single.def'],
  ['cannon/x/nebelwerfer41_xx/nebelwerfer41_2_xx.def',                         'gun',           3.0,   6.0, 'cannon/nebelwerfer41/nebelwerfer41_2.def'],
  ['cannon/x/skoda_75mm_gebirgskanone_xx/skoda_75mm_gebirgskanone_xx.def',     'wheell',        0.5,  14.0, 'cannon/skoda_75mm_gebirgskanone/skoda_75mm_gebirgskanone.def'],
  ['cannon/x/skoda_75mm_gebirgskanone_xx/skoda_75mm_gebirgskanone_xx.def',     'wheelr',        0.5,  14.0, 'cannon/skoda_75mm_gebirgskanone/skoda_75mm_gebirgskanone.def'],
];
// flak41_single wreck in single_only (same unit as cannon/flak41)
A.push(['single_only/flak41_single/flak41_single_xx.def', 'body1', 10.0, 40.0, 'single_only/flak41_single/flak41_single.def'],
       ['single_only/flak41_single/flak41_single_xx.def', 'body2', 10.0, 40.0, 'single_only/flak41_single/flak41_single.def'],
       ['single_only/flak41_single/flak41_single_xx.def', 'turret', 7.0, 40.0, 'single_only/flak41_single/flak41_single.def']);

// ---- B. scenery: def under entity, ray off for area body (true/false), {volume: [new mm, tag, reason]} --------------
const B = [
  ['construction/africa/fence/fence3m2_gate/fence3m2_gate.def', true, {
    body01: [3, 'E', 'steel gate sheet, same as fence3m1_gate (3); ray cast read 18.6 mm, up to 296 mm along the leaf'] }],
  ['construction/social/plant/box_metall1/box_metall1.def', true, {
    body1: [2, 'E', 'thin steel box side, 12-03 rule thin boxes 2; ray cast read 22 mm through a 7 cm thick wall volume'],
    body2: [2, 'E', 'thin steel box side; ray cast read 22 mm'], body3: [2, 'E', 'thin steel box side; ray cast read 22 mm'],
    body4: [2, 'E', 'thin steel box side; ray cast read 22 mm'], body5: [2, 'E', 'thin steel box lid; ray cast read 24 mm'] }],
  ['construction/entourage/household_equipment/spade/spade.def', true, {
    body: [1, 'H', 'spade blade sheet about 1-2 mm, wave 21 spades 1; ray cast read 15 mm, up to 421 mm along the shaft'] }],
  ['construction/entourage/new_boat/new_boat.def', true, {
    body: [2, 'E', 'hollow wooden hull, boards 20-30 mm x0.015 both sides, 12-03 rule hollow wooden box 2; ray cast read 27.5 mm'] }],
  ['construction/entourage/new_boat2/new_boat2.def', true, {
    body: [2, 'E', 'hollow wooden hull, 12-03 rule hollow wooden box 2; ray cast read 25.8 mm'] }],
  ['construction/entourage/new_boat3/new_boat3.def', true, {
    body: [2, 'E', 'hollow wooden hull, 12-03 rule hollow wooden box 2; ray cast read 22.4 mm'] }],
  ['construction/entourage/boat1/boat1.def', true, {
    body: [2, 'E', 'hollow wooden hull, 12-03 rule hollow wooden box 2; ray cast read 16.6 mm'] }],
  ['construction/entourage/telega/telega.def', true, {
    body1: [2, 'E', 'cart box of boards, 12-03 rule hollow wooden box 2; ray cast read 23.2 mm'] }],
  ['construction/entourage/telega_gals01/telega_gals01.def', true, {
    body: [2, 'E', 'cart box of boards, 12-03 rule hollow wooden box 2; ray cast read 23.2 mm'] }],
  ['construction/entourage/box_sentry/box_sentry.def', true, {
    body: [2, 'E', 'hollow sentry box of boards, 12-03 rule hollow wooden box 2; ray cast read 21.4 mm'],
    body1: [2, 'E', 'sentry box roof boards; ray cast read 3.7 mm'] }],
  ['construction/decor/new_bench/new_bench.def', true, {
    body: [2, 'E', 'bench of boards, 12-03 rule hollow wooden box 2; ray cast read 9.1 mm'],
    body1: [2, 'E', 'bench seat boards; ray cast read 5.6 mm'] }],
  ['construction/decor/wood_bench/wood_bench.def', true, {
    body: [2, 'E', 'bench of boards, 12-03 rule hollow wooden box 2; ray cast read 9.1 mm'],
    body2: [2, 'E', 'bench seat boards; ray cast read 4.8 mm'] }],
  ['construction/town_e/tent-01/tent-01.def', true, {
    body: [0.01, 'E', 'tent cloth, 12-03 rule tents 0.01; ray cast read 21.5 mm as wood'],
    body1: [0.01, 'E', 'tent cloth; ray cast read 1.5 mm'], body2: [0.01, 'E', 'tent cloth; ray cast read 1.5 mm'],
    body3: [0.01, 'E', 'tent cloth; ray cast read 1.5 mm'], body4: [0.01, 'E', 'tent cloth; ray cast read 1.5 mm'] }],
  ['construction/entourage/camp_afric/cloth/cloth.def', true, {
    body1: [0.01, 'E', 'cloth awning, 12-03 rule tents 0.01; ray cast read 11.6 mm as wood'] }],
  ['construction/railway/x/water_tankage_x/water_tankage_x.def', true, {
    body1: [6, 'E', 'broken steel water tank, same as the intact water_tankage (6); ray cast read 239 mm, up to 543 mm'],
    body2: [6, 'E', 'broken steel water tank pipe, same as the intact water_tankage (6); ray cast read 61 mm'] }],
  ['construction/railway/x/coil_box1_x/coil_box1_x.def', false, {
    body4: [6, 'E', 'broken coal wagon box, same as the intact coil_box1 (6); was 50 mm'],
    coal: [6, 'E', 'coal load of the broken wagon, same as the intact coil_box1 (6); was 50 mm'] }],
];

// ---- text helpers -----------------------------------------------------------------------------------------------------
const die = (m) => { console.error('wreckplates: FAIL ' + m); process.exit(2); };
// mask comments (outside strings) with spaces, so searches and brace matching see code only; same length as t
function mask(t) {
  const a = t.split(''); let i = 0; const n = t.length;
  while (i < n) {
    const c = t[i];
    if (c === '"') { const j = t.indexOf('"', i + 1); if (j < 0) return a.join(''); i = j + 1; continue; }
    if (c === ';') { let j = t.indexOf('\n', i); if (j < 0) j = n; if (t[j - 1] === '\r') j--; for (let k = i; k < j; k++) a[k] = ' '; i = j; continue; }
    i++;
  }
  return a.join('');
}
function close(m, s) {                         // index of the } that closes the { at s (m = masked text)
  let d = 0;
  for (let i = s; i < m.length; i++) {
    const c = m[i];
    if (c === '"') { i = m.indexOf('"', i + 1); if (i < 0) return -1; continue; }
    if (c === '{') d++; else if (c === '}') { d--; if (!d) return i; }
  }
  return -1;
}
const lineStart = (t, i) => t.lastIndexOf('\n', i - 1) + 1;
const lineEnd = (t, i) => { const j = t.indexOf('\n', i); return j < 0 ? t.length : j + 1; };   // includes the eol
const eolOf = (t, i) => { const e = lineEnd(t, i); return t.slice(e - 2, e) === '\r\n' ? '\r\n' : t[e - 1] === '\n' ? '\n' : '\r\n'; };
const nums = (s) => (s.match(/-?\d+(?:\.\d+)?/g) || []).map(Number);
const fmt = (x) => String(+(+x).toFixed(2));
const braces = (t) => { const m = mask(t); let b = 0; for (let i = 0; i < m.length; i++) { const c = m[i];
  if (c === '"') { i = m.indexOf('"', i + 1); if (i < 0) return NaN; continue; } if (c === '{') b++; else if (c === '}') b--; } return b; };
const eols = (t) => { const crlf = (t.match(/\r\n/g) || []).length, lf = (t.match(/\n/g) || []).length; return crlf + '/' + lf; };

// ---- load a def: mod copy, else base text (copied on write) -----------------------------------------------------------
const files = new Map();                       // rel -> {t, orig, copied}
function load(rel) {
  if (files.has(rel)) return files.get(rel);
  const modp = path.join(ENT, rel);
  let f;
  if (fs.existsSync(modp)) { const t = fs.readFileSync(modp, 'latin1'); f = { t, orig: t, copied: false, p: modp }; }
  else {
    const src = VANS.map((v) => path.join(v, rel)).find((p) => fs.existsSync(p));
    if (!src) die(rel + ': no mod copy and no extracted base copy (run the audit extract first)');
    const base = fs.readFileSync(src, 'latin1');
    const eol = /\r\n/.test(base) ? '\r\n' : '\n';
    const head = '; ' + STAMP + ': copy of the base game def (Men of War Assault Squad 2 resource/entity paks, same path),' +
      ' it had no mod copy;' + eol + '; only the dated lines differ from the base game text' + eol;
    f = { t: head + base, orig: base, copied: true, p: modp, baseBraces: braces(base), baseEols: eols(base) };
  }
  files.set(rel, f); return f;
}

// ---- set the thickness of one volume ----------------------------------------------------------------------------------
// returns {old, state: 'set'|'done'|'skip', why}
function setVolume(f, rel, vol, to, comment, expectOld, k = 0) {
  const m = mask(f.t);
  const re = new RegExp('\\{\\s*volume\\s+"' + vol.replace(/[.*+?^${}()|[\]\\-]/g, '\\$&') + '"', 'gi');
  const hits = [...m.matchAll(re)];
  if (!hits.length) die(rel + ': volume "' + vol + '" not found');
  // a def can repeat a volume block (zis5 wrecks): every copy gets the same figure, last first
  if (hits.length > 1 && k === 0) { let r; for (let j = hits.length - 1; j >= 0; j--) r = setVolume(f, rel, vol, to, comment, expectOld, j + 1); return { ...r, copies: hits.length }; }
  const vs = hits[k ? k - 1 : 0].index, ve = close(m, vs);
  if (ve < 0) die(rel + ': volume "' + vol + '" not closed');
  const inner = m.slice(vs, ve + 1);
  const th = [...inner.matchAll(/\{\s*thickness\b/gi)].filter((x) => x.index > 0);
  if (th.length > 1) die(rel + ': volume "' + vol + '" has ' + th.length + ' thickness entries');
  if (th.length === 1) {
    const ts = vs + th[0].index, te = close(m, ts);
    const expr = m.slice(ts, te + 1), old = Math.max(...nums(expr.replace(/thickness/i, '')));   // code only, comments masked
    if (Math.abs(old - to) < 1e-9) return { old, state: 'done' };
    if (expectOld !== null && Math.abs(old - expectOld) > 1e-6) die(rel + ': volume "' + vol + '" reads ' + old + ', audit said ' + expectOld);
    const ls = lineStart(f.t, ts), le = lineEnd(f.t, te);
    if (m.slice(ls, ts).trim() !== '' || m.slice(te + 1, le).trim() !== '') die(rel + ': volume "' + vol + '" thickness shares a line with other code');
    const eol = eolOf(f.t, te), ind = f.t.slice(ls, ts);
    const oldLines = f.t.slice(ls, le).split(/(?<=\n)/).map((l) => (l.startsWith(ind) ? ind + ';' + l.slice(ind.length) : ';' + l)).join('');
    const neu = ind + '{thickness ' + fmt(to) + '}\t; ' + comment + ', was ' + expr.replace(/\s+/g, ' ').replace(/;/g, ',').replace(/'/g, '') + eol;
    f.t = f.t.slice(0, ls) + oldLines + neu + f.t.slice(le);
    return { old, state: 'set' };
  }
  // no thickness: 0 on every side (eGameEntityVolumeGeneric.cpp); add one after the header line
  if (expectOld !== null && expectOld !== 0) die(rel + ': volume "' + vol + '" has no thickness, audit said ' + expectOld);
  const he = lineEnd(f.t, vs);
  if (m.slice(vs, he).replace(/\{\s*volume\s+"[^"]*"/i, '').trim() !== '') die(rel + ': volume "' + vol + '" header line holds more code');
  const eol = eolOf(f.t, vs), ind = f.t.slice(lineStart(f.t, vs), vs).replace(/[^\t ]/g, '') + '\t';
  f.t = f.t.slice(0, he) + ind + '{thickness ' + fmt(to) + '}\t; ' + comment + ', was no thickness (0)' + eol + f.t.slice(he);
  return { old: 0, state: 'set' };
}

// ---- turn the ray cast off for area body --------------------------------------------------------------------------------
function rayOff(f, rel) {
  const m = mask(f.t);
  if (/\{\s*setting\s+"body"\s*\{\s*ray_cast_thickness\s+0\s*\}/i.test(m)) return 'done';
  const root = m.indexOf('{');                 // root block: {game_entity ...} or {construction ...}
  if (root < 0) die(rel + ': no root block');
  const re = close(m, root);
  if (re < 0) die(rel + ': root not closed');
  const ls = lineStart(f.t, re);
  if (m.slice(ls, re).trim() !== '') die(rel + ': root close } shares a line with code');
  const eol = eolOf(f.t, re);
  const line = '\t{armor {setting "body" {ray_cast_thickness 0}}}\t; ' + STAMP + ': ray cast off for area body, so the own' +
    ' volume figures are read [E], was ray cast on (construction armor_medium, path length x steel equivalent)' + eol;
  f.t = f.t.slice(0, ls) + line + f.t.slice(ls);
  return 'set';
}

// ---- run --------------------------------------------------------------------------------------------------------------
const rows = [];
for (const [def, vol, to, old, live] of A) {
  const rel = '-vehicle/' + def, f = load(rel);
  const r = setVolume(f, rel, vol, to, STAMP + ': ' + LIVE + live + ' [E]', old);
  rows.push([rel, vol, fmt(r.old), fmt(to), r.state, LIVE + live]);
}
for (const [rel, ray, vols] of B) {
  const f = load(rel);
  for (const [vol, [to, tag, why]] of Object.entries(vols)) {
    const r = setVolume(f, rel, vol, to, STAMP + ': ' + why + ' [' + tag + ']', null);
    rows.push([rel, vol, fmt(r.old), fmt(to), r.state, why]);
  }
  if (ray) rows.push([rel, '(area body)', 'ray on', 'ray off', rayOff(f, rel), 'hollow or thin object read as a solid block']);
}

// ---- checks and write -------------------------------------------------------------------------------------------------
const changed = [];
for (const [rel, f] of files) {
  if (f.t === (f.copied ? null : f.orig)) continue;
  const b0 = f.copied ? f.baseBraces : braces(f.orig), b1 = braces(f.t);
  if (b0 !== b1) die(rel + ': brace balance ' + b0 + ' -> ' + b1);
  const e0 = (f.copied ? f.baseEols : eols(f.orig)).split('/'), e1 = eols(f.t).split('/');
  const mixed0 = e0[0] !== e0[1], mixed1 = (+e1[0] !== +e1[1]);
  if (mixed0 !== mixed1) die(rel + ': line endings changed kind ' + e0.join('/') + ' -> ' + e1.join('/'));
  if (f.t !== f.orig || f.copied) changed.push(rel);
  if (WRITE) { fs.mkdirSync(path.dirname(f.p), { recursive: true }); fs.writeFileSync(f.p, f.t, 'latin1'); }
}
const w = [70, 14, 8, 8, 5];
console.log(['object', 'volume', 'old', 'new', 'state'].map((h, i) => h.padEnd(w[i])).join(' ') + ' reason');
for (const r of rows) console.log(r.slice(0, 5).map((c, i) => String(c).padEnd(w[i])).join(' ') + ' ' + r[5]);
const n = (s) => rows.filter((r) => r[4] === s).length;
console.log('\nrows ' + rows.length + ': set ' + n('set') + ', already done ' + n('done') + '; files ' + changed.length +
  ' (base copies ' + [...files.values()].filter((f) => f.copied).length + ')' + (WRITE ? ' WRITTEN' : ' (dry run, --write applies)'));
if (argv.includes('--paths')) for (const r of changed) console.log('robz realism mod 1.31.0/resource/entity/' + r);
