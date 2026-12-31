// bots-core.js: plays the bot script of the mod outside the game, for the group "bots".
//
//   cards(mod, year)                 the buy cards of one year preset, all fields, in the order of the list
//   lua(mod, over)                   the four script files as text; over = { 'bot.lua': text } takes a file's place (self test)
//   play({ cards, lua, army, ... })  one bot, one match -> what it bought, what was refused, how long it stood idle
//
// The buy rules follow the engine source (AS64: mp_gameunitmanager.cpp, eBotExports.cpp; the 32-bit game was not read):
//   * cards of one group and one picture number share a place: one is shown, a purchase hides it and shows the next one
//   * a purchase starts the charge of every card of the group again
//   * a hidden or missing card: the game says "bought" and brings nothing. No money, still charging, over a limit: "no"
//   * the squad is reported to the script one tick later; a card of two guns asked for with size 1 comes as two squads
//   * the money comes in as in the presets: 200 at the start, 7000 over 2600 s, a part of lost units is paid back
//   * wave presets (o.wave): one sum every period, the income reads 0, no charge times, nothing paid back
//   * Conquest (o.force): only the cards of the formation can be bought; for any other card the game gives a squad of the
//     formation (ConquestMatch.cpp, Match::standIn), and the script is not told which. Nothing is paid back
// Not modelled: the fight. Squads live for a random time that is the same before and after a change, flags change hands by a
// seeded clock. So the figures compare two versions of the script. They are no forecast of a real match.
'use strict';
const fs = require('fs'), path = require('path'), L = require('./luabox.js');
const TOOLS = process.env.ARSENAL_TOOLS || 'C:/dev/as64/src/tools';
const { read } = require(TOOLS + '/lib/sdlx.js');
const UNITS = 'resource/set/multiplayer/units/', LUA = 'resource/script/multiplayer/';
const FILES = ['bot.lua', 'bot.data.lua', 'flag_sectors.lua', 'gun_ratings.lua'];
const YEARS = { 41: ['units_41', ['41']], 42: ['units_42', ['42']], 43: ['units_43', ['43']], 44: ['units_44-45', ['44', 'y44']], 45: ['units_45', ['45', 'y45']], '44-45': ['units_44-45', ['44', '45', 'sf']] };
const ARMIES = ['eng', 'usa', 'rus', 'rus_guard', 'ger', 'ger_ss', 'ger2', 'jap', 'axis_minor'];
const TICKS = 20;                                                          // script ticks per second (a real log shows 21)
const text = n => n == null ? '' : n.value !== undefined ? String(n.value) : n.text;

// ---------------------------------------------------------------- buy cards
const listCache = new Map();
function cards(mod, year) {
  const [list, words] = YEARS[year], id = mod + '|' + list; let all = listCache.get(id);
  if (!all) {
    all = new Map(); const open = key => { const f = path.join(mod, key); return fs.existsSync(f) ? { buf: fs.readFileSync(f), file: key, key } : null; };
    const key = UNITS + list + '.set', tree = read(open(key).buf, { file: key, key, open: p => open(typeof p === 'string' ? p : p.key), onError() {} });
    const walk = items => { for (const it of items) {
      if (it.k === 'MOD') { walk(it.items); continue; } if (it.k !== 'BLOCK' || it.disabled) continue;
      const h = it.items[0]; if (!h) continue;
      if (h.k !== 'STRING') { if (h.k === 'IDENT' && h.text === 'units') walk(it.items.slice(1)); continue; }
      const name = text(h).toLowerCase(); let c = all.get(name); if (!c) all.set(name, c = { name, tags: new Set([name]), content: '', charge: 0, fore: 0, cost: 0, cp: 0, icon: 0, group: '', button: '' });
      for (const x of it.items.slice(1)) { if (x.k !== 'BLOCK') continue; const k = (x.tag || '') + text(x.items[0]), v = x.items.slice(1).map(text).join(' ');
        if (k === 'tags') v.toLowerCase().split(/\s+/).filter(Boolean).forEach(t => c.tags.add(t)); else if (k in c && typeof c[k] === 'number') c[k] = parseFloat(v) || 0; else if (k in c) c[k] = v; else if (k === 'not_for_sale') c.off = true; else if (k === 'remove') c.remove = true; }
    } };
    walk(tree.root.items); for (const [n, c] of all) if (c.remove) all.delete(n);
    for (const c of all.values()) { if (!c.content) { c.total = c.cp; continue; } c.total = 0; for (const w of c.content.replace(/[()]/g, ' ').split(/\s+/).filter(Boolean)) { if (w === '*') c.total += c.cp; else { const [n, k] = w.split(':'), p = all.get(n.toLowerCase()); if (p && p !== c) c.total += p.cp * (k ? +k : 1); } } }
    listCache.set(id, all);
  }
  return { all, sold: army => [...all.values()].filter(c => c.tags.has(army) && words.some(w => c.tags.has(w))) };
}

