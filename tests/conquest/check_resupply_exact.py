"""Does every weapon get its ammunition back? Follows the game's own resupply code step by step.

    python tests/conquest/check_resupply_exact.py "robz realism mod 1.31.0" "<game folder>" [--list]

Takes every vehicle, gun and soldier that a side can buy in a year, fires off all ammunition, and lets every supply unit
of that side and year resupply it until nothing more comes. Reports:
  - a weapon that gets nothing back, and a round of the start load that never comes back
  - a weapon that is given a round of another weapon at a higher price than its own rounds
  - a source that charges points although the round finds no room in the inventory
  - a weapon with no round in the inventory while rounds lie there that no weapon of the unit can fire
The game folder is only read. The run takes one to four minutes; run it alone. --list also prints what each unit got.

The rules are those of the AS64 source, function by function (the class or method below has the same name):
  eSupplyZoneExtender.cpp  HoldsResupplyItem (soldiers), IsVehicleSupplied, CountStock, CountItems, TakeSupply, TakeStock
  eInventoryBox.cpp        CountFits, FindPlace, PlanRearrange, Put;  eInventoryLocation.cpp  Find, PutInto
  eStuffs.cpp              FindStuff, ReadStuff;  eActorWeaponry.cpp  GetMainWeapon
Not followed: the distance to the source, moving sources, the ten seconds between two deliveries.
"""
import collections
import functools
import multiprocessing
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.dont_write_bytecode = True
import check_supply_and_names as K

MAX_TICKS = 400     # more deliveries than any unit needs: the source would be drained

# Dearer rounds that no unit starts with but that belong to the gun itself, so it may draw them. Weapon: rounds.
OWN_TYPES = [(re.compile(weapon), re.compile(rounds)) for weapon, rounds in [
    (r"105mm_l31", r"bullet105\.ger\.apc"),            # leFH 18: its armour-piercing shell
    (r"155mm_m114", r"bullet155\.us\.aphe"),           # M114: its armour-piercing shell
    (r"88mm_oqfmk2", r"bullet88\.eng\.ap"),            # 25-pounder: its armour-piercing shot
    (r"75mm_dt", r"bullet75\.ger\.heat"),              # Resita: it is loaded with the German 75 mm rounds
    (r"k98_gewehrgranat", r"k98_grenade\."),           # rifle grenades of the same launcher
    (r"garand_grenade", r"m1garand_grenade\."),
    (r"mg42|mg34|zb53", r"mg_mauser\.belt\.ap"),       # S.m.K. belts for the same guns
    (r"browning", r"hmgun\.inc"),                     # incendiary .50 rounds for the same gun
]]


# --- Weapons, rounds and items ---------------------------------------------------------------------------------------

class Stuff:
    """eStuff: what the resupply reads of a file below set/stuff."""
    def __init__(self, base=None):
        self.extra = list(base.extra) if base else []
        self.filling, self.magazine, self.max = (base.filling, base.magazine, base.max) if base else ((), 0, 0)
        self.weight, self.size, self.model = (base.weight, base.size, base.model) if base else (1.0, (1, 1), "")

    def read(self, blocks):
        for block in blocks:
            name, values = block.name.lower(), [v.lower() for v in block.values]
            if name == "tag":
                for word in " ".join(values).split():
                    if word == "clear":
                        self.extra = []
                    elif word.startswith("-"):
                        self.extra = [t for t in self.extra if t != word[1:]]
                    else:
                        self.extra.append(word.lstrip("+"))
            elif name == "filling" and values:
                self.filling = tuple(values[0].split())
                self.magazine = int(float(values[1])) if len(values) > 1 else 1
                total = int(float(values[2])) if len(values) > 2 else self.magazine
                self.max = total - total % self.magazine if self.magazine else total
            elif name == "entity" and values:
                self.model = values[0]
            elif name == "inventory":
                for part in block.blocks:
                    if part.name.lower() == "weight":
                        self.weight = float(part.values[0])
                    elif part.name.lower() == "size":
                        self.size = tuple(int(float(v)) for v in part.values[:2])


