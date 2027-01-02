; breed_soldier.inc: one call sets an infantry soldier's health, stamina, crew skills and weapon skills from his LEVEL.
;   A breed writes ("soldier_<main>_<level>" rocket(N) body(line|hardy) sight(soldier|officer|sniper)),
;     e.g. ("soldier_rifle_5" rocket(1) body(line) sight(soldier)).
;   main  = class of the weapon he carries: rifle, smg, mgun, pistol (a bazooka / Panzerschreck / PIAT man uses rifle)
;   level = 1 (militia) to 7 (elite) = his skill with that weapon. Everyone in a squad has the same level;
;           the squad leader and assistant leader are one level higher; an MG / AT / ammo assistant has the
;           same call as the man he assists.
;   rocket = rocketlauncher skill: his level if he carries a rocket weapon (launcher or Panzerfaust) or assists a man
;           with a launcher; level minus 1 for German and Hungarian soldiers of 1944-45 who do neither and are not
;           assistants; 1 for nearly everyone else.
;           2026-12-23 owner: "Fix all of them": launcher assistants at their level, most were 1.
;   body  = line, or hardy for the health bump of the SS (ger_ss) and Japan (jap).
;   sight = how far he sees: soldier, officer or sniper (the vision preset mp_<sight>).
;   The AT rifle skill of an AT rifle man or his assistant is written in the breed and equals his level. It stands first
;     in {perks}: an AT rifle also counts as a rifle, and the first weapon skill that fits is used.
;   Veterancy (in the breed): ("breed_vet" table(T) start(N)); table standard up to level 5, elite from level 6; start(3) keeps its table.
;
;   level  health line / hardy   stamina   speed   tank  vehicle  cannon
;   1      100% / 150%         75%       0.9     0.75  1        0.8
;   2      150% / 200%         100%      0.9     0.75  1        0.8
;   3      150% / 200%         100%      0.9     0.75  1        0.8
;   4      150% / 200%         100%      0.9     0.75  1        0.8
;   5      200% / 300%         150%      0.9     0.85  1        0.9
;   6      350% / 400%         200%      0.9     0.95  1        1
;   7      400% / 450%         200%      0.9     0.95  1        1
;
;   skills per level, as pistol smg mgun rifle melee (rocket comes from the call)
;   melee = how well he fights hand to hand. 2027-01-01, close combat: level 5 is 5 (was 4), so a veteran is better than a soldier of the
;     line; machine gunners, the assistants of machine gunners and anti-tank men have one less than a rifleman of their level (2 at least).
;     A man of assault troops, Japan and others has one more, medics, radio men, snipers and others one less: his breed then writes
;     {"melee" lvl_N} after its soldier macro, the last one counts. The whole rule: tests/check_breed_melee.py; --fix writes these lines.
;   level  main rifle   main smg    main mgun   main pistol
;   1      1 1 1 1 2   1 1 1 1 2   1 1 1 1 2   1 1 1 1 2   
;   2      1 1 1 2 2   2 2 1 1 2   2 1 2 1 2   2 2 2 2 2   
;   3      2 2 2 3 3   2 3 2 2 3   2 2 3 2 2   3 3 3 3 3   
;   4      4 3 2 4 4   4 4 2 3 4   4 3 4 3 3   4 4 4 4 4   
;   5      4 3 3 5 5   4 5 3 3 5   4 3 5 3 4   5 5 5 5 5   
;   6      5 5 5 6 5   5 6 5 5 5   5 5 6 5 4   6 5 5 5 5   
;   7      6 6 6 7 6   6 7 6 6 6   6 6 7 6 5   7 6 6 6 6   
;
;   Stamina and health regeneration are 100% for everyone but the charge troops. A soldier who needs his own writes the three parts himself:
;     ("breed_body" ...his values...)  ("drive_level_5")  ("skills_rifle_5" rocket(1))
;   Charge troops, tank crews and vehicle supporters have their own tables at the end.
;   Included from breed_macros.inc. Written by E:/arsenal-tmp/robz-toe/apply/soldier-remap.js; change a number here to rebalance a level.

