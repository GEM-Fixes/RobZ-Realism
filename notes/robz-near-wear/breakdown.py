# All effects of one near burst, every shell, target and range. Old rules: read from RobZ main 45dd126d5 (script) and as2 1.3.0 (blast, crew, health).
# Writes breakdown.json. Percent unless the effect says otherwise. null = not known from the files.
import json, math
from calc import soft, gung, gunh, lt, md, mean, oldband
import rules as NR   # the new chances: the same source as the script robz_nearwear.inc
INF=float('inf')
S=[ # id, label, group, class, blast layers (energy, full to m, zero at m)
('20','20 mm HE','Guns','s',[(.8,.1,.2),(.2,1.5,2.5)]),
('37','37 mm HE','Guns','s',[(1.44,.1,.2),(1,2.32,4.64),(.1,5.8,5.8)]),
('57','57 mm HE','Guns','s',[(1.92,.1,.2),(1,2.56,5.12),(.1,6.4,6.4)]),
('75','75 mm','Guns','c0',[(4.025,.1,.2),(1.2,4.25,7.65),(.1,9.35,9.35)]),
('88','88 mm','Guns','c0',[(6.325,.4,.5),(3.6,1.5,2),(1.2,5.25,9.45),(.1,12.6,12.6)]),
('105','105 mm','Guns','c1',[(7.475,.8,1),(3.6,2.5,3),(3.5,4,5),(1.5,8.05,12.65),(.1,14.95,14.95)]),
('122','122 mm','Guns','c1',[(8.625,.8,1),(3.6,2.5,3),(3.5,4,5),(1.5,8.75,13.75),(.1,16.25,16.25)]),
('155','155 mm','Guns','c2',[(14,0,2),(2.8,5.5,6),(1.5,13.3,20.9),(.1,24.7,24.7)]),
('203','203 mm','Guns','c3',[(24.1,0,2.5),(10.845,7.23,12.05),(1.5,18.915,27.645),(.1,34.92,34.92)]),
('280','280 mm Br-5','Guns','c4',[(42,0,2.5),(18.9,12.6,21),(1.5,30.55,44.65),(.1,56.4,56.4)]),
('600','600 mm Karl','Guns','c6',[(71.8,5.5,14.5),(32.3,14.5,27),(1.2,45,63),(.1,72,72)]),
('m50','50 mm mortar','Mortars','m',[(1.2,2.5,4.6),(.1,5.6,5.6)]),
('m82','82 mm mortar','Mortars','c0',[(3.335,.1,.2),(1.2,3.95,7.11),(.1,8.69,8.69)]),
('m120','120 mm mortar','Mortars','c1',[(7.82,.4,.5),(1.5,8.26,12.98),(.1,15.34,15.34)]),
('bm13','BM-13','Rockets','c2',[(11.8,2,6),(1.2,10.92,17.64),(.1,21.84,21.84)]),
('nw41','15 cm Nebelwerfer','Rockets','c2',[(7.8,1,3),(1.2,6.9,12.65),(.1,14.95,14.95),(1,10,15),(.5,14,18)]),
('bm31','BM-31','Rockets','c4',[(33.3,2.5,6.5),(15,6.5,12.5),(1.2,21,29),(.1,33.5,33.5)]),
('r28','28 cm rocket','Rockets','c4',[(40,3,8),(18,8,15),(1.2,25,35),(.1,40,40)]),
('st','Sturmtiger 380 mm','Rockets','c5',[(54.3,4,11),(24.4,11,20.5),(1.2,34,47.5),(.1,54.5,54.5)]),
('b500','500 lb bomb','Bombs','b',[(53.6,4,10.5),(24.1,10.5,20),(1.2,33.5,47),(.1,53.5,53.5)]),
('f1','F-1 grenade','Hand grenades','g',[(1.1,4.5,8)]),
('m24','M24 grenade','Hand grenades','g',[(1.3,2,4.5),(.5,3.5,8.5)])]
T=[('soldier_stand','Soldier, standing'),('soldier_prone','Soldier, lying'),('cannon','Cannon'),('portable','Portable weapon'),('truck','Truck or car'),
('halftrack','Half-track, armored car'),('open_light','Open-top light vehicle'),('open_medium','Open top on a medium hull'),('light_tank','Light tank'),('medium_tank','Medium tank'),('heavy_tank','Heavy tank')]
D=[1,2,3,5,7,10,15,20,30,45,60]
EF={'destroyed':'Destroyed by the first burst, %','bursts':'Average bursts to knock out','breakdown':'Breaks down, crew gets out, %','track':'Track on the burst side broken, %','wheel':'Wheels or tires broken, %',
'gun':'Gun disabled, %','gun_blocked':'Gun disabled when a plate shields it, %','engine':'Engine broken, %','engine_blocked':'Engine broken when its plate holds, %','crew':'Each named crew man killed, %','crew_blocked':'Each crew man killed when the plates hold, %',
'killed':'Killed, player-owned, %','killed_ai':'Killed, computer-run, %','wounded':'Wounded by fragments, player-owned, %','health':'Health lost to the blast, of 150'}
def en(L,d): return [e if d<i else 0 if d>o else (e if d==i else e*(o-d)/(o-i)) for e,i,o in L]   # as GetDamageAt
B3=['k1','k2','k3','cle','cl']; B2=['k1','k2','k3','cl']
def tb(a,b): return {'c3':dict(zip(B3,a)),'c2':dict(zip(B2,b))}
P={ # part tables, percent [read]
'soft':dict(engine=tb([94,89,84,70,51],[81,76,70,40]),wheel=tb([85,85,81,72,60],[72,72,69,51]),gun=tb([75,70,64,51,36],[61,56,51,28]),crew=tb([51,47,42,33,23],[40,36,33,17])),
'gun':dict(gun=tb([98,94,90,76,56],[87,82,76,44]),wheel=tb([90,90,86,77,63],[77,77,73,54])),
'lt':dict(engine=tb([55,48,40,20,10],[40,34,28,12]),engine_blocked=tb([20,14,8,2,0],[13,9,5,1]),gun=tb([45,40,33,20,12],[32,28,23,10]),gun_blocked=tb([15,13,11,6,4],[10,9,7,3]),
  crew=tb([25,22,18,10,5],[17,15,12,5]),crew_blocked=tb([10,7,4,1,0],[6,4,2,0]),track=tb([82,80,76,72,63],[62,57,52,42]),wheel=tb([70,70,66,60,49],[60,60,57,42])),
'md':dict(engine=tb([30,25,18,7,3],[21,17,12,4]),engine_blocked=tb([6,4,2,0,0],[4,2,1,0]),gun=tb([30,26,22,14,9],[20,17,14,7]),gun_blocked=tb([10,8,6,3,2],[6,5,4,2]),
  crew=tb([12,10,8,4,2],[8,6,5,2]),crew_blocked=tb([4,3,2,0,0],[2,1,1,0]),track=tb([75,72,68,62,52],[55,50,45,34])),
'hv':dict(engine=tb([18,15,10,4,1],[12,9,6,2]),engine_blocked=tb([4,3,1,0,0],[2,1,0,0]),gun=tb([24,20,17,10,6],[16,13,11,5]),gun_blocked=tb([8,7,5,3,2],[5,4,3,1]),
  crew=tb([8,6,4,2,1],[5,4,3,1]),crew_blocked=tb([3,2,1,0,0],[1,1,0,0]),track=tb([65,62,58,52,42],[45,41,37,25]))}
