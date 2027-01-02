#!/usr/bin/env python3
"""The custom units of AS64's Conquest (designer.set), outside the game: reads the mod's soldiers, things and squads as
src/game/conquest/DesignerLists.cpp does, and works out prices and limits as Designer.cpp does. check_conquest_data.py --designer
and make_designer.py use it. Standard library only.

The same file is in the RobZ repository (tests/conquest/) and in AS64's (tests/conquest/): change both.

Money is in hundredths, of MP and of CP, as in Designer.h.
"""
import collections
import difflib
import functools
import math
import os
import re
import statistics

import check_conquest_data as C

GROUPS = ("none", "ammo", "at_mine", "ap_mine", "launcher", "smoke", "charge", "anti_tank", "grenade", "medical", "tool")
# Designer.h, DESIGN_KEYS: the name in the file, the default, the ends.
NUMBERS = {"designs": (4, 1, 8), "units": (3, 1, 20), "command_designs": (2, 1, 8), "line_percent": (50, 1, 100),
           "back_percent": (50, 0, 100), "most_price": (150, 100, 1000), "men_less": (3, 0, 16), "men_more": (1, 0, 8),
           "type_more": (3, 0, 10), "rounds_price": (100, 0, 1000), "equipment_cp": (30, 0, 1000)}


class Group:
    """Designer.h, GroupRule: hundredths of MP for `pieces`; the most of one man (0: as he has room); the squad's card and so many
    more (None: no limit)."""
    def __init__(self, price, pieces, man, squad):
        self.price, self.pieces, self.man, self.squad = price, pieces, man, squad


def default_groups():
    """Designer.cpp, defaultGroupRules."""
    return {"none": Group(0, 1, 0, None), "ammo": Group(100, 1, 0, None), "at_mine": Group(400, 1, 2, 4),
            "ap_mine": Group(100, 1, 4, 8), "launcher": Group(600, 1, 0, None), "smoke": Group(200, 1, 2, 3),
            "charge": Group(400, 1, 2, 4), "anti_tank": Group(400, 1, 2, 4), "grenade": Group(200, 1, 4, 6),
            "medical": Group(100, 5, 10, None), "tool": Group(100, 1, 1, None)}


# --- Weapons and things -----------------------------------------------------------------------------------------------

def plain(path):
    with open(path, "rb") as f:
        return re.sub(r";[^\r\n]*", "", f.read().decode("latin-1"))


class Stuff:
    """A file of set/stuff with the file that it is made from: only what the custom units ask."""
    def __init__(self, words, text, base):
        self.words, self.name = words, " ".join(words)
        extra = list(base.extra) if base else []
        for tags in re.findall(r'\{\s*tag\s+((?:"[^"]*"\s*)+)', text, re.I):
            for word in tags.lower().replace('"', " ").split():
                if word == "clear":
                    extra = []
                elif word.startswith("-"):
                    extra = [each for each in extra if each != word[1:]]
                else:
                    extra.append(word.lstrip("+"))
        self.extra, self.tags = extra, frozenset(words) | frozenset(extra)
        self.filling, self.magazine = (base.filling, base.magazine) if base else ((), 0)
        fill = re.search(r'\{\s*filling\s+"([^"]*)"\s*(\d*)', text, re.I)
        if fill:
            self.filling, self.magazine = tuple(fill[1].lower().split()), int(fill[2] or 1)
        self.size, self.weight = (base.size, base.weight) if base else ((1, 1), 1.0)
        box = re.search(r"\{\s*inventory\b(.*)", text, re.I | re.S)
        size = box and re.search(r"\{\s*size\s+([\d.]+)\s+([\d.]+)", box[1], re.I)
        weight = box and re.search(r"\{\s*weight\s+([\d.]+)", box[1], re.I)
        self.size = (int(float(size[1])), int(float(size[2]))) if size else self.size
        self.weight = float(weight[1]) if weight else self.weight
        self.is_thrown = bool(re.search(r"\{\s*throw\b", text, re.I)) or bool(base and base.is_thrown)
        self.is_locked = bool(re.search(r"\{\s*ammoLocked\b", text, re.I)) or bool(base and base.is_locked)

    def is_weapon(self):
        return "weapon" in self.tags

    def is_ammo(self):
        return "ammo" in self.tags and not self.is_weapon()

    def takes(self, ammo):
        return bool(self.filling) and set(self.filling) <= ammo.tags

    def group(self):
        """What the tags say, in this order (plan: ammunition, mine, one-shot launcher, smoke, charge and anti-tank, grenade)."""
        tags = self.tags
        if self.is_ammo():
            return "ammo"
        if "mine" in tags:
            return "ap_mine" if "antipersonnel" in tags else "at_mine"
        if self.is_weapon():
            return "launcher" if self.is_locked and "rocketlauncher" in tags else "none"
        if "smoke" in tags or "wp" in tags:
            return "smoke"
        if "dynamite" in tags:
            return "charge"
        if "grenade" in tags:
            if "at_grenade" in tags or "cumulative" in tags:
                return "anti_tank"
            return "grenade" if tags & {"fg", "ic", "molotov"} else "charge" if "big" in tags else "grenade"
        return "none"

    def kind(self):
        """The class of a hand weapon, for the page's tabs and for the search; "" when it is no weapon of the hand."""
        if not self.is_weapon() or tags_any(self, ("mount_only", "visor")):
            return ""
        for name, tags in (("flame", ("flamethrower", "flame_thrower")), ("sniper", ("sniper_rifle", "sniperrifle", "sniper")),
                           ("at", ("rocketlauncher", "ptr", "at_rifle")), ("mg", ("mgun", "hmgun")), ("smg", ("smg",)),
                           ("pistol", ("pistol",))):
            if tags_any(self, tags):
                return name
        return "rifle"

    def is_special(self):
        """UnitKit.cpp, isSpecialWeapon; a launcher for one shot counts by its own group."""
        return self.is_weapon() and self.group() != "launcher" and self.kind() in ("flame", "sniper", "at", "mg") and (
            bool(self.filling) or self.kind() == "flame")


def tags_any(stuff, tags):
    return any(tag in stuff.tags for tag in tags)


