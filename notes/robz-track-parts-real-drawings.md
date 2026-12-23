# Track hit shapes: parts set from real drawings and photos

Written 2026-12-22. Built, not run in the game [T], not committed. Owner: "Look at real technical diagrams to place the track components
right you keep missing the upper rollers and other pieces on some units", "Then that should be in the hitbox".

## Summary

- The track hit shapes were cut from the models. Parts the models do not draw, or draw wrong, were missing. They are solid now; the
  real gaps stay open.
- After a full rebuild the list has 528 track sides; 526 have a shape from the generator. 244 of them (122 models) carry parts from
  drawings. 524 are in the mod files: mk4.mdl has a shape in the list, but its file still holds the plain box.
- Offline ray check: 0 wrong first hits. Only computed rays, not the game.
- Thin plate check (a plate of 1 mm or less is met first where the old track was): 53 models now, 56 before. Mostly wheel volumes, no
  mantlet dummy plate.
- In reality without return rollers, so nothing was added: Crusader, Cromwell, Challenger, Tetrarch, the T-34 family (no
  source is recorded in the lists for these).
- su76.mdl (both sides) keeps its old solid box: it has no drawn track mesh. su76.mdl and mk4.mdl are used by no unit.
- Old shapes: E:/arsenal-tmp/robzplan/work/tracks2/before4. Lists with the exact positions: E:/arsenal-tmp/robzplan/work/tracks2/parts.

British tanks other than the Churchill: Matilda II (skid rail, brackets, springs, jockey wheel), Centurion (fifth return roller) and
Valentine (coil springs, big-wheel arms) are in, rows 55 to 57.

## What was added or cut

The numbers point to the sources below.

### Churchill (British)

| no. | models                                   | the real running gear                                                                   | added or cut in the hit shape                        |
|-----|------------------------------------------|-----------------------------------------------------------------------------------------|------------------------------------------------------|
| 1   | mkiv, churchill_avre, churchill_mk_v_cs, | 11 small sprung wheels a side, no return rollers; the top run slides on two steel rails | rail from idler to sprocket, three uprights in front |
|     | churchill_mk_ix, churchill_kangaroo      |                                                                                         |                                                      |
| 2   | churchill_mk_vii, churchill_crocodile    | the same, rail ends a little behind the idler, no tall uprights                         | rail                                                 |

### Other British tanks

| no. | models            | the real running gear                                                     | added or cut in the hit shape               |
|-----|-------------------|---------------------------------------------------------------------------|---------------------------------------------|
| 55  | mk2a (Matilda II) | 5 double bogies on bell cranks with lying springs, jockey wheel behind    | skid rail, three upright brackets, springs, |
|     |                   | the idler, three upright brackets; the top run slides on skid rails       | jockey wheel                                |
| 56  | centurion         | three two-wheel bogies; four double return rollers and a single fifth one | fifth return roller                         |
|     |                   | between the last bogie and the sprocket (Mk 1 of 1945)                    |                                             |
| 57  | mk3 (Valentine)   | two 3-wheel bogies, the big wheel outermost on an arm, a thick coil       | two coil springs and two big-wheel arms     |
|     |                   | spring to the small wheels; 3 return rollers                              | a side                                      |

### German light tanks and tractors

| no. | models                      | the real running gear                                 | added or cut in the hit shape                   |
|-----|-----------------------------|-------------------------------------------------------|-------------------------------------------------|
| 3   | pz1                         | 3 return rollers, coil spring over the first wheel    | 3 whole rollers, spring                         |
| 4   | pz1b                        | 4 return rollers, shock absorber over the first wheel | 4 whole rollers, shock absorber                 |
| 5   | pz2f                        | 4 return rollers                                      | 4 whole rollers                                 |
| 6   | wespe                       | 3 return rollers                                      | 3 whole rollers                                 |
| 7   | marder_3h, pz38t            | 2 return rollers                                      | 2 whole rollers                                 |
| 8   | grille, marder_2            | Ausf M chassis, 1 return roller                       | 1 whole roller                                  |
| 9   | sdkfz138_1                  | Ausf M chassis, 1 return roller                       | 1 whole roller                                  |
| 10  | hetzer (folder hetzer_ger2) | 1 return roller between the wheel pairs               | 1 whole roller                                  |
| 11  | k50                         | 1 return roller on a post                             | 1 whole roller                                  |
| 12  | hetzer (folder hetzer)      | one leaf spring per wheel pair; 1 or 2 return rollers | 2 leaf springs; the 2 drawn rollers stay (open) |

