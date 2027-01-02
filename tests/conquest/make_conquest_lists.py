#!/usr/bin/env python3
"""Writes the lists of the Conquest mode (AS64 1.3.0) and their names in nine languages. Standard library only.

    python3 make_conquest_lists.py plan.json "<mod folder>" [--all-years] [--waiting]

plan.json: the formations and attached companies from the real tables (KStN, T/O&E, WE, shtat), with a source for every line. The names are
in conquest_names.py. packs.json beside it has more of them, ready as lists, with their names, and the sections. supply.json beside it has the
trucks and crates with ammunition, by groups of formations; the battalions of the Pacific, which stand in a file by hand, get theirs too. Written, all under
<mod folder>/as64, which AS64 alone reads:
  resource/set/multiplayer/conquest/sections.set        the sections; only an AS64 that has them opens the file
  resource/set/multiplayer/conquest/supply.set          the supply units; only an AS64 with the ammunition pool opens the file
  resource/set/multiplayer/conquest/battalions.set      what stands before the line "; made by" stays: the battalions without an id
  localization/#robz_conquest.lng                       the names in English, and for a language without its own
  localization/as64/#robz_conquest_<language>.lng       the other eight: AS64 looks for as64/<language>/<key> first
The men and prices are the cards'. Then run check_conquest_data.py "<mod folder>"; after a change of a card this program again, or --fix there.

Left out: a formation that waits for a road or a sector of its own (--waiting takes it in), and years that no sector of its roads has
(--all-years takes them in): nobody could choose them.
"""
import argparse
import json
import os
import re
import statistics

import check_conquest_data as cq
import conquest_names as names

COMPANIES = ("first", "second", "third", "support", "armour")
SEAT_YEARS = (42, 43, 44, 445, 45)
AXIS = ("ger", "ger2", "ger_ss", "axis_minor", "jap")
# A card that costs special points in a normal match costs MP in Conquest, this many. From the mod's own values: the kill score in vehicles_x.set
# (for a vehicle it is the MP price), and the member sum of price_model.inc that stands above the card. Only the Typhoon controller is an
# estimate: 4 special points at about 225 MP (BALANCE.md), as many calls (6) as the American radio operators of 550 and 700 MP.
WORTH = {"sturmtiger_hero(ger)": 1500, "goliath_hero(ger)": 100, "strafbataillon_hero(ger2)": 215,
         "universal_carrier_wasp_hero(eng)": 350, "guards_recon_squad_hero(rus_guard)": 71,
         "raf_hawker_typhoon_airstrike_forward_air_controller_hero(eng)": 900}