RING={'soft':dict(wheel=(30,20,12,0)),'lt':dict(track=(15,10,6,5),wheel=(28,18,10,8)),'md':dict(track=(8,5,2,0)),'hv':dict(track=(5,3,1,0))} # c3 c2 c1 c0
OPENRING=(3,2,1,1)
FR=dict(track={'b5':(5,3,1,0),'b6':(2,1,1,0)},wheel={'b5':(10,6,3,0),'b6':(3,2,1,0)},gun={'b5':(5,3,1,0),'b6':(2,1,1,0)})
OPENFAR={'b4':(8.7,)*4,'b5':(3.75,2.25,.9,.45),'b6':(1.5,.9,.9,.45)}  # one man at random is killed
IDX={'c3':0,'c2':1,'c1':2,'c0':3}
HULL={'soft':soft,'lt':lt,'md':md,'hv':tb([.10,.08,.06,.02,.01],[.06,.05,.03,.01])}
def eclass(c): return {'c4':'c3','c5':'c3','c6':'c3','m':'c0','s':'c0'}.get(c,c)
def state(c,L,d,fam):
    """today: how a vehicle (not a gun) takes the burst. returns (kind, class, [(share, table class, band)])"""
    E=en(L,d); m=max(E)
    if m<=0: return ('none',None,[])
    if c=='g': return ('plain','c0',[])
    if c=='b':
        E2=[e for e in E if e>10.6]
        if not E2: return ('plain','c0',[])
        k='c3' if max(E2)>17.5 else 'c2'; E=sorted(E2,reverse=True)
        b=('k1' if len(E)>1 else 'cle' if E[0]>10 else 'cl') if k=='c3' else ('k1' if len(E)>1 and E[0]>9 else 'cl')
        return ('near',k,[(1,k,b)])
    k=eclass(c)
    if k in('c0','c1'):
        lim=.9 if (fam=='soft' and k=='c0') else 1
        if m<=lim: return ('plain',k,[])
        l=sum(e>1.5 for e in E)
        if k=='c0' and m>3: k='c1'
        if k=='c1':
            if l>=2: return ('near',k,[(1,'c2','k3')] if m>5 else [(.75,'c2','cl')])
            if l==1: return ('near',k,[(.45,'c2','cl')])
            return ('near',k,[])
        return ('near',k,[(.3,'c2','cl')] if fam=='soft' else [])
    b=oldband(k,sorted(E,reverse=True))[1]
    if m<=1: return ('plain',k,[])
    return ('near',k,[] if b in(None,'ring') else [(1,k,b)])
