# The one source of the new chances: read by breakdown.py (charts) and by make_script.py (robz_nearwear.inc).
# A class = (weapon tag, thresholds of the strongest layer, rows). First row that holds wins.
# Row: when, name, truck/gun destroyed, truck wear chance (3 of 6 points), truck breakdown, gun (chance, points), portable destroyed, light wear chance (3 of 6), crew each man, light vehicle destroyed
# when: 'l2' two layers over 1.5, or an energy; 'l2>x' both. S rows = blast zone, everything thin destroyed.
W=6
S='S'
# far = chance of 1 wear point (truck, gun, portable) for energy over .5, .1, .02; fd = chance to be destroyed there: truck and gun; pfd: portable
CL={
'c0':dict(tag='gc_he075',label='75 to 100 mm',far=((.50,.30,.15),(.80,.45,.25),(.90,.50,.30)),fd=(.08,.04,.02),pfd=(.16,.08,.04),edge=.15,rows=[
 (1.1, 'in', 0.35, 0.8, 0.45, (0.9, 3), 0.6, 0.04, None, 0),(0.9, 'near', 0.2, 0.6, 0.35, (0.7, 3), 0.35, 0.04, None, 0)]),
'c1':dict(tag='gc_he105',label='105 to 128 mm',far=((.60,.35,.18),(1,.55,.28),(1,.60,.32)),fd=(.12,.06,.03),pfd=(.20,.10,.05),edge=.15,rows=[
 ('l2>5', 'k3', 0.9, 1, 0.8, (1, 3), 0.95, 0.45, 0.45, 0.15),('l2', 'l2', 0.8, 0.95, 0.75, (1, 3), 0.9, 0.3, 0.45, 0.15),(1.5, 'l1', 0.6, 0.9, 0.65, (1, 3), 0.8, 0.2, 0.25, 0.08),(1.4, 'hi', 0.45, 0.8, 0.45, (0.9, 3), 0.65, 0.07, 0.04, 0.04),(1, 'lo', 0.18, 0.5, 0.25, (0.6, 3), 0.3, 0.03, 0.02, 0)]),
'c2':dict(tag='gc_he150',label='149 to 170 mm',far=((.80,.50,.25),(1,.75,.40),(1,.80,.45)),fd=(.12,.08,.04),pfd=(.22,.15,.08),edge=.18,rows=[
 ('l2>9', 'k1', 0.97, 1, 0.9, (1, 3), 0.99, 0.7, 0.8, 0.3),('l2>5', 'k2', 0.95, 1, 0.9, (1, 3), 0.98, 0.62, 0.7, 0.3),('l2', 'k3', 0.8, 1, 0.85, (1, 3), 0.92, 0.55, 0.45, 0.3),(1.5, 'cl', 0.8, 0.95, 0.75, (1, 3), 0.92, 0.4, 0.3, 0.2),(1.4, 'hi', 0.45, 0.85, 0.5, (0.95, 3), 0.66, 0.07, 0.04, 0.08),(1, 'lo', 0.2, 0.6, 0.3, (0.7, 3), 0.35, 0.03, 0.03, 0)]),
'c3':dict(tag='gc_he203',label='183 to 210 mm',far=((.90,.60,.30),(1,.90,.50),(1,.95,.55)),fd=(.14,.10,.06),pfd=(.25,.18,.11),edge=.20,rows=[
 ('l2',S),(10, 'cle', 0.9, 1, 0.85, (1, 3), 0.97, 0.45, 0.4, 0.35),(1.5, 'cl', 0.6, 0.95, 0.65, (1, 3), 0.8, 0.35, 0.08, 0.2),(1.4, 'hi', 0.45, 0.88, 0.5, (0.95, 3), 0.66, 0.09, 0.05, 0.08),(1, 'lo', 0.2, 0.7, 0.35, (0.8, 3), 0.35, 0.04, 0.03, 0)]),
'c3w':dict(tag='gc_hw200',label='20 cm Type 4, 210 mm Italian, 290 mm Petard',far=((.90,None,None),(1,None,None),(1,None,None)),fd=(.10,0,0),pfd=(.18,0,0),edge=.20,rows=[
 (24,S),(10, 'cle', 0.9, 1, 0.85, (1, 3), 0.97, 0.45, 0.4, 0.35),(1.5, 'cl', 0.6, 0.95, 0.65, (1, 3), 0.8, 0.35, 0.08, 0.2),(1.4, 'hi', 0.45, 0.88, 0.5, (0.95, 3), 0.66, 0.09, 0.05, 0.08),(1, 'lo', 0.3, 0.8, 0.4, (0.9, 3), 0.5, 0.04, 0.03, 0.03)]),
'c4':dict(tag='gc_he280',label='280 mm Br-5',far=((1,.70,.35),(1,1,.55),(1,1,.60)),fd=(.10,.06,.03),pfd=(.22,.14,.07),edge=.20,tank='l2',rows=[
 ('l2',S),(18, 'b2', 0.9, 1, 0.85, (1, 3), 0.97, 0.6, 0.42, 0.4),(9, 'b3', 0.7, 0.97, 0.7, (1, 3), 0.88, 0.45, 0.1, 0.35),(1.5, 'b4', 0.5, 0.92, 0.6, (1, 3), 0.75, 0.35, 0.06, 0.15),(1, 'ring', 0.28, 0.8, 0.4, (0.9, 3), 0.45, 0.1, 0.05, 0.05)]),
'c5':dict(tag='gc_rk280',label='28 cm rockets, 300 mm Type 3',far=((.90,None,None),(1,None,None),(1,None,None)),fd=(.08,0,0),pfd=(.18,0,0),edge=.18,tank=39.5,rows=[
 (36,S),(22, 'b2', 0.95, 1, 0.9, (1, 3), 0.98, 0.75, 0.62, 0.45),(14.9, 'b3', 0.9, 1, 0.85, (1, 3), 0.96, 0.5, 0.42, 0.4),(7, 'b4', 0.6, 0.97, 0.65, (1, 3), 0.8, 0.46, 0.4, 0.35),(1.5, 'b5', 0.42, 0.92, 0.5, (1, 3), 0.65, 0.35, 0.06, 0.2),(1, 'ring', 0.3, 0.8, 0.4, (0.9, 3), 0.5, 0.1, 0.05, 0.08)]),
'c6':dict(tag='gc_rk300',label='BM-31',far=((.90,.50,None),(1,.70,None),(1,.80,None)),fd=(.08,.06,0),pfd=(.18,.12,0),edge=.18,tank=33,rows=[
 (30,S),(22, 'b2', 0.95, 1, 0.9, (1, 3), 0.98, 0.75, 0.62, 0.45),(14.9, 'b3', 0.9, 1, 0.85, (1, 3), 0.96, 0.5, 0.42, 0.4),(7, 'b4', 0.7, 0.97, 0.7, (1, 3), 0.85, 0.46, 0.4, 0.35),(1.5, 'b5', 0.55, 0.93, 0.6, (1, 3), 0.75, 0.35, 0.06, 0.25),(1, 'ring', 0.3, 0.8, 0.4, (0.9, 3), 0.5, 0.1, 0.05, 0.08)]),
'c7':dict(tag='gc_rk380',label='Sturmtiger, 500 lb and 250 kg bombs',far=((1,None,None),(1,None,None),(1,None,None)),fd=(.10,0,0),pfd=(.22,0,0),edge=.20,tank=53.3,rows=[
 (48,S),(38, 'b2', 0.95, 1, 0.92, (1, 3), 0.98, 0.85, 0.7, 0.55),(24.9, 'b3', 0.95, 1, 0.9, (1, 3), 0.98, 0.8, 0.65, 0.5),(20, 'b4', 0.9, 1, 0.85, (1, 3), 0.97, 0.62, 0.42, 0.42),(9, 'b5', 0.62, 0.97, 0.65, (1, 3), 0.8, 0.5, 0.12, 0.35),(1.5, 'b6', 0.42, 0.92, 0.5, (1, 3), 0.65, 0.38, 0.06, 0.2),(1, 'ring', 0.3, 0.8, 0.4, (0.9, 3), 0.5, 0.12, 0.05, 0.15)]),
'c8':dict(tag='gc_he600',label='600 mm Karl',far=((1,.90,.45),(1,1,.75),(1,1,.80)),fd=(.15,.10,.05),pfd=(.30,.20,.10),edge=.20,tank=65.2,rows=[
 (60,S),(41, 'b2', 0.95, 1, 0.92, (1, 3), 0.99, 0.9, 0.8, 0.7),(28, 'b3', 0.92, 1, 0.9, (1, 3), 0.98, 0.8, 0.55, 0.55),(14, 'b4', 0.72, 1, 0.75, (1, 3), 0.9, 0.5, 0.25, 0.4),(1.5, 'b5', 0.5, 0.95, 0.6, (1, 3), 0.72, 0.4, 0.1, 0.25),(1, 'ring', 0.35, 0.85, 0.45, (0.95, 3), 0.6, 0.15, 0.05, 0.18)]),
}
ORDER=['c8','c7','c6','c5','c4','c3w','c3','c2','c1','c0']
HEAVY150=.4                         # direct hit of 149 to 170 mm on a plate of a heavy tank: out at once
TRACK203=dict(medium=.75,heavy=.35,super=.25)   # 183 to 210 mm on a track or wheel: out at once, else 6 steps and the track gone
MEDIUM_CREW=.6                       # open top on a medium hull, 280 mm and up
FAR=(.5,.1,.02)
def layers2(E): return sum(e>1.5 for e in E)
def hold(w,E):
    m=max(E); l2=layers2(E)>=2
    if isinstance(w,str): return l2 and (m>float(w[3:]) if '>' in w else True)
    return m>w
def row(c,E):
    """(kind, row): 'S', 'near' with its row, 'far' with 0..2, or None"""
    if not E or max(E)<=FAR[2]: return None,None
    if c=='c0' and max(E)>3: c='c1'
    for r in CL[c]['rows']:
        if hold(r[0],E): return ('S' if r[1]==S else 'near'),(c,r)
    for i,t in enumerate(FAR):
        if max(E)>t: return 'far',(c,i)
    return None,None
def tank(c,E,kind=None):
    """1 when the blast zone destroys a tank, light to heavy alike: the first layer at its full strength"""
    t=CL[c].get('tank')
    return 1 if t and E and hold(t,E) else 0
