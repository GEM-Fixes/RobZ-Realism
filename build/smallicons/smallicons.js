// smallicons.js - make the missing small unit icons from the big card icons.
//
// Owner 2026-12-11: "build and launch a script to copy the unit icons make them the proper size of unit icon
// small and move them into the correct location... many units are missing this".
//
// WHY
//   The after-battle list of units bought looks each row up as interface/scene/unit_icon_small/<card name>
//   (engine: eGUI_GameStatisticsPopup.cpp:46, eSceneStats.cpp:423) and shows the stub picture when there is none.
//   The buy menu uses interface/scene/unit_icon/<card name>, so the big picture exists for nearly every card.
//
// WHAT IT DOES
//   For every icon name in unit_icon (frame files <name>_00..03.tga, or <name>.ebm listing its frames) that has
//   no picture of that name in unit_icon_small, it writes unit_icon_small/<name>_NN.tga:
//     the big frame (104x52 as a rule) scaled to the small height 48, kept in proportion, centred on a
//     transparent 112x48 canvas (the size of the small icons of this mod). 32 bit TGA, not compressed.
//   A big icon that is an .ebm (a list of frames of another icon) is handled the cheap way when it can be: if all
//   its frames already have a small picture (in the mod or in the vanilla interface.pak), the .ebm itself is
//   copied to unit_icon_small, so the card shows the same small picture as that unit. Otherwise its frames are
//   scaled as above. Frames that sit only in the vanilla interface.pak are read from there (read only).
//   Names come from the mod's own unit_icon folder; pictures are looked up in the mod first, then vanilla.
//   It only adds files. A name that already has a small picture (tga frames, ebm or single image) is left alone.
//
// USAGE (from E:\RobZ Realism)
//   node build/smallicons/smallicons.js                 preview: counts, nothing written
//   node build/smallicons/smallicons.js --write         write the missing small icons into the loose tree
//   options: --mod <loose mod folder>   default: robz realism mod 1.31.0 beside build/
//            --list <file>              where the list of written files goes (resource-relative paths, for
//                                       build/deploy/pakpatch.js --list ... --add); default: none
//            --tools <ARSENAL tools>    default C:/dev/as64/src/tools
//            --game <install>           game folder, for the vanilla interface.pak (read only)
//            --only <text>              only names containing this text
'use strict';
const fs = require('fs'), path = require('path');

const arg = (k, d) => { const i = process.argv.indexOf(k); return i > 0 ? process.argv[i + 1] : d; };
const has = k => process.argv.includes(k);
const tools = arg('--tools', 'C:/dev/as64/src/tools');
const mod = arg('--mod', path.join(__dirname, '..', '..', 'robz realism mod 1.31.0'));
const tga = require(path.join(tools, 'lib', 'model', 'tga.js'));
const pak = require(path.join(tools, 'lib', 'pak.js'));
const game = arg('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const vanPak = path.join(game, 'resource', 'interface.pak');
const vanList = fs.existsSync(vanPak) ? pak.list(vanPak) : [];

const BIG = path.join(mod, 'resource', 'interface', 'scene', 'unit_icon');
const SMALL = path.join(mod, 'resource', 'interface', 'scene', 'unit_icon_small');
const W = 112, H = 48;                                   // size of a small unit icon
const IMG = /\.(tga|dds|bmp|jpg|png)$/i;
const FRAME = /^(.*?)_?(\d\d)\.(tga|dds|bmp|jpg|png)$/i; // <name>_NN.ext or <name>NN.ext

// ---------------------------------------------------------------- what exists
function index(dir, sub) {
  const names = new Set(), files = new Map();            // names: icon names that resolve; files: lower -> real
  const own = new Set(), van = new Map();                // own: names from the mod folder; van: lower -> pak entry
  const pre = 'interface/scene/' + sub + '/';
  const all = fs.readdirSync(dir).map(f => [f, null]);
  for (const e of vanList) { const n = String(e.name); if (n.toLowerCase().startsWith(pre) && !n.slice(pre.length).includes('/')) all.push([n.slice(pre.length), e]); }
  for (const [f, ent] of all) {
    const low = f.toLowerCase();
    if (ent) { if (files.has(low)) continue; van.set(low, ent); }
    files.set(low, f);
    if (!ent) { if (/.ebm$/.test(low)) own.add(low.slice(0, -4)); else if (IMG.test(low)) { const m = FRAME.exec(low); own.add(m ? m[1] : low.replace(IMG, '')); } }
    if (/\.ebm$/.test(low)) names.add(low.slice(0, -4));
    else if (IMG.test(low)) { const m = FRAME.exec(low); names.add(m ? m[1] : low.replace(IMG, '')); }   // frame file -> its icon name
  }
  const read = low => van.has(low) ? pak.read(vanList, van.get(low)) : fs.readFileSync(path.join(dir, files.get(low)));
  return { names, files, own, read };
}

// frames of one big icon name: [{nn, file}]
function framesOf(name, big) {
  const out = [];
  const ebm = big.files.get(name + '.ebm');
  if (ebm) {
    const src = big.read(name + '.ebm').toString('latin1');
    const re = /\{\s*frame\s+"([^"]+)"/gi; let m, i = 0;
    while ((m = re.exec(src))) out.push({ nn: i++, file: big.files.get(path.basename(m[1]).toLowerCase()) || null, want: m[1] });
    return out;
  }
  for (let i = 0; i < 100; i++) {
    const nn = String(i).padStart(2, '0');
    const f = big.files.get(name + '_' + nn + '.tga') || big.files.get(name + nn + '.tga');
    if (!f) { if (i > 3) break; continue; }
    out.push({ nn: i, file: f });
  }
  return out;
}

