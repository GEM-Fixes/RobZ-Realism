# Old and new near-miss chances. Layers and old chances: read from RobZ main 74ef14358. New chances: proposal.
import functools
R={ # round: (class, layers energy, inner, outer)
'75 mm':('c0',[(4.025,.1,.2),(1.2,4.25,7.65),(.1,9.35,9.35)]),
'105 mm':('c1',[(7.475,.8,1),(3.6,2.5,3),(3.5,4,5),(1.5,8.05,12.65),(.1,14.95,14.95)]),
'155 mm':('c2',[(14,0,2),(2.8,5.5,6),(1.5,13.3,20.9),(.1,24.7,24.7)]),
'203 mm':('c3',[(24.1,0,2.5),(10.845,7.23,12.05),(1.5,18.915,27.645),(.1,34.92,34.92)]),
'28 cm rocket':('c4',[(40,3,8),(18,8,15),(1.2,25,35),(.1,40,40)]),
'38 cm Sturmtiger':('c5',[(54.3,4,11),(24.4,11,20.5),(1.2,34,47.5),(.1,54.5,54.5)]),
'60 cm Karl':('c6',[(71.8,5.5,14.5),(32.3,14.5,27),(1.2,45,63),(.1,72,72)])}
DIST=[1,2,3,5,10,15,20]
def en(L,d): return sorted([e if d<=i else (0 if d>=o else e*(o-d)/(o-i)) for e,i,o in L],reverse=True)
def oldband(c,E):
    m=E[0]; l=sum(e>1.5 for e in E)
    if c in('c3','c4','c5','c6'):
        if l>=2: return 'c3',('k1' if m>15 else 'k2' if m>11 else 'k3')
        if l==1: return 'c3',('cle' if m>10 else 'cl')
        return 'c3',('ring' if m>1 else None)
    if c=='c2':
        if l>=2: return 'c2',('k1' if m>9 else 'k2' if m>5 else 'k3')
        if l==1: return 'c2','cl'
        return 'c2',('ring' if m>1 else None)
    return c,None
soft={'c3':dict(k1=.91,k2=.86,k3=.81,cle=.66,cl=.48),'c2':dict(k1=.77,k2=.72,k3=.66,cl=.38)}
gung={'c3':dict(k1=.98,k2=.94,k3=.90,cle=.76,cl=.56),'c2':dict(k1=.87,k2=.82,k3=.76,cl=.44)}
gunh={'c3':dict(k1=.89,k2=.84,k3=.77,cle=.63,cl=.45),'c2':dict(k1=.74,k2=.68,k3=.63,cl=.35)}
lt={'c3':dict(k1=.45,k2=.38,k3=.30,cle=.15,cl=.07),'c2':dict(k1=.32,k2=.26,k3=.20,cl=.07)}
md={'c3':dict(k1=.20,k2=.16,k3=.12,cle=.05,cl=.02),'c2':dict(k1=.14,k2=.11,k3=.08,cl=.02)}
crew={'c3':dict(k1=.25,k2=.22,k3=.18,cle=.10,cl=.05,ring=.03),'c2':dict(k1=.17,k2=.15,k3=.12,cl=.05,ring=.02)}
def oldw(T,c,E):  # strain chance per burst (two strains = knocked out)
    if c=='c0': return (.3*T['c2']['cl'] if T is soft and E[0]>.9 else 0)
    if c=='c1':
        l=sum(e>1.5 for e in E)
        if l>=2: return T['c2']['k3'] if E[0]>5 else .75*T['c2']['cl']
        return .45*T['c2']['cl'] if l==1 else 0
    k,b=oldband(c,E); return T[k].get(b,0) if b else 0
def mean(D,ps,sure2=False):
    """average bursts: D = destroyed at once; ps = independent wear counters, each full at 2"""
    if sure2: return 2-D
    @functools.lru_cache(None)
    def f(st):
        import itertools
        stay=0; acc=1.0
        for hits in itertools.product((0,1),repeat=len(ps)):
            p=1-D
            for h,q in zip(hits,ps): p*= q if h else 1-q
            n=tuple(s+h for s,h in zip(st,hits))
            if max(n)>=2: continue
            if n==st: stay+=p
            elif p: acc+=p*f(n)
        return acc/(1-stay) if stay<1-1e-12 else float('inf')
    return f((0,)*len(ps))
# ---------------- new bands and values
def newband(c,E):
    m=E[0]; l=sum(e>1.5 for e in E)
    if c=='c0': return 'near' if m>.9 else None
    if c=='c1': return 'k3' if l>=2 and m>5 else 'l2' if l>=2 else 'l1' if l==1 else 'hi' if m>1.4 else 'lo' if m>1 else None
    if c in('c2','c3'):
        b=oldband(c,E)[1]; return ('hi' if m>1.4 else 'lo') if b=='ring' else b
    if c=='c6' and m>50: return 'S'
    if c=='c5' and 22<m<=25: return 'A2'
    return 'A' if m>25 else 'B' if m>14 else 'C' if m>5 else 'D' if m>1.5 else 'ring' if m>1 else None
