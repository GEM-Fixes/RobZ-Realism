# Writes robz_nearwear.inc from rules.py and makes the small edits in the RobZ files. Usage: make_script.py <RobZ clone>
import sys, re, pathlib
from rules import *
REPO=pathlib.Path(sys.argv[1]); R=REPO/'robz realism mod 1.31.0'/'resource'; IE=R/'set/interaction_entity'; ST=R/'set/stuff'
OWN='2026-12-26 owner: "Shrapnel zones are fare to weak, especially with wear to cannons and trucks"; "The new ones are to be just blast energy then moves over to shrapnel system overall"'
K={c:'nw_k%d'%i for i,c in enumerate(['c0','c1','c2','c3','c3w','c4','c5','c6','c7','c8'])}
f=lambda x:('%.2f'%x)
def ladder(c):
    if c=='c0': return ladder('c1')
    t=set()
    for r in CL[c]['rows']:
        w=r[0]
        if isinstance(w,str):
            if '>' in w: t.add(float(w[3:]))
        else: t.add(float(w))
    w=CL[c].get('tank')
    if w and not isinstance(w,str): t.add(float(w))
    if c=='c1': t|={.9,1.1}
    for i,x in enumerate(FAR):
        if CL[c]['far'][0][i] is not None: t.add(x)
    return sorted(t,reverse=True)
def lad_text(c,ind):
    o=[]
    for i,t in enumerate(ladder(c)): o.append(('else ' if i else '{if ')+'min_energy %g {tags add "nw_b%d"}'%(t,i+1))
    return ('\n'+ind+'\t').join(o)+'\n'+ind+'}'
def chain(c,make,ind):
    """nested if over the bands of class c; make(kind,row) gives the action text or '' """
    T=ladder(c); n=len(T)
    top=[r for r in CL[c]['rows'] if isinstance(r[0],str)]; plain=[r for r in CL[c]['rows'] if not isinstance(r[0],str)]
    def pick(E):   # E just over threshold E
        for r in plain:
            if E>=r[0]: return make('S' if r[1]==S else 'near',r)
        for i,t in enumerate(FAR):
            if E>=t: return make('far',i)
        return ''
    lines=[]; first=True
    def add(cond,act):
        nonlocal first
        lines.append(('{if ' if first else 'else ')+cond+(' '+act if act else '')); first=False
    if top:
        inner=[];g=True;seen=set()
        for r in top:
            a=make('S' if r[1]==S else 'near',r)
            if '>' in r[0]:
                i=T.index(float(r[0][3:]))
                for j in range(i+1):
                    if j in seen: continue
                    seen.add(j); inner.append(('{if ' if g else 'else ')+'tagged "nw_b%d" '%(j+1)+a); g=False
            else: inner.append(('else ' if not g else '')+a)
        t=(' '.join(inner)+('}' if not g else ''))
        add('tagged "nw_l2"',t)
    acts=[pick(t) for t in T]
    while acts and not acts[-1]: acts.pop()
    for i,a in enumerate(acts): add('tagged "nw_b%d"'%(i+1),a)
    return ('\n'+ind+'\t').join(lines)+'\n'+ind+'}' if lines else ''
def cls(make,ind,only=None):
    o=[];first=True
    for c in ORDER:
        if only and c not in only: continue
        t=chain(c,lambda k,r:make(c,k,r),ind+'\t')
        if not t: continue
        o.append(ind+('{if ' if first else '\telse ')+'tagged "%s"\t; %s\n%s\t%s'%(K[c],CL[c]['label'],ind,t)); first=False
    return '\n'.join(o)+'\n'+ind+'}'
def truck(c,k,r):
    if k=='S': return '{tags add "nw_bz"}'
    if k=='near': return '("robz_nw_row_truck" d(%s) w(%s) b(%s))'%(f(r[2]),f(r[3]),f(r[4]))
    p=CL[c]['far'][0][r]; b=CL[c]['edge'] if r==0 else 0; d=CL[c]['fd'][r]
    if p is None: return ''
    return '("robz_nw_row_edge" d(%s) w(%s) b(%s))'%(f(d),f(p),f(b)) if b else '("robz_nw_row_far" d(%s) w(%s))'%(f(d),f(p))
