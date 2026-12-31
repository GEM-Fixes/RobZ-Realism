// bots: plays the bot script of the mod outside the game (bots-core.js) and checks that a bot can buy what it asks for.
// A fault here means: bots that stand idle, buy each main tank once per match, or march to one flag; none of it gives an error.
// Not covered: the fight itself. The numbers of bought units are for comparing two versions, they are no forecast of a match.
'use strict';
const B = require('../bots-core.js'), L = require('../lib.js'), box = require('../luabox.js');
const DIR = B.LUA, DATA = DIR + 'bot.data.lua', BOT = DIR + 'bot.lua', FLAGS = DIR + 'flag_sectors.lua';
const F5 = ['f1', 'f2', 'f3', 'f4', 'f5'], F11 = [...F5, 'f6', 'f7', 'f8', 'f9', 'f10', 'f11'];
const start = map => 'Starting "multi/' + map + ':battle_zones"\n';
const list = a => a.length ? a.join('; ') : 'none';
const flat = place => Object.values(place).map(s => typeof s === 'string' ? [s] : Object.values(s));
const HARMLESS = /caught: (bad argument to pairs|no repository file \/script\/multiplayer\/gun_crews)/;   // the probe of the script looks for fields that are not there; gun_crews stands in the as64 folder alone

// the matches that are played: army, year, tanks bought in 30 minutes at most (one bot alone in its team)
const MATCHES = [['ger', '41', 12], ['ger', '44', 14], ['rus', '44', 20], ['jap', '42', 12], ['axis_minor', '44', 14], ['usa', '44-45', 16], ['ger_ss', '45', 14]];

// one wave preset for each army
const WAVES = [['eng', '42'], ['usa', '44-45'], ['rus', '43'], ['rus_guard', '44'], ['ger', '44-45'], ['ger_ss', '45'], ['ger2', '44'], ['jap', '42'], ['axis_minor', '44']];
const ROLES = new Set(['tank', 'heavy-tank', 'vehicle']);