N={
'truck':{ # (destroyed at once, strain)
 'c0':dict(near=(.05,.20)),
 'c1':dict(k3=(.40,.70),l2=(.22,.45),l1=(.12,.30),hi=(.05,.20),lo=(.01,.08)),
 'c2':dict(k1=(.65,.85),k2=(.55,.82),k3=(.45,.78),cl=(.25,.55),hi=(.05,.22),lo=(.02,.10)),
 'c3':dict(k1=(.80,.95),k2=(.75,.92),k3=(.60,.88),cle=(.40,.80),cl=(.15,.65),hi=(.06,.25),lo=(.03,.15)),
 'c4':dict(A=(.90,1),B=(.65,.95),C=(.30,.85),D=(.18,.70),ring=(.07,.30)),
 'c5':dict(A=(.95,1),A2=(.70,1),B=(.45,.95),C=(.32,.85),D=(.20,.70),ring=(.08,.35)),
 'c6':dict(S=(1,1),A=(.70,1),B=(.40,.95),C=(.30,.85),D=(.20,.70),ring=(.10,.40))},
'cannon':{
 'c0':dict(near=(0,None)),
 'c1':dict(k3=(.25,'2'),l2=(.14,'2'),l1=(.08,'2'),hi=(.01,'3'),lo=(0,'6')),
 'c2':dict(k1=(.45,'2'),k2=(.38,'2'),k3=(.30,'2'),cl=(.16,'2'),hi=(.02,'3'),lo=(.01,'6')),
 'c3':dict(k1=(.65,'2'),k2=(.55,'2'),k3=(.42,'2'),cle=(.25,'2'),cl=(.08,.65),hi=(.03,'3'),lo=(.01,'6')),
 'c4':dict(A=(.75,'2'),B=(.45,'2'),C=(.20,'2'),D=(.10,.70),ring=(.03,'3')),
 'c5':dict(A=(.85,'2'),A2=(.50,'2'),B=(.30,'2'),C=(.22,'2'),D=(.12,.70),ring=(.04,'3')),
 'c6':dict(S=(.95,'2'),A=(.55,'2'),B=(.28,'2'),C=(.20,'2'),D=(.12,.70),ring=(.05,'3'))},
'portable':{
 'c0':dict(near=(.15,.50)),
 'c1':dict(k3=(.70,'2'),l2=(.50,'2'),l1=(.35,'2'),hi=(.15,'2'),lo=(.05,'2')),
 'c2':dict(k1=(.90,'2'),k2=(.85,'2'),k3=(.75,'2'),cl=(.55,'2'),hi=(.18,'2'),lo=(.08,'2')),
 'c3':dict(k1=(1,'2'),k2=(.95,'2'),k3=(.85,'2'),cle=(.70,'2'),cl=(.35,'2'),hi=(.20,'2'),lo=(.10,'2')),
 'c4':dict(A=(1,'2'),B=(.90,'2'),C=(.55,'2'),D=(.38,'2'),ring=(.22,'2')),
 'c5':dict(A=(1,'2'),A2=(.92,'2'),B=(.75,'2'),C=(.57,'2'),D=(.40,'2'),ring=(.25,'2')),
 'c6':dict(S=(1,'2'),A=(.95,'2'),B=(.70,'2'),C=(.55,'2'),D=(.40,'2'),ring=(.30,'2'))},
'light':{
 'c0':dict(near=(0,.04)),
 'c1':dict(k3=(0,.30),l2=(0,.14),l1=(0,.09),hi=(0,.04),lo=(0,.02)),
 'c2':dict(k1=(0,.50),k2=(0,.42),k3=(0,.36),cl=(0,.18),hi=(0,.05),lo=(0,.02)),
 'c3':dict(k1=(0,.65),k2=(0,.60),k3=(0,.50),cle=(0,.35),cl=(0,.20),hi=(0,.07),lo=(0,.03)),
 'c4':dict(A=(0,.90),B=(0,.75),C=(0,.45),D=(0,.25),ring=(0,.10)),
 'c5':dict(A=(0,.95),A2=(0,.80),B=(0,.60),C=(0,.45),D=(0,.25),ring=(0,.12)),
 'c6':dict(S=(0,1),A=(0,.90),B=(0,.50),C=(0,.45),D=(0,.25),ring=(0,.15))}}
# 2026-12-26 12:48, D: "For guns out in the open you can probably interpret it as similar to trucks since armor is thin":
# a cannon takes the truck's chance to be destroyed at once; the wear stays the faster of cannon and truck.
for _c,_b in N['cannon'].items():
    for _k,(_d,_w) in list(_b.items()): _b[_k]=(max(_d,N['truck'][_c][_k][0]), _w if _w else N['truck'][_c][_k][1])
