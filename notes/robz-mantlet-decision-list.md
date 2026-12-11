# RobZ mantlets: which ones get only a 0.1 mm plate behind them - decisions and build plan

Mod RobZ Realism 1.31.0, read only (nothing in the mod, the game or Gates of Hell changed). Compiled 2026-12-11 from
finished research; no new lookups. Owner words 2026-12-11: "Also look at goh to figure out what mantlets should just
have a 0.1mm plate behind it to simulate the turret armor since the mantlet was the actual turret armor"; "GoH may
miss some so do a quick search for others. If more turn up then do a deep dive into each"; "Do all lookups. Search
deep"; "Ignore black prince, copy crusader aa"; then "Do as you think best for all the mantlet changes. Just make sure
none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves". So the choices are made here
(section 5), by the coordinator rules given there.

## 1. What was found

Scope: every live def of the mod that has a mantlet volume: 244 defs, 262 rows (a row is one mantlet volume; some defs
have two). Wreck defs (277 rows) follow their live def and are not listed. Every row is placed in exactly one
treatment (checked by script against mantlets.tsv).

treatment   families  defs   rows   meaning
----------  --------  -----  -----  ------------------------------------------------------------
FULL        21        32     32     mantlet was the turret front: 0.1 behind all of it
PORT        45        152    162    0.1 only inside the opening, real plate round it
ROTOR       2         7      7      Sherman: rotor 44.3 inside the opening
NONE        20        52     60     no change (incl. 10 defs left undecided, no source)
ignored     1         1      1      Black Prince, by owner order
total       89        244    262

Of the FULL defs, 12 are the first lot that is being built now (shapes only). 103 defs in 20 families carry a value
already ordered or decided (RULES.md section 3, BALANCE "Mantlets at a glance"): flagged, never re-proposed. Value
changes: 24 of 36 rows applied in the plan (section 4).

How sure: Gates of Hell (the survey) keeps a full plate behind almost every mantlet of a tank with a turret; the
historical screens found that in reality most turret and casemate fronts had an opening that only the mantlet closed.
So the GoH answer and the history answer differ on many rows; both are shown. Only 27 defs (outside NONE) rest on two
independent sources (V); the rest is I (one source, a game wiki, or reasoned from the build of the vehicle). The
Japanese results are the strongest new find (one shared turret design, a factory photo of a Chi-Nu turret without its
gun).

NO SOURCE GAVE AN OPENING SIZE IN MM. Every opening size below is an estimate: a share of the mantlet face read from
text or photos, the mod model window scaled by the open share of the GoH model (doubt lookup method), or a rough metre
box. The plan caps every box inside the mantlet (section 5); the builder sizes it on the model. The build note
changes-mant.md (armour-sheets/review-2026-12-11) did not exist yet when this was written, so the first lot is marked
from the order, not from a build record.

## 2. Treatments

FULL       the mantlet carries the real figure; a 0.1 mm plate (plate_mantlet) sits behind the whole mantlet.
           The turret volume behind is cut so the 0.1 box fills the hole (no slot-only re-value: it shows).
PORT       0.1 only inside the opening (gun port, window, embrasure); the real turret / casemate plate stays
           round it, so a hit on the mantlet edge still meets mantlet + plate.
ROTOR      Sherman M34 / M34A1 mounts: inside the opening the layer behind the gun shield is the gun rotor,
           so the box carries the rotor figure 44.3 (51 cast), not 0.1.
NONE       no change: a real plate lies behind, it is already done, or it is an open top / plain gun shield.
UNDECIDED  no source good enough to choose. In the plan these stay as now and sit in the NONE table, marked.

## 3. Tables per treatment

Columns: now M / P = mod mantlet / plate behind today, as written in the mod (cast parts already cast-reduced, carried
as they are); real M / P = historical figures and proposed M / P = what the research proposes, both nominal mm ("keep"
= the mod figure stays as written; section 4 gives the value to write, cast rule A1 applied); opening = size or share
with its basis; cf = V (two sources) or I; src = input file. Under each row: inputs = case per input (S survey / GoH,
X Axis screen, Y Allied screen, L lookup), then flags. A differing S is the history check overturning GoH; other
splits are named in the notes.
Source files: MANT = MANT/MANTLETS.md + mantlets.tsv; SX = MANTL/screenB-axis; SY = MANTL/screenB-allies;
BR = MANTL/brummbar/LOOKUP.md;
JP / IH / OT / DB = MANTL/jp, ithu, other, doubt LOOKUP.md + lookup.tsv (all under E:\arsenal-tmp\wave28).
mm values are nominal; "cast" = the mod cast factor already used in the defs. n.f. = not found.

### FULL (21 families, 32 defs, 32 rows)

```
nation / family  defs                  now M / P      real M / P      proposed M / P    opening (basis)  cf   src
---------------  --------------------  -------------  --------------  ----------------  ---------------  ---  -----
Britain:         mk4, mk4_42           89 / 82.7      89 [I] / 88.9   89 / 0.1          slot, size       I    DB,
Churchill IV                                          with slot       (plate_mantlet    n.f.; cut =           MANT
                                                                      exists; cut the   mantlet window
                                                                      turret volume)
    inputs S:A L:A. FIRST LOT (being built): mk4, mk4_42. MANT: the mantlet carried the turret front (A). DB: the
    turret front IS the armour and the internal mantlet sits behind a slot (A*). Same build either way; they disagree
    on the reason, not on the 0.1.

Britain:         churchill_mk_v_cs,    110 / 82.7 (V  internal, n.f.  82.7 / 0.1 (V     slot, size       I    DB,
Churchill V CS,  churchill_mk_ix       CS); 110 /     / 88.9 (V),     CS); 152.4 / 0.1  n.f.; cut =           MANT
IX                                     152.4 (IX)     152.4 (IX)      (IX)              mantlet window
                                                      with slot
    inputs S:A L:A*. FIRST LOT (being built): churchill_mk_v_cs, churchill_mk_ix. VALUE CHANGE APPLIED (section 4):
    churchill_mk_v_cs 82.7, churchill_mk_ix 152.4. The 110 has no source (DB). MANT keeps 110 and flags it (IX: 110 <
    152.4 it would replace). DB: Mk IX heavy turret may never have been built. Same A vs A* reasoning split as
    Churchill IV.

Britain:         crusaderaa2           44.1 / 30      none found /    30 [I] / 0.1      gun slots,       I    DB,
Crusader AA II                                        25-30 with                        n.f.; cut =           MANT
                                                      slots                             mantlet window
    inputs S:A L:A. FIRST LOT (being built): crusaderaa2. Owner 2026-12-11: "copy crusader aa". DB: GoH armor13 50.8
    has no historical support; owner may prefer B.

Britain:         crusaderi,            33.1 / 20      39 external /   33.1 (39 cast) /  = mantlet        V    DB,
Crusader I, I    crusaderics                          20 aperture     0.1               window                MANT
CS
    inputs S:A L:A. FIRST LOT (being built): crusaderi, crusaderics.

Britain:         crusaderii            33.1 / 31.75   49 external /   49 nominal =      = mantlet        V    DB,
Crusader II                                           30 aperture     42.4 cast / 0.1   window                MANT
    inputs S:A L:A. FIRST LOT (being built): crusaderii. VALUE CHANGE APPLIED (section 4): crusaderii 42.4. MANT gave
    this A on [I] (GoH barrel met by 5 rays); DB confirms A on two sources.

Britain:         mk6, mk6_42           50.8 / 0.1     51 / 32         50.8 nominal =    = mantlet        V    SY,
Crusader III                           (by slot)                      44.1 cast / 0.1   window                MANT
                                                                      as plate box +
                                                                      cut (not by
                                                                      slot)
    inputs S:A-done Y:A-done. FIRST LOT (being built): mk6, mk6_42. VALUE CHANGE APPLIED (section 4): mk6 44.1, mk6_42
    44.1. Survey case A-done: 0.1 already, by slot; MANT F3: 7 % of the face shows that 0.1, so rebuilt as on
    staghound_mk3.

Britain:         mk2a                  68 / 68        75 internal /   68 / 0.1 inside   aperture =       I    SY
Matilda II                                            75 with         the aperture,     visible mantlet
                                                      aperture        only if the       face; check the
                                                                      model outline     model outline
                                                                      check passes
    inputs S:B Y:A. ORDERED / DECIDED: mantlet 68.0 (BAL mantlets at a glance) - not re-proposed, flag only. Inputs
    disagree: survey B (GoH puts a plate behind 97 % of the face), screen A.

Britain:         staghound_mk3         25 / 50.8      51 [I] / 31.75  50.8 nominal =    = mantlet        I    DB,
Staghound III                                         [I] aperture    44.1 cast / 0.1   window                MANT
    inputs S:A L:A. FIRST LOT (being built): staghound_mk3. VALUE CHANGE APPLIED (section 4): staghound_mk3 44.1.
    Crusader III turret reworked; 50.8 is the Crusader III figure (mk6 carries it). The 25 came from GoH staghound_mk3
    (a Staghound I copy).

Germany: Pz III  pz3e                  20 / 30        30 internal /   30 / 0.1          = mantlet        V    DB,
E                                                     30 cut-out                        window                MANT
    inputs S:A L:A. FIRST LOT (being built): pz3e. VALUE CHANGE APPLIED (section 4): pz3e 30.0.

Hungary: Toldi   toldi1,               13 / 13        13 / 13 frame   13 / 0.1          box covers       I    IH
I                toldi1_rocket                        [I]                               nearly the
                                                                                        whole front
                                                                                        (photo)
    inputs S:U L:A. War Thunder (game) models a turret plate behind on the L-60: against A.

Hungary: Toldi   toldi2                33 / 33        33 (13+20) /    33 / 0.1          box covers       I    IH
IIa                                                   13 frame [I]                      nearly the
                                                                                        whole front
                                                                                        (photo)
    inputs S:U L:A.

Japan: Chi-Ha    chi-ha57, ke-nu       35 / 32        25 (50 one      25 [I] / 0.1      85-100 % of the  I    JP
57 turret                              (Chi-Ha), 30   source) /                         mantlet
                                       / 32 (Ke-Nu)   25-33                             (photos)
    inputs S:U L:A. VALUE CHANGE APPLIED (section 4): chi-ha57 25.0, ke-nu 25.0. Same turret, two mod mantlet figures
    (35 and 30). Sources disagree on 25 vs 50.

Japan: Chi-He    chi-he                50 / 50 (+     40 or 50 [I] /  40 or 50 / 0.1    85-100 % of the  I    JP
                                       plate_mantlet  50 (25+25)                        mantlet
                                       0.1)                                             (photos)
    inputs S:U L:A. Mantlet figure is an owner pick (40 Zaloga via History of War, 50 game wiki).

Japan: Chi-Nu    chi-nu                50 / 50        50 (70 one      50 / 0.1          85-100 %         V    JP
                                                      source) / 50                      (factory photo,
                                                                                        turret without
                                                                                        gun)
    inputs S:U L:A.

Japan: Chi-Ri    chi-ri, chi-ri_2      100 / 75       unknown (<=     75 [I] / 0.1      85-100 %         I    JP
                                                      75) / 75                          (Chi-Nu turret
                                                                                        lineage)
    inputs S:U L:A. VALUE CHANGE APPLIED (section 4): chi-ri 75.0, chi-ri_2 75.0. One incomplete prototype; the mod
    100 is above the design maximum 75.

Japan: Chi-To    chi-to, chi-to_2      75 / 75        50-75 [I] / 75  75 / 0.1          85-100 %         I    JP
                                                                                        (Chi-Nu turret
                                                                                        lineage)
    inputs S:U L:A.

Japan: Ho-I      ho-i                  50 / 50        unknown / 50    50 / 0.1          85-100 % of the  I    JP
                                                                                        mantlet (by
                                                                                        turret type)
    inputs S:U L:A.

Japan: Ho-Ni     ho-ni_3               30 / 25        25 (51) / 25    30 / 0.1          traverse slot;   I    JP
III                                                   (50) [I]                          PORT if the
                                                                                        slot is
                                                                                        narrower than
                                                                                        the shield
    inputs S:U L:A. Sources disagree on front (25 / 50) and shield (25 / 51).

Japan: Shinhoto  chi-ha47, chi-ha120   35 / 57 (+     33 [I] / 25-33  35 / 0.1 (cut     85-100 % of the  I    JP
Chi-Ha                                 plate_mantlet                  the face out      mantlet
                                       0.1)                           from in front of  (photos)
                                                                      the 0.1); turret
                                                                      front 57 -> 33
    inputs S:U L:A. ORDERED VALUE REPLACED (owner 2026-12-11 "Use sourced values"): turret front 57 [M] (RULES 3, wave
    22) -> 33; builder updates RULES 3 + BALANCE glance. VALUE CHANGE APPLIED (section 4): chi-ha47 plate 33.0,
    chi-ha120 plate 33.0. The 0.1 plate exists but rays meet the 57 turret front first, so it does nothing yet.

Japan: Type 95   ha-go                 12 / 12        12 [I] / 12     12 / 0.1          85-100 % of the  I    JP
Ha-Go                                                                                   mantlet
                                                                                        (photos)
    inputs S:U L:A.

USA: M36, M36B1  m36, m36_vet, m36b1   76 / 31.7      76 / none       76 / 0.1 inside   whole shield     I    SY
                                                      (sides 31.75)   the shield        window
                                                                      window (31.7
                                                                      kept round it)
    inputs S:B Y:A. Inputs disagree: survey B (GoH plate behind 100 %), screen A; 31.7 is the side / ring figure.
```