def part(fam,eff,st):
    kind,k,mix=st
    if kind=='none': return 0
    if kind=='near':
        p=sum(s*P[fam][eff][kk][b] for s,kk,b in mix); rest=1-sum(s for s,_,_ in mix)
        if fam=='soft' and k=='c0': return p
        r=RING.get(fam,{}).get(eff); return p+(rest*r[IDX[k]] if r else 0)
    return None
def frag(eff,k,m):
    if eff not in FR: return None
    return FR[eff]['b5' if m>.1 else 'b6'][IDX[k]] if m>.02 else 0
def soldier(L,d,prone):
    E=[e for e in en(L,d*(1.25 if prone else 1)) if e>0]
    pts=[(0,0),(.2,.08),(.5,.15),(1,.2),(3,.3),(10,.5),(100,.7)]
    def f(x):
        for (a,b),(c,e) in zip(pts,pts[1:]):
            if x<=c: return b+(e-b)*(x-a)/(c-a)
        return .7
    flat=lambda e:300 if e>.99 else 250 if e>.79 else 200 if e>.59 else 0
    pl=sum(f(e)*875+flat(e) for e in E); ai=sum(200*e+flat(e) for e in E)
    z=max([e for e in E if e<=.59],default=0)
    w=0 if pl>=150 or not E else 45 if z>.3 else 37 if z>.1 else 30
    return dict(killed=100*(pl>=150),killed_ai=100*(ai>=150),wounded=w,health=min(150,round(pl)))
def pool(E,ek,steps):
    r=[(1,3),(.6495,2),(.4647,1),(.3536,.5)]; s=0; full=False
    for e in E:
        for q,n in r:
            if e>ek*q: s+=n; break
    if s>=steps: return 1
    if s==0: return INF
    return math.ceil(steps/s) if s>=1 and s==int(s) else steps/s
def guns(u,c,L,d,new):
    E=en(L,d); m=max(E); s=sorted(E,reverse=True); ek,steps=(3,6) if u=='cannon' else (1.1,4); k=eclass(c)
    o=dict(destroyed=0,bursts=INF,gun=0);
    if u=='cannon': o['wheel']=0
    if m<=0: return o
    if c=='g':
        o['destroyed']=100*(m>ek); o['bursts']=1 if m>ek else pool(E,ek,steps); o['gun']=None
        if u=='cannon': o['wheel']=0 if m<=1.5 else 100
        return o
    if c=='b':
        E2=sorted([e for e in E if e>10.6],reverse=True)
        if E2:
            kk='c3' if E2[0]>17.5 else 'c2'; b=('k1' if len(E2)>1 else 'cle') if kk=='c3' else 'cl'
            o['bursts']=mean(0,(gung[kk][b],gunh[kk][b])); o['gun']=P['gun']['gun'][kk][b]
            if u=='cannon': o['wheel']=P['gun']['wheel'][kk][b]
        else: o['gun']=8*(m>ek);
        if not E2 and u=='cannon': o['wheel']=20 if 1.1<m<=1.5 else 100*(m>1.5)
    elif k in('c0','c1'):
        o['gun']=(25 if k=='c1' else 8)*(m>ek)+frag('gun',k,m)
        if u=='cannon': o['wheel']=100 if m>2.5 or m>1.5 else 20 if m>1.1 else frag('wheel',k,m)
        if k=='c1': o['bursts']=2 if m>ek else max(2,pool(E,ek,steps))
    else:
        b=oldband(k,s)[1]
        if b and b!='ring':
            o['bursts']=mean(0,(gung[k][b],gunh[k][b])); o['gun']=P['gun']['gun'][k][b]
            if u=='cannon': o['wheel']=P['gun']['wheel'][k][b]
    if new: new_gun(u,c,s,o,ek,steps,k)
    return o
