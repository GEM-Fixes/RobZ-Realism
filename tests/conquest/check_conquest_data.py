#!/usr/bin/env python3
"""Checks a mod's lists for the conquest mode (set/multiplayer/conquest/atlas.set, battalions.set and, where the mod has
them, atlas_pacific.set, battalions_pacific.set, sections.set, sections_supply.set, supply.set and the cards that only this mode sells, units_<list>.set
and units_<list>_pacific.set; the format: public/MODDING.md "Conquest")
against the mod's own cards, presets, maps and texts. Standard library only.

    python check_conquest_data.py "<mod folder>"                        the tables; exits 1 when something is wrong
    python check_conquest_data.py "<mod folder>" --maps "<mod folder>"  the maps are in another copy of the mod
    python check_conquest_data.py "<mod folder>" --lists "<folder>"     the lists and their texts are in a mod of their
                                                                        own
    python check_conquest_data.py "<mod folder>" --fix                  writes the men and prices of the cards into
                                                                        the lists of battalions, sections and supply
                                                                        units, then checks
    python check_conquest_data.py "<mod folder>" --cards ger 43         the cards an army can buy in a year
    python check_conquest_data.py "<mod folder>" --server-atlas FILE    writes the atlas for tools/warserver
    python check_conquest_data.py "<mod folder>" --designer             the custom units alone (designer.set): the file, and a
                                                                        search for designs that are too good. One minute
    python check_conquest_data.py "<mod folder>" --offer FORMATION 43   who is on offer for each squad of a formation, who is
                                                                        not, and why

The mod folder is the one with mod.info and resource/; its as64/ folder is read over it, as AS64 does. The same file is in the RobZ repository (tests/conquest/) and in
AS64's (tests/conquest/): change both.

What it reads as the engine does (file: what):
  src/gem/io/eSDLParser.cpp, eSDLReader.cpp   tokens, comments, (include), (define), macros, (+ 1 2), (mod "x" ...)
  src/dda_service.cpp                         a card that comes again is the same card: later fields replace
  src/gem/core/eTags.cpp                      ... but its tags add up
  src/game/multiplayer/mp_gamemisc.cpp        a card is for sale when the preset's unit set has one of its tags
  src/game/multiplayer/mp_gameunitmanager.cpp cards of one group and icon take turns on one button
"""
import argparse
import collections
import itertools
import json
import os
import re
import statistics
import sys

COMPANIES = ("first", "second", "third", "support", "armour")
ROLES = ("rifle", "assault", "officer", "engineer", "sniper", "machine_gun", "at_infantry", "mortar", "at_gun",
         "infantry_gun", "aa_gun", "artillery", "light_vehicle", "transport", "light_tank", "medium_tank",
         "heavy_tank", "tank_destroyer", "assault_gun")
HEAVY = ROLES[ROLES.index("at_gun"):]
TANKS = ROLES[ROLES.index("light_tank"):]
YEARS = (41, 42, 43, 44, 445, 45)
MAX_SECTION_POINTS = 40  # Battalion.h; no list has a limit of lines since 2026-12-31
# What an AS64 without "as64_long_lists" accepts. The lines above these numbers stand in (mod "as64_long_lists" ...), which it passes over;
# one line too many outside such a part, and it refuses the lists of the whole mod. old_limits() checks it.
OLD_LINES = 36
OLD_ATTACHED_LINES = 6
OLD_SECTION_LINES = 3
OLD_SECTION_UNITS = 6
OLD_SUPPLY_LINES = 8
MAX_SUPPLY_NAMES = 24   # ForceBook.h, ForceBlock::only; {plain} counts as one
MAX_LINE_UNITS = 99     # ConquestData.cpp, MAX_DATA_UNITS
# What every battalion has at least, by what a card supplies: small arms ammunition and shells from a truck, and the crates.
MIN_SUPPLY = {"heavy truck": 2, "infantry crate": 3, "artillery crate": 3, "special crate": 3}
SUPPLY_MACROS = ((r"truck_ammo_\w+_art", "heavy truck"), (r"truck_ammo_\w+_inf", "truck"), (r"halftrack_ammo_\w+|kangaroo_\w+", "carrier"),
                 (r"box_ammo_[^_]+_inf", "infantry crate"), (r"box_ammo_[^_]+_art", "artillery crate"),
                 (r"box_ammo_[^_]+_special", "special crate"))
MAX_OFFERS = 64         # ForceBook.h: of one army in one year
MAX_NAMES = {"roads": 8, "sectors": 8, "without": 24, "only": 24}   # ForceBook.h
IDENT = re.compile(r"[A-Za-z0-9_-]{1,32}")
SECTORS = 5             # War.h
MAX_SEATS = 8           # War.h: of one side
MAX_ROADS = 8           # War.h
MAX_PLACE_SETS = 16     # Operation.h
SPARE_SEATS = 3         # Operation.h
FRONT_SEATS = 4         # tools/warserver/rules.py, MAX_SEATS
# Real formations are not equal, and their prices are only reported. These limits find slips, no more.
MEN = (100, 1450)       # of a battalion; the teams of the Type 89 discharger and the sections have their ammunition bearers since 2026-12-26
TANK_COUNT = (0, 60)
ATTACHED_MEN = (2, 310)  # eng_arnhem_bridge: 306 with the crews of its ammunition crates since 2026-12-31
MAX_PLATOON = 6
LISTS = "/set/multiplayer/conquest/"
SUPPLY_SECTIONS = "sections_supply.set"  # the sections of supply units, apart from the others
EXTRA = ("atlas_pacific.set", "battalions_pacific.set")     # both or none

problems = []
notes = []


def problem(text):
    problems.append(text)


def note(text):
    """What may be meant so; it does not fail the check."""
    notes.append(text)


# --- The SDL reader --------------------------------------------------------------------------------------------------

LETTER = "a-zA-Z_\xc0-\xff"
TOKEN = re.compile(
    r"(?P<skip>[ \t\r\n=]+|;[^\r\n]*)"
    r'|"(?P<str>(?:\\[^\0]|[^"\\\r\n])*)"'
    r"|(?P<num>[-+]?0x[0-9a-fA-F]+|[-+]?\d+(?:\.\d*)?(?:[eE][-+\d]*)?)"
    rf"|(?P<id>[{LETTER}%][{LETTER}0-9]*)"
    rf"|(?P<block>\{{(?:#[#\-+{LETTER}0-9]*)?)"
    r"|(?P<end>\})|(?P<open>\()|(?P<close>\))|(?P<op>[-+*/])")


class Source:
    """One text on the reader's stack: a file, or a macro's body with its parameters filled in."""

    def __init__(self, text, name, params=None, macro=False):
        for key in sorted(params or {}, reverse=True):
            text = text.replace("%" + key, params[key])
        self.text, self.name, self.macro, self.pos = text, name, macro, 0
        self.lines, self.counted = 1, 0

    def line(self):
        self.lines += self.text.count("\n", self.counted, self.pos)
        self.counted = self.pos
        return self.lines

    def next(self):
        while self.pos < len(self.text):
            m = TOKEN.match(self.text, self.pos)
            if not m:
                raise ValueError("%s:%d: bad character" % (self.name, self.line()))
            self.pos = m.end()
            if m.lastgroup != "skip":
                return m.lastgroup, m.group(m.lastgroup)
        return "eof", ""


class Block:
    def __init__(self, where, items):
        self.where = where
        first = items[0] if items and not isinstance(items[0], Block) else ("", "")
        self.name = first[1]
        self.tokens = [i for i in items[1:] if not isinstance(i, Block)]
        self.values = [t[1] for t in self.tokens]
        self.blocks = [i for i in items if isinstance(i, Block)]

    def get(self, name):
        return next((b for b in self.blocks if b.name.lower() == name), None)

    def value(self, name, default=None):
        block = self.get(name)
        return block.values[0] if block and block.values else default


def overlaid(path):
    """AS64 mounts a mod's as64/ folder over the mod: a file there takes the place of the same file of the mod."""
    for part in ("resource", "localization"):
        head, found, tail = os.path.normpath(path).replace("\\", "/").rpartition("/%s/" % part)
        if found and not head.endswith("/as64"):
            over = "%s/as64/%s/%s" % (head, part, tail)
            return over if os.path.isfile(over) else path
    return path


# The names of (mod "..." ...) that are set. "as64_tunnels" follows a switch and older versions do not have it: without_tunnels reads the lists without it.
ACTIVE_MODS = {"as64_trenches", "as64_long_lists", "as64_tunnels", "as64_close_combat"}


def split_list(rows, section):
    """The rows of a {units} block, '{role "card" units platoon men price}', as lines of the file: what is above the old limits stands
    in a (mod "as64_long_lists" ...) at the end."""
    old, more, units = [], [], 0
    for row in rows:
        units += int(re.match(r'\{\w+ "[^"]+" (\d+)', row)[1])
        fits = len(old) < OLD_SECTION_LINES and units <= OLD_SECTION_UNITS if section else len(old) < OLD_ATTACHED_LINES
        (old if fits and not more else more).append("\t\t\t" + row)
    return old + (['\t\t\t(mod "as64_long_lists"'] + more + ["\t\t\t)"] if more else [])


TUNNEL_ROW = r'(\t\t\t\{\w+ "tunnel_digger\w*\(jap\)" \d+ \d+ )\d+ \d+((?: attached)?\})'
TUNNEL_ROWS = re.compile(r'(?m)^(?:\t\t\t\(mod not "as64_tunnels"\n[^\n]*\n\t\t\t\)\n\t\t\t\(mod "as64_tunnels"\n%s\n\t\t\t\)|%s)$' % (TUNNEL_ROW, TUNNEL_ROW))


