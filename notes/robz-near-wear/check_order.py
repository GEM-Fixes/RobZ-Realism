# New values: a stronger round is never weaker than a smaller one, no chance rises with distance, nothing is weaker than today
import breakdown as b, itertools
S={s[0]:s for s in b.S}; D=[.25+.25*i for i in range(290)]
chains=[('75','88','105','122','155','203','280','600'),('bm31','r28','st'),('m82','m120'),('75','m120','155'),('bm13','bm31'),('nw41','bm31'),('203','bm31'),('280','st','600'),('203','b500')]
num=lambda v:1e9 if v=='X' else v
C={}
def cell(u,s,d,n):
    k=(u,s,d,n)
    if k not in C: C[k]=b.cell(u,S[s],d,n)
    return C[k]
out={}
def note(*k,d): out.setdefault(k,[]).append(d)
for u,_ in b.T:
    if u.startswith('soldier'): continue
    for e in('destroyed','bursts','crew'):
        sg=-1 if e=='bursts' else 1
        val=lambda s,d,n:(lambda c:None if e not in c or c[e] is None else 1e9 if c['destroyed']==100 else sg*(c[e]))(cell(u,s,d,n))
        for ch in chains:
            for x,y in zip(ch,ch[1:]):
                for d in D:
                    p,q=val(x,d,1),val(y,d,1)
                    if p is not None and q is not None and q<p-.051*max(1,abs(p) if e=='bursts' else 1): note('stronger is weaker',u,e,x+' > '+y,d=d)
        for s in b.RULE:
            last=None
            for d in D:
                q=val(s,d,1); o=val(s,d,0)
                if q is None: continue
                if last is not None and q>last+.051*max(1,abs(last) if e=='bursts' else 1): note('rises with distance',u,e,s,d=d)
                last=q
                if o is not None and q<o-.051*max(1,abs(o) if e=='bursts' else 1): note('weaker than today',u,e,s,d=d)
for k,v in sorted(out.items()): print(*k,'at',min(v),'to',max(v),'m',len(v))
print(len(out),'exceptions')