RC={'280':'c4','600':'c8','bm31':'c6','r28':'c5','st':'c7','b500':'c7'}   # rule class of the large rounds, else the class above
def bursts(d,p,n,cap=INF,full=6):
    """average bursts until knocked out: d at once, else n of `full` points with chance p; cap = bursts after which the old gun wear ends it"""
    if d>=1: return 1
    if d<=0 and p<=0: return cap
    if cap==INF:
        e=[0]*(full+n)
        for i in range(full-1,-1,-1): e[i]=(1+(1-d)*p*e[i+n])/(1-(1-d)*(1-p))
        return e[0]
    st={0:1.}; t=0
    for _ in range(int(cap)):
        t+=sum(st.values()); z={}
        for q,v in st.items():
            z[q]=z.get(q,0)+v*(1-d)*(1-p)
            if q+n<full: z[q+n]=z.get(q+n,0)+v*(1-d)*p
        st=z
    return t
def dead(o,x=100):
    for e in o: o[e]='X'
    o['destroyed']=x; o['bursts']=1
def new_gun(u,c,E,o,ek,steps,k):
    cc=RULE.get(CUR[0]);
    if not cc: return
    kind,x=NR.row(cc,E)
    if kind is None: return
    if kind=='S': return dead(o)
    c2,r=x; n0=o['bursts'] if k in('c0','c1') and c!='b' else INF; n0=n0 if n0==INF else math.ceil(n0)
    if kind=='far': d,p,n=NR.CL[c2]['fd' if u=='cannon' else 'pfd'][r],NR.CL[c2]['far'][1 if u=='cannon' else 2][r] or 0,1
    elif u=='cannon': d,(p,n)=r[2],r[5]
    else: d,p,n=r[6],NR.CL[c2].get('pw',1),3
    o['destroyed']=100*d; o['bursts']=bursts(d,p,n,n0)
CUR=[None]; RULE={}
for _s in S:
    if _s[3] not in('g','s','m'): RULE[_s[0]]=RC.get(_s[0],_s[3])
def vehicle(u,c,L,d,new):
    fam={'truck':'soft','halftrack':'lt','open_light':'lt','light_tank':'lt','open_medium':'md','medium_tank':'md','heavy_tank':'hv'}[u]
    op=u in('halftrack','open_light','open_medium'); E=en(L,d); m=max(E); s=sorted(E,reverse=True); st=state(c,L,d,fam); kind,k,mix=st
    effs=[e for e in P[fam] if not(op and e=='crew_blocked')]
    if u=='open_light': effs.remove('wheel')
    if u=='light_tank': effs.remove('wheel')
    o={'destroyed':0,'bursts':INF}
    w=sum(sh*HULL[fam][kk][b] for sh,kk,b in mix)
    if w: o['bursts']=2/w
    for e in effs:
        p=part(fam,e,st)
        if p is None:
            p=frag(e.replace('_blocked',''),k,m) if e.split('_')[0] in FR else 0 if e.startswith('crew') else None if m>.5 and c in('g','b') else 0
            if c=='b' and m>1.2: p=None
        o[e]=p
    if op:
        if kind=='near': o['crew']+=(1-sum(x for x,_,_ in mix))*OPENRING[IDX[k]]
        elif kind=='plain' and m>.02:
            b='b4' if m>1.4 else 'b5' if m>.1 else 'b6'; o['crew']=OPENFAR[b][IDX[k]]/5   # one man in five
    if u=='truck':
        o['breakdown']=0
        if kind=='plain':
            if m>2: o['destroyed']=100; o['bursts']=1
            o['breakdown']=100*(m>.5)
    if c=='b' and kind=='plain' and m>3.6 and u!='truck': o['destroyed']=o['bursts']=None
    cc=RULE.get(CUR[0])
    if new and cc and m>0:
        kind2,x=NR.row(cc,E); thin=u in('truck','halftrack','open_light')
        if thin and kind2=='S': dead(o); return o
        if u=='truck' and kind2:
            c2,r=x
            if kind2=='far': p=NR.CL[c2]['far'][0][r] or 0; dd=NR.CL[c2]['fd'][r]; o['destroyed']=100*dd; o['bursts']=bursts(dd,p,1); o['breakdown']=100*(1-dd)*NR.CL[c2]['edge'] if r==0 else 0
            else: o['destroyed']=100*r[2]; o['bursts']=bursts(r[2],r[3],3); o['breakdown']=100*(1-r[2])*r[4]
        elif thin and kind2=='near':
            r=x[1]; o['destroyed']=100*r[9]; o['bursts']=bursts(r[9],r[7],3)
            if r[8] is not None: o['crew']=100*r[8]
        elif thin and kind2=='far' and o['bursts'] is None: o['destroyed']=0; o['bursts']=INF
        elif not thin:
            t=NR.tank(cc,E,'heavy' if u=='heavy_tank' else 'light' if u=='light_tank' else 'medium')
            if t>=1: dead(o); return o
            if u=='open_medium' and cc in('c4','c5','c6','c7','c8') and kind2 in('S','near'): o['crew']=100*NR.MEDIUM_CREW*(.9 if kind2=='S' else x[1][8])
    return o
