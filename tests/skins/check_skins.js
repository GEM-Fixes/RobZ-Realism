// =====================================================================================================
//  check_skins.js : every human skin must fit the human model the game uses now
// -----------------------------------------------------------------------------------------------------
//  Why      The game always spawns humanskin/human/human.mdl. A skin only lends its pictures and meshes:
//           each view must hang on the bone "skins" (summer), "skinw" (winter) or "skind" (desert).
//           An older skin (view on the bone "skin"), or a breed that names a skin that does not exist,
//           leaves the game's own placeholder in place: a BLUE, STRETCHED man.
//  Use      node check_skins.js [--mod <mod folder>]... [--game <game folder>] [--tools <as64 tools folder>]
//           [--json <file>]      Several --mod: the last one wins, as in the mod list.
//  Result   one line per fault, then the counts. Exit code 0 = no fault, 1 = faults, 2 = could not run.
//  Reads only. Nothing in the mod or the game is changed. A run takes about one minute.
//
//  Checks   MODEL    .def names a model that exists and can be read
//           VIEW     views on basis/skin/skins, skinw and skind, compared by full bone path as the game does (else blue man)
//           BONE     every bone that holds mesh points exists in human.mdl, and no point is without a bone (else distorted man)
//           FIT      the mesh sits on the human's bones: per bone the middle of its points, in bone space, against the
//                    middle value of all skins. Good skins are 0.2 to 1.7 off on average (a man is 36 tall), the Finnish and
//                    Estonian skins from before 27 December 2026 were 13 to 28 off. More than FIT_MAX = a fault.
//           MESH     mesh file exists and can be read
//           MATERIAL material file exists
//           PICTURE  picture name not empty and file found
//           BLACK    more than 20 % of the faces show empty (black, alpha 0) picture on a solid material
//           NORMAL   normal map black, or DXT1 (the game reads X from alpha, which DXT1 does not have)
//           BREED    skin named by a breed exists (else blue man)
// =====================================================================================================
'use strict';
const fs=require('fs'),P=require('path').posix;
const arg=(n,d)=>{const r=[];process.argv.forEach((a,i)=>{if(a==='--'+n)r.push(process.argv[i+1]);});return r.length?r:d;};
const TOOLS=arg('tools',['C:/dev/as64/src/tools'])[0].replace(/[\\/]*$/,'/');
const GAME=arg('game',['F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2'])[0];
const MODS=arg('mod',['E:/RobZ Realism/robz realism mod 1.31.0']);
const JSONF=arg('json',[null])[0];
let vfs,sc,mdl,ply,pic,breed;
try{vfs=require(TOOLS+'lib/vfs');sc=require(TOOLS+'lib/model/scenecache');mdl=require(TOOLS+'lib/model/mdl');ply=require(TOOLS+'lib/model/ply');pic=require(TOOLS+'lib/model/picture');breed=require(TOOLS+'lib/breedflat').flat;}
catch(e){console.error('Cannot load the tools from '+TOOLS+' : '+e.message);process.exit(2);}

// ---- files of game + mods -----------------------------------------------------------------------------
const files=sc.open({target:'as64',game:GAME,mods:['as64+'],modDirs:MODS}).vfs().files;
const read=k=>{const r=files.get(k);return r?(r.source==='pak'?vfs.readRec(r):fs.readFileSync(r.container+'/'+r.entry)):null;};
const HS='resource/entity/humanskin/',faults=[],rows=new Map();
const fault=(skin,kind,text)=>{const s=kind+' | '+skin+' | '+text;if(!faults.includes(s))faults.push(s);if(rows.has(skin))rows.get(skin).faults.push(kind+': '+text);};

