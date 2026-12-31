; robz_crews_44.inc - RobZ Realism: real crew sizes of the vehicles of the years 1944 and 44-45
; ===============================================================================================================
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically"
; Full record: BALANCE.md 0zzzzzzzzz_Y, notes/robz-crew-seats.md, notes/robz-open-items.md N-968.
;
; What it does: each line merges into the buy card of the same name and sets only the men in the vehicle. Price, group,
; tags and command points stay (a crewman costs 0 command points). "was" = men the shared card brings.
; Read last by units_44-45.set, the list of the single year 1944 and of the mode 44-45 (owner 2026-12-31: "44-45 can change for crew count").
; Names must be all lower case (the game looks a repeated name up as typed, a capital letter makes a second, empty card).
; The seats are in the vehicle files. More men than seats would leave men beside the vehicle: change both together.
; ===============================================================================================================

{"2x_elite_type_4_75mm_aa_gun_crews_hero(jap)" {content "ss-ki ( mp/jap/elite_vehicle_supporter:5 ) ss-ki ( mp/jap/elite_vehicle_supporter:5 ) type4_75mm_elite ( mp/jap/elite_vehicle_supporter:2 ) type4_75mm_elite ( mp/jap/elite_vehicle_supporter:2 )"} }	; 14 men, was 8
{"beutepanzer_t_34_85_hero(ger2)"          {content "t34_3_ger2 ( mp/ger2/tankman:4 mp/ger2/tankman2:1 )"}            }	; 5 men, was 4
{"british_crocodile_hero(usa)"             {content "churchill_crocodile ( mp/usa/tankman:4 mp/usa/tankman2:1 )"}     }	; 5 men, was 4
{"brummbar_early"                          {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"brummbar_ss(ger_ss)"                     {content "brummbar_early ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}    }	; 5 men, was 4
{"bt42"                                    {content "* ( mp/axis_minor/axm_fin_tankman:2 mp/axis_minor/axm_fin_tank_commander:1)"} }	; 3 men, was 4
{"chi-ha57"                                {content "* ( mp/jap/tankman:3 mp/jap/tankman2:1)"}                        }	; 4 men, was 5
{"chi-he"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"chi-nu"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"churchill_avre"                          {content "* ( mp/eng/tankman:5 mp/eng/tankman2:1)"}                        }	; 6 men, was 4
{"churchill_avre_hero(eng)"                {content "churchill_avre ( mp/eng/tankman:5 mp/eng/vet_tankman2:1 )"}      }	; 6 men, was 4
{"churchill_crocodile"                     {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"churchill_crocodile_hero(eng)"           {content "churchill_crocodile ( mp/eng/tankman:4 mp/eng/vet_tankman2:1 )"} }	; 5 men, was 4
{"churchill_mk_ix"                         {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"churchill_mk_v_cs"                       {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"churchill_mk_vii"                        {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"cometa34"                                {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"cometa34_elite_gun"                      {content "* ( mp/eng/elite_tankman:1 mp/eng/tankman2:3 mp/eng/vet_tankman:1)"} }	; 5 men, was 4
{"cromwell_mk_iv_seq(eng)"                 {content "cromwell_mk_iv ( mp/eng/tankman:4 mp/eng/tankman2:1)"}           }	; 5 men, was 4
{"cromwell_mk_iv_seqx2(eng)"               {content "cromwell_mk_iv ( mp/eng/tankman:4 mp/eng/tankman2:1) cromwell_mk_iv ( mp/eng/tankman:4 mp/eng/tankman2:1)"} }	; 10 men, was 8
{"cromwell_mk_vi"                          {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"cromwell_mk_vi_hero(eng)"                {content "cromwell_mk_vi ( mp/eng/tankman:4 mp/eng/tankman2:1 )"}          }	; 5 men, was 4
{"cromwell_mk_vii_seq(eng)"                {content "cromwell_mk_vii ( mp/eng/tankman:4 mp/eng/tankman2:1)"}          }	; 5 men, was 4
{"cromwell_mk_vii_seqx2(eng)"              {content "cromwell_mk_vii ( mp/eng/tankman:4 mp/eng/tankman2:1) cromwell_mk_vii ( mp/eng/tankman:4 mp/eng/tankman2:1)"} }	; 10 men, was 8
{"cromwell_mk_viii"                        {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"crusaderaa2"                             {content "* ( mp/eng/tankman:3 mp/eng/tankman2:1)"}                        }	; 4 men, was 3
{"dual_ot_34s_w_tank_riders_hero(rus)"     {content "ot34_2 ( mp/rus/tankman:2 mp/rus/tankman:1 mp/rus/rus_tank_rider_pzf60:4 ) ot34_2 ( mp/rus/tankman:2 mp/rus/tankman:1 mp/rus/rus_tank_rider_pzf60:4 )"} }	; 14 men, was 16
{"elefant"                                 {content "* ( mp/ger/tankman:5 mp/ger/tankman2:1)"}                        }	; 6 men, was 4
{"elefant_ger2"                            {content "* ( mp/ger2/tankman:5 mp/ger2/tankman2:1)"}                      }	; 6 men, was 4
{"elite_is_2_hero(rus_guard)"              {content "is2_elite ( mp/rus_guard/elite_tankman:3 mp/rus_guard/elite_tankman2:1 )"}}	; 4 men, was 5; sold in 44-45 only
{"elite_t_34_85_hero(rus_guard)"           {content "t34_3_elite ( mp/rus_guard/elite_tankman:4 mp/rus_guard/elite_tankman2:1 )"} }	; 5 men, was 4
{"flak_assault_group_hero(ger_ss)"         {content "np_sdkfz251_17 ( mp/ger_ss/vehicle_supporter:5 ) np_sdkfz251_17 ( mp/ger_ss/vehicle_supporter:5 ) np_sdkfz251_17 ( mp/ger_ss/vehicle_supporter:5 ) mp/ger_ss/ss_pzgren_sl_stg:1 mp/ger_ss/ss_pzg_asst_pf60:1 mp/ger_ss/ss_pzgren_stg:1 mp/ger_ss/ss_pzgren_pzfst_sa:1 mp/ger_ss/ss_pzgren_pzfst:1 mp/ger_ss/ss_pzgren_mg:2 mp/ger_ss/ss_pzgren_mg_asst:2"} }	; 24 men, was 18
{"grant_m3"                                {content "* ( mp/eng/tankman:6 mp/eng/tankman2:1)"}                        }	; 7 men, was 5; sold in 44-45 only
{"grant_m3_44"                             {content "* ( mp/eng/tankman:6 mp/eng/tankman2:1)"}                        }	; 7 men, was 5
{"grant_m3r"                               {content "* ( mp/rus/tankman:6 mp/rus/tankman2:1)"}                        }	; 7 men, was 5
{"gun_carrier_3_inch"                      {content "* ( mp/eng/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"ha-to"                                   {content "* ( mp/jap/vehicle_supporter:7 )"}                               }	; 7 men, was 5
{"ho-i"                                    {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ho-ni1"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 3
{"ho-ni2"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 3
{"ho-ni_3"                                 {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ho-ro"                                   {content "* ( mp/jap/tankman:5 mp/jap/tankman2:1)"}                        }	; 6 men, was 3
{"ho_ni_3_hero(jap)"                       {content "ho-ni_3 ( mp/jap/tankman:4 mp/jap/tankman2:1 )"}                 }	; 5 men, was 4
{"ho_ri_1_hero(jap)"                       {content "ho-ri_1 ( mp/jap/tankman:5 mp/jap/tankman2:1 )"}                 }	; 6 men, was 4
{"humber"                                  {content "* ( mp/eng/tankman:2 mp/eng/tankman2:1)"}                        }	; 3 men, was 4
{"hummel"                                  {content "* ( mp/ger/tankman:5 mp/ger/tankman2:1)"}                        }	; 6 men, was 4
{"hummel_ss(ger_ss)"                       {content "hummel ( mp/ger_ss/tankman:5 mp/ger_ss/tankman2:1 )"}            }	; 6 men, was 4
{"is2_44"                                  {content "* ( mp/rus/tankman:3 mp/rus/tankman2:1)"}                        }	; 4 men, was 5
{"is2_guard_44"                            {content "* ( mp/rus_guard/tankman:3 mp/rus_guard/tankman2:1)"}            }	; 4 men, was 5
{"isu122_44"                               {content "* ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                        }	; 5 men, was 4
{"isu122_guard_44"                         {content "* ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1)"}            }	; 5 men, was 4
{"isu_122_hero(rus)"                       {content "isu122 ( mp/rus/tankman:4 mp/rus/tankman2:1 )"}                  }	; 5 men, was 4; sold in 44-45 only
{"jagdpanther"                             {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"jagdpanther_ss"                          {content "jagdpanther_ss ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}    }	; 5 men, was 4
{"jagdpanther_vet"                         {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 4
{"jagdtiger"                               {content "* ( mp/ger/tankman:5 mp/ger/tankman2:1)"}                        }	; 6 men, was 4
{"kblitz"                                  {content "kblitz ( mp/ger/tankman:4 mp/ger/tankman2:1 )"}                  }	; 5 men, was 4
{"kv1s"                                    {content "* ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                        }	; 5 men, was 4
{"kv1s_guard"                              {content "* ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1)"}            }	; 5 men, was 4
{"kv2"                                     {content "* ( mp/rus/tankman:5 mp/rus/tankman2:1)"}                        }	; 6 men, was 4
{"lancia1zm"                               {content "* ( mp/axis_minor/axm_ita_tankman:4 mp/axis_minor/axm_ita_tankcommander:1)"} }	; 5 men, was 4
{"lend_lease_apc_hero(rus_guard)"          {content "universal_carrier_ptrs ( mp/rus_guard/vehicle_supporter:3 mp/rus_guard/tankman:0 )"} }	; 3 men, was 2
{"lend_lease_m17_hero(rus_guard)"          {content "m16 ( mp/rus_guard/vehicle_supporter:5 )"}                       }	; 5 men, was 3
{"m12gmc"                                  {content "* ( mp/usa/tankman:5 mp/usa/tankman2:1)"}                        }	; 6 men, was 4
{"m15_contraereo"                          {content "* ( mp/axis_minor/axm_ita_tankman:2 mp/axis_minor/axm_ita_tankcommander:1)"} }	; 3 men, was 2
{"m16"                                     {content "* ( mp/usa/vehicle_supporter:5 )"}                               }	; 5 men, was 3
{"m16(rus)"                                {content "m16 ( mp/rus/vehicle_supporter:5 )"}                             }	; 5 men, was 3
{"m20"                                     {content "* ( mp/usa/vehicle_supporter:4 )"}                               }	; 4 men, was 2
{"m24"                                     {content "* ( mp/usa/tankman:4 mp/usa/tankman2:1)"}                        }	; 5 men, was 4
{"m4a3c"                                   {content "* ( mp/usa/tankman:4 mp/usa/tankman2:1)"}                        }	; 5 men, was 4
{"m4a4_firefly"                            {content "* ( mp/eng/tankman:3 mp/eng/tankman2:1)"}                        }	; 4 men, was 5
{"m4a4_firefly_elite_gun"                  {content "* ( mp/eng/elite_tankman:1 mp/eng/tankman2:2 mp/eng/vet_tankman:1)"} }	; 4 men, was 5
{"m4halftrack"                             {content "* ( mp/usa/vehicle_supporter:6 )"}                               }	; 6 men, was 5
{"m7"                                      {content "* ( mp/usa/tankman:6 mp/usa/tankman2:1)"}                        }	; 7 men, was 4
{"m7_eng"                                  {content "* ( mp/eng/tankman:6 mp/eng/tankman2:1)"}                        }	; 7 men, was 4
{"m8grayhound"                             {content "* ( mp/usa/tankman:3 mp/usa/tankman2:1)"}                        }	; 4 men, was 3
{"marika_platoon_hero(axis_minor)"         {content "nimrod ( mp/axis_minor/axm_hun_tankman:5 mp/axis_minor/axm_hun_tankcommander:1 ) nimrod ( mp/axis_minor/axm_hun_tankman:5 mp/axis_minor/axm_hun_tankcommander:1 ) mp/axis_minor/axm_hun_squadleader_smg:1 mp/axis_minor/axm_hun_smg_ppsh:4 mp/axis_minor/axm_hun_smg_danuvia:4"} }	; 21 men, was 19
{"medium_tank_platoon_hero(jap)"           {content "chi-he ( mp/jap/tankman:4 mp/jap/tankman2:1 ) chi-he ( mp/jap/tankman:4 mp/jap/tankman2:1 ) chi-he ( mp/jap/tankman:4 mp/jap/tankman2:1 ) chi-he ( mp/jap/tankman:4 mp/jap/tankman2:1 ) chi-he ( mp/jap/tankman:4 mp/jap/tankman2:1 )"} }	; 25 men, was 20
{"mk4"                                     {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"mk4(rus_guard)"                          {content "mk4_foreign ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 )"} }	; 5 men, was 4
{"mk6"                                     {content "* ( mp/eng/tankman:2 mp/eng/tankman2:1)"}                        }	; 3 men, was 4
{"nashorn"                                 {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"nashorn_ger2"                            {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 4
{"nashorn_ss"                              {content "nashorn_ss ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}        }	; 5 men, was 4
{"nimrod"                                  {content "* ( mp/axis_minor/axm_hun_tankman:5 mp/axis_minor/axm_hun_tankcommander:1)"} }	; 6 men, was 5
{"np_m15a1"                                {content "* ( mp/usa/vehicle_supporter:7 )"}                               }	; 7 men, was 5
{"np_sdkfz231_ss"                          {content "np_sdkfz231 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}       }	; 4 men, was 3
{"np_sdkfz234_1"                           {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 3
{"np_sdkfz234_1_ss(ger_ss)"                {content "np_sdkfz234_1 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}     }	; 4 men, was 3
{"np_sdkfz234_3"                           {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 3
{"np_sdkfz234_3_ss(ger_ss)"                {content "np_sdkfz234_3 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}     }	; 4 men, was 3
{"np_sdkfz234_4"                           {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 3; sold in 44-45 only
{"np_sdkfz250_7"                           {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz250_7_ss(ger_ss)"                {content "np_sdkfz250_7 ( mp/ger_ss/vehicle_supporter:5 )"}                }	; 5 men, was 4
{"np_sdkfz251_10"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz251_10_ss(ger_ss)"               {content "np_sdkfz251_10 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 4
{"np_sdkfz251_17"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 3
{"np_sdkfz251_17(ger2)"                    {content "np_sdkfz251_17 ( mp/ger2/vehicle_supporter:5 )"}                 }	; 5 men, was 3
{"np_sdkfz251_17_ss(ger_ss)"               {content "np_sdkfz251_17 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 3
{"np_t15"                                  {content "* ( mp/usa/vehicle_supporter:5 )"}                               }	; 5 men, was 4; sold in 44-45 only
{"np_t15_42"                               {content "* ( mp/usa/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_t19"                                  {content "* ( mp/usa/tankman:7 mp/usa/tankman2:0)"}                        }	; 7 men, was 5
{"np_t48"                                  {content "* ( mp/usa/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_t48(rus)"                             {content "np_t48 ( mp/rus/vehicle_supporter:5 )"}                          }	; 5 men, was 4
{"np_t48(rus_guard)"                       {content "np_t48 ( mp/rus_guard/vehicle_supporter:5 )"}                    }	; 5 men, was 4
{"one_veteran_155mm_gmc_m12_hero(usa)"     {content "m12gmc_vet ( mp/usa/tankman:6 mp/usa/tankman2:0 )"}              }	; 6 men, was 2
{"ostwind"                                 {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"ostwind_ger2"                            {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 4
{"ot34_2"                                  {content "* ( mp/rus/tankman:2 mp/rus/tankman2:1)"}                        }	; 3 men, was 4
{"panzerjager_tiger_ausf_b_jagdtiger_veteran_hero(ger2)" {content "jagdtiger_ger2 ( mp/ger2/tankman:5 mp/ger2/tankman2:1 )"}        }	; 6 men, was 4
{"parkers_crossroads_hero(usa)"            {content "m2a1l ( mp/usa/vehicle_supporter:2 ) m16 ( mp/usa/vehicle_supporter:5 )"} }	; 7 men, was 5
{"pz1_ger2"                                {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 3
{"pz2l"                                    {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 3
{"pz2l_ger2"                               {content "pz2l ( mp/ger2/tankman:3 mp/ger2/tankman2:1 )"}                  }	; 4 men, was 3
{"pz2l_ss(ger_ss)"                         {content "pz2l ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}              }	; 4 men, was 3
{"pz3_ger2"                                {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 4
{"pz3_m"                                   {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3_m_flamer"                            {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 4
{"pz3_m_ss"                                {content "pz3_m_ss ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}          }	; 5 men, was 4
{"pz3n"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3n_ss"                                 {content "pz3n_ss ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}           }	; 5 men, was 4
{"pz4g_ss"                                 {content "pz4g ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz6h_ss(ger_ss)"                         {content "pz6h ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pzkpfw756"                               {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 4; sold in 44-45 only
{"pzkpfw756_43"                            {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 4
{"sdkfz223"                                {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 2
{"sdkfz223_ss"                             {content "sdkfz223 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}          }	; 3 men, was 2
{"sdkfz234"                                {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 3
{"sdkfz234_1"                              {content "* ( mp/ger2/tankman:3 mp/ger2/tankman2:1)"}                      }	; 4 men, was 3
{"sdkfz234_3"                              {content "* ( mp/ger2/tankman:3 mp/ger2/tankman2:1)"}                      }	; 4 men, was 3
{"sdkfz234_ger2"                           {content "* ( mp/ger2/tankman:3 mp/ger2/tankman2:1)"}                      }	; 4 men, was 3
{"sdkfz234_ss(ger_ss)"                     {content "sdkfz234 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}          }	; 4 men, was 3
{"sdkfz4"                                  {content "* ( mp/ger/tankman:3 mp/ger/tankman2:0)"}                        }	; 3 men, was 2
{"sdkfz4_ss(ger_ss)"                       {content "sdkfz4 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:0 )"}            }	; 3 men, was 2
{"sdkfz_234_3_hero(ger2)"                  {content "sdkfz234_3 ( mp/ger2/tankman:3 mp/ger2/tankman2:1 )"}            }	; 4 men, was 3
{"sdkfz_234_4_hero(ger2)"                  {content "sdkfz234_4 ( mp/ger2/tankman:3 mp/ger2/tankman2:1 )"}            }	; 4 men, was 3
{"skink_hero(eng)"                         {content "skink ( mp/eng/tankman:4 mp/eng/tankman2:1 )"}                   }	; 5 men, was 4
{"ss-d"                                    {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ss-ki_single"                            {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ss_bo_gata_flame_tank_hero(jap)"         {content "ss-d ( mp/jap/tankman:4 mp/jap/tankman2:1 )"}                    }	; 5 men, was 4
{"staghound"                               {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"staghound_mk_iii_hero(eng)"              {content "staghound_e1 ( mp/eng/tankman:4 mp/eng/vet_tankman2:1 )"}        }	; 5 men, was 4
{"stuh42"                                  {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 5
{"stuh42_ss(ger_ss)"                       {content "stuh42 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}            }	; 4 men, was 5
{"stuh42_vet"                              {content "* ( mp/ger2/tankman:3 mp/ger2/tankman2:1)"}                      }	; 4 men, was 5
{"stuh_42_hero(ger)"                       {content "stuh42 ( mp/ger/tankman:3 mp/ger/tankman2:1 )"}                  }	; 4 men, was 5
{"sturmpanzer_iv_brummbar_late_production_hero(ger2)" {content "brummbar ( mp/ger2/tankman:4 mp/ger2/tankman2:1 )"}              }	; 5 men, was 4
{"sturmpanzer_iv_stupa_early_hero(ger_ss)" {content "brummbar_early ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}    }	; 5 men, was 4
{"sturmtiger_hero(ger)"                    {content "sturmtiger ( mp/ger/tankman:4 mp/ger/tankman2:1 )"}              }	; 5 men, was 4
{"su122"                                   {content "* ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                        }	; 5 men, was 4
{"su122_guard(rus_guard)"                  {content "su122 ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 )"}       }	; 5 men, was 4
{"su152"                                   {content "* ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                        }	; 5 men, was 4
{"t34_3_fin"                               {content "* ( mp/axis_minor/axm_fin_tankman:4 mp/axis_minor/axm_fin_tank_commander:1)"} }	; 5 men, was 4
{"t34_3_guard"                             {content "* ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1)"}            }	; 5 men, was 4
{"t34_3_riders(rus)"                       {content "t34_3 ( mp/rus/tankman:4 mp/rus/tankman2:1 mp/rus/rus_shock_smg:4 )"} }	; 9 men, was 8
{"t34_3_riders(rus_guard)"                 {content "t34_3_guard ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 mp/rus_guard/guards_shock_smg3:4 )"} }	; 9 men, was 8
{"t34_3_seq(rus)"                          {content "t34_3 ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                    }	; 5 men, was 4
{"t34_3_seqx2(rus)"                        {content "t34_3 ( mp/rus/tankman:4 mp/rus/tankman2:1) t34_3 ( mp/rus/tankman:4 mp/rus/tankman2:1)"} }	; 10 men, was 8
{"t4_75mm_towed"                           {content "ss-ki ( mp/jap/vehicle_supporter:5 ) type4_75mm ( mp/jap/vehicle_supporter:2 )"} }	; 7 men, was 4
{"t96_150mm_towed"                         {content "ss-ki ( mp/jap/vehicle_supporter:5 ) type96_150mm ( mp/jap/vehicle_supporter:2 )"} }	; 7 men, was 4
{"t_34_85_hero(rus)"                       {content "t34_3 ( mp/rus/tankman:4 mp/rus/tankman2:1 )"}                   }	; 5 men, was 4
{"tennis_court_tank_hero(eng)"             {content "grant_m3_44 ( mp/eng/tankman:6 mp/eng/tankman2:1 ) mp/eng/eng_squadleader:1 mp/eng/eng_squadleader_asst:1 mp/eng/eng_rifleman_smoke:4 mp/eng/eng_rifle_grenadier:1 mp/eng/eng_mgun:1 mp/eng/eng_mgun_asst:1 mp/eng/eng_piat_rifle:1"} }	; 17 men, was 15
{"thionville_raiders_hero(usa)"            {content "m8grayhound ( mp/usa/tankman:3 mp/usa/tankman2:1 ) np_willysmb ( mp/usa/vehicle_supporter:3 ) np_willysmb ( mp/usa/vehicle_supporter:3 )"} }	; 10 men, was 9
{"three_heavy_infantry_tanks_hero(eng)"    {content "churchill_mk_vii ( mp/eng/tankman:4 mp/eng/vet_tankman2:1 ) churchill_mk_vii ( mp/eng/tankman:4 mp/eng/vet_tankman2:1 ) churchill_mk_v_cs ( mp/eng/tankman:4 mp/eng/vet_tankman2:1 )"} }	; 15 men, was 12
{"two_m7_priest_artillery_tanks_hero(usa)" {content "m7 ( mp/usa/tankman:7 mp/usa/tankman2:0 ) m7 ( mp/usa/tankman:7 mp/usa/tankman2:0 )"} }	; 14 men, was 8
{"type_89_towed"                           {content "ss-ki ( mp/jap/vehicle_supporter:5 ) type_89 ( mp/jap/vehicle_supporter:2 )"} }	; 7 men, was 4
{"universal_carrier(rus)"                  {content "universal_carrier ( mp/rus/vehicle_supporter:3 )"}               }	; 3 men, was 2
{"universal_carrier(rus_guard)"            {content "universal_carrier ( mp/rus_guard/vehicle_supporter:3 )"}         }	; 3 men, was 2
{"universal_carrier_seq(eng)"              {content "universal_carrier ( mp/eng/vehicle_supporter:3 )"}               }	; 3 men, was 2
{"universal_carrier_seqx2(eng)"            {content "universal_carrier ( mp/eng/vehicle_supporter:3 ) universal_carrier ( mp/eng/vehicle_supporter:3 )"} }	; 6 men, was 4
{"veteran_jagdpanzer_v_jagdpanther_hero(ger_ss)" {content "jagdpanther_vet ( mp/ger_ss/vet_tankman:4 mp/ger_ss/vet_tankman2:1 )"} }	; 5 men, was 4
{"veteran_m4a4_firefly_hero(eng)"          {content "m4a4_firefly_tulip ( mp/eng/vet_tankman:3 mp/eng/vet_tankman2:1 )"} }	; 4 men, was 5
{"welberwind"                              {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"welberwind(ger2)"                        {content "welberwind ( mp/ger2/tankman:4 mp/ger2/tankman2:1 )"}            }	; 5 men, was 4
{"welberwind(ger_ss)"                      {content "welberwind ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}        }	; 5 men, was 4
{"wespe"                                   {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"wespe_ger2"                              {content "* ( mp/ger2/tankman:4 mp/ger2/tankman2:1)"}                      }	; 5 men, was 4
{"wespe_ss(ger_ss)"                        {content "wespe ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}             }	; 5 men, was 4
{"zgkw303f_ss(ger_ss)"                     {content "zgkw303f ( mp/ger_ss/vehicle_supporter:3 )"}                     }	; 3 men, was 2
