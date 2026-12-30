"""Can every weapon be resupplied, and has everything a name?

    python tests/conquest/check_supply_and_names.py "robz realism mod 1.31.0" "<game folder>"

Reads all cards of the nine sides in every year, Conquest cards included, with their crews, guns and kits. Reports:
  - a weapon that no supply unit sold to that side in that year can refill, and a round that has no row there
  - a supply row that is dearer than its source holds, or that names no round
  - a card, soldier, vehicle, weapon, round or item without a text: the game then shows the raw key
The game folder is only read. It gives the base game files that RobZ builds on. The run takes about a minute.

Rules of the game (AS64 source, eStuff.h and eSupplyZoneExtender.cpp):
  - a row feeds a weapon only if the FILE NAME of the round holds all words of the weapon's {filling}. Words of a {tag} do
    not count, so "bazooka" "ap" "cumulative_small" found nothing
  - a soldier is also topped up with every round that his own kit names, up to the kit count, whatever his weapon's
    {filling} says: so the elite Mosin snipers get their special clips back
  - a row whose {value} is above the source's {limit} never gives anything
  - an item without {desc} has the text desc/<ammo|weapon|stuff>/<file name words>
"""
import collections
import functools
import multiprocessing
import os
import re
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.dont_write_bytecode = True
import check_conquest_data as C

if len(sys.argv) < 3:
    sys.exit(__doc__)
MOD, GAME = (os.path.abspath(a).replace("\\", "/") for a in sys.argv[1:3])
ROOTS = [MOD + "/as64/resource", MOD + "/resource"]     # the copy in as64/ is read first
SUPPLY = {"ger": "ger", "ger2": "ger", "ger_ss": "ger", "axis_minor": "axm", "jap": "jap", "usa": "us", "eng": "eng",
          "rus": "rus", "rus_guard": "rus"}

# Not faults. One-shot weapons, equipment, and calls for fire that are paid for once.
NO_SUPPLY = re.compile(r"binocular|panzerfaust|faustpatrone|airstrike|lunge|_melee|melee_|throwable_gun|fuel|goliath|"
                       r"balloon|flare")
# Texts that are empty on purpose.
EMPTY = {"desc/ammo/searchlight", "info/special/besa_stan"}


# --- Reading the mod -------------------------------------------------------------------------------------------------

class Source(C.Source):
    """Macro arguments that stay open count as 1: only names and counts matter here."""
    def __init__(self, text, name, params=None, macro=False):
        super().__init__(text, name, params, macro)
        if macro:
            self.text = re.sub(r"%\w+", "1", self.text)


def number(text):
    try:
        return float(text)
    except ValueError:
        return 1.0


C.Source, C.float = Source, number


class Anything(dict):
    """Every macro is known; one that was not read is empty."""
    def __contains__(self, key):
        return True

    def __missing__(self, key):
        return ""


def raw(path):
    with open(path, "rb") as f:
        return f.read().removeprefix(b"\xef\xbb\xbf").decode("latin-1")


def files_below(folder):
    for path, _, names in os.walk(folder):
        for name in names:
            yield os.path.join(path, name).replace("\\", "/")


def base_game():
    """The base game's files by path in lower case: (archive, name)."""
    found = {}
    for path in files_below(GAME + "/resource"):
        base = os.path.basename(path).lower()
        if not base.endswith(".pak") or base in ("texture.pak", "sound.pak", "map.pak", "music.pak", "interface.pak"):
            continue
        archive = zipfile.ZipFile(path)
        for name in archive.namelist():
            low = "/" + name.lower().replace("\\", "/").lstrip("/")
            if not low.startswith(("/set/", "/properties/", "/entity/")) and "entity" in path.lower():
                low = "/entity" + low
            found[low] = (archive, name)
    return found


VANILLA = base_game()


def vanilla(path):
    archive, name = VANILLA[path]
    return archive.read(name).decode("latin-1").removeprefix("\xef\xbb\xbf")


class Reader(C.Reader):
    """A file with its includes: from as64/, then the root, then the base game."""
    def __init__(self, path):
        super().__init__(ROOTS[1])
        self.defines = Anything()
        self.stack.append(Source(vanilla(path) if path in VANILLA else raw(path), path))

    def open(self, name):
        name = name.replace("\\", "/")
        last = next(s.name for s in reversed(self.stack) if not s.macro)
        if not name.startswith("/"):
            name = os.path.normpath(os.path.join(os.path.dirname(last), name)).replace("\\", "/")
        for root in ROOTS:
            name = name.removeprefix(root)
        for root in ROOTS:
            if os.path.isfile(root + name):
                self.stack.append(Source(raw(root + name), root + name))
                return
        if name.lower() in VANILLA:
            self.stack.append(Source(vanilla(name.lower()), name))