MADE = "; made by tests/conquest/make_conquest_lists.py from here to the end: change plan.json or conquest_names.py instead"
SECTIONS = """;SDL
; Conquest: the sections, the small third choice beside a formation and an attached company. Only AS64 with sections reads this
; file; the original game never opens it. The format: AS64's MODDING.md, "Conquest".
;   {section "id" "army" "title" {years ...} {sectors ...} {unique} {unit "text"} {table "text"} {units {role "card" units platoon men price} ...}}
; A section has 1 to 6 units of at most 3 cards and costs at most 40 points (100 MP = 1 point). Its losses never come back.
; {unique}: one for a whole side. Several blocks of one id are its lists for different years.
; Made by tests/conquest/make_conquest_lists.py: change packs.json instead.
{conquest
"""
SUPPLY = """;SDL
; Conquest: the supply units of every battalion: trucks, half-tracks and crates with ammunition. Only AS64 with the ammunition pool reads
; this file; the original game never opens it. The format: AS64's MODDING.md, "Conquest".
;   {supply "army" {years ...} {formations "id" ...} {plain} {units {supply "card" units platoon men price} ...}}
; {plain}: the army's battalion without an id. A formation has one list in each of its years; at most 24 names and 8 lines in a list.
; They cost a side no points. Every list has 2 heavy trucks and 3 crates of each kind or more. Above that the numbers follow the real tables, where
; a source has one; teams of bearers on foot are infantry crates. The note behind the years says what the table of a battalion has.
; Made by tests/conquest/make_conquest_lists.py: change supply.json instead.
{conquest
"""
SUPPLY_SECTIONS = """;SDL
; Conquest: the ammunition section of each army, one more choice beside those of sections.set: 2 heavy trucks that cost a side no points, and a
; larger stock of ammunition. Only AS64 with a stock for each kind of round reads this file. It stands apart because an AS64 with sections but
; without supply units would refuse the role supply in sections.set. The format is that of sections.set.
; Made by tests/conquest/make_conquest_lists.py: change supply.json instead.
{conquest
"""
# What every formation has in every year, and the names of one list (ForceBlock::only).
MIN_SUPPLY = {"heavy": 2, "truck": 0, "carrier": 0, "inf": 3, "art": 3, "special": 3}
SUPPLY_VEHICLES = ("heavy", "truck", "carrier")
MAX_SUPPLY_NAMES = 24
AMMO_SECTION = 2    # heavy trucks in the ammunition section, which a player can choose
TYPES = (("volksgrenadier", "infantry"), ("light infantry", "light_infantry"), ("motorised infantry", "motorised"),
         ("(motorised) infantry", "motorised"), ("infantry (motorised)", "motorised"), ("panzer", None), ("motorised, later panzer", "panzer"),
         ("naval", "naval"), ("mechanised", "mechanised"), ("armoured", "armoured"), ("tank", "tank"), ("airborne", "airborne"),
         ("parachute", "parachute"), ("mountain", "mountain"), ("engineer", "engineer"), ("ranger", "special"), ("commando", "special"),
         ("special", "special"), ("cavalry", "cavalry"), ("marine", "marine"), ("rifle", "rifle"), ("infantry", "infantry"))


def kind(one):
    """The heading of the page: one of the words that AS64 has a text for."""
    text = one["type"]
    if text.startswith("panzergrenadier"):
        return "panzergrenadier"
    if "panzer" in text:
        return "panzer"
    for word, found in TYPES:
        if found and word in text:
            return found
    return "infantry"


# --- The table a list rests on ---------------------------------------------------------------------------------------
NUMBERS = (("KStN", re.compile(r"\b\d{3,4}[a-zA-Z]?\b")), ("shtat", re.compile(r"\b\d{2,3}/\d{2,3}\b")),
           ("T/O&E", re.compile(r"\b\d+-\d+T?\b")), ("T/O", re.compile(r"\b\d+-\d+\b")), ("WE", re.compile(r"\b[IVX]+/[\dA-F/]+\b")),
           ("TM-E", re.compile(r"\b30-451\b")))


def table_numbers(table):
    # A number that nobody read stands on no page.
    number = re.sub(r"\([^)]*\)", "", table.get("number") or "").split(";")[0]
    if "not confirmed" in (table.get("number") or "") or re.search("assumed|not found", number):
        return None, []
    number = re.sub(r" (to|with|of) .*", "", number)
    for word, pattern in NUMBERS:
        if re.match(word + r"s?\b", number) or word == "shtat" and "shtat" in number or word == "WE" and "II/" in number:
            return word, pattern.findall(number)
    return None, []


def table_text(tables, wanted, year):
    """('KStN 131c, 151c (1941)', None), or (None, 1942) when no table has a known number."""
    found = []
    for name in wanted:
        word, numbers = table_numbers(tables[name])
        date = re.match(r"\d{4}", str(tables[name].get("date") or ""))
        found += [(word, n, int(date[0]) if date else None) for n in numbers]
    words = [f[0] for f in found]
    if not found:
        return None, {445: 1944}.get(year, 1900 + year)
    word = next(w for w, _ in NUMBERS if w in words)
    own = [f for f in found if f[0] == word]
    shown = list(dict.fromkeys(f[1] for f in own))[:4]
    dates = sorted({f[2] for f in own if f[2] and f[1] in shown})
    when = "" if not dates else " (%d)" % dates[0] if dates[0] == dates[-1] else " (%d-%d)" % (dates[0], dates[-1])
    return "%s %s%s" % (word, ", ".join(shown), when), None