class Stuffs:
    """set/stuff of the mod with as64/ over it. What only the original game has is unknown here."""
    def __init__(self, resource):
        files = {}
        for root in (resource, os.path.join(os.path.dirname(resource), "as64", "resource")):
            base = os.path.join(root, "set", "stuff")
            for path, _, names in os.walk(base):
                for name in names:
                    if not name.startswith(".") and not name.lower().endswith((".fsm", ".inc")):
                        file = os.path.join(path, name)
                        files[os.path.relpath(file, base).replace("\\", "/").lower()] = file
        self.files = [(tuple(key.rpartition("/")[2].split(".")), files[key]) for key in sorted(files)]
        self.known, self.unknown = {}, []

    @functools.lru_cache(None)
    def words(self, words, patterns=False):
        wanted = set(words)
        for each, _ in self.files:
            if wanted <= set(each) and (patterns or "pattern" not in each):
                return each
        return None

    def read(self, words):
        if words not in self.known:
            text = plain(next(path for each, path in self.files if each == words))
            parent = re.match(r'\s*\{\s*from\s+"([^"]*)"', text, re.I)
            parent = parent and self.words(tuple(parent[1].lower().split()), True)
            self.known[words] = Stuff(words, text, self.read(parent) if parent and parent != words else None)
        return self.known[words]

    @functools.lru_cache(None)
    def find(self, name):
        """The thing that an item's words name, also when only its tags have them. One without a file in the mod is the original
        game's: then its words are all that is known."""
        words = tuple(name.lower().split())
        found = self.words(words)
        if found:
            return self.read(found)
        for each, _ in self.files:
            if "pattern" not in each and set(words) & set(each) and set(words) <= self.read(each).tags:
                return self.read(each)
        self.unknown.append(name)
        return Stuff(words, "", None)


# --- Soldiers ---------------------------------------------------------------------------------------------------------

class BreedReader(C.Reader):
    """Files that hold macros alone are read once: thousands of soldiers include the same ones."""
    macros = {}

    def open(self, name):
        base = next((s.name for s in reversed(self.stack) if not s.macro), self.root + "/x")
        name = name.replace("\\", "/")
        path = self.root + name if name.startswith("/") else os.path.normpath(os.path.join(os.path.dirname(base), name))
        # A file of as64/ includes one beside it that only the mod itself has.
        path = C.overlaid(path.replace("\\", "/").replace("/as64/resource/", "/resource/"))
        if path in BreedReader.macros:
            self.defines.update(BreedReader.macros[path])
            return
        if not os.path.isfile(path):
            return      # the original game's
        if not path.endswith(".inc"):
            return super().open(name)
        own = BreedReader(self.root)
        own.defines = dict(self.defines)
        C.Reader.open(own, path[path.index("/resource/") + len("/resource"):])
        if [each for each in own.tree() if isinstance(each, C.Block)]:
            return super().open(name)       # not only macros
        BreedReader.macros[path] = own.defines
        self.defines.update(own.defines)


def rounded(centre, spread):
    """UnitKits::ofBreed, kitRangeOf: what everybody has, and so many more or less by chance."""
    return (int(centre + 0.5) if centre > 0 else 0), math.ceil(abs(spread))


def expected(centre, spread):
    """The mean of Human::eBreed::GiveItems: a number between the two ends, rounded, never below 0."""
    if not spread:
        return max(0, int(centre + 0.5))
    spread, total = abs(spread), 0.0
    for count in range(1, int(centre + spread + 1.5)):
        low, high = max(count - 0.5, centre - spread), min(count + 0.5, centre + spread)
        total += count * max(0.0, high - low) / (2 * spread)
    return total


class Breed:
    def __init__(self, name, stuffs, resource):
        self.name, self.perks, self.kit, self.hands, self.tags = name, {}, [], 0, []
        reader = BreedReader(resource)
        C.Reader.open(reader, "/set/breed/%s.set" % name)
        for block in [b for b in reader.tree() if isinstance(b, C.Block)]:
            for part in block.blocks:
                key = part.name.lower()
                if key == "perks":
                    self.perks = {p.name.lower(): (p.values or ["1"])[0].lower() for p in part.blocks}
                elif key == "tags":
                    self.tags = " ".join(part.values).lower().split()
                elif key == "inventory":
                    self.items(part, stuffs)

    def items(self, block, stuffs):
        for part in block.blocks:
            key = part.name.lower()
            if key == "in_hands":
                self.hands = int(float(part.values[0]))
            if key != "item":
                continue
            words, rest = [], list(part.tokens)
            while rest and rest[0][0] == "str":
                words.append(rest.pop(0)[1])
            thing = stuffs.find(" ".join(words))
            numbers = []
            while rest and rest[0][0] in ("num", "op"):
                sign = -1 if rest[0] == ("op", "-") and rest.pop(0) else 1
                numbers.append(sign * float(rest.pop(0)[1]))
            load, loaded = None, 0
            if rest and rest[0][1].lower() == "filled":
                load, loaded = stuffs.find(" ".join(thing.filling)) if thing.filling else None, thing.magazine
            elif len(rest) > 2 and rest[0][1].lower() == "filling":
                load, loaded = stuffs.find(rest[1][1]), int(float(rest[2][1]))
            centre, spread = (numbers + [1, 0][len(numbers):])[:2] if len(numbers) < 2 else numbers[:2]
            self.kit.append((thing, centre, spread, load, loaded))

    def things(self):
        """[name: (count, spread, mean)]: each thing once, loaded rounds with the loose ones."""
        found = {}
        for thing, centre, spread, load, loaded in self.kit:
            count, more = rounded(centre, spread)
            rows = [(thing.name, count, more, expected(centre, spread))]
            if load:
                rows.append((load.name, loaded * count, loaded * more, loaded * expected(centre, spread)))
            for name, count, more, mean in rows:
                if not count and not more:
                    continue
                old = found.get(name, (0, 0, 0.0))
                found[name] = (old[0] + count, old[1] + more, old[2] + mean)
        return found

    def weapon(self):
        """In his hands."""
        if 0 <= self.hands < len(self.kit) and self.kit[self.hands][0].is_weapon():
            return self.kit[self.hands][0]
        return next((each[0] for each in self.kit if each[0].is_weapon()), None)

    def special(self):
        """The special weapon that he has, in his hands or not; None: he has none."""
        mine = [each[0] for each in self.kit if each[0].is_special() and rounded(each[1], each[2])[0] > 0]
        return next((each for each in mine if each is self.weapon()), mine[0] if mine else None)

    def skill(self, weapon):
        """SquadCard.cpp, skillWith: the level of the weapon's perk."""
        names = {"at": ("rocketlauncher", "at_rifle", "ptr", "rifle"), "mg": ("mgun",), "smg": ("smg",), "pistol": ("pistol",),
                 "flame": ("rocketlauncher", "rifle")}.get(weapon.kind(), ("rifle",)) if weapon else ()
        for name in [n for n in self.perks if weapon and n in weapon.tags] + list(names):
            level = re.search(r"(\d+)$", self.perks.get(name, ""))
            if level:
                return int(level[1])
        return 0