Checked, nothing to add: Sd.Kfz. 250, 251, 7, 8, Borgward B IV, Maultier, Steyr RSO, Somua, Karl, Luchs.

### German tanks

| no. | models           | the real running gear                                                  | added or cut in the hit shape                      |
|-----|------------------|------------------------------------------------------------------------|----------------------------------------------------|
| 13  | stug3            | 3 return rollers, 2 tall shock absorbers, bump stop at every arm       | 2 shock absorbers, 6 bump stops                    |
| 14  | stug3g, stuh42   | as Pz III J-N, open 8-spoke idler                                      | 6 bump stops; 8 openings cut in the idler          |
| 15  | nashorn          | Pz IV gear on a longer hull, 4 round return rollers, open spoked idler | openings cut around the 4 rollers and in the idler |
| 16  | elefant          | 3 wheel pairs, each with a lengthwise torsion bar tube                 | 3 tubes                                            |
| 17  | pz5d, pz5a, pz5g | one small return roller behind the sprocket                            | 1 small roller (ESTIMATE, no drawing found)        |
| 18  | jagdpanther      | one small return roller behind the sprocket                            | 1 small roller (ESTIMATE, no drawing found)        |

Checked, nothing to add: Panzer IV family, Hummel, Jagdpanzer IV, Panzer III family (Pz III, StuG III F, sIG 33B), Tiger I, Sturmtiger, Tiger II, Jagdtiger.

### Japan, Italy, Hungary

| no. | models                                      | the real running gear                                                        | added or cut in the hit shape                                    |
|-----|---------------------------------------------|------------------------------------------------------------------------------|------------------------------------------------------------------|
| 19  | chi-ha57, ho-ni1, ho-ni2, ho-ro, chi-ha120, | 3 return rollers, the middle one small; spring tube with rods                | middle roller, spring tube                                       |
|     | chi-ha47                                    |                                                                              |                                                                  |
| 20  | ho-ni_3                                     | 3 return rollers, spring tube with rods                                      | 3 rollers, spring tube, two bogie cranks                         |
| 21  | chi-he, chi-nu, ho-i                        | two middle bogies on bell cranks, end wheels on own cranks, 3 return rollers | 3 rollers, bogie pivots, cranks and arms (arms ESTIMATE, by eye) |
| 22  | chi-ri, ho-ri                               | two spring tubes with bell cranks, 3 return rollers; Ho-Ri was only planned  | 3 whole rollers, 4 bell cranks a side                            |
| 23  | ha-go, ke-nu                                | two bogies, 2 return rollers, spring tube between                            | 2 rollers, spring tube, bogie cranks                             |
| 24  | l335, l335c, l35lf                          | no return rollers; the top run slides on a wooden rail                       | rail                                                             |
| 25  | nimrod                                      | swing arms with a narrow bump stop each, 3 return rollers, no wide plates    | 5 wide plates cut away; wheels, arms, bump stops, 3 rollers      |
| 26  | m1139                                       | 3 return rollers; the frame by the middle roller is a crew step              | crew step cut away, middle roller whole                          |
| 27  | m7518, m15_contraereo                       | 3 return rollers; the frame by the middle roller is a crew step              | crew step cut away, middle roller whole                          |
| 28  | turan1, turan1_44, turan2, turan3,          | a long girder joins the tops of the two bogies                               | girder                                                           |
|     | turan3_vet, zrinyi1, zrinyi2                |                                                                              |                                                                  |
| 29  | ss-d                                        | 2 return rollers, struts to the hull                                         | 2 rollers set new, 2 filled places cut away                      |
| 30  | ha-to                                       | 7 road wheels, 3 return rollers                                              | 3 whole rollers                                                  |

### Soviet Union

