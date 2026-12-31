// common.js: the test vehicles and the test shells, used by all groups. Words come from the real unit and ammo files.
'use strict';

// name in the tests -> [def name, folder]. One vehicle for each kind the owner asked for.
const UNITS = {
  't70':       ['t70', 'tank_light'],               // light tank
  'pz2':       ['pz2f', 'tank_light'],              // light tank
  't34':       ['t34_41', 'tank_medium'],           // medium tank
  'pz4h':      ['pz4h', 'tank_medium'],             // medium tank
  'stug':      ['stug3g', 'tank_medium'],           // casemate, no turret
  'm10':       ['m10wolverine', 'tank_medium'],     // open top
  'tiger':     ['pz6e', 'tank_heavy'],              // heavy tank
  'tiger2':    ['pz6bh', 'tank_heavy'],         // heavy tank
  'is2':       ['is2', 'tank_heavy'],               // heavy tank
  'churchill': ['churchill_mk_vii', 'tank_heavy'],  // heavy tank
  'kv1':       ['kv1', 'tank_heavy'],               // heavy tank
  'kv1_41':    ['kv1_41', 'tank_heavy'],            // heavy tank
  'kv2':       ['kv2', 'tank_heavy'],               // heavy tank
  'brummbar':  ['brummbar', 'tank_heavy'],          // heavy assault gun
  'panther':   ['pz5a', 'tank_medium', 'pz5g'],     // heavy tracks, medium folder
  'jumbo':     ['m4a3e2_jumbo', 'tank_medium'],     // heavy tracks, medium folder
  'turan2':    ['turan2', 'tank_medium'],           // full side skirts
  'zrinyi1':   ['zrinyi1', 'tank_medium'],          // full side skirts
  'matilda2':  ['mk2a', 'tank_medium'],             // full armoured side skirts
  'karl':      ['karlthor', 'cannon'],              // self-propelled mortar on tracks
  '222':       ['sdkfz222', 'btr'],                 // armoured car, open top
  '251':       ['sdkfz251_1', 'btr'],               // half-track
  'truck':     ['zis5', 'car'],                     // truck
  'rocket':    ['bm13', 'car'],                     // rocket truck
  'pak':       ['pak40', 'cannon'],                 // anti-tank gun
  'pak36':     ['pak36', 'cannon'],                // small anti-tank gun
  'aa':        ['flak38', 'cannon'],                // anti-aircraft gun
  'hago':      ['ha-go', 'tank_light'],             // light tank, thin floor
  'lvt4':      ['lvt4', 'tank_light'],              // amphibious carrier, open top
  'tacam_t60': ['tacam_t60', 'tank_light'],         // open tank destroyer
  'nimrod':    ['nimrod', 'tank_light'],            // anti-aircraft tank, open top
  'm4a1':      ['m4a1', 'tank_medium'],             // medium tank, Sherman
  'blitz':     ['blitz3_6', 'car'],                 // truck, Opel Blitz
  'gaz':       ['gazaaa4m', 'car'],                 // truck, GAZ-AAA with four Maxims
  'gmc':       ['gmc_cckw', 'car'],                 // truck, six wheels
  'guntruck':  ['gmc_art', 'car', 'gmc'],           // truck that tows a gun
  'fueltruck': ['gmc_fuel', 'car'],                 // fuel truck
  'jeep':      ['willysmb', 'car'],                 // car
  'kubel':     ['kubel', 'car'],                    // car
  'moto':      ['r12', 'car', 'moto'],              // motorcycle with sidecar
  'm8':        ['m8grayhound', 'btr'],              // armoured car with a load of shells, six wheels
  'm3ht':      ['m3_usa', 'btr'],                   // half-track
  'zgkw':      ['zgkw303f', 'btr'],                 // half-track rocket launcher, car class, not an armoured car
  'np8':       ['np_sdkfz8', 'car'],                // half-track tractor, an armoured car without the tank scripts
  // vehicles of the mine rows (N-894): a load that burns or blows up, or a floor higher over the mine than its core reaches
  'wasp':      ['wasp', 'btr', 'universal_carrier'], // carrier with a flamethrower
  'np251_16':  ['np_sdkfz251_16', 'btr', 'np_sdkfz251_1'], // half-track with flamethrowers
  'stuka':     ['sdkfz251_1_stuka', 'btr'],         // half-track with rocket frames
  'sdkfz4':    ['sdkfz4', 'btr'],                   // half-track rocket launcher
  'wanze':     ['sdkfz301wanze', 'btr'],            // small tracked rocket carrier, car and light tank in one
  'm20':       ['m20', 'btr'],                      // armoured car without a turret
  '232':       ['sdkfz232', 'btr'],                 // armoured car, eight wheels
  'sdkfz7':    ['sdkfz7', 'btr'],                   // half-track tractor
  'sdkfz7_2':  ['sdkfz7_2', 'btr'],                 // half-track with an anti-aircraft gun
  'sdkfz8':    ['sdkfz8', 'btr'],                   // half-track tractor
  'np8flak':   ['np_sdkfz8_flak', 'btr'],           // half-track with the 88
  'lancia':    ['lancia1zm', 'btr', 'lancia1zm'],   // armoured car
  'm15a1':     ['np_m15a1', 'btr', 'm3'],           // half-track with an anti-aircraft gun
  'humber':    ['humber', 'btr'],                    // armoured car with a low floor
  'staghound': ['staghound', 'btr'],                 // armoured car with a low floor
  'ssd':       ['ss-d', 'tank_light'],               // flame tank SS-Ki
  'jagdtiger': ['jagdtiger', 'tank_heavy'],          // heavy tank with a high floor
  'm4a3m':     ['m4a3m', 'tank_medium'],             // Sherman with mine rollers, high floor
  'bm8':       ['bm8-48', 'car'],                    // rocket truck
  'bm31':      ['np_bm31', 'car'],                   // rocket truck
  'nw41':      ['nebelwerfer41', 'cannon'],          // towed rocket launcher
  'nw42':      ['nebelwerfer42', 'cannon'],          // towed rocket launcher
  'browning':  ['browning_stan', 'cannon'],         // machine gun stand
  'maxim':     ['maxim', 'cannon'],                 // machine gun stand
  'mg42':      ['mg42_stan', 'cannon'],             // machine gun stand
};
const unit = (S, n) => S.unit(...UNITS[n]);