def blocks(items):
    for block in items:
        if isinstance(block, C.Block):
            yield block
            yield from blocks(block.blocks)


# --- Weapons, rounds and items ---------------------------------------------------------------------------------------

def all_stuff():
    """Every weapon, round and item in load order: the words of its file name, and the file."""
    found = {}
    for path in VANILLA:
        if path.startswith("/set/stuff/"):
            found[path[1:]] = path
    for root in reversed(ROOTS):
        for path in files_below(root + "/set/stuff"):
            found[path[len(root) + 1:].lower()] = path
    return [(tuple(os.path.basename(key).split(".")), found[key]) for key in sorted(found)
            if os.path.basename(key) and not os.path.basename(key).startswith(".") and not key.endswith((".fsm", ".inc"))]


STUFF = all_stuff()
PATH = {}
for stuff_words, stuff_path in STUFF:
    PATH.setdefault(stuff_words, stuff_path)


@functools.lru_cache(None)
def body(path):
    return re.sub(r";[^\r\n]*", "", vanilla(path) if path in VANILLA else raw(path))


@functools.lru_cache(None)
def find(words, patterns=False):
    return next((t for t, _ in STUFF if set(words) <= set(t) and (patterns or "pattern" not in t)), None)


@functools.lru_cache(None)
def inherited(stuff, key):
    """The value of a key in a weapon's file, or in the file that it is made from."""
    text = body(PATH[stuff])
    own = re.search(r'\{\s*%s\s+"([^"]*)"' % key, text, re.I)
    if own:
        return own[1]
    parent = re.match(r'\s*\{\s*from\s+"([^"]*)"', text, re.I)
    parent = parent and find(tuple(parent[1].lower().split()), True)
    return inherited(parent, key) if parent and parent != stuff else None


def filling(words):
    stuff = find(tuple(words), True)
    return tuple((inherited(stuff, "filling") or "").lower().split()) if stuff else ()


# --- The supply table ------------------------------------------------------------------------------------------------

Row = collections.namedtuple("Row", "line words round value")


def supply_tables():
    tables, name = {}, None
    with open(ROOTS[1] + "/properties/resupply_generic.inc", encoding="utf-8", errors="replace") as f:
        for number_, line in enumerate(f, 1):
            line = re.sub(r";.*", "", line)
            head = re.match(r'\(define "(\w+)"', line)
            if head:
                name = head[1]
                tables[name] = {"rows": [], "limit": 0}
            row = re.search(r'\{item((?:\s+"[^"]+")+)[^{]*\{max\s+\d+\}(?:\s*\{value\s+(\d+)\})?', line)
            if row:
                words = tuple(" ".join(re.findall(r'"([^"]+)"', row[1])).lower().split())
                tables[name]["rows"].append(Row(number_, words, find(words), int(row[2] or 1)))
            limit = re.search(r"\{limit\s+(\d+)", line)
            if limit:
                tables[name]["limit"] = int(limit[1])
    return tables


# --- What each side buys ---------------------------------------------------------------------------------------------

def shop_of(preset):
    """What the cards of one year bring: {(side, kind, name): {cards}}."""
    found = collections.defaultdict(set)
    mod = C.Mod(MOD, None)
    shop = mod.shop(preset, list(SUPPLY))
    for card in shop.cards.values():
        if not card.fields.get("button") or not (shop.sells(card) or card.is_conquest):
            continue
        for side in SUPPLY:
            if side not in card.tags:
                continue
            for part in re.split(r"[\s()]+", card.content.strip().lower()):
                part = (card.name if part == "*" else part).partition(":")[0]
                if part.startswith("mp/"):
                    found[side, "man", part].add(card.name)
                elif part:
                    found[side, "vehicle", re.sub("^(airborne_spawner_|paradrop_)", "", part)].add(card.name)
    return preset.rpartition("_")[2], dict(found)


def entity_files():
    found = {k.rpartition("/")[2][:-4]: k for k in VANILLA if k.startswith("/entity/") and k.endswith(".def")}
    for root in reversed(ROOTS):
        found.update((os.path.basename(p)[:-4].lower(), p) for p in files_below(root + "/entity")
                     if p.lower().endswith(".def"))
    return found


ENTITIES = entity_files()


def without_counts(values):
    return tuple(" ".join(v for v in values if v != "filled" and not re.fullmatch(r"[-+\d.]+", v)).split())