### PORT (45 families, 152 defs, 162 rows)

```
nation / family  defs                  now M / P      real M / P      proposed M / P    opening (basis)  cf   src
---------------  --------------------  -------------  --------------  ----------------  ---------------  ---  -----
Britain:         centurion             200 / 165      152 / 152 (127  152.4 / 0.1 in    844x367 mm est   V    DB,
Centurion                                             bare)           the port          (GoH Comet            MANT
                                                                                        share); plan
                                                                                        box: mm box est
                                                                                        (DB), max 64 %
    inputs S:C L:C. VALUE CHANGE APPLIED (section 4): centurion 152.4. No GoH Centurion; mapped to GoH Comet. One
    source is a game wiki.

Britain: Comet   cometa34,             102 / 102      102 / 102       keep / 0.1 in     947x371 mm est;  V    DB,
                 cometa34_elite_gun                                   the port          plan box: mm          MANT
                                                                                        box est (DB),
                                                                                        max 64 %
    inputs S:C L:C.

Britain:         mk3, mk3_43           57.9 / 65      65 / 65         keep / 0.1 in     ~0.4 x 0.3 m in  I    OT
Valentine III                                                         the opening       ~0.6 x 0.4 m
                                                                                        [I]; plan box:
                                                                                        50 % (m box
                                                                                        est)
    inputs S:U L:C. ORDERED / DECIDED: mantlet 57.9 (BAL) - not re-proposed, flag only. OT: PORT "leaning FULL"; turns
    on the opening size.

Germany:         brummbar,             250 / 100      n.f. (bracket   keep 250.0 / 0.1  <= 582x493 / <=  I    BR,
Brummbar         brummbar_early                       100-250) / 100  in the ball port  619x464 mm;           DB,
                                                                                        plan box: mm          MANT
                                                                                        upper bound
                                                                                        (DB), max 64 %
    inputs S:C L:C. ORDERED / DECIDED: mantlet 250.0 (owner 2026-12-11 "brumbar at 250"; nominal 250 cast x 1) - not
    re-proposed, flag only. Brummbar lookup (MANTL/brummbar/LOOKUP.md): ball mount figure not found in 20 sources,
    bracket 100-250 [I]; flags only: casemate front 100 at 38-40 deg [V], casemate sides 50 [V], hull front s1 50 + 50
    bolted [V], s2-s4 80 [V].

Germany:         elefant,              123.3 / 200    110 / 200       110 / 0.1 in the  <= 936x676 mm;   I    DB,
Elefant          elefant_ger2                                         ball port         plan box: mm          MANT
                                                                                        upper bound
                                                                                        (DB), max 64 %
    inputs S:C L:C. ORDERED VALUE REPLACED (owner 2026-12-11 "Use sourced values"): Elefant cradle 123.3 (RULES 3,
    wave 23) -> 110; builder updates RULES 3 + BALANCE glance. VALUE CHANGE APPLIED (section 4): elefant 105.9,
    elefant_ger2 105.9. GoH: one layer 250.

Germany: Hetzer  hetzer, hetzer_ss,    53 / 53        60 Topfblende   keep / 0.1 in     ~35 % [I]; plan  I    SX
                 hetzer_ger2,                         / 60            the port          box: 35 % (est)
                 flammpz38
    inputs S:B X:C. ORDERED / DECIDED: mantlet 53.0 (BAL) - not re-proposed, flag only. Survey B (GoH 100 %).

Germany:         jagdpanther,          120 / 80       100 / 80        100 / 0.1 in the  376x521 mm est;  V    DB,
Jagdpanther      jagdpanther_ss,                                      round port        plan box: mm          MANT
                 jagdpanther_vet                                                        box est (DB),
                                                                                        max 64 %
    inputs S:C L:C. ORDERED VALUE REPLACED (owner 2026-12-11 "Use sourced values"): mantlet 120 (BAL mantlets at a
    glance) -> 100; builder updates RULES 3 + BALANCE glance. VALUE CHANGE APPLIED (section 4): jagdpanther 94.7,
    jagdpanther_ss 94.7, jagdpanther_vet 94.7.

Germany:         jagdpanzer_iv,        68 / 75        80 [I] / 60-80  keep / 0.1 in     ~35 % [I]; plan  I    SX
Jagdpanzer IV    jagdpanzer_iv_ss,                                    the port          box: 35 % (est)
                 jagdpanzer_iv_vet,
                 jagdpanzer_iv_l48,
                 jagdpanzer_iv_l48_ss
    inputs S:B X:C. ORDERED / DECIDED: mantlet 68.0 (BAL) - not re-proposed, flag only. Survey B (GoH 100 %).

Germany:         jagdtiger,            200 / 250      250 class [I]   keep / 0.1 in     ~30 % [I]; plan  I    SX
Jagdtiger        jagdtiger_ger2                       / 250           the port          box: 30 % (est)
    inputs S:B X:C. Survey B.

Germany:         pz5a, pz5d, pz5g,     94.7 (A, D),   100 cast (G     keep / 0.1 in     ~40-50 %         I    SX
Panther A, D, G  pz5g_ger2, pz5g_ace,  105.9 (G) /    100-120) / 100  the window        (cradle shape)
                 pz5g_veteran,         100                                              [I]; plan box:
                 panther5g_hungarian                                                    45 % (est 40-50
                                                                                        %)
    inputs S:B X:C. ORDERED / DECIDED: mantlet 94.7 / 105.9 (RULES 3, BAL) - not re-proposed, flag only. Survey B (GoH
    89-100 % plate).

Germany: Pz      pzkpfw38t_b           25 / 25        25 / 25         keep / 0.1 in     ~35 % [I]; plan  I    SX
38(t) B                                                               the window        box: 35 % (est)
    inputs S:B X:C. ORDERED / DECIDED: mantlet 25 (BAL) - not re-proposed, flag only. Lowest confidence.

Germany: Pz II   pz2l                  30 / 30        30 / 30         keep / 0.1 in     ~40 % [I]; plan  I    SX
L                                                                     the window        box: 40 % (est)
    inputs S:B X:C. ORDERED / DECIDED: mantlet 30 (BAL) - not re-proposed, flag only. Lowest confidence.

Germany: Pz III  pz3f, pz3f_ger2,      20 / 30 (F),   30 (F-H), 50    keep / 0.1 in     ~40 % [I]; plan  I    SX
F-N              pz3, pz3_ger2, pz3j,  30 / 50        (+20) J-N /     the window        box: 40 % (est)
                 pz3_l, pz3_m,         (rest)         30, 50
                 pz3_m_ss,
                 pz3_m_flamer, pz3n,
                 pz3n_42, pz3n_ss
    inputs S:B X:C. ORDERED / DECIDED: mantlet 30 on pz3n, pz3, pz3_m, pz3j, pz3_l, pz3_m_flamer (RULES 3 List A, BAL)
    - not re-proposed, flag only. Inputs disagree on pz3f: SX gives an external 5 cm Blende (PORT); DB says pz3f may
    carry the 3.7 cm internal mantlet like pz3e (then FULL, mantlet 30). Check its gun.

Germany: Pz IV   pz4d, pz4e, pz4f,     35 / 30 (D,    35 / 30 (D,     keep / 0.1 in     ~40 % [I]; plan  I    SX
D-J              pz4g, pz4g_42,        E), 50 / 50    E), 50 / 50     the window        box: 40 % (est)
                 pz4g_ger2, pz4h,      (F-J)          (F-J; H-J 80?)
                 pz4h_ger2, pz4h_vet,
                 pz4j, pz4j_vet
    inputs S:B X:C. ORDERED / DECIDED: pz4g, pz4h mantlet 50 (BAL) - not re-proposed, flag only. VALUE CHANGE APPLIED
    (section 4): pz4e macro 35.0. pz4e macro 50 vs volume 35; H / J front 50 vs 80: value table.

Germany: StuG    stug3f, stug3f_8      50 / 30        50 / 50 (+30    keep / 0.1 in     ~40 % [I]; plan  I    SX
III F                                                 F/8)            the port          box: 40 % (est)
    inputs S:B X:C. Survey B (GoH 99 %).

Germany: StuG    stug3g, stug3g_vet,   50 / 80        50 box / 50+30  50 / 0.1 in the   331x277 mm       V    DB,
III G, StuH 42   stug3g_ace, stuh42,   (mantlet and   or 80           port              (mantlet),            MANT
                 stuh42_vet (10 rows)  mantlet1)                                        454x332
                                                                                        (mantlet1),
                                                                                        StuH 326x276
                                                                                        est; plan box:
                                                                                        mm box est
                                                                                        (DB), max 64 %
    inputs S:C L:C. ORDERED / DECIDED: mantlet 50 (BAL mantlets at a glance) - not re-proposed, flag only. mantlet1
    (fixed housing) only [I].

Germany: StuG    stug4g, stug4g_vet    50 / 30        50 / 50+30 or   50 / 0.1 in the   454x253 mm est;  I    DB,
IV                                     ("engine"      80              port; plate 80    plan box: mm          MANT
                                       volume)                                          box est (DB),
                                                                                        max 64 %
    inputs S:C L:C. VALUE CHANGE APPLIED (section 4): stug4g plate 80.0, stug4g_vet plate 80.0. The volume behind is
    "engine" front 30: a model mapping flaw (value table).

Germany: StuIG   sig33b                30 / 80        30 [I] / 80     keep / 0.1 in     ~0.3 x 0.5 m in  I    OT
33B                                                   (50+30)         the opening       ~0.6 x 0.7 m
                                                                                        [I]; plan box:
                                                                                        36 % (m box
                                                                                        est)
    inputs S:U L:C.

Germany:         sturmtiger (2 rows)   110 + gun2 80  ball mount [I]  keep / 0.1        ~60 % [I]; plan  I    SX
Sturmtiger                             / 150          / 150           behind the ball   box: 60 % (est)
    inputs S:B X:C. Two survey rows (mantlet, gun2); screen has one row for both.

Germany: Tiger   pz6e, pz6e_ger2,      129.3 / 100    110-200 (130)   129.3 / 0.1 in    ~70 % of the     V/I  SX
I                pz6e_ace,             (pz6h 130)     / 100 frame     the opening, 100  face
                 pz6e_hungarian,                      (bars +         frame kept        (tiger1.info
                 pz6e_hun,                            cheeks)                           text) [I]; plan
                 pz6e_hun_vet,                                                          box: 64 % cap
                 veteran_tiger, pz6h                                                    (est ~70 %)
    inputs S:B X:C. ORDERED / DECIDED: mantlet 129.3 (BAL mantlets at a glance) - not re-proposed, flag only. ORDERED
    VALUE REPLACED (owner 2026-12-11 "Use sourced values"): pz6h turret1 front 130 -> 100; builder updates RULES 3 +
    BALANCE glance. VALUE CHANGE APPLIED (section 4): pz6h plate 100.0. Construction [V]: the mantlet WAS most of the
    front. Survey B (GoH 100 % plate).

Germany: Tiger   pz6bh, pz6bh_ger2,    105.9 / 185    100 cast        keep / 0.1 in     ~25-35 % [I];    I    SX
II               pz6bh_ss, pz6bh_ace,  (sdkfz182b     Saukopf [I] /   the gun hole      plan box: 30 %
                 pz6bh_vet, sdkfz182b  117.4 / 100)   180                               (est 25-35 %)
    inputs S:B X:C. ORDERED / DECIDED: pz6bh mantlet 105.9 (BAL) - not re-proposed, flag only. sdkfz182b vs pz6bh
    pair: value table. Survey B.

Hungary: Turan   turan1, turan1_44     50 / 50 (+     2 x 4-5 spaced  see value table   slot 175 mm      I    IH
I                                      plate_mantlet  [I] / 50        / 0.1 in the      wide [I],
                                       0.1)           (35+15) [V]     slot              height =
                                                                                        shield; plan
                                                                                        box: 175 mm
                                                                                        wide x shield
                                                                                        height, max 64
                                                                                        %
    inputs S:U L:C. VALUE CHANGE APPLIED (section 4): turan1 10.0, turan1_44 10.0. The 0.1 plate exists but rays meet
    the 50 front first.

Hungary: Turan   turan2, turan2_vet    50 / 50        25 [game] / 50  keep / 0.1 in     n.f.; plan box:  I    IH
II                                                    [V]             the port          30 % default
                                                                                        (no estimate)
                                                                                        [I]
    inputs S:U L:C. VALUE CHANGE APPLIED (section 4): turan2 25.0, turan2_vet 25.0.

Hungary: Turan   turan3, turan3_vet    50 / 75        33 [game] / 75  keep / 0.1 in     n.f.; plan box:  I    IH
III                                                   [V]             the port          30 % default
                                                                                        (no estimate)
                                                                                        [I]
    inputs S:U L:C. VALUE CHANGE APPLIED (section 4): turan3 33.0, turan3_vet 33.0. Prototype only.

Italy: P26/40    p40                   60 / 60        60 [I] / 60     keep / 0.1 in     n.f. (Italian    I    IH
                                                      [V]             the port          M-series
                                                                                        pattern); plan
                                                                                        box: 30 %
                                                                                        default (no
                                                                                        estimate) [I]
    inputs S:U L:C.

USA: LVT(A)(4)   lvt4                  38.1 / 38.1    38.1 / 38.1     keep / 0.1 in     ~0.25 x 0.5 m    I    OT
                                                      (25.4 [I])      the slot          in ~0.6 x 0.6 m
                                                                                        [I]; plan box:
                                                                                        35 % (m box
                                                                                        est)
    inputs S:U L:C. Turret front 38.1 vs 25.4: sources disagree.

USA: M10,        m10wolverine,         57 / 57.15     57 [V] / none   keep / 0.1        shield window    I    SY
Achilles         m10wolverine_42,      (Achilles      in the shield   behind the        less the
                 m10wolverine_eng,     50.2)          window          shield, trunnion  trunnion block
                 achilles,                                            block kept        [I]; plan box:
                 achilles_elite_gun                                                     50 % (shield
                                                                                        less trunnion)
                                                                                        [I]
    inputs S:B Y:C. Survey B (GoH 84-89 %). Achilles 50.2 vs M10 57: value table.

USA: M24         m24                   38 / 38        38 / 38 [I]     keep / 0.1 in     n.f.; plan box:  I    SY
Chaffee                                                               the port          30 % default
                                                                                        (no estimate)
                                                                                        [I]
    inputs S:B Y:C.

USA: M26         m26_pershing,         110.5 / 102    114 [I] / 102   keep / 0.1 in     n.f.; plan box:  I    SY
Pershing         m26_pershing_vet,                    [I]             the port          30 % default
                 m26e4, m26e4_ace                                                       (no estimate)
                                                                                        [I]
    inputs S:B Y:C. Survey B (GoH 78 %).

USA: M5A1        m5a1, m5a1_eng        50.8 / 44.4    51 / 44.5 [I]   keep / 0.1 in     n.f.; plan box:  I    SY
Stuart                                                                the opening       30 % default
                                                                                        (no estimate)
                                                                                        [I]
    inputs S:B Y:C. ORDERED / DECIDED: mantlet 50.8 (BAL) - not re-proposed, flag only.

USA: M8          m8grayhound           25.4 / 19.1    25.4 / 19.1     keep / 0.1 in     n.f.; plan box:  I    SY
Greyhound                                                             the port          30 % default
                                                                                        (no estimate)
                                                                                        [I]
    inputs S:B Y:C. Low effect either way.

USA: M8 HMC      m8                    38.1 / 38.1    n.f.            check geometry    n.f.; plan box:  I    SY
                                       (turret right                  first, then 0.1   30 % default
                                       face)                          in the opening    (no estimate)
                                                                                        [I]; geometry
                                                                                        check first
    inputs S:B Y:C. Rays behind the shield meet the turret side, not a front plate.

USA: Sherman     m4a3_105              84.8 / 82.7    91 [I] / 76     keep / 0.1 in     n.f.; plan box:  I    SY
105                                                   [I]             the opening       30 % default
                                                                                        (no estimate)
                                                                                        [I]
    inputs S:B Y:C. Survey B.

USA: Sherman 76  m4a3e8, m4a3e8_fury,  83.8 / 83.8    89 [V] / 64     keep / 0.1 in     n.f.; plan box:  I    SY
(M62)            m4a2_76w              (m4a2_76w      [I]             the opening       30 % default
                                       83.8 / 56.4)                                     (no estimate)
                                                                                        [I]
    inputs S:B Y:C. Survey B (GoH 90 behind, 100 %).

USSR: BA-11      ba11                  13 / 0.1       13 [I] / 13     13 / 0.1 in the   ~0.35 x 0.25 m   I    OT
                                       (turret right                  embrasure, 13     in ~0.6 x 0.35
                                       face)                          round it          m [I]; plan
                                                                                        box: 42 % (m
                                                                                        box est)
    inputs S:U L:C. Turret front line is commented out now; rays meet the right face 0.1.

USSR: IS-1,      is1, is1_guard,       100 / 94.7     100-120 / 100   keep / 0.1 in     n.f.; plan box:  I    SY
IS-2             is122, is122_guard,                  (lip 40-50      the embrasure,    30 % default
                 is2, is2_44,                         under the       lower lip kept    (no estimate)
                 is2_elite,                           mantlet)                          [I]; lower lip
                 is2_elite_44,                                                          outside it
                 is2_guard,
                 is2_guard_44
    inputs S:B Y:C. ORDERED / DECIDED: is2 mantlet 100 / turret 94.7 (BAL, layered) - not re-proposed, flag only.
    Survey B (GoH 100 %).

USSR: IS-3       is3                   160 / 160      250 (200 [I])   see value table   ~0.3 x 0.45 m    I    OT
                                       (vanilla def)  / 220-250       / 0.1 in the      in ~0.55 x 0.6
                                                                      embrasure         m [I]; plan
                                                                                        box: 41 % (m
                                                                                        box est)
    inputs S:U L:C. VALUE CHANGE APPLIED (section 4): is3 250.0. No mod def: a change needs a new def in the mod.

USSR: ISU,       isu122, isu122_44,    94.7 / 65      mod figures /   keep / 0.1 in     n.f. (port much  I    SY
SU-152, SU-100   isu122_guard,         (ISU), 94.7 /  port            the port          smaller than
                 isu122_guard_44,      75 (SU-152),                                     the mantlet);
                 isu152,               68 / 75                                          plan box: 30 %
                 isu152_guard, su152,  (SU-100)                                         default (no
                 su100, su100_guard                                                     estimate) [I]
    inputs S:B Y:C. ORDERED / DECIDED: isu122 mantlet 94.7 (BAL) - not re-proposed, flag only. Same question as SU-85
    / SU-122.

USSR: KV-1       kv1, kv1_42,          83.8 / 100.2   90 / 75 [I]     keep / 0.1 in     n.f.; plan box:  I    SY
                 kv1_guard, kv1_40,    or 83.8                        the embrasure     30 % default
                 kv1_41, kv8_41        (kv1_40,                                         (no estimate)
                                       kv8_41 68)                                       [I]
    inputs S:B Y:C.

USSR: KV-1S,     kv1s, kv1s_42,        KV-1S 48.1 +   not confirmed   keep / 0.1 in     n.f.; plan box:  I    SY
KV-85            kv1s_guard, kv85,     75.3 / 75.3;   / 75-100 [I]    the embrasure     30 % default
                 kv85_guard (8 rows)   KV-85 100 /                                      (no estimate)
                                       94.7                                             [I]
    inputs S:B Y:C. ORDERED / DECIDED: kv1s mantlet2 stays turret (RULES 4) - not re-proposed, flag only. kv1s mantlet
    48.1 vs GoH 90: value table.

USSR: KV-2       kv2                   90 / 75        110 or 90 / 75  90 (or 110) /     745x704 mm est;  I    DB,
                                                                      0.1 in the port   plan box: mm          MANT
                                                                                        box est (DB),
                                                                                        max 64 %
    inputs S:C L:C. GoH: breech behind on 42 of 74 rays.

USSR: SU-122     su122 (2 rows)        45.2 / 45      45 / 45         45 / 0.1 in the   360x631 mm est;  V    DB,
                                       (mantlet and                   port              plan box: mm          MANT
                                       mantlet2)                                        box est (DB),
                                                                                        max 64 %
    inputs S:C L:C.

USSR: SU-85      su85, su85_guard      45.2 / 45      60 (52 game) /  60 [I] / 0.1 in   438x393 mm est;  I    DB,
                                                      45 + shroud     the port          plan box: mm          MANT
                                                                                        box est (DB),
                                                                                        max 64 %
    inputs S:C L:C. VALUE CHANGE APPLIED (section 4): su85 53.0, su85_guard 53.0.

USSR: T-34-76    t34_0, t34_1, t34_2,  45 / 45-46.2   45 [I] / 45-52  keep / 0.1 in     1942: one        I    SY
                 t34_2_ger,            (t34_0 12.2 /  [I]             the opening       rectangular
                 t34_2_guard, ot34_2   45, ot34_2 45                  (1942 turret);    opening;
                                       / 70)                          1940/41: owner    1940/41: 3
                                                                                        ports; plan
                                                                                        box: 30 %
                                                                                        default (no
                                                                                        estimate) [I]
    inputs S:B Y:C. ORDERED / DECIDED: mantlet 45 on t34_2, ot34_2 (BAL) - not re-proposed, flag only. VALUE CHANGE
    APPLIED (section 4): t34_0 38.6. t34_0 mantlet 12.2: value table.

USSR: T-34-85    t34_3, t34_3_ger2,    83.8 / 83.8    90 / 90 [I]     keep / 0.1 in     n.f.; plan box:  I    SY
                 t34_3_guard,                                         the embrasure     30 % default
                 ot_t34_3                                                               (no estimate)
                                                                                        [I]
    inputs S:B Y:C.
```