| no. | models                                  | the real running gear                                        | added or cut in the hit shape             |
|-----|-----------------------------------------|--------------------------------------------------------------|-------------------------------------------|
| 31  | 203b4, 280br5                           | deep riveted side beam, 2 return rollers                     | beam, 2 rollers                           |
| 32  | t20, zis30                              | 2 return rollers, one above each bogie                       | 2 whole rollers                           |
| 33  | kv-1_1940, kv-1_1941, kv-1_1942, kv-1s, | 3 return rollers, bump stop block above each wheel           | 6 bump stops                              |
|     | kv-8_1941, su152                        |                                                              |                                           |
| 34  | is1                                     | bump stop block above each wheel, tension screw at the idler | 6 bump stops, 1 part at the idler         |
| 35  | t60, bm_8_24                            | 3 return rollers                                             | 3 whole rollers                           |
| 36  | tacam_t60                               | T-60 chassis, 3 return rollers                               | 3 whole rollers                           |
| 37  | t70                                     | 3 return rollers, about 0.54 of the road wheel               | 3 whole rollers                           |
| 38  | su76m                                   | 3 return rollers, about 0.54 of the road wheel               | 3 whole rollers                           |
| 39  | zsu37                                   | SU-76M chassis, 3 return rollers                             | 3 whole rollers                           |
| 40  | bt7a                                    | Christie gear, no return rollers                             | 2 filled places between the wheels opened |

### United States

| no. | models                                  | the real running gear                                               | added or cut in the hit shape                                    |
|-----|-----------------------------------------|---------------------------------------------------------------------|------------------------------------------------------------------|
| 41  | m4, m4a1, m4a1_76w, m4a2_76, skink      | VVSS bogies, a steel track skid on top of each                      | 3 skids                                                          |
| 42  | m36b1, m4a3_75, m4a3c, m4a3e2_jumbo,    | the same                                                            | 3 skids                                                          |
|     | m4a3e2_jumbo_76                         |                                                                     |                                                                  |
| 43  | m3grant                                 | M3 medium with the later bogie, skid on each                        | 3 skids                                                          |
| 44  | achilles, m10wolverine, m36             | VVSS, skid on each bogie                                            | 3 skids                                                          |
| 45  | m12_gmc                                 | VVSS, skid on each bogie                                            | 3 skids                                                          |
| 46  | m4a4, m4a4_firefly, m4a4_firefly_tulip, | VVSS, skid on each bogie                                            | 3 skids                                                          |
|     | m4a4_tulip                              |                                                                     |                                                                  |
| 47  | m4a3m                                   | VVSS; the model sinks its rollers into the track                    | 3 skids, 3 rollers set lower                                     |
| 48  | m16, m15, m3, m5, t15, t19, t48, m3_eng | 1 bogie, one return roller in a fork on a solid bracket             | bogie bracket                                                    |
| 49  | m2, m2_2, m4                            | the same                                                            | bogie bracket                                                    |
| 50  | m3stuartus                              | 2 bogies, skid on each, 3 return rollers on the hull                | 2 skids                                                          |
| 51  | m5a1                                    | the same                                                            | 2 skids                                                          |
| 52  | m8                                      | the same                                                            | 2 skids                                                          |
| 53  | lvt4                                    | 2 return rollers on brackets on the pontoon, idler on a sliding arm | 2 rollers with brackets, idler arm; gap under the pontoon opened |
| 54  | grant_m3                                | return rollers on top of the bogies                                 | 1 filled place near the rear end opened                          |

Checked, nothing to add: HVSS Shermans, M26, M18, M24, M19, M7.

## Estimates and open points

- Panther and Jagdpanther: the small roller behind the sprocket is described in text, but no drawing was found. Its place is an estimate.
- Hetzer: sources differ on 1 or 2 return rollers. Row 10 (hetzer_ger2) has 1, row 12 (the first model) keeps the 2 it draws.
- Jagdpanzer IV L/48: 4 return rollers at first, 3 from about September 1944. The model draws 3; not changed.
- Sd.Kfz. 8: no source found; taken to be like the other German half-tracks, no return rollers.
- Chi-He, Chi-Nu, Ho-I: the model does not draw the arms. They were placed by eye.
- Ho-Ri: never built, only a wooden model; the Chi-Ri chassis was used.
- Chi-Ri and Ho-Ri: the outline of the bell cranks is copied from the pattern of ho-ri_1.
- Toldi: the shape has a square corner at the top rear.
- M12, sdkfz250_1 and sdkfz250_11: the outline is 5 to 10 cm high on purpose.
- t26.mdl is used by no def.

## Sources

