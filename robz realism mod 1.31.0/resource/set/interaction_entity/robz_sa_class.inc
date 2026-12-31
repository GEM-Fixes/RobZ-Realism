; ============================================================================================================
; robz_sa_class.inc - calibre class of a bullet pierce, shared by tanks, armoured cars, cars and bikes
; (RobZ Realism 1.31.0, AS64)
; ============================================================================================================
; 2026-12-04 owner: "Fix the cars as well". New file, defines only; included by entity.set after robz_crash.inc and before
;   vehicle.inc, car.inc, moto.inc and tank.inc. The two defines are moved unchanged from tank.inc (block "tank"),
;   where car.inc and moto.inc could not see them; only the alert texts now name this file and say vehicle.
; Users:   tank/tank_light.inc, tank_medium.inc, tank_heavy.inc, tank_armoredcar.inc (on pierce),
;          car.inc (car: on pierce, on break_armor fuel), moto.inc (moto: on pierce)
; Alerts:  robz_sa_tag_stale       a class tag was still on the vehicle at the next pierce (clear did not run)
;          robz_sa_bullet_shell    an ammo tagged both bullet and shell pierced
;          robz_sa_class_unknown   a bullet without a known calibre tag pierced; taken as rifle ball
; Records: E:/arsenal-tmp/wave23/otfloor.records.md (section cars)
; ------------------------------------------------------------------------------------------------------------

; 2026-12-04 owner: "Rounds and scripts": calibre class of a bullet pierce, for the split bullet row of tank/tank_light, tank_medium, tank_heavy and
;   tank_armoredcar.inc. The scripts see only the stuff tags of the bullet ammo (file-name parts + {tag} words,
;   eStuffs.cpp LoadStuff, eStuff.cpp:193, eIA_If.cpp:332), so the class comes from tags already in use: hmgun, inc, ap,
;   bullet15, the pistol calibre tags and the rifle calibre tags. No new flag. Values in the class files, all [E].
; robz_sa_class: adds one vehicle tag sac_pis / sac_rb / sac_rap / sac_rinc / sac_hmg / sac_hinc for a bullet pierce
;   (none for any other stuff); robz_sa_class_clear removes them again at the end of the bullet rows.
;   e.g. ("robz_sa_class") ... ("robz_sa_class_clear")
(define "robz_sa_class"
	{if tagged "sac_pis" {tags remove "sac_pis"} {con "ROBZ-ALERT robz_sa_tag_stale: calibre class tag sac_pis was still on the vehicle at the next pierce, robz_sa_class_clear did not run, in robz_sa_class.inc robz_sa_class"}}
	{if tagged "sac_rb" {tags remove "sac_rb"} {con "ROBZ-ALERT robz_sa_tag_stale: calibre class tag sac_rb was still on the vehicle at the next pierce, robz_sa_class_clear did not run, in robz_sa_class.inc robz_sa_class"}}
	{if tagged "sac_rap" {tags remove "sac_rap"} {con "ROBZ-ALERT robz_sa_tag_stale: calibre class tag sac_rap was still on the vehicle at the next pierce, robz_sa_class_clear did not run, in robz_sa_class.inc robz_sa_class"}}
	{if tagged "sac_rinc" {tags remove "sac_rinc"} {con "ROBZ-ALERT robz_sa_tag_stale: calibre class tag sac_rinc was still on the vehicle at the next pierce, robz_sa_class_clear did not run, in robz_sa_class.inc robz_sa_class"}}
	{if tagged "sac_hmg" {tags remove "sac_hmg"} {con "ROBZ-ALERT robz_sa_tag_stale: calibre class tag sac_hmg was still on the vehicle at the next pierce, robz_sa_class_clear did not run, in robz_sa_class.inc robz_sa_class"}}
	{if tagged "sac_hinc" {tags remove "sac_hinc"} {con "ROBZ-ALERT robz_sa_tag_stale: calibre class tag sac_hinc was still on the vehicle at the next pierce, robz_sa_class_clear did not run, in robz_sa_class.inc robz_sa_class"}}
	{if stuff "bullet"
		{if stuff "shell" {con "ROBZ-ALERT robz_sa_bullet_shell: an ammo tagged both bullet and shell pierced, the bullet rows and the shell rows both run, in robz_sa_class.inc robz_sa_class"}}
		{if stuff "hmgun inc"
			{tags add "sac_hinc"}
			else stuff "hmgun"
			{tags add "sac_hmg"}
			else stuff "bullet15"
			{tags add "sac_hmg"}
			else stuff "9_pistol"
			{tags add "sac_pis"}
			else stuff "45_pistol"
			{tags add "sac_pis"}
			else stuff "7-62_pistol"
			{tags add "sac_pis"}
			else stuff "8_pistol"
			{tags add "sac_pis"}
			else stuff "pistol"
			{tags add "sac_pis"}
			else stuff "shotgun"
			{tags add "sac_pis"}
			else stuff "stab"
			{tags add "sac_pis"}
			else stuff "inc"
			{tags add "sac_rinc"}
			else stuff "ap"
			{tags add "sac_rap"}
			else stuff "7-92_rifle"
			{tags add "sac_rb"}
			else stuff "7-62_rifle"
			{tags add "sac_rb"}
			else stuff "7-7_rifle"
			{tags add "sac_rb"}
			else stuff "6-5_rifle"
			{tags add "sac_rb"}
			else stuff "7-92_kurz"
			{tags add "sac_rb"}
			else stuff "30_carbine"
			{tags add "sac_rb"}
			else stuff "6_5mm"
			{tags add "sac_rb"}
			else stuff "mgun"
			{tags add "sac_rb"}
			else stuff "rifle"
			{tags add "sac_rb"}
			else
			{tags add "sac_rb"}
			{con "ROBZ-ALERT robz_sa_class_unknown: a bullet without a known calibre tag pierced a vehicle, it is taken as rifle ball; give its ammo file a calibre tag, in robz_sa_class.inc robz_sa_class"}
		}
	}
)
(define "robz_sa_class_clear"
	{tags remove "sac_pis"} {tags remove "sac_rb"} {tags remove "sac_rap"}
	{tags remove "sac_rinc"} {tags remove "sac_hmg"} {tags remove "sac_hinc"}
)

