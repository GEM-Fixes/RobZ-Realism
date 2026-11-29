// write mod.info of the sub-mod "robz blast test range" (CRLF, ASCII)
// basis: skill mow-robz/submod.md (same game range as RobZ 1.31.0, Require = RobZ folder name); 2026-11-29
const fs = require('fs');
const out = 'E:/RobZ Realism/robz blast test range/mod.info';
const text = [
  '; RobZ blast test range: a sub-mod of RobZ Realism 1.31.0 (load it after RobZ Realism)',
  '; one single-player test mission with targets at marked distances, to check the blast notes by eye',
  '; made 2026-11-29; not run in the game',
  '{Mod',
  '\t{Name "RobZ blast test range"}',
  '\t{Desc "Blast test range for RobZ Realism 1.31.0: one single-player mission (campaign RobZ blast test range)."}',
  '\t{MinGameVersion "3.262"}',
  '\t{MaxGameVersion "3.262"}',
  '\t{Require "robz realism mod 1.31.0"}',
  '}',
  ''
].join('\r\n');
fs.writeFileSync(out, text, 'ascii');
console.log('wrote', out, text.length, 'bytes');