// shell words: read from the ammo files of the mod, so a change of a shell tag shows up in the tests
const SHELLS = {
  he20: 'bullet20.ger.zenite.fg', he75: 'bullet75.fg', he100: 'bullet100.rus.fg', he105: 'bullet105.ger.fg', he122: 'bullet122.rus.fg', he150: 'bullet150.ger.fg', he203: 'bullet203',
  ap45: 'bullet45.rus.aphebc', ap57: 'bullet57.rus.aphebc', ap75: 'bullet75.ger.apcbc', ap88: 'bullet88.ger.apcbc', ap88l: 'bullet88.gerl.apcbc', ap122: 'bullet122.rusl.aphebc',
};
const cache = new WeakMap();
function shell(S, n) {
  if (!cache.has(S)) cache.set(S, new Map());
  const m = cache.get(S); if (!m.has(n)) m.set(n, require('./lib.js').shellTags(S, SHELLS[n] || n)); return m.get(n);
}
// words of a gun or launcher (file under resource/set/stuff, as gun/75mm_pak40): the blast of its shell carries them. A word with - before it is taken away
function gunWords(S, name) {
  const dir = name.slice(0, name.lastIndexOf('/') + 1), at = n => ['', '.weapon'].map(e => 'resource/set/stuff/' + dir + n + e).find(k => S.src.get(k.toLowerCase()));
  const read = n => {
    const key = at(n); if (!key) throw new Error('gun file not found: ' + dir + n);
    const text = S.src.get(key.toLowerCase()).toString('latin1').replace(/;[^\n]*/g, ''), out = new Set(), from = text.match(/\{from\s+"([^"]+)"/);
    if (from) { const w = from[1].toLowerCase().split(/\s+/).filter(x => x !== 'weapon'); for (const x of read(w[0] === 'pattern' ? w.slice(1).join('.') + '.pattern' : w.join(' '))) out.add(x); }
    for (const m of text.matchAll(/\{tag\s+((?:"[^"]*"\s*)+)\}/gi)) for (const x of m[1].replace(/"/g, ' ').trim().toLowerCase().split(/\s+/)) if (x[0] === '-') out.delete(x.slice(1)); else out.add(x);
    return out;
  };
  return [...read(name.slice(dir.length))];
}
// the volume of a place: hull, turret, engine, mantlet
function place(L, U, p) {
  if (p === 'hull') return L.vol(U, 'body', ['engine', 'turret']);
  if (p === 'turret') return L.vol(U, 'turret', ['mantlet', 'mantlet1', 'mantlet2']);
  if (p === 'mantlet') return L.vol(U, 'mantlet') || L.vol(U, 'mantlet1');
  return L.vol(U, p);
}
// one living def of every folder of a class (btr, car): the def named as the folder, else the first. -> [folder, def]
function every(L, cls) {
  const fs = require('fs'), dir = L.MOD + '/resource/entity/-vehicle/' + cls;
  return fs.readdirSync(dir).filter(d => fs.statSync(dir + '/' + d).isDirectory()).map(d => { const f = fs.readdirSync(dir + '/' + d).filter(x => /\.def$/.test(x) && !/_x+\.def$/.test(x)); return [d, f.includes(d + '.def') ? d : (f[0] || '').replace('.def', '')]; }).filter(x => x[1]);
}
module.exports = { UNITS, every, unit, SHELLS, shell, gunWords, place };
