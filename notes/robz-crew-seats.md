# Crew seats of the vehicles, compared with the real crews

Last updated: 2026-12-31. Not run in the game.
Owner, 2026-12-31: "They should stay. Some vehicles have incorrect amount of seats in general. Especially tanks. Check them
historically"; "44-45 can change for crew count".

## Result

- Every tank, gun carriage, armoured car and half-track was compared with the crew of the real vehicle.
- 112 vehicle files got one or two seats more, 21 lost a seat that no gun needs.
- The buy cards of 1941 to 1945, of the 44-45 mode and of Conquest bring the real crew.

## How it is built

- Seats: the vehicle files under resource/entity/-vehicle, and the copies of Conquest (_cxv, _cxe, _foreign) under as64.
  A new seat stands last, because the game fills the seats in the order of the file: an older card fills the same seats as before.
- Men: resource/set/multiplayer/units/robz_crews_41.inc to robz_crews_45.inc, one line for each card, read last by the list of the year.
  The file of 1944 also serves the 44-45 mode: both read units_44-45.set.
  They set only the men. Price, group, tags and command points of the card stay.
- Conquest: the cards in as64/resource/set/multiplayer/units, with the replacement of each man (cqr<place>_<breed>, places from 0).
  The number of men in battalions.set, battalions_pacific.set and sections.set follows
  (`python tests/conquest/check_conquest_data.py "<mod folder>" --fix`).
- Hits: the seats gunner1 and gunner3 roll at the chance of gunner2 in every crew row (search robz_crew_more). Before, no row
  named them, so the hull gunner of a Hetzer, StuG III G, Turan or Panther D was never hit.