@functools.lru_cache(None)
def stuff(words):
    """ReadStuff: the file with exactly these words in its name."""
    path = K.PATH[words]
    reader = K.Reader(path)
    presets = next((r + p for r in K.ROOTS for p in [os.path.dirname(re.sub(r"^.*?/set/stuff", "/set/stuff", path))
                    + "/.presets"] if os.path.isfile(r + p)), None)
    if presets:
        reader.stack.append(K.Source(K.raw(presets), presets))
    tops = [b for b in reader.tree() if isinstance(b, K.C.Block)]
    top = tops[-1] if tops else None
    base = None
    if top is not None and top.name.lower() == "from":
        parent = K.find(tuple(top.values[0].lower().split()), True)
        base = stuff(parent) if parent and parent != words else None
    each = Stuff(base)
    if top is not None:
        each.read(top.blocks)
    each.words, each.name = words, ".".join(words)
    each.tags = frozenset(words) | frozenset(each.extra)
    return each


def get_stuff(text):
    words = tuple(text.lower().replace(".", " ").split()) if isinstance(text, str) else tuple(text)
    found = K.find(words, True)
    return stuff(found) if found else None


ORDER = {words: i for i, words in enumerate(K.PATH)}     # eStuff::m_serial


# --- The inventory ---------------------------------------------------------------------------------------------------

class Item:
    def __init__(self, kind, count, load=None, loaded=0, holder=None):
        self.kind, self.count, self.load, self.loaded, self.holder, self.cell = kind, count, load, loaded, holder, None

    def like(self, count):
        return Item(self.kind, count, self.load, self.loaded, self.holder)


class Box:
    def __init__(self, size=(0, 0), weight=0.0):
        self.size, self.weight, self.items = size, weight, []
        self.grid = {}

    def at(self, cell):
        return self.grid.get(cell)

    def cells(self, kind, cell):
        return [(cell[0] + x, cell[1] + y) for y in range(kind.size[1]) for x in range(kind.size[0])]

    def count_fits(self, item, cell):
        there = self.grid.get(cell)
        room = int(self.weight / item.kind.weight) if item.kind.weight else 1 << 30
        if there:
            room -= there.count
        count = min(item.count, room)
        if count <= 0:
            return 0
        for at in self.cells(item.kind, cell):
            if not (0 <= at[0] < self.size[0] and 0 <= at[1] < self.size[1]):
                return 0
            other = self.grid.get(at)
            if other is not there:
                return 0
            if other and (item.holder or other.holder or other.kind is not item.kind or other.load is not item.load
                          or other.loaded != item.loaded):
                return 0
        return count

    def find_place(self, item, rearrange=False):
        """The first cell that takes some of it, and how many. With rearrange: also after sorting the box anew."""
        for y in range(self.size[1] - item.kind.size[1] + 1):
            for x in range(self.size[0] - item.kind.size[0] + 1):
                count = self.count_fits(item, (x, y))
                if count:
                    return count, (x, y)
        return (self.plan_rearrange(item), None) if rearrange else (0, None)

    def plan_rearrange(self, item):
        plan, wide = Box(self.size, self.weight), self.size[0] > self.size[1]

        def key(each):
            w, h = each.kind.size
            return (-w * h, -h if wide else 0, -ORDER[each.kind.words] if wide else 0)
        first = 0
        for each in sorted(self.items + [item], key=key):
            left = each.count
            while left:
                part = each.like(left)
                part.holder = None
                count, cell = plan.find_place(part)
                if not count:
                    return 0
                plan.put(part, cell, count)
                plan.at(cell).holder = each.holder
                left -= count
                first = first or (count if each is item else 0)
        return first

    def put(self, item, cell, count):
        there = self.grid.get(cell)
        if there:
            there.count += count
            return
        new = item.like(count)
        new.cell = cell
        self.items.append(new)
        for at in self.cells(new.kind, cell):
            self.grid[at] = new

    def put_whole(self, item):
        """PutInto: first onto the stacks that take some of it, then onto free places. The rest is lost."""
        left = item.count
        for there in sorted(self.items, key=lambda i: (i.cell[1], i.cell[0])):
            if left <= 0:
                break
            fits = self.count_fits(item.like(left), there.cell)
            if fits:
                self.put(item, there.cell, fits)
                left -= fits
        while left > 0:
            fits, cell = self.find_place(item.like(left))
            if not fits:
                break
            self.put(item, cell, fits)
            left -= fits
        return item.count - left

    def copy(self):
        """The box again with items of its own, and which new item stands for which old one."""
        new, now = Box(self.size, self.weight), {}
        for item in self.items:
            now[id(item)] = each = item.like(item.count)
            each.cell = item.cell
            new.items.append(each)
        new.grid = {at: now[id(item)] for at, item in self.grid.items()}
        return new, now

    def drop_ammo(self):
        self.items = [i for i in self.items if "ammo" not in i.kind.tags]
        self.grid = {at: i for i in self.items for at in self.cells(i.kind, i.cell)}

    def find(self, tags):
        return (i for i in list(self.items) if tags <= i.kind.tags)