def both_tunnels(text):
    """The lists with each line of a Tunnel Digger card written twice: two men for 120 MP in AS64 with its own tunnels, one for 150 without.
    A program that writes lines puts its text through this; lines that stand there twice already stay as they are."""
    def twice(m):
        begin, end = (m[1], m[2]) if m[1] else (m[3], m[4])
        return ('\t\t\t(mod not "as64_tunnels"\n%s1 150%s\n\t\t\t)\n\t\t\t(mod "as64_tunnels"\n%s2 120%s\n\t\t\t)' % (begin, end, begin, end))
    return TUNNEL_ROWS.sub(twice, text)


class Reader:
    def __init__(self, root, includes=True):
        self.root, self.includes, self.stack, self.defines = root, includes, [], {}
        self.is_in_mod = False

    def open(self, name):
        name = name.replace("\\", "/")
        base = next((s.name for s in reversed(self.stack) if not s.macro), self.root + "/x")
        path = overlaid(self.root + name if name.startswith("/") else os.path.join(os.path.dirname(base), name))
        if not os.path.isfile(path):
            raise ValueError("%s: %s is missing" % (self.where(), name))
        with open(path, "rb") as f:
            data = f.read()
        self.stack.append(Source(data[3 if data[:3] == b"\xef\xbb\xbf" else 0:].decode("latin-1"), path))

    def where(self):
        for source in reversed(self.stack):
            if not source.macro:
                return "%s:%d" % (os.path.basename(source.name), source.line())
        return "?"

    def parameters(self, source):
        params, token = {}, source.next()
        if token == ("id", "args"):
            token = source.next()
            while token[0] not in ("close", "eof"):
                params[str(len(params))] = '"%s"' % token[1] if token[0] == "str" else token[1]
                token = source.next()
        while token[0] == "id":
            end = source.text.index(")", source.pos)
            params[token[1]] = source.text[source.pos + 1:end]
            source.pos = end + 1
            token = source.next()
        return params

    def body(self, source):
        depth, begin = 0, source.pos
        while True:
            end, token = source.pos, source.next()
            if token[0] == "eof" or (token[0] == "close" and depth == 0):
                return source.text[begin:end]
            depth += {"open": 1, "close": -1}.get(token[0], 0)

    def next(self):
        while self.stack:
            source = self.stack[-1]
            token = source.next()
            if token[0] == "eof":
                self.stack.pop()
            elif token[0] == "close":
                self.is_in_mod = False      # the end of an active (mod ...)
                continue
            elif token[0] != "open":
                return token
            else:
                head = source.next()
                if head[0] == "str":
                    params = self.parameters(source)
                    if head[1] not in self.defines:
                        raise ValueError("%s: no macro %s" % (self.where(), head[1]))
                    self.stack.append(Source(self.defines[head[1]], head[1], params, True))
                elif head[0] == "op":
                    value = float(source.next()[1])
                    token = source.next()
                    while token[0] != "close":
                        b = float(token[1])
                        value = {"+": value + b, "-": value - b, "*": value * b, "/": value / b if b else 0}[head[1]]
                        token = source.next()
                    return "num", repr(value)
                elif head[1].lower() == "include":
                    name = source.next()[1]
                    self.parameters(source)
                    if self.includes:
                        self.open(name)
                elif head[1].lower() == "define":
                    name = source.next()[1]
                    self.defines[name] = self.body(source)
                elif head[1].lower() == "mod":
                    if self.is_in_mod:
                        raise ValueError("%s: a (mod ...) in a (mod ...): the game refuses the file" % self.where())
                    token = source.next()
                    active = token[0] != "id"       # "not" stands before the name
                    name = token[1] if active else source.next()[1]
                    # No other mod is active. 2026-12-31: but "as64_long_lists" is, the lines above the old limits (owner: "Allow
                    # unlimited lines per company, section, battalion"). 2026-12-30: and "as64_trenches" is. The mode exists only in AS64, whose own trenches
                    # bring the cards of fw3_diggers.inc (eSDLReader.cpp, directive "mod"), and the sections "Trench Diggers" sell
                    # them. Owner: "add sections that every army in every operation for 'Trench Diggers'".
                    if active != (name.lower() in ACTIVE_MODS):
                        self.body(source)
                    else:
                        self.is_in_mod = True
                else:
                    raise ValueError("%s: unknown control block %s" % (self.where(), head[1]))
        return "eof", ""

    def tree(self):
        items = []
        while True:
            token = self.next()
            if token[0] in ("end", "eof"):
                return items
            if token[0] == "block":
                where = self.where()
                block = Block(where, self.tree())
                if "#" not in token[1]:
                    items.append(block)
            else:
                items.append(token)


def read(root, name, includes=True):
    reader = Reader(root, includes)
    reader.open(name)
    return [b for b in reader.tree() if isinstance(b, Block)]


# --- The mod's cards and presets -------------------------------------------------------------------------------------

class Card:
    def __init__(self, name):
        self.name, self.tags, self.fields = name, [], {}
        self.place = 1      # in its button's queue
        self.is_conquest = False    # of units_<list>.set: no other mode sells it

    def number(self, name, default=0.0):
        try:
            return float(self.fields.get(name, default))
        except ValueError:
            return default

    @property
    def price(self):
        return int(self.number("cost", 1))

    @property
    def content(self):
        return self.fields.get("content") or self.name

    @property
    def men(self):
        men = 0
        for part in re.split(r"[\s()]+", self.content):
            name, _, count = part.partition(":")
            if name.lower().startswith("mp/"):
                men += int(count or 1)
        return men

    def is_special(self):
        """The mod sells it for special points (the budget of the button `hero`)."""
        return self.fields.get("button") == "hero"

    def is_airdrop(self):
        return "airborne_spawner" in self.content.lower()


class Shop:
    """What a preset sells: the cards by name, and its unit limits."""

    def __init__(self, resource, preset, armies, left_out=()):
        self.left_out = left_out    # cards that the menus of the year no longer sell and the formations keep
        common = preset.get("common")
        self.limits = [(tag, int(float(count))) for tag, _, count in
                       (p.partition("=") for p in common.value("unitlimits", "").split(";")) if count]
        allowed, _, refused = common.get("unitset").value("value", "").partition("&")[0].partition("^")
        self.allowed = [t for t in allowed.lower().split("|") if t]
        self.refused = [t for t in refused.lower().split("|") if t]
        self.cards = {}
        units = preset.get("apply").values[-1]
        blocks = [(block, False) for block in read(resource, "/set/multiplayer/units/%s.set" % units)[0].blocks]
        for own in (LISTS + units + ".set", LISTS + units + "_pacific.set"):
            if os.path.isfile(overlaid(resource + own)):
                # mp_unit.cpp, loadConquestUnits: it only adds.
                usual = {block.name.lower() for block, _ in blocks}
                for block in read(resource, own)[0].blocks:
                    if block.name.lower() in usual:
                        problem("%s: %s is in the year's list already" % (block.where, block.name))
                    else:
                        blocks.append((block, True))
        for block, is_conquest in blocks:
            # 2026-12-30: with AS64's trenches active this file also changes four older cards (Royal Engineers, Guards' Sapper Squad):
            # some of their men get the breed fw3_<breed>, the same man with a shovel that digs. They keep their first content here:
            # the skill copies of Conquest (balance.source) find the card they come from by its men.
            if "fw3_diggers.inc" in block.where and block.name.lower() in self.cards:
                continue
            card = self.cards.setdefault(block.name.lower(), Card(block.name.lower()))
            card.is_conquest = is_conquest
            for field in block.blocks:
                name = field.name.lower()
                if name == "tags":
                    for tag in " ".join(field.values).lower().split():
                        if tag.startswith("-"):
                            card.tags = [t for t in card.tags if t != tag[1:]]
                        elif tag not in card.tags:
                            card.tags.append(tag)
                else:
                    card.fields[name] = field.values[0] if field.values else "1"
        queues = collections.Counter()
        for card in self.cards.values():
            if not card.fields.get("button") or not self.sells(card):
                continue
            icon = card.number("icon")
            for army in armies:
                if icon and army in card.tags:
                    queues[(army, card.fields.get("group"), icon)] += 1
                    card.place = max(card.place, queues[(army, card.fields.get("group"), icon)])

    def sells(self, card):
        tags = card.tags + [card.name]
        return any(t in tags for t in self.allowed) and not any(t in tags for t in self.refused)

    def find(self, army, name):
        """The card an army can buy, or None with the reason."""
        card = self.cards.get(name)
        if not card or not card.fields.get("button"):
            return None, "the year's list has no such card"
        if army not in card.tags:
            return None, "not a card of this army"
        if not self.sells(card) and not self.is_other_year(army, card):
            return None, "not for sale in this year"
        return card, None

    def is_other_year(self, army, card):
        """In the year's list, but sold in other years only: a paper of Conquest brings it (Match::brings). Three kinds are
        wanted: a card of 1944 in 1945, one of the minor Axis of 1944 and 1945 in 1942 and 1943, and those of cards_by_year.json, left_out."""
        if self.sells(card):
            return False
        return card.name in self.left_out or "45" in self.allowed and "44" in card.tags or (
            army == "axis_minor" and ("42" in self.allowed or "43" in self.allowed) and
            ("44" in card.tags or "45" in card.tags))

    def limit(self, card):
        return next((count for tag, count in self.limits if tag.lower() in card.tags), None)