def load_of(unit):
    """The weapons with the rounds in them, and the items, of a vehicle, gun or soldier. None: there is no such file."""
    kind, name = unit
    if kind == "man":
        path = next((r + "/set/breed/" + name + ".set" for r in ROOTS if os.path.isfile(r + "/set/breed/" + name + ".set")), None)
    else:
        path = ENTITIES.get(name)
    if not path:
        return unit, None
    weapons, items = [], []
    for block in blocks(Reader(path).tree()):
        values = [v.lower() for v in block.values]
        if not values:
            continue
        if block.name.lower() == "weapon" and kind == "vehicle":
            at = values.index("filling") if "filling" in values else len(values)
            weapons.append((tuple(values[0].split()), tuple(values[at + 1].split()) if at + 1 < len(values) else ()))
        elif block.name.lower() == "item":
            words = tuple(values[0].split()) if kind == "man" else without_counts(values)
            stuff = find(words, True)
            if kind == "man" and stuff and "ammo" not in stuff and filling(words):
                weapons.append((words, ()))
            items.append(words)
    return unit, (weapons, items)


@functools.lru_cache(None)
def source_of(name):
    """The supply table of a truck or crate."""
    path = ENTITIES.get(name)
    if not path or path in VANILLA:
        return None
    text = body(path)
    for part in re.findall(r'\(include\s+"([^"/]+)"', text):
        part = os.path.join(os.path.dirname(path), part)
        text += body(part) if os.path.isfile(part) else ""
    table = re.search(r'\("((?:truck|halftrack|box|para)_ammo_\w+|kangaroo_eng)"\)', text)
    return table and table[1]


# --- The checks ------------------------------------------------------------------------------------------------------

def check_supply(bought, loads):
    tables, faults = supply_tables(), []
    for name, table in tables.items():
        for row in table["rows"]:
            if row.round is None:
                faults.append("resupply_generic.inc:%d %s: no round is called %s" % (row.line, name, " ".join(row.words)))
            elif table["limit"] and row.value > table["limit"] and not NO_SUPPLY.search(" ".join(row.words)):
                faults.append("resupply_generic.inc:%d %s: %s costs %d and the source holds %d"
                              % (row.line, name, " ".join(row.words), row.value, table["limit"]))
    near = collections.defaultdict(set)     # the tables of the supply units that a side buys in a year
    for (side, kind, name), years in bought.items():
        table = source_of(name) if kind == "vehicle" else None
        if table and (table == "kangaroo_eng" or re.search("_%s(_|$)" % SUPPLY[side], table)):
            for year in years:
                near[side, year].add(table)

    @functools.lru_cache(None)
    def given(side, year):
        return {row.round for name in near[side, year] for row in tables[name]["rows"]
                if row.round and (row.value <= tables[name]["limit"] or not tables[name]["limit"])}

    missing = collections.defaultdict(lambda: (set(), set()))
    for (side, kind, name), years in bought.items():
        weapons, items = loads[kind, name] or ((), ())
        rounds = [stuff for stuff in map(find, items) if stuff and "ammo" in stuff]
        for weapon, inside in weapons:
            fits = filling(weapon)
            if not fits or NO_SUPPLY.search(" ".join(weapon + fits)):
                continue
            own = [r for r in rounds if set(fits) <= set(r)] + [find(inside)] * bool(inside)
            for each in {r for r in own if r} or {find(fits)} - {None}:
                for year in years:
                    if each not in given(side, year):
                        any_ = any(set(fits) <= set(r) for r in given(side, year))
                        where = missing[side, " ".join(weapon), ".".join(each), any_]
                        where[0].add(year)
                        where[1].add(name)
        # Rounds of a soldier's kit that fit no {filling}, such as the special clips of a sniper. Not the cargo of a truck.
        fillings = [set(fits) for fits in (filling(weapon) for weapon, inside in weapons) if fits]
        for each in set(rounds) if kind == "man" else ():
            if any(fits <= set(each) for fits in fillings) or NO_SUPPLY.search(" ".join(each)):
                continue
            for year in years:
                if each not in given(side, year):
                    where = missing[side, "the kit", ".".join(each), True]
                    where[0].add(year)
                    where[1].add(name)
    for (side, weapon, each, any_), (years, names) in sorted(missing.items()):
        faults.append("%s in %s: no supply unit gives %s for %s%s (%s)" % (
            side, ", ".join(sorted(years)), each, weapon, "" if any_ else ", nor any other round of it",
            ", ".join(sorted(names)[:4])))
    return faults