### ROTOR (2 families, 7 defs, 7 rows)

```
nation / family  defs                  now M / P      real M / P      proposed M / P    opening (basis)  cf   src
---------------  --------------------  -------------  --------------  ----------------  ---------------  ---  -----
USA: Sherman     m4sherman, m4a1,      82.7 / 69.2    76-89 [V] /     keep / 44.3       rotor opening,   I    SY
75, one layer    m4a1_eng, m4a2        (m4sherman),   rotor 51 [V],   rotor box in the  size n.f.; plan
                                       69.2 / 69.2    front 76        opening, 69.2     box: 30 %
                                       (m4a1), 69.2                   kept round it     default (no
                                       / 69 (m4a2)                                      estimate) [I]
    inputs S:B Y:C-rotor. m4a2 is the Soviet lend-lease def. Survey B (GoH 100 % plate).

USA: Sherman     m4a3e2_jumbo,         178 / 152.4    178 [I] / 152   keep / 44.3 [I]   size n.f.; plan  I    SY
Jumbo            m4a3e2_jumbo_76,                     [I], rotor [I]  rotor box in the  box: 30 %
                 m4a3e2_jumbo_76_vet                                  opening           default (no
                                                                                        estimate) [I]
    inputs S:B Y:C-rotor. Rotor inferred from the M34A1 mount. Survey B.
```