# --- What a formation offers ------------------------------------------------------------------------------------------

ROLES = ("rifle", "assault", "engineer", "machine_gun", "at_infantry")      # the squads and teams that can be changed
FLOOR_KINDS = ("flame", "at", "mg")


class Soldier:
    """One man of a card: DesignerLists.cpp, CatalogueMaker::soldierOf."""
    def __init__(self, card, slot, breed, price, role, lists):
        self.card, self.slot, self.breed, self.role, self.leader = card, slot, breed, role, slot == 0
        row, own = lists.shop.cards.get(breed.name), lists.rules.soldiers.get(breed.name, {})
        self.price = own["price"] if own.get("price") is not None else round(price)
        self.cp = round(row.number("cp", 0) * 100) if row else 0
        self.weapon = breed.weapon()
        self.skill = breed.skill(self.weapon)
        special = self.weapon if self.weapon and self.weapon.is_special() and self.weapon.kind() != "sniper" else None
        self.special = special or (own.get("special") and (breed.special() or self.weapon)) or None
        self.things, self.launchers = {}, 0        # the mean number of each thing that counts, without weapons and rounds
        for name, (_, _, mean) in breed.things().items():
            group = lists.rules.group(name)
            # What is never on offer counts only where the file names it: he who has it cannot be made from another one.
            if group not in ("none", "ammo", "medical") or group == "none" and name in lists.rules.things:
                self.things[name] = mean
                self.launchers += mean if group == "launcher" else 0
        # A second weapon that nobody can buy: the PIAT of a man who has his rifle in his hands.
        self.second = {each[0].name for each in breed.kit if each[0].is_weapon() and each[0] is not self.weapon and
                       each[0].kind() not in ("", "pistol") and each[0].group() != "launcher" and rounded(each[1], each[2])[0] > 0}
        self.type = lists.type_of(self)

    def text(self):
        return "%s (%s%s, %.1f MP)" % (self.breed.name, self.weapon.name if self.weapon else "-", " %d" % self.skill, self.price / 100)


class Squad:
    """A card of men on foot. `why`: it cannot be changed."""
    def __init__(self, card, role, men, why=""):
        self.card, self.role, self.men, self.why = card, role, men, why
        self.price, self.cp = card.price, sum(man.cp for man in men)
        self.special = sum(bool(man.special) for man in men)


FILES = ("designer_lists.set", "designer.set")      # what a person wrote counts more than what a tool wrote
SPECIAL = {"more_mp": (0, 1000), "more_cp": (0, 1000), "most": (0, 16)}
CAPTURED = {"price_percent": (0, 1000), "field_percent": (0, 100), "new": (0, 9999), "most": (0, 9999), "squad": (0, 16)}
THING = {"price": (0, 9999), "pieces": (1, 1000), "man": (0, 1000), "squad_more": (-1, 1000)}


def place(block):
    file, _, line = block.where.rpartition(":")
    return "%s, line %s" % (file, line)