# OPTION, not approved: half-tracks, armored cars and light open tops, 105 to 203 mm (155 mm at 5 m: 15 % per crew man, 5 bursts)
OW={'c1':dict(k3=.45,l2=.30,l1=.20,hi=.07,lo=.03),'c2':dict(k1=.70,k2=.62,k3=.55,cl=.40,hi=.07,lo=.03),'c3':dict(k1=.80,k2=.75,k3=.65,cle=.45,cl=.35,hi=.09,lo=.04),
 'c4':dict(D=.35),'c5':dict(D=.35),'c6':dict(D=.35)}   # D raised so that a smaller shell never does more than a larger one
OC={'c1':dict(k3=.20,l2=.12,l1=.08,hi=.03,lo=.01),'c2':dict(k1=.30,k2=.27,k3=.23,cl=.15,hi=.04,lo=.03),'c3':dict(k1=.45,k2=.40,k3=.33,cle=.20,cl=.15,hi=.05,lo=.03)}
C={'c4':dict(A=.55,B=.40,C=.25,D=.15,ring=.08),'c5':dict(A=.70,A2=.45,B=.35,C=.25,D=.15,ring=.10),'c6':dict(S=.90,A=.55,B=.35,C=.25,D=.15,ring=.12)}
def old_n(u,c,E):
    inf=float('inf')
    if u=='truck': w=oldw(soft,c,E); return mean(0,(w,)) if w else inf
    if u=='light': w=oldw(lt,c,E); return mean(0,(w,)) if w else inf
    if u=='medium': w=oldw(md,c,E); return mean(0,(w,)) if w else inf
    # cannon, portable
    if c=='c0': return inf
    if c=='c1':
        m=E[0]
        if u=='portable': return 2 if m>.7145 else inf
        return 2 if m>3 else 6 if m>1.394 else 12 if m>1.061 else inf  # class g2: Pak 40, leFH 18
    k,b=oldband(c,E)
    if not b or b=='ring': return inf
    return mean(0,(gung[k][b],gunh[k][b]))
def new_n(u,c,E):
    b=newband(c,E); inf=float('inf')
    if not b: return 2 if u=='portable' and c=='c1' and E[0]>.7145 else inf
    if u=='light' and c=='c0' and E[0]<=1: return inf
    D,w=N[u][c][b]
    if u=='cannon' and c=='c0': return min(mean(D,(w,)),sum((1-D)**i for i in range(12)) if E[0]>1.061 else inf)
    if w=='2': return 2-D
    if w in('3','6'): return sum((1-D)**i for i in range(int(w)))
    return mean(D,(w,w) if u=='cannon' else (w,))
def new_d(u,c,E):
    b=newband(c,E)
    if u=='cannon' and c=='c0' or not b: return 0
    return N[u][c][b][0]
if __name__=='__main__':
    fmt=lambda x:'never' if x==float('inf') else f'{x:.0f}' if x>=9.95 else f'{x:.1f}'
    for u in('cannon','portable','truck','light'):
        print(f'\n{u}: destroyed by the first near burst, new % (today 0 everywhere)')
        for r,(c,L) in R.items(): print(f'{r:18}',*[f'{100*new_d(u,c,en(L,d)):5.0f}' for d in DIST])
    for u in('cannon','portable','truck','light','medium'):
        print(f'\n{u}: average near bursts, today > new')
        for r,(c,L) in R.items(): print(f'{r:18}',*[f"{fmt(old_n(u,c,en(L,d))):>5}>{fmt(new_n(u,c,en(L,d))) if u!='medium' else '=':5}" for d in DIST])
    print('\nopen crew, each man, today > new')
    for r in list(R)[3:]:
        c,L=R[r]
        o=[]
        for d in DIST:
            E=en(L,d); k,b=oldband(c,E); a=crew['c3'].get(b,0); b2=newband(c,E); o.append(f"{100*a:3.0f}>{100*(C[c].get(b2,0) if c in C else a):3.0f}")
        print(f'{r:18}',*o)
    # order check: a larger round is never weaker at the same distance
    names=list(R)
    for u in('cannon','portable','truck','light'):
        for d in [x/4 for x in range(2,81)]:
            v=[new_d(u,R[r][0],en(R[r][1],d)) for r in names]; n=[new_n(u,R[r][0],en(R[r][1],d)) for r in names]
            for i in range(len(names)-1):
                if v[i]>v[i+1]+1e-9: print('ORDER D',u,d,names[i],v[i],names[i+1],v[i+1])
                if n[i]<n[i+1]-1e-9 : print('ORDER N',u,d,names[i],round(n[i],1),names[i+1],round(n[i+1],1))
            for r in names:
                E=en(R[r][1],d)
                if new_n(u,R[r][0],E)>old_n(u,R[r][0],E)+1e-9: print('WEAKER THAN TODAY',u,d,r,old_n(u,R[r][0],E),new_n(u,R[r][0],E))
    import math
    for r in('75 mm','155 mm'):
        c,L=R[r]; A=sum(new_d('truck',c,en(L,d/100))*2*math.pi*d/100*.01 for d in range(1,3000)); print(r,'truck destroyed area m2',round(A,1))