### NONE (21 families, 53 defs, 61 rows, incl. 10 undecided defs and Black Prince ignored)

```
nation / family  defs                  now M / P      real M / P      proposed M / P    opening (basis)  cf   src
---------------  --------------------  -------------  --------------  ----------------  ---------------  ---  -----
Britain: Black   black_prince          152 / 152      -               no change         -                -    MANT
Prince
    inputs S:A. IGNORED BY OWNER ORDER. Ignored by owner order 2026-12-11 ("Ignore black prince"). Survey had it as A.

Britain:         mk2daimler,           16 / 16        16 / 16, small  no change         -                I    SY
Daimler,         mk2daimler_43,                       port
Tetrarch         mk2daimler_lj, mk7,
                 mk7_43
    inputs S:B Y:B.

Britain:         matildamk1            60 / 60        MG turret,      no change         -                I    SY
Matilda I                                             small aperture
    inputs S:B Y:B.

Britain:         staghound,            25 / 38.6 +    -               no change         -                V    SY
Staghound I, E1  staghound_e1          plate 0.1                      (plate_mantlet
                                                                      0.1 exists)
    inputs S:B Y:B(done).

Germany: Marder  marder_3h             10 / 10        open top,       no change         -                I    SX
III H                                                 shield on
                                                      shield
    inputs S:B X:B.

Germany: Open    hummel, nashorn,      shield / open  open top, gun   no change         -                V    MANT
tops (SPG)       nashorn_ger2,                        shield
                 nashorn_ss, wespe,
                 wespe_ger2,
                 sdkfz250_11
    inputs S:N.

Germany:         ostwind,              7 / plate 0.1  open Flak       no change (done)  -                V    SX
Ostwind,         ostwind_ger2,                        turret
Wirbelwind       welberwind
    inputs S:A-done X:A-done.

Germany: Pz      pzkpfw38t_aufk        30 / plate     -               no change         -                V    SX
38(t) Aufkl.                           0.1                            (plate_mantlet
                                                                      0.1 exists)
    inputs S:B X:B.

Germany: Pz VII  pzkpfw756             90 / 100.2     paper tank, no  no change         -                I    SX
Loewe                                                 drawing
    inputs S:B X:B.

Germany:         np_sdkfz234_3         14.5 / 30      14.5 / open     no change (open   -                V    OT
Sd.Kfz. 234/3                          (hull box)     top             top)
    inputs S:U L:N. The 30 behind is the closed hull box of the model, not armour.

Germany:         sdkfz7_2              4.5 / nothing  gun shield      no change (done)  -                V    SX
Sd.Kfz. 7/2
    inputs S:A-done X:A-done.

USA: Lee, Grant  grant_m3, grant_m3r,  38.1 / 0.1     -               no change (done)  -                V    SY
                 m3grant
    inputs S:B Y:B(done).

USA: M12 GMC     m12gmc, m12gmc_vet    15 / nothing   open top        no change (done)  -                V    SY,
                 (6 rows)              or bucket                                                              MANT
    inputs S:N/A-done Y:A-done.

USA: M18         m18                   25.4 / 25.4    19.05 / 25.4 +  no change         -                I    OT
Hellcat                                               rotor           (shield value:
                                                                      value table)
    inputs S:U L:B. VALUE CHANGE APPLIED (section 4): m18 19.1. B or PORT turns on the rotor thickness (TM 9-1308 not
    read).

USA: M7 HMC      m7, m7_eng            12.7-13 /      open top        no change         -                V    MANT
                                       side 12.7
    inputs S:N.

USA: Sherman     m4a3_75, m4a3_zippo,  82.7 / rotor   89 / rotor 51   no change (rotor  -                V    SY
75, two layer    m4a3c, m4a4,          44.3 (M4A4     [V]             layer exists)
                 m4a4_firefly,         group: 44.3 /
                 m4a4_firefly_elite_g  82.7)
                 un,
                 m4a4_firefly_tulip,
                 m4a4_firefly_vet,
                 m4a4_tulip
    inputs S:B Y:B. M4A4 group carries the layers in reverse order (44.3 outside): check in armorview which face a ray
    meets first.

USSR: SU-76      su76, su76_guard      10 / top 25    open top        no change         -                V    MANT
    inputs S:N.

Italy: L3/35     l335, l335c, l35lf    14 / 14 (two   n.f. / 13.5-14  no change         -                I    IH
                 (6 rows)              volumes each)  [V]             (undecided: PORT
                                                                      once a port size
                                                                      is found)
    inputs S:U L:C/U. UNDECIDED: kept as now by the plan. Only the part over the superstructure front can be a port.

Japan: Ho-Ri     ho-ri, ho-ri_1 (3     250 / 125      unknown / 125   no plate change   -                -    JP
                 rows)                                (design)        (paper design);
                                                                      mantlet 250 ->
                                                                      125 [I]
    inputs S:U L:U. UNDECIDED: kept as now by the plan. ORDERED / DECIDED: Ho-Ri front 125 (RULES 3, wave 18) - not
    re-proposed, flag only. VALUE CHANGE APPLIED (section 4): ho-ri 125.0, ho-ri_1 125.0. Never completed; mantlet 250
    has no source. ho-ri_1 has mantlet1 and mantlet2.

USSR: T-26,      t26, t60, t70,        15 / 15, 20 /  mod figures     no change (no     -                I    SY
T-60, T-70       t70_guard             15, 43.3 / 50                  source read)
    inputs S:B Y:C. UNDECIDED: kept as now by the plan. ORDERED / DECIDED: t60 mantlet 20 (BAL) - not re-proposed,
    flag only. Allied screen proposed PORT (low priority, no source read); plan: NONE.

Finland: BT-42   bt42                  13 / 15        no source       no change (no     -                I    SX,
                                                                      source)                                 SY
    inputs S:B X:B Y:C. UNDECIDED: kept as now by the plan. Inputs disagree: Axis screen B (leave), Allied screen PORT
    (low).
```

## 4. Value changes proposed besides the plate