# --- battalions.set --------------------------------------------------------------------------------------------------
class Writer:
    def __init__(self, plan, atlas, all_years, mod):
        self.plan, self.atlas, self.all_years, self.mod = plan, atlas, all_years, mod
        self.full = cq.Atlas(mod.resource)
        self.texts = {lang: {} for lang in names.LANGS}   # {key: text}, "group/name" under mp/conquest/
        self.skipped = []
        self.year_cards = mod.year_cards["names"]     # {year: {card of all years: card of this year}}

    def text(self, key, make):
        for lang in names.LANGS:
            self.texts[lang][key] = make(lang)
        return "mp/conquest/" + key

    def table(self, wanted, year):
        text, unknown = table_text(self.plan["tables"], wanted, year)
        if unknown:
            return self.text("table/none_%d" % unknown, lambda lang: names.no_number(unknown, lang))
        if text.startswith("shtat"):
            return self.text("table/" + re.sub(r"[^0-9]+", "_", text).strip("_"),
                             lambda lang: text.replace("shtat", "Штат") if lang == "russian" else text[:1].upper() + text[1:])
        return text

    def years(self, one, roads):
        """The years of its lists that a sector of its roads has."""
        years = [int(y) for y in one["lists"]]
        years.sort(key=(41, 42, 43, 44, 445, 45).index)
        if self.all_years:
            return years
        there = {sector["year"] for road in self.atlas for sector in road["sectors"] if not roads or road["id"] in roads}
        self.skipped += [(one["id"], y) for y in years if y not in there]
        return [y for y in years if y in there]

    def groups(self, one, roads):
        """Years with the same list, unit and table: one block."""
        found = []
        for year in self.years(one, roads):
            own = one["lists"][str(year)]
            unit = names.real_unit(one["id"], year, "english")
            key = ([(l["company"], l["from"] != "battalion", self.line(one["army"], year, l)) for l in own["lines"]], unit,
                   table_text(self.plan["tables"], own["tables"], year))
            for group in found:
                if group[0] == key:
                    group[1].append(year)
                    break
            else:
                found.append((key, [year]))
        return found

    def places(self, sectors, years, roads):
        """The sectors of these years, and the roads they are on."""
        own = [(road["id"], sector["id"]) for road in self.atlas for sector in road["sectors"]
               if sector["id"] in sectors and sector["year"] in years and (not roads or road["id"] in roads)]
        return [s for _, s in own], list(dict.fromkeys(r for r, _ in own))

    def head(self, one, years, sectors, roads, many):
        first = years[0]
        name = one["id"] + ("_%d" % first if many else "")
        out = ["{years %s}" % " ".join(map(str, years))]
        if roads:
            out.append("{roads %s}" % " ".join('"%s"' % r for r in roads))
        if sectors:
            out.append("{sectors %s}" % " ".join('"%s"' % s for s in sectors))
        out.append('{unit "%s"}' % self.text("unit/" + name, lambda lang: names.real_unit(one["id"], first, lang)))
        out.append('{table "%s"}' % self.table(one["lists"][str(first)]["tables"], first))
        return "\t\t" + " ".join(out[:3]) + "\n\t\t" + " ".join(out[3:]) if len(out) > 3 else "\t\t" + " ".join(out)

    def line(self, army, year, one, attached=False):
        name = self.year_cards.get(str(year), {}).get(one["card"], one["card"])
        card, reason = self.mod.shop(self.full.presets[year], self.full.sides).find(army, name)
        if not card:
            raise SystemExit("%s, %d: %s" % (name, year, reason))
        units, platoon = one["units"], max(1, min(one["platoon"], one["units"], 6))
        return '{%s "%s" %d %d %d %d%s}' % (one["role"], name, units, platoon, max(card.men, 1),
                                              WORTH.get(one["card"], card.price),
                                              " attached" if attached else "")

    def formation(self, one):
        out = []
        groups = self.groups(one, one["roads"])
        title = self.text("formation/" + one["id"], lambda lang: names.formation(one["id"], lang)) if groups else ""
        units = {names.real_unit(one["id"], years[0], "english") for _, years in groups}
        for _, years in groups:
            lines = one["lists"][str(years[0])]["lines"]
            sectors, _ = self.places(one["sectors"], years, one["roads"])
            out.append('\t{battalion "%s" "%s"' % (one["army"], title))
            out.append('\t\t{id "%s"} {type "%s"}' % (one["id"], kind(one)))
            out.append(self.head(one, years, sectors, one["roads"], len(units) > 1))
            for company in COMPANIES:
                own = [l for l in lines if l["company"] == company]
                if own:
                    out.append("\t\t{%s" % company)
                    out += ["\t\t\t" + self.line(one["army"], years[0], l, l["from"] != "battalion") for l in own]
                    out.append("\t\t}")
            out.append("\t}")
        return out

    def company(self, one):
        out = []
        army = [road["id"] for road in self.atlas if one["army"] in road["armies"]]
        groups = self.groups(one, army)
        title = self.text("company/" + one["id"], lambda lang: names.company(one["id"], lang)) if groups else ""
        units = {names.real_unit(one["id"], years[0], "english") for _, years in groups}
        for _, years in groups:
            # Its corps or army fought on certain roads only.
            sectors, roads = self.places(one["sectors"], years, army)
            roads = roads or self.places(one["sectors"], (42, 43, 44, 445, 45), army)[1]
            out.append('\t{attached "%s" "%s" "%s"' % (one["id"], one["army"], title))
            out.append(self.head(one, years, sectors, roads, len(units) > 1))
            out.append("\t\t{units")
            out += ["\t\t\t" + self.line(one["army"], years[0], l) for l in one["lists"][str(years[0])]["lines"]]
            out += ["\t\t}", "\t}"]
        return out