class Rules:
    """designer.set, with the defaults for what is not there. A wrong key or number is a problem, as in the game: then the custom
    units are off. A name that the mod does not have only passes over its line."""
    def __init__(self, stuffs):
        self.stuffs, self.groups = stuffs, default_groups()
        self.numbers = {key: value[0] for key, value in NUMBERS.items()}
        self.special = {"more_mp": 5, "more_cp": 20, "most": 0}
        self.captured = {"price_percent": 50, "field_percent": 100, "new": 0, "most": 0, "squad": 0}
        self.things, self.families, self.roles = {}, [], ROLES
        self.no_men, self.no_cards, self.no_items, self.men, self.items, self.soldiers = {}, {}, {}, [], [], {}
        self.is_there, self.group_cache = False, {}

    # ---- what the file says

    def read(self, resource):
        for file in FILES:
            if os.path.isfile(C.overlaid(resource + C.LISTS + file)):
                self.is_there = self.is_there or file == "designer.set"
                try:
                    blocks = C.read(resource, C.LISTS + file)
                except ValueError as error:
                    C.problem(str(error))
                    continue
                if len(blocks) != 1 or blocks[0].name != "conquest":
                    C.problem("%s: the file is one block {conquest ...}" % file)
                for block in blocks[0].blocks if blocks else ():
                    self.block(block, file)
        return self

    def number(self, block, ends, what, decimals=False):
        """One number of a key; None when it is wrong."""
        low, high = ends
        if [token[0] for token in block.tokens] != ["num"]:
            C.problem("%s: {%s} needs one number" % (place(block), block.name))
            return None
        value = float(block.values[0])
        if value != int(value) and not decimals:
            C.problem("%s: {%s %s} must be a whole number" % (place(block), block.name, block.values[0]))
            return None
        if not low <= value <= high:
            C.problem("%s: {%s %s} must be from %d to %d." % (place(block), block.name, block.values[0], low, high))
            return None
        return value if decimals else int(value)

    def unknown(self, block, where, known):
        C.problem("%s: unknown key '%s' in %s. Known: %s. Custom units are off" % (place(block), block.name, where, ", ".join(known)))

    def keys(self, block, table, target, where, decimals=()):
        seen = set()
        for part in block.blocks:
            if part.name not in table:
                self.unknown(part, where, table)
            elif part.name in seen:
                C.problem("%s: '%s' is there twice" % (place(part), part.name))
            else:
                seen.add(part.name)
                value = self.number(part, table[part.name], where, part.name in decimals)
                if value is not None:
                    target[part.name] = value

    def block(self, block, file):
        name, values = block.name, block.values
        if name == "numbers":
            self.keys(block, {key: value[1:] for key, value in NUMBERS.items()}, self.numbers, "{numbers}")
        elif name == "special":
            self.keys(block, SPECIAL, self.special, "{special}")
        elif name == "captured_stock":
            if [part.name for part in block.blocks] == ["off"] or values == ["off"]:
                self.captured = None
            else:
                self.keys(block, CAPTURED, self.captured, "{captured_stock}")
        elif name == "equipment":
            for part in block.blocks:
                self.equipment(part)
        elif name == "roles":
            for role in values:
                if role not in ROLES:
                    C.problem("%s: the units of the role '%s' cannot be changed. Possible: %s" % (place(block), role, ", ".join(ROLES)))
            self.roles = tuple(role for role in values if role in ROLES)
        elif name == "same_weapon":
            if len(values) < 2:
                C.problem("%s: {same_weapon} needs two weapons at least" % place(block))
            self.families.append((block, values))
        elif name in ("no_men", "no_cards"):
            getattr(self, name).update((value.lower(), block) for value in values)
        elif name == "men":
            self.men.append((block, values[:1], [value.lower() for value in values[1:]]))
        elif name == "soldier":
            self.soldier(block)
        elif name in ("training", "load"):
            C.note("%s: {%s} is for a later version of AS64, which passes over it" % (place(block), name))
        else:
            self.unknown(block, file, ("numbers", "equipment", "special", "captured_stock", "same_weapon", "roles", "no_cards", "no_men",
                                       "men", "soldier"))

    def soldier(self, block):
        own = self.soldiers.setdefault((block.values or [""])[0].lower(), {"block": block})
        for part in block.blocks:
            if part.name == "title":
                own["title"] = (part.values or [""])[0]
            elif part.name == "price":
                value = self.number(part, (0, 9999), "{soldier}", True)
                own["price"] = own.get("price") if value is None else round(value * 100)
            elif part.name == "special":
                own["special"] = True
            else:
                self.unknown(part, "{soldier}", ("title", "price", "special"))

    def equipment(self, block):
        name = (block.values or [""])[0].lower()
        if block.name == "group":
            if name not in GROUPS[1:]:
                C.problem("%s: no group '%s'. Known: %s. Custom units are off" % (place(block), name, ", ".join(GROUPS[1:])))
                return
            own, group = {}, self.groups[name]
            self.keys(block, THING, own, '{group "%s"}' % name, ("price",))
            group.price = round(own["price"] * 100) if "price" in own else group.price
            group.pieces, group.man = own.get("pieces", group.pieces), own.get("man", group.man)
            group.squad = None if own.get("squad_more") == -1 else own.get("squad_more", group.squad)
        elif block.name == "item":
            own = {}
            self.keys(type(block)(block.where, [part for part in [("id", "item")] + block.blocks if getattr(part, "name", "") != "group"]),
                      {key: THING[key] for key in ("price", "pieces", "man")}, own, "{item}", ("price",))
            group = block.value("group")
            if group is not None and group not in GROUPS:
                C.problem("%s: no group '%s'. Known: %s. Custom units are off" % (place(block), group, ", ".join(GROUPS)))
                group = None
            if "price" in own:
                own["price"] = round(own["price"] * 100)
            if group:
                own["group"] = group
            thing = self.stuffs.find(name)      # the later line takes the place of the other one
            own["block"] = block
            self.things[thing.name] = own
        elif block.name == "items":
            years = block.get("years")
            self.items.append((block, name, [value.lower() for value in block.values[1:]],
                               [int(float(year)) for year in years.values] if years else []))
        elif block.name == "no_items":
            self.no_items.update((self.stuffs.find(value.lower()).name, block) for value in block.values)
        else:
            self.unknown(block, "{equipment}", ("group", "item", "items", "no_items"))

    # ---- what a thing is

    def group(self, name):
        if name not in self.group_cache:
            own = self.things.get(name, {})
            self.group_cache[name] = own.get("group") or self.stuffs.find(name).group()
        return self.group_cache[name]

    def price(self, name):
        """Hundredths of MP for one piece."""
        own, group = self.things.get(name, {}), self.groups[self.group(name)]
        return own.get("price", group.price) / own.get("pieces", group.pieces)

    def man(self, name):
        own = self.things.get(name, {})
        return own["man"] if "man" in own else self.groups[self.group(name)].man

    def family(self, weapon):
        return next((names for _, names in self.families if weapon in names), (weapon,))


SAME_RATIO = 0.03       # DesignerLists.cpp
SAME_PRICE = 25
FAR_RATIO = (0.5, 10.0)  # a card whose price is further from its men's says nothing of them: UnitLook::priceOf, change both
MAX_MEN = 16


