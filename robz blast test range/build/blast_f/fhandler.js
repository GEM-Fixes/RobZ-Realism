// ============================================================================================================
// fhandler.js: the human.inc text of the F-long handler (blast build 2026-11-30)
//   patchHuman(t): RobZ human.inc text (LF) -> the same with the W2 define on top, the dispatcher sending
//   every blast with a source to "blast_f", and the blast_f handlers before {on "blast_hit_main"}.
// ============================================================================================================
'use strict';
const F = require('./flib.js');
const D = '2026-11-30';

function once(t, find, repl, what) {
  const n = t.split(find).length - 1;
  if (n !== 1) throw new Error(`${what}: find occurs ${n} times`);
  return t.replace(find, () => repl);
}
const f6 = v => (Math.round(v * 1e7) / 1e7).toFixed(7).replace(/0+$/, '');

const W2_DEFINE = [
  `; ---- F-long blast rework, W2 switch (${D}) ----------------------------------------------------------------------`,
  `; W2, owner 2026-11-30: "51.1 a" (default ON). A strong layer (energy above the ladder band) that reaches a man`,
  `; who had no ladder event in the same burst goes to the old handler blast_hit_main, as before the rework. That`,
  `; covers light cover that stops the weak ladder but not the strong layers, every round not on the ladder (HEAT, AP,`,
  `; mines, charges, script blasts, other mods) and men past the ladder end. How the handler knows that no ladder`,
  `; event came: the ladder layer is listed first in every converted round, the engine updates the blasts of one burst`,
  `; in that order in one tick (edamage.cpp UpdateEffects, AddEffect), so a ladder event sets the tag blast_f_lock`,
  `; before the strong events of the same burst arrive; no tag = no ladder event [I, T].`,
  `; To switch W2 OFF: make the body below empty. Then strong layers do nothing to a man, which also removes ALL`,
  `; blast damage of rounds not on the ladder (HEAT, AP, mines, charges): do not ship W2 OFF without group tags.`,
  `(define "robz_blast_f_w2"`,
  `\t{if not tagged "blast_f_lock" {call "blast_hit_main"}}`,
  `)`,
  ``,
].join('\n');

// the rung chain: 4 groups of 8, each a chain of min_energy tests (strictly above), rand roll, else the spare damage
function rungChain() {
  const R = F.RUNGS, G = 8, out = [];
  const rungLine = (g, first) => {
    const lo = f6(g.eLo), act = `{if rand ${g.p.toFixed(3)} {call "blast_f_kill"} else ("health_damage" c(${g.hp})) {call "blast_f_spared"}}`;
    const cond = g.i === R.length ? 'min_energy 0' : `min_energy ${lo}`;
    return `\t\t\t\t${first ? '{if' : 'else'} ${cond}\t${act}\t; rung ${g.i}: E ${f6(g.eLo)}-${f6(g.eHi)}, chance ${g.p.toFixed(3)}, spared ${g.hp} HP`;
  };
  for (let k = 0; k < R.length; k += G) {
    const grp = R.slice(k, k + G), lo = grp[grp.length - 1];
    const gc = lo.i === R.length ? 'min_energy 0' : `min_energy ${f6(lo.eLo)}`;
    out.push(`\t\t${k === 0 ? '{if' : 'else'} ${gc}\t; rungs ${grp[0].i}-${lo.i}`);
    grp.forEach((g, j) => out.push(rungLine(g, j === 0)));
    out.push(`\t\t\t}`);
  }
  out.push(`\t\telse\t; ALERT robz_blast_f_band_gap (${D}, notes/robz-script-alerts.md): no rung holds the energy; free (final else)`);
  out.push(`\t\t\t{con "ROBZ-ALERT robz_blast_f_band_gap: a ladder-band blast matched no rung, in human.inc blast_f_rungs"}`);
  out.push(`\t\t}`);
  return out.join('\n');
}