# --- A unit -----------------------------------------------------------------------------------------------------------

class Unit:
    """human or vehicle; weapons: the items in the weapon places, the main weapon first."""
    def __init__(self, human):
        self.human, self.box, self.places, self.props = human, Box(), collections.OrderedDict(), set()
        self.kit, self.lost = [], []

    def copy(self):
        new = Unit(self.human)
        new.box, now = self.box.copy()
        new.kit, new.props = self.kit, self.props
        for place, item in self.places.items():
            new.places[place] = item and (now.get(id(item)) or item.like(item.count))
        return new


def item_of(values):
    """eItemDesc::Read: words, count, 'filled' or 'filling' words count."""
    words, rest = [], list(values)
    while rest and not re.fullmatch(r"[-+\d.]+", rest[0]) and rest[0] not in ("filled", "filling"):
        words += rest.pop(0).split()
    kind = get_stuff(tuple(words)) if words else None
    if not kind:
        return None
    count = int(float(rest.pop(0))) if rest and re.fullmatch(r"[-+\d.]+", rest[0]) else 1
    load, loaded = None, 0
    if rest and rest[0] == "filled":
        load, loaded = get_stuff(kind.filling) if kind.filling else None, kind.magazine
    elif rest and rest[0] == "filling":
        words = " ".join(v for v in rest[1:] if not re.fullmatch(r"[-+\d.]+", v)).split()
        number = [v for v in rest[1:] if re.fullmatch(r"[-+\d.]+", v)]
        load, loaded = get_stuff(tuple(words)), int(float(number[0])) if number else 1
    return Item(kind, count, load, loaded)


def human_box():
    box = Box()
    for block in K.blocks(K.Reader(K.ENTITIES["human"]).tree()):
        if block.name.lower() == "extender" and block.values[:1] == ["inventory"]:
            for part in block.blocks:
                if part.name.lower() == "box":
                    read_box(box, part, None)
    return box.size, box.weight


def read_box(box, block, unit):
    for part in block.blocks:
        name, values = part.name.lower(), [v.lower() for v in part.values]
        if name == "size":
            box.size = tuple(int(float(v)) for v in values[:2])
        elif name == "weight":
            box.weight = float(values[0])
        elif name == "clear":
            box.items, box.grid = [], {}
        elif name == "item":
            item = item_of(values)
            if not item:
                continue
            cell = part.get("cell")
            user = part.get("user")
            item.holder = user.values[0].lower() if user else None
            at = tuple(int(float(v)) for v in cell.values[:2]) if cell else None
            if at and box.count_fits(item, at) == item.count:
                box.put(item, at, item.count)
            elif box.put_whole(item) < item.count and unit:
                unit.lost.append(item.kind.name)


@functools.lru_cache(None)
def human_size():
    return human_box()