// ---- names --------------------------------------------------------------------------------------------
function picture(name,dir){let n=name.replace(/\\/g,'/').toLowerCase().replace(/#.*$/,'');n=n.startsWith('$/')?'resource/texture/common/'+n.slice(2):n.startsWith('/')?'resource'+n:P.normalize(dir+n);n=n.replace(/\.(dds|tga|bmp|png|jpg)$/,'');for(const e of ['.tex','.ebm','.dds','.tga','.bmp','.jpg','.png'])if(files.has(n+e))return n+e;return null;}
function material(name,dir){const n=name.toLowerCase();let k=n.startsWith('$/')?'resource/texture/common/'+n.slice(2):n.startsWith('/')?'resource'+n:P.normalize(dir+n);if(!k.endsWith('.mtl'))k+='.mtl';return k;}
const pics=new Map();
function pixels(k){if(!pics.has(k)){let d;try{d=pic.decode(pic.typeOf(k),read(k),{maxSize:256,game:'as64'});}catch(e){d={error:e.message};}pics.set(k,d.error?null:d);}return pics.get(k);}

// ---- one mesh (many skins share none, so each is read once) -----------------------------------------------
const meshes=new Map();
function mesh(key){if(meshes.has(key))return meshes.get(key);const out=[];meshes.set(key,out);if(!files.has(key)){out.push(['MESH','missing '+key.replace(HS,'')]);return out;}
 let p;try{p=ply.parse(read(key));}catch(e){out.push(['MESH','unreadable '+key.replace(HS,'')+' '+e.message]);return out;}
 out.bones=p.skin||[];const dir=P.dirname(key)+'/';
 // FIT + BONE: sum of the points per bone in mesh space (a point counts for its heavier bone)
 out.sum=new Map();out.used=new Set();out.loose=0;
 if(p.skin)p.parts.forEach((q,i)=>{const at=ply.partAttributes(p,i);for(const v of new Set(ply.partTriangles(p,i))){const w=at.weight?at.weight[v]:1;let main=null;
  for(const [s,x] of [[0,w],[1,1-w]]){if(x<0.01)continue;const n=at.boneIndex[v*4+s],j=q.boneMap?q.boneMap[n]-1:n-1;if(j<0){out.loose++;continue;}const nm=p.skin[j].toLowerCase();out.used.add(nm);if(!main||x>main[1])main=[nm,x];}
  if(!main)continue;let a=out.sum.get(main[0]);if(!a)out.sum.set(main[0],a=[0,0,0,0]);for(let c=0;c<3;c++)a[c]+=at.position[v*3+c];a[3]++;}});
 p.parts.forEach((q,i)=>{const mk=material(q.material||'',dir),short=mk.replace(HS,'');if(!files.has(mk)){out.push(['MATERIAL','missing '+short]);return;}
  const t=read(mk).toString('latin1').replace(/;.*/g,''),get=w=>(t.match(new RegExp('\\{\\s*'+w+'\\s+"([^"]*)"','i'))||[])[1],solid=!/\{\s*blend\s+(test|blend)/i.test(t),mdir=P.dirname(mk)+'/';
  const dn=get('diffuse');const dk=dn?picture(dn,mdir):null;if(!dk)out.push(['PICTURE',short+' diffuse "'+(dn||'')+'"']);
  else if(solid){const T=pixels(dk);if(T&&!T.alphaAllZero){const at=ply.partAttributes(p,i),tri=ply.partTriangles(p,i);let z=0,n=0;for(let a=0;a<tri.length;a+=3,n++){const c=o=>{const v=(at.uv0[tri[a]*2+o]+at.uv0[tri[a+1]*2+o]+at.uv0[tri[a+2]*2+o])/3;return v-Math.floor(v);};const o=(Math.min(T.height-1,Math.floor(c(1)*T.height))*T.width+Math.min(T.width-1,Math.floor(c(0)*T.width)))*4;if(T.rgba[o]+T.rgba[o+1]+T.rgba[o+2]<12&&T.rgba[o+3]<40)z++;}if(n>=20&&z/n>0.2)out.push(['BLACK',short+' '+Math.round(100*z/n)+' % of '+n+' faces, '+dk.replace('resource/','')]);}}
  const bn=/\{\s*material\s+"?bump/i.test(t)&&(q.flags&0x100)?get('bump'):null;const bk=bn?picture(bn,mdir):null;if(bk&&bk.endsWith('.dds')){const T=pixels(bk);let m=0;if(T)for(let a=2;a<T.rgba.length;a+=4)m=Math.max(m,T.rgba[a]);if(T&&m<12)out.push(['NORMAL',short+' black '+bk.replace('resource/','')]);else if(read(bk).slice(84,88).toString()==='DXT1')out.push(['NORMAL',short+' DXT1 '+bk.replace('resource/','')]);}
 });return out;}

// ---- skins --------------------------------------------------------------------------------------------
const human=mdl.parse(read(HS+'human/human.mdl')),hb=new Set(human.bones.map(b=>b.name.toLowerCase()));
const SLOTS=['skins','skinw','skind'];
const FIT_MAX=4,fits=[];                                             // fits: one row per skin and mesh, judged after all skins are read
const hpath=new Map(human.bones.map(b=>[b.name.toLowerCase(),String(b.path).toLowerCase()]));
const mul=(a,b)=>{const o=[];for(let r=0;r<4;r++)for(let c=0;c<3;c++)o.push(a[r*3]*b[c]+a[r*3+1]*b[3+c]+a[r*3+2]*b[6+c]+(r===3?b[9+c]:0));return o;};
// rest pose of a model: bone name -> matrix in model space
function rest(m){const by=new Map(m.bones.map(b=>[String(b.path).toLowerCase(),b])),w=new Map(),n=new Map();const f=p=>{if(!w.has(p)){const i=p.lastIndexOf('/'),up=i>0?p.slice(0,i):null,a=Array.from(by.get(p).matrix);w.set(p,up&&by.has(up)?mul(a,f(up)):a);}return w.get(p);};for(const p of by.keys())n.set(p.split('/').pop(),f(p));return n;}
if(!SLOTS.every(s=>hb.has(s))){console.error('human.mdl has no skins/skinw/skind bones: this is the old human model, the check does not apply.');process.exit(2);}
const own=k=>files.get(k).layer!=='base';let mod=0;
const defs=[...files.keys()].filter(k=>k.startsWith(HS)&&k.endsWith('.def')&&!/\/humanskin\/human\/human\.def$/.test(k)).sort();
for(const d of defs){const name=P.basename(d,'.def');if(own(d))mod++;rows.set(name,{skin:name,def:d,faults:[],breeds:0});
 const ext=(read(d).toString('latin1').match(/extension\s+"([^"]+)"/i)||[])[1];const mk=ext?P.normalize(P.dirname(d)+'/'+ext).toLowerCase():null;if(!mk||!files.has(mk)){fault(name,'MODEL','missing '+ext);continue;}
 let m;try{m=mdl.parse(read(mk));}catch(e){fault(name,'MODEL',e.message);continue;}
 const at=new Set();let R=null;for(const b of m.bones)for(const v of b.views||[]){const slot=b.name.toLowerCase();if(!SLOTS.includes(slot)||String(b.path).toLowerCase()===hpath.get(slot))at.add(slot);for(const f of v.lods?v.lods.map(l=>l.file):[v.file]){const r=mesh(P.normalize(P.dirname(mk)+'/'+f).toLowerCase());r.forEach(x=>fault(name,x[0],x[1]));
  for(const n of r.used||[])if(!hb.has(n))fault(name,'BONE',n+' holds mesh points, human.mdl does not have it');
  if(r.loose)fault(name,'BONE',r.loose+' mesh points without a bone, '+f);
  if(r.sum&&r.sum.size&&SLOTS.includes(slot)){R=R||rest(m);const mid=new Map();for(const [n,a] of r.sum){if(a[3]<6)continue;if(!R.has(n)){fault(name,'BONE',n+' holds mesh points, the skin has no such bone');continue;}const M=mul(R.get(slot),mdl.invert(R.get(n))),q=[a[0]/a[3],a[1]/a[3],a[2]/a[3]];mid.set(n,[0,1,2].map(c=>q[0]*M[c]+q[1]*M[3+c]+q[2]*M[6+c]+M[9+c]));}fits.push({name,f,mid});}}}
 const lost=SLOTS.filter(s=>!at.has(s));if(lost.length)fault(name,'VIEW','no view on '+lost.join(', ')+(at.has('skin')?' (older skin: view on "skin")':''));}

// ---- fit: every mesh against the middle value of all skins ------------------------------------------------
{const vals=new Map();for(const x of fits)for(const [n,c] of x.mid){if(!vals.has(n))vals.set(n,[[],[],[]]);c.forEach((v,i)=>vals.get(n)[i].push(v));}
 const mids=new Map([...vals].map(([n,a])=>[n,a.map(l=>l.sort((x,y)=>x-y)[l.length>>1])]));let worst=null;
 for(const x of fits){let s=0;for(const [n,c] of x.mid)s+=Math.hypot(...c.map((v,i)=>v-mids.get(n)[i]));x.off=s/(x.mid.size||1);if(x.off>FIT_MAX)fault(x.name,'FIT',x.f+' is '+x.off.toFixed(1)+' off the human skeleton');if(!worst||x.off>worst.off)worst=x;}
 if(worst)console.log('fit: '+fits.length+' meshes measured, worst '+worst.name+' '+worst.f+' '+worst.off.toFixed(2)+' (limit '+FIT_MAX+')');}

// ---- breeds ------------------------------------------------------------------------------------------
let breeds=0;const all=new Set([...files.keys()].filter(k=>k.startsWith('resource/entity/')&&k.endsWith('.def')).map(k=>P.basename(k,'.def')));
for(const k of files.keys()){if(!/^resource\/set\/breed\/.*\.set$/.test(k))continue;let t;try{t=breed(read(k),k,x=>files.has(x)?read(x):null).text.toString('latin1').replace(/;.*/g,'');}catch(e){continue;}
 const m=[...t.matchAll(/\{\s*skin\s+"?([^"}]+?)"?\s*\}/gi)];if(!m.length)continue;breeds++;const s=m[m.length-1][1].toLowerCase().split('/').pop();if(!all.has(s))fault(s,'BREED','skin does not exist, breed '+k.replace('resource/set/breed/',''));else if(rows.has(s))rows.get(s).breeds++;}

// ---- result ------------------------------------------------------------------------------------------
faults.sort();for(const f of faults)console.log(f);
const n={};for(const f of faults){const k=f.split(' | ')[0];n[k]=(n[k]||0)+1;}
console.log('\n'+defs.length+' skins ('+mod+' from the mods), '+breeds+' breeds, '+faults.length+' faults '+JSON.stringify(n));
if(JSONF)fs.writeFileSync(JSONF,JSON.stringify([...rows.values()],null,1));
process.exitCode=faults.length?1:0;