; 2026-12-31 owner: "These rounds should mostly kill, crew, stun, and cause component damage": new define. Was: bullets never stunned.
; robz_sa_stun: a bullet that goes through the hull or the turret can stun the crew for a short time (define crew_shock).
;   Chance and seconds by class: rifle ball 0.10 / 2, rifle AP and incendiary 0.20 / 2, HMG 0.30 / 3, pistol none.
;   The tag robz_sa_st allows one such stun in 8 s, so a belt cannot hold a vehicle stunned.
;   Used by tank/tank_light, tank_medium, tank_heavy and tank_armoredcar.inc, after the bullet rows and before robz_sa_class_clear.
;   sas_v, sas_2, sas_3 live only inside this define.
(define "robz_sa_stun"
	{if tagged "robz_sa_st" else operatable
		{if volume "body" {tags add "sas_v"} else volume "turret" {tags add "sas_v"}}
		{if tagged "sas_v"
			{tags remove "sas_v"}
			{if tagged "sac_hmg" {if rand 0.30 {tags add "sas_3"}}
				else tagged "sac_hinc" {if rand 0.30 {tags add "sas_3"}}
				else tagged "sac_rap" {if rand 0.20 {tags add "sas_2"}}
				else tagged "sac_rinc" {if rand 0.20 {tags add "sas_2"}}
				else tagged "sac_rb" {if rand 0.10 {tags add "sas_2"}}
			}
			{if tagged "sas_3"
				{tags remove "sas_3"} {tags add "robz_sa_st"}
				("crew_shock" crew_shock_time(3))
				{delay 8 {tags remove "robz_sa_st"}}
				else tagged "sas_2"
				{tags remove "sas_2"} {tags add "robz_sa_st"}
				("crew_shock" crew_shock_time(2))
				{delay 8 {tags remove "robz_sa_st"}}
			}
		}
	}
)
