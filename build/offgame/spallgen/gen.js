// gen.js: writes safety_spall.inc (value sets from the pierce rows of the tank class files and the formula of notes/robz-spalling-numbers.md).
// Run it after a change of a pierce_*__kill_* number in tank_light.inc, tank_medium.inc or tank_heavy.inc, or of a number of the formula below.
// usage: node build/offgame/spallgen/gen.js           compares with the file in the mod, writes nothing (exit code 1 = differs)
//        node build/offgame/spallgen/gen.js --write   writes tank/safeties/safety_spall.inc in the mod; then run build/offgame/run.js spall static
const fs=require('fs'),path=require('path');const I=path.resolve(__dirname,'../../../robz realism mod 1.31.0').replace(/\\/g,'/')+'/resource/set/interaction_entity/tank/tank_';
// ---- the formula (note robz-spalling-numbers.md, Proposal) ----
const CAL={small:57,medium:76,big:92,verybig:122,maximum:152};           // calibre that stands for a shell size, mm
const BASE=[15,25,35,45];                                                // shell base in percent
const STEP={q1:.85,q2:1,q3:1.2},CAP=.55;                                 // thinner than the plate, up to twice, more
const PART={fire:.4,gun:.25,stick:.4,stall:.4};                          // part shares, x fraction
const PLATES=[5,8,10,13,16,20,25,30,35,40,45,50,60,70,80,90,100,120,150,180,220,260];
const TIMES=[5,6,8,9,10];                                                // shock seconds of the spall rows
// ---- the pierce rows ----
const rows={},seat=['driver','gunner_main','charger','commander','gunner2'];
for(const c of['light','medium','heavy']){const L=fs.readFileSync(I+c+'.inc','latin1').split(/\r?\n/).map(l=>l.replace(/;.*$/,'')).join('\n');rows[c]={};for(const m of L.matchAll(/\("damage_process_pierce"([\s\S]*?)\n\t\)/g)){const s=m[1].match(/staff\(([^)]*)\)/)[1],o={};for(const k of m[1].matchAll(/(\w+)\(([\d.]+)\)/g))o[k[1]]=+k[2];if(!rows[c][s])rows[c][s]=o}}
const SZ=[];for(const s of['medium','small','big','verybig','maximum'])for(const v of['','_no_filler','_apcr'])if(rows.medium['shell_'+s+v])SZ.push(s+v);
const n4=x=>String(+x.toFixed(4));
const o=[];const w=(...a)=>o.push(...a);
w(...`; safety_spall.inc: what an internal spall does to a tank (RobZ Realism). Shells that do NOT go through.
; Included in tank.inc, block {"tank"}, after safety_fire.inc and before safety_bighe.inc. Called from the define
;   damage_process_bullet_hit in tank.inc. Not run in the game: every number is an estimate [I], [T].
; GENERATED FILE: E:/RobZ Realism/build/offgame/spallgen/gen.js (seat numbers from the pierce rows of tank_light.inc,
;   tank_medium.inc and tank_heavy.inc). When a pierce_*__kill_* number there changes, make this file again.
;
; 2026-12-22 owner: "yes and do the spall plan, just don(t) break the other systems." (notes/robz-spalling-numbers.md, Proposal)
;   Was: no file. Each class row carried one flat seat chance for every hull place and plate, a second HE seat roll without
;   a spall, a knock-out lottery for HE and the old ammunition ladder (tank.inc, three copies by face).
;
; THE RULE
;   The CHANCE of a spall is not here: it stays in the class rows (hit_tank__inter_spall x face 0.7 / 1.0 / 1.2).
;   A spall does a FRACTION of what the same shell does when it goes through the same place of that tank.
;
;     fraction   = shell base x plate step, never above ${CAP}
;     shell base = AP by energy class   small .15    medium .25   big .35    very big .45
;                  HE by calibre        89 to 105 mm .25          114 mm and more .45
;     plate step = shell thinner than the plate .85, up to twice the plate 1, more 1.2   (real plate tags sgf_ sgs_ ...)
;
;   effect              when                                      chance
;   ------------------  ----------------------------------------  --------------------------------------------------
;   man killed          hull hit: hull seat row of the pierce     seat chance of the pierce row x fraction, each man
;                       turret hit: turret seat row               engine hit: nobody
;   ammunition fire     hull or turret hit, not AP small          chance of the penetration rule x fraction x ${PART.fire}
;   gun damaged         front of the turret or the mantlet        fraction x ${PART.gun}, can be repaired
;   turret stuck 30 s   turret hit, AP only                       fraction x ${PART.stick}
;   engine stalls 10 s  engine hit, AP only                       fraction x ${PART.stall}
;   shock               every spall                               time of the class row (crew_shock_time); a turret hit
;                                                                 stops the turret and the guns, not the driving
;   Burst inside the plate (HE 89 to 128 mm, tag sp_lodged): the crew row and the shock only, always, at the step 1.2.
;   149 mm HE: one crew roll per hit. A spall gives it here (mark sp_men), else safety_bighe.inc gives it; shock there.
;   A turret break of the same hit already rolled its crew (mark sp_tbrk, or a full turret pool wp_turret_10): no seats here.
;   Armoured cars: the old rows, unchanged (robz_spall_car).
;
; HOW IT ROLLS: a script cannot multiply by a tag, so two rolls follow each other. First the fraction, once for each man
;   and part (tags sp_k_*), then the chance of the pierce row for those that stay. Both must hit = the product.
;
; TAGS (entity tags, no flag; cleared by robz_spall_clear at each capture and 1 s later by robz_spall_watch in tank.inc)
;   sp_cap        one capture per shell      sp_pend sp_due  roll waits        sp_hit    the spall chance came true
;   sp_v_*        part hit                   sp_f_*          face              sp_c_*    class row (HE size or AP energy)
;   sp_b_*        shell base, percent        sp_s_*          calibre           sp_r_*    seat row
;   sp_t_*        shock seconds              sp_g_* sp_h_*   plate thicker than the calibre / than half of it
;   sp_q1 q2 q3   plate step                 sp_k_*          fraction roll hit sp_lodged burst inside the plate
;   sp_men        crew roll of a 149 mm hit done             sp_tbrk           turret broke in this hit (0.3 s)
;   sp_okp        kept: alert robz_spall_plate_missing given once
;
; ALERTS (ROBZ-ALERT on the console)
;   robz_spall_after_pierce     a roll runs although a pierce removed sp_pend in the same tick
;   robz_spall_no_class         the hit left no class tag or no face tag
;   robz_spall_wrong_volume     the hit part is not body, turret, mantlet or engine
;   robz_hew_lodged_no_half     a burst inside the plate has no face tag
;   robz_spall_no_seat_row      the shell has no known shell_* size tag: row shell_medium used
;   robz_spall_no_tank_class    the unit has no light, medium or heavy flag: medium seat rows used
;   robz_spall_plate_missing    the unit has no plate tag at all: plate step 1 used (once per unit)
;   robz_spall_no_shock_time    the class row has a shock time without a line here: 8 s used
`.replace('don(t)','do not').trimEnd().split('\n'));
w('','; ---- all tags of one spall off (sp_cap, sp_tbrk and sp_okp live by their own rules) ----',
'(define "robz_spall_clear"',
'	{tags remove "sp_pend sp_due sp_hit sp_lodged sp_men sp_v_body sp_v_turret sp_v_engine sp_v_mant sp_v_ok"}',
'	{tags remove "sp_c_maximum sp_c_verybig sp_c_big sp_c_hv_verybig sp_c_hv_big sp_c_hv_medium sp_c_hv_small sp_c_fg sp_c_ok"}',
'	{tags remove "sp_f_front sp_f_back sp_f_left sp_f_right sp_f_top sp_f_bottom sp_f_ok"}',
'	{tags remove "'+BASE.map(b=>'sp_b_'+b).join(' ')+' '+Object.values(CAL).map(c=>'sp_s_'+c).join(' ')+'"}',
'	{tags remove "'+SZ.map(s=>'sp_r_'+s).join(' ')+'"}',
'	{tags remove "'+[...TIMES,11].map(t=>'sp_t_'+t).join(' ')+'"}',
'	("robz_spall_scratch")',
')','(define "robz_spall_scratch"',
'	{tags remove "sp_q1 sp_q2 sp_q3 sp_px '+Object.values(CAL).map(c=>`sp_g_${c} sp_h_${c}`).join(' ')+'"}',
'	{tags remove "sp_k_driver sp_k_gunner sp_k_charger sp_k_commander sp_k_gunner2 sp_k_fire sp_k_gun sp_k_stick sp_k_stall"}',')');
// capture
const hv=[['small',15],['medium',25],['big',35],['verybig',45]];
w('','; ---- at the hit: what the roll needs later (a delay has no shell, part or side) ----',
'{on "robz_spall_capture"','	("robz_spall_clear")','	{tags add "sp_pend sp_due"}',
'	{if volume "mantlet" {tags add "sp_v_turret sp_v_mant sp_v_ok"}',
...['mantlet2'].map(v=>`		else volume "${v}" {tags add "sp_v_turret sp_v_mant sp_v_ok"}`),
'		else volume "mantlet1" {if not volume "gun" {tags add "sp_v_turret sp_v_mant sp_v_ok"}}',
...['mantled','hole_man'].map(v=>`		else volume "${v}" {tags add "sp_v_turret sp_v_mant sp_v_ok"}`),
...['volume','component'].flatMap(k=>['body','turret','engine'].map(v=>`		else ${k} "${v}" {tags add "sp_v_${v} sp_v_ok"}`)),'	}',
'	; class row and shell base: HE by its size, AP by its energy (highvel_* tags)','	{if stuff "fg"','		{tags add "sp_c_fg"}',
'		{if stuff "shell_maximum" {tags add "sp_c_maximum sp_c_ok sp_b_45"}','			else stuff "shell_verybig" {tags add "sp_c_verybig sp_c_ok sp_b_45"}','			else stuff "shell_big" {tags add "sp_c_big sp_c_ok sp_b_25"}','		}',
...[...hv].reverse().map(([k,b])=>`		else stuff "highvel_${k}" {tags add "sp_c_hv_${k} sp_c_ok sp_b_${b}"}`),'	}',
'	; seat row and calibre of this very shell');
SZ.forEach((s,i)=>w(`	${i?'	else':'{if'} stuff "shell_${s}" {tags add "sp_r_${s} sp_s_${CAL[s.split('_')[0]]}"}`));
w('		else','		{con "ROBZ-ALERT robz_spall_no_seat_row: a shell in a spall row has no shell_small to shell_maximum tag, seat row shell_medium used, in safety_spall.inc robz_spall_capture"}',`		{tags add "sp_r_medium sp_s_${CAL.medium}"}`,'	}');
['front','back','left','right','top','bottom'].forEach((f,i)=>w(`	${i?'	else':'{if'} hit_side ${f} {tags add "sp_f_${f} sp_f_ok"}`));w('	}','	{call "robz_spall_watch"}','}');
// sort
w('','; ---- first in the delayed roll: alerts, and the burst inside the plate ----',
'; 2026-11-29 W4 (owner 14.2): an HE hit in band h or d (sg_hd of safety_pool.inc) with no pierce after it burst inside the plate.',
'{on "robz_spall_sort"',
'	{if tagged "pc_once" {con "ROBZ-ALERT robz_spall_after_pierce: a spall roll runs although a pierce removed sp_pend in the same tick, in safety_spall.inc robz_spall_sort"}}',
'	{if not tagged "sp_c_ok" {con "ROBZ-ALERT robz_spall_no_class: a spall roll has no class tag sp_c_*, add the class to robz_spall_capture, in safety_spall.inc robz_spall_sort"}',
'		else not tagged "sp_f_ok" {con "ROBZ-ALERT robz_spall_no_class: a spall roll has no face tag sp_f_*, the hit gave no side, in safety_spall.inc robz_spall_sort"}','	}',
'	{if not tagged "sp_v_ok" {con "ROBZ-ALERT robz_spall_wrong_volume: a spall roll runs for a volume outside body, turret, mantlet, engine, in safety_spall.inc robz_spall_sort"}}',
'	{if tagged "sp_c_fg" {if tagged "sg_hd"','		{tags add "sp_lodged"}',
'		{if not tagged "sp_f_ok" {con "ROBZ-ALERT robz_hew_lodged_no_half: a burst inside the plate has no face tag, in safety_spall.inc robz_spall_sort"}}','	}}','}');
// plate
w('','; ---- the plate at the place hit, as marks thicker than a calibre (sp_g_<mm>) and than half of it (sp_h_<mm>) ----','(define "robz_spall_plate"');
PLATES.forEach((p,i)=>{const t=['sp_px'];for(const c of Object.values(CAL)){if(p>c)t.push('sp_g_'+c);if(p>c/2)t.push('sp_h_'+c)}w(`	${i?'	else':'{if'} tagged "%t_${p}" {tags add "${t.join(' ')}"}`)});w('	}',')',
'; The places as in safety_pool.inc robz_wp_plate_pick: mantlet = turret front; roof and floor read the rear plate; sg_rf = on this',
';   unit the hull label right is the nose; a unit with no turret tag (casemate) reads its hull plate, one with no side tag its rear plate.',
'(define "robz_spall_step"','	{if tagged "sp_v_mant" ("robz_spall_plate" t(sgtf))','		else tagged "sp_v_turret"','		{if tagged "sp_f_front" ("robz_spall_plate" t(sgtf))','			else tagged "sp_f_left" ("robz_spall_plate" t(sgts))','			else tagged "sp_f_right" ("robz_spall_plate" t(sgts))','			else ("robz_spall_plate" t(sgtr))','		}','	}',
'	{if not tagged "sp_px"','		{if tagged "sp_f_front" ("robz_spall_plate" t(sgf))','			else tagged "sp_f_left" ("robz_spall_plate" t(sgs))','			else tagged "sp_f_right" {if tagged "sg_rf" ("robz_spall_plate" t(sgf)) else ("robz_spall_plate" t(sgs))}','		}','	}',
'	{if not tagged "sp_px" ("robz_spall_plate" t(sgr))}',
'	{if tagged "sp_px"');
Object.values(CAL).forEach((c,i)=>w(`		${i?'	else':'{if'} tagged "sp_s_${c}" {if tagged "sp_g_${c}" {tags add "sp_q1"} else tagged "sp_h_${c}" {tags add "sp_q2"} else {tags add "sp_q3"}}`));
w('		}','		else','		{tags add "sp_q2"}','		{if not tagged "sp_okp"','			{tags add "sp_okp"}','			{con "ROBZ-ALERT robz_spall_plate_missing: a unit has no plate tag sgf_ sgs_ sgr_ at the place hit, plate step 1 used, run the plate tagger on it, in safety_spall.inc robz_spall_step"}','		}','	}',')');
// fraction
w('','; ---- the fraction: one roll for each man and each part ----','(define "robz_spall_frac"',...['driver','gunner','charger','commander','gunner2','fire','gun','stick','stall'].map(k=>`	{if rand %f {tags add "sp_k_${k}"}}`),')','(define "robz_spall_fraction"');
BASE.forEach((b,i)=>{w(`	${i?'	else':'{if'} tagged "sp_b_${b}"`);w('		{if '+Object.entries(STEP).map(([q,s],j)=>(j<2?`tagged "sp_${q}" `:'')+`("robz_spall_frac" f(${n4(Math.min(CAP,b/100*s))}))`).join(' else ')+`}	; base .${b} x ${Object.values(STEP).join(' / ')}`)});w('	}',')');
// seats
w('','; ---- the crew: the seat chances of the pierce row of the same shell, tank class and place ----',';   d driver, g gunner, l loader (charger), c commander, s second gunner (gunner2)','(define "robz_spall_seats"',...[['driver','d'],['gunner','g'],['charger','l'],['commander','c'],['gunner2','s']].map(([k,p])=>`	{if tagged "sp_k_${k}" {if rand %${p} {kill_crew "${k}"}}}`),')');
let sets=0;for(const c of['light','medium','heavy'])for(const p of['body','turret']){w(`(define "robz_spall_${c}_${p}"`);const g=new Map();for(const s of SZ){const r=rows[c]['shell_'+s];if(!r)throw Error('no pierce row '+c+' '+s);const v=seat.map(k=>r[`pierce_${p}__kill_${k}`]);if(v.some(x=>x===undefined))throw Error('no seat '+c+s);const k=v.join();(g.get(k)||g.set(k,[]).get(k)).push(s)}
 SZ.forEach((s,i)=>{const r=rows[c]['shell_'+s],v=seat.map(k=>r[`pierce_${p}__kill_${k}`]);sets++;w(`	${(i?'	else':'{if').padEnd(5)} tagged ${('"sp_r_'+s+'"').padEnd(24)} ("robz_spall_seats" ${['d','g','l','c','s'].map((k,j)=>`${k}(${v[j]})`.padEnd(8)).join(' ').trimEnd()})`)});w('	}',')')}