class Mod:
    def __init__(self, folder, maps):
        self.resource = os.path.join(folder, "resource")
        self.maps = os.path.join(maps or folder, "resource", "map", "multi")
        self.folder = folder
        self.presets = {}
        for block in read(self.resource, "/set/multiplayer/games/battle_zones.set")[0].blocks:
            if block.name == "presets":
                for preset in block.blocks:
                    self.presets[preset.name] = preset
        self.shops = {}
        self.entities = None      # {name: file} of the vehicles, guns and crates
        with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "cards_by_year.json"), encoding="utf-8") as f:
            self.year_cards = json.load(f)
        self.special_prices = {}  # what the lists ask for a card that the mod sells for special points

    def shop(self, name, armies):
        if name not in self.shops:
            year = re.search(r"_(\d\d)$", name)
            self.shops[name] = Shop(self.resource, self.presets[name], armies, self.year_cards["left_out"].get(year and year[1], ()))
        return self.shops[name]

    def supply_kind(self, card):
        """What a card supplies: a kind of SUPPLY_MACROS by the macro in its entity's file or in one beside it, "" when it supplies
        nothing, None when this copy of the mod does not have the entity."""
        if self.entities is None:
            self.entities = {}
            # The as64 folder last: its files take the place of the mod's.
            for root in (self.resource, os.path.join(self.folder, "as64", "resource")):
                for path, _, files in os.walk(os.path.join(root, "entity", "-vehicle")):
                    self.entities.update((file[:-4].lower(), os.path.join(path, file)) for file in files if file.lower().endswith(".def"))
        name = re.split(r"[\s()]+", card.content.strip())[0]
        path = self.entities.get((card.name if name == "*" else name).lower())
        if not path:
            return None
        found, waiting = set(), [path]
        while waiting:
            path = waiting.pop()
            if path in found or not os.path.isfile(path):
                continue
            found.add(path)
            text = re.sub(r";[^\r\n]*", "", open(path, encoding="latin-1").read())
            for macro in re.findall(r'\(\s*"([^"]+)"', text):
                for pattern, kind in SUPPLY_MACROS:
                    if re.fullmatch(pattern, macro):
                        return kind
            waiting += [os.path.join(os.path.dirname(path), name) for name in re.findall(r'\(\s*include\s+"([^"/]+)"', text)]
        return ""


# --- The two lists ---------------------------------------------------------------------------------------------------

def typed(block, kinds):
    """The block's values when they have these kinds ("str", "num"), else None and a problem."""
    if tuple(t[0] for t in block.tokens) != tuple(kinds):
        problem("%s: {%s} needs %s" % (block.where, block.name, " ".join(kinds) or "no value"))
        return None
    return block.values


def names(block):
    return typed(block, ["str"] * len(block.tokens)) or []


class Atlas:
    def __init__(self, resource):
        self.sides, self.presets, self.roads, self.maps = {}, {}, [], {}
        self.read_file(resource, "atlas.set")
        self.main_roads = self.roads[:]     # the war server's
        there = [os.path.isfile(overlaid(resource + LISTS + name)) for name in EXTRA]
        self.extra = all(there)
        if any(there) and not self.extra:
            problem("%s is there without %s" % (EXTRA if there[0] else EXTRA[::-1]))
        if self.extra:
            self.read_file(resource, EXTRA[0], True)

    def read_file(self, resource, name, extra=False):
        root = read(resource, LISTS + name)
        if len(root) != 1 or root[0].name != "conquest":
            problem("%s is not one block 'conquest'" % name)
        for block in root[0].blocks:
            if extra and block.name not in ("road", "map"):
                problem("%s: this file has roads and maps only, not %s" % (block.where, block.name))
            elif block.name in ("axis", "allies"):
                for army in names(block):
                    if army in self.sides:
                        problem("%s: the army %s has two sides" % (block.where, army))
                    self.sides[army] = block.name
            elif block.name == "preset":
                values = typed(block, ("num", "str"))
                if values:
                    self.presets[int(values[0])] = values[1]
            elif block.name == "road":
                self.road(block)
            elif block.name == "map":
                self.map(block)
            else:
                problem("%s: unknown key %s" % (block.where, block.name))

    def road(self, block):
        ident, title = typed(block, ("str", "str")) or ("?", "")
        road = {"id": ident, "title": title, "armies": [], "army years": {}, "sectors": [],
                "picture": "map"}
        if any(other["id"] == ident for other in self.roads):
            problem("%s: the road %s is there twice" % (block.where, ident))
        for part in block.blocks:
            if part.name == "armies":
                road["armies"] += names(part)
            elif part.name == "army":
                if len(part.values) < 2 or part.tokens[0][0] != "str":
                    problem("%s: {army} needs an army and its years" % part.where)
                else:
                    road["armies"].append(part.values[0])
                    road["army years"][part.values[0]] = [int(v) for v in part.values[1:]]
            elif part.name == "picture":
                road["picture"] = (typed(part, ("str",)) or ["map"])[0].lower()
                if not re.fullmatch(r"[a-z0-9_-]{1,32}", road["picture"]):
                    problem("%s: a picture's name has letters, digits, '_' and '-' only, 32 at most" % part.where)
            elif part.name == "sector":
                values = typed(part, ("str", "str", "num")) or ("?", "", "0")
                sector = {"id": values[0], "title": values[1], "year": int(values[2]), "where": part.where,
                          "names": {}}
                for more in part.blocks:
                    if more.name == "at":
                        sector["at"] = tuple(float(v) for v in typed(more, ("num", "num")) or (0, 0))
                    elif more.name in ("places", "large"):
                        if more.name in sector:
                            problem("%s: a sector has one '%s'" % (more.where, more.name))
                        sector[more.name] = typed(more, ("str",) * 3) or []
                    elif more.name == "more":
                        sector.setdefault("more", []).append(typed(more, ("str",) * 3) or [])
                    elif more.name == "name":
                        name = typed(more, ("str", "str"))
                        if name and name[0].lower() in sector["names"]:
                            problem("%s: the map %s has two names in one sector" % (more.where, name[0]))
                        elif name:
                            sector["names"][name[0].lower()] = name[1]
                    else:
                        problem("%s: unknown key %s" % (more.where, more.name))
                road["sectors"].append(sector)
            else:
                problem("%s: unknown key %s" % (part.where, part.name))
        self.roads.append(road)

    def map(self, block):
        folder, title, seats = typed(block, ("str", "str", "num")) or ("?", "", "0")
        entry = {"title": title, "seats": int(seats), "centre": [], "flags": {}, "where": block.where}
        if folder in self.maps:
            problem("%s: the map %s is there twice" % (block.where, folder))
        for part in block.blocks:
            if part.name == "centre":
                entry["centre"] = names(part)
            elif part.name == "point":
                data = typed(part, ("str", "num", "num"))
                if data:
                    key, x, y = data
                    dots = entry.setdefault("points", {})
                    if key in dots or len(dots) >= 32 or not all(0 <= int(v) <= 1000 for v in (x, y)):
                        problem("%s: invalid deployment point %s" % (part.where, key))
                    dots[key] = int(x), int(y)
            elif part.name in ("frontline", "alternate"):
                line = names(part)
                if not 2 <= len(line) <= 8 or len(set(line)) != len(line) or part.name in entry:
                    problem("%s: expected one main flag and one to seven distinct outer flags" % part.where)
                entry[part.name] = line
            elif part.name == "flag":
                values = typed(part, ("str", "str"))
                if values:
                    entry["flags"][values[0]] = values[1]
            else:
                problem("%s: unknown key %s" % (part.where, part.name))
        self.maps[folder] = entry


def read_force(block, attached, section=False):
    """A {battalion}, an {attached} or a {section} block (`attached` too); None when its head is wrong."""
    values = typed(block, ("str",) * (3 if attached else 2))
    if not values:
        return None
    one = {"id": values[0] if attached else "", "army": values[-2], "title": values[-1], "type": "", "unit": "",
           "table": "", "years": [],
           "roads": [], "sectors": [], "without": [], "only": [], "unique": False, "lines": [],
           "where": block.where}
    companies = {"units": "attached"} if attached else {name: name for name in COMPANIES}
    for part in block.blocks:
        if part.name == "years":
            one["years"] = [int(v) for v in part.values]
        elif part.name in companies:
            for line in part.blocks:
                # At the end: "attached", when a regiment or a division gave these units.
                if not attached and line.tokens[-1:] == [("id", "attached")]:
                    line.tokens, line.values = line.tokens[:-1], line.values[:-1]
                values = typed(line, ("str", "num", "num", "num", "num"))
                if line.name not in ROLES and not (section and line.name == "supply"):
                    problem("%s: unknown role %s" % (line.where, line.name))
                elif values:
                    one["lines"].append((companies[part.name], line.name, values[0]) +
                                        tuple(int(v) for v in values[1:]) + (line.where,))
        elif section and part.name == "unique":
            one["unique"] = True
        elif part.name in ("roads", "sectors") or attached and not section and part.name in ("without", "only"):
            one[part.name] = names(part)
            if len(one[part.name]) > MAX_NAMES[part.name]:
                problem("%s: at most %d names in {%s}" % (part.where, MAX_NAMES[part.name], part.name))
        elif part.name in ("unit", "table") or part.name == "type" and not section or part.name == "id" and not attached:
            one[part.name] = (typed(part, ("str",)) or [""])[0]
        else:
            problem("%s: unknown key %s" % (part.where, part.name))
    return one


def read_points(block, points):
    """{points {42 240} ...}: what each player's force may cost his side, 100 MP for one point."""
    for part in block.blocks:
        if not part.name.isdigit() or int(part.name) not in YEARS or not (typed(part, ("num",)) or ["x"])[0].isdigit():
            problem("%s: {points} needs {year points}" % part.where)
        elif int(part.name) in points:
            problem("%s: the year %s has its points twice" % (part.where, part.name))
        else:
            points[int(part.name)] = int(part.values[0])


def read_battalions(resource, extra, points=None):
    """The battalions (an army's plain one has no id) and the attached companies."""
    battalions, attached = [], []
    blocks = read(resource, LISTS + "battalions.set")[0].blocks
    for block in blocks + (read(resource, LISTS + EXTRA[1])[0].blocks if extra else []):
        if block.name == "points":
            read_points(block, {} if points is None else points)
            continue
        if block.name not in ("battalion", "attached"):
            problem("%s: unknown key %s" % (block.where, block.name))
            continue
        one = read_force(block, block.name == "attached")
        if one:
            (attached if block.name == "attached" else battalions).append(one)
    return battalions, attached