// ---------------------------------------------------------------- resize
// Area-average resample of rgba (alpha weighted, so transparent edges do not darken), then centre on W x H.
function small(img) {
  const sw = img.width, sh = img.height, src = img.rgba;
  const k = Math.min(W / sw, H / sh), dw = Math.max(1, Math.round(sw * k)), dh = Math.max(1, Math.round(sh * k));
  const out = new Uint8Array(W * H * 4), ox = (W - dw) >> 1, oy = (H - dh) >> 1;
  for (let y = 0; y < dh; y++) {
    const y0 = y * sh / dh, y1 = (y + 1) * sh / dh;
    for (let x = 0; x < dw; x++) {
      const x0 = x * sw / dw, x1 = (x + 1) * sw / dw;
      let r = 0, g = 0, b = 0, a = 0, area = 0;
      for (let sy = Math.floor(y0); sy < Math.ceil(y1); sy++) {
        const wy = Math.min(y1, sy + 1) - Math.max(y0, sy);
        for (let sx = Math.floor(x0); sx < Math.ceil(x1); sx++) {
          const wgt = wy * (Math.min(x1, sx + 1) - Math.max(x0, sx)), s = (sy * sw + sx) * 4, al = src[s + 3] * wgt;
          r += src[s] * al; g += src[s + 1] * al; b += src[s + 2] * al; a += al; area += wgt;
        }
      }
      const d = ((y + oy) * W + x + ox) * 4;
      if (a > 0) { out[d] = Math.round(r / a); out[d + 1] = Math.round(g / a); out[d + 2] = Math.round(b / a); }
      out[d + 3] = Math.round(a / area);
    }
  }
  return { width: W, height: H, rgba: out };
}

// ---------------------------------------------------------------- run
const big = index(BIG, 'unit_icon'), sm = index(SMALL, 'unit_icon_small'), only = (arg('--only', '') || '').toLowerCase();
const write = has('--write'), listFile = arg('--list', null);
const stat = { names: 0, have: 0, made: 0, files: 0, ebm: 0, noFrames: [], bad: [] }, written = [];
for (const name of [...big.own].sort()) {
  if (only && !name.includes(only)) continue;
  if (/ - copy$| copy$/.test(name)) continue;            // stray editor copies
  stat.names++;
  if (sm.names.has(name)) { stat.have++; continue; }
  const allFrames = framesOf(name, big);
  const ebmReal = big.files.get(name + '.ebm');
  // an .ebm whose frames all have a small picture already: copy the .ebm
  if (ebmReal && allFrames.length && allFrames.every(f => sm.files.has(path.basename(f.want).toLowerCase()))) {
    if (write) fs.writeFileSync(path.join(SMALL, ebmReal), big.read(name + '.ebm'));
    written.push('interface/scene/unit_icon_small/' + ebmReal); stat.ebm++; continue;
  }
  const frames = allFrames.filter(f => f.file && /.tga$/i.test(f.file));
  if (!frames.length) { stat.noFrames.push(name); continue; }
  let ok = 0;
  for (const fr of frames) {
    const dec = tga.decode(big.read(fr.file.toLowerCase()));
    if (dec.error || !dec.rgba) { stat.bad.push(fr.file + ': ' + (dec.error || 'no pixels')); continue; }
    // keep the letter case of the big icon name (the part before the frame number, or the ebm name)
    const real = (big.files.get(name + '.ebm') || fr.file).slice(0, name.length);
    const outName = real + '_' + String(fr.nn).padStart(2, '0') + '.tga';
    if (sm.files.has(outName.toLowerCase())) continue;   // never overwrite
    if (write) fs.writeFileSync(path.join(SMALL, outName), tga.write(small(dec), { bpp: 32 }));
    written.push('interface/scene/unit_icon_small/' + outName); ok++;
  }
  if (ok) { stat.made++; stat.files += ok; }
}
if (listFile) fs.writeFileSync(listFile, written.join('\n') + (written.length ? '\n' : ''));
console.log('big icon names        ' + stat.names);
console.log('already have a small  ' + stat.have);
console.log((write ? 'small icons written   ' : 'small icons to write  ') + stat.made + ' names scaled (' + stat.files + ' files), ' + stat.ebm + ' frame lists copied');
console.log('no usable big frames  ' + stat.noFrames.length + (stat.noFrames.length ? ': ' + stat.noFrames.slice(0, 12).join(', ') + (stat.noFrames.length > 12 ? ' ...' : '') : ''));
if (stat.bad.length) console.log('unreadable frames     ' + stat.bad.length + ': ' + stat.bad.slice(0, 6).join(' | '));
if (!write) console.log('preview only: add --write');