w('(define "robz_spall_crew"','	{if tagged "sp_v_turret"',...['body','turret'].reverse().flatMap((p,i)=>[...(i?['		else']:[]),`		{if "light_tank" ("robz_spall_light_${p}")`,`			else "medium_tank" ("robz_spall_medium_${p}")`,`			else "heavy_tank" ("robz_spall_heavy_${p}")`,`			else "super_heavy_tank" ("robz_spall_heavy_${p}")`,'			else','			{con "ROBZ-ALERT robz_spall_no_tank_class: a spall on a unit with no light, medium or heavy tank flag, medium seat rows used, in safety_spall.inc robz_spall_crew"}',`			("robz_spall_medium_${p}")`,'		}']),'	}',')');
// parts
w('','; ---- ammunition fire: the penetration rule (zones, load; safety_fire.inc) after the fraction and the share ----','(define "robz_spall_fire"',`	{if tagged "sp_k_fire" {if rand ${PART.fire} {if not tagged "fr_ammo"`,
'		("robz_fire_tags")','		("robz_fire_fill_class")','		{if tagged "fb_any"','			{if tagged "sp_v_turret" ("robz_fire_spall_face_turret") else ("robz_fire_spall_face_body")}','			{if tagged "fz_go" ("robz_fire_ammo_roll")}','			{tags remove "fz_go fb_a fb_b fb_c fb_d fb_e fb_any"}','		}','	}}}',')',
'; ---- gun, turret, engine: the handlers of the wear system (safety_modules.inc, robz_crash.inc), no second ones ----','(define "robz_spall_parts"','	{if tagged "sp_v_engine"',
`		{if tagged "sp_k_stall" {if not tagged "sp_c_fg" {if rand ${PART.stall}`,'			{if work "engine" 1 {if work "mover" {if not tagged "robz_stall"','				{damage_report "engine" "<c(FFFF00)>Engine stalled<c(FFFFFF)>"}','				("robz_engine_stall" args 10)','			}}}','		}}}',
'		else','		{if not tagged "sp_c_hv_small" ("robz_spall_fire")}','		{if tagged "sp_v_turret"','			{if tagged "sp_v_mant" {tags add "sp_px"} else tagged "sp_f_front" {tags add "sp_px"} else {tags remove "sp_px"}}	; sp_px used again: front of the turret',
`			{if tagged "sp_px" {if tagged "sp_k_gun" {if rand ${PART.gun} {if work "gun" 1`,'				{components "gun" break}','				{damage_report "gun" "component/gun_broken"}','			}}}}',
`			{if tagged "sp_k_stick" {if not tagged "sp_c_fg" {if rand ${PART.stick} {if work "turret_drive" 1 ("robz_mod_turret_stick")}}}}`,'		}','	}',')');
// shock
w('','; ---- shock: the time of the class row (tag sp_t_<seconds>) ----','(define "robz_spall_shock_by"','	{if tagged "sp_v_turret" ("crew_shock_turret" crew_shock_time(%0)) else ("crew_shock_spall" crew_shock_time(%0))}',')','(define "robz_spall_shock"');
TIMES.forEach((t,i)=>w(`	${i?'	else':'{if'} tagged "sp_t_${t}" ("robz_spall_shock_by" args ${t})`));w('		else','		{con "ROBZ-ALERT robz_spall_no_shock_time: a class row has a crew_shock_time without a line in safety_spall.inc robz_spall_shock, 8 s used"}','		{tags add "sp_t_8"}','		("robz_spall_shock_by" args 8)','	}',')');
// effect
w('','; ---- the spall ----','{on "robz_spall_off" ("robz_spall_clear")}','{on "robz_spall_effect"','	{if not tagged "sp_lodged" {damage_report "spall" "Internal spalling"}}','	("robz_spall_scratch")',
'	{if tagged "sp_lodged" {tags add "sp_q3"} else ("robz_spall_step")}','	("robz_spall_fraction")',
'	; nobody at the engine; a turret break or a full turret pool of this hit already rolled the crew','	{if tagged "sp_v_engine" else tagged "sp_tbrk" else tagged "wp_turret_10" else ("robz_spall_crew")}',
'	{if tagged "sp_c_maximum" {tags add "sp_men"}}	; safety_bighe.inc: no second crew roll','	{if not tagged "sp_lodged" {if not tagged "destroyed" ("robz_spall_parts")}}',
'	{if not tagged "sp_c_maximum" ("robz_spall_shock")}	; 149 mm HE: safety_bighe.inc gave its own, longer one','	("robz_spall_scratch")','	{tags remove "sp_hit"}','}');
// car
w('','; ---- armoured cars: the rows of before 2026-12-22, unchanged (values of tank_armoredcar.inc) ----',';   the old rows by class were the same for no class and for light: old ammunition ladder with 250.',
'(define "robz_spall_car"','	{if tagged "sp_c_maximum"','		else tagged "sp_c_fg"',...['charger','gunner','driver','commander','gunner2'].map(k=>`		{if rand (* %kill_${k} 0.7) {kill_crew "${k}"}}`),'	}','	{if tagged "sp_hit"','		{tags remove "sp_hit"}','		{damage_report "spall" "Internal spalling"}',...['charger','gunner','driver','commander','gunner2'].map(k=>`		{if rand %kill_${k} {kill_crew "${k}"}}`),
'		{if "ammo_cooked"','			{if rand %ammo_fire','				{tags remove "ammo_overload"}','				{tags remove "ammo_normal_load"}','				{call "explosion"}','			}','		}','		("crew_shock" crew_shock_time(%shock))','		("ammunition_loads_spall" rand(%ammo_fire) ammo(250))',
'		{if tagged "sp_c_fg"','			{if tagged "sp_c_maximum"','				else rand (* %spall 0.3)','				{if not "internal_damage"','					{set "internal_damage" 1}','					{reset_manual_control}','					{able select 0}','					{able repaired 0}','					{call "notify_break"}','					{tags add "destroyed"}','					("robz_end_ko")','					{delay 3 1','						{call "engine stop view"}','						{crew_emit}','						{delay 2 {crew_emit}}','						{delay 4 {crew_emit}}','						{delay 6 {crew_emit}}','						{delay 7 {call "mp_destroy"}}','					}','				}','			}','		}','	}',')');
const txt=o.join('\r\n')+'\r\n';const OUT=I.replace(/tank_$/,'safeties/safety_spall.inc'),same=fs.existsSync(OUT)&&fs.readFileSync(OUT,'latin1')===txt;
if(process.argv[2]==='--write'){if(!same)fs.writeFileSync(OUT,txt,'latin1');console.log(same?'no change':'written: '+OUT)}else{console.log(same?'the mod file is up to date':'the mod file DIFFERS, --write makes it new');process.exitCode=same?0:1}
console.log(o.length,'lines',txt.length,'bytes',sets,'seat rows', /[^\x00-\x7f]/.test(txt)?'NON ASCII':'ascii');
