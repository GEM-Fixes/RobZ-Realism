; robz_crews_41.inc - RobZ Realism: real crew sizes of the vehicles of the year 1941
; ===============================================================================================================
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically"
; Full record: BALANCE.md 0zzzzzzzzz_Y, notes/robz-crew-seats.md, notes/robz-open-items.md N-967.
;
; What it does: each line merges into the buy card of the same name and sets only the men in the vehicle. Price, group,
; tags and command points stay (a crewman costs 0 command points). "was" = men the shared card brings.
; Read last by units_41.set.
; Names must be all lower case (the game looks a repeated name up as typed, a capital letter makes a second, empty card).
; The seats are in the vehicle files. More men than seats would leave men beside the vehicle: change both together.
; ===============================================================================================================

{"captured_kv_2_hero(ger)"                 {content "kv2 ( mp/ger/tankman:5 mp/ger/tankman2:1 )"}                     }	; 6 men, was 4
{"captured_panzers_hero(rus)"              {content "pz3f_foreign ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 ) pz4d ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 )"} }	; 10 men, was 8
{"chi_ha_platoon_hero(jap)"                {content "chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 ) chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 ) chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 )"} }	; 12 men, was 15
{"crusader_squadron_hero(eng)"             {content "crusaderi ( mp/eng/tankman:4 mp/eng/tkman2_rev:1 ) crusaderi ( mp/eng/tankman:4 mp/eng/tkman2_rev:1 ) crusaderi ( mp/eng/tankman:4 mp/eng/tkman2_rev:1 ) crusaderics ( mp/eng/tankman:4 mp/eng/tkman2_rev:1 )"} }	; 20 men, was 16
{"crusaderi"                               {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"crusaderics"                             {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"dual_kv_1_mod_1940_hero(rus)"            {content "kv1_41 ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 ) kv1_41 ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 )"} }	; 10 men, was 8
{"dual_kv_2_hero(rus)"                     {content "kv2 ( mp/rus/tankman_41:5 mp/rus/tankman2_41:1 ) kv2 ( mp/rus/tankman_41:5 mp/rus/tankman2_41:1 )"} }	; 12 men, was 8
{"gun_carrier_3_inch"                      {content "* ( mp/eng/vehicle_supporter_40:5 )"}                            }	; 5 men, was 4
{"humber"                                  {content "* ( mp/eng/tankman:2 mp/eng/tankman2:1)"}                        }	; 3 men, was 4
{"jock_column_hero(eng)"                   {content "bedford ( mp/eng/veh_supp_smle:2 mp/eng/eng_inf42_sl:1 mp/eng/eng_mgun:1 mp/eng/eng_boys_rfl:1 mp/eng/eng_rifleman:5 ) bedford ( mp/eng/veh_supp_smle:2 ) pdr25 ( mp/eng/veh_supp_smle:2 ) humber ( mp/eng/tankman:2 mp/eng/tkman2_rev:1 )"} }	; 17 men, was 18
{"kv1_41"                                  {content "* ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1)"}                  }	; 5 men, was 4
{"kv2"                                     {content "* ( mp/rus/tankman_41:5 mp/rus/tankman2_41:1)"}                  }	; 6 men, was 4
{"kv_1_mod_1939_hero(rus)"                 {content "kv1_40 ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 )"}            }	; 5 men, was 4
{"lancia1zm"                               {content "* ( mp/axis_minor/axm_ita_tankman:4 mp/axis_minor/axm_ita_tankcommander:1)"} }	; 5 men, was 4
{"m3grant"                                 {content "* ( mp/eng/tankman:5 mp/eng/tankman2:1)"}                        }	; 6 men, was 4
{"np_sdkfz231_ss"                          {content "np_sdkfz231 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}       }	; 4 men, was 3
{"np_sdkfz250_7"                           {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz250_7_ss(ger_ss)"                {content "np_sdkfz250_7 ( mp/ger_ss/vehicle_supporter:5 )"}                }	; 5 men, was 4
{"np_sdkfz251_10"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz251_10_ss(ger_ss)"               {content "np_sdkfz251_10 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 4
{"np_sdkfz251_17"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 3
{"np_sdkfz251_17_ss(ger_ss)"               {content "np_sdkfz251_17 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 3
{"pz1"                                     {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 3
{"pz1_ss(ger_ss)"                          {content "pz1 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}               }	; 5 men, was 3
{"pz3"                                     {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3_ss(ger_ss)"                          {content "pz3 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}               }	; 5 men, was 4
{"pz3e"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3e_ss(ger_ss)"                         {content "pz3e ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz3f"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3f_ss(ger_ss)"                         {content "pz3f ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz3j"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3j_ss(ger_ss)"                         {content "pz3j ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz4d"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz4d_ss(ger_ss)"                         {content "pz4d ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz4e"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz4e_ss(ger_ss)"                         {content "pz4e ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"reconnaissance_group_lssah_hero(ger_ss)" {content "np_sdkfz8 ( mp/ger_ss/vehicle_supporter:2 ) flak18a ( mp/ger_ss/vehicle_supporter:2 ) sdkfz222 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 ) sdkfz222 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 ) np_sdkfz231 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"} }	; 14 men, was 11
{"sdkfz222"                                {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 2
{"sdkfz222_ss"                             {content "sdkfz222 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}          }	; 3 men, was 2
{"sdkfz223"                                {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 2
{"sdkfz223_ss"                             {content "sdkfz223 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}          }	; 3 men, was 2
{"ss_bo_gata_flame_tank_41_hero(jap)"      {content "ss-d ( mp/jap/tankman:4 mp/jap/tankman_t44:1 )"}                 }	; 5 men, was 4
{"tank_company_hero(jap)"                  {content "chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 ) chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 ) chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 ) chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 ) chi-ha57_41 ( mp/jap/tankman:3 mp/jap/tankman_t44:1 ) ha-go ( mp/jap/tankman:2 mp/jap/tankman_t44:1 ) ha-go ( mp/jap/tankman:2 mp/jap/tankman_t44:1 )"} }	; 26 men, was 31
{"type_89_150mm_hero(jap)"                 {content "type_89 ( mp/jap/vehicle_supporter:2 ) ss-ki ( mp/jap/vehicle_supporter:5 )"} }	; 7 men, was 4
{"universal_carrier"                       {content "* ( mp/eng/vehicle_supporter_40:3 )"}                            }	; 3 men, was 2