def all_texts():
    """The English text keys, in lower case, with their texts."""
    archive = zipfile.ZipFile(GAME + "/localization.pak")
    packed = {n.lower().lstrip("/"): n for n in archive.namelist()}
    roots = [MOD + "/as64/localization", MOD + "/localization", GAME + "/as64/plus/localization",
             GAME + "/as64/core/localization"]
    texts = {}

    class Texts(Reader):
        def __init__(self, name):
            C.Reader.__init__(self, "")
            self.defines = Anything()
            self.open(name)

        def open(self, name):
            last = next((s.name for s in reversed(self.stack) if not s.macro), "")
            name = name.replace("\\", "/")
            name = name.lstrip("/") if name.startswith("/") else os.path.normpath(
                os.path.join(os.path.dirname(last), name)).replace("\\", "/")
            name = name.removeprefix("localization/")
            for root in roots:
                if os.path.isfile(root + "/" + name):
                    self.stack.append(Source(raw(root + "/" + name), name))
                    return
            if name.lower() in packed:
                text = archive.read(packed[name.lower()]).decode("latin-1").removeprefix("\xef\xbb\xbf")
                self.stack.append(Source(text, name))

    def keep(block, prefix):
        path = prefix + block.name.lower()
        if block.values:
            texts[path] = block.values[0].encode("latin-1", "replace").decode("utf-8", "replace")
        for each in block.blocks:
            keep(each, path + "/")

    names = {n for n in packed if n.endswith(".lng")}
    for root in roots:
        names.update(p[len(root) + 1:] for p in files_below(root) if p.endswith(".lng"))
    for name in sorted(names):
        if name.startswith("_dropped"):
            continue
        folder, _, base = name.lower().rpartition("/")
        # A file with # holds whole keys; any other file adds its own name in front.
        prefix = (folder + "/" if folder else "") + ("" if base.startswith("#") else base[:-4] + "/")
        for top in Texts(name).tree():
            for block in top.blocks if isinstance(top, C.Block) else ():
                keep(block, prefix)
    return texts


def check_names(bought, loads, texts):
    faults = collections.defaultdict(set)

    def has(*keys):
        return any(k in texts for k in keys)

    def item(words, unit):
        stuff = find(words) or find(words, True)
        if not stuff:
            return      # a bone or a mount, not an item
        text = inherited(stuff, "desc")
        if text is None:
            key = " ".join(w for w in stuff if w not in ("grenade", "pattern", "ammo", "weapon"))
            if not has(*("desc/%s/%s" % (kind, key) for kind in ("ammo", "weapon", "stuff"))):
                faults["no name for the item %s" % ".".join(stuff)].add(unit)
        elif text.lower().startswith("desc/") and not has(text.lower()):
            faults["%s names a text that does not exist: %s" % (".".join(stuff), text)].add(unit)

    for (side, kind, name), years in bought.items():
        if not has("desc/%s/%s" % ("human" if kind == "man" else "entity", name)):
            faults["no name for %s" % name].add(side)
        for card in set().union(*years.values()):
            if not has(*("desc/%s/%s" % (each, card.lower()) for each in ("entity", "squad", "human"))):
                faults["no title for the card %s" % card].add(side)
        weapons, items = loads[kind, name] or ((), ())
        for weapon, inside in weapons:
            item(weapon, name)
            if inside:
                item(inside, name)
        for words in items:
            item(words, name)
    for key, text in texts.items():
        if key.startswith(("desc/", "info/")) and key not in EMPTY and (
                not text.strip() or "\ufffd" in text or re.match("(<[^>]*>)?(desc|info|mp)/", text)):
            faults["odd text of %s: '%s'" % (key, text)].add("localization")
    return ["%s (%s)" % (fault, ", ".join(sorted(where)[:4])) for fault, where in sorted(faults.items())]


def main():
    presets = [p for p in C.Mod(MOD, None).presets if p.startswith("c:custom_120_")]
    bought = collections.defaultdict(dict)
    with multiprocessing.Pool(min(8, os.cpu_count() or 1)) as pool:
        for year, found in pool.imap_unordered(shop_of, presets):
            for unit, cards in found.items():
                bought[unit][year] = cards
        loads = dict(pool.imap_unordered(load_of, sorted({(kind, name) for _, kind, name in bought}), 20))
    faults = check_supply(bought, loads) + check_names(bought, loads, all_texts())
    faults += ["no file for %s" % name for (_, name), load in sorted(loads.items()) if load is None]
    print("%d years, %d units, %d weapons, rounds and items" % (len(presets), len(loads), len(STUFF)))
    for fault in faults:
        print("PROBLEM ", fault)
    print("%d problems." % len(faults) if faults else "All correct.")
    return bool(faults)


if __name__ == "__main__":
    sys.exit(main())
