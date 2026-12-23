// evcount.js - count the distinct interaction events each entity's props set reacts to (engine cap: 255 per set)
// usage: node evcount.js <mod folder> <game dir> [--min N] [--show <entity>]
const T='C:/dev/as64/src/tools/';
const sdlset=require(T+'lib/sdlset'),sdlx=require(T+'lib/sdlx'),M=require(T+'keylint/model'),path=require('path');
const folder=process.argv[2],gameDir=process.argv[3];
const arg=(n,d)=>{const i=process.argv.indexOf(n);return i>0?process.argv[i+1]:d;};
const min=Number(arg('--min',240)),show=arg('--show',null);
const src=sdlset.createSource({gameDir,mods:[path.basename(folder)],folder,exe:'as64'});
const lc=t=>t.k==='STRING'?t.value.toLowerCase():t.k==='IDENT'?t.text.toLowerCase():String(t.text||'').toLowerCase();
const key=n=>{const k=M.parts(n,false).keyTok;return k&&k.k==='IDENT'?k.text.toLowerCase():null;};
// ---- interaction blocks: tags -> set of event keys
const blocks=[];
{const k='resource/set/interaction_entity/entity.set';const t=sdlx.read(src.get(k),{file:k,key:k,open:src.open,onError(){},preInclude:src.preInclude(k)});
 const walk=(n,root)=>{const p=M.parts(n,root);for(const c of p.kids){
   const cp=M.parts(c,false);
   if(cp.keyTok&&cp.keyTok.k==='STRING'){const tags=cp.keyTok.value.toLowerCase().split(/\s+/).filter(Boolean);const ev=new Map();
     for(const h of cp.kids){if(key(h)!=='on')continue;const hp=M.parts(h,false);const tk=hp.toks.filter((x,i,a)=>!(i===a.length-1&&x.k==='IDENT'&&/^(overload|inherit)$/i.test(x.text)));const name=tk.map(x=>(x.k==='STRING'?'"':'')+lc(x)+(x.k==='STRING'?'"':'')).join(' ');ev.set(name,(ev.get(name)||0)+1);}
     blocks.push({tags,ev,file:c.file,line:c.line});}
   else walk(c,false);}};
 walk(t.root,true);}
console.log('interaction blocks',blocks.length);
// ---- entities: props of each def (includes and defines expanded)
const out=[];
for(const it of src.folderItems()){if(!/\.def$/i.test(it.key)||!/(^|\/)entity\//i.test(it.key))continue;
 let t;try{t=sdlx.read(it.get(),{file:it.file,key:it.key,open:src.open,onError(){}});}catch(e){continue;}
 // 2026-12-22: a word with "-" takes the prop off again, in file order (engine gem/core/eTags.cpp, Add). Was: counted as a word of its own
 const tags=new Set();const w=n=>{const p=M.parts(n,false);if(p.keyTok&&p.keyTok.k==='IDENT'&&p.keyTok.text.toLowerCase()==='props')for(const x of p.toks)if(x.k==='STRING')x.value.toLowerCase().split(/\s+/).filter(Boolean).forEach(s=>s[0]==='-'?tags.delete(s.slice(1)):tags.add(s));for(const c of p.kids)w(c);};
 if(!t||!t.root)continue;const rp=M.parts(t.root,true);for(const c of rp.kids)w(c);
 const name=path.basename(it.key).replace(/\.def$/i,'').toLowerCase();tags.add(name);tags.add('generic');
 const ev=new Set(),by=[];for(const b of blocks)if(b.tags.every(x=>tags.has(x))){let add=0;for(const e of b.ev.keys())if(!ev.has(e)){ev.add(e);add++;}by.push({tags:b.tags.join(' '),n:b.ev.size,add,file:b.file,line:b.line});}
 out.push({name,key:it.key,n:ev.size,by,tags:[...tags].join(' ')});}
out.sort((a,b)=>b.n-a.n);
console.log('entities',out.length,'over 255:',out.filter(o=>o.n>255).length);
for(const o of out.filter(o=>o.n>=min))console.log(o.n,o.name,'|',o.tags);
if(show){const o=out.find(x=>x.name===show);if(o){console.log('--',o.name,o.n,o.tags);for(const b of o.by)console.log('  ',String(b.n).padStart(4),'events, new',String(b.add).padStart(4),'| "'+b.tags+'" |',b.file+':'+b.line);}}
if(show&&process.argv.includes('--keys')){const o=out.find(x=>x.name===show);const tags=new Set(o.tags.split(' '));const ev=new Map();
 for(const b of blocks)if(b.tags.every(x=>tags.has(x)))for(const e of b.ev.keys())ev.set(e,(ev.get(e)||0)+1);
 const g={};for(const e of ev.keys()){const f=e.split(' ')[0];(g[f.startsWith('"')?'"custom"':f]=g[f.startsWith('"')?'"custom"':f]||[]).push(e);}
 for(const k in g)console.log(k,g[k].length,k==='"custom"'?g[k].filter(x=>x.includes(' ')).join(' ; '):g[k].join(' ; '));}