def gun(i):
    def g(c,k,r):
        if k=='S': return '{tags add "nw_bz"}'
        if k=='far':
            p=CL[c]['far'][i][r]
            return '' if p is None else '("robz_nw_row_far" d(%s) w(%s))'%(f(CL[c]['fd' if i==1 else 'pfd'][r]),f(p))
        if i==2: d=r[6];w,n=1,3
        else: d=r[2]; w,n=r[5]
        return '("robz_nw_row_gun" d(%s) w(%s) n(%d))'%(f(d),f(w),n)
    return g
def light(c,k,r):
    if k=='S': return '{tags add "nw_bz"}'
    if k=='far': return ''
    if r[8] is None: return '("robz_nw_row_strain" d(%s) w(%s))'%(f(r[9]),f(r[7]))
    return '("robz_nw_row_light" d(%s) w(%s) k(%s))'%(f(r[9]),f(r[7]),f(r[8]))
def medcrew(c,k,r):
    if k=='far' : return ''
    if k=='S': return '("robz_nw_crew" k(%s))'%f(.9*MEDIUM_CREW)
    return '("robz_nw_crew" k(%s))'%f(r[8]*MEDIUM_CREW)
def tankz():
    def t(c):
        z=CL[c]['tank']; act='{tags add "nw_bz"}'
        if isinstance(z,str): return '{if tagged "nw_l2" %s}'%act
        i=ladder(c).index(float(z)); out=[]
        for j in range(i+1): out.append(('{if ' if j==0 else 'else ')+'tagged "nw_b%d" %s'%(j+1,act))
        return ' '.join(out)+'}'
    o=[];first=True
    for c in ORDER:
        if 'tank' in CL[c]:
            o.append('\t'+('{if ' if first else '\telse ')+'tagged "%s" %s'%(K[c],t(c))); first=False
    return '\n'.join(o)+'\n\t}'
HEADT=f'''; ============================================================================================================
; robz_nearwear.inc - near bursts of shells, rockets and bombs from 75 mm up: blast zone, shrapnel chances and wear
; ============================================================================================================
; {OWN}. New file, was: none.
; Generated by notes/robz-near-wear/make_script.py from rules.py: change the numbers there. Included at the end of robz_load.inc, so that
;   no older script line changes its number in saves. Every number [I]; nothing here has run in the game [T].
;
; TWO ZONES
;   blast zone     close to a round of 183 mm and more: every truck, gun, portable weapon and light vehicle is destroyed by the first
;                  burst. Reach by the rule 0.95 m x kg^(1/3) of explosive (notes/robz-blast-realism-check.md, section 6). From 280 mm
;                  up it destroys every tank too, where the first layer has its full energy.
;   shrapnel zone  from there outward: a chance to be destroyed, else a chance of wear, both falling with the distance. Sized by the
;                  steel and explosive of the round. Both reach the edge of the blast, thin-cased rockets and bombs less.
;   The script knows the distance only by the energy that arrives. Where a layer is flat, the chance is flat too.
;
; WHO        trucks and cars (block car), towed guns (cannon), portable weapons (nw_p), half-tracks, armored cars and light open tops
;            (block tank). Closed light tanks, medium and heavy tanks: the blast zone only, all else in robz_nearmiss_cap.inc as before.
; WEAR       a pool of 6 points, tags nw_1 to nw_5, never repaired. Full = knocked out. A first burst gives 3 points at most.
; ONE BURST  one roll, 0.05 s after its first layer. Two bursts of one class within 0.05 s share a roll; another class ends the first at once. The parts (engine, wheels, gun, tracks) stay with
;            robz_nearmiss_cap.inc, one roll per window. Its hull strain and crew rolls are off for the units above (nw_win, nw_cr).
; NOT HERE   direct hits, grenades, mines, charges, the Goliath, rounds under 75 mm, untagged script blasts: as before.
;
; TAGS       nw_k0 to nw_k9 class, nw_b1 to nw_b10 energy step, nw_l1 nw_l2 layers over 1.5, nw_in nw_on nw_ko nw_bz scratch of one burst;
;            nw_g 0.05 s: the plain blast rows of car.inc and tank.inc wait; nw_win nw_cr until the near-miss window ends;
;            nw_p portable weapon; nw_gn B-4 and Br-5.
; WEAPON TAGS  gc_he075 75 to 100 mm; gc_he280 gc_rk280 gc_rk300 gc_rk380 gc_he600 gc_hw200 stand beside gc_he203. Bombs: shell_super.
; ============================================================================================================
'''
def other(*k):   # a layer of another class while a burst is collected: that burst ends first
    if k==(K['c1'],): k=(K['c1'],K['c0'])
    return '{if tagged "nw_on" {if '+' else '.join('tagged "%s"'%x for x in k)+' else {call "robz_nw_now"}}}\n\t'