- 1: https://commons.wikimedia.org/wiki/File:A22C_Churchill_MkIII*_-T31831-_(49041494793).jpg
  https://commons.wikimedia.org/wiki/File:A22C_Churchill_MkIII*_-T31831-_(49910036091).jpg
  https://commons.wikimedia.org/wiki/File:Track_Tensioner_on_a_Churchill_Tank.jpg
  https://www.onthewaymodels.com/reviews/Italeri/DCarli_Italeri_7019_preview.htm
- 2: https://commons.wikimedia.org/wiki/File:ChurchillTank-Hill112-02.jpg
- 3: https://commons.wikimedia.org/wiki/File:Panzer_I_b.svg
  https://commons.wikimedia.org/wiki/File:Chinese_Panzer_I_Ausf_A_tanks_on_display_in_Tokyo_1939.jpg
- 4: https://tank-afv.com/ww2/germany/Light_Tanks/Panzer-I/Pzkpfw-1B_spain1937.png
- 5: https://commons.wikimedia.org/wiki/File:Panzer_II_Ausf_F_(SdKfz_121)_(23529153142).jpg
- 6: https://commons.wikimedia.org/wiki/File:Wespe_Saumur_1.JPG
- 7: https://commons.wikimedia.org/wiki/File:Panzer_38(t),_museum_in_Togliatti,_Russia-3.JPG
  https://commons.wikimedia.org/wiki/File:Grille_Ausf._H.jpg
- 8: https://commons.wikimedia.org/wiki/File:Marder_III_Ausf%C3%BChrung_M_in_the_Great_Patriotic_War_Museum_5-jun-2014_Side.jpg
- 9: https://commons.wikimedia.org/wiki/File:Marder_III_Ausf%C3%BChrung_M_in_the_Great_Patriotic_War_Museum_5-jun-2014_Side.jpg
- 10: https://tank-afv.com/ww2/germany/Jagdpanzer-38_Hetzer.php
- 11: https://www.elriwa.de/Artitec-387.400-Hanomag-K50-Kettenschlepper/A254747
- 12: https://tank-afv.com/ww2/germany/Jagdpanzer-38_Hetzer.php
  https://commons.wikimedia.org/wiki/File:Marder_III_Ausf%C3%BChrung_M_in_the_Great_Patriotic_War_Museum_5-jun-2014_Side.jpg
- 13: https://upload.wikimedia.org/wikipedia/commons/3/31/Panzer_III_LW.svg
  https://upload.wikimedia.org/wikipedia/commons/9/94/D._963-9%2C_Sturmgesch%C3%BCtz_III_Ausf%C3%BChrung_E.png
- 14: https://upload.wikimedia.org/wikipedia/commons/3/31/Panzer_III_LW.svg
  https://upload.wikimedia.org/wikipedia/commons/4/4d/StuG-III-latrun-2.jpg
- 15: https://upload.wikimedia.org/wikipedia/commons/0/0c/D._601%2B%2C_8%2C8_cm_Panzerj%C3%A4ger_43-1_%28L-71%29_Hornisse_%28Sd._Kfz._164%29.png
  https://upload.wikimedia.org/wikipedia/commons/7/7b/SdKfz_165_Hummel%2C_Mus%C3%A9e_des_Blind%C3%A9s%2C_France%2C_pic-2.JPG
- 16: https://upload.wikimedia.org/wikipedia/commons/d/d4/Elefant_USAOM-02.jpg
  https://www.tankarchives.com/2017/04/porsche-suspension.html
- 17: https://warhistory.org/2020/07/31/pz-kw-v-panther-ausf-d-sd-kfz-171/
  https://www.rctankwarfare.co.uk/forums/viewtopic.php?p=374385
- 18: https://warhistory.org/2020/07/31/pz-kw-v-panther-ausf-d-sd-kfz-171/
- 19: https://commons.wikimedia.org/wiki/File:Type_97_Chi-Ha_in_the_Great_Patriotic_War_Museum_5-jun-2014.jpg
  https://commons.wikimedia.org/wiki/File:Japanese_Type_3_Chi-Nu_tank_2.jpg
- 20: https://commons.wikimedia.org/wiki/File:Type_97_Chi-Ha_in_the_Great_Patriotic_War_Museum_5-jun-2014.jpg
  https://commons.wikimedia.org/wiki/File:Japanese_Type_3_Chi-Nu_tank_2.jpg
