// repair: every part that can be repaired has a place where a soldier can stand and reach it.
// Expected: owner 2026-12-22 "Make sure all repair spots are easily reachable and the vehicle does not obstruct".
// The geometry is worked out by repair-core.js in its own process, before the scripts are loaded (memory).
'use strict';
const fs = require('fs'), os = require('os'), path = require('path'), cp = require('child_process');
const WHERE = 'unit def, macros robz_repair_spot and robz_repair_spot_on (robz_repair_spots.inc)';
// known units with parts that have no volume, so nobody can repair them. Accepted on 2026-12-22 as the repair work left them:
const KNOWN = [
  [/^resource\/entity\/-vehicle\/(airborne|airdrop)\//, 'aircraft and air drop spawners'],
  [/\/ammo_box_[^/]*\.def$/, 'ammunition boxes'],
  [/\/84_smoke_off_map\.def$/, 'off-map smoke, no vehicle on the map'],
  [/\/(a6m_m21_86|bf109g|il-2|ju-52|p-51mustang)_single\.def$/, 'aircraft'],
  [/\/k50_tractor\.def$/, 'tractor without a gun: turret and mantlet come from the shared part list'],
  [/\/np_sdkfz8(_single)?\.def$/, 'tractor without a gun: turret, gun and mantlet come from the shared part list'],
];
function job(o) {
  const out = path.join(os.tmpdir(), 'robz_repair_' + process.pid + '.json');
  const r = cp.spawnSync(process.execPath, ['--max-old-space-size=1000', path.join(__dirname, '../repair-core.js'), out], { env: Object.assign({}, process.env, { REPAIR_JOB: JSON.stringify(o) }), encoding: 'utf8', maxBuffer: 1e8 });
  if (r.status) throw new Error('repair-core.js: ' + String(r.stderr).slice(0, 600));
  const R = JSON.parse(fs.readFileSync(out)); fs.unlinkSync(out); return R;
}
function run(S, K, o) {
  for (const mode of o.allModes ? ['mp', 'sp'] : ['mp']) {
    const R = job({ mod: o.mod, base: o.base, mode, only: o.only, edits: o.edits }), by = {}, m = mode === 'sp' ? ' (co-op, missions)' : '';
    for (const e of R.errors) K.put(e[0] + ' loads' + m, false, 'the unit loads', e[1], WHERE);
    let known = 0;
    for (const u of R.rows) {
      const cls = u.key.split('/')[3], c = by[cls] = by[cls] || { units: 0, parts: 0, few: 0, far: 0, none: [], blocked: [], trap: [], box: [] };
      c.units++; for (const h of u.helpers) if (h.err.length) c.box.push(u.name + ' ' + h.name + ': ' + h.err.join(', '));
      for (const p of u.parts) {
        c.parts++;
        if (p.cls) { if (KNOWN.some(k => k[0].test(u.key))) known++; else c.none.push(u.name + ' ' + p.part); continue; }
        // places in each state: gun ready or packed up, turret turned. A volume that does not turn counts in every turret state
        const st = new Map();
        for (const v of p.vols) for (const q of v.poses) st.set(q.mode + ' ' + q.deg, st.get(q.mode + ' ' + q.deg) || 0);
        for (const v of p.vols) for (const k of st.keys()) { const [mo, deg] = k.split(' '), q = v.poses.find(x => x.mode === mo && x.deg === +deg) || (v.poses.every(x => x.deg === 0) ? v.poses.find(x => x.mode === mo) : null); if (q) st.set(k, Math.max(st.get(k), q.spots)); }
        const bad = [...st].filter(x => !x[1]).map(x => x[0]); if (bad.length) c.blocked.push(u.name + ' ' + p.part + ' (' + bad.join(', ') + ')');
        else if ([...st.values()].some(x => x < 3)) c.few++;
        const t = p.trap.filter(x => x.bad && x.other); if (t.length && !bad.length) c.trap.push(u.name + ' ' + p.part + ' (' + t.map(x => x.mode + ' ' + x.deg).join(', ') + ')');
      }
    }
    const say = l => l.length ? l.length + ': ' + l.slice(0, 25).join('; ') + (l.length > 25 ? '; ...' : '') : 'none';
    for (const [cls, c] of Object.entries(by)) {
      K.is(cls + ': parts without any repair volume' + m, say(c.none), 'none', WHERE);
      K.is(cls + ': parts whose places are all blocked' + m, say(c.blocked), 'none', WHERE);
      K.is(cls + ': parts where the nearest place is blocked' + m, say(c.trap), 'none', WHERE + '; a soldier goes to the nearest volume');
      K.is(cls + ': faults of a helper box' + m, say(c.box), 'none', WHERE);
      K.value(cls + ': units' + m, c.units); K.value(cls + ': parts' + m, c.parts); K.value(cls + ': parts with only 1 or 2 places in some state' + m, c.few);
    }
    K.value('known parts without a volume (aircraft, boxes, spawners, 2 tractors)' + m, known);
  }
}
module.exports = { about: 'a soldier can reach a repair spot of every part, all vehicles and guns', run, alone: true, KNOWN,
  breaks: [{ what: 'the two repair spots of the swg41 mount taken away (swg41.def)', only: ['swg41'], edits: [{ file: 'resource/entity/-vehicle/cannon/swg41/swg41.def', from: '("robz_repair_spot_on" part(turret)', to: '; ("robz_repair_spot_on" part(turret)' }] }] };