- Texts: the crew in the descriptions (localization/info) and in the Conquest cards (#robz_experience_desc_*.lng and _info_*.lng).
- Guns and seats (engine, game/entity/eGameEntitySeatGroups.cpp): a gun that needs a man takes one from another seat of the crew when its
  own seat is empty. If the seat itself is missing from the vehicle file, the gun cannot fire or reload. So before a seat is taken out, every
  {gunner} and {charger} of the vehicle must name a seat that is left (default: "gunner" and "charger").

Rule for later changes: change the seat and the card together. More men than seats leaves men beside the vehicle.

## Seats left as they are, on purpose

One seat more than men, for the roof machine gun. A man from inside takes it when the gun is needed:

| Vehicle | Real crew | Seats |
|---|---:|---:|
| IS-2 family | 4 | 5 |
| StuH 42 | 4 | 5 |
| M5A1 | 4 | 5 |
| M4A3E2 (76) | 5 | 6 |

The M15/42 anti-aircraft tank (real 3) has 4 seats: the commander stands at a place of his own in the open turret.
The Centurion keeps the seat gunner2: that man serves its roof machine gun.

## Disputed or estimated

| Vehicle | Used | Remark |
|---|---:|---|
| Brummbar | 5 | one source gives 4 |
| Ostwind | 5 | one source gives 6 |
| Luchs | 4 | one source gives 3 |
| Grille | 5, unchanged | sources give 4 or 5 |
| Flakpanzer I | 5 | estimate |
| M20 | 4 | weak source |
| 8 cm Vielfachwerfer on SOMUA | 3 | estimate |

## Not done

- Passenger places of half-tracks: M3, M5, Sd.Kfz. 250 and 251 with their variants, Wurfrahmen 40.
- Gun crews on tractors: 8.8 cm Flak on Sd.Kfz. 8 (real 9), Sd.Kfz. 7/2 (real 10), Sd.Kfz. 7, RSO, T-20.
- Crusader AA Mk II (real 4, seats 3), LVT(A)-4 (real 6), Ho-Ha with machine guns, M2 half-track.
- The added men of open vehicles stand behind the armour and are not drawn: the models have no place for them.
- Conquest squad mechanized_combat_engineer (usa): 11 men, 10 seats in the M3. It was so before.

## All vehicles

real = men of the real crew, was = seats before 2026-12-31 (empty: not changed), now = seats today. The table lists the seats, not the
men of a card. The files of a year (_42, _43, _44) follow their base vehicle.

| unit                   | real vehicle                                                 | real    | was | now | kind     | source |
|------------------------|--------------------------------------------------------------|---------|-----|-----|----------|--------|
| ab41                   | Autoblinda AB 41                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=415 |
| achilles               | 17-pdr SP Achilles IC                                        | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/17-pdr_SP_Achilles |
| achilles_elite_gun     | 17-pdr SP Achilles IC                                        | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/17-pdr_SP_Achilles |
| archer                 | 17-pdr SP Archer                                             | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Archer_(tank_destroyer) |
| ba11                   | BA-11                                                        | 4       |     | 4   | source   | https://ru.wikipedia.org/wiki/%D0%91%D0%90-11 |
| ba64                   | BA-64                                                        | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/BA-64 |
| bishop                 | 25-pdr SP Bishop                                             | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Bishop_(artillery) |
| black_prince           | Black Prince (A43)                                           | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Black_Prince_(tank) |
| bm_8_24                | BM-8-24 on T-60 chassis                                      | 2       |     | 2   | source   | https://archive.armorama.com/news/24428 |
| brummbar               | Sturmpanzer IV late (hull MG)                                | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Brummb%C3%A4r |
| brummbar_early         | Sturmpanzer IV early                                         | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Brummb%C3%A4r |
| bt42                   | BT-42 assault gun (Finland)                                  | 3       | 4   | 3   | source   | https://jaegerplatoon.net/ASSAULT_GUNS.htm |
| bt5                    | BT-5                                                         | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/BT-5 |
| bt7_35                 | BT-7 model 1935 (35k: second model of the same year)         | 3       |     | 3   | source   | https://ru.wikipedia.org/wiki/%D0%91%D0%A2-7 |
| bt7_35k                | BT-7 model 1935 (35k: second model of the same year)         | 3       |     | 3   | source   | https://ru.wikipedia.org/wiki/%D0%91%D0%A2-7 |
| bt7_37_0               | BT-7 model 1937 without rear MG                              | 3       |     | 3   | source   | https://ru.wikipedia.org/wiki/%D0%91%D0%A2-7 |
| bt7_37_1               | BT-7 model 1937 with rear turret MG                          | 3       |     | 3   | source   | https://ru.wikipedia.org/wiki/%D0%91%D0%A2-7 |
| bt7a                   | BT-7A artillery tank, 76 mm KT                               | 3       |     | 3   | estimate | https://ru.wikipedia.org/wiki/%D0%91%D0%A2-7 |
| centurion              | Centurion Mk 2 (A41A)                                        | 4       |     | 5   | source   | https://www.quartermastersection.com/british/afvs/298/CenturionMkII |
| challenger_a30         | Cruiser Mk VIII Challenger (A30)                             | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Cruiser_Mk_VIII_Challenger |
| chi-ha120              | Shinhoto Chi-Ha with 12 cm short naval gun                   | 5       |     | 5   | estimate | https://en.wikipedia.org/wiki/Type_97-Kai |
| chi-ha47               | Type 97 Shinhoto Chi-Ha, 47 mm                               | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Type_97-Kai |
| chi-ha57               | Type 97 Chi-Ha, 57 mm                                        | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Type_97_Chi-Ha |
| chi-he                 | Type 1 Chi-He                                                | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Type_1_Chi-He_medium_tank |
| chi-nu                 | Type 3 Chi-Nu                                                | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Type_3_Chi-Nu |
| chi-ri                 | Type 5 Chi-Ri                                                | 5 (5-6) |     | 5   | source   | https://tank-afv.com/ww2/jap/Type_5_Chi-Ri.php |
| chi-ri_2               | Type 5 Chi-Ri                                                | 5 (5-6) |     | 5   | source   | https://tank-afv.com/ww2/jap/Type_5_Chi-Ri.php |
| chi-to                 | Type 4 Chi-To                                                | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Type_4_Chi-To |
| chi-to_2               | Type 4 Chi-To                                                | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Type_4_Chi-To |
| churchill_avre         | Churchill AVRE                                               | 6       | 5   | 6   | source   | https://www.nevingtonwarmuseum.com/churchill-avre.html |
| churchill_crocodile    | Churchill Crocodile                                          | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Churchill_Crocodile |
| churchill_kangaroo     | Churchill Kangaroo                                           | 2       |     | 2   | estimate | https://en.wikipedia.org/wiki/Kangaroo_(armoured_personnel_carrier) |
| churchill_mk_ix        | Churchill IX                                                 | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Churchill_tank |
| churchill_mk_v_cs      | Churchill VIII CS (in-game name; file name says V CS)        | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Churchill_tank |
| churchill_mk_vii       | Churchill VII                                                | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Churchill_tank |
| cometa34               | Comet I (A34)                                                | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Comet_(tank) |
| cometa34_elite_gun     | Comet I (A34)                                                | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Comet_(tank) |
| cromwell_mk_iv         | Cromwell IV                                                  | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Cromwell_tank |
| cromwell_mk_vi         | Cromwell VI CS (95 mm)                                       | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Cromwell_tank |
| cromwell_mk_vii        | Cromwell VII                                                 | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Cromwell_tank |
| cromwell_mk_viii       | Cromwell VIII CS (95 mm)                                     | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Cromwell_tank |
| crusaderaa1            | Crusader III AA Mk I (40 mm Bofors)                          | 4       |     | 4   | source   | https://www.nevingtonwarmuseum.com/crusader-variants.html |
| crusaderaa2            | Crusader III AA Mk II (twin 20 mm Oerlikon)                  | 4       |     | 3   | estimate | https://www.nevingtonwarmuseum.com/crusader-variants.html |
| crusaderi              | Crusader I (and I CS)                                        | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Crusader_tank |
| crusaderics            | Crusader I (and I CS)                                        | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Crusader_tank |
| crusaderii             | Crusader II                                                  | 4       |     | 4   | estimate | https://en.wikipedia.org/wiki/Crusader_tank |
| csaba39m               | 39M Csaba                                                    | 4       |     | 4   | source   | https://www.quartermastersection.com/hungarian/afvs/898/39MCSABA |
| csaba40m               | 40M Csaba (command version)                                  | 4       |     | 4   | estimate | https://www.quartermastersection.com/hungarian/afvs/898/39MCSABA |
| elefant                | Elefant, Sd.Kfz. 184                                         | 6       | 4   | 6   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=183 |
| elefant_ger2           | Elefant, Sd.Kfz. 184                                         | 6       | 4   | 6   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=183 |
| flammpz38              | Flammpanzer 38                                               | 4       |     | 4   | estimate | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=122 |
| grant_m3               | Medium Tank M3 Lee, US turret                                | 7       | 5   | 7   | source   | https://afvdatabase.com/usa/m3lee.html |
| grant_m3_44            | Medium Tank M3 Lee, US turret                                | 7       | 5   | 7   | source   | https://afvdatabase.com/usa/m3lee.html |
| grant_m3r              | M3 medium (M3s), lend-lease; all sent to the USSR were the Lee type | 7       | 5   | 7   | source   | https://en.wikipedia.org/wiki/M3_Lee |
| grille                 | Grille Ausf. M (Sd.Kfz. 138/1)                               | 4       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=118 |
| gun_carrier_3_inch     | Universal Carrier, 3-inch Mortar                             | 5       |     | 5   | source   | https://www.quartermastersection.com/british/afvs/335/UniversalCarrier |
| ha-go                  | Type 95 Ha-Go                                                | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/Type_95_Ha-Go |
| ha-to                  | Type 4 Ha-To, 30 cm mortar carrier                           | 7       | 5   | 7   | source   | https://en.wikipedia.org/wiki/Type_4_Ha-To |
| hetzer                 | Jagdpanzer 38 (Hetzer)                                       | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=122 |
| hetzer_foreign         | Jagdpanzer 38 (Hetzer)                                       | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=122 |
| hetzer_ger2            | Jagdpanzer 38 (Hetzer)                                       | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=122 |
| hetzer_ss              | Jagdpanzer 38 (Hetzer)                                       | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=122 |
| ho-ha3mgun             | Type 1 Ho-Ha half-track                                      | 3 (2-3) |     | 4   | source   | https://tank-afv.com/ww2/jap/type_1_ho-ha.php |
| ho-ha3mgun_single      | Type 1 Ho-Ha half-track                                      | 3 (2-3) |     | 4   | source   | https://tank-afv.com/ww2/jap/type_1_ho-ha.php |
| ho-i                   | Type 2 Ho-I                                                  | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Type_2_Ho-I |
| ho-ni1                 | Type 1 Ho-Ni I, 75 mm                                        | 5       | 3   | 5   | source   | https://tank-afv.com/ww2/jap/Type_1_Ho-Ni-I.php |
| ho-ni2                 | Type 1 Ho-Ni II, 105 mm                                      | 5       | 3   | 5   | source   | https://www.historyofwar.org/articles/weapons_type_1_ho_ni_II.html |
| ho-ni_3                | Type 3 Ho-Ni III, 75 mm                                      | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/Type_3_Ho-Ni_III |
| ho-ri                  | Type 5 Ho-Ri tank destroyer (planned)                        | 6       | 4   | 6   | source   | https://en.wikipedia.org/wiki/Type_5_Chi-Ri_medium_tank |
| ho-ri_1                | Type 5 Ho-Ri tank destroyer (planned)                        | 6       | 4   | 6   | source   | https://en.wikipedia.org/wiki/Type_5_Chi-Ri_medium_tank |
| ho-ro                  | Type 4 Ho-Ro, 15 cm                                          | 6       | 3   | 6   | source   | https://en.wikipedia.org/wiki/Type_4_Ho-Ro |
| humber                 | Humber Armoured Car Mk II                                    | 3       | 4   | 3   | source   | https://en.wikipedia.org/wiki/Humber_armoured_car |
| hummel                 | Hummel, Sd.Kfz. 165                                          | 6       | 4   | 6   | source   | https://panzerworld.com/hummel |
| is1                    | IS-1 (IS-85)                                                 | 4       |     | 4   | estimate | https://en.wikipedia.org/wiki/IS_tank_family |
| is122                  | IS-2 model 1943                                              | 4       |     | 4   | source   | https://ru.wikipedia.org/wiki/%D0%98%D0%A1-2 |
| is122_guard            | IS-2 model 1943                                              | 4       |     | 4   | source   | https://ru.wikipedia.org/wiki/%D0%98%D0%A1-2 |
| is1_guard              | IS-1 (IS-85)                                                 | 4       |     | 4   | estimate | https://en.wikipedia.org/wiki/IS_tank_family |
| is2                    | IS-2 model 1944                                              | 4       |     | 5   | source   | https://ru.wikipedia.org/wiki/%D0%98%D0%A1-2 |
| is2_elite              | IS-2 model 1944                                              | 4       |     | 5   | source   | https://ru.wikipedia.org/wiki/%D0%98%D0%A1-2 |
| is2_guard              | IS-2 model 1944                                              | 4       |     | 5   | source   | https://ru.wikipedia.org/wiki/%D0%98%D0%A1-2 |
| isu122                 | ISU-122 with A-19S (not the ISU-122S)                        | 5 (4-5) | 4   | 5   | source   | https://en.wikipedia.org/wiki/ISU-122 |
| isu122_44              | ISU-122 with A-19S (not the ISU-122S)                        | 5 (4-5) | 4   | 5   | source   | https://en.wikipedia.org/wiki/ISU-122 |
| isu122_guard           | ISU-122 with A-19S (not the ISU-122S)                        | 5 (4-5) | 4   | 5   | source   | https://en.wikipedia.org/wiki/ISU-122 |
| isu122_guard_44        | ISU-122 with A-19S (not the ISU-122S)                        | 5 (4-5) | 4   | 5   | source   | https://en.wikipedia.org/wiki/ISU-122 |
| isu152                 | ISU-152                                                      | 5 (4-5) |     | 5   | source   | https://en.wikipedia.org/wiki/ISU-152 |
| isu152_guard           | ISU-152                                                      | 5 (4-5) |     | 5   | source   | https://en.wikipedia.org/wiki/ISU-152 |
| jagdpanther            | Jagdpanther, Sd.Kfz. 173                                     | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=178 |
| jagdpanther_ss         | Jagdpanther, Sd.Kfz. 173                                     | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=178 |
| jagdpanther_vet        | Jagdpanther, Sd.Kfz. 173                                     | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=178 |
| jagdpanzer_iv          | Jagdpanzer IV L/70                                           | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Jagdpanzer_IV |
| jagdpanzer_iv_l48      | Jagdpanzer IV L/48                                           | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Jagdpanzer_IV |
| jagdpanzer_iv_l48_ss   | Jagdpanzer IV L/48                                           | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Jagdpanzer_IV |
| jagdpanzer_iv_ss       | Jagdpanzer IV L/70                                           | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Jagdpanzer_IV |
| jagdpanzer_iv_vet      | Jagdpanzer IV L/70                                           | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Jagdpanzer_IV |
| jagdtiger              | Jagdtiger, Sd.Kfz. 186                                       | 6       | 4   | 6   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=187 |
| jagdtiger_ger2         | Jagdtiger, Sd.Kfz. 186                                       | 6       | 4   | 6   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=187 |
| kblitz                 | Kugelblitz                                                   | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Kugelblitz |
| ke-nu                  | Type 4 Ke-Nu (Ha-Go hull, Chi-Ha 57 mm turret)               | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/Type_4_Ke-Nu |
| kv1                    | KV-1 model 1942, ZiS-5                                       | 5       |     | 5   | source   | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-1 |
| kv1_foreign            | captured KV-1 model 1942                                     | 5       |     | 5   | estimate | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-1 |
| kv1_guard              | KV-1 model 1942, ZiS-5                                       | 5       |     | 5   | source   | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-1 |
| kv1s                   | KV-1S                                                        | 5       |     | 5   | source   | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-1%D0%A1 |
| kv1s_guard             | KV-1S                                                        | 5       |     | 5   | source   | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-1%D0%A1 |
| kv2                    | KV-2                                                         | 6       | 4   | 6   | source   | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-2 |
| kv85                   | KV-85                                                        | 4       |     | 4   | source   | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-85 |
| kv85_guard             | KV-85                                                        | 4       |     | 4   | source   | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-85 |
| l335                   | L3/35 tankette                                               | 2       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=601 |
| l335c                  | L3/35 with 20 mm Solothurn                                   | 2       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=601 |
| l35lf                  | L3/35 Lf flame tankette                                      | 2       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=601 |
| lancia1zm              | Lancia 1ZM                                                   | 5       |     | 5   | source   | https://warwheels.net/Lancia1Z-1ZMacSeriesIndex.html |
| lvt4                   | LVT(A)-4, 75 mm howitzer amtank                              | 6       |     | 4   | source   | https://afvdatabase.com/usa/lvta4.html |
| m10wolverine           | 3-inch GMC M10                                               | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/M10_tank_destroyer |
| m10wolverine_eng       | 3-inch GMC M10                                               | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/M10_tank_destroyer |
| m10wolverine_rus       | M10, lend-lease                                              | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/M10_tank_destroyer |
| m1139                  | Carro Armato M11/39                                          | 3       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=402 |
| m12gmc                 | 155 mm GMC M12                                               | 6       | 4   | 6   | source   | https://en.wikipedia.org/wiki/M12_Gun_Motor_Carriage |
| m12gmc_vet             | 155 mm GMC M12                                               | 6       | 4   | 6   | source   | https://en.wikipedia.org/wiki/M12_Gun_Motor_Carriage |
| m149                   | Semovente da 149/40                                          | 4       |     | 4   | estimate | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=413 |
| m149_vet               | Semovente da 149/40                                          | 4       |     | 4   | estimate | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=413 |
| m15_contraereo         | M15/42 Contraereo (Semovente da 20/70 quadruplo)             | 3       |     | 4   | source   | https://en.wikipedia.org/wiki/Semovente_da_20/70_quadruplo |
| m16                    | M16 MGMC                                                     | 5       | 3   | 5   | source   | https://afvdatabase.com/usa/mgmcm16.html |
| m18                    | 76 mm GMC M18 Hellcat                                        | 5       |     | 5   | source   | https://afvdatabase.com/usa/m18hellcat.html |
| m19                    | 40 mm GMC M19                                                | 6       | 4   | 6   | source   | https://afvdatabase.com/usa/40mmgmcm19.html |
| m20                    | M20 Armored Utility Car                                      | 4       | 2   | 4   | estimate | https://www.historyofwar.org/articles/weapons_M20_armored_utility_car.html |
| m24                    | Light Tank M24 Chaffee                                       | 5       |     | 5   | source   | https://afvdatabase.com/usa/m24chaffee.html |
| m26_pershing           | M26 Pershing                                                 | 5       |     | 5   | source   | https://afvdatabase.com/usa/m26pershing.html |
| m26_pershing_vet       | M26 Pershing                                                 | 5       |     | 5   | source   | https://afvdatabase.com/usa/m26pershing.html |
| m26e4                  | M26E4 Super Pershing                                         | 5       |     | 5   | source   | https://afvdatabase.com/usa/m26pershing.html |
| m26e4_ace              | M26E4 Super Pershing                                         | 5       |     | 5   | source   | https://afvdatabase.com/usa/m26pershing.html |
| m2halftrack            | M2 Half-track Car                                            | 3       |     | 5   | source   | https://afvdatabase.com/usa/halftrackm2.html |
| m2halftrack_2          | M2 Half-track Car                                            | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm2.html |
| m3                     | M5A1 half-track (in-game name)                               | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm5.html |
| m36                    | 90 mm GMC M36                                                | 5       |     | 5   | source   | https://afvdatabase.com/usa/90mmgmcm36.html |
| m36_vet                | 90 mm GMC M36                                                | 5       |     | 5   | source   | https://afvdatabase.com/usa/90mmgmcm36.html |
| m36b1                  | 90 mm GMC M36B1 (M4A3 hull)                                  | 5       |     | 5   | source   | https://afvdatabase.com/usa/90mmgmcm36.html |
| m3_eng                 | M5A1 half-track (in-game name)                               | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm5.html |
| m3_eng_single          | M5A1 half-track (in-game name)                               | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm5.html |
| m3_rus                 | M3/M5 half-track, lend-lease                                 | 3 (1-3) |     | 2   | estimate | https://en.wikipedia.org/wiki/M5_half-track |
| m3_rus_single          | M3/M5 half-track, lend-lease                                 | 3 (1-3) |     | 2   | estimate | https://en.wikipedia.org/wiki/M5_half-track |
| m3_single              | M5A1 half-track (in-game name)                               | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm5.html |
| m3_usa                 | M3A1 half-track (named M5A1 in the _single file)             | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm3.html |
| m3_usa_single          | M3A1 half-track (named M5A1 in the _single file)             | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm3.html |
| m3a1scout              | M3A1 Scout Car                                               | 2       |     | 3   | source   | https://en.wikipedia.org/wiki/M3_scout_car |
| m3grant                | Grant I, British turret                                      | 6       |     | 6   | source   | https://afvdatabase.com/usa/m3lee.html |
| m3stuart_early         | Light Tank M3 Stuart                                         | 4       |     | 4   | source   | https://afvdatabase.com/usa/m3stuart.html |
| m3stuart_eng           | Stuart I (M3), British                                       | 4       |     | 4   | source   | https://afvdatabase.com/usa/m3stuart.html |
| m4a1                   | M4A1 Sherman                                                 | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a1_76w               | M4A1(76)W                                                    | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a1_76w_eng           | Sherman IIA (M4A1(76)W)                                      | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a1_eng               | Sherman II (M4A1)                                            | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a2                   | M4A2, Soviet lend-lease                                      | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a2_76w               | M4A2(76)W                                                    | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a2_sov               | M4A2 Sherman, lend-lease                                     | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/M4_Sherman |
| m4a3_105               | M4A3(105)                                                    | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a3_75                | M4A3(75)                                                     | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a3_75_foreign        | M4A3 (75) Sherman, captured, on the SS cards                 | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=620 |
| m4a3_zippo             | M4A3 flame tank ("Zippo")                                    | 5       |     | 5   | estimate | https://afvdatabase.com/usa/m4sherman.html |
| m4a3c                  | M4A3 with T34 Calliope                                       | 5       |     | 5   | estimate | https://afvdatabase.com/usa/m4sherman.html |
| m4a3e2_jumbo           | M4A3E2 Jumbo, 75 mm                                          | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a3e2_jumbo_76        | M4A3E2 Jumbo, 76 mm                                          | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a3e2_jumbo_76_vet    | M4A3E2 Jumbo, 76 mm                                          | 5       |     | 6   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a3e8                 | M4A3E8                                                       | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a3e8_fury            | M4A3E8                                                       | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a3m                  | M4A3 mine roller tractor; model has no gun turret (not a known production type) | 2       |     | 2   | estimate | https://www.quartermastersection.com/british/afvs/339/ShermanCrab |
| m4a3m_eng              | M4A3 mine roller tractor; model has no gun turret (not a known production type) | 2       |     | 2   | estimate | https://www.quartermastersection.com/british/afvs/339/ShermanCrab |
| m4a3m_eng_single       | M4A3 mine roller tractor; model has no gun turret (not a known production type) | 2       |     | 2   | estimate | https://www.quartermastersection.com/british/afvs/339/ShermanCrab |
| m4a4                   | Sherman V (M4A4)                                             | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4a4_firefly           | Sherman VC Firefly                                           | 4       | 5   | 4   | source   | https://en.wikipedia.org/wiki/Sherman_Firefly |
| m4a4_firefly_elite_gun | Sherman VC Firefly                                           | 4       | 5   | 4   | source   | https://en.wikipedia.org/wiki/Sherman_Firefly |
| m4a4_firefly_tulip     | Sherman VC Firefly                                           | 4       | 5   | 4   | source   | https://en.wikipedia.org/wiki/Sherman_Firefly |
| m4a4_firefly_vet       | Sherman VC Firefly                                           | 4       | 5   | 4   | source   | https://en.wikipedia.org/wiki/Sherman_Firefly |
| m4a4_tulip             | Sherman V (M4A4) with Tulip rockets                          | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m4halftrack            | 81 mm Mortar Carrier M4                                      | 6       | 5   | 6   | source   | https://afvdatabase.com/usa/81mmmcm4.html |
| m4sherman              | M4 Sherman                                                   | 5       |     | 5   | source   | https://afvdatabase.com/usa/m4sherman.html |
| m5a1                   | Light Tank M5A1 Stuart                                       | 4       |     | 5   | source   | https://afvdatabase.com/usa/m5stuart.html |
| m5a1_eng               | Stuart VI (M5A1), British                                    | 4       |     | 5   | source   | https://afvdatabase.com/usa/m5stuart.html |
| m7                     | 105 mm HMC M7 Priest                                         | 7       | 4   | 7   | source   | https://afvdatabase.com/usa/m7priest.html |
| m7518                  | Semovente da 75/18                                           | 3       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=408 |
| m7_eng                 | 105 mm SP Priest, British                                    | 7       | 4   | 7   | estimate | https://afvdatabase.com/usa/m7priest.html |
| m8                     | 75 mm HMC M8 (Scott)                                         | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Howitzer_Motor_Carriage_M8 |
| m8grayhound            | M8 Greyhound                                                 | 4       | 3   | 4   | source   | https://afvdatabase.com/usa/lacm8.html |
| m9053                  | Semovente da 90/53                                           | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=411 |
| m9053_vet              | Semovente da 90/53                                           | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=411 |
| marder_2               | Marder II, Sd.Kfz. 132 (7.62 cm PaK 36(r))                   | 4       |     | 4   | source   | https://panzerworld.com/marder-ii-7-62-cm-pak-36 |
| marder_2_ger2          | Marder II, Sd.Kfz. 132 (7.62 cm PaK 36(r))                   | 4       |     | 4   | source   | https://panzerworld.com/marder-ii-7-62-cm-pak-36 |
| marder_3h              | Marder III Ausf. H (Sd.Kfz. 138)                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=115 |
| marder_3h_foreign      | Marder III Ausf. H (Sd.Kfz. 138)                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=115 |
| marder_3m              | Marder III Ausf. M (Sd.Kfz. 138)                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=116 |
| marder_3m_foreign      | Marder III Ausf. M (Sd.Kfz. 138)                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=116 |
| marder_3m_ss           | Marder III Ausf. M (Sd.Kfz. 138)                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=116 |
| matildamk1             | Matilda I (A11)                                              | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/Matilda_I_(tank) |
| mk2a                   | Matilda II (Infantry Tank Mk IIA)                            | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Matilda_II |
| mk2daimler             | Daimler Armoured Car                                         | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/Daimler_armoured_car |
| mk2daimler_lj          | Daimler Armoured Car                                         | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/Daimler_armoured_car |
| mk3                    | Valentine III                                                | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/Valentine_tank |
| mk4                    | Churchill IV                                                 | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Churchill_tank |
| mk4_42                 | Churchill IV                                                 | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Churchill_tank |
| mk4_43                 | Churchill IV                                                 | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Churchill_tank |
| mk4_foreign            | Churchill IV                                                 | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Churchill_tank |
| mk6                    | Crusader III                                                 | 3       | 4   | 3   | source   | https://en.wikipedia.org/wiki/Crusader_tank |
| mk7                    | Light Tank Mk VII Tetrarch                                   | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/Mk_VII_Tetrarch_light_tank |
| nashorn                | Nashorn, Sd.Kfz. 164                                         | 5       | 4   | 5   | source   | https://panzerworld.com/nashorn |
| nashorn_foreign        | Nashorn, Sd.Kfz. 164                                         | 5       | 4   | 5   | source   | https://panzerworld.com/nashorn |
| nashorn_ger2           | Nashorn, Sd.Kfz. 164                                         | 5       | 4   | 5   | source   | https://panzerworld.com/nashorn |
| nashorn_ss             | Nashorn, Sd.Kfz. 164                                         | 5       | 4   | 5   | source   | https://panzerworld.com/nashorn |
| nimrod                 | 40M Nimrod (Hungary)                                         | 6       | 5   | 6   | source   | https://en.wikipedia.org/wiki/40M_Nimr%C3%B3d |
| np_m15a1               | M15A1 CGMC                                                   | 7       | 5   | 7   | source   | https://afvdatabase.com/usa/mgmcm15.html |
| np_m5                  | M5A1 half-track (in-game name)                               | 3       |     | 2   | source   | https://afvdatabase.com/usa/halftrackm5.html |
| np_sdkfz231            | Sd.Kfz. 231 (6-rad by the weight in the def)                 | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=266 |
| np_sdkfz234_1          | Sd.Kfz. 234/1                                                | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=281 |
| np_sdkfz234_3          | Sd.Kfz. 234/3                                                | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=283 |
| np_sdkfz234_4          | Sd.Kfz. 234/4                                                | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=597 |
| np_sdkfz250_1          | Sd.Kfz. 250/1                                                | 2       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=188 |
| np_sdkfz250_10         | Sd.Kfz. 250/10 (3.7 cm PaK)                                  | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=197 |
| np_sdkfz250_7          | Sd.Kfz. 250/7 (8 cm mortar)                                  | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=194 |
| np_sdkfz250_9          | Sd.Kfz. 250/9 (2 cm)                                         | 3       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=196 |
| np_sdkfz251_1          | Sd.Kfz. 251/1                                                | 2       |     | 4   | source   | https://panzerworld.com/sd-kfz-251 |
| np_sdkfz251_10         | Sd.Kfz. 251/10 (3.7 cm PaK)                                  | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=211 |
| np_sdkfz251_16         | Sd.Kfz. 251/16 (flame)                                       | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=217 |
| np_sdkfz251_17         | Sd.Kfz. 251/17 (2 cm Flak)                                   | 5       | 3   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=218 |
| np_sdkfz251_1_late     | Sd.Kfz. 251/1                                                | 2       |     | 4   | source   | https://panzerworld.com/sd-kfz-251 |
| np_sdkfz251_1w         | Sd.Kfz. 251/1 with Wurfrahmen 40                             | 4       |     | 3   | estimate | - |
| np_sdkfz251_4          | Sd.Kfz. 251/4 (ammunition carrier/tractor)                   | 7       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=205 |
| np_sdkfz251_9          | Sd.Kfz. 251/9 (7.5 cm KwK 37)                                | 3       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=210 |
| np_sdkfz8_flak         | 8.8 cm Flak on 12 t Zgkw (Sd.Kfz. 8)                         | 9       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=257 |
| np_t15                 | 75 mm GMC M3 (gun is the M1897A4; "T15" is only the mod name) | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/75mmgmcm3.html |
| np_t15_42              | 75 mm GMC M3 (gun is the M1897A4; "T15" is only the mod name) | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/75mmgmcm3.html |
| np_t19                 | 105 mm HMC T19                                               | 7       | 5   | 7   | source   | https://afvdatabase.com/usa/105mmhmct19.html |
| np_t48                 | 57 mm GMC T48 (Soviet SU-57)                                 | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/57mmgmct48.html |
| np_t48_43              | 57 mm GMC T48 (Soviet SU-57)                                 | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/57mmgmct48.html |
| np_t48_en              | 57 mm GMC T48 (Soviet SU-57)                                 | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/57mmgmct48.html |
| np_t48_us              | 57 mm GMC T48 (Soviet SU-57)                                 | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/57mmgmct48.html |
| ostwind                | Flakpanzer IV Ostwind                                        | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Ostwind |
| ostwind_ger2           | Flakpanzer IV Ostwind                                        | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/Ostwind |
| ot34_2                 | OT-34 (ATO-41), 76 mm F-34                                   | 3       | 4   | 3   | source   | https://ru.wikipedia.org/wiki/%D0%9E%D0%A2-34 |
| ot_t34_3               | OT-34-85 (ATO-42), 85 mm ZiS-S-53                            | 4       |     | 4   | estimate | https://ru.wikipedia.org/wiki/%D0%9E%D0%A2-34 |
| p40                    | Carro Armato P 26/40                                         | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=406 |
| panhard_rom            | Panhard AMD 178 / AMD-35 (Romania)                           | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=78 |
| panther5g_hungarian    | Panther Ausf. G                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=174 |
| pz1                    | Flakpanzer I (2 cm Flak 38)                                  | 5       | 3   | 5   | estimate | https://tank-afv.com/ |
| pz1_ger2               | Flakpanzer I (2 cm Flak 38)                                  | 5       | 3   | 5   | estimate | https://tank-afv.com/ |
| pz1b                   | Panzer I Ausf. B                                             | 2       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=81 |
| pz1b_ger2              | Panzer I Ausf. B                                             | 2       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=81 |
| pz2f                   | Panzer II Ausf. F                                            | 3       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=95 |
| pz2l                   | Panzer II Ausf. L Luchs                                      | 4       | 3   | 4   | source   | https://en.wikipedia.org/wiki/Panzer_II |
| pz3                    | Panzer III Ausf. J (5 cm L/60)                               | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=133 |
| pz3_ger2               | Panzer III Ausf. J (5 cm L/60)                               | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=133 |
| pz3_l                  | Panzer III Ausf. L                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=135 |
| pz3_l_foreign          | Panzer III Ausf. L                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=135 |
| pz3_m                  | Panzer III Ausf. M                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=136 |
| pz3_m_flamer           | Flammpanzer III (Ausf. M)                                    | 3       | 4   | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=138 |
| pz3_m_foreign          | Panzer III Ausf. M                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=136 |
| pz3_m_ss               | Panzer III Ausf. M                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=136 |
| pz3e                   | Panzer III Ausf. E                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=129 |
| pz3f                   | Panzer III Ausf. F                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=130 |
| pz3f_foreign           | Panzer III Ausf. F                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=130 |
| pz3f_ger2              | Panzer III Ausf. F                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=130 |
| pz3j                   | Panzer III Ausf. J                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=133 |
| pz3j_foreign           | Panzer III Ausf. J                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=133 |
| pz3n                   | Panzer III Ausf. N                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=137 |
| pz3n_42                | Panzer III Ausf. N                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=137 |
| pz3n_ss                | Panzer III Ausf. N                                           | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=137 |
| pz4d                   | Panzer IV Ausf. D                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=156 |
| pz4e                   | Panzer IV Ausf. F1                                           | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=158 |
| pz4f                   | Panzer IV Ausf. F2                                           | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=159 |
| pz4f_foreign           | Panzer IV Ausf. F2                                           | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=159 |
| pz4g                   | Panzer IV Ausf. G                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=160 |
| pz4g_42_foreign        | Panzer IV Ausf. G                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=160 |
| pz4g_foreign           | Panzer IV Ausf. G                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=160 |
| pz4g_ger2              | Panzer IV Ausf. G                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=160 |
| pz4h                   | Panzer IV Ausf. H                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=161 |
| pz4h_foreign           | Panzer IV Ausf. H                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=161 |
| pz4h_ger2              | Panzer IV Ausf. H                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=161 |
| pz4h_vet               | Panzer IV Ausf. H                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=161 |
| pz4j                   | Panzer IV Ausf. J                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=162 |
| pz4j_foreign           | Panzer IV Ausf. J                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=162 |
| pz4j_vet               | Panzer IV Ausf. J                                            | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=162 |
| pz5a                   | Panther Ausf. A                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=173 |
| pz5a_foreign           | Panther Ausf. A                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=173 |
| pz5d                   | Panther Ausf. D                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=172 |
| pz5g                   | Panther Ausf. G                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=174 |
| pz5g_ace               | Panther Ausf. G                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=174 |
| pz5g_foreign           | Panther Ausf. G                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=174 |
| pz5g_ger2              | Panther Ausf. G                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=174 |
| pz5g_veteran           | Panther Ausf. G                                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=174 |
| pz6bh                  | Tiger II (Henschel turret)                                   | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=186 |
| pz6bh_ace              | Tiger II (Henschel turret)                                   | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=186 |
| pz6bh_ger2             | Tiger II (Henschel turret)                                   | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=186 |
| pz6bh_ss               | Tiger II (Henschel turret)                                   | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=186 |
| pz6bh_vet              | Tiger II (Henschel turret)                                   | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=186 |
| pz6e                   | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6e_ace               | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6e_ace_foreign       | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6e_foreign           | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6e_ger2              | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6e_hun               | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6e_hun_vet           | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6e_hungarian         | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pz6h                   | Tiger Ausf. H (early Tiger I)                                | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| pzkpfw38t_aufk         | Aufklaerungspanzer 38(t) (2 cm)                              | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=121 |
| pzkpfw38t_b            | Panzer 38(t) Ausf. B                                         | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=110 |
| pzkpfw38t_b_foreign    | Panzer 38(t) Ausf. B                                         | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=110 |
| pzkpfw756              | captured KV-1 with 7.5 cm KwK 40, PzKpfw 756(r)              | 5       |     | 5   | estimate | https://ru.wikipedia.org/wiki/%D0%9A%D0%92-1 |
| sdkfz138_1             | Sd.Kfz. 138/1 Grille; model has the engine ahead of the gun crew = Ausf. M layout | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=118 |
| sdkfz182b              | Tiger II (early Porsche turret)                              | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=185 |
| sdkfz222               | Sd.Kfz. 222                                                  | 3       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=273 |
| sdkfz222_foreign       | Sd.Kfz. 222                                                  | 3       |     | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=273 |
| sdkfz223               | Sd.Kfz. 223                                                  | 3       | 2   | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=274 |
| sdkfz232               | Sd.Kfz. 232                                                  | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=278 |
| sdkfz234               | Sd.Kfz. 234/2 Puma                                           | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=282 |
| sdkfz234_1             | Sd.Kfz. 234/1                                                | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=281 |
| sdkfz234_3             | Sd.Kfz. 234/3                                                | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=283 |
| sdkfz234_4             | Sd.Kfz. 234/4                                                | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=597 |
| sdkfz234_ger2          | Sd.Kfz. 234/2 Puma                                           | 4       | 3   | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=282 |
| sdkfz250_1             | Sd.Kfz. 250/1                                                | 2       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=188 |
| sdkfz250_11            | Sd.Kfz. 250/11 (2.8 cm sPzB 41)                              | 6       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=198 |
| sdkfz250_1_single      | Sd.Kfz. 250/1                                                | 2       |     | 2   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=188 |
| sdkfz251_1             | Sd.Kfz. 251/1                                                | 2       |     | 3   | source   | https://panzerworld.com/sd-kfz-251 |
| sdkfz251_1_late        | Sd.Kfz. 251/1                                                | 2       |     | 3   | source   | https://panzerworld.com/sd-kfz-251 |
| sdkfz251_1_late_single | Sd.Kfz. 251/1                                                | 2       |     | 3   | source   | https://panzerworld.com/sd-kfz-251 |
| sdkfz251_1_late_ss     | Sd.Kfz. 251/1                                                | 2       |     | 3   | source   | https://panzerworld.com/sd-kfz-251 |
| sdkfz251_1_single      | Sd.Kfz. 251/1                                                | 2       |     | 3   | source   | https://panzerworld.com/sd-kfz-251 |
| sdkfz251_1_stuka       | Sd.Kfz. 251/1 with Wurfrahmen 40                             | 4       |     | 2   | estimate | - |
| sdkfz301wanze          | Borgward IV Wanze                                            | 2       |     | 2   | estimate | https://tank-afv.com/ |
| sdkfz303               | Goliath, Sd.Kfz. 303                                         | 0       |     | 0   | estimate | - |
| sdkfz4                 | Panzerwerfer 42, Sd.Kfz. 4/1                                 | 3       | 2   | 3   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=263 |
| sdkfz7                 | Sd.Kfz. 7 tractor                                            | 2       |     | 2   | estimate | - |
| sdkfz7_2               | Sd.Kfz. 7/2 (3.7 cm Flak 36)                                 | 10      |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=256 |
| sdkfz8                 | Sd.Kfz. 8 with 8.8 cm Flak 37                                | 9       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=257 |
| sig33b                 | Sturminfanteriegeschuetz 33B                                 | 5       |     | 5   | source   | https://panzerworld.com/sturminfanteriegeschutz-33 |
| skink                  | Skink AA tank (Grizzly hull)                                 | 5       | 4   | 5   | source   | https://www.historyofwar.org/articles/weapons_skink_20mm_AA_tank.html |
| ss-d                   | Soukou Sagyou Ki (SS-Ki) armoured engineer vehicle           | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/S%C5%8Dk%C5%8D_Sagy%C5%8D_Ki |
| ss-ki                  | Soukou Sagyou Ki (SS-Ki) armoured engineer vehicle           | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/S%C5%8Dk%C5%8D_Sagy%C5%8D_Ki |
| ss-ki_single           | Soukou Sagyou Ki (SS-Ki) armoured engineer vehicle           | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/S%C5%8Dk%C5%8D_Sagy%C5%8D_Ki |
| staghound              | Staghound I (T17E1); _e1 with Tulip rockets                  | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/t17e1.html |
| staghound_e1           | Staghound I (T17E1); _e1 with Tulip rockets                  | 5       | 4   | 5   | source   | https://afvdatabase.com/usa/t17e1.html |
| staghound_mk3          | Staghound III (Crusader turret, 75 mm)                       | 4       |     | 4   | estimate | https://warwheels.net/images/StaghoundIIIdatasheet.pdf |
| steyr_rso              | Raupenschlepper Ost                                          | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/Raupenschlepper_Ost |
| stug3e                 | StuG III Ausf. E                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=148 |
| stug3f                 | StuG III Ausf. F                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=149 |
| stug3f_8               | StuG III Ausf. F/8                                           | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=149 |
| stug3g                 | StuG III Ausf. G                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=150 |
| stug3g_ace             | StuG III Ausf. G                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=150 |
| stug3g_foreign         | StuG III Ausf. G                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=150 |
| stug3g_vet             | StuG III Ausf. G                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=150 |
| stug3g_vet_issue       | StuG III Ausf. G                                             | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=150 |
| stug4g                 | StuG IV                                                      | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=165 |
| stug4g_vet             | StuG IV                                                      | 4       |     | 4   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=165 |
| stuh42                 | StuH 42 (10.5 cm)                                            | 4       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=151 |
| stuh42_vet             | StuH 42 (10.5 cm)                                            | 4       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=151 |
| sturmtiger             | Sturmtiger                                                   | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=182 |
| su100                  | SU-100                                                       | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/SU-100 |
| su100_guard            | SU-100                                                       | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/SU-100 |
| su122                  | SU-122                                                       | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/SU-122 |
| su122_42               | SU-122                                                       | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/SU-122 |
| su152                  | SU-152                                                       | 5       | 4   | 5   | source   | https://en.wikipedia.org/wiki/SU-152 |
| su76                   | SU-76M (the 1942 copy uses the same model)                   | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/SU-76 |
| su76_guard             | SU-76M (the 1942 copy uses the same model)                   | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/SU-76 |
| su85                   | SU-85                                                        | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/SU-85 |
| su85_guard             | SU-85                                                        | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/SU-85 |
| t20                    | T-20 Komsomolets armoured tractor                            | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/T-20_Komsomolets |
| t20_fin                | T-20 Komsomolets armoured tractor                            | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/T-20_Komsomolets |
| t26                    | T-26 model 1939 (45 mm, rear MG)                             | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/T-26 |
| t34_0                  | T-34-76 model 1940, L-11                                     | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/T-34 |
| t34_1                  | T-34-57, ZiS-4                                               | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/T-34 |
| t34_2                  | T-34-76 model 1943, F-34                                     | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/T-34 |
| t34_2_ger              | captured T-34-76 model 1943, PzKpfw 747(r)                   | 4       |     | 4   | estimate | https://en.wikipedia.org/wiki/T-34 |
| t34_2_guard            | T-34-76 model 1943, F-34                                     | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/T-34 |
| t34_3                  | T-34-85 model 1944, ZiS-S-53                                 | 5       | 4   | 5   | source   | https://ru.wikipedia.org/wiki/%D0%A2-34-85 |
| t34_3_elite            | T-34-85 model 1944, ZiS-S-53                                 | 5       | 4   | 5   | source   | https://ru.wikipedia.org/wiki/%D0%A2-34-85 |
| t34_3_fin              | captured T-34-85 in Finnish use                              | 5       | 4   | 5   | estimate | https://ru.wikipedia.org/wiki/%D0%A2-34-85 |
| t34_3_fin_vet          | captured T-34-85 in Finnish use                              | 5       | 4   | 5   | estimate | https://ru.wikipedia.org/wiki/%D0%A2-34-85 |
| t34_3_ger2             | captured T-34-85, ZiS-S-53                                   | 5       | 4   | 5   | estimate | https://ru.wikipedia.org/wiki/%D0%A2-34-85 |
| t34_3_guard            | T-34-85 model 1944, ZiS-S-53                                 | 5       | 4   | 5   | source   | https://ru.wikipedia.org/wiki/%D0%A2-34-85 |
| t34_42m                | T-34-76 built by STZ, F-34                                   | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/T-34 |
| t34m                   | T-34 mine-roller tractor (PT-3), turret off, hull MG only    | 2       |     | 2   | estimate | https://www.tankarchives.com/2018/04/minesweeper.html |
| t34m_single            | T-34 mine-roller tractor (PT-3), turret off, hull MG only    | 2       |     | 2   | estimate | https://www.tankarchives.com/2018/04/minesweeper.html |
| t60                    | T-60                                                         | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/T-60_tank |
| t70                    | T-70 / T-70M                                                 | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/T-70 |
| t70_guard              | T-70 / T-70M                                                 | 2       |     | 2   | source   | https://en.wikipedia.org/wiki/T-70 |
| tacam_r2               | TACAM R-2 (Romania)                                          | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/TACAM_R-2 |
| tacam_t60              | TACAM T-60 (Romania)                                         | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/TACAM_T-60 |
| toldi1                 | 38M Toldi I                                                  | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/38M_Toldi |
| toldi1_rocket          | 38M Toldi I with rocket launcher                             | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/38M_Toldi |
| toldi2                 | Toldi IIa                                                    | 3       |     | 3   | source   | https://en.wikipedia.org/wiki/38M_Toldi |
| turan1                 | 40M Turan I                                                  | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/40M_Tur%C3%A1n |
| turan2                 | 41M Turan II                                                 | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/40M_Tur%C3%A1n |
| turan2_vet             | 41M Turan II                                                 | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/40M_Tur%C3%A1n |
| turan3                 | 43M Turan III                                                | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/40M_Tur%C3%A1n |
| turan3_vet             | 43M Turan III                                                | 5       |     | 5   | source   | https://en.wikipedia.org/wiki/40M_Tur%C3%A1n |
| type93scout            | Type 93 armoured car (texture houkoku; in-game name Type 92) | 5 (4-6) |     | 5   | source   | https://en.wikipedia.org/wiki/Type_93_armoured_car |
| universal_carrier      | Universal Carrier                                            | 4       |     | 3   | source   | https://www.quartermastersection.com/british/afvs/335/UniversalCarrier |
| universal_carrier_ptrs | Universal Carrier, Soviet, PTRS rifle                        | 3       |     | 3   | estimate | https://www.quartermastersection.com/british/afvs/335/UniversalCarrier |
| veteran_tiger          | Tiger Ausf. E                                                | 5       |     | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=179 |
| wasp                   | Wasp Mk II flame carrier                                     | 2       |     | 2   | source   | https://losthistory.net/steelchariots/wasp.htm |
| welberwind             | Flakpanzer IV Wirbelwind                                     | 5       | 4   | 5   | source   | https://wwiitanks.co.uk/FORM-Tank_Data.php?I=163 |
| wespe                  | Wespe, Sd.Kfz. 124                                           | 5       | 4   | 5   | source   | https://panzerworld.com/wespe |
| wespe_ger2             | Wespe, Sd.Kfz. 124                                           | 5       | 4   | 5   | source   | https://panzerworld.com/wespe |
| zgkw303f               | 8 cm Raketen-Vielfachwerfer on SOMUA                         | 3       | 2   | 3   | estimate | https://www.flamesofwar.com/ |
| zis_30                 | ZiS-30 (57 mm ZiS-2 on Komsomolets)                          | 4 (4-5) |     | 4   | source   | https://en.wikipedia.org/wiki/ZiS-30 |
| zrinyi1                | 44M Zrinyi I (75 mm)                                         | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/43M_Zr%C3%ADnyi |
| zrinyi2                | 43M Zrinyi II (105 mm)                                       | 4       |     | 4   | source   | https://en.wikipedia.org/wiki/43M_Zr%C3%ADnyi |
| zsu37                  | ZSU-37                                                       | 6       | 4   | 6   | source   | https://en.wikipedia.org/wiki/ZSU-37 |