- 21: https://commons.wikimedia.org/wiki/File:Japanese_Type_3_Chi-Nu_tank_2.jpg
  https://commons.wikimedia.org/wiki/File:Isshikityusensya.jpg
- 22: https://commons.wikimedia.org/wiki/File:Chi-Ri.JPG
  https://commons.wikimedia.org/wiki/File:Chi-Ri_rear-side_angle_view.jpg
- 23: https://commons.wikimedia.org/wiki/File:Type_4_Ke-Nu_-_Victory_Park,_Moscow_(38817720251).jpg
- 24: https://commons.wikimedia.org/wiki/File:Fiat_Ansaldo-L35_Zagreb_TeslaMus_20220617_3.jpg
  https://commons.wikimedia.org/wiki/File:L3-35_Carro_Veloce.jpg
  https://en.wikipedia.org/wiki/L3/35
- 25: https://commons.wikimedia.org/wiki/File:40M_Nimr%C3%B3d_%E2%80%93_Hungarian_Anti-Aircraft_tank_(23946899598).jpg
  https://commons.wikimedia.org/wiki/File:Finnish_AA_tank_(cropped).jpg
- 26: https://commons.wikimedia.org/wiki/File:Captured_Italian_tanks_005042.jpg
  https://commons.wikimedia.org/wiki/File:Semovente_M42.Saumur.0008fefh.jpg
- 27: https://commons.wikimedia.org/wiki/File:Captured_Italian_tanks_005042.jpg
  https://commons.wikimedia.org/wiki/File:Semovente_M42.Saumur.0008fefh.jpg
- 28: https://en.wikipedia.org/wiki/40M_Tur%C3%A1n_I
- 29: https://commons.wikimedia.org/wiki/File:Japanese_armor_surrendered_to_the_Americans_at_Tianjin.JPG
  https://commons.wikimedia.org/wiki/File:Soukou_Sagyou_Ki_closeup.jpg
- 30: https://commons.wikimedia.org/wiki/File:Typ_4_300mm_moerser_spg_Ha-To.jpg
  https://commons.wikimedia.org/wiki/File:Type_4_Ha-To.jpg
  https://tank-afv.com/ww2/jap/Type_4_Ha-To.php
- 31: https://the-blueprints.com/blueprints/weapons/artillery-and-cannons/34044/view/b-4_m1931_203mm_howitzer_ussr
  https://commons.wikimedia.org/wiki/File:Belarus-Minsk-Museum_of_GPW_Exhibition-2_(cropped).jpg
- 32: https://commons.wikimedia.org/wiki/File:T-20_Komsomolets_1.jpg
  https://commons.wikimedia.org/wiki/File:STZ_Komsomolets_Artillery_Tractor_(Mick_Bell).png
- 33: https://commons.wikimedia.org/wiki/File:Kv1_m1942_parola_1.jpg
  https://commons.wikimedia.org/wiki/File:KV-85_(Kirovsky_wall).JPG
- 34: https://commons.wikimedia.org/wiki/File:IS-2_tank_Krakow.jpg
  https://commons.wikimedia.org/wiki/File:Soviet_IS.2_tank,_Land_Warfare_Hall,_Imperial_War_Museum,_Duxford._(30987498776).jpg
- 35: https://commons.wikimedia.org/wiki/File:T-60_1.jpg
  https://commons.wikimedia.org/wiki/File:T-60_2.jpg
- 36: https://commons.wikimedia.org/wiki/File:TACAM_T-60.jpg
  https://commons.wikimedia.org/wiki/File:T-60_2.jpg
- 37: https://commons.wikimedia.org/wiki/File:T-70,_technical_museum,_Togliatti-1.jpg
  https://commons.wikimedia.org/wiki/File:Zsu_37_4.jpg
- 38: https://commons.wikimedia.org/wiki/File:SU76FerdinandMuseum.jpg
  https://commons.wikimedia.org/wiki/File:Zsu_37_4.jpg
- 39: https://commons.wikimedia.org/wiki/File:Zsu_37_4.jpg
- 40: model geometry: the line is the lower edge of the hull body
- 41: https://www.theshermantank.com/wp-content/uploads/VVS-boggie-assembly-7520794.jpg
  https://www.theshermantank.com/wp-content/uploads/VVSS-bogie-unit-1.png
  http://the.shadock.free.fr/sherman_minutia/suspension/vvss_suspension.html