36 rows, 57 defs. applied = taken into the build plan by the rule in section 5 (owner: "you can change the paper
designs and those that disagree"). Tag: V two sources, I one source or best estimate. WAS ORDERED = on the
already-ordered list (RULES.md section 3 incl. BALANCE "Mantlets at a glance"); 4 rows replaced by the sourced value
on the owner answer of 2026-12-11, "Use sourced values". When the build lands, the builder updates RULES.md section 3
and BALANCE "Mantlets at a glance" for these four (not edited here). Brummbar 250.0 stays: owner 2026-12-11 "brumbar
at 250". Owner 2026-12-11: "Remember that any changed numbers still need to keep the earlier applied cast numbers". So
every change is compared nominal with nominal, and the value written follows RULES.md A1 for cast parts: V = N x
min(1, 0.7866 + 0.0016 x N), one decimal (100 -> 94.7, 110 -> 105.9, 75 -> 68.0, 45 -> 38.6; factor 1 from 134 mm up);
rolled plates 1:1 (A2). Cast or not from GoH material (CastSteel), the def "cast: nominal N mm x F" comments and the
build of the part; [I] = inferred. The builder writes the comment form shown under each row.

```
defs                part        now (nominal)    nominal  cast     written  src    cf  flag          applied
------------------  ----------  ---------------  -------  -------  -------  -----  --  ------------  -------------
staghound_mk3       mantlet     25 (nominal 25,  50.8     yes      44.1     DB     I   first lot     yes
                                GoH Staghound
                                I)
    proposed 50.8 (Crusader III turret). 25 is a GoH copy of the Staghound I part, no source for this turret. Comment:
    "cast: nominal 50.8 mm x 0.8679 = 44.1" (cast as the Crusader mantlets of the mod (crusaderaa2, crusaderii)).

pz3e                mantlet     20 (nominal 20)  30       no       30.0     DB     V   first lot     yes
    proposed 30. two sources. Comment: "rolled: nominal 30 mm 1:1 = 30.0" (internal 3.7 cm mantlet, rolled (as pz3j /
    pz4g: not cast)).

churchill_mk_ix     mantlet     110 (nominal     152.4    yes      152.4    DB     I   first lot     yes
                                110)
    proposed 152.4. 110 has no source. Comment: "cast: nominal 152.4 mm x 1 (capped) = 152.4" (cast turret front, def:
    nominal 152.4 x 1).

churchill_mk_v_cs   mantlet     110 (nominal     89       yes      82.7     DB     I   first lot     yes
                                110)
    proposed 88.9 / 89 (turret front figure). 110 has no source. Comment: "cast: nominal 89 mm x 0.9290 = 82.7" (cast,
    as the def turret front "nominal 89 mm x 0.9290").

crusaderii          mantlet     33.1 (cast,      49       yes      42.4     DB     V   first lot     yes
                                nominal 39)
    proposed 49 nominal. two sources; nominal 39 vs 49 differ. Comment: "cast: nominal 49 mm x 0.8650 = 42.4" (def:
    "cast: nominal 39 mm x 0.8490").

crusaderaa2         mantlet     44.1 (cast,      -        -        -        DB     -   first lot     no
                                nominal 50.8)
    proposed none (30 is the front plate). no mantlet figure exists to change to.

mk6, mk6_42         mantlet     50.8 (nominal    50.8     yes [I]  44.1     SY,    I   first lot     yes
                                50.8, written                               MANT
                                uncast)
    proposed 50.8 nominal, cast as crusaderaa2. coordinator pick [I]: owner "you can change the paper designs and
    those that disagree" + "any changed numbers still need to keep the earlier applied cast numbers"; same Crusader
    mantlet as crusaderaa2 44.1 cast. Comment: "cast: nominal 50.8 mm x 0.8679 = 44.1" (as crusaderaa2 "cast: nominal
    50.8 mm x 0.8679").

chi-ha57            mantlet     35 (nominal 35,  25       no [I]   25.0     JP     I                 yes
                                MACE)
    proposed 25 (50 in one source). mod disagrees with both; 25 is the main reading. Comment: "rolled: nominal 25 mm
    1:1 = 25.0" (Japanese riveted / bolted plate turret, no GoH file).

ke-nu               mantlet     30 (nominal 30)  25       no [I]   25.0     JP     I                 yes
    proposed 25 (chi-ha57 turret). same turret as chi-ha57. Comment: "rolled: nominal 25 mm 1:1 = 25.0" (as chi-ha57).

chi-ha47,           turret      57 (nominal 57,  33       no [I]   33.0     JP     I   WAS ORDERED   yes
chi-ha120           front       MACE)                                                  57 [M] wave
                                                                                       22
    proposed 33 (Zaloga 2012). owner 2026-12-11 "Use sourced values"; 33 is a book figure (Zaloga 2012), 25 only in a
    game wiki. Comment: "rolled: nominal 33 mm 1:1 = 33.0" (riveted plate turret front).

chi-he              mantlet     50               -        -        -        JP     I                 no
    proposed 40 or 50. mod equals one reading.

chi-ri, chi-ri_2    mantlet     100 (nominal     75       no [I]   75.0     JP     I   prototype     yes
                                100)
    proposed 75 (design maximum). prototype; 100 is above the design maximum. Comment: "rolled: nominal 75 mm 1:1 =
    75.0" (Japanese rolled plate, no GoH file).

chi-to, chi-to_2    mantlet     75               -        -        -        JP     I   prototype     no
    proposed 50-75. mod inside the sourced range.

ho-ni_3             mantlet /   30 / 25          -        -        -        JP     I                 no
                    front
    proposed 25 or 51 / 25 or 50. front equals one reading; shield split 25 / 51, no best pick.

ho-ri, ho-ri_1      mantlet     250 (nominal     125      no [I]   125.0    JP     I   paper design  yes
                                250)
    proposed 125 (design front). paper; 250 has no source, best design figure 125 (front 125 untouched). Comment:
    "rolled: nominal 125 mm 1:1 = 125.0" (design figure is a rolled plate).

pzkpfw756 (Loewe)   mantlet     90               -        -        -        SX     -   paper design  no
    proposed no figure. no figure in any source.

is3                 mantlet     160 (vanilla,    250      yes      250.0    OT     V   vanilla def:  yes
                                nominal)                                               new mod def
    proposed 250. 250 in three sources; turret front not applied (layout split). Comment: "cast: nominal 250 mm x 1
    (capped) = 250.0" (cast mantlet and turret).

m18                 gun shield  25.4 (nominal,   19.05    no [I]   19.1     OT     V                 yes
                                GoH turret4, no
                                cast note)
    proposed 19.05. two sources. Comment: "rolled: nominal 19.05 mm 1:1 = 19.1" (GoH and the def carry it uncast).

turan1, turan1_44   mantlet     50 (nominal 50)  10       no       10.0     IH     I                 yes
    proposed 10 (shield 2 x 4-5 spaced). mod disagrees; one source. Comment: "rolled: nominal 10 mm 1:1 = 10.0" (two
    thin spaced plates).

turan2, turan2_vet  mantlet     50 (nominal 50)  25       no [I]   25.0     IH     I                 yes
    proposed 25. mod disagrees; game wiki only. Comment: "rolled: nominal 25 mm 1:1 = 25.0" (riveted plate turret).

turan3, turan3_vet  mantlet     50 (nominal 50)  33       no [I]   33.0     IH     I   prototype     yes
    proposed 33. prototype; game wiki only. Comment: "rolled: nominal 33 mm 1:1 = 33.0" (riveted plate turret).

t34_0               mantlet     12.2 (cast,      45       yes [I]  38.6     SY,    I                 yes
                                nominal 15,                                 MANT
                                GoH)
    proposed 45 (as the 1940-41 T-34). nominal 15 has no historical source; 45 nominal. Comment: "cast: nominal 45 mm
    x 0.8586 = 38.6" (def: GoH L-11 mantlet CastSteel, "cast: nominal 15 mm x 0.8106").

pz6h                turret1     130 (nominal     100      no       100.0    SX     V   WAS ORDERED   yes
                    front       130, rolled)                                           (BAL glance)
    proposed 100 (Tiger I frame). owner 2026-12-11 "Use sourced values"; 100 frame in two sources, the other Tiger I
    defs already 100. Comment: "rolled: nominal 100 mm 1:1 = 100.0" (rolled turret front (the mantlet 129.3 = cast 130
    stays)).

sdkfz182b           mantlet /   117.4 (cast,     -        -        -        SX     I                 no (dropped)
                    front       nominal 120) /
                                100
    proposed 110 / 185 as pz6bh. Dropped: 117.4 is GoH tiger2p (Porsche turret) nominal 120 cast-reduced; 110 / 185
    are the Henschel pz6bh figures, a different turret.

pz4e                mantlet     vol 35, macro    35       no       35.0     SX     I                 yes
                    macro       50 (nominal,
                                not cast)
    proposed 35 (one is a slip). macro disagrees with vol (macro covers no volume today). Comment: "rolled: nominal 35
    mm 1:1 = 35.0" (def: "not cast; as pz3j.def and pz4g.def").

pz4h x3, pz4j x2    turret      50               -        -        -        SX     I                 no
                    front
    proposed 50 or 80. mod equals one reading.

achilles,           mantlet     50.2 (cast,      -        -        -        SY     I                 no (dropped)
achilles_elite_gun              nominal 57.15)
    proposed 57 (same shield as M10). Dropped: nominal 57.15 already equals the M10 figure; only the cast-reduced 50.2
    looked different.

centurion           mantlet     200 (nominal     152.4    yes      152.4    DB     V                 yes
                                200)
    proposed 152.4. two sources; 200 has none. Comment: "cast: nominal 152.4 mm x 1 (capped) = 152.4" (cast mantlet).

su85, su85_guard    mantlet     45.2 (cast,      60       yes      53.0     DB     I                 yes
                                nominal 52,
                                GoH)
    proposed 60 nominal. nominal 52 vs 60 differ. Comment: "cast: nominal 60 mm x 0.8826 = 53.0" (def: "cast: nominal
    52 mm x 0.8698").

jagdpanther x3      mantlet     120 (nominal,    100      yes      94.7     DB     V   WAS ORDERED   yes
                                no cast note)                                          120 (BAL
                                                                                       glance)
    proposed 100 nominal. owner 2026-12-11 "Use sourced values"; 100 in two sources. Comment: "cast: nominal 100 mm x
    0.9466 = 94.7" (cast Saukopf mantlet (as Panther 94.7 / Tiger II 105.9)).

elefant,            mantlet     123.3 (cast,     110      yes      105.9    DB     V   WAS ORDERED   yes
elefant_ger2                    nominal 125)                                           cradle 123.3
    proposed 110 nominal (two Soviet reports). owner 2026-12-11 "Use sourced values"; nominal 125 vs 110 differ, two
    reports agree on 110. Comment: "cast: nominal 110 mm x 0.9626 = 105.9" (def: "cast: nominal 125 mm x 0.9866").

brummbar,           mantlet     250.0 (cast,     -        -        -        BR     I   ORDERED       no
brummbar_early                  nominal 250 x                                          250.0, kept
                                1)
    proposed keep 250 (no ball figure found). owner 2026-12-11 "brumbar at 250": no change. Brummbar lookup
    (MANTL/brummbar/LOOKUP.md): ball mount figure not found in 20 sources, bracket 100-250 [I]; flags only: casemate
    front 100 at 38-40 deg [V], casemate sides 50 [V], hull front s1 50 + 50 bolted [V], s2-s4 80 [V].

kv2                 mantlet     90               -        -        -        DB     I                 no
    proposed 90 or 110. mod equals one reading.

kv1s x3             mantlet     48.1             -        -        -        SY,    I                 no
                                                                            MANT
    proposed GoH 90, game wiki ~50. no historical figure; mod near the wiki.

stug4g, stug4g_vet  plate       "engine" 30      80       no       80.0     DB     I                 yes
                    behind      (rolled)
    proposed casemate front 80. mapping wrong: the port sits in the 80 casemate front. Comment: "rolled: nominal 80 mm
    1:1 = 80.0" (rolled 50 + 30 bolted casemate (layered boxes as in the def)).

lvt4                turret      38.1             -        -        -        OT     I                 no
                    front
    proposed 38.1 or 25.4. mod equals one reading.

```

## 5. Build plan

The owner delegated the choices ("Do as you think best for all the mantlet changes. Just make sure none of the 0.1
backing turret dummy plates are exposed to blasts or hits by themselves"). Rules used, from the coordinator,
2026-12-11:
- FULL where the sources show the mantlet is the only armour across nearly the whole face: Japanese tanks actually
  built (Chi-Ri prototype included; Ho-Ri not), Toldi, M36 / M36B1, Matilda II if the outline check allows, and the
  first lot.
- PORT where the existence of an opening is sourced: Tiger I, Panther, Tiger II, Pz II / III / IV / 38(t), StuG,
  Hetzer, Jagdpanzer IV, Jagdtiger, Sturmtiger, Jagdpanther, Brummbar, Elefant, T-34, KV, IS, SU / ISU, M10 / Achilles,
  M5A1, 76 and 105 mm Shermans, M26, M24, M8 (HMC and Greyhound), Comet, Centurion, KV-2, Turan, P40, Valentine, BA-11,
  LVT(A)(4), sIG 33 B.
- ROTOR for the early 75 mm Shermans and the Jumbos (44.3 behind the opening).
- NONE for confirmed solid plates, open tops, paper designs or units with no source (Ho-Ri, Loewe, BT-42, T-26 / T-60
  / T-70), L3 tankettes (undecided), Black Prince (owner: ignore).
- Value changes (owner 2026-12-11: "you can change the paper designs and those that disagree"): applied where two
  sources agree (V), where the mod value has no source or disagrees with a sourced value, and on paper / prototype
  designs (best lookup estimate, [I]). Not applied where the mod value already equals one of two split readings or no
  figure exists. Four values ordered earlier (pz6h front 130, Chi-Ha turret front 57, jagdpanther 120, elefant 123.3)
  are replaced (brummbar 250 stays: owner "brumbar at 250"): owner 2026-12-11 "Use sourced values"; the builder updates
  RULES.md section 3 and BALANCE "Mantlets at a glance" when the build lands. Never: Black Prince, ranges, shell values.

Box rule (no 0.1 plate may be hit or blasted on its own):

- FULL box: the mantlet window, trimmed to the mantlet outline so no ray meets the 0.1 without passing the mantlet
  (leak 0). staghound_mk3 and Crusader I / I CS / II leak 0.2 with a plain box today: trim to a polyhedron.
- PORT and ROTOR box: the opening estimate in the table, but never larger than the face the mantlet volume fully
  covers with a margin: inset from the mantlet outline by at least 10 % of the mantlet width and height on every side
  (so at most 64 % of the face), centred on the gun axis. Where no source gives any estimate: 30 % [I]. The builder
  sizes every box on the model (MANT/scr/shape.js window, armorview ray view); shares and mm here are starting points,
  not sizes.
- Check per build: front, side, top and bottom rays that reach a 0.1 box must all pass the mantlet first (no 0.1
  exposed to a hit or a blast on its own), then a shot and a blast next to the mantlet in game, game.log read [T].

Plan totals: FULL 32, PORT 152, ROTOR 7, NONE 53 defs (244 defs); value change applied on 36 defs. Same rows in
E:\arsenal-tmp\wave28\MANTL\BUILDPLAN.tsv.

Per batch (owner of the def files: P/batches/NN.txt). "-" = no batch owns the def: hetzer_ger2, is3, isu122,
isu122_44, isu122_guard, isu122_guard_44, isu152, isu152_guard (batch_def "-" in the survey too; is3 runs on the
vanilla def). The coordinator assigns these before building.

```
batch  FULL  PORT  ROTOR  NONE  value  defs
-----  ----  ----  -----  ----  -----  ----
-      0     8     0      0     1      8
01     0     2     0      3     0      5
02     0     0     0      1     0      1
03     1     0     0      4     1      5
08     4     8     0      3     9      15
09     0     28    0      1     0      29
10     0     12    0      4     1      16
11     4     5     0      2     3      11
12     2     3     0      10    2      15
13     11    5     0      4     1      20
14     3     15    2      4     3      24
15     1     3     5      9     0      18
16     6     16    0      7     3      29
17     0     31    0      0     5      31
18     0     16    0      1     7      17
all    32    152   7      53    36     244
```

One row per def, by batch. mantlet / plate = now -> new (mm; "vol mm" for the plate behind). vc = value change.

```
def                   bt  treat  mantlet          plate behind                 opening box             vc   src
--------------------  --  -----  ---------------  ---------------------------  ----------------------  ---  --------
hetzer_ger2           -   PORT   53 -> same       body3 53 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
is3                   -   PORT   - -> 250.0       turret - -> 0.1 in the box,  41 % (m box est)        yes  OT
                                                  plate kept round it
isu122                -   PORT   94.7 -> same     body5 65 -> 0.1 in the box,  30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
isu122_44             -   PORT   94.7 -> same     body5 65 -> 0.1 in the box,  30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
isu122_guard          -   PORT   94.7 -> same     body5 65 -> 0.1 in the box,  30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
isu122_guard_44       -   PORT   94.7 -> same     body5 65 -> 0.1 in the box,  30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
isu152                -   PORT   94.7 -> same     body5 65 -> 0.1 in the box,  30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
isu152_guard          -   PORT   94.7 -> same     body5 65 -> 0.1 in the box,  30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
ba11                  01  PORT   13 -> same       turret 0.1 -> 0.1 in the     42 % (m box est)        no   OT
                                                  box, plate kept round it
m8grayhound           01  PORT   25.4 -> same     turret 19.1 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
mk2daimler            01  NONE   16 -> same       turret 16 -> same            -                       no   SY
mk2daimler_43         01  NONE   16 -> same       turret 16 -> same            -                       no   SY
mk2daimler_lj         01  NONE   16 -> same       turret 16 -> same            -                       no   SY
np_sdkfz234_3         02  NONE   14.5 -> same     body 30 -> same              -                       no   OT
staghound_mk3 *       03  FULL   25 -> 44.1       turret 50.8 -> 0.1 behind    whole mantlet window,   yes  DB, MANT
                                                  the whole mantlet            trimmed to its outline
sdkfz250_11           03  NONE   25 -> same       body5 10 -> same             -                       no   MANT
sdkfz7_2              03  NONE   4.5 -> same      - - -> same                  -                       no   SX
staghound             03  NONE   25 -> same       turret 38.6 -> same          -                       no   SY
staghound_e1          03  NONE   25 -> same       turret 38.6 -> same          -                       no   SY
chi-ri                08  FULL   100 -> 75.0      turret 75 -> 0.1 behind the  whole mantlet window,   yes  JP
                                                  whole mantlet                trimmed to its outline
chi-ri_2              08  FULL   100 -> 75.0      turret 75 -> 0.1 behind the  whole mantlet window,   yes  JP
                                                  whole mantlet                trimmed to its outline
churchill_mk_ix *     08  FULL   110 -> 152.4     turret 152.4 -> 0.1 behind   whole mantlet window,   yes  DB, MANT
                                                  the whole mantlet            trimmed to its outline
churchill_mk_v_cs *   08  FULL   110 -> 82.7      turret 82.7 -> 0.1 behind    whole mantlet window,   yes  DB, MANT
                                                  the whole mantlet            trimmed to its outline
brummbar              08  PORT   250 -> same      body6 100 -> 0.1 in the      mm upper bound (DB),    no   BR, DB,
                                                  box, plate kept round it     max 64 %                     MANT
centurion             08  PORT   200 -> 152.4     turret 165 -> 0.1 in the     mm box est (DB), max    yes  DB, MANT
                                                  box, plate kept round it     64 %
elefant               08  PORT   123.3 -> 105.9   body4 200 -> 0.1 in the      mm upper bound (DB),    yes  DB, MANT
                                                  box, plate kept round it     max 64 %
elefant_ger2          08  PORT   123.3 -> 105.9   body4 200 -> 0.1 in the      mm upper bound (DB),    yes  DB, MANT
                                                  box, plate kept round it     max 64 %
is1                   08  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is1_guard             08  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is122                 08  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is122_guard           08  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
black_prince          08  NONE   152 -> same      turret 152 -> same           -                       no   MANT
(ignored)
ho-ri (undecided)     08  NONE   250 -> 125.0     body4 125 -> same            -                       yes  JP
ho-ri_1 (undecided)   08  NONE   250 / 250 ->     body5 125 -> same            -                       yes  JP
                                 125.0
is2                   09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is2_44                09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is2_elite             09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is2_elite_44          09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is2_guard             09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
is2_guard_44          09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]; lower
                                                                               lip outside it
jagdtiger             09  PORT   200 -> same      body4 250 -> 0.1 in the      30 % (est)              no   SX
                                                  box, plate kept round it
jagdtiger_ger2        09  PORT   200 -> same      body4 250 -> 0.1 in the      30 % (est)              no   SX
                                                  box, plate kept round it
kv1                   09  PORT   83.8 -> same     turret 100.2 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
kv1_40                09  PORT   68 -> same       turret2 68 -> 0.1 in the     30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
kv1_41                09  PORT   83.8 -> same     turret2 83.8 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
kv1_42                09  PORT   83.8 -> same     turret 100.2 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
kv1_guard             09  PORT   83.8 -> same     turret 100.2 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
kv1s                  09  PORT   75.3 / 48.1 ->   turret 75.3 -> 0.1 in the    30 % default (no        no   SY
                                 same             box, plate kept round it     estimate) [I]
kv1s_42               09  PORT   75.3 / 48.1 ->   turret 75.3 -> 0.1 in the    30 % default (no        no   SY
                                 same             box, plate kept round it     estimate) [I]
kv1s_guard            09  PORT   75.3 / 48.1 ->   turret 75.3 -> 0.1 in the    30 % default (no        no   SY
                                 same             box, plate kept round it     estimate) [I]
kv2                   09  PORT   90 -> same       turret 75 -> 0.1 in the      mm box est (DB), max    no   DB, MANT
                                                  box, plate kept round it     64 %
kv8_41                09  PORT   68 -> same       turret2 83.8 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
kv85                  09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
kv85_guard            09  PORT   100 -> same      turret 94.7 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m26_pershing          09  PORT   110.5 -> same    turret1 102 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m26_pershing_vet      09  PORT   110.5 -> same    turret1 102 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m26e4                 09  PORT   110.5 -> same    turret1 102 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m26e4_ace             09  PORT   110.5 -> same    turret1 102 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
pz6e_hun              09  PORT   129.3 -> same    turret1 100 -> 0.1 in the    64 % cap (est ~70 %)    no   SX
                                                  box, plate kept round it
pz6e_hun_vet          09  PORT   129.3 -> same    turret1 100 -> 0.1 in the    64 % cap (est ~70 %)    no   SX
                                                  box, plate kept round it
sdkfz182b             09  PORT   117.4 -> same    turret 100 -> 0.1 in the     30 % (est 25-35 %)      no   SX
                                                  box, plate kept round it
su152                 09  PORT   94.7 -> same     body3 75 -> 0.1 in the box,  30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
pzkpfw756             09  NONE   90 -> same       turret1 100.2 -> same        -                       no   SX
pz6bh                 10  PORT   105.9 -> same    turret 185 -> 0.1 in the     30 % (est 25-35 %)      no   SX
                                                  box, plate kept round it
pz6bh_ace             10  PORT   105.9 -> same    turret 185 -> 0.1 in the     30 % (est 25-35 %)      no   SX
                                                  box, plate kept round it
pz6bh_ger2            10  PORT   105.9 -> same    turret 185 -> 0.1 in the     30 % (est 25-35 %)      no   SX
                                                  box, plate kept round it
pz6bh_ss              10  PORT   105.9 -> same    turret 185 -> 0.1 in the     30 % (est 25-35 %)      no   SX
                                                  box, plate kept round it
pz6bh_vet             10  PORT   105.9 -> same    turret 185 -> 0.1 in the     30 % (est 25-35 %)      no   SX
                                                  box, plate kept round it
pz6e                  10  PORT   129.3 -> same    turret 100 -> 0.1 in the     64 % cap (est ~70 %)    no   SX
                                                  box, plate kept round it
pz6e_ace              10  PORT   129.3 -> same    turret 100 -> 0.1 in the     64 % cap (est ~70 %)    no   SX
                                                  box, plate kept round it
pz6e_ger2             10  PORT   129.3 -> same    turret 100 -> 0.1 in the     64 % cap (est ~70 %)    no   SX
                                                  box, plate kept round it
pz6e_hungarian        10  PORT   129.3 -> same    turret 100 -> 0.1 in the     64 % cap (est ~70 %)    no   SX
                                                  box, plate kept round it
pz6h                  10  PORT   129.3 -> same    turret1 130 -> 100.0; 0.1    64 % cap (est ~70 %)    yes  SX
                                                  in the box, plate kept
                                                  round it
sturmtiger            10  PORT   80 / 110 ->      body1 150 -> 0.1 in the      60 % (est)              no   SX
                                 same             box, plate kept round it
veteran_tiger         10  PORT   129.3 -> same    turret 100 -> 0.1 in the     64 % cap (est ~70 %)    no   SX
                                                  box, plate kept round it
bt42 (undecided)      10  NONE   13 -> same       turret 15 -> same            -                       no   SX, SY
l335 (undecided)      10  NONE   14 / 14 -> same  body2 14 / body1 14 -> same  -                       no   IH
l335c (undecided)     10  NONE   14 / 14 -> same  body2 14 / body1 14 -> same  -                       no   IH
l35lf (undecided)     10  NONE   14 / 14 -> same  body4 14 / body3 14 -> same  -                       no   IH
chi-ha57              11  FULL   35 -> 25.0       turret 32 -> 0.1 behind the  whole mantlet window,   yes  JP
                                                  whole mantlet                trimmed to its outline
ha-go                 11  FULL   12 -> same       turret 12 -> 0.1 behind the  whole mantlet window,   no   JP
                                                  whole mantlet                trimmed to its outline
ho-ni_3               11  FULL   30 -> same       body5 25 -> 0.1 behind the   whole mantlet window,   no   JP
                                                  whole mantlet                trimmed to its outline
ke-nu                 11  FULL   30 -> 25.0       turret 32 -> 0.1 behind the  whole mantlet window,   yes  JP
                                                  whole mantlet                trimmed to its outline
lvt4                  11  PORT   38.1 -> same     turret 38.1 -> 0.1 in the    35 % (m box est)        no   OT
                                                  box, plate kept round it
m24                   11  PORT   38 -> same       turret 38 -> 0.1 in the      30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m5a1                  11  PORT   50.8 -> same     turret1 44.4 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m5a1_eng              11  PORT   50.8 -> same     turret1 44.4 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m8                    11  PORT   38.1 -> same     turret 38.1 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I];
                                                                               geometry check first
m18                   11  NONE   25.4 -> 19.1     turret 25.4 -> same          -                       yes  OT
marder_3h             11  NONE   10 -> same       body4 10 -> same             -                       no   SX
chi-ha120             12  FULL   35 -> same       turret 57 -> 33.0; 0.1       whole mantlet window,   yes  JP
                                                  behind the whole mantlet     trimmed to its outline
chi-ha47              12  FULL   35 -> same       turret 57 -> 33.0; 0.1       whole mantlet window,   yes  JP
                                                  behind the whole mantlet     trimmed to its outline
p40                   12  PORT   60 -> same       turret 60 -> 0.1 in the      30 % default (no        no   IH
                                                  box, plate kept round it     estimate) [I]
pz2l                  12  PORT   30 -> same       turret 30 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pzkpfw38t_b           12  PORT   25 -> same       turret 25 -> 0.1 in the      35 % (est)              no   SX
                                                  box, plate kept round it
matildamk1            12  NONE   60 -> same       turret 60 -> same            -                       no   SY
mk7                   12  NONE   16 -> same       turret 16 -> same            -                       no   SY
mk7_43                12  NONE   16 -> same       turret 16 -> same            -                       no   SY
pzkpfw38t_aufk        12  NONE   30 -> same       plate_mantlet 0.1 -> same    -                       no   SX
su76                  12  NONE   10 -> same       body1 25 -> same             -                       no   MANT
su76_guard            12  NONE   10 -> same       body1 25 -> same             -                       no   MANT
t26 (undecided)       12  NONE   15 -> same       turret 15 -> same            -                       no   SY
t60 (undecided)       12  NONE   20 -> same       turret2 15 -> same           -                       no   SY
t70 (undecided)       12  NONE   43.3 -> same     turret1 50 -> same           -                       no   SY
t70_guard             12  NONE   43.3 -> same     turret1 50 -> same           -                       no   SY
(undecided)
chi-he                13  FULL   50 -> same       turret 50 -> 0.1 behind the  whole mantlet window,   no   JP
                                                  whole mantlet                trimmed to its outline
chi-nu                13  FULL   50 -> same       turret 50 -> 0.1 behind the  whole mantlet window,   no   JP
                                                  whole mantlet                trimmed to its outline
chi-to                13  FULL   75 -> same       turret 75 -> 0.1 behind the  whole mantlet window,   no   JP
                                                  whole mantlet                trimmed to its outline
chi-to_2              13  FULL   75 -> same       turret 75 -> 0.1 behind the  whole mantlet window,   no   JP
                                                  whole mantlet                trimmed to its outline
crusaderaa2 *         13  FULL   44.1 -> same     turret 30 -> 0.1 behind the  whole mantlet window,   no   DB, MANT
                                                  whole mantlet                trimmed to its outline
crusaderi *           13  FULL   33.1 -> same     turret 20 -> 0.1 behind the  whole mantlet window,   no   DB, MANT
                                                  whole mantlet                trimmed to its outline
crusaderics *         13  FULL   33.1 -> same     turret 20 -> 0.1 behind the  whole mantlet window,   no   DB, MANT
                                                  whole mantlet                trimmed to its outline
crusaderii *          13  FULL   33.1 -> 42.4     turret 31.75 -> 0.1 behind   whole mantlet window,   yes  DB, MANT
                                                  the whole mantlet            trimmed to its outline
toldi1                13  FULL   13 -> same       turret 13 -> 0.1 behind the  whole mantlet window,   no   IH
                                                  whole mantlet                trimmed to its outline
toldi1_rocket         13  FULL   13 -> same       turret 13 -> 0.1 behind the  whole mantlet window,   no   IH
                                                  whole mantlet                trimmed to its outline
toldi2                13  FULL   33 -> same       turret 33 -> 0.1 behind the  whole mantlet window,   no   IH
                                                  whole mantlet                trimmed to its outline
achilles              13  PORT   50.2 -> same     turret 57.15 -> 0.1 in the   50 % (shield less       no   SY
                                                  box, plate kept round it     trunnion) [I]
achilles_elite_gun    13  PORT   50.2 -> same     turret 57.15 -> 0.1 in the   50 % (shield less       no   SY
                                                  box, plate kept round it     trunnion) [I]
brummbar_early        13  PORT   250 -> same      body2 100 -> 0.1 in the      mm upper bound (DB),    no   BR, DB,
                                                  box, plate kept round it     max 64 %                     MANT
cometa34              13  PORT   102 -> same      turret 102 -> 0.1 in the     mm box est (DB), max    no   DB, MANT
                                                  box, plate kept round it     64 %
cometa34_elite_gun    13  PORT   102 -> same      turret 102 -> 0.1 in the     mm box est (DB), max    no   DB, MANT
                                                  box, plate kept round it     64 %
grant_m3              13  NONE   38.1 -> same     body5 0.1 -> same            -                       no   SY
grant_m3r             13  NONE   38.1 -> same     body5 0.1 -> same            -                       no   SY
wespe                 13  NONE   10 -> same       body6 10 -> same             -                       no   MANT
wespe_ger2            13  NONE   10 -> same       body6 10 -> same             -                       no   MANT
ho-i                  14  FULL   50 -> same       turret 50 -> 0.1 behind the  whole mantlet window,   no   JP
                                                  whole mantlet                trimmed to its outline
m36                   14  FULL   76 -> same       turret2 31.7 -> 0.1 behind   whole mantlet window,   no   SY
                                                  the whole mantlet            trimmed to its outline
m36_vet               14  FULL   76 -> same       turret2 31.7 -> 0.1 behind   whole mantlet window,   no   SY
                                                  the whole mantlet            trimmed to its outline
flammpz38             14  PORT   53 -> same       body3 53 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
hetzer                14  PORT   53 -> same       body3 53 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
hetzer_ss             14  PORT   53 -> same       body3 53 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
jagdpanther           14  PORT   120 -> 94.7      body2 80 -> 0.1 in the box,  mm box est (DB), max    yes  DB, MANT
                                                  plate kept round it          64 %
jagdpanther_ss        14  PORT   120 -> 94.7      body2 80 -> 0.1 in the box,  mm box est (DB), max    yes  DB, MANT
                                                  plate kept round it          64 %
jagdpanther_vet       14  PORT   120 -> 94.7      body2 80 -> 0.1 in the box,  mm box est (DB), max    yes  DB, MANT
                                                  plate kept round it          64 %
jagdpanzer_iv         14  PORT   68 -> same       body5 75 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
jagdpanzer_iv_l48     14  PORT   68 -> same       body5 75 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
jagdpanzer_iv_l48_ss  14  PORT   68 -> same       body5 75 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
jagdpanzer_iv_ss      14  PORT   68 -> same       body5 75 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
jagdpanzer_iv_vet     14  PORT   68 -> same       body5 75 -> 0.1 in the box,  35 % (est)              no   SX
                                                  plate kept round it
m10wolverine          14  PORT   57 -> same       turret 57.15 -> 0.1 in the   50 % (shield less       no   SY
                                                  box, plate kept round it     trunnion) [I]
m10wolverine_42       14  PORT   57 -> same       turret 57.15 -> 0.1 in the   50 % (shield less       no   SY
                                                  box, plate kept round it     trunnion) [I]
m10wolverine_eng      14  PORT   57 -> same       turret 57.15 -> 0.1 in the   50 % (shield less       no   SY
                                                  box, plate kept round it     trunnion) [I]
m4a2_76w              14  PORT   83.8 -> same     turret2 56.4 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a2                  14  ROTOR  69.2 -> same     turret1 69 -> 44.3 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4sherman             14  ROTOR  82.7 -> same     turret1 69.2 -> 44.3 in the  30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
hummel                14  NONE   15 -> same       body3 10 -> same             -                       no   MANT
m12gmc                14  NONE   15 / 15 / 15 ->  bucket 10 / - - -> same      -                       no   SY, MANT
                                 same
m12gmc_vet            14  NONE   15 / 15 / 15 ->  bucket 10 / - - -> same      -                       no   SY, MANT
                                 same
m3grant               14  NONE   38.1 -> same     turret 69.2 -> same          -                       no   SY
m36b1                 15  FULL   76 -> same       turret2 31.7 -> 0.1 behind   whole mantlet window,   no   SY
                                                  the whole mantlet            trimmed to its outline
m4a3_105              15  PORT   84.8 -> same     turret1 82.7 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a3e8                15  PORT   83.8 -> same     turret2 83.8 -> 0.1 in the   30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a3e8_fury           15  PORT   83.8 -> same     turret 83.8 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a1                  15  ROTOR  69.2 -> same     turret1 69.2 -> 44.3 in the  30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a1_eng              15  ROTOR  69.2 -> same     turret1 69.2 -> 44.3 in the  30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a3e2_jumbo          15  ROTOR  178 -> same      turret 152.4 -> 44.3 in the  30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a3e2_jumbo_76       15  ROTOR  178 -> same      turret 152.4 -> 44.3 in the  30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a3e2_jumbo_76_vet   15  ROTOR  178 -> same      turret 152.4 -> 44.3 in the  30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
m4a3_75               15  NONE   82.7 -> same     turret1 44.3 -> same         -                       no   SY
m4a3_zippo            15  NONE   82.7 -> same     turret1 44.3 -> same         -                       no   SY
m4a3c                 15  NONE   82.7 -> same     turret1 44.3 -> same         -                       no   SY
m4a4                  15  NONE   44.3 -> same     turret1 82.7 -> same         -                       no   SY
m4a4_firefly          15  NONE   44.3 -> same     turret1 82.7 -> same         -                       no   SY
m4a4_firefly_elite_g  15  NONE   44.3 -> same     turret1 82.7 -> same         -                       no   SY
un
m4a4_firefly_tulip    15  NONE   44.3 -> same     turret2 82.7 -> same         -                       no   SY
m4a4_firefly_vet      15  NONE   44.3 -> same     turret1 82.7 -> same         -                       no   SY
m4a4_tulip            15  NONE   44.3 -> same     turret1 82.7 -> same         -                       no   SY
mk2a                  16  FULL   68 -> same       turret 68 -> 0.1 behind the  whole mantlet window,   no   SY
                                                  whole mantlet                trimmed to its outline
mk4 *                 16  FULL   89 -> same       turret 82.7 -> 0.1 behind    whole mantlet window,   no   DB, MANT
                                                  the whole mantlet            trimmed to its outline
mk4_42 *              16  FULL   89 -> same       turret 82.7 -> 0.1 behind    whole mantlet window,   no   DB, MANT
                                                  the whole mantlet            trimmed to its outline
mk6 *                 16  FULL   50.8 -> 44.1     turret 0.1 -> 0.1 behind     whole mantlet window,   yes  SY, MANT
                                                  the whole mantlet            trimmed to its outline
mk6_42 *              16  FULL   50.8 -> 44.1     turret 0.1 -> 0.1 behind     whole mantlet window,   yes  SY, MANT
                                                  the whole mantlet            trimmed to its outline
pz3e *                16  FULL   20 -> 30.0       turret 30 -> 0.1 behind the  whole mantlet window,   yes  DB, MANT
                                                  whole mantlet                trimmed to its outline
mk3                   16  PORT   57.9 -> same     turret 65 -> 0.1 in the      50 % (m box est)        no   OT
                                                  box, plate kept round it
mk3_43                16  PORT   57.9 -> same     turret 65 -> 0.1 in the      50 % (m box est)        no   OT
                                                  box, plate kept round it
pz3                   16  PORT   30 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz3_ger2              16  PORT   30 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz3_l                 16  PORT   30 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz3_m                 16  PORT   30 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz3_m_flamer          16  PORT   30 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz3_m_ss              16  PORT   30 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz3f                  16  PORT   20 -> same       turret 30 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz3f_ger2             16  PORT   20 -> same       turret 30 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz3j                  16  PORT   30 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz3n                  16  PORT   30 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz3n_42               16  PORT   30 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz3n_ss               16  PORT   30 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz4d                  16  PORT   35 -> same       turret 30 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz4f                  16  PORT   50 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
m7                    16  NONE   12.7 -> same     body5 12.7 -> same           -                       no   MANT
m7_eng                16  NONE   13 -> same       body5 12.7 -> same           -                       no   MANT
nashorn               16  NONE   30 -> same       turret 15 -> same            -                       no   MANT
nashorn_ger2          16  NONE   30 -> same       turret 15 -> same            -                       no   MANT
nashorn_ss            16  NONE   30 -> same       turret 15 -> same            -                       no   MANT
ostwind               16  NONE   7 -> same        plate_mantlet 0.1 -> same    -                       no   SX
ostwind_ger2          16  NONE   7 -> same        plate_mantlet 0.1 -> same    -                       no   SX
panther5g_hungarian   17  PORT   105.9 -> same    turret2 100 -> 0.1 in the    45 % (est 40-50 %)      no   SX
                                                  box, plate kept round it
pz4e                  17  PORT   35 -> macro      turret 30 -> 0.1 in the      40 % (est)              yes  SX
                                 35.0             box, plate kept round it
pz4g                  17  PORT   50 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz4g_42               17  PORT   50 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz4g_ger2             17  PORT   50 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz4h                  17  PORT   50 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz4h_ger2             17  PORT   50 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz4h_vet              17  PORT   50 -> same       turret1 50 -> 0.1 in the     40 % (est)              no   SX
                                                  box, plate kept round it
pz4j                  17  PORT   50 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz4j_vet              17  PORT   50 -> same       turret 50 -> 0.1 in the      40 % (est)              no   SX
                                                  box, plate kept round it
pz5a                  17  PORT   94.7 -> same     turret2 100 -> 0.1 in the    45 % (est 40-50 %)      no   SX
                                                  box, plate kept round it
pz5d                  17  PORT   94.7 -> same     turret2 100 -> 0.1 in the    45 % (est 40-50 %)      no   SX
                                                  box, plate kept round it
pz5g                  17  PORT   105.9 -> same    turret2 100 -> 0.1 in the    45 % (est 40-50 %)      no   SX
                                                  box, plate kept round it
pz5g_ace              17  PORT   105.9 -> same    turret2 100 -> 0.1 in the    45 % (est 40-50 %)      no   SX
                                                  box, plate kept round it
pz5g_ger2             17  PORT   105.9 -> same    turret2 100 -> 0.1 in the    45 % (est 40-50 %)      no   SX
                                                  box, plate kept round it
pz5g_veteran          17  PORT   105.9 -> same    turret2 100 -> 0.1 in the    45 % (est 40-50 %)      no   SX
                                                  box, plate kept round it
sig33b                17  PORT   30 -> same       body2 80 -> 0.1 in the box,  36 % (m box est)        no   OT
                                                  plate kept round it
stug3f                17  PORT   50 -> same       body2 30 -> 0.1 in the box,  40 % (est)              no   SX
                                                  plate kept round it
stug3f_8              17  PORT   50 -> same       body2 30 -> 0.1 in the box,  40 % (est)              no   SX
                                                  plate kept round it
stug3g                17  PORT   50 / 50 -> same  body2 80 -> 0.1 in the box,  mm box est (DB), max    no   DB, MANT
                                                  plate kept round it          64 %
stug3g_ace            17  PORT   50 / 50 -> same  body2 80 -> 0.1 in the box,  mm box est (DB), max    no   DB, MANT
                                                  plate kept round it          64 %
stug3g_vet            17  PORT   50 / 50 -> same  body2 80 -> 0.1 in the box,  mm box est (DB), max    no   DB, MANT
                                                  plate kept round it          64 %
stug4g                17  PORT   50 -> same       engine 30 -> 80.0; 0.1 in    mm box est (DB), max    yes  DB, MANT
                                                  the box, plate kept round    64 %
                                                  it
stug4g_vet            17  PORT   50 -> same       engine 30 -> 80.0; 0.1 in    mm box est (DB), max    yes  DB, MANT
                                                  the box, plate kept round    64 %
                                                  it
stuh42                17  PORT   50 / 50 -> same  body2 80 -> 0.1 in the box,  mm box est (DB), max    no   DB, MANT
                                                  plate kept round it          64 %
stuh42_vet            17  PORT   50 / 50 -> same  body2 80 -> 0.1 in the box,  mm box est (DB), max    no   DB, MANT
                                                  plate kept round it          64 %
su100                 17  PORT   68 -> same       body 75 -> 0.1 in the box,   30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
su100_guard           17  PORT   68 -> same       body 75 -> 0.1 in the box,   30 % default (no        no   SY
                                                  plate kept round it          estimate) [I]
su122                 17  PORT   45.2 / 45.2 ->   body 45 -> 0.1 in the box,   mm box est (DB), max    no   DB, MANT
                                 same             plate kept round it          64 %
su85                  17  PORT   45.2 -> 53.0     body 45 -> 0.1 in the box,   mm box est (DB), max    yes  DB, MANT
                                                  plate kept round it          64 %
su85_guard            17  PORT   45.2 -> 53.0     body 45 -> 0.1 in the box,   mm box est (DB), max    yes  DB, MANT
                                                  plate kept round it          64 %
ot_t34_3              18  PORT   83.8 -> same     turret 83.8 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
ot34_2                18  PORT   45 -> same       turret2 70 -> 0.1 in the     30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
t34_0                 18  PORT   12.2 -> 38.6     turret 45 -> 0.1 in the      30 % default (no        yes  SY
                                                  box, plate kept round it     estimate) [I]
t34_1                 18  PORT   45 -> same       turret 45 -> 0.1 in the      30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
t34_2                 18  PORT   45 -> same       turret 46.2 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
t34_2_ger             18  PORT   45 -> same       turret 46.2 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
t34_2_guard           18  PORT   45 -> same       turret 46.2 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
t34_3                 18  PORT   83.8 -> same     turret 83.8 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
t34_3_ger2            18  PORT   83.8 -> same     turret 83.8 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
t34_3_guard           18  PORT   83.8 -> same     turret 83.8 -> 0.1 in the    30 % default (no        no   SY
                                                  box, plate kept round it     estimate) [I]
turan1                18  PORT   50 -> 10.0       turret 50 -> 0.1 in the      175 mm wide x shield    yes  IH
                                                  box, plate kept round it     height, max 64 %
turan1_44             18  PORT   50 -> 10.0       turret 50 -> 0.1 in the      175 mm wide x shield    yes  IH
                                                  box, plate kept round it     height, max 64 %
turan2                18  PORT   50 -> 25.0       turret 50 -> 0.1 in the      30 % default (no        yes  IH
                                                  box, plate kept round it     estimate) [I]
turan2_vet            18  PORT   50 -> 25.0       turret 50 -> 0.1 in the      30 % default (no        yes  IH
                                                  box, plate kept round it     estimate) [I]
turan3                18  PORT   50 -> 33.0       turret1 75 -> 0.1 in the     30 % default (no        yes  IH
                                                  box, plate kept round it     estimate) [I]
turan3_vet            18  PORT   50 -> 33.0       turret1 75 -> 0.1 in the     30 % default (no        yes  IH
                                                  box, plate kept round it     estimate) [I]
welberwind            18  NONE   7 -> same        plate_mantlet 0.1 -> same    -                       no   SX
```
* = first lot, being built now.

## 6. Where the inputs disagree (also in the rows)

- Churchill IV (mk4, mk4_42): MANT: the mantlet carried the turret front (A). DB: the turret front IS the armour and
  the internal mantlet sits behind a slot (A*). Same build either way; they disagree on the reason, not on the 0.1.
- Churchill V CS, IX (churchill_mk_v_cs, churchill_mk_ix): The 110 has no source (DB). MANT keeps 110 and flags it
  (IX: 110 < 152.4 it would replace). DB: Mk IX heavy turret may never have been built. Same A vs A* reasoning split as
  Churchill IV.
- Matilda II (mk2a): Inputs disagree: survey B (GoH puts a plate behind 97 % of the face), screen A.
- Chi-Ha 57 turret (chi-ha57, ke-nu): Same turret, two mod mantlet figures (35 and 30). Sources disagree on 25 vs 50.
- Ho-Ni III (ho-ni_3): Sources disagree on front (25 / 50) and shield (25 / 51).
- M36, M36B1 (m36, m36_vet, m36b1): Inputs disagree: survey B (GoH plate behind 100 %), screen A; 31.7 is the side /
  ring figure.
- Pz III F-N (pz3f, pz3f_ger2, pz3, pz3_ger2, pz3j, pz3_l, pz3_m, pz3_m_ss, pz3_m_flamer, pz3n, pz3n_42, pz3n_ss):
  Inputs disagree on pz3f: SX gives an external 5 cm Blende (PORT); DB says pz3f may carry the 3.7 cm internal mantlet
  like pz3e (then FULL, mantlet 30). Check its gun.
- Valentine III (mk3, mk3_43): OT: PORT "leaning FULL"; turns on the opening size.
- LVT(A)(4) (lvt4): Turret front 38.1 vs 25.4: sources disagree.
- BT-42 (bt42): Inputs disagree: Axis screen B (leave), Allied screen PORT (low).
- Survey (GoH) case B against a screen case FULL / PORT / ROTOR on most turreted tanks: GoH keeps a plate behind, the
  history check finds an opening. Shown per row in "inputs".

## 7. Files read

E:\arsenal-tmp\wave28\MANT\MANTLETS.md, mantlets.tsv; E:\arsenal-tmp\wave28\MANTL\screenB-axis\SCREEN.md, screen.tsv;
E:\arsenal-tmp\wave28\MANTL\screenB-allies\SCREEN.md, screen.tsv; MANTL\jp, ithu, other, doubt: LOOKUP.md + lookup.tsv;
decided values: E:\arsenal-tmp\wave28\P\RULES.md section 3-4, E:\RobZ Realism\BALANCE.md "Mantlets at a glance";
batches: E:\arsenal-tmp\wave28\P\batches\01..18.txt.
Counts: script check, every live row of mantlets.tsv placed once (262 rows, 244 defs);
survey cases there: U 40, B 161, N 15, A-done 8, A 11, C 27.