def pack_blocks(writer, packs):
    """The lists of packs.json: the formations' lines, the companies' and the sections'."""
    def text(key):
        return writer.text(key, lambda lang: packs["texts"][key].get(lang) or packs["texts"][key]["english"])

    def line(one, item, year=None):
        return "\t\t\t" + writer.line(one["army"], year or one["years"][0], {"role": item[0], "card": item[1], "units": item[2], "platoon": item[3]},
                                      item[4:] == ["attached"])

    def head(one):
        parts = ["{years %s}" % " ".join(map(str, one["years"]))]
        parts += ["{%s %s}" % (name, " ".join('"%s"' % v for v in one[name])) for name in ("roads", "sectors") if one.get(name)]
        parts += ["{unique}"] if one.get("unique") else []
        return ["\t\t" + " ".join(parts), '\t\t{unit "%s"} {table "%s"}' % (text(one["unit"]), text(one["table"]))]

    def by_year(one, items):
        """One block for the years with the same cards: a year can have a version of its own."""
        found = {}
        for year in one["years"]:
            found.setdefault(tuple(line(one, item, year) for item in items), []).append(year)
        blocks = []
        for years in found.values():
            own = [s["id"] for road in writer.atlas for s in road["sectors"] if s["year"] in years]
            sectors = [s for s in one.get("sectors") or [] if s in own] if len(found) > 1 else one.get("sectors")
            blocks.append(dict(one, years=years, sectors=sectors or one.get("sectors")))
        return blocks

    formations, companies, sections = [], [], []
    packs = dict(packs, formations=[b for one in packs["formations"] for b in by_year(one, [i for c in COMPANIES for i in one["companies"].get(c, [])])],
                 companies=[b for one in packs["companies"] for b in by_year(one, one["lines"])],
                 sections=[b for one in packs["sections"] for b in by_year(one, one["lines"])])
    for one in packs["formations"]:
        formations += ['\t{battalion "%s" "%s"' % (one["army"], text("formation/" + one["id"])),
                       '\t\t{id "%s"} {type "%s"}' % (one["id"], one["type"])] + head(one)
        for company in COMPANIES:
            if one["companies"].get(company):
                formations += ["\t\t{%s" % company] + [line(one, item) for item in one["companies"][company]] + ["\t\t}"]
        formations.append("\t}")
    for kind, word, group, out in (("companies", "attached", "company", companies), ("sections", "section", "section", sections)):
        for one in packs[kind]:
            out += ['\t{%s "%s" "%s" "%s"' % (word, one["id"], one["army"], text(one.get("title", group + "/" + one["id"])))] + head(one)
            out += ["\t\t{units"] + [line(one, item) for item in one["lines"]] + ["\t\t}", "\t}"]
    return formations, companies, sections