def unit_of(kind, name):
    if kind == "man":
        path = next((r + "/set/breed/" + name + ".set" for r in K.ROOTS
                     if os.path.isfile(r + "/set/breed/" + name + ".set")), None)
    else:
        path = K.ENTITIES.get(name)
    if not path:
        return None
    unit, tree = Unit(kind == "man"), K.Reader(path).tree()
    if unit.human:
        unit.box = Box(*human_size())
        for block in K.blocks(tree):
            if block.name.lower() != "inventory":
                continue
            for part in block.blocks:
                if part.name.lower() != "item":
                    continue
                item = item_of([v.lower() for v in part.values])
                if item:
                    unit.kit.append((frozenset(" ".join(v.lower() for v in part.values[:1]).split()), item.count))
                    if item.count and unit.box.put_whole(item) < item.count:
                        unit.lost.append(item.kind.name)
        return unit
    for block in K.blocks(tree):
        name_, values = block.name.lower(), [v.lower() for v in block.values]
        if name_ == "props":
            unit.props.update(values)
        elif name_ == "extender" and values[:1] == ["inventory"]:
            for part in block.blocks:
                if part.name.lower() == "box":
                    read_box(unit.box, part, unit)
        elif name_ == "weaponry":
            for part in block.blocks:
                if part.name.lower() != "place" or not part.values:
                    continue
                place = part.values[0].lower()
                unit.places.setdefault(place, None)
                for each in part.blocks:
                    if each.name.lower() == "weapon":
                        unit.places[place] = item_of([v.lower() for v in each.values]) if each.values else None
    for item in unit.box.items:
        if item.holder in unit.places:
            unit.places[item.holder] = item
    return unit


# --- The supply table and the resupply --------------------------------------------------------------------------------

Row = collections.namedtuple("Row", "line kind count max value")


def tables():
    found, name = {}, None
    with open(K.ROOTS[1] + "/properties/resupply_generic.inc", encoding="utf-8", errors="replace") as f:
        for number, line in enumerate(f, 1):
            line = re.sub(r";.*", "", line)
            head = re.match(r'\(define "(\w+)"', line)
            if head:
                name = head[1]
                found[name] = [0, []]
            row = re.search(r'\{item((?:\s+"[^"]+")+)\s*(\d+)?\s*\{max\s+(\d+)\}(?:\s*\{value\s+(\d+)\})?', line)
            if row:
                kind = get_stuff(tuple(" ".join(re.findall(r'"([^"]+)"', row[1])).lower().split()))
                if kind:
                    found[name][1].append(Row(number, kind, int(row[2] or 1), int(row[3]), int(row[4] or 1)))
            limit = re.search(r"\{limit\s+(\d+)", line)
            if limit:
                found[name][0] = int(limit[1])
    return found


class Source:
    def __init__(self, limit, rows):
        self.limit, self.rows, self.current = limit, rows, 0
        self.wasted, self.paid = {}, {}

    def count_stock(self, row, unit, start, kind):
        count = kind.max if kind and kind.max > kind.magazine else 0
        tags = frozenset(row.kind.words)
        if unit.human:
            return next((count + n for words, n in unit.kit if tags <= words), count)
        found = next(start.find(tags), None)
        return count + (found.count if found else 0)

    def count_items(self, box, item, row):
        tags, total = frozenset(row.kind.words), 0
        if item:
            total = item.loaded
            for each in box.find(frozenset(["weapon"])):
                k = each.kind
                if each is not item and k.max > k.magazine and tags <= set(k.filling):
                    total += each.count
        return total + sum(i.count for i in box.find(tags))

    def take_supply(self, box, item, row, most):
        if self.limit > 0 and self.current + row.value > self.limit:
            return False
        count = self.count_items(box, item, row)
        if count >= most:
            return False
        if item and item.kind.max > item.kind.magazine:
            load = item.kind.magazine + item.loaded
            if load > item.kind.max:
                return False
            item.load, item.loaded = row.kind, load
        else:
            amount = min(row.count, most - count)
            if row.kind.model == "dummy_item":
                return False
            stock = Item(row.kind, amount)
            if not box.find_place(stock, True)[0]:
                return False
            if not box.put_whole(stock):
                self.wasted[row.kind.name] = self.wasted.get(row.kind.name, 0) + row.value
        self.current += row.value
        self.paid[row.kind.name] = row
        return True

    def deliver(self, unit, start, weapons, main, got):
        """RemoveActor: one delivery. got: which weapon was given which round."""
        given = False
        for weapon in weapons:
            fits = set(weapon.kind.filling)
            for row in self.rows:
                if "ammo" not in row.kind.tags or not fits <= set(row.kind.words):
                    continue
                most = row.max
                if weapon is main:
                    most = min(self.count_stock(row, unit, start, weapon.kind), row.max)
                if self.take_supply(unit.box, weapon, row, most):
                    given = True
                    got[weapon.kind.name].add(row)
        for row in self.rows:
            if ("ammo" in row.kind.tags) != unit.human:
                continue
            most = min(self.count_stock(row, unit, start, None), row.max)
            if self.take_supply(unit.box, None, row, most):
                given = True
        return given