def cell(u,sh,d,new):
    _,_,_,c,L=sh; CUR[0]=sh[0]
    if u.startswith('soldier'): return soldier(L,d,u.endswith('prone'))
    if u in('cannon','portable'): return guns(u,c,L,d,new)
    return vehicle(u,c,L,d,new)
def clean(x): return None if x is None else x if x=='X' else 'never' if x==INF else round(x,1) if x<10 else round(x)
def build():
    rows=[]
    for u,_ in T:
        for sh in S:
            for d in D:
                a,b=cell(u,sh,d,0),cell(u,sh,d,1)
                for e in a: rows.append([u,e,sh[0],d,clean(a[e]),clean(b[e])])
    return rows
def pack():
    """data[target][effect][shell] = [today, proposed or 0 when unchanged], one value per range"""
    out={}
    for u,_ in T:
        out[u]={}
        for sh in S:
            a=[[cell(u,sh,d,n) for d in D] for n in (0,1)]
            for e in a[0][0]:
                x=[[clean(c[e]) for c in r] for r in a]
                out[u].setdefault(e,{})[sh[0]]=[x[0],0 if x[0]==x[1] else x[1]]
    return out
def level(u,c):
    """colour step: 0 none, 1 to 5 by average bursts, 6 destroyed every time by the first burst, 9 not known; soldiers 5 killed, 2 hurt"""
    if u.startswith('soldier'): return 5 if c['killed'] else 2 if c['health'] else 0
    b=c['bursts']
    return 9 if b is None else 0 if b==INF else 6 if c['destroyed']==100 else 5 if b<=1.5 else 4 if b<=2.5 else 3 if b<=5 else 2 if b<=20 else 1
STEP=.1; FARM=75
def clevel(u,c):
    """colour step of the first-burst chance: 6 = 100, 5 from 50, 4 from 30, 3 from 15, 2 from 5, 1 above 0 percent, 9 not known"""
    if u.startswith('soldier'): return level(u,c)
    x=c['destroyed']
    return 9 if x is None else 6 if x>=100 else 5 if x>=50 else 4 if x>=30 else 3 if x>=15 else 2 if x>=5 else 1 if x>0 else 0
def strip(u,sh,n,level=level):
    """[[level, range where it ends], ...]"""
    o=[]
    for i in range(1,int(FARM/STEP)+1):
        d=i*STEP-STEP/2; l=level(u,cell(u,sh,d,n))
        if o and o[-1][0]==l: o[-1][1]=round(i*STEP,1)
        else: o.append([l,round(i*STEP,1)])
    return o
def fine(): return {u:{sh[0]:[strip(u,sh,n) for n in (0,1)] for sh in S} for u,_ in T}
def reach(u,sh,n,f):
    r=0
    for i in range(1,int(FARM/STEP)+1):
        if f(cell(u,sh,i*STEP-STEP/2,n)): r=i*STEP
    return round(r,1)
def area(u,sh):
    """m2 in which one round destroys on average: the chance summed over the ring areas"""
    return round(sum(2*math.pi*(i*STEP-STEP/2)*STEP*(cell(u,sh,i*STEP-STEP/2,1)['destroyed'] or 0)/100 for i in range(1,int(FARM/STEP)+1)))
