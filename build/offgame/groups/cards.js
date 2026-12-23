// cards: the buy lists of every year, read and merged the way the game does (include, define, repeat by name).
// A fault here means: a unit is missing from the buy menu, or a card that brings nothing, without any line in game.log.
// Expected: open item N-873 (Lancia 1ZM, Breda M31). Seen in game: 44-45, all nine armies, the cards shown are the cards read here.
'use strict';
const fs = require('fs'), path = require('path'), L = require('../lib.js');
const TOOLS = process.env.ARSENAL_TOOLS || 'C:/dev/as64/src/tools';
const { read } = require(TOOLS + '/lib/sdlx.js');
const BASE = 'resource/set/multiplayer/';
const LISTS = ['units_41', 'units_42', 'units_43', 'units_44-45', 'units_45'];
const ARMIES = ['ger', 'ger_ss', 'ger2', 'jap', 'axis_minor', 'usa', 'eng', 'rus', 'rus_guard'];
const text = n => n == null ? '' : n.value !== undefined ? String(n.value) : n.text;

// one list -> { cards: name -> { tags, content }, capital: repeats typed with a capital letter, missing: files that are not there }
function load(mod, list, edits) {
  const cards = new Map(), capital = [], missing = [];
  const open = key => {
    const f = path.join(mod, key); if (!fs.existsSync(f)) return null;
    let buf = fs.readFileSync(f);
    for (const e of edits || []) if (e.file.toLowerCase() === key.toLowerCase()) { const s = buf.toString('latin1'); if (!s.includes(e.from)) throw new Error('self test: text not found in ' + key); buf = Buffer.from(s.replace(e.from, () => e.to), 'latin1'); }
    return { buf, file: key, key };
  };
  const key = BASE + 'units/' + list + '.set', top = open(key); if (!top) throw new Error('no file ' + key);
  const tree = read(top.buf, { file: key, key, open: p => { const q = typeof p === 'string' ? p : p.key, x = open(q); if (!x) missing.push(q); return x; }, onError() {} });
  const walk = items => { for (const it of items) {
    if (it.k === 'MOD') { walk(it.items); continue; }
    if (it.k !== 'BLOCK' || it.disabled) continue;
    const h = it.items[0]; if (!h) continue;
    if (h.k !== 'STRING') { if (h.k === 'IDENT' && h.text === 'units') walk(it.items.slice(1)); continue; }
    const name = text(h), low = name.toLowerCase(); let c = cards.get(low);
    if (c && name !== low) capital.push(name);                         // the game compares the name as typed with the lower-case one
    if (!c) cards.set(low, c = { name, tags: new Set([low]), content: '' });
    for (const x of it.items.slice(1)) { if (x.k !== 'BLOCK') continue;
      const k = (x.tag || '') + text(x.items[0]), v = x.items.slice(1).map(text).join(' ');
      if (k === 'tags') v.toLowerCase().split(/\s+/).filter(Boolean).forEach(t => c.tags.add(t)); else if (k === 'content') c.content = v; }
  } };
  walk(tree.root.items); return { cards, capital, missing };
}

function run(S, K, o) {
  const mod = (o && o.mod) || L.MOD;
  for (const list of LISTS) {
    const R = load(mod, list, o && o.edits), at = BASE + 'units/' + list + '.set', C = [...R.cards.values()];
    K.is(list + ': files that are read and not there', [...new Set(R.missing)].join(' ') || 'none', 'none', at);
    K.is(list + ': repeated cards typed with a capital letter (they hide the unit)', R.capital.join(' ') || 'none', 'none', at);
    K.is(list + ': cards with a capital letter in a content part (not counted, not spawned)', C.filter(c => /[A-Z]/.test(c.content)).map(c => c.name).join(' ') || 'none', 'none', at);
    for (const a of ARMIES) { const n = C.filter(c => c.tags.has(a)).length; K.is(list + ', ' + a + ': has cards', n > 0, true, at); K.value ? K.value(list + ' ' + a + ' cards', n) : 0; }
  }
}
module.exports = { about: 'buy lists of every year: no hidden cards, no capital letters where the game does not take them', run, alone: true, load,
  breaks: [{ what: 'a repeated card name typed with a capital letter (robz_capture_weight.inc)', edits: [{ file: 'resource/set/multiplayer/units/robz_capture_weight.inc', from: '"lancia1zm"', to: '"Lancia1ZM"' }] }] };