def supply_blocks(writer, supply, battalions):
    """The lists of supply.json for the battalions that the lists have: one for each group, army and year; years with the same list share it."""
    groups, rows = {}, {}
    for group in supply["groups"]:
        for name in [("", army, year) for army, years in group.get("plain", {}).items() for year in years] + group["formations"]:
            if name in groups:
                raise SystemExit("supply.json: %s stands in two groups" % str(name))
            groups[name] = group
        for row in group["rows"]:
            rows.update(((group["id"], year), row) for year in row["years"])
    lists = {}      # {(group, army, year): the ids}
    for one in battalions:
        for year in one["years"]:
            group = groups.get(one["id"] or ("", one["army"], year))
            if not group or (group["id"], year) not in rows:
                raise SystemExit("supply.json: no supply units for %s in %d" % (one["id"] or "the plain battalion of " + one["army"], year))
            lists.setdefault((group["id"], one["army"], year), []).append(one["id"])

    def line(army, year, kind, units):
        card = supply["cards"][army].get(kind)
        card = card[str(year)] if isinstance(card, dict) else card
        platoon = min(units, 2) if kind in SUPPLY_VEHICLES else 1
        return writer.line(army, year, {"role": "supply", "card": card, "units": units, "platoon": platoon})

    def lines(army, year, row):
        out = []
        for kind, least in MIN_SUPPLY.items():
            units = max(least, row.get(kind, 0)) + (row.get("bearers", 0) if kind == "inf" else 0)
            if units:
                out.append(line(army, year, kind, units))
        return out

    out = []
    for group in supply["groups"]:
        out += ["", "\t; " + group["title"]]
        found = {}  # {(army, ids, lines, row): years}
        for army in supply["cards"]:
            for year in (41,) + SEAT_YEARS:
                if ids := lists.get((group["id"], army, year)):
                    row = rows[group["id"], year]
                    key = (army, tuple(sorted(ids, key=lambda i: (not i, (group["formations"] + [""]).index(i)))),
                           tuple(lines(army, year, row)), row.get("table") or "no number found: the least that every battalion has")
                    found.setdefault(key, []).append(year)
        for (army, ids, own, table), years in found.items():
            for first in range(0, len(ids), MAX_SUPPLY_NAMES):
                part = ids[first:first + MAX_SUPPLY_NAMES]
                named = [i for i in part if i]
                out.append('\t{supply "%s" {years %s}\t; %s' % (army, " ".join(map(str, years)), table))
                for i in range(0, len(named), 6):
                    out.append("\t\t%s%s%s" % ("{formations " if not i else "\t", " ".join('"%s"' % n for n in named[i:i + 6]),
                                               "}" if i + 6 >= len(named) else ""))
                out += ["\t\t{plain}"] * ("" in part)
                out += ["\t\t{units"] + ["\t\t\t" + text for text in own] + ["\t\t}", "\t}"]

    # The ammunition sections: for each army one, in all years in which it has a battalion.
    one, sections = supply["section"], []
    names = {key: writer.text(key + "/" + one["text"], lambda lang, key=key: one[key].get(lang) or one[key]["english"]) for key in ("section", "unit", "table")}
    for army in supply["cards"]:
        found = {}
        for year in (41,) + SEAT_YEARS:
            if any(b["army"] == army and year in b["years"] for b in battalions):
                found.setdefault(line(army, year, "heavy", AMMO_SECTION), []).append(year)
        for text, years in found.items():
            sections += ['\t{section "sec_%s_ammo" "%s" "%s"' % (army, army, names["section"]), "\t\t{years %s}" % " ".join(map(str, years)),
                         '\t\t{unit "%s"} {table "%s"}' % (names["unit"], names["table"]), "\t\t{units", "\t\t\t" + text, "\t\t}", "\t}"]
    return out[1:], sections