def read_sections(resource):
    """The sections, when the mod has the files. The second file has the ones of supply units (`supplied`)."""
    sections = []
    files = [(name, name == SUPPLY_SECTIONS) for name in ("sections.set", SUPPLY_SECTIONS) if os.path.isfile(overlaid(resource + LISTS + name))]
    for block, supplied in [(block, supplied) for name, supplied in files for block in read(resource, LISTS + name)[0].blocks]:
        if block.name != "section":
            problem("%s: unknown key %s" % (block.where, block.name))
            continue
        one = read_force(block, True, True)
        if one:
            one["supplied"] = supplied
            sections.append(one)
    return sections


def read_supplies(resource):
    """The lists of supply units, or None: the mod has no such file."""
    name = LISTS + "supply.set"
    if not os.path.isfile(overlaid(resource + name)):
        return None
    supplies = []
    for block in read(resource, name)[0].blocks:
        values = typed(block, ("str",)) if block.name == "supply" else None
        if not values:
            problem("%s: this file has {supply \"army\" ...} only" % block.where)
            continue
        one = {"army": values[0], "years": [], "formations": [], "lines": [], "where": block.where}
        for part in block.blocks:
            if part.name == "years":
                one["years"] += [int(v) for v in part.values]
            elif part.name == "formations":
                one["formations"] += names(part)
            elif part.name == "plain":
                one["formations"].append("")
            elif part.name == "units":
                for line in part.blocks:
                    values = typed(line, ("str", "num", "num", "num", "num"))
                    if line.name != "supply":
                        problem("%s: the role %s in a list of supply units" % (line.where, line.name))
                    elif values:
                        one["lines"].append(("support", line.name, values[0]) + tuple(int(v) for v in values[1:]) + (line.where,))
            else:
                problem("%s: unknown key %s" % (part.where, part.name))
        supplies.append(one)
    return supplies


def bot_cards(mod):
    """The cards that the mod's AI asks for by name (bot.data.lua), or None: this mod has no such file."""
    path = os.path.join(mod.resource, "script", "multiplayer", "bot.data.lua")
    if not os.path.isfile(path):
        return None
    return set(name.lower() for name in re.findall(r'"([^"]+)"', open(path, encoding="utf-8", errors="replace").read()))


# --- The checks ------------------------------------------------------------------------------------------------------

def check_line(where, role, card, units, platoon, men, price, limit):
    if card.is_special():
        # The mod sells it for special points: in Conquest it costs the line's money, which no card says.
        if price <= card.price:
            problem("%s: %s costs %d MP: that looks like its special points" % (where, card.name, price))
    elif card.price <= 1:
        problem("%s: %s has no price" % (where, card.name))
    # A squad or a gun that lands by parachute is wanted only from the mode's own cards.
    if (card.is_airdrop() and not card.is_conquest) or (card.men and "off_map" in card.content.lower()):
        problem("%s: %s comes from the air or is off the map" % (where, card.name))
    if (men, price) != (max(card.men, 1), price if card.is_special() else card.price):
        problem("%s: %s has %d men and costs %d, the list says %d and %d (--fix)" %
                (where, card.name, card.men, card.price, men, price))
    if limit is not None and units > limit:
        note("%s: %d of %s, the preset sells %d to a player in a battle" % (where, units, card.name, limit))
    if not 1 <= platoon <= min(units, MAX_PLATOON):
        problem("%s: a platoon of %d of %d %s" % (where, platoon, units, card.name))


def check_names(atlas, one, where):
    roads = {road["id"]: road for road in atlas.roads}
    sectors = {sector["id"] for road in atlas.roads for sector in road["sectors"]}
    for road in one["roads"]:
        if road not in roads:
            problem("%s: no road %s in the atlas" % (where, road))
    for sector in one["sectors"]:
        if sector not in sectors:
            problem("%s: no sector %s in the atlas" % (where, sector))


def check_force(mod, atlas, one, where, bot):
    """Its lines against the cards of each year: {year: (men, squads, tanks, price, cards of the AI, heavy cards)}."""
    rows = {}
    for year in one["years"]:
        preset = atlas.presets.get(year)
        if preset not in mod.presets:
            problem("%s: no preset for the year %d" % (where, year))
            continue
        shop = mod.shop(preset, atlas.sides)
        men = tanks = price = squads = 0
        heavy, buttons = set(), {}
        for _, role, name, units, platoon, line_men, line_price, line_where in one["lines"]:
            card, reason = shop.find(one["army"], name)
            if not card:
                problem("%s: %s, %d: %s" % (line_where, name, year, reason))
                continue
            if card.is_special() and mod.special_prices.setdefault((one["army"], name, year), line_price) != line_price:
                problem("%s: %s costs %d MP here and %d in another line" %
                        (line_where, name, line_price, mod.special_prices[one["army"], name, year]))
            check_line("%s, %d" % (line_where, year), role, card, units, platoon, line_men, line_price,
                       shop.limit(card))
            if shop.is_other_year(one["army"], card):
                note("%s, %d: %s is a card of another year: only AS64 with Match::brings sells it" %
                     (line_where, year, name))
            # Cards of one group and icon take turns on one button: the one that waits its turn cannot be bought.
            if card.number("icon"):
                other = buttons.setdefault((card.fields.get("group"), card.number("icon")), card.name)
                if other != card.name:
                    problem("%s, %d: %s and %s take turns on one button" % (line_where, year, card.name, other))
            men += units * card.men
            price += units * (line_price if card.is_special() else card.price)
            tanks += units if role in TANKS else 0
            squads += units if role in ("rifle", "assault") else 0
            if role in HEAVY:
                heavy.add(card.name)
        rows[year] = (men, squads, tanks, price, len(heavy & bot) if bot is not None else 0, len(heavy))
    return rows


def check_ids(blocks, what):
    armies, seen, counts = {}, set(), collections.Counter()
    for one in blocks:
        if one["id"] and not IDENT.fullmatch(one["id"]):
            problem("%s: the id %s has other signs than letters, digits, _ and -, or more than 32" %
                    (one["where"], one["id"]))
        if one["id"] and armies.setdefault(one["id"], one["army"]) != one["army"]:
            problem("%s: the id %s belongs to the army %s already" % (one["where"], one["id"], armies[one["id"]]))
        if not one["years"]:
            problem("%s: no years" % one["where"])
        for year in one["years"]:
            key = (one["army"], one["id"], year)
            if key in seen:
                problem("%s: %s has two %s%s in %d" %
                        (one["where"], one["army"], what, " " + one["id"] if one["id"] else " without an id", year))
            seen.add(key)
            counts[(one["army"], year)] += 1
    for (army, year), count in counts.items():
        if count > MAX_OFFERS:
            problem("%s has %d %s in %d, at most %d" % (army, count, what, year, MAX_OFFERS))


def check_battalions(mod, atlas, battalions):
    """The table's rows by year: (army, id, men, squads, tanks, price, lines, AI cards, heavy cards)."""
    table, bot = collections.defaultdict(list), bot_cards(mod)
    check_ids(battalions, "battalions")
    for one in battalions:
        where = "%s: %s %s %s" % (one["where"], one["army"], one["id"], " ".join(map(str, one["years"])))
        if one["army"] not in atlas.sides:
            problem("%s: the army has no side in atlas.set" % where)
        # Without an id all five; a real formation may have no tanks, or two rifle companies.
        for company in COMPANIES:
            if not any(line[0] == company for line in one["lines"]) and (not one["id"] or company == "first"):
                problem("%s: no company '%s'" % (where, company))
        check_names(atlas, one, where)
        # A Relief's small force (BattleRules.cpp, smallForce).
        if not any(line[1] == "machine_gun" for line in one["lines"]):
            note("%s: no machine guns: none stand at a Relief's flags" % where)
        if not any(line[1] in ("rifle", "assault", "engineer") for line in one["lines"]):
            note("%s: no squads: none stand at a Relief's flags" % where)
        for year, (men, squads, tanks, price, asked, heavy) in check_force(mod, atlas, one, where, bot).items():
            if not MEN[0] <= men <= MEN[1]:
                problem("%s: %d men in %d, %d to %d expected" % ((where, men, year) + MEN))
            if not TANK_COUNT[0] <= tanks <= TANK_COUNT[1]:
                problem("%s: %d tanks in %d, %d to %d expected" % ((where, tanks, year) + TANK_COUNT))
            if one["id"] and bot is not None and heavy >= 3 and asked == 0:
                # AS64 gives the AI a card of its formation for one that is not there (ConquestMatch.cpp, Match::standIn): of the
                # same button, else a squad for a squad and a gun or vehicle for one of these, else what is left.
                note("%s: the AI's list (bot.data.lua) names none of its %d guns and vehicles in %d: an AI player with "
                     "it gets them only in place of others that it asks for (Match::standIn)" % (where, heavy, year))
            table[year].append((one["army"], one["id"], men, squads, tanks, price, len(one["lines"]), asked, heavy))
    # Who has a formation somewhere in a year, but none for a road that has a sector of that year.
    for road in atlas.roads:
        for year in {sector["year"] for sector in road["sectors"]}:
            for army in road["armies"]:
                own = [one for one in battalions if one["id"] and one["army"] == army and year in one["years"]]
                plain = any(not one["id"] and one["army"] == army and year in one["years"] for one in battalions)
                if fights_there(road, army, year) and own and not any(not one["roads"] or road["id"] in one["roads"] for one in own):
                    note("%s has no formation for the road %s in %d: %s" % (army, road["id"], year,
                         "all of the year are offered" if plain else "it cannot be chosen there"))
    return table