class Lists:
    """The soldiers of a mod in one year, and what each formation offers: DesignerLists.cpp, UnitLook and CatalogueMaker."""
    def __init__(self, mod, shop, rules, year, armies=()):
        self.mod, self.shop, self.rules, self.year, self.armies = mod, shop, rules, year, tuple(armies)
        self.squads, self.types, self.floors = {}, [], None
        ratios = collections.defaultdict(list)
        for card in self.shop.cards.values():
            men = self.members(card) if card.fields.get("button") and card.number("cost", 1) > 0 else None
            total = sum(self.score(name) for name in men) if men else 0
            if total > 0:
                ratios[self.army(card)].append(card.number("cost", 1) / total)
        # MP for one point of a soldier's score, by army: the middle card's.
        self.middles = {army: sorted(each)[(len(each) - 1) // 2] for army, each in ratios.items()}

    def army(self, card):
        return next((army for army in self.armies if army in card.tags), "")

    def score(self, name):
        card = self.shop.cards.get(name)
        return max(0.0, card.number("score", 0)) if card else 0.0

    def type_of(self, man):
        """Soldiers who have all the same are one, whatever they are called."""
        key = (man.weapon and man.weapon.name, man.leader, man.role if man.leader else "", bool(man.special), man.skill, man.cp,
               tuple(sorted(man.breed.things().items())))
        for i, (other, price) in enumerate(self.types):
            if other == key and abs(price - man.price) <= SAME_PRICE:
                return i
        self.types.append((key, man.price))
        return len(self.types) - 1

    @functools.lru_cache(None)
    def breed(self, name):
        try:
            return Breed(name, self.rules.stuffs, self.mod.resource)
        except ValueError:
            return None         # the original game's

    def members(self, card, on_foot=True):
        """The breeds of the card in their order. None: it brings something else too (with on_foot)."""
        men = []
        for part in card.content.split():
            name, _, count = part.strip("()").partition(":")
            if not name and not on_foot:
                continue
            if not name or on_foot and part[0] in "()" or not self.breed(name.lower()):
                if on_foot:
                    return None
                continue
            men += [name.lower()] * int(count or 1)
        return men or None

    def price(self, card, men, name):
        """Hundredths of MP: the men of one card together cost what the card costs, where its own scores say so or nearly."""
        middle = self.middles.get(self.army(card), 0)
        if middle <= 0:
            return card.price * 100 / len(men)      # the mod gives no scores
        usual = 1.0 if abs(middle - 1) <= SAME_RATIO else middle
        total = sum(self.score(each) for each in men)
        ratio = card.price / total if total > 0 else 0
        if not 0.5 <= middle <= 2 or ratio < FAR_RATIO[0] * usual or ratio > FAR_RATIO[1] * usual or abs(ratio - usual) <= SAME_RATIO * usual:
            ratio = usual
        return self.score(name) * ratio * 100

    def squad(self, name, role):
        if (name, role) not in self.squads:
            card = self.shop.cards.get(name)
            self.squads[name, role] = card and self.read(card, role)
        return self.squads[name, role]

    def read(self, card, role):
        names = self.members(card)
        if not names:
            return None
        men = [Soldier(card.name, i, self.breed(name), self.price(card, names, name), role, self) for i, name in enumerate(names)]
        why = ("the role %s" % role if role not in self.rules.roles else "{no_cards}" if card.name in self.rules.no_cards else
               "special points" if card.is_special() else "not for sale" if not card.fields.get("button") else
               "%d men" % len(men) if not 2 <= len(men) <= MAX_MEN else "")
        squad = Squad(card, role, men, why)
        total, middle = sum(self.score(name) for name in names), self.middles.get(self.army(card), 0)
        squad.factor = card.price / total / middle if total and middle else 0
        return squad

    def reason(self, man):
        """Why he is not on offer; empty: he is."""
        return ("the mod's file leaves him out" if man.breed.name in self.rules.no_men else
                "an officer" if "officer" in man.breed.tags else "a radio operator" if "radio" in man.breed.tags else
                "a suicide soldier" if "kamikaze" in man.breed.tags else
                "no main weapon" if not man.weapon or man.weapon.kind() == "pistol" else
                "a sniper" if man.weapon.kind() == "sniper" else
                "no price" if man.price <= 0 and self.middles else "")

    def floor(self, man):
        """The middle price of all soldiers of the year with this special weapon and the nearest skill (makeKinds)."""
        if self.floors is None:
            found = collections.defaultdict(lambda: collections.defaultdict(list))
            for card in self.shop.cards.values():
                names = self.members(card, False) if card.fields.get("button") else None
                on_foot = self.members(card) if names else None
                for name in names or ():
                    weapon = self.breed(name).weapon()
                    if weapon and weapon.is_special():
                        middle = self.middles.get(self.army(card), 0)
                        usual = 1.0 if abs(middle - 1) <= SAME_RATIO else middle
                        price = self.price(card, on_foot, name) if on_foot else self.score(name) * usual * 100
                        found[weapon.name][self.breed(name).skill(weapon)].append(round(price))
            self.floors = {weapon: {skill: sorted(prices)[(len(prices) - 1) // 2] for skill, prices in levels.items()}
                           for weapon, levels in found.items()}
        levels = self.floors.get(man.weapon.name) if man.special else None
        return levels[min(levels, key=lambda skill: (abs(skill - man.skill), skill))] if levels else 0

    def formation(self, lines):
        """(squads, soldiers on offer) of the lines [(role, card)] of a formation and what goes with it."""
        squads, offered = [], {}
        for role, name in lines:
            squad = self.squad(name, role)
            if not squad or squad in squads:
                continue
            squads.append(squad)
            for man in squad.men if role in ROLES and squad.card.fields.get("button") else ():
                if not self.reason(man):
                    offered.setdefault(man.type, man)
        return squads, list(offered.values())


# --- The price (Designer.cpp, priceOf) --------------------------------------------------------------------------------

def whole(hundredths):
    return int(math.floor(abs(hundredths) / 100 + 0.5)) * (1 if hundredths >= 0 else -1)


def rise(count, free, percent, total):
    """Designer.cpp, riseOf."""
    more = max(0, count - free)
    return percent * more * (more + 1) / 2 / 100 * total / count if more else 0


class Price:
    """The lines of "What changes", MP, CP (hundredths), and the MP that count against the most that a design may cost."""
    def __init__(self, lists, squad, men):
        """`men`: [(soldier, things)], the things as numbers; who has those of his kind normally pays nothing for them."""
        rules, numbers = lists.rules, lists.rules.numbers
        before, now = collections.Counter(m.type for m in squad.men), collections.Counter(m.type for m, _ in men)
        kinds = {m.type: m for m in squad.men}
        kinds.update({m.type: m for m, _ in men})
        # A man who comes in has the CP of the squad's ordinary man at least (Designer.cpp, mainSoldier).
        others = [m for m in (squad.men[1:] if len(squad.men) > 1 else squad.men) if not m.special]
        ordinary = max(others, key=lambda m: before[m.type]).cp if others else 0
        self.lines, self.mp, free_mp, least, cp = [("card", 0, squad.price)], squad.price, 0, 0, squad.cp
        for key, man in kinds.items():
            count = now[key] - before[key]
            if not count:
                continue
            line = whole(man.price * count) if count > 0 else -whole(-man.price * count * numbers["back_percent"] / 100)
            self.lines.append((man.text(), count, line))
            self.mp += line
            cp += max(man.cp, ordinary) * count if count > 0 else man.cp * count
            if count > 0:
                free_mp += line if man.special else 0
                least += (max(man.price, lists.floor(man)) - man.price) * count
        normal = one_shot = launchers = special_mp = special_cp = special = 0
        for man, things in men:
            pools = collections.Counter()
            for name in set(things) | set(man.things):
                is_launcher, price = rules.group(name) == "launcher", rules.price(name)
                pools[price, is_launcher] += (things.get(name, 0) - man.things.get(name, 0)) * price
                launchers += things.get(name, 0) if is_launcher else 0
                special_mp += things.get(name, 0) * price if is_launcher else 0
            normal += sum(max(0, money) for (_, is_launcher), money in pools.items() if not is_launcher)
            one_shot += sum(max(0, money) for (_, is_launcher), money in pools.items() if is_launcher)
            if man.special:
                special, special_mp, special_cp = special + 1, special_mp + max(man.price, lists.floor(man)), special_cp + man.cp
        things, special = whole(normal + one_shot), special + math.ceil(launchers - 0.001)
        free = squad.special + math.ceil(sum(man.launchers for man in squad.men) - 0.001) + 1
        more = whole(rise(special, free, rules.special["more_mp"], special_mp))
        for name, line in (("things", things), ("more special weapons", more), ("the lowest price", whole(least))):
            if line:
                self.lines.append((name, 0, line))
                self.mp += line
        free_mp += things - whole(normal) + more + whole(least)
        cp = max(cp, squad.cp * len(men) / len(squad.men)) + rise(special, free, rules.special["more_cp"], special_cp)
        self.cp = cp + things // 10 * numbers["equipment_cp"]
        self.limited, self.most = self.mp - free_mp, squad.price * numbers["most_price"] // 100


# --- The search for designs that are too good -------------------------------------------------------------------------

def assign(costs):
    """The cheapest way to give each row a column of its own (Hungarian method; not more rows than columns)."""
    rows, columns = len(costs), len(costs[0])
    u, v, owner, way = [0.0] * (rows + 1), [0.0] * (columns + 1), [0] * (columns + 1), [0] * (columns + 1)
    for row in range(1, rows + 1):
        owner[0], at = row, 0
        least, used = [math.inf] * (columns + 1), [False] * (columns + 1)
        while owner[at]:
            used[at], i, delta, to = True, owner[at], math.inf, 0
            for j in range(1, columns + 1):
                if not used[j]:
                    now = costs[i - 1][j - 1] - u[i] - v[j]
                    if now < least[j]:
                        least[j], way[j] = now, at
                    if least[j] < delta:
                        delta, to = least[j], j
            for j in range(columns + 1):
                if used[j]:
                    u[owner[j]] += delta
                    v[j] -= delta
                else:
                    least[j] -= delta
            at = to
        while at:
            owner[at] = owner[way[at]]
            at = way[at]
    found = [0] * rows
    for j in range(1, columns + 1):
        if owner[j]:
            found[owner[j] - 1] = j - 1
    return found


BIG = 1e7


class Search:
    """Looks for a design that has all that a normal card of the formation has, man for man, and costs less."""
    def __init__(self, lists):
        self.lists, self.rules, self.pairs, self.most_of = lists, lists.rules, {}, (None, {})

    def value(self, man):
        return max(self.lists.floor(man), man.price)

    def lacks(self, man, goal):
        """What must be bought so that he is as good as the other one (hundredths of MP, things), or None: he cannot be."""
        for mine, his in ((man.special, goal.special), (man.weapon, goal.weapon)):
            if bool(mine) != bool(his):
                return None
            if his and ((mine is not his and mine.name not in self.rules.family(his.name)) or man.breed.skill(mine) < goal.breed.skill(his)):
                return None
        if not goal.second <= man.second or any(self.rules.group(name) == "none" and name not in man.things for name in goal.things):
            return None     # something that nobody can buy
        things, money = dict(man.things), 0.0
        groups = collections.defaultdict(float)
        for name, count in goal.things.items():
            if self.rules.group(name) == "tool" and name not in man.things:
                things[name] = 1
                money += self.rules.price(name)
            elif self.rules.group(name) not in ("tool", "none"):
                groups[self.rules.group(name)] += count * self.rules.price(name)
        for name, count in man.things.items():
            groups[self.rules.group(name)] -= count * self.rules.price(name)
        for group, lack in groups.items():
            name = max((n for n in goal.things if self.rules.group(n) == group), key=self.rules.price, default=None)
            if name and group not in ("tool", "none") and lack > 0 and lack >= self.rules.price(name) / 2:
                more = math.ceil(lack / self.rules.price(name) - 0.5)
                things[name] = math.floor(things.get(name, 0) + more + 0.5)
                money += (things[name] - man.things.get(name, 0)) * self.rules.price(name)
        return money, things

    def copy(self, base, goal, offered, best, left_out=()):
        """The cheapest men for the goal made from the base card: [(soldier, things)]. None: there are none, or they cost more than
        the goal for sure. `best`: what this formation offers for a man of the goal, kept from call to call. `left_out`: {(place, soldier type)} that the limits do not let in."""
        numbers = self.rules.numbers
        least = min(len(base.men), max(4, len(base.men) - numbers["men_less"]))
        if not least <= len(goal.men) <= min(MAX_MEN, len(base.men) + numbers["men_more"]):
            return None
        half, rows, sure = numbers["back_percent"] / 100, [], 0.0
        for place, want in enumerate(goal.men):
            out = frozenset(kind for at, kind in left_out if at == place)
            key = (id(want), base.role if want.leader else "", out)
            if key not in best:
                found = None
                for man in offered:
                    if man.type in out:
                        continue
                    lack = self.cached(man, want) if man.leader == want.leader and (not man.leader or man.role == base.role) else None
                    cost = self.value(man) + lack[0] if lack else BIG
                    if lack and (found is None or cost < found[0]):
                        found = (cost, man)
                best[key] = found or (BIG, None)
            row = []
            for man in base.men:
                lack = self.cached(man, want) if man.leader == want.leader else None
                row.append(BIG if lack is None else man.price * half + lack[0])
            rows.append((row, best[key]))
            sure += min(min(row), best[key][0])
        if base.price * 100 - half * sum(man.price for man in base.men) + sure > goal.price * 100 - 50:
            return None
        count = len(goal.men)
        chosen = assign([row + [new[0] if k == i else BIG for k in range(count)] for i, (row, new) in enumerate(rows)])
        men = [base.men[j] if j < len(base.men) else rows[i][1][1] for i, j in enumerate(chosen)]
        return [(man, self.cached(man, want)[1]) for man, want in zip(men, goal.men)]

    def cached(self, man, want):
        key = (man.type, want.type)
        if key not in self.pairs:
            self.pairs[key] = self.lacks(man, want)
        return self.pairs[key]

    def fault(self, base, men, squads):
        """The first limit that the design breaks (Designer.cpp, checkMen): the type of a soldier or the name of a group; None: none."""
        numbers, rules = self.rules.numbers, self.rules
        before, now = collections.Counter(m.type for m in base.men), collections.Counter(m.type for m, _ in men)
        main = collections.Counter(m.type for m in base.men[len(base.men) > 1:] if not m.special).most_common(1)
        main = main[0][0] if main else None
        more = 1 if len(base.men) <= 2 else numbers["type_more"]
        for man, _ in men:
            if not man.special and man.type != main and now[man.type] > before[man.type] + more:
                return man.type
        for man, things in men:
            for name, count in things.items():
                own, most = man.things.get(name, 0), rules.man(name)
                if count > own + 0.5 and most and count > most:
                    return "one man"
        have = self.in_groups([(m, m.things) for m in base.men])
        want = self.in_groups(men)
        for group, count in want.items():
            limit = rules.groups[group].squad
            if limit is not None and count > max(have[group] + limit, self.most(squads, group)) + 0.5:
                return group
        return None

    def carried(self, man):
        """The group that the most of his things are of."""
        groups = self.in_groups([man])
        return max(groups, key=groups.get) if groups else ""

    def most(self, squads, group):
        """The most that a normal squad of the formation has."""
        if self.most_of[0] is not squads:
            counts = [self.in_groups([(m, m.things) for m in squad.men]) for squad in squads if squad.role in ROLES]
            self.most_of = squads, {each: max((count[each] for count in counts), default=0) for each in GROUPS}
        return self.most_of[1][group]

    def in_groups(self, men):
        total = collections.Counter()
        for _, things in men:
            for name, count in things.items():
                group = self.rules.group(name)
                total["charge" if group == "anti_tank" else group] += count     # both together
        return total

    def run(self, lines):
        """[(saving in percent, price, goal, base, men)] of a formation, the best design for each normal card."""
        squads, offered = self.lists.formation(lines)
        found, best_men, tried = [], {}, 0
        for goal in squads:
            if goal.role not in self.rules.roles or any(self.lists.reason(m) for m in goal.men):
                continue
            best = None
            for base in squads:
                if base.role not in self.rules.roles or base.why or not base.men:
                    continue
                tried += 1
                men, left_out = self.copy(base, goal, offered, best_men), set()
                while men and len(left_out) < 30:
                    price = Price(self.lists, base, men)
                    fault = self.fault(base, men, squads)
                    if fault is None:
                        break
                    # The last of them gives his place to the next best soldier.
                    place = next((i for i in reversed(range(len(men))) if fault in (men[i][0].type, self.carried(men[i]))
                                  and men[i][0] not in base.men), None)
                    if place is None:
                        men = None
                        break
                    left_out.add((place, men[place][0].type))
                    men = self.copy(base, goal, offered, best_men, left_out)
                if not men or fault is not None or price.limited > price.most or (base is goal and all(m is w for (m, _), w in zip(men, goal.men))):
                    continue
                if best is None or price.mp < best[0].mp:
                    best = (price, base, men)
            if best:
                found.append((100 * (1 - best[0].mp / goal.price), best[0], goal, best[1], best[2]))
        return found, tried


# --- What check_conquest_data.py --designer prints --------------------------------------------------------------------

def likely(name, known):
    """ Did you mean ...? of the nearest name."""
    near = difflib.get_close_matches(name, known, 1, 0.7)
    return ' Did you mean "%s"?' % near[0] if near else ""


class Report:
    def __init__(self, mod, atlas, battalions, attached, resource):
        self.mod, self.atlas, self.battalions, self.attached = mod, atlas, battalions, attached
        self.sections = C.read_sections(resource)
        self.rules = Rules(Stuffs(mod.resource)).read(resource)
        self.years = {}

    def lists(self, year):
        if year not in self.years:
            self.years[year] = Lists(self.mod, self.mod.shop(self.atlas.presets[year], self.atlas.sides), self.rules, year, self.atlas.sides)
        return self.years[year]

    def lines(self, one, year):
        """[(role, card)] of a formation and of all that can go with it: in the mode Battlegroup all companies and sections, but for
        the sections that only one player can have."""
        with_it = [other for other in self.attached if one["id"] not in other["without"] and (not other["only"] or one["id"] in other["only"])]
        with_it += [other for other in self.sections if not other["unique"]]
        blocks = [one] + [other for other in with_it if other["army"] == one["army"] and year in other["years"]]
        return list(dict.fromkeys((line[1], line[2]) for block in blocks for line in block["lines"]))

    def forces(self):
        """Every formation in each of its years: (year, block, [(role, card)])."""
        for year in C.YEARS:
            for one in self.battalions if year in self.atlas.presets else ():
                if one["id"] and year in one["years"]:
                    yield year, one, self.lines(one, year)

    def names(self):
        """Names that the mod does not have: the game passes over their lines."""
        soldiers, cards, things = {}, {}, set()
        for year in {year for one in self.battalions + self.attached for year in one["years"]} & set(self.atlas.presets):
            for card in self.lists(year).shop.cards.values():
                if "breed" not in card.fields:
                    cards.setdefault(card.name, set()).add(year)
                    continue
                soldiers.setdefault(card.name, set()).add(year)
                breed = self.lists(year).breed(card.name)
                things.update(breed.things() if breed else ())
        rules = self.rules

        def missing(block, name, known, what, years=()):
            there = known.get(name) if isinstance(known, dict) else name in known
            if not there:
                C.problem('%s: no unit list has the %s "%s".%s The line is passed over' % (place(block), what, name, likely(name, known)))
        for name, block in rules.no_men.items():
            missing(block, name, soldiers, "soldier")
        for name, block in rules.no_cards.items():
            missing(block, name, cards, "card")
        for name, own in rules.soldiers.items():
            missing(own["block"], name, soldiers, "soldier")
        for block, army, names in rules.men:
            if not army or army[0] not in self.atlas.sides:
                C.problem("%s: {men} needs an army and then soldiers" % place(block))
            for name in names:
                missing(block, name, soldiers, "soldier")
        words = {name: {1} for name in things}
        for name, own in rules.things.items():
            missing(own["block"], name, words, "thing")
        for name, block in rules.no_items.items():
            missing(block, name, words, "thing")
        for block, army, names, _ in rules.items:
            if army not in self.atlas.sides:
                C.problem("%s: {items} needs an army and then things" % place(block))
            for name in names:
                if not any(name.split() and set(name.split()) <= set(words_ ) for words_, _ in rules.stuffs.files):
                    missing(block, rules.stuffs.find(name).name, words, "thing")
        seen = {}
        for block, names in rules.families:
            for name in names:
                missing(block, rules.stuffs.find(name).name, words, "weapon")
                if name in seen:
                    C.problem('%s: "%s" is in {same_weapon} of %s already' % (place(block), name, place(seen[name])))
                seen[name] = block

    def prices(self):
        """Cards whose men count more or less than those of other cards, and soldiers without a price."""
        found = {}
        for year, one, lines in self.forces():
            for role, name in lines:
                squad = self.lists(year).squad(name, role) if role in self.rules.roles else None
                if squad and squad.factor:
                    found.setdefault((one["army"], name), (squad, year))
                elif squad:
                    found.setdefault((one["army"], name), (squad, year))
        scale = {army: statistics.median(squad.factor for (other, _), (squad, _) in found.items() if other == army and squad.factor)
                 for army in {army for army, _ in found} if any(s.factor for (a, _), (s, _) in found.items() if a == army)}
        rows = []
        for (army, name), (squad, year) in found.items():
            if not squad.factor:
                C.note('"%s": none of its men has a price above 0: all of them count the same' % name)
            elif abs(squad.factor / scale[army] - 1) > 0.3:
                rows.append((squad.factor / scale[army], name, squad.price, squad.price / (squad.factor / scale[army]), year))
        rows.sort(reverse=True)
        if len(rows) > 10:
            C.note("%d squads cost 30%% more or less than their men do by the middle of their army. The first ten:" % len(rows))
        for factor, name, price, men, year in rows[:10]:
            C.note('"%s" (%s) costs %d MP, but its men cost %d MP. Its men count %.2f times' % (name, year, price, men, factor))
        return len(found), len(rows)

    def shown(self, squad, offered):
        """DesignerLists.cpp, offeredFor: of several men who differ only by skill the one of this card, else the nearest price."""
        each, own, best = squad.price * 100 / len(squad.men), {man.type for man in squad.men}, {}
        for man in offered:
            if not man.leader or man.role == squad.role:
                key = (man.weapon.name, man.leader, tuple(sorted(man.breed.things().items())))
                rank = (man.type not in own, abs(man.price - each))
                if man.type in own:
                    best[key, man.type] = (rank, man)
                elif key not in best or rank < best[key][0]:
                    best[key] = (rank, man)
        kinds = {key[0] for key in best if isinstance(key[0], tuple)}
        return [man for key, (_, man) in best.items() if key not in kinds]

    def offer(self, ident, year):
        """One formation: each squad, who is on offer for it, who is not and why."""
        one = next((o for o in self.battalions if o["id"] == ident and year in o["years"]), None)
        if not one:
            C.problem("no formation %s in %d" % (ident, year))
            return
        lists = self.lists(year)
        squads, offered = lists.formation(self.lines(one, year))
        print("%s, %d\n" % (ident, year))
        for squad in squads:
            if squad.why:
                print("%s: cannot be changed: %s\n" % (squad.card.name, squad.why))
                continue
            own = collections.Counter(man.type for man in squad.men)
            least = min(len(squad.men), max(4, len(squad.men) - self.rules.numbers["men_less"]))
            print("%s: %d MP, %.1f CP, %d men, %d to %d possible, %d MP at most without special weapons" % (
                squad.card.name, squad.price, squad.cp / 100, len(squad.men), least,
                min(16, len(squad.men) + self.rules.numbers["men_more"]), squad.price * self.rules.numbers["most_price"] // 100))
            for man in sorted(self.shown(squad, offered), key=lambda man: (not man.leader, C.ROLES.index(man.role), man.price)):
                print("   %s%2d  %s%s%s" % ("leader " if man.leader else "       ", own[man.type], man.text(),
                                            ", special" if man.special else "", ", ".join([""] + [
                                                "%g %s" % (round(count, 2), name) for name, count in man.things.items()])))
            for man in {man.type: man for man in squad.men}.values():
                if lists.reason(man):
                    print("   not for other squads: %s: %s" % (man.breed.name, lists.reason(man)))
            print()
        things = sorted({name for man in offered for name in man.breed.things()} - set(self.rules.no_items))
        for group in [each for each in GROUPS[1:] if each != "ammo"]:       # rounds cost what the supply units take for them
            print("%-10s %s" % (group, ", ".join("%s %g MP" % (name, self.rules.price(name) / 100) for name in things
                                                 if self.rules.group(name) == group) or "-"))

    def search(self, percent):
        """Designs that have all that a normal card of their formation has, and cost less."""
        rows, goals, forces, tried = {}, 0, 0, 0
        finders = {}
        for year, one, lines in self.forces():
            finder = finders.setdefault(year, Search(self.lists(year)))
            found, count = finder.run([line for line in lines if line[0] in self.rules.roles])
            forces, goals, tried = forces + 1, goals + len(found), tried + count
            for saving, price, goal, base, _ in found:
                if saving > 0:
                    rows.setdefault((goal.card.name, base.card.name), (saving, year, one["id"], goal, base, price))
        print("Designs that are at least as good as a normal card of their formation, and cheaper\n")
        print("%d formations and years, %d pairs of a normal squad and a card that it could be made from, %d worked out in full\n" % (
            forces, tried, goals))
        shown = 0
        for is_hand, title in ((False, ""), (True, "Cards that cost over half more than their men: a price by hand for what they do")):
            own = [row for row in rows.values() if (row[3].factor > 1.5) == is_hand and row[0] >= percent]
            if own and title:
                print("\n%s (%d; the first five)\n" % (title, len(own)))
            for saving, year, ident, goal, base, price in sorted(own, key=lambda row: -row[0])[:5 if is_hand else None]:
                print("%5.1f%%  %s, %d: %s costs %d MP and %.1f CP. Made from %s: %d MP and %.1f CP" % (
                    saving, ident, year, goal.card.name, goal.price, goal.cp / 100, base.card.name, price.mp, price.cp / 100))
                for text, count, line in price.lines[1:]:
                    print("         %+4d MP  %s%s" % (line, "%+d " % count if count else "", text))
            shown += len(own)
        print()
        print("%s by %d%% or more.\n" % ("None is cheaper" if not shown else "%d are cheaper" % shown, percent))
        return shown


def check(mod, atlas, battalions, attached, resource, percent=3):
    report = Report(mod, atlas, battalions, attached, resource)
    if not report.rules.is_there:
        C.note("no designer.set: custom units are not there")
        return report
    report.names()
    report.prices()
    report.search(percent)
    return report