// ---------------------------------------------------------------- the shop of one player
class Shop {
  constructor(list, o) {
    this.o = o; this.t = 0; this.places = []; this.by = new Map(); this.money = 200 * o.mp; this.limit = this.money; this.back = 0; this.spentCp = 0; this.cp = 120 * o.cp; this.rate = 0;
    this.left = { flamethrower: 3, officer: 2, super_officer: 1, sniper_h_g: 10, sniper_h_ss: 20, sp: 1, heavyaa: 2, 'only-one': 1, super_persh: 1 };
    this.grow = '0.65 0.65 0.65 0.70 0.70 0.70 0.75 0.75 0.75 0.80 0.80 0.80 0.80 0.80 0.80 0.85 0.85 0.85 0.90 0.90 0.90 0.90 0.90 0.90 1.00'.split(' ').map(Number);
    this.speed = 25 * 6800 / (2600 * this.grow.reduce((a, b) => a + b, 0));
    if (o.wave) { this.money = o.wave.start; this.waves = 0; }
    if (o.force) { list = o.force.map(c => ({ ...c, icon: 0 })); this.turn = 0; }                                  // its cards do not take turns
    for (const c of list) { const p = { c, hidden: c.icon !== 0 && this.places.some(q => !q.hidden && q.c.group === c.group && q.c.icon === c.icon), end: o.wave ? 0 : c.charge * (1 - c.fore) }; this.places.push(p); this.by.set(c.name, p); }
  }
  step(dt) {
    this.t += dt; if (this.o.wave) { const w = this.o.wave; if (this.t >= (this.waves + 1) * w.period) { this.waves++; this.money = Math.min(this.money + w.sum, 10000); } return; }
    const pts = [0, 30, 40, 50, 70, 80, 90], rates = [2.25, 1.875, 0.75, 0.5, 0.4, 0.3, 0.2]; let r = rates[0]; pts.forEach((p, i) => { if (this.spentCp >= p) r = rates[i]; }); r *= this.o.payback;
    this.rate = 0; if (this.back > 0) { const a = Math.min(r * dt, this.back); this.back -= a; this.money += a; this.rate += r; }
    if (this.t < 2600) { const g = this.speed * this.grow[Math.min(24, Math.floor(25 * this.t / 2600))] * this.o.mp; this.limit = Math.min(this.limit + g * dt, 7000 * this.o.mp); this.money = Math.min(this.money + g * dt, Math.max(this.limit, this.money)); this.rate += g; }
  }
  // the card the game takes for the one asked for: another one only in Conquest
  give(name) {
    const f = this.o.force, asked = f && !this.by.has(name) && this.o.all.get(name); if (!asked) return name;
    const foot = c => !!c.content && c.content.split(/\s+/).filter(Boolean).every(w => w.includes('/')), turn = this.turn++;
    for (const from of [f.filter(c => c.button === asked.button), f.filter(c => foot(c) === foot(asked)), f]) if (from.length) return from[turn % from.length].name;
  }
  // 'missing' and 'hidden' are the two cases where the game answers true and brings nothing
  ask(name) {
    const p = this.by.get(name); if (!p) return 'missing'; if (p.hidden || p.c.off) return 'hidden'; if (p.end > this.t) return 'charging';
    if (this.cp - this.spentCp < p.c.total) return 'points'; const k = Object.keys(this.left).find(x => p.c.tags.has(x)); if (k && this.left[k] <= 0) return 'limit'; return p.c.cost > this.money ? 'money' : 'ok';
  }
  buy(name) {
    const p = this.by.get(name), c = p.c; this.money -= c.cost; this.spentCp += c.total; const k = Object.keys(this.left).find(x => c.tags.has(x)); if (k) this.left[k]--;
    let next = null; const same = []; for (const q of this.places) if (q.c.group === c.group) { q.end = this.t + (this.o.wave ? 0 : q.c.charge); if (c.icon !== 0 && q.c.icon === c.icon) { if (q !== p) { if (!next) next = q; } else next = null; same.push(q); } }
    if (same.length) { p.hidden = true; (next || same[0]).hidden = false; } return c;
  }
  lose(c) { this.spentCp -= c.total; if (!this.o.wave && !this.o.force) this.back += c.cost; }
}