; body_level_1_line: health 100%, stamina 75%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_1_line" sight(soldier))
(define "body_level_1_line"
	("breed_body" health(100%) regen_health(100%) stamina(75%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_1_hardy: health 150%, stamina 75%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_1_hardy" sight(soldier))
(define "body_level_1_hardy"
	("breed_body" health(150%) regen_health(100%) stamina(75%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_2_line: health 150%, stamina 100%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_2_line" sight(soldier))
(define "body_level_2_line"
	("breed_body" health(150%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_2_hardy: health 200%, stamina 100%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_2_hardy" sight(soldier))
(define "body_level_2_hardy"
	("breed_body" health(200%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_3_line: health 150%, stamina 100%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_3_line" sight(soldier))
(define "body_level_3_line"
	("breed_body" health(150%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_3_hardy: health 200%, stamina 100%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_3_hardy" sight(soldier))
(define "body_level_3_hardy"
	("breed_body" health(200%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_4_line: health 150%, stamina 100%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_4_line" sight(soldier))
(define "body_level_4_line"
	("breed_body" health(150%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_4_hardy: health 200%, stamina 100%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_4_hardy" sight(soldier))
(define "body_level_4_hardy"
	("breed_body" health(200%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_5_line: health 200%, stamina 150%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_5_line" sight(soldier))
(define "body_level_5_line"
	("breed_body" health(200%) regen_health(100%) stamina(150%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_5_hardy: health 300%, stamina 150%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_5_hardy" sight(soldier))
(define "body_level_5_hardy"
	("breed_body" health(300%) regen_health(100%) stamina(150%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_6_line: health 350%, stamina 200%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_6_line" sight(soldier))
(define "body_level_6_line"
	("breed_body" health(350%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_6_hardy: health 400%, stamina 200%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_6_hardy" sight(soldier))
(define "body_level_6_hardy"
	("breed_body" health(400%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_7_line: health 400%, stamina 200%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_7_line" sight(soldier))
(define "body_level_7_line"
	("breed_body" health(400%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; body_level_7_hardy: health 450%, stamina 200%, speed 0.9
;   sight - soldier, officer or sniper
;   e.g. ("body_level_7_hardy" sight(soldier))
(define "body_level_7_hardy"
	("breed_body" health(450%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

; drive_level_1: infantry crew skills of level 1
(define "drive_level_1"
	("breed_drive" tank(0.75) vehicle(1) cannon(0.8))
)

; drive_level_2: infantry crew skills of level 2
(define "drive_level_2"
	("breed_drive" tank(0.75) vehicle(1) cannon(0.8))
)

; drive_level_3: infantry crew skills of level 3
(define "drive_level_3"
	("breed_drive" tank(0.75) vehicle(1) cannon(0.8))
)

; drive_level_4: infantry crew skills of level 4
(define "drive_level_4"
	("breed_drive" tank(0.75) vehicle(1) cannon(0.8))
)

; drive_level_5: infantry crew skills of level 5
(define "drive_level_5"
	("breed_drive" tank(0.85) vehicle(1) cannon(0.9))
)

; drive_level_6: infantry crew skills of level 6
(define "drive_level_6"
	("breed_drive" tank(0.95) vehicle(1) cannon(1))
)

; drive_level_7: infantry crew skills of level 7
(define "drive_level_7"
	("breed_drive" tank(0.95) vehicle(1) cannon(1))
)

; skills_rifle_1: weapon skills of a level 1 soldier whose main weapon is a rifle
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_rifle_1" rocket(1))
(define "skills_rifle_1"
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; skills_rifle_2: weapon skills of a level 2 soldier whose main weapon is a rifle
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_rifle_2" rocket(1))
(define "skills_rifle_2"
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(2) rocket(%rocket) melee(2))
)

; skills_rifle_3: weapon skills of a level 3 soldier whose main weapon is a rifle
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_rifle_3" rocket(1))
(define "skills_rifle_3"
	("breed_skills" pistol(2) smg(2) mgun(2) rifle(3) rocket(%rocket) melee(3))
)

; skills_rifle_4: weapon skills of a level 4 soldier whose main weapon is a rifle
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_rifle_4" rocket(1))
(define "skills_rifle_4"
	("breed_skills" pistol(4) smg(3) mgun(2) rifle(4) rocket(%rocket) melee(4))
)

; skills_rifle_5: weapon skills of a level 5 soldier whose main weapon is a rifle
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_rifle_5" rocket(1))
(define "skills_rifle_5"
	("breed_skills" pistol(4) smg(3) mgun(3) rifle(5) rocket(%rocket) melee(5))
)

; skills_rifle_6: weapon skills of a level 6 soldier whose main weapon is a rifle
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_rifle_6" rocket(1))
(define "skills_rifle_6"
	("breed_skills" pistol(5) smg(5) mgun(5) rifle(6) rocket(%rocket) melee(5))
)

; skills_rifle_7: weapon skills of a level 7 soldier whose main weapon is a rifle
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_rifle_7" rocket(1))
(define "skills_rifle_7"
	("breed_skills" pistol(6) smg(6) mgun(6) rifle(7) rocket(%rocket) melee(6))
)

; skills_smg_1: weapon skills of a level 1 soldier whose main weapon is a smg
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_smg_1" rocket(1))
(define "skills_smg_1"
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; skills_smg_2: weapon skills of a level 2 soldier whose main weapon is a smg
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_smg_2" rocket(1))
(define "skills_smg_2"
	("breed_skills" pistol(2) smg(2) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; skills_smg_3: weapon skills of a level 3 soldier whose main weapon is a smg
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_smg_3" rocket(1))
(define "skills_smg_3"
	("breed_skills" pistol(2) smg(3) mgun(2) rifle(2) rocket(%rocket) melee(3))
)

; skills_smg_4: weapon skills of a level 4 soldier whose main weapon is a smg
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_smg_4" rocket(1))
(define "skills_smg_4"
	("breed_skills" pistol(4) smg(4) mgun(2) rifle(3) rocket(%rocket) melee(4))
)

; skills_smg_5: weapon skills of a level 5 soldier whose main weapon is a smg
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_smg_5" rocket(1))
(define "skills_smg_5"
	("breed_skills" pistol(4) smg(5) mgun(3) rifle(3) rocket(%rocket) melee(5))
)

; skills_smg_6: weapon skills of a level 6 soldier whose main weapon is a smg
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_smg_6" rocket(1))
(define "skills_smg_6"
	("breed_skills" pistol(5) smg(6) mgun(5) rifle(5) rocket(%rocket) melee(5))
)

; skills_smg_7: weapon skills of a level 7 soldier whose main weapon is a smg
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_smg_7" rocket(1))
(define "skills_smg_7"
	("breed_skills" pistol(6) smg(7) mgun(6) rifle(6) rocket(%rocket) melee(6))
)

; skills_mgun_1: weapon skills of a level 1 soldier whose main weapon is a mgun
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_mgun_1" rocket(1))
(define "skills_mgun_1"
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; skills_mgun_2: weapon skills of a level 2 soldier whose main weapon is a mgun
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_mgun_2" rocket(1))
(define "skills_mgun_2"
	("breed_skills" pistol(2) smg(1) mgun(2) rifle(1) rocket(%rocket) melee(2))
)

; skills_mgun_3: weapon skills of a level 3 soldier whose main weapon is a mgun
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_mgun_3" rocket(1))
(define "skills_mgun_3"
	("breed_skills" pistol(2) smg(2) mgun(3) rifle(2) rocket(%rocket) melee(2))
)

; skills_mgun_4: weapon skills of a level 4 soldier whose main weapon is a mgun
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_mgun_4" rocket(1))
(define "skills_mgun_4"
	("breed_skills" pistol(4) smg(3) mgun(4) rifle(3) rocket(%rocket) melee(3))
)

; skills_mgun_5: weapon skills of a level 5 soldier whose main weapon is a mgun
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_mgun_5" rocket(1))
(define "skills_mgun_5"
	("breed_skills" pistol(4) smg(3) mgun(5) rifle(3) rocket(%rocket) melee(4))
)

; skills_mgun_6: weapon skills of a level 6 soldier whose main weapon is a mgun
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_mgun_6" rocket(1))
(define "skills_mgun_6"
	("breed_skills" pistol(5) smg(5) mgun(6) rifle(5) rocket(%rocket) melee(4))
)

; skills_mgun_7: weapon skills of a level 7 soldier whose main weapon is a mgun
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_mgun_7" rocket(1))
(define "skills_mgun_7"
	("breed_skills" pistol(6) smg(6) mgun(7) rifle(6) rocket(%rocket) melee(5))
)

; skills_pistol_1: weapon skills of a level 1 soldier whose main weapon is a pistol
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_pistol_1" rocket(1))
(define "skills_pistol_1"
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; skills_pistol_2: weapon skills of a level 2 soldier whose main weapon is a pistol
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_pistol_2" rocket(1))
(define "skills_pistol_2"
	("breed_skills" pistol(2) smg(2) mgun(2) rifle(2) rocket(%rocket) melee(2))
)

; skills_pistol_3: weapon skills of a level 3 soldier whose main weapon is a pistol
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_pistol_3" rocket(1))
(define "skills_pistol_3"
	("breed_skills" pistol(3) smg(3) mgun(3) rifle(3) rocket(%rocket) melee(3))
)

; skills_pistol_4: weapon skills of a level 4 soldier whose main weapon is a pistol
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_pistol_4" rocket(1))
(define "skills_pistol_4"
	("breed_skills" pistol(4) smg(4) mgun(4) rifle(4) rocket(%rocket) melee(4))
)

; skills_pistol_5: weapon skills of a level 5 soldier whose main weapon is a pistol
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_pistol_5" rocket(1))
(define "skills_pistol_5"
	("breed_skills" pistol(5) smg(5) mgun(5) rifle(5) rocket(%rocket) melee(5))
)

; skills_pistol_6: weapon skills of a level 6 soldier whose main weapon is a pistol
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_pistol_6" rocket(1))
(define "skills_pistol_6"
	("breed_skills" pistol(6) smg(5) mgun(5) rifle(5) rocket(%rocket) melee(5))
)

; skills_pistol_7: weapon skills of a level 7 soldier whose main weapon is a pistol
;   rocket - rocketlauncher skill level number
;   e.g. ("skills_pistol_7" rocket(1))
(define "skills_pistol_7"
	("breed_skills" pistol(7) smg(6) mgun(6) rifle(6) rocket(%rocket) melee(6))
)

; soldier_rifle_1: level 1 soldier, main weapon rifle
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_rifle_1" rocket(1) body(line) sight(soldier))
(define "soldier_rifle_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("skills_rifle_1" rocket(%rocket))
)

; soldier_rifle_2: level 2 soldier, main weapon rifle
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_rifle_2" rocket(1) body(line) sight(soldier))
(define "soldier_rifle_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("skills_rifle_2" rocket(%rocket))
)

; soldier_rifle_3: level 3 soldier, main weapon rifle
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_rifle_3" rocket(1) body(line) sight(soldier))
(define "soldier_rifle_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("skills_rifle_3" rocket(%rocket))
)

; soldier_rifle_4: level 4 soldier, main weapon rifle
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_rifle_4" rocket(1) body(line) sight(soldier))
(define "soldier_rifle_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("skills_rifle_4" rocket(%rocket))
)

; soldier_rifle_5: level 5 soldier, main weapon rifle
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_rifle_5" rocket(1) body(line) sight(soldier))
(define "soldier_rifle_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("skills_rifle_5" rocket(%rocket))
)

; soldier_rifle_6: level 6 soldier, main weapon rifle
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_rifle_6" rocket(1) body(line) sight(soldier))
(define "soldier_rifle_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("skills_rifle_6" rocket(%rocket))
)

; soldier_rifle_7: level 7 soldier, main weapon rifle
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_rifle_7" rocket(1) body(line) sight(soldier))
(define "soldier_rifle_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("skills_rifle_7" rocket(%rocket))
)

; soldier_smg_1: level 1 soldier, main weapon smg
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_smg_1" rocket(1) body(line) sight(soldier))
(define "soldier_smg_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("skills_smg_1" rocket(%rocket))
)

; soldier_smg_2: level 2 soldier, main weapon smg
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_smg_2" rocket(1) body(line) sight(soldier))
(define "soldier_smg_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("skills_smg_2" rocket(%rocket))
)

; soldier_smg_3: level 3 soldier, main weapon smg
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_smg_3" rocket(1) body(line) sight(soldier))
(define "soldier_smg_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("skills_smg_3" rocket(%rocket))
)

; soldier_smg_4: level 4 soldier, main weapon smg
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_smg_4" rocket(1) body(line) sight(soldier))
(define "soldier_smg_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("skills_smg_4" rocket(%rocket))
)

; soldier_smg_5: level 5 soldier, main weapon smg
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_smg_5" rocket(1) body(line) sight(soldier))
(define "soldier_smg_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("skills_smg_5" rocket(%rocket))
)

; soldier_smg_6: level 6 soldier, main weapon smg
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_smg_6" rocket(1) body(line) sight(soldier))
(define "soldier_smg_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("skills_smg_6" rocket(%rocket))
)

; soldier_smg_7: level 7 soldier, main weapon smg
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_smg_7" rocket(1) body(line) sight(soldier))
(define "soldier_smg_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("skills_smg_7" rocket(%rocket))
)

; soldier_mgun_1: level 1 soldier, main weapon mgun
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_mgun_1" rocket(1) body(line) sight(soldier))
(define "soldier_mgun_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("skills_mgun_1" rocket(%rocket))
)

; soldier_mgun_2: level 2 soldier, main weapon mgun
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_mgun_2" rocket(1) body(line) sight(soldier))
(define "soldier_mgun_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("skills_mgun_2" rocket(%rocket))
)

; soldier_mgun_3: level 3 soldier, main weapon mgun
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_mgun_3" rocket(1) body(line) sight(soldier))
(define "soldier_mgun_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("skills_mgun_3" rocket(%rocket))
)

; soldier_mgun_4: level 4 soldier, main weapon mgun
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_mgun_4" rocket(1) body(line) sight(soldier))
(define "soldier_mgun_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("skills_mgun_4" rocket(%rocket))
)

; soldier_mgun_5: level 5 soldier, main weapon mgun
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_mgun_5" rocket(1) body(line) sight(soldier))
(define "soldier_mgun_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("skills_mgun_5" rocket(%rocket))
)

; soldier_mgun_6: level 6 soldier, main weapon mgun
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_mgun_6" rocket(1) body(line) sight(soldier))
(define "soldier_mgun_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("skills_mgun_6" rocket(%rocket))
)

; soldier_mgun_7: level 7 soldier, main weapon mgun
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_mgun_7" rocket(1) body(line) sight(soldier))
(define "soldier_mgun_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("skills_mgun_7" rocket(%rocket))
)

; soldier_pistol_1: level 1 soldier, main weapon pistol
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_pistol_1" rocket(1) body(line) sight(soldier))
(define "soldier_pistol_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("skills_pistol_1" rocket(%rocket))
)

; soldier_pistol_2: level 2 soldier, main weapon pistol
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_pistol_2" rocket(1) body(line) sight(soldier))
(define "soldier_pistol_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("skills_pistol_2" rocket(%rocket))
)

; soldier_pistol_3: level 3 soldier, main weapon pistol
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_pistol_3" rocket(1) body(line) sight(soldier))
(define "soldier_pistol_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("skills_pistol_3" rocket(%rocket))
)

; soldier_pistol_4: level 4 soldier, main weapon pistol
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_pistol_4" rocket(1) body(line) sight(soldier))
(define "soldier_pistol_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("skills_pistol_4" rocket(%rocket))
)

; soldier_pistol_5: level 5 soldier, main weapon pistol
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_pistol_5" rocket(1) body(line) sight(soldier))
(define "soldier_pistol_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("skills_pistol_5" rocket(%rocket))
)

; soldier_pistol_6: level 6 soldier, main weapon pistol
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_pistol_6" rocket(1) body(line) sight(soldier))
(define "soldier_pistol_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("skills_pistol_6" rocket(%rocket))
)

; soldier_pistol_7: level 7 soldier, main weapon pistol
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("soldier_pistol_7" rocket(1) body(line) sight(soldier))
(define "soldier_pistol_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("skills_pistol_7" rocket(%rocket))
)

; ---- assistants: ("assistant_<assist>_<own>_<level>" rocket(N) body(line|hardy) sight(soldier|officer|sniper))
; 2026-12-11 owner: "All assistants can have their main weapon skill up including their assist". New block.
;   For a man whose call is set by the man he assists (MG, AT, AT rifle, bazooka, PIAT assistant, ammo bearer,
;   assistant squad leader) but who carries a weapon of another class: the skills_<assist>_<level> row with
;   his own weapon class raised to the level too. Body, crew skills and rocket as soldier_<assist>_<level>.
;   assist = class of the call he had (mgun, rifle, smg); own = class of the weapon he carries (rifle, smg).
;   e.g. ("assistant_mgun_rifle_5" rocket(1) body(line) sight(soldier)) = mgun 5 and rifle 5.
;   level  mgun_rifle (p s m r me)  mgun_smg     rifle_smg    smg_rifle
;   1      1 1 1 1 2    1 1 1 1 2    1 1 1 1 2    1 1 1 1 2
;   2      2 1 2 2 2    2 2 2 1 2    1 2 1 2 2    2 2 1 2 2
;   3      2 2 3 3 2    2 3 3 2 2    2 3 2 3 2    2 3 2 3 3
;   4      4 3 4 4 3    4 4 4 3 3    4 4 2 4 3    4 4 2 4 4
;   5      4 3 5 5 4    4 5 5 3 4    4 5 3 5 4    4 5 3 5 5
;   6      5 5 6 6 4    5 6 6 5 4    5 6 5 6 4    5 6 5 6 5
;   7      6 6 7 7 5    6 7 7 6 5    6 7 6 7 5    6 7 6 7 6

; assistant_mgun_rifle_1: level 1 assistant, assist skill mgun, own weapon rifle (both 1)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_rifle_1" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_rifle_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; assistant_mgun_rifle_2: level 2 assistant, assist skill mgun, own weapon rifle (both 2)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_rifle_2" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_rifle_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("breed_skills" pistol(2) smg(1) mgun(2) rifle(2) rocket(%rocket) melee(2))
)

; assistant_mgun_rifle_3: level 3 assistant, assist skill mgun, own weapon rifle (both 3)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_rifle_3" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_rifle_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("breed_skills" pistol(2) smg(2) mgun(3) rifle(3) rocket(%rocket) melee(2))
)

; assistant_mgun_rifle_4: level 4 assistant, assist skill mgun, own weapon rifle (both 4)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_rifle_4" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_rifle_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("breed_skills" pistol(4) smg(3) mgun(4) rifle(4) rocket(%rocket) melee(3))
)

; assistant_mgun_rifle_5: level 5 assistant, assist skill mgun, own weapon rifle (both 5)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_rifle_5" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_rifle_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("breed_skills" pistol(4) smg(3) mgun(5) rifle(5) rocket(%rocket) melee(4))
)

; assistant_mgun_rifle_6: level 6 assistant, assist skill mgun, own weapon rifle (both 6)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_rifle_6" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_rifle_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("breed_skills" pistol(5) smg(5) mgun(6) rifle(6) rocket(%rocket) melee(4))
)

; assistant_mgun_rifle_7: level 7 assistant, assist skill mgun, own weapon rifle (both 7)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_rifle_7" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_rifle_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("breed_skills" pistol(6) smg(6) mgun(7) rifle(7) rocket(%rocket) melee(5))
)

; assistant_mgun_smg_1: level 1 assistant, assist skill mgun, own weapon smg (both 1)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_smg_1" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_smg_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; assistant_mgun_smg_2: level 2 assistant, assist skill mgun, own weapon smg (both 2)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_smg_2" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_smg_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("breed_skills" pistol(2) smg(2) mgun(2) rifle(1) rocket(%rocket) melee(2))
)

; assistant_mgun_smg_3: level 3 assistant, assist skill mgun, own weapon smg (both 3)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_smg_3" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_smg_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("breed_skills" pistol(2) smg(3) mgun(3) rifle(2) rocket(%rocket) melee(2))
)

; assistant_mgun_smg_4: level 4 assistant, assist skill mgun, own weapon smg (both 4)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_smg_4" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_smg_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("breed_skills" pistol(4) smg(4) mgun(4) rifle(3) rocket(%rocket) melee(3))
)

; assistant_mgun_smg_5: level 5 assistant, assist skill mgun, own weapon smg (both 5)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_smg_5" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_smg_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("breed_skills" pistol(4) smg(5) mgun(5) rifle(3) rocket(%rocket) melee(4))
)

; assistant_mgun_smg_6: level 6 assistant, assist skill mgun, own weapon smg (both 6)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_smg_6" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_smg_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("breed_skills" pistol(5) smg(6) mgun(6) rifle(5) rocket(%rocket) melee(4))
)

; assistant_mgun_smg_7: level 7 assistant, assist skill mgun, own weapon smg (both 7)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_mgun_smg_7" rocket(1) body(line) sight(soldier))
(define "assistant_mgun_smg_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("breed_skills" pistol(6) smg(7) mgun(7) rifle(6) rocket(%rocket) melee(5))
)

; assistant_rifle_smg_1: level 1 assistant, assist skill rifle, own weapon smg (both 1)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_rifle_smg_1" rocket(1) body(line) sight(soldier))
(define "assistant_rifle_smg_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; assistant_rifle_smg_2: level 2 assistant, assist skill rifle, own weapon smg (both 2)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_rifle_smg_2" rocket(1) body(line) sight(soldier))
(define "assistant_rifle_smg_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("breed_skills" pistol(1) smg(2) mgun(1) rifle(2) rocket(%rocket) melee(2))
)

; assistant_rifle_smg_3: level 3 assistant, assist skill rifle, own weapon smg (both 3)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_rifle_smg_3" rocket(1) body(line) sight(soldier))
(define "assistant_rifle_smg_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("breed_skills" pistol(2) smg(3) mgun(2) rifle(3) rocket(%rocket) melee(2))
)

; assistant_rifle_smg_4: level 4 assistant, assist skill rifle, own weapon smg (both 4)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_rifle_smg_4" rocket(1) body(line) sight(soldier))
(define "assistant_rifle_smg_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("breed_skills" pistol(4) smg(4) mgun(2) rifle(4) rocket(%rocket) melee(3))
)

; assistant_rifle_smg_5: level 5 assistant, assist skill rifle, own weapon smg (both 5)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_rifle_smg_5" rocket(1) body(line) sight(soldier))
(define "assistant_rifle_smg_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("breed_skills" pistol(4) smg(5) mgun(3) rifle(5) rocket(%rocket) melee(4))
)

; assistant_rifle_smg_6: level 6 assistant, assist skill rifle, own weapon smg (both 6)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_rifle_smg_6" rocket(1) body(line) sight(soldier))
(define "assistant_rifle_smg_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("breed_skills" pistol(5) smg(6) mgun(5) rifle(6) rocket(%rocket) melee(4))
)

; assistant_rifle_smg_7: level 7 assistant, assist skill rifle, own weapon smg (both 7)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_rifle_smg_7" rocket(1) body(line) sight(soldier))
(define "assistant_rifle_smg_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("breed_skills" pistol(6) smg(7) mgun(6) rifle(7) rocket(%rocket) melee(5))
)

; assistant_smg_rifle_1: level 1 assistant, assist skill smg, own weapon rifle (both 1)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_smg_rifle_1" rocket(1) body(line) sight(soldier))
(define "assistant_smg_rifle_1"
	("body_level_1_%body" sight(%sight))
	("drive_level_1")
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(%rocket) melee(2))
)

; assistant_smg_rifle_2: level 2 assistant, assist skill smg, own weapon rifle (both 2)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_smg_rifle_2" rocket(1) body(line) sight(soldier))
(define "assistant_smg_rifle_2"
	("body_level_2_%body" sight(%sight))
	("drive_level_2")
	("breed_skills" pistol(2) smg(2) mgun(1) rifle(2) rocket(%rocket) melee(2))
)

; assistant_smg_rifle_3: level 3 assistant, assist skill smg, own weapon rifle (both 3)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_smg_rifle_3" rocket(1) body(line) sight(soldier))
(define "assistant_smg_rifle_3"
	("body_level_3_%body" sight(%sight))
	("drive_level_3")
	("breed_skills" pistol(2) smg(3) mgun(2) rifle(3) rocket(%rocket) melee(3))
)

; assistant_smg_rifle_4: level 4 assistant, assist skill smg, own weapon rifle (both 4)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_smg_rifle_4" rocket(1) body(line) sight(soldier))
(define "assistant_smg_rifle_4"
	("body_level_4_%body" sight(%sight))
	("drive_level_4")
	("breed_skills" pistol(4) smg(4) mgun(2) rifle(4) rocket(%rocket) melee(4))
)

; assistant_smg_rifle_5: level 5 assistant, assist skill smg, own weapon rifle (both 5)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_smg_rifle_5" rocket(1) body(line) sight(soldier))
(define "assistant_smg_rifle_5"
	("body_level_5_%body" sight(%sight))
	("drive_level_5")
	("breed_skills" pistol(4) smg(5) mgun(3) rifle(5) rocket(%rocket) melee(5))
)

; assistant_smg_rifle_6: level 6 assistant, assist skill smg, own weapon rifle (both 6)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_smg_rifle_6" rocket(1) body(line) sight(soldier))
(define "assistant_smg_rifle_6"
	("body_level_6_%body" sight(%sight))
	("drive_level_6")
	("breed_skills" pistol(5) smg(6) mgun(5) rifle(6) rocket(%rocket) melee(5))
)

; assistant_smg_rifle_7: level 7 assistant, assist skill smg, own weapon rifle (both 7)
;   rocket - rocketlauncher skill level number
;   body - line or hardy (health row)
;   sight - soldier, officer or sniper
;   e.g. ("assistant_smg_rifle_7" rocket(1) body(line) sight(soldier))
(define "assistant_smg_rifle_7"
	("body_level_7_%body" sight(%sight))
	("drive_level_7")
	("breed_skills" pistol(6) smg(7) mgun(6) rifle(7) rocket(%rocket) melee(6))
)

; ---- charge troops (Japanese kamikaze, lunge mine, AT stick men, banzai chargers): ("soldier_charge_<level>" speed(N))
;   speed - movement speed: 0.95 for banzai chargers, 1.1 for kamikaze, lunge mine and AT stick men (who also have stealth)
;   health = the Japan (hardy) row + 150%, stamina 200%, stamina regeneration 125%;
;   every weapon skill = the level, melee = level + 3 (7 at most), rocket 1; crew skills of the level.
;   level  health  pistol smg mgun rifle melee
;   1      300%    1 1 1 1 4
;   2      350%    2 2 2 2 5
;   3      350%    3 3 3 3 6
;   4      350%    4 4 4 4 7
;   5      450%    5 5 5 5 7
;   6      550%    6 6 6 6 7
;   7      600%    7 7 7 7 7

(define "body_level_1_charge"
	("breed_body" health(300%) regen_health(100%) stamina(200%) regen_stamina(125%) vision("mp_soldier") speed(%speed))
)

; soldier_charge_1: level 1 charge soldier
;   speed - movement speed
;   e.g. ("soldier_charge_1" speed(0.95))
(define "soldier_charge_1"
	("body_level_1_charge" speed(%speed))
	("drive_level_1")
	("breed_skills" pistol(1) smg(1) mgun(1) rifle(1) rocket(1) melee(4))
)

(define "body_level_2_charge"
	("breed_body" health(350%) regen_health(100%) stamina(200%) regen_stamina(125%) vision("mp_soldier") speed(%speed))
)

; soldier_charge_2: level 2 charge soldier
;   speed - movement speed
;   e.g. ("soldier_charge_2" speed(0.95))
(define "soldier_charge_2"
	("body_level_2_charge" speed(%speed))
	("drive_level_2")
	("breed_skills" pistol(2) smg(2) mgun(2) rifle(2) rocket(1) melee(5))
)

(define "body_level_3_charge"
	("breed_body" health(350%) regen_health(100%) stamina(200%) regen_stamina(125%) vision("mp_soldier") speed(%speed))
)

; soldier_charge_3: level 3 charge soldier
;   speed - movement speed
;   e.g. ("soldier_charge_3" speed(0.95))
(define "soldier_charge_3"
	("body_level_3_charge" speed(%speed))
	("drive_level_3")
	("breed_skills" pistol(3) smg(3) mgun(3) rifle(3) rocket(1) melee(6))
)

(define "body_level_4_charge"
	("breed_body" health(350%) regen_health(100%) stamina(200%) regen_stamina(125%) vision("mp_soldier") speed(%speed))
)

; soldier_charge_4: level 4 charge soldier
;   speed - movement speed
;   e.g. ("soldier_charge_4" speed(0.95))
(define "soldier_charge_4"
	("body_level_4_charge" speed(%speed))
	("drive_level_4")
	("breed_skills" pistol(4) smg(4) mgun(4) rifle(4) rocket(1) melee(7))
)

(define "body_level_5_charge"
	("breed_body" health(450%) regen_health(100%) stamina(200%) regen_stamina(125%) vision("mp_soldier") speed(%speed))
)

; soldier_charge_5: level 5 charge soldier
;   speed - movement speed
;   e.g. ("soldier_charge_5" speed(0.95))
(define "soldier_charge_5"
	("body_level_5_charge" speed(%speed))
	("drive_level_5")
	("breed_skills" pistol(5) smg(5) mgun(5) rifle(5) rocket(1) melee(7))
)

(define "body_level_6_charge"
	("breed_body" health(550%) regen_health(100%) stamina(200%) regen_stamina(125%) vision("mp_soldier") speed(%speed))
)

; soldier_charge_6: level 6 charge soldier
;   speed - movement speed
;   e.g. ("soldier_charge_6" speed(0.95))
(define "soldier_charge_6"
	("body_level_6_charge" speed(%speed))
	("drive_level_6")
	("breed_skills" pistol(6) smg(6) mgun(6) rifle(6) rocket(1) melee(7))
)

(define "body_level_7_charge"
	("breed_body" health(600%) regen_health(100%) stamina(200%) regen_stamina(125%) vision("mp_soldier") speed(%speed))
)

; soldier_charge_7: level 7 charge soldier
;   speed - movement speed
;   e.g. ("soldier_charge_7" speed(0.95))
(define "soldier_charge_7"
	("body_level_7_charge" speed(%speed))
	("drive_level_7")
	("breed_skills" pistol(7) smg(7) mgun(7) rifle(7) rocket(1) melee(7))
)

; ---- tank crews and vehicle supporters: their own ladder (the only soldiers with notable crew skills)
;   A breed writes ("crew_<grade>" body(<tier>_<row>) sight(soldier|officer)) or ("support_<grade>" body(<tier>_<row>) sight(soldier)).
;   crew grade: plain crewman 1, veteran 2, elite 3; the tank commander is one grade above his crew (2, 3, 4).
;   support grade: plain 1, veteran or elite 2. Rocket skill is 1 for all of them.
;   2027-01-01, close combat: melee 3 for grade 1 and 2, 4 above (was 4 for all): one less than infantry. Support 2 has 4.
;   body = <tier>_<row>: tier normal, vet or elite gives the health and stamina of infantry level 3, 5 or 7; row line or hardy (SS, Japan).
;     e.g. ("crew_3" body(vet_line) sight(soldier)) is a veteran tank commander, ("crew_3" body(elite_hardy) sight(soldier)) an elite SS crewman.
;   tier     health line / hardy  stamina   speed crew / support
;   normal   150% / 200%         100%      0.8 / 0.9
;   vet      200% / 300%         150%      0.8 / 0.9
;   elite    400% / 450%         200%      0.8 / 0.9
;   grade      tank  vehicle  cannon  pistol smg mgun rifle melee  tank gun
;   crew 1     1     1        0.9     4 4 2 3 3          2
;   crew 2     1.1   1        0.95    4 4 4 3 3          4
;   crew 3     1.15  1.15     1       5 5 5 3 4          7
;   crew 4     1.2   1.2      1.1     5 5 6 3 4          10
;   support 1  0.85  1        1       2 2 4 2 3          4
;   support 2  1     1        1       3 3 5 3 4          8

(define "body_crew_normal_line"
	("breed_body" health(150%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.8))
)

(define "body_crew_normal_hardy"
	("breed_body" health(200%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.8))
)

(define "body_crew_vet_line"
	("breed_body" health(200%) regen_health(100%) stamina(150%) regen_stamina(100%) vision("mp_%sight") speed(0.8))
)

(define "body_crew_vet_hardy"
	("breed_body" health(300%) regen_health(100%) stamina(150%) regen_stamina(100%) vision("mp_%sight") speed(0.8))
)

(define "body_crew_elite_line"
	("breed_body" health(400%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.8))
)

(define "body_crew_elite_hardy"
	("breed_body" health(450%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.8))
)

(define "body_support_normal_line"
	("breed_body" health(150%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

(define "body_support_normal_hardy"
	("breed_body" health(200%) regen_health(100%) stamina(100%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

(define "body_support_vet_line"
	("breed_body" health(200%) regen_health(100%) stamina(150%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

(define "body_support_vet_hardy"
	("breed_body" health(300%) regen_health(100%) stamina(150%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

(define "body_support_elite_line"
	("breed_body" health(400%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

(define "body_support_elite_hardy"
	("breed_body" health(450%) regen_health(100%) stamina(200%) regen_stamina(100%) vision("mp_%sight") speed(0.9))
)

(define "drive_crew_1"
	("breed_drive" tank(1) vehicle(1) cannon(0.9))
)

(define "skills_crew_1"
	("breed_skills" pistol(4) smg(4) mgun(2) rifle(3) rocket(1) melee(3))
	{"tankgun" lvl_2}
)

; crew_1: grade 1 tank crewman
;   body - <tier>_<row>, e.g. normal_line, vet_hardy
;   sight - soldier or officer
;   e.g. ("crew_1" body(normal_line) sight(soldier))
(define "crew_1"
	("body_crew_%body" sight(%sight))
	("drive_crew_1")
	("skills_crew_1")
)

(define "drive_crew_2"
	("breed_drive" tank(1.1) vehicle(1) cannon(0.95))
)

(define "skills_crew_2"
	("breed_skills" pistol(4) smg(4) mgun(4) rifle(3) rocket(1) melee(3))
	{"tankgun" lvl_4}
)

; crew_2: grade 2 tank crewman
;   body - <tier>_<row>, e.g. normal_line, vet_hardy
;   sight - soldier or officer
;   e.g. ("crew_2" body(normal_line) sight(soldier))
(define "crew_2"
	("body_crew_%body" sight(%sight))
	("drive_crew_2")
	("skills_crew_2")
)

(define "drive_crew_3"
	("breed_drive" tank(1.15) vehicle(1.15) cannon(1))
)

(define "skills_crew_3"
	("breed_skills" pistol(5) smg(5) mgun(5) rifle(3) rocket(1) melee(4))
	{"tankgun" lvl_7}
)

; crew_3: grade 3 tank crewman
;   body - <tier>_<row>, e.g. normal_line, vet_hardy
;   sight - soldier or officer
;   e.g. ("crew_3" body(normal_line) sight(soldier))
(define "crew_3"
	("body_crew_%body" sight(%sight))
	("drive_crew_3")
	("skills_crew_3")
)

(define "drive_crew_4"
	("breed_drive" tank(1.2) vehicle(1.2) cannon(1.1))
)

(define "skills_crew_4"
	("breed_skills" pistol(5) smg(5) mgun(6) rifle(3) rocket(1) melee(4))
	{"tankgun" lvl_10}
)

; crew_4: grade 4 tank crewman
;   body - <tier>_<row>, e.g. normal_line, vet_hardy
;   sight - soldier or officer
;   e.g. ("crew_4" body(normal_line) sight(soldier))
(define "crew_4"
	("body_crew_%body" sight(%sight))
	("drive_crew_4")
	("skills_crew_4")
)

(define "drive_support_1"
	("breed_drive" tank(0.85) vehicle(1) cannon(1))
)

(define "skills_support_1"
	("breed_skills" pistol(2) smg(2) mgun(4) rifle(2) rocket(1) melee(3))
	{"tankgun" lvl_4}
)

; support_1: grade 1 vehicle supporter
;   body - <tier>_<row>, e.g. normal_line, vet_hardy
;   sight - soldier or officer
;   e.g. ("support_1" body(normal_line) sight(soldier))
(define "support_1"
	("body_support_%body" sight(%sight))
	("drive_support_1")
	("skills_support_1")
)

(define "drive_support_2"
	("breed_drive" tank(1) vehicle(1) cannon(1))
)

(define "skills_support_2"
	("breed_skills" pistol(3) smg(3) mgun(5) rifle(3) rocket(1) melee(4))
	{"tankgun" lvl_8}
)

; support_2: grade 2 vehicle supporter
;   body - <tier>_<row>, e.g. normal_line, vet_hardy
;   sight - soldier or officer
;   e.g. ("support_2" body(normal_line) sight(soldier))
(define "support_2"
	("body_support_%body" sight(%sight))
	("drive_support_2")
	("skills_support_2")
)
