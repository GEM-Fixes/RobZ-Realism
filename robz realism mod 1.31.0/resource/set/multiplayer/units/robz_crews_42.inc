; robz_crews_42.inc - RobZ Realism: real crew sizes of the vehicles of the year 1942
; ===============================================================================================================
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically"
; Full record: BALANCE.md 0zzzzzzzzz_Y, notes/robz-crew-seats.md, notes/robz-open-items.md N-967.
;
; What it does: each line merges into the buy card of the same name and sets only the men in the vehicle. Price, group,
; tags and command points stay (a crewman costs 0 command points). "was" = men the shared card brings.
; Read last by units_42.set.
; Names must be all lower case (the game looks a repeated name up as typed, a capital letter makes a second, empty card).
; The seats are in the vehicle files. More men than seats would leave men beside the vehicle: change both together.
; ===============================================================================================================

{"andersons_column_hero(eng)"              {content "mp/eng/aus_sl:3 mp/eng/aus_2ic:3 mp/eng/aus_rifle:18 mp/eng/aus_bren:3 mp/eng/aus_bren_asst:3 universal_carrier ( mp/eng/vehicle_supporter:3 ) qf2_40 ( mp/eng/vehicle_supporter:2 )"} }	; 35 men, was 34
{"bataan_carrier_section_hero(usa)"        {content "universal_carrier ( mp/usa/vehicle_supporter:3 ) universal_carrier ( mp/usa/vehicle_supporter:3 )"} }	; 6 men, was 4
{"bt_42_early_hero(axis_minor)"            {content "bt42_42 ( mp/axis_minor/axm_fin_tankman:2 mp/axis_minor/axm_fin_tank_commander:1 )"} }	; 3 men, was 4
{"captured_kv_1_hero(ger)"                 {content "kv1_41 ( mp/ger/tankman:4 mp/ger/tankman2:1 )"}                  }	; 5 men, was 4
{"captured_m3_gmc_hero(jap)"               {content "np_t15_42 ( mp/jap/vehicle_supporter:5 )"}                       }	; 5 men, was 4
{"captured_panzers_42_hero(rus)"           {content "stug3e ( mp/rus/tankman_41:3 mp/rus/tankman2_41:1 ) pz3j_foreign ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 ) pz4e ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 )"} }	; 14 men, was 12
{"chi-ha57"                                {content "* ( mp/jap/tankman:3 mp/jap/tankman2:1)"}                        }	; 4 men, was 5
{"crusader_iii_squadron_hero(eng)"         {content "mk6_42 ( mp/eng/tankman:2 mp/eng/tankman2:1 ) mk6_42 ( mp/eng/tankman:2 mp/eng/tankman2:1 ) mk6_42 ( mp/eng/tankman:2 mp/eng/tankman2:1 ) crusaderics ( mp/eng/tankman:4 mp/eng/tankman2:1 ) crusaderics ( mp/eng/tankman:4 mp/eng/tankman2:1 )"} }	; 19 men, was 20
{"crusaderi"                               {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"crusaderics"                             {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"dual_ot_34s_hero(rus)"                   {content "ot34_42 ( mp/rus/tankman:2 mp/rus/tankman2:1 ) ot34_42 ( mp/rus/tankman:2 mp/rus/tankman2:1 )"} }	; 6 men, was 8
{"dual_pzkpfw_iv_ausf_g_hero(ger_ss)"      {content "pz4g_42 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 ) pz4g_42 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"} }	; 10 men, was 8
{"dual_pzkpfw_ivf2_hero(ger)"              {content "pz4f ( mp/ger/tankman:4 mp/ger/tankman2:1 ) pz4f ( mp/ger/tankman:4 mp/ger/tankman2:1 )"} }	; 10 men, was 8
{"dual_type_96_150mm_hero(jap)"            {content "type96_150mm ( mp/jap/vehicle_supporter:2 ) type96_150mm ( mp/jap/vehicle_supporter:2 ) ss-ki ( mp/jap/vehicle_supporter:5 ) ss-ki ( mp/jap/vehicle_supporter:5 )"} }	; 14 men, was 8
{"early_tiger_h1_hero(ger_ss)"             {content "pz6h ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"finnish_heavy_tank_company_hero(axis_minor)" {content "kv1_41 ( mp/axis_minor/axm_fin_tankman:4 mp/axis_minor/axm_fin_tank_commander:1 ) kv1_41 ( mp/axis_minor/axm_fin_tankman:4 mp/axis_minor/axm_fin_tank_commander:1 ) t34_41 ( mp/axis_minor/axm_fin_tankman:3 mp/axis_minor/axm_fin_tank_commander:1 ) t34_41 ( mp/axis_minor/axm_fin_tankman:3 mp/axis_minor/axm_fin_tank_commander:1 )"} }	; 18 men, was 16
{"grant_m3"                                {content "* ( mp/usa/tankman:6 mp/usa/tankman2:1)"}                        }	; 7 men, was 5
{"grant_m3r"                               {content "* ( mp/rus/tankman:6 mp/rus/tankman2:1)"}                        }	; 7 men, was 5
{"gun_carrier_3_inch"                      {content "* ( mp/eng/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"ho-i"                                    {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ho-ni1"                                  {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 3
{"humber"                                  {content "* ( mp/eng/tankman:2 mp/eng/tankman2:1)"}                        }	; 3 men, was 4
{"kingforce_churchills_hero(eng)"          {content "mk4_42 ( mp/eng/tankman:4 mp/eng/tankman2:1 ) mk4_42 ( mp/eng/tankman:4 mp/eng/tankman2:1 )"} }	; 10 men, was 8
{"kv1_41"                                  {content "* ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1)"}                  }	; 5 men, was 4
{"kv1s_42"                                 {content "* ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1)"}                  }	; 5 men, was 4
{"kv2"                                     {content "* ( mp/rus/tankman_41:5 mp/rus/tankman2_41:1)"}                  }	; 6 men, was 4
{"lancia1zm"                               {content "* ( mp/axis_minor/axm_ita_tankman:4 mp/axis_minor/axm_ita_tankcommander:1)"} }	; 5 men, was 4
{"m12gmc"                                  {content "* ( mp/usa/tankman:5 mp/usa/tankman2:1)"}                        }	; 6 men, was 4
{"m3_lee_pair_hero(eng)"                   {content "grant_m3 ( mp/eng/tankman:6 mp/eng/tankman2:1 ) grant_m3 ( mp/eng/tankman:6 mp/eng/tankman2:1 )"} }	; 14 men, was 10
{"m3_lee_platoon_hero(usa)"                {content "grant_m3 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 ) grant_m3 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 ) grant_m3 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 )"} }	; 21 men, was 15
{"m3grant"                                 {content "* ( mp/eng/tankman:5 mp/eng/tankman2:1)"}                        }	; 6 men, was 4
{"m4halftrack"                             {content "* ( mp/usa/vehicle_supporter:6 )"}                               }	; 6 men, was 5
{"m7"                                      {content "* ( mp/usa/tankman:6 mp/usa/tankman2:1)"}                        }	; 7 men, was 4
{"m7_eng"                                  {content "* ( mp/eng/tankman:6 mp/eng/tankman2:1)"}                        }	; 7 men, was 4
{"marine_special_weapons_section_hero(usa)" {content "np_t15_42 ( mp/usa/vehicle_supporter:5 ) m3cannon ( mp/usa/vehicle_supporter:2 ) m3cannon ( mp/usa/vehicle_supporter:2 )"} }	; 9 men, was 8
{"mk4_42"                                  {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"mk6_42"                                  {content "* ( mp/eng/tankman:2 mp/eng/tankman2:1)"}                        }	; 3 men, was 4
{"nimrod"                                  {content "* ( mp/axis_minor/axm_hun_tankman:5 mp/axis_minor/axm_hun_tankcommander:1)"} }	; 6 men, was 5
{"np_m15a1"                                {content "* ( mp/usa/vehicle_supporter:7 )"}                               }	; 7 men, was 5
{"np_sdkfz231_ss"                          {content "np_sdkfz231 ( mp/ger_ss/tankman:3 mp/ger_ss/tankman2:1 )"}       }	; 4 men, was 3
{"np_sdkfz250_7"                           {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz250_7_ss(ger_ss)"                {content "np_sdkfz250_7 ( mp/ger_ss/vehicle_supporter:5 )"}                }	; 5 men, was 4
{"np_sdkfz251_10"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 4
{"np_sdkfz251_10_ss(ger_ss)"               {content "np_sdkfz251_10 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 4
{"np_sdkfz251_17"                          {content "* ( mp/ger/vehicle_supporter:5 )"}                               }	; 5 men, was 3
{"np_sdkfz251_17_ss(ger_ss)"               {content "np_sdkfz251_17 ( mp/ger_ss/vehicle_supporter:5 )"}               }	; 5 men, was 3
{"np_t15"                                  {content "np_t15_42 ( mp/usa/vehicle_supporter:5 )"}                       }	; 5 men, was 4
{"np_t19"                                  {content "* ( mp/usa/tankman:7 mp/usa/tankman2:0)"}                        }	; 7 men, was 5
{"np_t48"                                  {content "np_t48_43 ( mp/usa/vehicle_supporter:5 )"}                       }	; 5 men, was 4
{"pz1"                                     {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 3
{"pz1_ss(ger_ss)"                          {content "pz1 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}               }	; 5 men, was 3
{"pz3"                                     {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3_l"                                   {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3_l_ss(ger_ss)"                        {content "pz3_l ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}             }	; 5 men, was 4
{"pz3_m"                                   {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3_m_ss"                                {content "pz3_m ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}             }	; 5 men, was 4
{"pz3_ss(ger_ss)"                          {content "pz3 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}               }	; 5 men, was 4
{"pz3j"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3j_ss(ger_ss)"                         {content "pz3j ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz3n_42"                                 {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz3n_ss"                                 {content "pz3n_42 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}           }	; 5 men, was 4
{"pz4e"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz4f"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz4f_ss(ger_ss)"                         {content "pz4f ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}              }	; 5 men, was 4
{"pz4g_42"                                 {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"pz4g_42_ss(ger_ss)"                      {content "pz4g_42 ( mp/ger_ss/tankman:4 mp/ger_ss/tankman2:1 )"}           }	; 5 men, was 4
{"pz6h"                                    {content "* ( mp/ger/tankman:4 mp/ger/tankman2:1)"}                        }	; 5 men, was 4
{"romanian_panzer_section_hero(axis_minor)" {content "pz4g_42_foreign ( mp/axis_minor/axm_rom_tankman:4 mp/axis_minor/axm_rom_tankcommander:1 ) pz3n_42 ( mp/axis_minor/axm_rom_tankman:4 mp/axis_minor/axm_rom_tankcommander:1 )"} }	; 10 men, was 9
{"sdkfz222"                                {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 2
{"sdkfz222_ss"                             {content "sdkfz222 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}          }	; 3 men, was 2
{"sdkfz223"                                {content "* ( mp/ger/tankman:2 mp/ger/tankman2:1)"}                        }	; 3 men, was 2
{"sdkfz223_ss"                             {content "sdkfz223 ( mp/ger_ss/tankman:2 mp/ger_ss/tankman2:1 )"}          }	; 3 men, was 2
{"siege_artillery_battery_hero(jap)"       {content "type_89 ( mp/jap/vehicle_supporter:2 ) type_89 ( mp/jap/vehicle_supporter:2 ) ss-ki ( mp/jap/vehicle_supporter:5 ) ss-ki ( mp/jap/vehicle_supporter:5 ) isuzutx40art ( mp/jap/vehicle_supporter:2 )"} }	; 16 men, was 10
{"ss-d"                                    {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ss-ki_single"                            {content "* ( mp/jap/tankman:4 mp/jap/tankman2:1)"}                        }	; 5 men, was 4
{"ss_bo_gata_flame_tank_hero(jap)"         {content "ss-d ( mp/jap/tankman:4 mp/jap/tankman2:1 )"}                    }	; 5 men, was 4
{"staghound"                               {content "* ( mp/eng/tankman:4 mp/eng/tankman2:1)"}                        }	; 5 men, was 4
{"stuh_42_hero(ger)"                       {content "stuh42 ( mp/ger/tankman:3 mp/ger/tankman2:1 )"}                  }	; 4 men, was 5
{"su122"                                   {content "su122_42 ( mp/rus/tankman_41:4 mp/rus/tankman2_41:1 )"}          }	; 5 men, was 4
{"t96_150mm_towed"                         {content "ss-ki ( mp/jap/vehicle_supporter:5 ) type96_150mm ( mp/jap/vehicle_supporter:2 )"} }	; 7 men, was 4
{"tank_company_42_hero(jap)"               {content "chi-ha57 ( mp/jap/tankman:3 mp/jap/tankman2:1 ) chi-ha57 ( mp/jap/tankman:3 mp/jap/tankman2:1 ) chi-ha57 ( mp/jap/tankman:3 mp/jap/tankman2:1 ) chi-ha57 ( mp/jap/tankman:3 mp/jap/tankman2:1 ) chi-ha57 ( mp/jap/tankman:3 mp/jap/tankman2:1 ) ha-go ( mp/jap/tankman:2 mp/jap/tankman2:1 ) ha-go ( mp/jap/tankman:2 mp/jap/tankman2:1 )"} }	; 26 men, was 31
{"two_m7_priest_artillery_tanks_42_hero(usa)" {content "m7 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 ) m7 ( mp/usa/tankman:6 mp/usa/tankman2_th:1 )"} }	; 14 men, was 8
{"two_m7_priest_hero(eng)"                 {content "m7_eng ( mp/eng/tankman:6 mp/eng/tankman2:1 ) m7_eng ( mp/eng/tankman:6 mp/eng/tankman2:1 )"} }	; 14 men, was 8
{"type_89_towed"                           {content "ss-ki ( mp/jap/vehicle_supporter:5 ) type_89 ( mp/jap/vehicle_supporter:2 )"} }	; 7 men, was 4
{"universal_carrier"                       {content "* ( mp/eng/vehicle_supporter:3 )"}                               }	; 3 men, was 2
{"universal_carrier(rus)"                  {content "universal_carrier ( mp/rus/vehicle_supporter:3 )"}               }	; 3 men, was 2