# --- One unit at all of its sources ----------------------------------------------------------------------------------

TABLES = {}


def weapons_of(unit):
    if unit.human:
        return [i for i in unit.box.items if "weapon" in i.kind.tags], None
    weapons = [w for w in unit.places.values() if w]
    main = next(iter(unit.places.values()), None) or (weapons[0] if weapons else None)
    return weapons, main


def run(job):
    kind, name, sets = job
    if not TABLES:
        TABLES.update(tables())
    unit = first = unit_of(kind, name)
    if unit is None:
        return job, None
    results = {"lost": sorted(set(unit.lost)), "unusable": [], "vehicle": unit.human or
               ("vehicle" in unit.props and "hidden" not in unit.props), "tables": {}}
    weapons, main = weapons_of(unit)
    own = {}
    for weapon in weapons:
        own[weapon.kind.name] = {i.kind.name for i in unit.box.items if "ammo" in i.kind.tags
                                 and set(weapon.kind.filling) <= set(i.kind.words) and weapon.kind.filling}
        if weapon.load:
            own[weapon.kind.name].add(weapon.load.name)
    loaded = {i.kind.name for i in unit.box.items if "ammo" in i.kind.tags}
    results["own"] = {k: sorted(v) for k, v in own.items()}
    results["stored"] = {w.kind.name: sorted(r for r in loaded if w.kind.filling and
                                             set(w.kind.filling) <= set(r.split("."))) for w in weapons}
    results["fillings"] = {w.kind.name: " ".join(w.kind.filling) for w in weapons}
    results["main"] = main.kind.name if main else None
    fits = set().union(*own.values()) if own else set()
    results["unusable"] = sorted(loaded - fits) if weapons else []
    results["loaded"] = sorted(loaded)
    for table in sorted(sets):
        for state in ("empty", "full"):
            unit = first.copy()
            start = first.box
            weapons, main = weapons_of(unit)
            if state == "empty":
                unit.box.drop_ammo()
                for weapon in weapons:
                    weapon.load, weapon.loaded = None, 0
            source, got, ticks = Source(*TABLES[table]), collections.defaultdict(set), 0
            while ticks < MAX_TICKS and source.deliver(unit, start, weapons, main, got):
                ticks += 1
            # What is left in the inventory, and what the weapons that hold several magazines were given.
            have = {i.kind.name for i in unit.box.items if "ammo" in i.kind.tags}
            have |= {w.load.name for w in weapons if w.load}
            results["tables"][table, state] = {
                "ticks": ticks, "paid": source.current, "wasted": source.wasted, "have": sorted(have),
                "got": {w: sorted((r.kind.name, r.value) for r in rows) for w, rows in got.items()}}
    return job, results


# --- The report ------------------------------------------------------------------------------------------------------

