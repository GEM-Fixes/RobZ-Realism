// repair-core.js: can a soldier reach a repair spot of every repairable part of every vehicle and gun? Read only.
//
//   node repair-core.js <file.json>     run by groups/repair.js in its own process; settings come in the variable REPAIR_JOB (JSON):
//     mod    folder under test        base   folder for what the copy under test does not hold
//     mode   mp or sp (co-op, missions)      only   list of units or folders, empty = all
//     edits  [{ file, from, to }] made in memory only (self test)
//
// Taken on 2026-12-22 from the checker of the repair spot work. The geometry follows the engine (eOrderBind.cpp, eBoundingArea.cpp).
// Changed here: folders and edits as settings, and the centre of each volume is worked out once (was: 48 times, 5 minutes in all).
'use strict';
const fs=require('fs'),path=require('path');const T=process.env.ARSENAL_TOOLS||'C:/dev/as64/src/tools',JOB=JSON.parse(process.env.REPAIR_JOB||'{}');
const ad=require(T+'/armorsim/armordata'),lib=require(T+'/obscheck/lib'),obs=require(T+'/obscheck/obscheck'),sl=require(T+'/lib/model/sceneload');
const game=process.env.AS2_DIR||require(T+'/lib/gamedir').resolve().dir,M=JOB.mod||path.resolve(__dirname,'../../robz realism mod 1.31.0').replace(/\\/g,'/'),ROOTS=[...new Set([M,JOB.base||M])];
// SDL mode: multiplayer lobby games (skirmish with bots too) set "mp" (mp_game.cpp:659); co-op and missions do not. MODE=sp runs without it.
const MODES=JOB.mode==='sp'?[]:['mp'];const opts={game,mods:[],folder:M,modes:MODES};
// fast source: the mod folder is read by path (no walk of the whole tree, minutes on this disk), only entity/-vehicle is listed; then the game paks
const src=ad.openSource({game,mods:[],modes:MODES});opts.src=src;
{const g0=src.get.bind(src),C=new Map(),V='/resource/entity/-vehicle';
 const loose=k=>{for(const r of ROOTS)try{return fs.readFileSync(r+'/'+k)}catch(e){}return null},EDIT=b=>k=>{let x=b(k);for(const e of JOB.edits||[])if(x&&e.file.toLowerCase()===k){const s=x.toString('latin1');if(!s.includes(e.from))throw Error('self test: text not found in '+k);x=Buffer.from(s.split(e.from).join(e.to),'latin1')}return x};
 src.get=k=>{k=String(k).toLowerCase();if(C.has(k))return C.get(k);let b=null;if(k.startsWith('resource/'))b=loose(k);if(!b)b=g0(k);b=EDIT(()=>b)(k);C.set(k,b);return b};
 {const o0=src.open.bind(src);src.open=(r,from)=>{if(r.kind==='fs'||r.kind==='user')return o0(r,from);const b=src.get(r.key);return b?{buf:b,file:r.key,key:r.key}:null}}
 for(const root of ROOTS.slice().reverse())if(fs.existsSync(root+V))(function walk(d,r){for(const e of fs.readdirSync(d,{withFileTypes:true}))if(e.isDirectory())walk(d+'/'+e.name,r+'/'+e.name);else if(/\.(def|mdl)$/i.test(e.name))src.local.set((r+'/'+e.name).toLowerCase(),d+'/'+e.name)})(root+V,'resource/entity/-vehicle')}