// ---------------------------------------------------------------- one bot, one match
const mulberry = a => () => { a |= 0; a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
const lua = (mod, over) => Object.fromEntries(FILES.map(f => [f, over && over[f] !== undefined ? over[f] : fs.readFileSync(path.join(mod, LUA, f), 'latin1')]));
const ROLE = { infantry: 'squads', tank: 'tanks', 'heavy-tank': 'tanks', 'at-tank': 'tank hunters', 'artillery-tank': 'artillery', vehicle: 'vehicles', 'aa-tank': 'vehicles', 'at-infantry': 'teams', mg: 'teams', mortar: 'teams', sniper: 'teams', officer: 'officers', airborne: 'squads', cannon: 'guns' };

// o: cards, lua, army, seconds, seed, map, flags [{name, x, y}], team, playerId, teamSize, log (text of game.log), players,
//    wave ({ start, sum, period }: a wave preset), force (list of cards: a Conquest formation), tanksFrom (second of the first enemy tank),
//    crews (true: AS64 1.3.0 Enhanced, whose crews push guns; else the file gun_crews is not there)
function play(o) {
  const rnd = mulberry(o.seed || 1), life = mulberry((o.seed || 1) * 7919), war = mulberry((o.seed || 1) * 104729);
  const shop = new Shop(o.cards.sold(o.army), { mp: o.mp || 1, cp: 1, payback: 2, wave: o.wave, force: o.force, all: o.cards.all }), R = { bought: {}, roles: {}, refused: 0, why: {}, empty: 0, idle: 0, alerts: {}, errors: [], lines: [], list: [], orders: {}, scans: 0, parked: {} };
  const flags = (o.flags || []).map(f => ({ name: f, occupant: '' })), squads = new Map(), handlers = {}; let now = 0, wait = null, id = 100, last = 0, log = o.log || '', timers = [], pend = '', flushed = 0;   // game.log reaches the disk every 32 KB or 250 s
  const note = s => { if (o.keep) R.lines.push(s); if (/ALERT/.test(s)) { const k = s.replace(/^\[AISPAWN\] /, '').replace(/[=]?\d+/g, ''); R.alerts[k] = (R.alerts[k] || 0) + 1; } pend += '[LUA] ' + s + '\n'; if (pend.length > 32768 || now - flushed > 250) { log += pend; pend = ''; flushed = now; } };
  const box = L.box({ readFile: n => { const f = n.split('/').pop(); if (f !== 'gun_crews') return o.lua[f + '.lua']; if (!o.crews) throw new Error('no repository file ' + n); return 'return { push = true, barrage = true }'; }, print: note, now: () => 1000000 + Math.floor(now), random: rnd, getenv: n => n === 'USERPROFILE' ? 'C:\\u' : undefined,
    open: f => /\\u\\Documents.*game\.log$/.test(f) ? log : undefined, onCaught: e => R.errors.push('caught: ' + e.message) });
  const self = f => (s, ...a) => f(...a), noflags = () => { const t = new L.Table(); flags.forEach((f, i) => t.set(i + 2, L.table(f))); return t; };
  const api = new L.Table(), obj = (n, m) => { const t = new L.Table(); for (const k of Object.keys(m)) t.set(k, m[k]); api.set(n, t); return t; };
  obj('Instance', { team: o.team || 'a', enemyTeam: (o.team || 'a') === 'a' ? 'b' : 'a', army: o.army, teamSize: o.teamSize || 1, hostId: 3, playerId: o.playerId || 1 });
  const scene = obj('Scene', { IsSquadExists: self(s => [squads.has(s)]) });
  scene.meta = new L.Table(); scene.meta.set('__index', (t, k) => k === 'Flags' ? [noflags()] : k === 'Squads' ? [L.table(Object.assign([], [...squads.keys()]))] : [undefined]);
  obj('Commands', {
    EnemyHasTanks: self(() => { R.scans++; return [now >= (o.tanksFrom === undefined ? 240 : o.tanksFrom)]; }), Income: self(() => [shop.rate]), CaptureFlag: self((s, f) => { R.orders[f] = (R.orders[f] || 0) + 1; if (squads.has(s)) squads.get(s).ordered = true; if (o.onOrder) o.onOrder(s, f, now, flags); return []; }), SayChat: self(() => []),
    Spawn: self((name, size) => {
      if (wait) { R.refused++; R.why.busy = (R.why.busy || 0) + 1; return [false]; }
      const asked = name; name = shop.give(name); const a = shop.ask(name); if (a === 'missing') note('DBG: Spawning Unit Not found - ' + name);
      if (a === 'missing' || a === 'hidden') { R.empty++; R.why[a] = (R.why[a] || 0) + 1; R.lost = R.lost || {}; R.lost[name] = (R.lost[name] || 0) + 1; return [true]; }
      if (a !== 'ok') { R.refused++; R.why[a] = (R.why[a] || 0) + 1; return [false]; }
      const c = shop.buy(name); wait = { c, asked, id: ++id, pair: size === 1 && (c.content || '').split(/\s+/).filter(w => w === '*' || !/[()]/.test(w) && !w.includes(':')).length === 2 }; R.idle += Math.max(0, now - last - 20); last = now; R.bought[name] = (R.bought[name] || 0) + 1; return [true];
    }),
  });
  // squads that lived a minute or more without a single order, by the card that was asked for
  const parked = s => { if (!s.ordered && Math.min(now, s.end) - s.from >= 60) R.parked[s.asked] = (R.parked[s.asked] || 0) + 1; };
  let timer = 0; const addTimer = (f, ms) => { timers.push({ f, at: now + ms / 1000, id: ++timer }); return [timer]; }, kill = i => { timers = timers.filter(t => t.id !== i); return []; };
  obj('Events', { Subscribe: self((e, f) => { handlers[e] = f; return []; }), Unsubscribe: self(() => []), SetTimer: self(addTimer), KillTimer: self(kill), SetQuantTimer: self(addTimer), KillQuantTimer: self(kill),
    GameStart: 'start', GameEnd: 'end', Quant: 'quant', GameSpawn: 'spawn', GameStop: 'stop' });
  box.G.set('BotApi', api);
  const call = (n, a) => { if (!handlers[n]) return; try { handlers[n](a === undefined ? undefined : L.table(a)); } catch (e) { R.errors.push(n + ' at ' + now.toFixed(1) + ' s: ' + e.message); } };
  try { box.run(o.lua['bot.lua'], 'bot.lua'); } catch (e) { R.errors.push('load: ' + e.message); return R; }
  const units = L.js(box.G.get('Purchases'))[0].Units, places = box.G.get('CardPlaces') ? L.js(box.G.get('CardPlaces')) : {}, info = {};
  for (const u of Object.values(units[o.army] || {})) for (const n of [u.unit, ...Object.values(places[u.unit] || {}).flatMap(s => typeof s === 'string' ? [s] : Object.values(s))]) if (!info[n.toLowerCase()]) info[n.toLowerCase()] = u;
  call('start'); if (o.others) note(o.others);
  const dt = 1 / TICKS;
  for (let i = 1; i <= (o.seconds || 1800) * TICKS && R.errors.length < 5; i++) {
    now = i * dt; shop.step(dt);
    if (i % TICKS === 0) {
      for (const [s, u] of squads) if (u.end <= now) { parked(u); squads.delete(s); shop.lose(u.c); }
      if (now > 45) for (const f of flags) if (war() < 1 / 100) f.occupant = war() < 0.5 ? 'a' : 'b';
    }
    if (wait && !wait.sent) wait.sent = true; else if (wait) { const w = wait; wait = null; const u = info[w.c.name] || { class: 'infantry' }, big = !['squads', 'teams', 'officers'].includes(ROLE[u.class]);
      squads.set(w.id, { c: w.c, asked: w.asked, from: now, end: now + (big ? 240 : 120) * (0.5 + 1.5 * life()) }); const role = /^(riflemans2(b|_40)?|zb_24rifle(_45)?)\(/.test(w.c.name) ? 'single men' : u.class === 'artillery-tank' && u.assault ? 'assault guns' : ROLE[u.class] || u.class; R.roles[role] = (R.roles[role] || 0) + 1; R.list.push([now, w.c.name, role]); call('spawn', { squadId: w.id });
      if (w.pair) { squads.set(++id, { c: { total: 0, cost: 0 }, asked: w.asked, from: now, end: squads.get(w.id).end }); call('spawn', { squadId: id }); }
      if (role === 'guns') { const G = box.G.get('Context').get('Guns'); R.gunsAlive = Math.max(R.gunsAlive || 0, G.keys().length); } }
    const due = timers.filter(t => t.at <= now); if (due.length) { timers = timers.filter(t => t.at > now); for (const t of due) try { t.f(); } catch (e) { R.errors.push('timer: ' + e.message); } }
    call('quant');
  }
  for (const u of squads.values()) parked(u);
  R.idle = Math.round(R.idle + Math.max(0, now - last - 20)); R.money = Math.round(shop.money); R.box = box; return R;
}
module.exports = { cards, lua, play, Shop, YEARS, ARMIES, FILES, LUA };
