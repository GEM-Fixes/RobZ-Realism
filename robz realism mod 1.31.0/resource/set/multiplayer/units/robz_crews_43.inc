; robz_crews_43.inc - RobZ Realism: real crew sizes of the vehicles of the year 1943
; ===============================================================================================================
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically"
; Full record: BALANCE.md 0zzzzzzzzz_Y, notes/robz-crew-seats.md, notes/robz-open-items.md N-968.
;
; What it does: each line merges into the buy card of the same name and sets only the men in the vehicle. Price, group,
; tags and command points stay (a crewman costs 0 command points). "was" = men the shared card brings.
; Read last by units_43.set.
; Names must be all lower case (the game looks a repeated name up as typed, a capital letter makes a second, empty card).
; The seats are in the vehicle files. More men than seats would leave men beside the vehicle: change both together.
; ===============================================================================================================

{"brummbar_early"                          {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"brummbar_ss(ger_ss)"                     {content "brummbar_early ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}    }	; 5 men, was 4
{"bt42_42"                                 {content "* ( mp/axis_minor/axm_fin_tankman:2 mp/axis_minor/axm_fin_tank_commander:1)"} }	; 3 men, was 4
{"captured_panzers_43_hero(rus)"           {content "pz3_m_foreign ( mp/rus/tankman:4 mp/rus/tankman2:1 ) pz3_m_foreign ( mp/rus/tankman:4 mp/rus/tankman2:1 ) pz4g_foreign ( mp/rus/tankman:4 mp/rus/tankman2:1 )"} }	; 15 men, was 12
{"chi-ha57"                                {content "* ( mp/jap/tankman:3 mp/jap/tankman2:1)"}                        }	; 4 men, was 5
{"chi-he"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"churchill_avre_43_hero(eng)"             {content "churchill_avre ( mp/eng/tankman:5 mp/eng/tankman2:1 )"}          }	; 6 men, was 4
{"crusaderaa2"                             {content "* ( mp/eng/tankman:3 mp/eng/tankman2:1)"}                        }	; 4 men, was 3
{"dual_bt_42_hero(axis_minor)"             {content "bt42_42 ( mp/axis_minor/axm_fin_tankman:2 mp/axis_minor/axm_fin_tank_commander:1 ) bt42_42 ( mp/axis_minor/axm_fin_tankman:2 mp/axis_minor/axm_fin_tank_commander:1 )"} }	; 6 men, was 8
{"dual_churchill_mk_iv_hero(rus_guard)"    {content "mk4_42 ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 ) mk4_42 ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 )"} }	; 10 men, was 8
{"dual_ho_ni_1_hero(jap)"                  {content "ho-ni1 ( mp/jap/tankman:4 mp/jap/tankman2:1 ) ho-ni1 ( mp/jap/tankman:4 mp/jap/tankman2:1 )"} }	; 10 men, was 6
{"dual_ho_ni_2_hero(jap)"                  {content "ho-ni2 ( mp/jap/tankman:4 mp/jap/tankman2:1 ) ho-ni2 ( mp/jap/tankman:4 mp/jap/tankman2:1 )"} }	; 10 men, was 6
{"dual_nashorn_hero(ger)"                  {content "nashorn ( mp/ger/tankman:4 mp/ger/tankman2:1 ) nashorn ( mp/ger/tankman:4 mp/ger/tankman2:1 )"} }	; 10 men, was 8
{"dual_ot_34s_w_tank_riders_43_hero(rus)"  {content "ot34_2 ( mp/rus/tankman:2 mp/rus/tankman2:1 mp/rus/rus_smg:4 ) ot34_2 ( mp/rus/tankman:2 mp/rus/tankman2:1 mp/rus/rus_smg:4 )"} }	; 14 men, was 16
{"dual_su_152_hero(rus)"                   {content "su152 ( mp/rus/tankman:4 mp/rus/tankman2:1 ) su152 ( mp/rus/tankman:4 mp/rus/tankman2:1 )"} }	; 10 men, was 8
{"dual_su_57_hero(rus)"                    {content "np_t48 ( mp/rus/vehicle_supporter:5 ) np_t48 ( mp/rus/vehicle_supporter:5 )"} }	; 10 men, was 8
{"dual_tiger_kursk_hero(ger_ss)"           {content "pz6h ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 ) pz6h ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"} }	; 10 men, was 8
{"dual_type_96_150mm_hero(jap)"            {content "type96_150mm ( mp/jap/vehicle_supporter:2 ) type96_150mm ( mp/jap/vehicle_supporter:2 ) ss-ki ( mp/jap/vehicle_supporter:5 ) ss-ki ( mp/jap/vehicle_supporter:5 )"} }	; 14 men, was 8
{"early_panzerwerfer_42_hero(ger_ss)"      {content "sdkfz4 ( mp/ger_ss/tankman:3 )"}                                 }	; 3 men, was 2
{"early_puma_hero(ger_ss)"                 {content "sdkfz234 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}          }	; 4 men, was 3
{"elefant"                                 {content "* ( mp/ger/tankman:5 mp/ger/tankman2:1)"}                        }	; 6 men, was 4
{"flammpanzer_iii_and_panzer_iv_hero(ger)" {content "pz3_m_flamer ( mp/ger/tankman:2 mp/ger/tankman2:1 ) pz4h ( mp/ger/tankman:4 mp/ger/tankman2:1 )"} }	; 8 men, was 9
{"grant_m3"                                {content "* ( mp/eng/tankman:6 mp/eng/tankman2:1)"}                        }	; 7 men, was 5
{"grant_m3(usa)"                           {content "grant_m3 ( mp/usa/tankman:6 mp/usa/tankman2:1 )"}                }	; 7 men, was 5
{"grant_m3r"                               {content "* ( mp/rus/tankman:6 mp/rus/tankman2:1)"}                        }	; 7 men, was 5
{"gun_carrier_3_inch"                      {content "* ( mp/eng/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"ha-to"                                   {content "* ( mp/jap/vehicle_supporter:7 )"}                               }	; 7 men, was 5
{"ho-i"                                    {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ho-ni1"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 3
{"ho-ni2"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 3
{"ho-ro"                                   {content "* ( mp/jap/tankman:5 mp/jap/tankman2:1)"}                        }	; 6 men, was 3
{"humber"                                  {content "* ( mp/eng/tankman:2 mp/eng/tankman2:1)"}                        }	; 3 men, was 4
{"hummel"                                  {content "* ( mp/ger/tankman:5 mp/ger/tankman2:1)"}                        }	; 6 men, was 4
{"hummel_ss(ger_ss)"                       {content "hummel ( mp/ger_ss/tankman:5 mp/ger_ss/tankman2:1 )"}            }	; 6 men, was 4
{"kasserine_rearguard_hero(eng)"           {content "mk3_43 ( mp/eng/tankman:3 mp/eng/tankman2:1 ) mk3_43 ( mp/eng/tankman:3 mp/eng/tankman2:1 ) mk6_43 ( mp/eng/tankman:2 mp/eng/tankman2:1 )"} }	; 11 men, was 12
{"kv1s"                                    {content "* ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                        }	; 5 men, was 4
{"kv1s_guard"                              {content "* ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1)"}            }	; 5 men, was 4
{"kv2"                                     {content "* ( mp/rus/tankman:5 mp/rus/tankman2:1)"}                        }	; 6 men, was 4
{"lancia1zm"                               {content "* ( mp/axis_minor/axm_ita_tankman:4 mp/axis_minor/axm_ita_tankcommander:1)"} }	; 5 men, was 4
{"lend_lease_apc_hero(rus_guard)"          {content "universal_carrier_ptrs ( mp/rus_guard/vehicle_supporter:3 mp/rus_guard/tankman:0 )"} }	; 3 men, was 2
{"m12gmc"                                  {content "* ( mp/usa/tankman:5 mp/usa/tankman2:1)"}                        }	; 6 men, was 4
{"m16"                                     {content "* ( mp/usa/vehicle_supporter:5 )"}                               }	; 5 men, was 3
{"m20"                                     {content "* ( mp/usa/vehicle_supporter:4 )"}                               }	; 4 men, was 2
{"m3_lee_platoon_43_hero(usa)"             {content "grant_m3 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 ) grant_m3 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 ) grant_m3 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 )"} }	; 21 men, was 15
{"m4halftrack"                             {content "* ( mp/usa/vehicle_supporter:6 )"}                               }	; 6 men, was 5
{"m7"                                      {content "* ( mp/usa/tankman:6 mp/usa/tankman2:1)"}                        }	; 7 men, was 4
{"m7_eng"                                  {content "* ( mp/eng/tankman:6 mp/eng/tankman2:1)"}                        }	; 7 men, was 4
{"m8grayhound"                             {content "* ( mp/usa/tankman:3 mp/usa/tankman2:1)"}                        }	; 4 men, was 3
{"m_division_tank_group_hero(axis_minor)"  {content "pz4g_foreign ( mp/axis_minor/axm_ita_tankman:4 mp/axis_minor/axm_ita_tankcommander:1 ) pz4g_foreign ( mp/axis_minor/axm_ita_tankman:4 mp/axis_minor/axm_ita_tankcommander:1 ) pz3n ( mp/axis_minor/axm_ita_tankman:4 mp/axis_minor/axm_ita_tankcommander:1 ) stug3g ( mp/axis_minor/axm_ita_tankcommander:1 mp/axis_minor/axm_ita_tankman:3 )"} }	; 19 men, was 16
{"mk4_42"                                  {content "mk4_43 ( mp/eng/tankman:4 mp/eng/tankman2:1 )"}                  }	; 5 men, was 4
{"mk4_42(rus_guard)"                       {content "mk4_42 ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 )"}      }	; 5 men, was 4
{"mk6_42"                                  {content "mk6_43 ( mp/eng/tankman:2 mp/eng/tankman2:1 )"}                  }	; 3 men, was 4
{"nashorn"                                 {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"nashorn_ss"                              {content "nashorn ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}           }	; 5 men, was 4
{"nimrod"                                  {content "* ( mp/axis_minor/axm_hun_tankman:5 mp/axis_minor/axm_hun_tankcommander:1)"} }	; 6 men, was 5
{"np_m15a1"                                {content "* ( mp/usa/vehicle_supporter:7 )"}                               }	; 7 men, was 5
{"np_sdkfz231_ss"                          {content "np_sdkfz231 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}       }	; 4 men, was 3
{"np_sdkfz250_7"                           {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz250_7_ss(ger_ss)"                {content "np_sdkfz250_7 ( mp/ger_ss/vehicle_supporter:5 )"}                }	; 5 men, was 4
{"np_sdkfz251_10"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz251_10_ss(ger_ss)"               {content "np_sdkfz251_10 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 4
{"np_sdkfz251_17"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 3
{"np_sdkfz251_17_ss(ger_ss)"               {content "np_sdkfz251_17 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 3
{"np_t15_42"                               {content "* ( mp/usa/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_t19"                                  {content "* ( mp/usa/tankman:7 mp/usa/tankman2:0)"}                        }	; 7 men, was 5
{"np_t48_43"                               {content "* ( mp/usa/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"ot34_2"                                  {content "* ( mp/rus/tankman:2 mp/rus/tankman2:1)"}                        }	; 3 men, was 4
{"panzerkampfwagen_756r_hero(ger)"         {content "pzkpfw756_43 ( mp/ger/tankman:4 mp/ger/tankman2:1 )"}            }	; 5 men, was 4
{"panzerwerfer_42_hero(ger)"               {content "sdkfz4 ( mp/ger/tankman:3 )"}                                    }	; 3 men, was 2
{"pz1"                                     {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 3
{"pz1_ss(ger_ss)"                          {content "pz1 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}               }	; 5 men, was 3
{"pz2l"                                    {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 3
{"pz2l_ss(ger_ss)"                         {content "pz2l ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}              }	; 4 men, was 3
{"pz3_l"                                   {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3_l_ss(ger_ss)"                        {content "pz3_l ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}             }	; 5 men, was 4
{"pz3_m"                                   {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3_m_flamer"                            {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 4
{"pz3_m_flamer_ss(ger_ss)"                 {content "pz3_m_flamer ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}      }	; 3 men, was 4
{"pz3_m_ss"                                {content "pz3_m ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}             }	; 5 men, was 4
{"pz3n"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3n_ss"                                 {content "pz3n ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz4f"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz4f_ss(ger_ss)"                         {content "pz4f ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz4g"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz4g_ss"                                 {content "pz4g ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz6h"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz6h_ss(ger_ss)"                         {content "pz6h ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"ranger_cannon_company_hero(usa)"         {content "np_t15_42 ( mp/usa/vehicle_supporter:5 ) np_t15_42 ( mp/usa/vehicle_supporter:5 )"} }	; 10 men, was 8
{"sdkfz222"                                {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 2
{"sdkfz222_ss"                             {content "sdkfz222 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}          }	; 3 men, was 2
{"sdkfz223"                                {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 2
{"sdkfz223_ss"                             {content "sdkfz223 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}          }	; 3 men, was 2
{"ss-d"                                    {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ss-ki_single"                            {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ss_bo_gata_flame_tank_hero(jap)"         {content "ss-d ( mp/jap/tankman:4 mp/jap/tankman2:1 )"}                    }	; 5 men, was 4
{"staghound"                               {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"stuh42"                                  {content "* ( mp/ger/tankman:3 mp/ger/tankman2:1)"}                        }	; 4 men, was 5
{"stuh42_ss(ger_ss)"                       {content "stuh42 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}            }	; 4 men, was 5
{"sturmpanzer_iv_stupa_early_43_hero(ger_ss)" {content "brummbar_early ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}    }	; 5 men, was 4
{"su122"                                   {content "* ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                        }	; 5 men, was 4
{"su122_guard(rus_guard)"                  {content "su122 ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 )"}       }	; 5 men, was 4
{"su152"                                   {content "* ( mp/rus/tankman:4 mp/rus/tankman2:1)"}                        }	; 5 men, was 4
{"su152(rus_guard)"                        {content "su152 ( mp/rus_guard/tankman:4 mp/rus_guard/tankman2:1 )"}       }	; 5 men, was 4
{"t96_150mm_towed"                         {content "ss-ki ( mp/jap/vehicle_supporter:5 ) type96_150mm ( mp/jap/vehicle_supporter:2 )"} }	; 7 men, was 4
{"three_churchill_mk_iv_hero(eng)"         {content "mk4_43 ( mp/eng/tankman:4 mp/eng/tankman2:1 ) mk4_43 ( mp/eng/tankman:4 mp/eng/tankman2:1 ) mk4_43 ( mp/eng/tankman:4 mp/eng/tankman2:1 )"} }	; 15 men, was 12
{"two_m7_priest_43_hero(eng)"              {content "m7_eng ( mp/eng/tankman:6 mp/eng/tankman2:1 ) m7_eng ( mp/eng/tankman:6 mp/eng/tankman2:1 )"} }	; 14 men, was 8
{"two_m7_priest_artillery_tanks_43_hero(usa)" {content "m7 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 ) m7 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 )"} }	; 14 men, was 8
{"type_89_towed"                           {content "ss-ki ( mp/jap/vehicle_supporter:5 ) type_89 ( mp/jap/vehicle_supporter:2 )"} }	; 7 men, was 4
{"universal_carrier(rus)"                  {content "universal_carrier ( mp/rus/vehicle_supporter:3 )"}               }	; 3 men, was 2
{"universal_carrier(rus_guard)"            {content "universal_carrier ( mp/rus_guard/vehicle_supporter:3 )"}         }	; 3 men, was 2
{"universal_carrier_seq(eng)"              {content "universal_carrier ( mp/eng/vehicle_supporter:3 )"}               }	; 3 men, was 2
{"universal_carrier_seqx2(eng)"            {content "universal_carrier ( mp/eng/vehicle_supporter:3 ) universal_carrier ( mp/eng/vehicle_supporter:3 )"} }	; 6 men, was 4
{"wespe"                                   {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"wespe_ss(ger_ss)"                        {content "wespe ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}             }	; 5 men, was 4
{"zsu37"                                   {content "* ( mp/rus/tankman:5 mp/rus/tankman2:1)"}                        }	; 6 men, was 4