def build():
    o=[HEADT]
    o.append('; one layer: the class of the round and the energy step\n(define "robz_nw_class"')
    first=True
    for c in ORDER:
        o.append('\t'+('{if ' if first else '\telse ')+'stuff "%s"\t; %s\n\t%s{tags add "%s nw_in"}\n\t%s'%(CL[c]['tag'],CL[c]['label'],other(K[c]),K[c],lad_text(c,'\t'))) if c!='c0' else o.append(
          '\t\telse stuff "gc_he075"\t; 75 to 100 mm; over 3 energy (88 mm within about 1.7 m) as the 105 mm class\n\t'+other('nw_k0','nw_k1')+'{tags add "nw_in"}\n\t{if min_energy 3 {tags add "nw_k1"} else {tags add "nw_k0"}}\n\t'+lad_text(c,'\t'))
        first=False
    o.append('\t\telse stuff "shell_super"\t; bombs of 250 kg: no weapon, the bomb itself is the source\n\t%s{tags add "%s nw_in"}\n\t%s\n\t}\n)'%(other(K['c7']),K['c7'],lad_text('c7','\t')))
    o.append('''; robz_nw_mark: before the older blast rows. Not for a direct hit.
(define "robz_nw_mark"
	{if tagged "destroyed"
		else tagged "rz_dh"
		else tagged "sg_bh"
		else tagged "sg_dh"
		else tagged "bh_hit"
		else tagged "nm_dh"
		else tagged "cf_dh"
		else min_energy 0.02
		("robz_nw_class")
		{if tagged "nw_in"
			{if min_energy 1.5 {if tagged "nw_l1" {tags add "nw_l2"} else {tags add "nw_l1"}}}
		}
	}
)
(define "robz_nw_clear"
	{tags remove "nw_on nw_in nw_ko nw_bz nw_l1 nw_l2 nw_k0 nw_k1 nw_k2 nw_k3 nw_k4 nw_k5 nw_k6 nw_k7 nw_k8 nw_k9 nw_b1 nw_b2 nw_b3 nw_b4 nw_b5 nw_b6 nw_b7 nw_b8 nw_b9 nw_b10"}
)
(define "robz_nw_gate"	; this burst is handled here: the plain blast rows wait
	{tags add "nw_g"}
	{delay 0.05 {tags remove "nw_g"}}
)
; wear: n points into the pool of 6
(define "robz_nw_up1"
	{if tagged "nw_5" {tags add "nw_ko"} else tagged "nw_4" {tags remove "nw_4"} {tags add "nw_5"} else tagged "nw_3" {tags remove "nw_3"} {tags add "nw_4"}
		else tagged "nw_2" {tags remove "nw_2"} {tags add "nw_3"} else tagged "nw_1" {tags remove "nw_1"} {tags add "nw_2"} else {tags add "nw_1"}}
)
(define "robz_nw_up3"
	{if tagged "nw_5" {tags add "nw_ko"} else tagged "nw_4" {tags add "nw_ko"} else tagged "nw_3" {tags add "nw_ko"}
		else tagged "nw_2" {tags remove "nw_2"} {tags add "nw_5"} else tagged "nw_1" {tags remove "nw_1"} {tags add "nw_4"} else {tags add "nw_3"}}
	{if not tagged "nw_ko" {damage_report "body" "<c(FFFF00)>Near Miss: Hull Strained<c(FFFFFF)>"}}
)
; the car body breaks: the crew leaves until it is repaired. nm_mend would mend it at once (robz_nearmiss_cap.inc)
(define "robz_nw_body"
	{if work "body" 1 {tags remove "nm_mend"} {components "body" break}}
)
(define "robz_nw_crew"	; each named seat by itself, chance k; the crew roll of the near-miss window is then off
	{if rand %k {kill_crew "driver"}}
	{if rand %k {kill_crew "gunner"}}
	{if rand %k {kill_crew "commander"}}
	{if rand %k {kill_crew "charger"}}
	{if rand %k {kill_crew "gunner2"}}
	{if tagged "rz_nm" {tags add "nw_cr"}}
)
; rows: d destroyed at once, else w chance of wear; b car body, k each crew man
(define "robz_nw_row_truck"
	{if rand %d {tags add "nw_ko"} else {if rand %w ("robz_nw_up3")} {if rand %b ("robz_nw_body")}}
)
(define "robz_nw_row_edge" {if rand %d {tags add "nw_ko"} else {if rand %w ("robz_nw_up1")} {if rand %b ("robz_nw_body")}})
(define "robz_nw_row_far" {if rand %d {tags add "nw_ko"} else rand %w ("robz_nw_up1")})
(define "robz_nw_row_gun" {if rand %d {tags add "nw_ko"} else rand %w ("robz_nw_up%n")})
(define "robz_nw_row_strain" {if rand %d {tags add "nw_ko"} else rand %w ("robz_nw_up3")})
(define "robz_nw_row_light" {if rand %d {tags add "nw_ko"} else {if rand %w ("robz_nw_up3")} {if tagged "op_top" ("robz_nw_crew" k(%k))}})
''')
    for nm,mk,com in(('robz_nw_table_truck',truck,'trucks and cars'),('robz_nw_table_gun',gun(1),'towed guns: destroyed as a truck, wear faster'),('robz_nw_table_port',gun(2),'portable weapons: machine guns on stands, mortars, rocket stands'),('robz_nw_table_light',light,'half-tracks, armored cars, light open tops')):
        o.append('; %s\n(define "%s"\n%s\n)'%(com,nm,cls(mk,'\t')))
    o.append('; open tops on a medium hull: crew only, 280 mm and up\n(define "robz_nw_table_medium_crew"\n%s\n)'%cls(medcrew,'\t',['c8','c7','c6','c5','c4']))
    o.append('; blast zone of tanks\n(define "robz_nw_zone_tank"\n%s\n)'%tankz())
    o.append('''; ends: rz_nm goes first, else the guards of robz_nearmiss_cap.inc hold the first near miss
(define "robz_nw_end_car"
	{if tagged "nw_bz"
		{tags remove "rz_nm rz_nm_q"}
		("robz_nx_check")
		{if tagged "nx_ok" {call "explosion"}
			else able "exploded"
			else {tags add "energy_overload"} {call "destroy_energy_overload"}
		}
		else tagged "nw_ko"
		{tags remove "rz_nm"}
		{tags add "rz_nm_q"}
		{damage_report "body" "<c(FF1F00)>Near Miss: Knocked Out<c(FFFFFF)>"}
		{if able "exploded" else {tags add "energy_overload"} {call "destroy_energy_overload"}}
	}
)
(define "robz_nw_end_gun"
	{if tagged "nw_bz"
		{tags remove "rz_nm rz_nm_q"}
		{tags add "cf_out"}	; passes the small HE hold of cannon.inc
		{call "explosion"}
		{delay 1 {tags remove "cf_out"}}
		else tagged "nw_ko"
		{tags remove "rz_nm"}
		{tags add "rz_nm_q"}
		("robz_cf_out")
	}
)
(define "robz_nw_end_tank"
	{if tagged "nw_bz"
		{tags remove "rz_nm rz_nm_q"}
		{call "mp_destroy"}
		else tagged "nw_ko"
		{tags remove "rz_nm"}
		{tags add "rz_nm_q"}
		{damage_report "body" "<c(FF1F00)>Near Miss: Knocked Out<c(FFFFFF)>"}
		{call "robz_pool_ko"}
	}
)

; ---- blocks: above every older vehicle block ----
{"car"
	{on spawn ("robz_nw_clear") {tags remove "nw_g nw_win nw_cr"}}
	{on "robz_nw_now" overload
		{if tagged "destroyed"
			else tagged "nw_on"
			{if tagged "armored_car" ("robz_nw_table_light") else ("robz_nw_table_truck")}
			("robz_nw_end_car")
		}
		("robz_nw_clear")
	}
	{on blast_hit overload
		("robz_nw_mark")
		{if tagged "nw_in"
			{tags remove "nw_in"}
			("robz_nw_gate")
			{if not tagged "nw_on"
				{tags add "nw_on"}
				{delay 0.05 {call "robz_nw_now"}}
			}
			{inherited}
			{if tagged "nm_on" {tags add "nw_win"}}
			else
			{inherited}
		}
	}
}
{"cannon"
	{on spawn ("robz_nw_clear") {tags remove "nw_g nw_win nw_cr"}}
	{on "robz_nw_now" overload
		{if tagged "destroyed"
			else tagged "nw_on"
			{if tagged "nw_p" ("robz_nw_table_port") else ("robz_nw_table_gun")}
			("robz_nw_end_gun")
		}
		("robz_nw_clear")
	}
	{on blast_hit overload
		("robz_nw_mark")
		{if tagged "nw_in"
			{tags remove "nw_in"}
			{if not tagged "nw_on"
				{tags add "nw_on"}
				{delay 0.05 {call "robz_nw_now"}}
			}
			{inherited}
			{if tagged "nm_on" {tags add "nw_win"}}
			else
			{inherited}
		}
	}
}
; portable weapons
{"robz_gun_g0" {on spawn {tags add "nw_p"}}}
{"robz_gun_wear_g0" {on spawn {tags add "nw_p"}}}
{"truck_mortar" {on spawn {tags add "nw_p"}}}
{"nebelwerfer" {on spawn {tags add "nw_p"}}}
{"4_2_inch_mortar_m_2" {on spawn {tags add "nw_p"}}}
; B-4 and Br-5: towed howitzers on the tank rules, no shield against fragments: the table of the towed guns. Not the Karl (robz_karl.inc)
{"robz_gun_g4 tank" {on spawn {tags add "nw_gn"}}}
{"tank"
	{on spawn ("robz_nw_clear") {tags remove "nw_g nw_win nw_cr"}}
	{on "robz_nw_now" overload
		{if tagged "destroyed"
			else tagged "nw_on"
			{if tagged "nw_gn" ("robz_nw_table_gun")
				else tagged "nw_th" ("robz_nw_table_light")
				else
				("robz_nw_zone_tank")
				{if tagged "op_top" ("robz_nw_table_medium_crew")}
			}
			("robz_nw_end_tank")
		}
		("robz_nw_clear")
	}
	{on blast_hit overload
		("robz_nw_mark")
		{if tagged "nw_in"
			{tags remove "nw_in"}
			{tags remove "nw_th"}
			{if tagged "armored_car" {tags add "nw_th"} else "light_tank" {if tagged "op_top" {tags add "nw_th"}}}
			{if tagged "nw_th" ("robz_nw_gate")}
			{if not tagged "nw_on"
				{tags add "nw_on"}
				{delay 0.05 {call "robz_nw_now"}}
			}
			{inherited}
			{if tagged "nw_th" {if tagged "nm_on" {tags add "nw_win"}} else tagged "nw_gn" {if tagged "nm_on" {tags add "nw_win"}}}
			else
			{inherited}
		}
	}
}''')
    o.append(f'''; direct hits, chances for tank/safeties/safety_bighe.inc. Last block, so that no older script line changes its number in saves
; 2026-12-26 owner: "Do R3, R4, R9" = a shell of 149 to 170 mm knocks a heavy tank out at once with chance {HEAVY150}, on every plate, turret too, else the wear steps as before
;   (tag nw_fk, read by robz_bighe_heavy); a shell of 183 to 210 mm that meets a track or wheel first: {TRACK203['medium']} medium, {TRACK203['heavy']} heavy, {TRACK203['super']} super heavy knocked out,
;   else 6 wear steps, and the track is gone. Light tanks and armored cars, and every round from 280 mm up: always knocked out, as before.
(define "robz_nw_track203"
	{{if rand %k ("robz_bighe_ko" g(body)) else ("robz_wp_add" p(body) steps(6) cap(10))}}
	{{if tagged "sg_dh_trackleft" ("robz_bighe_track" p(trackleft) b(1.1) d(1.1))
		else tagged "sg_dh_trackright" ("robz_bighe_track" p(trackright) b(1.1) d(1.1))
		else hit_side left ("robz_bighe_track" p(trackleft) b(1.1) d(1.1))
		else hit_side right ("robz_bighe_track" p(trackright) b(1.1) d(1.1))
	}}
)
{{"tank"
	{{on bullet_hit overload
		{{tags remove "nw_fk nw_tk"}}
		{{if stuff "fg"
			{{if rand {HEAVY150} {{tags add "nw_fk"}}}}
			{{inherited}}
			{{if stuff "shell_super"
				else stuff "size_maximum"
				{{if tagged "destroyed"
					else tagged "armored_car"
					else "light_tank"
					else
					{{if tagged "sg_dh_trackleft" {{tags add "nw_tk"}} else tagged "sg_dh_trackright" {{tags add "nw_tk"}} else tagged "sg_dh_wheel" {{tags add "nw_tk"}}}}
					{{if tagged "nw_tk"
						{{if tagged "nw_gn" ("robz_nw_track203" k(1.1))	; B-4, Br-5: a gun, always out
							else "super_heavy_tank" ("robz_nw_track203" k({TRACK203['super']}))
							else "heavy_tank" ("robz_nw_track203" k({TRACK203['heavy']}))
							else ("robz_nw_track203" k({TRACK203['medium']}))
						}}
					}}
				}}
			}}
			{{tags remove "nw_fk nw_tk"}}
			else
			{{inherited}}
		}}
	}}
}}''')
    return '\n'.join(o)+'\n'