def everything():
    presets = [p for p in K.C.Mod(K.MOD, None).presets if p.startswith("c:custom_120_")]
    bought = collections.defaultdict(set)
    with multiprocessing.Pool(min(8, os.cpu_count() or 1)) as pool:
        for year, found in pool.imap_unordered(K.shop_of, presets):
            for unit in found:
                bought[unit].add(year)
        near = collections.defaultdict(set)
        for (side, kind, name), years in bought.items():
            table = K.source_of(name) if kind == "vehicle" else None
            if table and (table == "kangaroo_eng" or re.search("_%s(_|$)" % K.SUPPLY[side], table)):
                for year in years:
                    near[side, year].add(table)
        sets = collections.defaultdict(set)
        for (side, kind, name), years in bought.items():
            for year in years:
                sets[kind, name] |= near[side, year]
        jobs = [(kind, name, tuple(sorted(each))) for (kind, name), each in sorted(sets.items())]
        results = {job[:2]: result for job, result in pool.imap_unordered(run, jobs, 12)}
    return bought, near, results


def report(bought, near, results):
    faults = collections.defaultdict(set)
    carried = collections.defaultdict(set)      # weapon: every round that any unit starts with for it
    for result in results.values():
        for weapon, rounds in (result or {}).get("own", {}).items():
            carried[weapon] |= set(rounds)
    checked = set()
    for (side, kind, name), years in sorted(bought.items()):
        result = results[kind, name]
        if not result or not result["fillings"]:
            continue
        if not result["vehicle"]:
            faults["is no vehicle for the game, so no source serves it"].add(name)
        for year in sorted(years):
            have, got = set(), collections.defaultdict(set)
            for table in near[side, year]:
                have |= set(result["tables"][table, "empty"]["have"])
                for weapon, rows in result["tables"][table, "empty"]["got"].items():
                    got[weapon] |= set(rows)
            for weapon, filling in result["fillings"].items():
                if not filling or K.NO_SUPPLY.search(weapon + " " + filling):
                    continue
                checked.add((side, year, name, weapon))
                if not any(set(filling.split()) <= set(r.split(".")) for r in have):
                    faults["%s %s: %s gets nothing back" % (side, year, weapon)].add(name)
                for each in result["stored"][weapon] or result["own"][weapon]:
                    if each not in have and not K.NO_SUPPLY.search(each):
                        faults["%s %s: %s never comes back for %s" % (side, year, each, weapon)].add(name)
                prices = [v for r, v in got[weapon] if r in carried[weapon]]
                for each, value in got[weapon]:
                    if any(w.match(weapon) and r.match(each) for w, r in OWN_TYPES):
                        continue
                    if each not in carried[weapon] and value > min(prices or [0]):
                        faults["%s: %s is given %s for %d, a round of another weapon (its own: %s)"
                               % (side, weapon, each, value, min(prices or [0]))].add(name)
        for (table, state), each in result["tables"].items():
            for round_, points in each["wasted"].items():
                faults["%s charges for %s that has no room (%s)" % (table, round_, state)].add("%s: %d points" % (name, points))
            if each["ticks"] >= MAX_TICKS:
                faults["%s never stops (%s)" % (table, state)].add(name)
        for weapon, filling in result["fillings"].items() if kind == "vehicle" and result["unusable"] else ():
            if filling and not result["stored"][weapon] and not K.NO_SUPPLY.search(weapon + " " + filling):
                faults["%s has no round in the inventory, which holds %s" % (weapon, ", ".join(result["unusable"]))].add(name)
        for each in result["lost"]:
            faults["%s has no room in the start inventory" % each].add(name)
    return faults, len(checked)


def main():
    bought, near, results = everything()
    if "--save" in sys.argv:
        import pickle
        with open(sys.argv[sys.argv.index("--save") + 1], "wb") as f:
            pickle.dump((dict(bought), dict(near), results), f)
    faults, checked = report(bought, near, results)
    if "--list" in sys.argv:
        for unit, result in sorted(results.items()):
            print(unit, result)
    print("%d units, %d weapons in their side and year" % (len(results), checked))
    for fault, names in sorted(faults.items()):
        names = sorted(names)
        print("PROBLEM  %s (%s%s)" % (fault, ", ".join(names[:4]), ", +%d" % (len(names) - 4) if len(names) > 4 else ""))
    print("%d problems." % len(faults) if faults else "All correct.")
    return bool(faults)


if __name__ == "__main__":
    sys.exit(main())