# --- The files -------------------------------------------------------------------------------------------------------
def read_atlas(path):
    roads = []
    for line in open(path, encoding="utf-8"):
        line = line.split(";")[0]
        if road := re.search(r'\{road "([^"]+)"', line):
            roads.append({"id": road[1], "sectors": [], "armies": []})
        elif armies := re.search(r"\{armies (.*?)\}", line):
            roads[-1]["armies"] = re.findall(r'"([^"]+)"', armies[1])
        elif sector := re.search(r'\{sector "([^"]+)" "[^"]+" (\d+)', line):
            roads[-1]["sectors"].append({"id": sector[1], "year": int(sector[2])})
    return roads


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("%s: %d lines" % (path, text.count("\n")))


def seat_points(writer, formations, companies):
    """[(year, points)]. 100 MP are one point. A seat has the median formation and the median attached company of the year, rounded to 10; and at
    least so much that the dearest formation fits in a team of three with the two cheapest of its side, on one road. Only what a sector has."""
    armies = {road["id"]: road["armies"] for road in writer.atlas}

    def roads(one, year):
        own = one.get("roads") or [road["id"] for road in writer.atlas for s in road["sectors"] if s["id"] in one["sectors"]] or armies
        there = [road["id"] for road in writer.atlas if any(s["year"] == year for s in road["sectors"])]
        return [r for r in there if r in own and one["army"] in armies[r]] if str(year) in one["lists"] else []

    def cost(one, year):
        lines = [writer.line(one["army"], year, l).split() for l in one["lists"][str(year)]["lines"]]
        return round(sum(int(l[2]) * int(l[5].rstrip("}")) for l in lines) / 100)

    found = []
    print("Points of a seat\n%-6s %9s %8s %7s %6s  the dearest with the two cheapest of its side" % ("year", "formation", "company", "median", "seat"))
    for year in SEAT_YEARS:
        own = {one["id"]: cost(one, year) for one in formations if roads(one, year)}
        middle = statistics.median(own.values())
        usual = statistics.median(cost(one, year) for one in companies if roads(one, year))
        points = int((middle + usual + 5) // 10) * 10
        teams = [(0,)]
        for road in armies:
            for axis in (True, False):
                side = sorted((own[one["id"]], one["id"]) for one in formations
                              if road in roads(one, year) and (one["army"] in AXIS) == axis)
                if len(side) > 2:
                    teams.append((side[0][0] + side[1][0] + side[-1][0], side[-1], side[0], side[1]))
        team = max(teams)
        found.append((year, max(points, -(-team[0] // 30) * 10)))
        print("%-6d %9g %8g %7d %6d  %s: %d / 3" % (year, middle, usual, points, found[-1][1],
                                                    " + ".join("%s %d" % (name, n) for n, name in team[1:]), team[0]))
    return found


def language_file(texts, lang, others):
    """The keys that differ from English, or all of them in the English file; `others` are groups that stay as they are."""
    english = lang == "english"
    out = ["; the names of the Conquest mode of AS64; made by tests/conquest/make_conquest_lists.py from conquest_names.py", "{tags"]
    indent = "\t"
    if not english:
        out.append('\t{"%s"' % lang)
        indent = "\t\t"
    out += [indent + '{"mp"', indent + '\t{"conquest"']
    out += [indent + "\t\t" + line for line in others]
    keys = [k for k in texts[lang] if english or texts[lang][k] != texts["english"][k]]
    for group in dict.fromkeys(k.split("/")[0] for k in keys):
        out.append(indent + '\t\t{"%s"' % group)
        for key in keys:
            if key.startswith(group + "/"):
                assert '"' not in texts[lang][key] and "\\" not in texts[lang][key], key
                out.append(indent + '\t\t\t{"%s" "%s"}' % (key.split("/", 1)[1], texts[lang][key]))
        out.append(indent + "\t\t}")
    out += [indent + "\t}", indent + "}"] + ([] if english else ["\t}"]) + ["}"]
    return "\n".join(out) + "\n"


def other_groups(path):
    """The roads, sectors, places, flags and plain battalions of the English file: written by hand."""
    keep, out, group = ("battalion", "road", "sector", "place", "flag"), [], None
    for line in open(path, encoding="utf-8"):
        text = line.strip()
        if opened := re.fullmatch(r'\{"(\w+)"', text):
            group = opened[1] if opened[1] in keep else None
            if group:
                out.append(text)
        elif group and text == "}":
            out.append(text)
            group = None
        elif group:
            out.append("\t" + text)
    return out


def flag_group(lang):
    """The group of the flags for the file of one language."""
    texts = {flag: each[names.LANGS.index(lang) - 1] for flag, each in names.FLAG_NAMES.items()}
    return ['{"flag"'] + ['\t{"%s" "%s"}' % one for one in texts.items()] + ["}"]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("plan")
    parser.add_argument("mod")
    parser.add_argument("--all-years", action="store_true")
    parser.add_argument("--waiting", action="store_true")
    args = parser.parse_args()
    plan = json.load(open(args.plan, encoding="utf-8"))
    as64 = os.path.join(args.mod, "as64")
    lists = os.path.join(as64, "resource", "set", "multiplayer", "conquest")
    atlas = read_atlas(os.path.join(lists, "atlas.set"))
    writer = Writer(plan, atlas, args.all_years, cq.Mod(args.mod, None))

    path = os.path.join(lists, "battalions.set")
    old = open(path, encoding="utf-8").read()
    own = old.split("\n\t" + MADE)[0] if MADE in old else old[:old.rindex("}")].rstrip("\n") + "\n"
    waiting = [f for f in plan["formations"] if f.get("waits") and not args.waiting]
    taken = [f for f in plan["formations"] if f not in waiting]
    armies = {army for road in atlas for army in road["armies"]}
    points = seat_points(writer, taken, [one for one in plan["companies"] if one["army"] in armies])
    out = ["\t" + MADE, "\t{points %s}" % " ".join("{%d %d}" % p for p in points), ""]
    for one in taken:
        out += writer.formation(one)
    # In the points of a seat they do not count: those are the plan's.
    packs = json.load(open(os.path.join(os.path.dirname(os.path.abspath(args.plan)), "packs.json"), encoding="utf-8"))
    formations, companies, sections = pack_blocks(writer, packs)
    out += formations
    out.append("")
    for one in plan["companies"]:
        if one["army"] in armies:
            out += writer.company(one)
    out += companies
    write(os.path.join(lists, "sections.set"), SECTIONS + "\n".join(sections) + "\n}\n")
    write(path, cq.both_tunnels(own.rstrip("\n") + "\n\n" + "\n".join(out) + "\n}\n"))
    supply = json.load(open(os.path.join(os.path.dirname(os.path.abspath(args.plan)), "supply.json"), encoding="utf-8"))
    battalions, _ = cq.read_battalions(writer.mod.resource, writer.full.extra)
    supplies, sections = supply_blocks(writer, supply, battalions)
    write(os.path.join(lists, "supply.set"), SUPPLY + "\n".join(supplies) + "\n}\n")
    write(os.path.join(lists, "sections_supply.set"), SUPPLY_SECTIONS + "\n".join(sections) + "\n}\n")

    english = os.path.join(as64, "localization", "#robz_conquest.lng")
    others = other_groups(english)
    write(english, language_file(writer.texts, "english", others))
    for lang in names.LANGS[1:]:
        write(os.path.join(as64, "localization", "as64", "#robz_conquest_%s.lng" % lang), language_file(writer.texts, lang, flag_group(lang)))
    print("left out, no sector has the year:", " ".join("%s:%d" % s for s in writer.skipped) or "-")
    print("waiting:", " ".join("%s (%s)" % (f["id"], f["waits"]) for f in waiting) or "-")


if __name__ == "__main__":
    main()