- 42: https://www.theshermantank.com/wp-content/uploads/VVS-boggie-assembly-7520794.jpg
  https://www.theshermantank.com/wp-content/uploads/VVSS-bogie-unit-1.png
  http://the.shadock.free.fr/sherman_minutia/suspension/vvss_suspension.html
- 43: http://the.shadock.free.fr/sherman_minutia/suspension/../manufacturer/m3grant/m3grant.html
  https://www.theshermantank.com/wp-content/uploads/VVS-boggie-assembly-7520794.jpg
  https://www.theshermantank.com/wp-content/uploads/VVSS-bogie-unit-1.png
  http://the.shadock.free.fr/sherman_minutia/suspension/vvss_suspension.html
- 44: https://afvdatabase.com/usa/3ingmcm10.html
  https://afvdatabase.com/usa/90mmgmcm36.html
  https://www.theshermantank.com/wp-content/uploads/VVS-boggie-assembly-7520794.jpg
  https://www.theshermantank.com/wp-content/uploads/VVSS-bogie-unit-1.png
  http://the.shadock.free.fr/sherman_minutia/suspension/vvss_suspension.html
- 45: https://afvdatabase.com/usa/pics/155mmgmcm12/m12side.jpg
  https://www.theshermantank.com/wp-content/uploads/VVS-boggie-assembly-7520794.jpg
  https://www.theshermantank.com/wp-content/uploads/VVSS-bogie-unit-1.png
  http://the.shadock.free.fr/sherman_minutia/suspension/vvss_suspension.html
- 46: https://www.theshermantank.com/wp-content/uploads/VVS-boggie-assembly-7520794.jpg
  https://www.theshermantank.com/wp-content/uploads/VVSS-bogie-unit-1.png
  http://the.shadock.free.fr/sherman_minutia/suspension/vvss_suspension.html
- 47: https://www.theshermantank.com/wp-content/uploads/VVS-boggie-assembly-7520794.jpg
  https://www.theshermantank.com/wp-content/uploads/VVSS-bogie-unit-1.png
  http://the.shadock.free.fr/sherman_minutia/suspension/vvss_suspension.html
- 48: https://afvdatabase.com/usa/pics/halftrackm3/halftrackbogie.jpg
  https://afvdatabase.com/usa/pics/halftrackm3/halftracksusp.jpg
  https://afvdatabase.com/usa/pics/halftrackm3/halftrackm3a1side.jpg
- 49: https://afvdatabase.com/usa/pics/halftrackm3/halftrackbogie.jpg
  https://afvdatabase.com/usa/pics/halftrackm3/halftracksusp.jpg
  https://afvdatabase.com/usa/pics/halftrackm3/halftrackm3a1side.jpg
- 50: https://afvdatabase.com/usa/pics/m3stuart/m3stuartsusp164.jpg
  https://afvdatabase.com/usa/m3stuart.html
- 51: https://afvdatabase.com/usa/pics/m5stuart/m5a1stuartsusp.jpg
  https://afvdatabase.com/usa/m5stuart.html
- 52: https://afvdatabase.com/usa/pics/75mmhmcm8/hmcm8side.jpg
  https://afvdatabase.com/usa/75mmhmcm8.html
- 53: https://afvdatabase.com/usa/pics/lvt4/lvt4unarmoredside.jpg
  https://afvdatabase.com/usa/pics/lvt4/lvt4idler.jpg
  https://afvdatabase.com/usa/lvt4.html
- 54: http://the.shadock.free.fr/sherman_minutia/suspension/m3lee_bogie.jpg
  https://afvdatabase.com/usa/m3lee.html
- 55: https://www.tankarchives.com/2017/12/lady-with-thick-skin.html
  https://www.historyofwar.org/articles/weapons_matilda_II_infantry_tank_II.html
- 56: https://commons.wikimedia.org/wiki/File:Puckapunyal-Centurion-Driver-Trainer-1.jpg
  https://commons.wikimedia.org/wiki/File:Centurion-BARV.jpg
  https://www.tapatalk.com/groups/missinglynx/specifics-of-centurion-mk-iii-t340137.html
  https://commons.wikimedia.org/wiki/File:Centurion_Mk_1_rear-left_2017_Bovington.jpg
- 57: https://commons.wikimedia.org/wiki/File:Valentine_Mk_II_in_the_Bovington_Tank_Museum_(side).jpg