def check_attached(mod, atlas, attached, battalions):
    check_ids(attached, "attached companies")
    known = collections.defaultdict(set)
    for one in battalions:
        known[one["army"]].add(one["id"])
    if attached:
        print("Attached companies\n\n%-6s %-11s %-34s %5s %6s %7s %6s" %
              ("year", "army", "id", "men", "tanks", "price", "lines"))
    rows = []
    for one in attached:
        where = "%s: %s" % (one["where"], one["id"])
        if not one["lines"]:
            problem("%s: no units" % where)
        check_names(atlas, one, where)
        for name in one["without"] + one["only"]:
            if name not in known[one["army"]] - {""}:
                problem("%s: %s is no formation of its army" % (where, name))
        for year, (men, _, tanks, price, _, _) in check_force(mod, atlas, one, where, None).items():
            if not ATTACHED_MEN[0] <= men <= ATTACHED_MEN[1]:
                problem("%s: %d men in %d, %d to %d expected" % ((where, men, year) + ATTACHED_MEN))
            rows.append((year, one["army"], one["id"], men, tanks, price, len(one["lines"])))
    for row in sorted(rows, key=lambda r: YEARS.index(r[0])):
        print("%-6d %-11s %-34s %5d %6d %7d %6d" % row)
    if attached:
        print()


def check_sections(mod, atlas, sections):
    check_ids(sections, "sections")
    if sections:
        print("Sections\n\n%-6s %-11s %-34s %5s %6s %7s %6s" % ("year", "army", "id", "men", "units", "price", "points"))
    rows = []
    for one in sections:
        where = "%s: %s" % (one["where"], one["id"])
        units = sum(line[3] for line in one["lines"])
        # Supply units cost a side no points.
        points = (sum(line[3] * line[6] for line in one["lines"] if line[1] != "supply") + 50) // 100
        if any((line[1] == "supply") != one["supplied"] for line in one["lines"]):
            problem("%s: units with the role supply stand in %s, all others in sections.set. An AS64 with sections but without supply "
                    "units would refuse the role" % (where, SUPPLY_SECTIONS))
        if one["army"] not in atlas.sides:
            problem("%s: the army has no side in atlas.set" % where)
        if not one["lines"]:
            problem("%s: no units" % where)
        if points > MAX_SECTION_POINTS:
            problem("%s: %d points, at most %d" % (where, points, MAX_SECTION_POINTS))
        check_names(atlas, one, where)
        if one["sectors"] and not any(sector["id"] in one["sectors"] and sector["year"] in one["years"]
                                      for road in atlas.roads if one["army"] in road["armies"] for sector in road["sectors"]):
            problem("%s: none of its sectors is of its years and has its army: nobody can choose it" % where)
        for year, (men, _, _, price, _, _) in check_force(mod, atlas, one, where, None).items():
            rows.append((year, one["army"], one["id"], men, units, price, points))
            shop = mod.shop(atlas.presets[year], atlas.sides)
            for line in one["lines"] if one["supplied"] else ():
                card = shop.cards.get(line[2])
                if card and mod.supply_kind(card) == "":
                    problem("%s: %s supplies nothing" % (line[-1], line[2]))
    for row in sorted(rows, key=lambda r: YEARS.index(r[0])):
        print("%-6d %-11s %-34s %5d %6d %7d %6d" % row)
    if sections:
        print()


def check_supplies(mod, atlas, supplies, battalions):
    """Each battalion has one list in each of its years, with at least MIN_SUPPLY, of cards that its army can buy then."""
    if supplies is None:
        note("no supply.set: the battalions have no supply units")
        return
    if supplies:
        print("Supply units\n\n%-6s %-11s %10s %6s %6s %8s %9s %8s %5s %6s" %
              ("year", "army", "battalions", "heavy", "truck", "carrier", "infantry", "artill.", "spec.", "price"))
    known = {(one["army"], one["id"], year): one for one in battalions for year in one["years"]}
    lists, rows = {}, collections.Counter()
    for one in supplies:
        where = "%s: %s %s" % (one["where"], one["army"], " ".join(map(str, one["years"])))
        if not one["years"] or not one["formations"] or not one["lines"]:
            problem("%s: a list needs years, formations and units" % where)
        if len(one["formations"]) > MAX_SUPPLY_NAMES:
            problem("%s: %d names, at most %d" % (where, len(one["formations"]), MAX_SUPPLY_NAMES))
        for line in one["lines"]:
            if not 1 <= line[3] <= MAX_LINE_UNITS:
                problem("%s: %d units, 1 to %d expected" % (line[-1], line[3], MAX_LINE_UNITS))
        for year in one["years"]:
            for name in one["formations"]:
                key = (one["army"], name, year)
                if key not in known:
                    problem("%s: %s is no battalion of its army in %d" % (where, name or "{plain}", year))
                if key in lists:
                    problem("%s: %s has two lists in %d" % (where, name or "{plain}", year))
                lists[key] = one
        counts = check_supply_cards(mod, atlas, one, where)
        for year, count in counts.items():
            rows[(year, one["army"]) + tuple(count.values())] += len(one["formations"])
        # A card of a formation on the same button would take turns with a supply unit's.
        for year in counts:
            shop = mod.shop(atlas.presets[year], atlas.sides)
            for name in one["formations"]:
                buttons = {}
                for line in known.get((one["army"], name, year), {"lines": []})["lines"] + one["lines"]:
                    card = shop.cards.get(line[2])
                    if card and card.number("icon"):
                        other = buttons.setdefault((card.fields.get("group"), card.number("icon")), card.name)
                        if other != card.name:
                            problem("%s: %s and %s take turns on one button in %d" % (line[-1], card.name, other, year))
    for army, name, year in sorted(set(known) - set(lists)):
        problem("%s: %s has no supply units in %d" % (known[army, name, year]["where"], name or "the plain battalion of " + army, year))
    for row, count in sorted(rows.items(), key=lambda r: (YEARS.index(r[0][0]),) + r[0][1:]):
        print("%-6d %-11s %10d %6d %6d %8d %9d %8d %5d %6d" % (row[:2] + (count,) + row[2:]))
    print()


def check_supply_cards(mod, atlas, one, where):
    """{year: {kind: units, "price": MP}} of a list."""
    result = {}
    for year, (_, _, _, price, _, _) in check_force(mod, atlas, one, where, None).items():
        shop = mod.shop(atlas.presets[year], atlas.sides)
        count, unknown = dict.fromkeys(("heavy truck", "truck", "carrier", "infantry crate", "artillery crate", "special crate"), 0), False
        for line in one["lines"]:
            card = shop.cards.get(line[2])
            kind = mod.supply_kind(card) if card else ""
            if kind:
                count[kind] += line[3]
            elif kind is None:
                unknown = True
                note("%s: no entity file for %s: what it supplies is not checked" % (line[-1], line[2]))
            elif card:
                problem("%s: %s supplies nothing" % (line[-1], line[2]))
        for kind, least in MIN_SUPPLY.items():
            if count[kind] < least and not unknown:
                problem("%s: %d of the kind %s in %d, at least %d" % (where, count[kind], kind, year, least))
        result[year] = dict(count, price=price)
    return result


# A perk's number or level: the game reads it bare and refuses to load the mod when it is quoted ("Number expected!").
BARE_PERK = re.compile(r"[-+]?\d+(?:\.\d+)?|lvl_\d+")
QUOTED_PERK = re.compile(r'\{"\w+"\s+"(?:%s)"\s*\}' % BARE_PERK.pattern)


def quoted_perks(text):
    """The perks of a breed that are quoted and must be bare. Reader takes both, so only the text shows them."""
    return QUOTED_PERK.findall(text)


def check_breeds(mod):
    for folder in (mod.resource, os.path.join(mod.folder, "as64", "resource")):
        for path, _, files in os.walk(os.path.join(folder, "set", "breed")):
            for name in files:
                if name.endswith((".set", ".inc")):
                    with open(os.path.join(path, name), encoding="latin-1") as f:
                        bad = quoted_perks(f.read())
                    if bad:
                        problem("%s: quoted perks the game cannot read: %s" % (name, " ".join(bad)))
    check_copies(mod)


CONDITIONAL_PERK = re.compile(r'\(mod (?:not )?"[^"]+"(?: \{"\w+"[^{}]*\})+\)')


def check_copies(mod):
    """A Conquest copy of a soldier has the perks that stand in a (mod ...) of the soldier's file, in the same block."""
    conditional = {}
    folder = os.path.join(mod.folder, "as64", "resource", "set", "breed")
    for path, _, files in os.walk(folder):
        for name in files:
            if not re.fullmatch(r"cx_\w+\.set", name):
                continue
            with open(os.path.join(path, name), encoding="latin-1") as f:
                text = f.read()
            source = text.split("\n")[0].split()[-1]
            if source not in conditional:
                file = overlaid(os.path.join(mod.resource, "set", "breed", source + ".set"))
                conditional[source] = set()
                if os.path.isfile(file):
                    with open(file, encoding="latin-1") as f:
                        conditional[source] = set(perk_blocks(f.read()))
            if conditional[source] != set(perk_blocks(text)):
                problem("%s: other perks in (mod ...) blocks than its soldier %s" % (name, source))


def perk_blocks(text):
    perks = re.search(r"(?ms)^([ \t]*)\{perks\s*\n.*?^\1\}", text)
    return CONDITIONAL_PERK.findall(re.sub(r";[^\n]*", "", perks[0])) if perks else []