def zones():
    """metres, [today, new] for each target: blast = destroyed every time, chance = may be destroyed by the first burst, wear = still wears"""
    ok=lambda v:v not in(None,'X')
    F=dict(blast=lambda c:c['destroyed']==100,chance=lambda c:ok(c['destroyed']) and c['destroyed']>0,wear=lambda c:ok(c['bursts']) and c['bursts']!=INF)
    return {sh[0]:{u:{k:[reach(u,sh,n,f) for n in (0,1)] for k,f in F.items()} for u,_ in T if not u.startswith('soldier')} for sh in S}
NOTE='Near bursts in the open, no direct hit. data[target][effect][shell] = [today, new]; new is 0 when unchanged; one value per range in ranges_m. null = not known from the files, never = the rule cannot knock it out, X = destroyed at once, so the effect does not matter. today: worked out from the scripts of RobZ main 45dd126d5 and the as2 1.3.0 source, not a game test. new: the values of the patch robz_nearwear.inc (rules.py), not yet in the mod. strips[target][shell] = [today, new], pairs of level and the range in metres where it ends: 6 = destroyed every time by the first burst, then average bursts to knock out 5 = 1.5 or fewer, 4 = up to 2.5, 3 = up to 5, 2 = up to 20, 1 = more than 20, 0 = never, 9 = not known; soldiers 5 = killed, 2 = hurt, 0 = unhurt. chance[target][shell]: the same pairs for the chance of the first burst, 6 = 100, 5 from 50, 4 from 30, 3 from 15, 2 from 5, 1 above 0 percent. area[shell] = square metres in which one round destroys a truck or gun, and a portable weapon, on average. zones[shell][target] = metres [today, new]: blast, chance, wear.'
HEAD=dict(note=NOTE,ranges_m=D,far_m=FARM,targets=dict(T),effects=EF,shells={s[0]:dict(label=s[1],group=s[2]) for s in S})
if __name__=='__main__':
    p=pack(); Z=zones(); json.dump(dict(HEAD,data=p,strips=fine(),chance={u:{sh[0]:[strip(u,sh,n,clevel) for n in (0,1)] for sh in S} for u,_ in T},zones=Z,area={sh[0]:[area(u,sh) for u in ('truck','portable')] for sh in S if sh[0] in RULE}),open('breakdown.json','w'),separators=(',',':'))
    m=['# All effects of a near burst, by shell, target and range','','Near bursts in the open, no direct hit. One value: unchanged. Two values: today → new. "never": the rule cannot knock it out. "?": not known from the files. "X": destroyed at once.','',
     '- **Read from the files:** blast layers, chances, limits and crew commands (RobZ main 45dd126d5, as2 1.3.0).','- **Worked out:** every figure under "today", from those rules. Nothing was tested in a match.',
     '- **New:** the values of the patch, from rules.py, the same source as the script robz_nearwear.inc. The chances are judgment.','- **Not known:** the base game file of the 500 lb bomb (only the values in the mod files are used), and the damage of grenades and bombs to vehicle parts where the near-burst rules do not run.','']
    f=lambda v:'?' if v is None else str(v); n=len(D)+1
    g=lambda v:'none' if not v else '%.1f'%v if v<10 else '%.0f'%v
    pair=lambda z:g(z[1]) if z[0]==z[1] else g(z[0])+' → '+g(z[1])
    m+=['## Distances in meters, today → new','','Blast zone: destroyed every time by the first burst.','',
     '| Shell | Blast zone: trucks, guns, light vehicles | Blast zone: tanks | Trucks, guns, portables: a first burst can destroy | Wear on trucks | Wear on guns | Wear on portables |','|'+'---|'*7]
    for sh in S:
        z=Z[sh[0]]; m.append('| '+' | '.join([sh[1],pair(z['truck']['blast']),pair(z['heavy_tank']['blast']),pair(z['truck']['chance']),pair(z['truck']['wear']),pair(z['cannon']['wear']),pair(z['portable']['wear'])])+' |')
    m+=['','Area destroyed by one round on average, square metres: '+'; '.join(f'{sh[1]} {area("truck",sh)} (portable {area("portable",sh)})' for sh in S if sh[0] in RULE)+'.','']
    for u,l in T:
        m+=['## '+l,'']
        for e,q in p[u].items():
            m+=['### '+EF[e],'','| Shell | '+' | '.join(f'{d} m' for d in D)+' |','|'+'---|'*n]
            for sh in S:
                a,b=q[sh[0]]; m.append(f'| {sh[1]} | '+' | '.join(f(x) if not b or b[i]==x else f'{f(x)} → {f(b[i])}' for i,x in enumerate(a))+' |')
            m.append('')
    open('breakdown.md','w').write('\n'.join(m)); print(len(m))