const ADD=process.env.ADD?JSON.parse(fs.readFileSync(process.env.ADD,'utf8')):{};
{const g=src.get.bind(src);src.get=k=>{const b=g(k);const m=/\/([^\/]+)\.def$/.exec(k),l=m&&ADD[m[1]];if(!b||!l)return b;const t=b.toString('latin1'),i=t.lastIndexOf('}');return Buffer.from(t.slice(0,i)+l.join('\r\n')+'\r\n'+t.slice(i),'latin1')}}
const source={has:k=>!!src.get(k),read:k=>src.get(k)||null,keys:()=>ad.keys(src)};
const lc=lib.lc,U=20,HUMR=6.1;                       // human pather radius 0.3 m (pather.set) + 0.1 unit (ePP_Network.cpp:503)
const only=(JOB.only||[]).map(lc);
const strs=b=>b.items.slice(1).filter(x=>x.k==='STRING').map(x=>x.value);
const nm=b=>lc(ad.nameOf(b));
// components with RepairTime, resolved through includes, macros and {extension "x.ext"}; last value wins (one part per name)
function partsOf(root,key){const P=new Map();P.sw=new Set();
  (function walk(items,holder,d){for(const c of items){const n=nm(c);
    if(n==='component'&&ad.str0(c)){const p=lc(ad.str0(c));const o=P.get(p)||{name:p,rt:0,tags:[]};
      for(const k of ad.kids(c,new Set(MODES))){if(nm(k)==='repairtime'){const x=k.items.slice(1);const v=x.map(y=>Number(y.value)).find(y=>!isNaN(y));o.rt=v==null?NaN:v;o.at=(c.file||'')+':'+c.line}else if(nm(k)==='tags')o.tags.push(...strs(k))}
      P.set(p,o)}
    else if(n==='extender'&&lc(ad.str0(c))==='cannon'){for(const m of ad.kids(c,new Set(MODES)))if(/^(move|attack)$/.test(nm(m)))for(const k of ad.kids(m,new Set(MODES)))if(nm(k)==='obstacle'&&ad.str0(k))P.sw[nm(m)]=lc(ad.str0(k))}
    else if(n==='extension'&&ad.str0(c)&&!/\.(mdl|ply)$/i.test(ad.str0(c))&&d<8){const k=ad.resolveRel(c.file&&/resource\//i.test(c.file)?lc(c.file.replace(/^.*?(resource\/)/i,'$1')):holder,ad.str0(c));const r=ad.parse(src,k,null,[]);if(r)walk(ad.kids(r,new Set(MODES)),k,d+1)}
  }})(ad.kids(root.items.find(i=>i.k==='BLOCK'),new Set(MODES)),key,0);return P}
// ---- geometry as eBindVolume::UpdatePoints (eOrderBind.cpp) + eAreaCore (eBoundingArea.cpp)
function obb9(pts){let b=1e38,o;for(let i=0;i<9;i++){const a=i*Math.PI/18,ax=[Math.cos(a),Math.sin(a)],pp=[ax[1],-ax[0]];let u0=1e9,u1=-1e9,v0=1e9,v1=-1e9;
  for(const p of pts){const u=p[0]*ax[0]+p[1]*ax[1],v=p[0]*pp[0]+p[1]*pp[1];u0=Math.min(u0,u);u1=Math.max(u1,u);v0=Math.min(v0,v);v1=Math.max(v1,v)}
  const ar=(u1-u0)*(v1-v0);if(b>ar){b=ar;const u=(u0+u1)/2,v=(v0+v1)/2;o={kind:'obb',c:[ax[0]*u+pp[0]*v,ax[1]*u+pp[1]*v],axis:ax,h:[(u1-u0)/2,(v1-v0)/2]}}}return o}
const toW=(o,u,v)=>[o.c[0]+o.axis[0]*u+o.axis[1]*v,o.c[1]+o.axis[1]*u-o.axis[0]*v];
const toL=(o,p)=>{const x=p[0]-o.c[0],y=p[1]-o.c[1];return[o.axis[1]*y+o.axis[0]*x,o.axis[1]*x-o.axis[0]*y]};
const cl=(x,a,b)=>Math.max(a,Math.min(b,x));
function circ(s){if(s.kind==='circle')return s;const o=lib.outline(s);let x=0,y=0;for(const p of o){x+=p[0];y+=p[1]}x/=o.length;y/=o.length;return{kind:'circle',c:[x,y],r:Math.max(...o.map(p=>Math.hypot(p[0]-x,p[1]-y)))+(s.grow||0)}}
function push(s,p,thr){let surf,core,d;
  if(s.kind==='obb'){const[u,v]=toL(s,p),[hx,hy]=s.h;let nu,nv;
    if(Math.abs(u)<=hx&&Math.abs(v)<=hy){const gu=Math.abs(Math.abs(u)-hx),gv=Math.abs(Math.abs(v)-hy);if(gu>gv){d=-gv;nu=u;nv=v>0?hy:-hy}else{d=-gu;nu=u>0?hx:-hx;nv=v}}
    else{nu=cl(u,-hx,hx);nv=cl(v,-hy,hy);d=Math.hypot(nu-u,nv-v)}
    surf=toW(s,nu,nv);core=hx>=hy?toW(s,cl(u,-(hx-hy),hx-hy),0):toW(s,0,cl(v,-(hy-hx),hy-hx))}
  else{const c=circ(s);let x=p[0]-c.c[0],y=p[1]-c.c[1],l=Math.hypot(x,y);if(l<.003){x=1/c.r;y=0;l=0;surf=[c.c[0]+1,c.c[1]]}else surf=[c.c[0]+x*c.r/l,c.c[1]+y*c.r/l];d=l-c.r;core=c.c}
  if(!(thr>d))return p;let x=surf[0]-core[0],y=surf[1]-core[1],l=Math.hypot(x,y);if(l<.003){x=1;y=0;l=thr}return[surf[0]+x*thr/l,surf[1]+y*thr/l]}
function dist(s,p){if(s.kind==='circle')return Math.hypot(p[0]-s.c[0],p[1]-s.c[1])-s.r;
  if(s.kind==='obb'){const[u,v]=toL(s,p);const a=Math.abs(u)-s.h[0],b=Math.abs(v)-s.h[1];return a<=0&&b<=0?Math.max(a,b):Math.hypot(Math.max(a,0),Math.max(b,0))}
  const o=lib.outline(s);let m=1e9;for(let i=0;i<o.length;i++){const a=o[i],b=o[(i+1)%o.length],x=b[0]-a[0],y=b[1]-a[1],t=cl(((p[0]-a[0])*x+(p[1]-a[1])*y)/(x*x+y*y||1),0,1);m=Math.min(m,Math.hypot(p[0]-a[0]-x*t,p[1]-a[1]-y*t))}return(lib.inPoly(o,p[0],p[1])?-m:m)-(s.grow||0)}
function points(volPts,zones,lod){const o=obb9(volPts),st=lod*2,c=[toW(o,o.h[0],o.h[1]),toW(o,o.h[0],-o.h[1]),toW(o,-o.h[0],-o.h[1]),toW(o,-o.h[0],o.h[1])],out=[];
  // engine corner order: +u+v, +u-v, -u-v, -u+v (v axis = (ay,-ax)); toW uses the same v axis
  for(const z of zones)for(let s=0;s<4;s++){const a=c[s],b=c[(s+1)%4],L=Math.hypot(a[0]-b[0],a[1]-b[1]),n=Math.trunc(L/st),mg=(L-n*st)/2;
    for(let i=0;i<=n;i++){const t=L>0?(i*st+mg)/L:0;out.push(push(z,[a[0]+(b[0]-a[0])*t,a[1]+(b[1]-a[1])*t],st))}}
  return{o,out}}
// reachable cells from outside, 2 unit grid, only needed when more than one zone
function flood(zones){let x0=1e9,x1=-1e9,y0=1e9,y1=-1e9;for(const z of zones)for(const p of lib.outline(z)){x0=Math.min(x0,p[0]);x1=Math.max(x1,p[0]);y0=Math.min(y0,p[1]);y1=Math.max(y1,p[1])}
  x0-=50;y0-=50;x1+=50;y1+=50;const w=Math.ceil((x1-x0)/2),h=Math.ceil((y1-y0)/2),g=new Uint8Array(w*h),q=[0];g[0]=1;
  const fr=(i,j)=>zones.every(z=>dist(z,[x0+i*2+1,y0+j*2+1])>=HUMR);
  while(q.length){const k=q.pop(),i=k%w,j=(k/w)|0;for(const[a,b]of[[1,0],[-1,0],[0,1],[0,-1]]){const x=i+a,y=j+b;if(x<0||y<0||x>=w||y>=h)continue;const n=y*w+x;if(g[n])continue;if(fr(x,y)){g[n]=1;q.push(n)}else g[n]=2}}
  return p=>{const i=Math.floor((p[0]-x0)/2),j=Math.floor((p[1]-y0)/2);for(let a=-1;a<2;a++)for(let b=-1;b<2;b++){const x=i+a,y=j+b;if(x<0||y<0||x>=w||y>=h||g[y*w+x]===1)return true}return false}}
function loadScene(key){const armor=ad.vehicleArmor(key,opts);if(!armor)return null;const lo={game,source,extras:armor.extras};
  const L=armor.model?sl.load(armor.model,lo):armor.extras.length?sl.loadExtras(lo):null;return{armor,scene:L&&L.scene,err:L&&L.error}}
function lodRadius(sc,facts){const pts=[];for(const v of sc.volumes){const able=new Set(lib.DEFAULT_ABLE);facts.applyAble(v.name,able);if(able.has('visible')&&!able.has('__disabled'))pts.push(...lib.volumePoints(v))}return Math.max(0,...pts.map(p=>Math.hypot(p[0],p[1])))}
function zoneTags(model){const m=new Map(),b=model&&src.get(model);if(!b)return m;const t=b.toString('latin1').replace(/;[^\n]*/g,'');const re=/\{\s*obstacle\s+"([^"]*)"/gi;let x;
  while((x=re.exec(t))){let d=1,i=x.index+1;for(;i<t.length&&d;i++)d+=t[i]==='{'?1:t[i]==='}'?-1:0;const g=/\{\s*tags\s+([^}]*)\}/i.exec(t.slice(x.index,i));m.set(lc(x[1]),[lc(x[1]),...(g?[...g[1].matchAll(/"([^"]*)"/g)].flatMap(y=>lc(y[1]).split(' ')):[])])}return m}
module.exports=Object.assign({zoneTags},{points,push,dist,obb9,flood,loadScene,partsOf,lodRadius,ad,src,lib,opts,HUMR});

const keys=ad.keys(src).filter(k=>k.startsWith('resource/entity/-vehicle/')&&k.endsWith('.def'));
const modHas=k=>ROOTS.some(r=>fs.existsSync(path.join(r,k)));
const ps=ad.parse(src,'resource/set/registry/obstacles.reg',null,[]),reg=lib.readObstacleReg(ps);
// soldier lod radius: top view radius of the visible volumes of humanskin/human/human.def (eGameEntityAreas.cpp UpdateBounds)
const HK='resource/entity/humanskin/human/human.def',LOD=lodRadius(loadScene(HK).scene,lib.defFacts(ad.parse(src,HK,null,[])));

// arc of the turret bone: {bone "x" {limits a b}} of the def (last one), else of the model
function arcOf(root,model,bn){let r=null;const ms=new Set(MODES);(function w(b){for(const c of ad.kids(b,ms)){if(nm(c)==='bone'&&lc(ad.str0(c)||'')===lc(bn))for(const k of ad.kids(c,ms))if(nm(k)==='limits'){const n=k.items.slice(1).map(y=>Number(y.value)).filter(y=>!isNaN(y));if(n.length)r=n.length>1?n:[-n[0],n[0]]}w(c)}})(root);
  if(!r&&model){const t=src.get(model).toString('latin1').replace(/;[^\n]*/g,''),i=t.search(new RegExp('\\{\\s*bone\\s+(?:\\w+\\s+)?"'+bn+'"','i'));if(i>=0){const rest=t.slice(i+5),e=rest.search(/\{\s*bone/i),m=/\{\s*limits\s+(-?[\d.]+)(?:\s+(-?[\d.]+))?/i.exec(e<0?rest:rest.slice(0,e));if(m)r=m[2]!=null?[+m[1],+m[2]]:[-m[1],+m[1]]}}return r}
function run(only){const res={lod:LOD,rows:[],skipped:[],errors:[],units:0};let i=0;
for(const key of keys){const name=key.split('/').pop().slice(0,-4);
  if(only.length&&!only.some(f=>f===name||(f.includes('/')||f.endsWith('/')?key.replace('resource/entity/-vehicle/','').startsWith(f):key.split('/').includes(f))))continue;
  if(/_x+$/.test(name)){res.skipped.push([key,'wreck']);continue}
  if(!modHas(key)){res.skipped.push([key,'base game only']);continue}
  ++i;
  try{const root=ad.parse(src,key,null,[]);if(!root||!root.items.find(x=>x.k==='BLOCK')){res.errors.push([key,'unreadable']);continue}
    const PM=partsOf(root,key),sw=PM.sw,parts=[...PM.values()],rep=parts.filter(p=>p.rt>0);if(!rep.length){res.skipped.push([key,'no repairable part']);continue}
    const l=loadScene(key);if(!l||!l.scene){res.errors.push([key,'no scene '+(l&&l.err)]);continue}
    res.units++;const facts=lib.defFacts(root,MODES),sc=l.scene,names=new Set(parts.map(p=>p.name));
    const vols=sc.volumes.filter(v=>v.shape).map(v=>{const a=l.armor.volumes[v.name]||Object.values(l.armor.volumes).find(x=>lc(x.name)===lc(v.name))||{tags:[lc(v.name)]};return{v,name:lc(v.name),first:a.tags[0]||'',part:lc(a.component||a.tags[0]||''),bone:v.bone}});
    const dup=new Map();for(const x of vols){if(!dup.has(x.first))dup.set(x.first,[]);dup.get(x.first).push(x)}
    let tb=sc.bones.find(b=>/(^|\/)turret$/i.test(b.path))||sc.bones.find(b=>/(^|\/)turret[^\/]*$/i.test(b.path)&&!/turret_drive$/i.test(b.path));
    {const tv=tb&&sc.bones.find(b=>/(^|\/)traverse$/i.test(b.path)&&tb.path.startsWith(b.path+'/'));if(tv)tb=tv}   // a mount that turns on a traverse bone
    const obId=lc(facts.obstacleId||''),hc=reg.get(obId)?reg.get(obId).costs.get('human'):null;
    const row={key,name,obId,humanCost:hc,able:facts.tags.includes('x')||undefined,parts:[]};
    const LM=tb?arcOf(root,l.armor.model,tb.name):null;const poses=!tb?[0]:LM&&Math.abs(LM[1]-LM[0])<340?[...new Set([0,LM[0],LM[1]])]:[0,90,180,270];row.arc=LM;const byPose={};
    for(const deg of poses){const a=deg*Math.PI/180,C=Math.cos(a),S=Math.sin(a),o=tb&&tb.world;
      const turned=v=>tb&&deg&&(v.bone===tb.path||String(v.bone).startsWith(tb.path+'/'));
      const pts=new Map();for(const x of vols){let p=lib.volumePoints(x.v);if(turned(x.v))p=p.map(q=>[o[9]+(q[0]-o[9])*C-(q[1]-o[10])*S,o[10]+(q[0]-o[9])*S+(q[1]-o[10])*C,q[2]]);pts.set(x,p)}
      // zones: explicit ones as obscheck; the auto one refitted on the turned volumes
      const base=obs.obstacleOf(sc,facts);let sets;
      if(base.kind==='explicit'){// eCannonExtender::ShowObstacleZones: move shows the zones tagged {move {obstacle X}} and hides the attack ones, attack the other way round.
        // UpdatePoints takes every zone, hidden or not (all); only shown zones block (zones).
        const zt=zoneTags(l.armor.model);const tg=s=>zt.get(lc(s.name||''))||[lc(s.name||'')];const all=base.shapes.map(s=>s.shape);
        row.zoneTags=base.shapes.map(s=>tg(s).join('+'));const mv=sw.move,at=sw.attack;
        const st=(h,w)=>base.shapes.filter(s=>{let on=true;if(tg(s).includes(h))on=false;if(tg(s).includes(w))on=true;return on}).map(s=>s.shape);
        sets=mv&&at?[{mode:'move',zones:st(at,mv),all},{mode:'fire',zones:st(mv,at),all}]:[{mode:'all',zones:all,all}]}
      else{const used=base.vols.map((b,ix)=>({b,p:(vols.find(x=>x.v.name===b.name)||{})})).filter(z=>z.b.obstacle&&z.p.v&&(base.ignoreHeight||lib.passesHeight(z.b.pts))).map(z=>pts.get(z.p));
        const f=facts.compound?used.map(p=>lib.fitShape(p)):used.length?[lib.fitShape(used.flat())]:[];sets=[{mode:'auto',zones:f,all:f}]}
      row.kind=base.kind;byPose[deg]={pts,sets,turned}}
    row.zones=byPose[0].sets.map(s=>({mode:s.mode,n:s.zones.length,shapes:s.zones.map(z=>z.kind==='obb'?`box ${(z.h[0]/10).toFixed(2)}x${(z.h[1]/10).toFixed(2)} at ${(z.c[0]/20).toFixed(2)},${(z.c[1]/20).toFixed(2)}`:z.kind==='circle'?`circle r${(z.r/20).toFixed(2)} at ${(z.c[0]/20).toFixed(2)},${(z.c[1]/20).toFixed(2)}`:'polygon '+z.verts.length)}));
    const floods=new Map();
    for(const p of rep){const mine=vols.filter(x=>x.part===p.name);const pr={part:p.name,rt:p.rt,at:p.at,vols:[]};row.parts.push(pr);
      if(!mine.length){pr.cls='NO_VOLUME';pr.near=vols.filter(x=>x.name.replace(/\d+$/,'')===p.name.replace(/\d+$/,'')).map(x=>x.name+'>'+x.part+(names.has(x.part)?'':' (no such part)'));pr.defNames=Object.values(l.armor.volumes).filter(v=>lc(v.component||v.tags[0])===p.name).map(v=>v.name);continue}
      for(const x of mine){const twin=dup.get(x.first);const target=twin[0];const vr={vol:x.name,first:x.first,poses:[]};if(twin.length>1&&target!==x)vr.wrong=target.name+(target.part===x.part?'':' of part '+target.part);
        for(const deg of poses){const bp=byPose[deg];if(deg&&!bp.turned(target.v)&&row.kind==='explicit')continue;
          for(const s of bp.sets){const{o,out}=points(bp.pts.get(target),s.all,LOD);
            let ok=out.filter(q=>s.zones.every(z=>dist(z,q)>=HUMR));const nf=ok.length;
            if(s.zones.length>1&&ok.length){const k=deg+s.mode;if(!floods.has(k))floods.set(k,flood(s.zones));ok=ok.filter(floods.get(k))}
            const hull=lib.fitShape(s.zones.length?s.zones.flatMap(z=>lib.outline(z)):[[0,0],[1,0],[0,1]]);
            const side=new Set(ok.map(q=>{if(hull.kind==='circle'){return Math.round(Math.atan2(q[1]-hull.c[1],q[0]-hull.c[0])/(Math.PI/2)+4)%4}const[u,v]=toL(hull,q);const a=Math.abs(u)-hull.h[0],b=Math.abs(v)-hull.h[1];return a>b?(u>0?0:2):(v>0?1:3)}));
            const far=ok.length?Math.min(...ok.map(q=>Math.max(0,dist(o,q))))/U:null;
            const distinct=[];for(const q of ok)if(!distinct.some(r=>Math.hypot(r[0]-q[0],r[1]-q[1])<2))distinct.push(q);
            vr.poses.push({deg,mode:s.mode,n:out.length,clear:nf,free:ok.length,spots:distinct.length,sides:side.size,far:far==null?null:+far.toFixed(2),cls:!out.length?'NO_POINTS':!ok.length?'NONE_FREE':distinct.length<3?'FEW_FREE':side.size<2?'ONE_SIDE':'FINE'})}}
        vr.bone=x.bone;const w=byPose[0].pts.get(x);vr.c=[0,1,2].map(k=>(Math.min(...w.map(q=>q[k]))+Math.max(...w.map(q=>q[k])))/2);pr.vols.push(vr)}
      // nearest trap: soldier 3 m out, 16 directions; the engine takes the nearest volume (3D) of the part. {deg,mode,bad:how many of 16 lead to a spot with no free point}
      const ctr={};for(const deg of poses)ctr[deg]=mine.map(m=>{const P=[...new Map(byPose[deg].pts.get(m).map(p=>[p.map(t=>t.toFixed(2)).join(),p])).values()];return[0,1,2].map(k=>P.reduce((q,p)=>q+p[k],0)/P.length)});
      pr.trap=[];for(const deg of poses)for(const s of byPose[deg].sets){let bad=0,few=0;const most=Math.max(...pr.vols.map(v=>{const q=v.poses.find(q=>q.deg===deg&&q.mode===s.mode)||v.poses.find(q=>q.mode===s.mode);return q?q.spots:0}));const good=pr.vols.some(v=>{const q=v.poses.find(q=>q.deg===deg&&q.mode===s.mode)||v.poses.find(q=>q.mode===s.mode);return q&&q.free>0});
        for(let a=0;a<48;a++){const R=[1,3,8][a>>4],x=130*R*Math.cos(a*Math.PI/8),y=70*R*Math.sin(a*Math.PI/8);let bd=1e18,bi=0;mine.forEach((m,ix)=>{const c=ctr[deg][ix];const d=(c[0]-x)**2+(c[1]-y)**2+c[2]**2;if(d<bd){bd=d;bi=ix}});
          const q=pr.vols[bi].poses.find(q=>q.deg===deg&&q.mode===s.mode)||pr.vols[bi].poses.find(q=>q.mode===s.mode);if(q&&!q.free)bad++;else if(q&&q.spots<3&&most>=3)few++}
        if(bad||few)pr.trap.push({deg,mode:s.mode,bad,few,other:good})}}
    row.vols=vols.map(x=>x.name);row.vc={};for(const x of vols){const w=byPose[0].pts.get(x);row.vc[x.name]=[[0,1,2].map(k=>Math.min(...w.map(q=>q[k]))),[0,1,2].map(k=>Math.max(...w.map(q=>q[k])))]}row.ctr={};for(const x of vols){const P=[...new Map(byPose[0].pts.get(x).map(p=>[p.map(t=>t.toFixed(2)).join(),p])).values()];row.ctr[x.name]=[0,1,2].map(k=>P.reduce((q,p)=>q+p[k],0)/P.length)}row.bones=Object.fromEntries(sc.bones.map(b=>[b.path,b.world]));row.helpers=[];
    for(const x of vols.filter(x=>x.name.startsWith('robz_spot_'))){const h={name:x.name,part:x.part,err:[]};row.helpers.push(h);
      if(!names.has(x.part))h.err.push('NO SUCH PART '+x.part);
      if(vols.filter(y=>y.name===x.name).length>1)h.err.push('NAME TWICE');
      const m=vols.filter(y=>y.part===x.part);if(m[0]!==x&&vols.indexOf(m[0])>vols.indexOf(x))h.err.push('NOT LAST');
      const real=m.filter(y=>!y.name.startsWith('robz_spot_'));if(real.length&&vols.indexOf(real[0])>vols.indexOf(x))h.err.push('HELPER BEFORE THE REAL VOLUME (broken view): call it last');
      if(!real.length&&!/^robz_spot_/.test(String(x.bone).split('/').pop()))h.err.push('PART HAS NO OTHER VOLUME: use robz_repair_spot (own bone), not _on');
      const ab=new Set(lib.DEFAULT_ABLE);facts.applyAble(x.v.name,ab);if(ab.size)h.err.push('ABLE NOT CLEAR '+[...ab]);
      for(const deg of poses){const P=byPose[deg].pts,b=[1e9,-1e9,1e9,-1e9,1e9,-1e9];for(const y of vols)if(!y.name.startsWith('robz_spot_'))for(const p of P.get(y))for(let k=0;k<3;k++){b[2*k]=Math.min(b[2*k],p[k]);b[2*k+1]=Math.max(b[2*k+1],p[k])}
        let o=0;for(const p of P.get(x))for(let k=0;k<3;k++)o=Math.max(o,b[2*k]-p[k],p[k]-b[2*k+1]);if(o>.5)h.err.push('OUT OF BOUNDS '+o.toFixed(1)+' units at turret '+deg)}}
    res.rows.push(row)}catch(e){res.errors.push([key,e.stack.split('\n').slice(0,3).join(' ')])}}
return res}
Object.assign(module.exports,{run,ADD});
if(require.main===module)fs.writeFileSync(process.argv[2],JSON.stringify(run(only)));