def check_pictures(mod, blocks):
    """A card of Conquest's own shows its picture, or that of the unit it is a version of (CardPictures.cpp).

    Its {info} does not count: the menus load no cards and know only the name, so it helps in a battle alone."""
    folder = os.path.join("interface", "scene", "unit_icon")
    files = set()
    for root in (os.path.dirname(os.path.dirname(mod.maps)), mod.resource, os.path.join(mod.folder, "as64", "resource")):
        path = os.path.join(root, folder)
        for file in os.listdir(path) if os.path.isdir(path) else ():
            files.add(re.sub(r"(_\d+)?\.\w+$", "", file.lower()))
    if not files:
        note("no card pictures in this copy of the mod: not checked")
        return
    usual = {name for shop in mod.shops.values() for name, card in shop.cards.items() if not card.is_conquest}
    own = {name: card for shop in mod.shops.values() for name, card in shop.cards.items() if card.is_conquest}
    used = {line[2].lower() for one in blocks for line in one["lines"]}
    for name in sorted(used & set(own)):
        unit, bracket, army = name.partition("(")
        asked = [name, unit]
        while re.search(r"_(?:cq|drop|vet|2|seq|4[0-5])$", unit):
            unit = unit.rsplit("_", 1)[0]
            asked += [unit + bracket + army, unit]
        if not any(each in files or each in usual for each in asked):
            problem("%s has no picture, and none of the names it can stand for has one" % name)


def side_mean(atlas, rows, side):
    prices = [row[5] for row in rows if atlas.sides.get(row[0]) == side]
    return sum(prices) / len(prices) if prices else 0


def print_battalions(atlas, table):
    print("Battalions\n\n%-6s %-11s %-7s %-28s %5s %7s %6s %7s %6s %7s" %
          ("year", "army", "side", "formation", "men", "squads", "tanks", "price", "lines", "AI asks"))
    for year in YEARS:
        rows = table.get(year, [])
        for army, ident, men, squads, tanks, price, lines, asked, heavy in rows:
            print("%-6d %-11s %-7s %-28s %5d %7d %6d %7d %6d %3d/%-3d" %
                  (year, army, atlas.sides.get(army, "?"), ident or "-", men, squads, tanks, price, lines, asked, heavy))
        axis, allies = side_mean(atlas, rows, "axis"), side_mean(atlas, rows, "allies")
        if not axis or not allies:
            problem("%d: a side has no battalion" % year)
            continue
        cheap, dear = min(rows, key=lambda r: r[5]), max(rows, key=lambda r: r[5])
        print("       mean price: axis %.0f, allies %.0f; cheapest %s %d, dearest %s %d (%.2f times)\n" %
              (axis, allies, cheap[1] or cheap[0], cheap[5], dear[1] or dear[0], dear[5], dear[5] / max(1, cheap[5])))


def map_points(path):
    """The flags and the teams' start points of a battle_zones.mi: [(name, x, y)], {team: [(order, x, y)]}.

    The engine's flag is a map point whose entity has the tag "flag" (eMapPointExtender::IsFlag): the flag_point ones.
    """
    flags, starts = [], {"a": [], "b": []}
    for top in read(os.path.dirname(path), "/" + os.path.basename(path), False):
        for entity in top.blocks:
            if entity.name != "Entity":
                continue
            extender = next((e for e in entity.blocks if e.name == "Extender" and e.values[:1] == ["map_point"]), None)
            position = entity.get("position")
            if not extender or not position:
                continue
            x, y = float(position.values[0]), float(position.values[1])
            if entity.values and entity.values[0].lower().startswith("flag_point"):
                flags.append((extender.value("name", ""), x, y))
            elif extender.value("team") in starts:
                starts[extender.value("team")].append((int(float(extender.value("order", "0"))), x, y))
    return flags, starts