function run(S, K, o) {
  const mod = (o && o.mod) || L.MOD, lua = B.lua(mod);
  for (const e of (o && o.edits) || []) { const n = e.file.split('/').pop(); if (!e.file.startsWith(DIR)) continue; if (!lua[n].includes(e.from)) throw new Error('self test: text not found in ' + n); lua[n] = lua[n].replace(e.from, () => e.to); }
  const shops = Object.fromEntries(Object.keys(B.YEARS).map(y => [y, B.cards(mod, y)])), sold = {};
  for (const a of B.ARMIES) { sold[a] = {}; for (const y in shops) sold[a][y] = new Map(shops[y].sold(a).map(c => [c.name, c])); }

  // ---- the table CardPlaces: every name is a card, and one step holds exactly the cards of one place of the buy menu
  const b = box.box({ readFile: n => lua[n.split('/').pop() + '.lua'], print() {}, now: () => 0, random: Math.random }); b.run(lua['bot.data.lua'], 'bot.data.lua'); b.run(lua['flag_sectors.lua'], 'flag_sectors.lua');
  const G = n => box.js(b.G.get(n)), places = G('CardPlaces'), cappers = G('CapperUnits'), roster = G('Purchases')[0].Units, wrong = [], mixed = [], short = [], unused = new Set(Object.keys(places));
  for (const a of B.ARMIES) {
    const have = n => Object.values(sold[a]).some(m => m.has(n)), capper = cappers[a] || 'riflemans2(' + a + ')', units = [...new Set([...Object.values(roster[a]).map(u => u.unit), capper])];
    if (!have(capper)) wrong.push(a + ' ' + capper);
    for (const u of units) {
      const steps = places[u] ? flat(places[u]) : [[u.toLowerCase()]]; unused.delete(u);
      for (const step of steps) {
        if (places[u]) for (const n of step) if (!have(n)) wrong.push(a + ' ' + n);
        for (const y in sold[a]) {
          const here = step.map(n => sold[a][y].get(n)).filter(Boolean); if (!here.length) continue; const c = here[0];
          if (here.some(x => x !== c && (x.group !== c.group || x.icon !== c.icon || !c.icon))) mixed.push(y + ' ' + c.name);
          if (c.icon) for (const x of sold[a][y].values()) if (x.group === c.group && x.icon === c.icon && !step.includes(x.name)) short.push(y + ' ' + c.name + ' without ' + x.name);
          break;                                                              // the first step that is sold is the one the bot uses
        }
      }
    }
  }
  K.is('cards of CardPlaces that no year sells', list([...new Set(wrong)]), 'none', DATA);
  K.is('lines of CardPlaces for no unit of a roster', list([...unused]), 'none', DATA);
  K.is('steps with cards of different places in the menu', list([...new Set(mixed)]), 'none', DATA);
  K.is('steps that miss a card of their place', list([...new Set(short)]), 'none', DATA);

  // ---- every army has its single soldier in every year, and no unit of a roster is without a card in all years
  const cardsOf = u => places[u] ? flat(places[u]).flat() : [u.toLowerCase()], lone = [], never = [];
  for (const a of B.ARMIES) {
    const years = Object.keys(sold[a]).filter(y => sold[a][y].size), capper = cardsOf(cappers[a] || 'riflemans2(' + a + ')');
    for (const y of years) if (!capper.some(n => sold[a][y].has(n))) lone.push(a + ' ' + y);
    for (const u of new Set(Object.values(roster[a]).map(r => r.unit))) if (!cardsOf(u).some(n => years.some(y => sold[a][y].has(n)))) never.push(a + ' ' + u);
  }
  K.is('armies and years without a single soldier for empty flags', list(lone), 'none', DATA);
  K.is('units of a roster that no year sells', list(never), 'none', DATA);

  // ---- matches of 30 minutes
  for (const [army, year, most] of MATCHES) {
    const R = B.play({ cards: shops[year], lua, army, flags: F11, seed: 1, seconds: 1800, log: start('2v2_bastogne') }), at = army + ' ' + year + ': ';
    K.is(at + 'script errors', list(R.errors.filter(e => !HARMLESS.test(e))), 'none', BOT);
    K.is(at + 'cards that brought nothing more than twice', list(Object.entries(R.lost || {}).filter(e => e[1] > 2).map(e => e[0] + ' x' + e[1])), 'none', BOT);
    K.below(at + 'cards asked for while the menu shows another one', (R.why || {}).hidden || 0, 1, BOT);
    K.below(at + 'seconds without a purchase (over 20 s each)', R.idle, 700, BOT);
    K.below(at + 'tanks bought', R.roles.tanks || 0, most, BOT);
    K.below(at + 'officers bought', R.roles.officers || 0, 2, BOT);
    K.is(at + 'buys single soldiers for empty flags', (R.roles['single men'] || 0) > 0, true, DATA);
    for (const k of ['squads', 'teams']) K.value(at + k, R.roles[k] || 0);
  }

  // ---- armies whose single soldier has another card in one year
  for (const [army, year] of [['axis_minor', '45'], ['jap', '41']]) {
    const R = B.play({ cards: shops[year], lua, army, flags: F11, seed: 1, seconds: 600, log: start('2v2_bastogne') });
    K.is(army + ' ' + year + ': buys single soldiers for empty flags', (R.roles['single men'] || 0) > 0, true, DATA);
  }

  // ---- the question for enemy tanks: the game looks through all actors, so once a second at most
  {
    const R = B.play({ cards: shops['44'], lua, army: 'ger', flags: F11, seed: 1, seconds: 600, tanksFrom: 1e9, log: start('2v2_bastogne') });
    K.below('questions for enemy tanks in 600 s without any', R.scans, 602, BOT);
  }

  // ---- wave presets: the income reads 0, the money comes in one sum per period
  for (const [army, year] of WAVES) {
    const R = B.play({ cards: shops[year], lua, army, flags: F11, seed: 1, seconds: 1200, log: start('2v2_bastogne'), wave: { start: 2000, sum: 2000, period: 300 } }), at = army + ' ' + year + ', wave preset: ';
    K.is(at + 'script errors', list(R.errors.filter(e => !HARMLESS.test(e))), 'none', BOT);
    K.is(at + 'buys tanks', (R.roles.tanks || 0) > 0, true, BOT);
    K.value(at + 'tanks', R.roles.tanks || 0);
  }

  // ---- Conquest: the game gives other squads than the bot asked for; none of them may stand without an order
  for (const [army, year] of [['ger', '43'], ['rus', '44']]) {
    // a formation of ten cards that the bot does not know by name, without an officer: foot squads, tanks and vehicles
    const known = new Set(Object.values(roster[army]).flatMap(u => cardsOf(u.unit))), all = [...sold[army][year].values()].filter(c => c.content && c.cost > 0 && !known.has(c.name) && !c.tags.has('officer'));
    const foot = all.filter(c => !/[()*]/.test(c.content)).slice(0, 5), cars = [...sold[army][year].values()].filter(c => !c.tags.has('officer') && ROLES.has((Object.values(roster[army]).find(u => u.unit === c.name) || {}).class)).slice(0, 5);
    const R = B.play({ cards: shops[year], lua, army, flags: F11, seed: 1, seconds: 1800, log: start('2v2_bastogne') + 'Conquest: players: x side 1\n', force: [...foot, ...cars], crews: true }), at = army + ' ' + year + ', Conquest: ';
    K.is(at + 'script errors', list(R.errors.filter(e => !HARMLESS.test(e))), 'none', BOT);
    K.is(at + 'squads without an order for a minute, by the card asked for', list(Object.entries(R.parked).map(e => e[0] + ' x' + e[1])), 'none', BOT);
    K.value(at + 'squads and vehicles bought', R.list.length);
  }

  // ---- towed guns: only where the crews push them (AS64 1.3.0 Enhanced), few at a time, one flag each
  const all = { with: 0, without: 0 }, armour = R => ['tanks', 'tank hunters', 'assault guns'].reduce((n, k) => n + (R.roles[k] || 0), 0);
  for (const [army, year] of MATCHES) {
    const at = army + ' ' + year + ', towed guns: ', go = crews => B.play({ cards: shops[year], lua, army, flags: F11, seed: 1, seconds: 1800, log: start('2v2_bastogne'), crews }), no = go(false), yes = go(true);
    K.is(at + 'bought where crews do not push', no.roles.guns || 0, 0, BOT);
    K.is(at + 'script errors', list(yes.errors.filter(e => !HARMLESS.test(e))), 'none', BOT);
    K.is(at + 'bought where crews push', (yes.roles.guns || 0) > 0, true, BOT);
    K.below(at + 'standing at once', yes.gunsAlive || 0, 7, BOT);
    all.with += armour(yes); all.without += armour(no);
  }
  K.is('towed guns: armour of all these matches with guns is 75 % or more of that without (' + all.with + ' / ' + all.without + ')', all.with >= 0.75 * all.without, true, BOT);

  // ---- the seat of a bot in its team, for both orders of the lobby list
  const probe = t => t.map((s, i) => '[LUA] [AISPAWN] START_PROBE team=' + s + ' enemyTeam=' + (s === 'a' ? 'b' : 'a') + ' army=ger teamSize=2 hostId=1 playerId=' + (i + 1) + ' players=nil\n').join('');
  const text = s => 'START_PROBE team=a enemyTeam=b playerId=9 \n' + start('x') + probe([...s]) + 'MARK;', bots = B.play({ cards: shops['44'], lua, army: 'ger', flags: F5, seconds: 1, log: start('x') }).box.G;
  for (const s of ['abab', 'aabb', 'abababab', 'aaaabbbb', 'bbaa']) {
    const seats = [...s].map((t, i) => bots.get('SeatFromLog')(text(s), t, i + 1, 'MARK;')), guns = t => seats.filter((x, i) => s[i] === t && bots.get('AssaultGunDesignatedFor')(s.length / 2, x[0])[0]).length;
    K.is('lobby ' + s + ': seats', seats.map((x, i) => s[i] + x.join('/')).join(' '), [...s].map((t, i) => t + ([...s.slice(0, i)].filter(q => q === t).length + 1) + '/' + s.length / 2).join(' '), BOT);
    K.is('lobby ' + s + ': assault gun bots, team a and b', guns('a') + ' ' + guns('b'), s.length / 4 + ' ' + s.length / 4, BOT);
  }
  K.is('seat before the log is on disk', bots.get('SeatFromLog')('nothing yet', 'a', 1, 'MARK;')[0], undefined, BOT);

  // ---- the flag table, and a map that is not in it
  const S1 = G('Sectors'), bad = []; let n = 0;
  for (const [map, e] of Object.entries(S1)) { n++; const f = e.flags, k = Object.keys(f); if (k.length < 2) bad.push(map + ' flags'); for (const t of 'ab') if (!Object.keys(e.bases).some(x => x[0] === t)) bad.push(map + ' no spawn of ' + t);
    for (const x of k) { const g = f[x]; if (!Number.isFinite(g.x + g.y + g.axis)) bad.push(map + ' ' + x); for (const q of Object.values(g.nb || {})) if (!f[q]) bad.push(map + ' ' + x + ' -> ' + q); } }
  K.is('maps in flag_sectors.lua', n, 241, FLAGS); K.is('faulty map entries', list(bad), 'none', FLAGS);
  const first = [1, 2, 3, 4].map(p => { const g = B.play({ cards: shops['44'], lua, army: 'ger', flags: F11, seconds: 2, playerId: p, teamSize: 4, log: start('no_such_map') }).box.G, t = box.js(g.get('Context').get('FlagTurn')); return F11.find(f => t[f] === 0); });
  K.is('map without data: bots that start at different flags, of 4', new Set(first).size, 4, BOT);
}
module.exports = { about: 'the bot script played outside the game: cards it asks for, towed guns, seats in the team, flag table', run, alone: true,
  breaks: [
    { what: 'the bot refuses tanks while the income reads 0', edits: [{ file: BOT, from: 'return income <= 0 or income >=', to: 'return income >=' }] },
    { what: 'the bot asks for an officer in Conquest', edits: [{ file: BOT, from: '	if Context.StandIns then return nil end\r\n', to: '' }] },
    { what: 'the answer about enemy tanks is not kept', edits: [{ file: BOT, from: 'now - Context.TanksAt >= 1 then', to: 'true then' }] },
    { what: 'a single soldier that no year sells', edits: [{ file: DATA, from: '"riflemans2(jap)", "riflemans2b(jap)"', to: '"riflemans2(jap)"' }] },
    { what: 'a card name in CardPlaces that is not in the buy lists', edits: [{ file: DATA, from: '"pz4g_42"', to: '"pz4g_1942"' }] },
    { what: 'the bot does not step to the next card of a place', edits: [{ file: BOT, from: '	state.known[card] = true\r\n	for name in pairs(state.known) do state.gone[name] = nil end\r\n	NextCard(state)\r\n', to: '	state.known[card] = true\r\n' }] },
  ] };