function handlers() {
  return `\t; ==== F-long blast rework (${D}), owner: "Begin implementing the now current version of the blast rework".
\t; Every blast with a source comes here (dispatcher above). Bands on the energy E of the first volume reached:
\t;   E above ${F.STRONG_GT}       strong layer: nothing to a man, except through W2 (define robz_blast_f_w2, top of file)
\t;   ${F.CORE_GT} < E <= ${F.STRONG_GT}  core (the ladder flat part): outright kill at any health
\t;   0 < E <= ${F.CORE_GT}      ladder: one roll of the rung chance; a roll that comes up kills outright, a spared man
\t;                           loses 150 x chance HP. Kill rule, owner 2026-11-30: the core and the rungs "need to kill
\t;                           any infantry at any health".
\t; One shared rung table for all rounds: the stuff condition reads the launcher, not the ammo, for gun and mortar
\t; shells (eBullet.cpp Detonate, eIA_If.cpp stuff), so a per-round group tag cannot be read; each round sets its own
\t; core edge and ladder end instead (flib.js, fbuild.js). Guards keep the old path: dead, in a vehicle or building,
\t; impregnable. Not run in the game [T].
\t{on "blast_f"
\t\t{if dead\t{call "blast_hit_main"}\t; guard: as before the rework
\t\t\telse linked\t{call "blast_hit_main"}\t; guard: in a vehicle or a building, as before
\t\t\telse impregnable\t{call "blast_hit_main"}\t; guard: mission units that cannot be harmed, as before
\t\t\telse min_energy ${F.STRONG_GT}\t("robz_blast_f_w2")\t; strong layer: W2 (51.1 a)
\t\t\telse min_energy ${F.CORE_GT}\t{call "blast_f_core"}\t; core band
\t\t\telse\t{call "blast_f_ladder"}\t; ladder band
\t\t}
\t}
\t; one roll per man per burst: the lock lasts ${F.LOCK_S} s, the layers of one shell reach a man in the same tick; a
\t; second shell that bursts at the same distance inside ${F.LOCK_S} s is merged into the first and gets no roll [T]
\t{on "blast_f_lock_on"
\t\t{tags add "blast_f_lock"}
\t\t{delay ${F.LOCK_S} {tags remove "blast_f_lock"}}
\t\t{if user_control {con "ROBZ-ALERT robz_blast_f_player: a player-controlled man took the F ladder path; the outright kill and the spare damage are untested there, in human.inc blast_f_lock_on"}}\t; ALERT robz_blast_f_player (${D}, notes/robz-script-alerts.md): one test per roll
\t}
\t{on "blast_f_locked"\t; ALERT robz_blast_f_two_ladder (${D}, notes/robz-script-alerts.md): a second core or ladder event on the same man inside the lock: the ramp fringe of a strong layer, or two shells at the same instant; no roll
\t\t{con "ROBZ-ALERT robz_blast_f_two_ladder: a second ladder-band blast reached a man inside the per-burst lock and was dropped, in human.inc blast_f_locked"}
\t}
\t{on "blast_f_core"
\t\t{if tagged "blast_f_lock"\t{call "blast_f_locked"}
\t\t\telse\t{call "blast_f_lock_on"} {call "blast_f_kill"}
\t\t}
\t}
\t{on "blast_f_ladder"
\t\t{if tagged "blast_f_lock"\t{call "blast_f_locked"}
\t\t\telse\t{call "blast_f_lock_on"} {call "blast_f_flags"} {call "blast_f_rungs"}
\t\t}
\t}
\t{on "blast_f_flags"\t; kill flags as blast_hit_main sets them
\t\t{kill_flags reset}
\t\t{if hit_side front\t{kill_flags front}
\t\t\telse hit_side back\t{kill_flags back}
\t\t\telse\t\t\t{kill_flags front back}
\t\t}
\t\t{kill_flags blast}
\t}
\t; outright kill (8.6.1 K1): health_damage keeps the friendly-fire test and the kill credit of the burst
\t{on "blast_f_kill"
\t\t{call "blast_f_flags"}
\t\t("health_damage" c(100000))
\t\t{delay 0.1 {if not dead {if not senseless {con "ROBZ-ALERT robz_blast_f_core_alive: a man is alive 0.1 s after an F core kill or a rung roll that came up, in human.inc blast_f_kill"}}}}\t; ALERT robz_blast_f_core_alive (${D}, notes/robz-script-alerts.md): one timer per kill; a knocked-out hero (senseless) does not count
\t}
\t; a spared man: the bleed roll of blast_hit_main, once per burst
\t{on "blast_f_spared"
\t\t{call "bleed_quiet_reset"}
\t\t{if rand 0.1
\t\t\t{tags add "human_bleeding"}
\t\t\t{call "bleeding"}
\t\t}
\t}
\t; ${F.NRUNG} rungs, E0 ${F.E0}, from flib.js (shared table, ${D}); chance = band mean of the shared F-long curve
\t{on "blast_f_rungs"
${rungChain()}
\t}
`;
}

function patchHuman(t) {
  t = W2_DEFINE + t;
  t = once(t, '\t\t{if stuff ""\t{call "blast_hit_main"}\t; any blast with a source: as before 2026-11-29',
    `\t\t{if stuff ""\t{call "blast_f"}\t; any blast with a source: the F-long handler (blast rework ${D}); was {call "blast_hit_main"}`, 'dispatcher');
  t = once(t, '\t{on "blast_hit_main"\t;', handlers() + '\t{on "blast_hit_main"\t;', 'blast_hit_main');
  return t;
}
module.exports = { patchHuman, W2_DEFINE, rungChain };