def centre_flags(flags, starts):
    """CONQUEST.md: the third of the flags nearest to the middle of the two teams' start points."""
    middle = []
    for axis in (1, 2):
        means = [sum(p[axis] for p in starts[team]) / len(starts[team]) for team in "ab"]
        middle.append(sum(means) / 2)
    order = sorted(flags, key=lambda f: ((f[1] - middle[0]) ** 2 + (f[2] - middle[1]) ** 2, f[0]))
    return [f[0] for f in order[:max(1, len(flags) // 3)]]


def check_maps(mod, atlas):
    folders = {name.lower(): name for name in os.listdir(mod.maps)} if os.path.isdir(mod.maps) else {}
    if not folders:
        problem("no maps in %s (--maps names a full copy of the mod)" % mod.maps)
        return
    print("Maps\n\n%-32s %5s %5s %7s  %s" % ("map", "seats", "flags", "starts", "centre flags of a Relief"))
    for name, entry in atlas.maps.items():
        if name != name.lower():
            problem("%s: the map %s is not in lower case" % (entry["where"], name))
        if not name or any(part in ("", ".", "..") for part in name.split("/")) or ":" in name or "\\" in name:
            problem("%s: invalid map folder %s" % (entry["where"], name))
            continue
        folder = folders.get(name, name)
        mission = overlaid(os.path.join(mod.maps, folder, "battle_zones.mi"))
        if not os.path.isfile(mission):
            problem("%s: the map %s has no battle_zones.mi" % (entry["where"], name))
            continue
        info = os.path.join(mod.maps, folder, "map.info")
        text = re.sub(r";[^\r\n]*", "", open(info, encoding="latin-1").read()) if os.path.isfile(info) else ""
        found = re.search(r"\{\s*maxPlayers\s+(\d+)", text)
        seats = min(16, (int(found.group(1)) if found else 16) + 1) // 2
        flags, starts = map_points(mission)
        counts = collections.Counter(f[0] for f in flags)
        if entry["seats"] != seats:
            problem("%s: %s seats %d a side, the list says %d" % (entry["where"], name, seats, entry["seats"]))
        for flag, count in counts.items():
            if count > 1:
                problem("%s: %s has %d flags named %s" % (entry["where"], name, count, flag))
        if len(flags) < 3:
            problem("%s: %s has %d flags" % (entry["where"], name, len(flags)))
        for team, points in starts.items():
            orders = {p[0] for p in points}
            missing = [] if 0 in orders else [n for n in range(1, seats + 1) if n not in orders]
            if missing:
                problem("%s: %s: team %s has no start point %s" % (entry["where"], name, team, missing))
        for flag in entry["centre"] + entry.get("frontline", []) + entry.get("alternate", []) + list(entry["flags"]):
            if flag not in counts:
                problem("%s: %s has no flag %s" % (entry["where"], name, flag))
        if entry.get("points") and starts["a"] and starts["b"] and flags:
            actual = {key: (x, y) for key, x, y in flags}
            for team, positions in starts.items():
                for order, x, y in positions:
                    actual[team + str(order)] = (x, y)
            xs, ys = zip(*actual.values())
            width, height = max(xs) - min(xs), max(ys) - min(ys)
            if not width or not height:
                problem("%s: no usable deployment area" % name)
            else:
                preview = {k: (round(1000 * (x - min(xs)) / width), round(1000 * (max(ys) - y) / height))
                           for k, (x, y) in actual.items()}
                if preview != entry["points"]:
                    problem("%s: the deployment preview differs from the mission" % name)
            def distance(a, b):
                return ((a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2) ** 0.5
            if name.startswith("a_frontlines/"):
                for i, (key, point) in enumerate(actual.items()):
                    for other, target in list(actual.items())[:i]:
                        teams = {key[0], other[0]}
                        minimum = (900 if teams == {"f"} else 2700 if "f" in teams else
                                   800 if len(teams) == 1 else 7000)
                        if distance(point, target) < minimum:
                            problem("%s: %s and %s are too close" % (name, key, other))
        if starts["a"] and starts["b"] and flags:
            centre = entry["centre"] or centre_flags(flags, starts)
            print("%-32s %5d %5d %3d/%-3d  %s%s" % (name, seats, len(flags), len(starts["a"]), len(starts["b"]),
                                                    " ".join(centre), "  (named)" if entry["centre"] else ""))
    print()


def fights_there(road, army, year):
    return year in road["army years"].get(army, [year])


def map_sets(sector):
    """[(the kind, its three maps)] of a sector in AS64's order: places, large, then each line {more}."""
    return ([(kind, sector[kind]) for kind in ("places", "large") if sector.get(kind)] +
            [("more", maps) for maps in sector.get("more", [])])


def set_seats(atlas, maps):
    return min(atlas.maps[name]["seats"] if name in atlas.maps else 0 for name in maps) if maps else 0


def sets_for(seats, players):
    """Which sets an operation can take (AS64's placeSetFor): seats for all, and at most SPARE_SEATS more."""
    fits = [i for i, each in enumerate(seats) if players <= each <= players + SPARE_SEATS]
    return fits or [i for i, each in enumerate(seats) if each >= players][:1]


def check_atlas(mod, atlas):
    print("Atlas\n")
    used, ids = set(), set()
    for year, preset in atlas.presets.items():
        if preset not in mod.presets:
            problem("the preset %s of %d is not in battle_zones" % (preset, year))
    if len(atlas.main_roads) not in (1, 3):
        problem("the war server needs one road or three in atlas.set")
    if len(atlas.roads) > MAX_ROADS:
        problem("%d roads, at most %d" % (len(atlas.roads), MAX_ROADS))
    for road in atlas.roads:
        print("%s (%s): %s" % (road["id"], road["picture"], " ".join(road["armies"])))
        for army in road["armies"]:
            if army not in atlas.sides:
                problem("the army %s of the road %s has no side" % (army, road["id"]))
        if len(road["sectors"]) != SECTORS:
            problem("the road %s has %d sectors" % (road["id"], len(road["sectors"])))
        for sector in road["sectors"]:
            ident = road["id"] + "/" + sector["id"]
            if ident in ids or not re.fullmatch(r"[a-z0-9_-]{1,32}", sector["id"]):
                problem("%s: the id %s is bad or there twice" % (sector["where"], ident))
            ids.add(ident)
            if sector["year"] not in atlas.presets:
                problem("%s: no preset for %d" % (sector["where"], sector["year"]))
            at = sector.get("at", (-1, -1))
            if not all(0 <= v <= 1 for v in at):
                problem("%s: %s has no position from 0 to 1" % (sector["where"], ident))
            sets = map_sets(sector)
            for name in sector["names"]:
                if not any(name in maps for _, maps in sets):
                    problem("%s: the map %s has a name but is no place of %s" % (sector["where"], name, ident))
            if not sector.get("places"):
                problem("%s: %s has no places" % (sector["where"], ident))
            if len(sets) > MAX_PLACE_SETS:
                problem("%s: %s has more than %d lines of maps" % (sector["where"], ident, MAX_PLACE_SETS))
            if len({tuple(maps) for _, maps in sets}) != len(sets):
                problem("%s: %s has a line of maps twice" % (sector["where"], ident))
            seats = [set_seats(atlas, maps) for _, maps in sets]
            for (kind, maps), each in zip(sets, seats):
                if len(set(maps)) != 3:
                    problem("%s: %s needs three different maps" % (sector["where"], ident))
                for name in maps:
                    if name not in atlas.maps:
                        problem("%s: no {map \"%s\" ...}" % (sector["where"], name))
                used.update(maps)
                if kind == "large" and each <= seats[0]:
                    problem("%s: 'large' of %s seats no more than 'places'" % (sector["where"], ident))
                print("  %-14s %4d  %.3f %.3f  %-6s to %d a side: %s" %
                      (sector["id"], sector["year"], at[0], at[1], kind, each, ", ".join(maps)))
            choices = [sets_for(seats, players) for players in range(1, MAX_SEATS + 1)]
            print("  %-14s choices for 1 to %d a side: %s" % ("", MAX_SEATS, " ".join(str(len(c)) for c in choices)))
            for players, fits in enumerate(choices, 1):
                if not fits:
                    note("%s has no maps for %d a side" % (ident, players))
                # The next operation takes the next set: the first battle, in the middle, is then on another map.
                for one, two in zip(fits, fits[1:] + fits[:1]):
                    if one != two and sets[one][1][1] == sets[two][1][1]:
                        note("%s: with %d a side, two sets after each other have %s in the middle" %
                             (ident, players, sets[one][1][1]))
    for name in atlas.maps:
        if name not in used:
            problem("the map %s is in no sector" % name)
    print()


LANGUAGES = "brazilian czech french german italian polish russian spanish".split()


def check_text_file(path):
    """What makes a game refuse the file, and with it the whole mod, or read it wrong. False: it cannot be read here."""
    name = os.path.basename(path)
    with open(path, "rb") as f:
        data = f.read()
    try:
        data.decode("utf-8")
    except UnicodeDecodeError as error:
        problem("%s:%d: not UTF-8" % (name, data.count(b"\n", 0, error.start) + 1))
    source, depth = Source(data[3 if data[:3] == b"\xef\xbb\xbf" else 0:].decode("latin-1"), name), 0
    try:
        token = source.next()
        while token[0] != "eof" and depth >= 0:
            depth += {"block": 1, "end": -1}.get(token[0], 0)
            token = source.next()
    except ValueError as error:
        problem(str(error))
        return False
    if depth != 0:
        problem("%s: %s" % (name, "a brace is not closed" if depth > 0 else "a closing brace too many"))
    return depth == 0


def text_keys(folder, name):
    """The keys of localization/<name>, or None when the mod has no such file."""
    root = os.path.join(folder, "localization")
    if not os.path.isfile(overlaid(os.path.join(root, name))):
        return None
    keys = {}
    if not check_text_file(overlaid(os.path.join(root, name))):
        return keys

    def walk(block, prefix):
        path = prefix + block.name.lower()
        if block.values:
            if path in keys:
                problem("%s: %s comes twice" % (os.path.basename(name), path))
            keys[path] = block.values[0].encode("latin-1").decode("utf-8", "replace")
        for more in block.blocks:
            walk(more, path + "/")
    for tags in read(root, "/" + name):
        for block in tags.blocks:
            walk(block, "")
    return keys


def check_points(atlas, points, battalions, attached):
    """Whether each formation fits in the points of one seat, alone and with a company of its road, and at the latest in
    those of three players of whom two take the cheapest ones of their side."""
    if not points:
        return
    for year in sorted({s["year"] for road in atlas.roads for s in road["sectors"]} - set(points), key=YEARS.index):
        note("{points} has no year %d: no limit" % year)

    def cost(one):
        return round(sum(line[3] * line[6] for line in one["lines"]) / 100)
    print("Points of a seat and the formations\n\n%-6s %6s %7s %6s %8s %6s" % ("year", "seat", "median", "fit", "too dear", "pairs"))
    for year in [y for y in YEARS if y in points]:
        own = [one for one in battalions if one["id"] and year in one["years"]]
        pairs = [(cost(a), cost(a) + cost(b)) for a in own for b in attached if b["army"] == a["army"] and year in b["years"]
                 and (not a["roads"] or not b["roads"] or set(a["roads"]) & set(b["roads"]))]
        if own:
            print("%-6d %6d %7d %6d %8d %5d%%" % (
                year, points[year], round(statistics.median(map(cost, own))), sum(cost(o) <= points[year] for o in own),
                sum(cost(o) > points[year] for o in own),
                100 * sum(both <= points[year] for _, both in pairs) / max(1, len(pairs))))
        for side in ("axis", "allies"):
            costs = sorted(cost(one) for one in own if atlas.sides.get(one["army"]) == side)
            if len(costs) > 2 and costs[-1] + sum(costs[:2]) > 3 * points[year]:
                note("%d: a formation of %d points is too dear for three players together" % (year, costs[-1]))
    print()


def check_offered(atlas, battalions, attached, sections):
    """Every formation, company and section is offered in at least one sector of one operation (2026-12-31: 8 companies and 4
    sections of the army eng stood on a road that has no eng in their year, and nobody could ever choose them)."""
    fields = [(road, sector) for road in atlas.roads for sector in road["sectors"]]

    def stands(one, road, sector, in_sector=False):
        """ForceBook's rules: the army fights on the road in the year, the block has the year and the road. Only the {sectors} of
        a section leave a sector out; those of the others only sort the page."""
        return (one["army"] in road["armies"] and fights_there(road, one["army"], sector["year"]) and
                sector["year"] in one["years"] and (not one["roads"] or road["id"] in one["roads"]) and
                (not in_sector or not one["sectors"] or sector["id"] in one["sectors"]))

    led = [(road, sector, one) for road, sector in fields for one in battalions if one["id"] and stands(one, road, sector)]
    for one in battalions:
        if one["id"] and not any(each is one for _, _, each in led):
            problem("%s: %s: no sector offers this formation: no road has its army in its years" % (one["where"], one["id"]))
    for kind, blocks in (("company", attached), ("section", sections)):
        for one in blocks:
            # A company or section needs a formation that it can go with.
            if kind == "section" and not one["roads"] and not one["sectors"] and not any(
                    one["army"] in road["armies"] and fights_there(road, one["army"], sector["year"]) and sector["year"] in one["years"]
                    for road, sector in fields):
                # Engineers, mine layers and trench diggers stand ready for every army and year (logistics.py), for a road to come.
                note("%s: %s: no road has the army %s in %s: the section waits for such a road" %
                     (one["where"], one["id"], one["army"], " ".join(str(y) for y in one["years"])))
                continue
            if not any(stands(one, road, sector, kind == "section") and each["army"] == one["army"] and
                       each["id"] not in one.get("without", ()) and (not one.get("only") or each["id"] in one["only"])
                       for road, sector, each in led):
                problem("%s: %s: no sector offers this %s: no road has its army, its years and a formation for it" %
                        (one["where"], one["id"], kind))


def check_choice(atlas, battalions, attached):
    """What a player finds on each sector: formations and companies of each army."""
    print("What each sector offers: formations/attached companies\n")
    for road in atlas.roads:
        for sector in road["sectors"]:
            row = []
            for army in road["armies"]:
                if not fights_there(road, army, sector["year"]):
                    continue
                there = [sum(bool(one["id"]) and one["army"] == army and sector["year"] in one["years"] and
                             (not one["roads"] or road["id"] in one["roads"]) for one in blocks) for blocks in (battalions, attached)]
                row.append("%s %d/%d" % (army, *there))
                if there[0] and not there[1]:
                    note("%s/%s: %s has formations and no attached company" % (road["id"], sector["id"], army))
            print("  %-22s %4d  %s" % (road["id"] + "/" + sector["id"], sector["year"], ", ".join(row)))
    print()


def check_languages(folder, name, keys):
    """The texts for one language (as64/<language>/<key>, which AS64 looks for first): no key that English lacks."""
    path = os.path.join(folder, "as64", "localization", "as64")
    if not os.path.isdir(path):
        path = os.path.join(folder, "localization", "as64")
    found = sorted(os.listdir(path)) if os.path.isdir(path) else []
    files = [name] + [name + "_pacific"] * any(each.startswith(name + "_pacific") for each in found)
    for name, language in itertools.product(files, LANGUAGES if any(each.endswith(".lng") for each in found) else []):
        if "%s_%s.lng" % (name, language) not in found:
            problem("no %s_%s.lng: %s players read English names" % (name, language, language.capitalize()))
    for name in found:
        if name.startswith(files[0] + "_cards"):
            continue    # check_card_languages
        if name.startswith("#robz_assault_"):
            continue    # names of a soldier and two items of every mode: their English texts stand in localization/desc
        own = text_keys(folder, "as64/" + name) if name.endswith(".lng") else {}
        for key in own:
            language, _, rest = key.partition("/")
            if rest not in keys:
                problem("%s: %s is no key of the English file" % (name, key))
            if name.endswith(".lng") and not name.endswith("_%s.lng" % language):
                problem("%s: %s is another language" % (name, key))


def check_card_languages(folder, name):
    """The names of the mode's own cards in the other languages: the same cards in each of them, and all in the English files."""
    english = dict(text_keys(folder, name + ".lng") or {}, **(text_keys(folder, name + "_pacific.lng") or {}))
    found = {language: text_keys(folder, "as64/%s_%s.lng" % (name, language)) for language in LANGUAGES}
    if not any(keys is not None for keys in found.values()):
        return
    every = {key.partition("/")[2] for keys in found.values() for key in keys or ()}
    for key in sorted(every - set(english)):
        problem("%s: %s is no key of the English files" % (name, key))
    for language, keys in found.items():
        if keys is None:
            problem("no %s_%s.lng: the other languages have one" % (name, language))
            continue
        for key in sorted(every - {key.partition("/")[2] for key in keys if key.startswith(language + "/")}):
            problem("%s_%s.lng: no name for %s" % (name, language, key))


def check_texts(folder, name, atlas, battalions):
    keys = text_keys(folder, name)
    if keys is None:
        problem("no localization/%s" % name)
        return {}
    more = text_keys(folder, name.replace(".lng", "_pacific.lng")) if atlas.extra else {}
    if more is None:
        problem("no localization/%s" % name.replace(".lng", "_pacific.lng"))
    for key in set(keys) & set(more or ()):
        problem("%s stands in both English files" % key)
    keys.update(more or {})
    for key, value in (text_keys(folder, "#robz_reinforcements.lng") or {}).items():
        if key in keys:
            problem("Duplicate reinforcement key " + key)
        keys[key] = value
    wanted = [b[field] for b in battalions for field in ("title", "unit", "table")]
    for road in atlas.roads:
        wanted += [road["title"]] + [s["title"] for s in road["sectors"]]
        wanted += [name for s in road["sectors"] for name in s["names"].values()]
    for entry in atlas.maps.values():
        wanted += [entry["title"]] + list(entry["flags"].values())
    for key in dict.fromkeys(wanted):
        if "/" in key and key not in keys:
            if key.startswith("mp/"):
                problem("no text for %s" % key)
    return keys


# --- The other jobs --------------------------------------------------------------------------------------------------

LINE = re.compile(r'^(\s*\{\w+ ")([^"]+)(" \d+ \d+) \d+ (\d+)((?: attached)?\}.*)$')


def fix(mod, atlas, lists, name):
    """Writes the cards' men and prices into a file of battalions, of sections or of supply units."""
    path = overlaid(os.path.join(lists, "set", "multiplayer", "conquest", name))
    if not os.path.isfile(path):
        return
    lines, changed = open(path, encoding="utf-8", newline="").read().split("\n"), 0
    army = shop = None
    passed = False      # inside a (mod ...) that is not read: its lines have the figures of another version
    for i, line in enumerate(lines):
        block = re.match(r'\s*\(mod (not )?"([^"]+)"', line)
        if block:
            passed = bool(block.group(1)) == (block.group(2) in ACTIVE_MODS)
        elif line.strip() == ")":
            passed = False
        if passed:
            continue
        row = LINE.match(line)
        head = None if row else re.match(r'\s*\{(?:battalion|supply|(?:attached|section) "[^"]*") "([^"]+)"', line)
        army = head.group(1) if head else army
        years = re.search(r"\{years (\d+)", line)
        if years:
            shop = mod.shop(atlas.presets[int(years.group(1))], atlas.sides)
        if row and shop:
            card, _ = shop.find(army, row.group(2))
            if card:
                new = "%s%s%s %d %d%s" % (row.group(1), row.group(2), row.group(3), max(card.men, 1),
                                           int(row.group(4)) if card.is_special() else card.price, row.group(5))
                changed += new != line
                lines[i] = new
    if changed:
        with open(path, "w", encoding="utf-8", newline="") as f:
            f.write("\n".join(lines))
    print("%s: %d lines changed\n" % (name, changed))


def list_cards(mod, atlas, army, year):
    shop = mod.shop(atlas.presets[year], atlas.sides)
    print("%-42s %5s %4s %-7s %s" % ("card", "price", "men", "button", "note"))
    rows = [c for c in shop.cards.values() if c.fields.get("button") and army in c.tags and shop.sells(c)]
    for card in sorted(rows, key=lambda c: (c.fields["button"], c.price)):
        notes = ["hero"] if card.is_special() else []
        notes += ["turn %d of its button" % card.place] if card.place > 1 else []
        notes += ["air drop"] if card.is_airdrop() else []
        notes += ["at most %d" % shop.limit(card)] if shop.limit(card) is not None else []
        print("%-42s %5d %4d %-7s %s" % (card.name, card.price, card.men, card.fields["button"], ", ".join(notes)))


def write_server_atlas(path, atlas, keys):
    def text(key):
        return "".join("%%%02X" % b if b <= 32 or b in b"%=" or b >= 127 else chr(b)
                       for b in keys.get(key, key).encode("utf-8"))
    out = ["atlas 1"]
    for road in atlas.main_roads:
        out.append("road id=%s title=%s" % (road["id"], text(road["title"])))
        for sector in road["sectors"]:
            out.append("sector id=%s title=%s year=%d x=%d y=%d" % (
                sector["id"], text(sector["title"]), sector["year"],
                round(sector["at"][0] * 10000), round(sector["at"][1] * 10000)))
            # The first set, and the others that seat a front day's battles.
            sets = [maps for i, (_, maps) in enumerate(map_sets(sector))
                    if not i or i in sets_for([set_seats(atlas, m) for _, m in map_sets(sector)], FRONT_SEATS)]
            for i, name in enumerate(name for maps in sets for name in maps):
                out.append("place n=%d map=%s title=%s home=%s seats=%d" %
                           (i, text(name), text(sector["names"].get(name, atlas.maps[name]["title"])), ("axis", "none", "allies")[i % 3],
                            atlas.maps[name]["seats"]))
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out) + "\n")


def old_limits(lists, atlas):
    """The lists as an AS64 without "as64_long_lists" reads them: no block above its limits."""
    ACTIVE_MODS.discard("as64_long_lists")
    try:
        battalions, attached = read_battalions(lists, atlas.extra)
        for kind, blocks, most in (("formation", battalions, OLD_LINES), ("company", attached, OLD_ATTACHED_LINES),
                                   ("section", read_sections(lists), OLD_SECTION_LINES), ("supply list", read_supplies(lists), OLD_SUPPLY_LINES)):
            for one in blocks:
                units = sum(line[3] for line in one["lines"])
                if len(one["lines"]) > most or kind == "section" and units > OLD_SECTION_UNITS:
                    problem('%s: a %s of %d lines and %d units outside (mod "as64_long_lists" ...): AS64 1.3.5 and older refuse the lists' %
                            (one["where"], kind, len(one["lines"]), units))
    finally:
        ACTIVE_MODS.add("as64_long_lists")


def without_tunnels(args, lists, atlas):
    """The same lists as an AS64 without "as64_tunnels" reads them: the men and prices of every line against its card there."""
    ACTIVE_MODS.discard("as64_tunnels")
    try:
        mod, before, told = Mod(args.mod, args.maps), len(problems), len(notes)
        battalions, attached = read_battalions(lists, atlas.extra)
        for one in battalions + attached + read_sections(lists):
            check_force(mod, atlas, one, one["where"], None)
        problems[before:] = ['without "as64_tunnels": ' + text for text in problems[before:] if text not in problems[:before]]
        del notes[told:]
    finally:
        ACTIVE_MODS.add("as64_tunnels")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("mod")
    parser.add_argument("--maps")
    parser.add_argument("--lists")
    parser.add_argument("--fix", action="store_true")
    parser.add_argument("--cards", nargs=2, metavar=("ARMY", "YEAR"))
    parser.add_argument("--server-atlas", metavar="FILE")
    parser.add_argument("--designer", action="store_true")
    parser.add_argument("--offer", nargs=2, metavar=("FORMATION", "YEAR"))
    args = parser.parse_args()
    mod = Mod(args.mod, args.maps)
    lists = os.path.join(args.lists or args.mod, "resource")
    atlas = Atlas(lists)
    if args.cards:
        list_cards(mod, atlas, args.cards[0], int(args.cards[1]))
        return 0
    if args.fix:
        for name in ("battalions.set",) + (EXTRA[1:] if atlas.extra else ()) + ("sections.set", SUPPLY_SECTIONS, "supply.set"):
            fix(mod, atlas, lists, name)
    points = {}
    battalions, attached = read_battalions(lists, atlas.extra, points)
    if args.designer or args.offer:
        import designer     # it imports this file
        if args.offer:
            designer.Report(mod, atlas, battalions, attached, lists).offer(args.offer[0], int(args.offer[1]))
        else:
            designer.check(mod, atlas, battalions, attached, lists)
        return finish()
    sections = read_sections(lists)
    print_battalions(atlas, check_battalions(mod, atlas, battalions))
    check_attached(mod, atlas, attached, battalions)
    check_sections(mod, atlas, sections)
    supplies = read_supplies(lists)
    old_limits(lists, atlas)
    without_tunnels(args, lists, atlas)
    check_supplies(mod, atlas, supplies, battalions)
    check_breeds(mod)
    check_pictures(mod, battalions + attached + sections + (supplies or []))
    check_points(atlas, points, battalions, attached)
    check_choice(atlas, battalions, attached)
    check_offered(atlas, battalions, attached, sections)
    check_atlas(mod, atlas)
    check_maps(mod, atlas)
    keys = check_texts(args.lists or mod.folder, "#robz_conquest.lng", atlas, battalions + attached + sections)
    check_languages(args.lists or mod.folder, "#robz_conquest", keys)
    check_card_languages(args.lists or mod.folder, "#robz_conquest_cards")
    if args.server_atlas:
        write_server_atlas(args.server_atlas, atlas, keys)
    return finish()


def finish():
    for text in notes:
        print("NOTE     " + text)
    for text in problems:
        print("PROBLEM  " + text)
    print("%d problems" % len(problems) if problems else "All correct.")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.modules["check_conquest_data"] = sys.modules["__main__"]     # designer.py adds its problems to this list
    sys.exit(main())