def sub(p,a,b,n=1):
    s=p.read_bytes().decode('latin-1')
    if b in s and a not in s.replace(b,''): return
    assert s.count(a)==n,(p.name,a,s.count(a)); p.write_bytes(s.replace(a,b).encode('latin-1'))
if __name__=='__main__':
    (IE/'robz_nearwear.inc').write_bytes(build().encode('latin-1'))
    D=' ; 2026-12-26: '
    sub(IE/'robz_nearmiss_cap.inc','	{if tagged "nm_hull"\n','	{if tagged "nw_win" else tagged "nm_hull"	; 2026-12-26: robz_nearwear.inc wears this unit instead. Was: tagged "nm_hull"\n',5)
    s=(IE/'robz_nearmiss.inc').read_bytes().decode('latin-1')
    for seat in('driver','gunner','commander','charger','gunner2'):
        s=s.replace('	{if rand %k {kill_crew "'+seat+'"}}\n','	{if tagged "nw_cr" else rand %k {kill_crew "'+seat+'"}}'+('	; 2026-12-26: nw_cr = robz_nearwear.inc rolled this crew. Was: rand %k alone' if seat=='driver' else '')+'\n')
    s=s.replace('nm_tw nm_s2 nm_sl nm_sr nm_th"}\n','nm_tw nm_s2 nm_sl nm_sr nm_th nw_win nw_cr"}	; 2026-12-26: nw_win nw_cr of robz_nearwear.inc\n')
    (IE/'robz_nearmiss.inc').write_bytes(s.encode('latin-1'))
    sub(IE/'car.inc','{if stuff "mine" ("robz_mine_car")\n			else min_energy 2\n','{if stuff "mine" ("robz_mine_car")\n			else tagged "nw_g" else min_energy 2	; 2026-12-26: a shell from 75 mm up: robz_nearwear.inc rolls. Was: over 0.5 the body always broke, but not nearer\n')
    sub(IE/'car.inc','		{if tagged "rz_nm"\n			else\n		("robz_nx_check")','		{if tagged "rz_nm"\n			else tagged "nw_g" else	; 2026-12-26: as in blast_hit\n		("robz_nx_check")')
    s=(IE/'tank.inc').read_bytes().decode('latin-1'); t=s
    s=s.replace('			{if min_energy 1 {impulse up 0.1 0.1 dir 0.4 0.2}}\n			else min_energy 8\n','			{if min_energy 1 {impulse up 0.1 0.1 dir 0.4 0.2}}\n			else tagged "nw_g" else min_energy 8	; 2026-12-26: a shell from 75 mm up: robz_nearwear.inc rolls. Was: min_energy 8\n')
    a=s.index('{"light tank"'); b=s.index('{"medium tank"'); q=s[a:b]
    q=q.replace('			else min_energy 30\n','			else tagged "nw_g" else min_energy 30	; 2026-12-26: a shell from 75 mm up on an open top: robz_nearwear.inc rolls. Was: min_energy 30\n',1)
    s=s[:a]+q+s[b:]; assert s.count('nw_g')==2,s.count('nw_g'); (IE/'tank.inc').write_bytes(s.encode('latin-1'))
    p=IE/'robz_load.inc'; s=p.read_bytes().decode('latin-1')
    if 'robz_nearwear' not in s:
        p.write_bytes((s+'\n; ---- near bursts from 75 mm up: blast zone, shrapnel chances and wear of trucks, guns and light vehicles ----\n; '+OWN+'. At the end so that no older line\n;   changes its number in saves. Was: none\n(include "robz_nearwear.inc")\n').encode('latin-1'))
    # weapon tags
    def tag(path,t,why):
        s=path.read_bytes().decode('latin-1')
        if '"%s"'%t in s: return 0
        nl='\r\n' if '\r\n' in s else '\n'; i=re.search(r'^\{(from "[^"]*"|weapon_bullet)[^\n]*\n',s,re.M); assert i,path
        j=i.end(); s=s[:j]+'\t{tag "%s"}\t; 2026-12-26 (owner: "%s"): %s for blast scripts (robz_nearwear.inc). Was: no such tag'%(t,'Is there no shrapnel classes above 203. If not we should definitely add them' if t!='gc_he075' else 'Shrapnel zones are fare to weak, especially with wear to cannons and trucks',why)+nl+s[j:]
        path.write_bytes(s.encode('latin-1')); return 1
    big={'gc_he280':('280 mm shell',['gun/280mm_gun','gun/280mm_gun_2']),'gc_rk280':('28 to 30 cm rocket, 40 energy',['reactive/nebel.weapon','reactive/nebel42.weapon','reactive/swg41.weapon','reactive/wurfrahmen40.weapon','reactive/t4_30cm.weapon']),
     'gc_rk300':('BM-31',['reactive/bm31.weapon']),'gc_rk380':('38 cm rocket',['reactive/380mm_rw61.weapon','reactive/380mm_rw61_2.weapon']),'gc_he600':('600 mm shell',['gun/600mm_gun']),
     'gc_hw200':('20 to 29 cm round with a wide first layer',['reactive/t4_20cm.weapon','reactive/t4_20cm_elite.weapon','gun/210mm_gun','gun/290mm_mortar'])}
    n=0
    for t,(w,fs) in big.items():
        for x in fs: n+=tag(ST/x,t,w)
    small=[x for x in sorted((ST/'gun').iterdir()) if x.is_file() and re.match(r'(np_|skoda_)?(75|76|77|85|88|90|93|95|100)mm',x.name)]+[ST/'reactive'/x for x in('3_inch_mortar.weapon','81mm_m1.weapon','8cm_sgrw34.weapon','8cm_sgrw34_vet.weapon','90mm_type97.weapon','bm37.weapon','bm37_vet.weapon','bm8.weapon','bm8_48.weapon','8cm_wurfgranate_48.weapon')]
    m=sum(tag(x,'gc_he075','HE gun class 75 to 100 mm') for x in small)
    print('large',n,'small',m)
    # direct hits of 183 mm and more: the last tables that let a heavy tank live. No action is added or removed (numbers in saves)
    B=IE/'tank/safeties/safety_bighe.inc'
    OWN2='2026-12-26 owner: "How is a heavy tank surviving a karl or other similar size shells with direct hits"'
    OWN3='2026-12-26 owner: "A direct hull 203 should also kill every time"'
    sub(B,'{tags add "bh_c3 bh_on"}\n','{tags add "bh_c3 bh_on bh_thin"}	; '+OWN2+': bh_thin = knocked out on every face, super heavy too. Was: front 0.8 (heavy), 0.5 (super heavy)\n')
    TRK='tagged "sg_dh_trackleft" else tagged "sg_dh_trackright" else tagged "sg_dh_wheel" else '
    OWN4='2026-12-26 owner: "Do R3, R4, R9"'
    t=B.read_bytes().decode('latin-1')
    if 'nw_fk' not in t:
        i=t.index('(define "robz_bighe_medium"'); q=t[i:t.index('(define "robz_bighe_heavy"')]
        q2=q.replace('		else ("robz_bighe_ko" g(%g))','		else '+TRK+'("robz_bighe_ko" g(%g))	; '+OWN4+': 183 to 210 mm on a track or wheel: robz_nearwear.inc rolls. Was: always knocked out'); assert q!=q2
        t=t.replace(q,q2)
        i=t.index('(define "robz_bighe_heavy"'); j=t.index('(define "robz_bighe_super"'); q=t[i:j]
        k=q.index('	{if tagged "bh_c1"'); m=q.index('		else tagged "bh_c2"\n'); c1=q[k:m]
        n='	; '+OWN4+': nw_fk = this 149 to 170 mm shell knocks out at once (rolled in robz_nearwear.inc, 0.40). bh_c3 never comes here (bh_thin). The branches changed places: the number of actions is the same.\n	;   Was: 149 to 170 mm never on the first hit; bh_c2 front 0.5 else 6 steps, else sure; bh_c3 front 0.8 else 8 steps, else sure\n'
        n+='	{if tagged "bh_c2"\n		{if '+TRK+'tagged "bh_ff" ("robz_bighe_ko_or" g(%g) k(1.1) s(6))	; '+OWN3+': 1.1 = sure; a track or wheel: robz_nearwear.inc rolls\n			else ("robz_bighe_ko" g(%g))\n		}\n		else tagged "nw_fk"\n		{if tagged "bh_none" ("robz_bighe_ko_or" g(%g) k(0.8) s(8))	; bh_none is never set, the row stays for the numbers in saves\n			else ("robz_bighe_ko" g(%g))\n		}\n'
        t=t.replace(q,q[:k]+n+c1.replace('	{if tagged "bh_c1"','		else',1)+'	}\n)\n')
        t=t.replace('{tags remove "bh_nopart"}\n					else tagged "sg_dh_trackright" {tags remove "bh_nopart"}\n					else tagged "sg_dh_wheel" {tags remove "bh_nopart"}','{tags remove "bh_nopart nw_fk"}	; '+OWN4+': nw_fk only for a plate\n					else tagged "sg_dh_trackright" {tags remove "bh_nopart nw_fk"}\n					else tagged "sg_dh_wheel" {tags remove "bh_nopart nw_fk"}'); assert t.count('nw_fk')>=5
        B.write_bytes(t.encode('latin-1'))
    sub(B,'''		{if tagged "bh_ff" ("robz_wp_add" p(%g) steps(4) cap(10))
			else ("robz_bighe_ko_or" g(%g) k(0.5) s(6))''','''		; '''+OWN3+''': k = 1.1 on the hull (sure), 0.5 on the turret. Was: hull front 4 steps, all else 0.5. bh_none is never set, the row stays for the numbers in saves
		{if '''+TRK+'''tagged "bh_none" ("robz_wp_add" p(%g) steps(4) cap(10))
			else ("robz_bighe_ko_or" g(%g) k(%k) s(6))''')
    sub(B,'("robz_bighe_super" g(%g))','("robz_bighe_super" g(%g) k(%k))')
    sub(B,'("robz_bighe_class" g(turret))','("robz_bighe_class" g(turret) k(0.5))')
    sub(B,'("robz_bighe_class" g(body))','("robz_bighe_class" g(body) k(1.1))')
    sub(B,';   heavy                hold 0.3 + 2 steps',';   2026-12-26: from 183 mm up every hull hit knocks out, from 280 mm up every hit; the rows below for c2 and c3 are the old numbers\n;   heavy                hold 0.3 + 2 steps')
