#!/usr/bin/env python3
"""The support sections of every army, and ammunition for the attached companies and sections. The table: logistics.txt.

    python tests/conquest/logistics.py "robz realism mod 1.31.0" "<game folder>" [--check] [--rounds <file>] [--list]

2026-12-30 owner: "Also add sections that every army in every operation for 'Trench Diggers' and Engineering Trucks. Mine disposals are
for mine disposal now. We also need fuel trucks. Also some companies and sections should also bring ammo resupply units. Some companies
and sections bring infantry ammo when they need to bring heavy ammo for their primary units".

It works on the lists as they are (sections.set, sections_supply.set, battalions.set, battalions_pacific.set) and adds what is missing:
  1. the support sections of [sections] that an army does not have in a year, and their texts in all nine languages (from packs.json);
  2. supply units, last in their block, where the rules of README.md, "Ammunition of the companies", ask for them;
  3. the number in the texts "Representative detachment, N personnel" (#robz_reinforcements.lng).
2026-12-31 owner: "Allow unlimited lines per company, section, battalion. Then do it". A full list gets its ammunition too. The lines above
the old limits (6 of a company; 3, or 6 units, of a section) stand in (mod "as64_long_lists" ...): an older AS64 passes them over.
A second run changes nothing. Run it last: after make_conquest_lists.py, specialists.py and the experience programs, and again after
variety.py. A program that writes the lists anew takes these lines out, and this one puts them back.

--check   writes nothing. Ends with 1 when something is missing.
--rounds  the file of check_resupply_exact.py --save. Without it the resupply of the units in the lists is worked out here (about a minute).
--list    prints each company and section with its decision, also those that have no ammunition and why.
The game folder is only read.
"""
import collections
import json
import multiprocessing
import os
import pickle
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.dont_write_bytecode = True
import check_resupply_exact as E    # reads the two folders from the command line

K, C = E.K, E.K.C
LISTS = "/as64/resource/set/multiplayer/conquest/"
YEARS = (41, 42, 43, 44, 445, 45)
LANGUAGES = ("german", "french", "italian", "spanish", "brazilian", "polish", "czech", "russian")
QUOTE = '; 2026-12-30 owner: "%s"'
SUPPORT = QUOTE % ("Also add sections that every army in every operation for 'Trench Diggers' and Engineering Trucks. Mine disposals are "
                   "for mine disposal now. We also need fuel trucks.")
MINING = QUOTE % "the old engineering section can be renamed mine clearers. Also add mining sections as well."
AMMUNITION = QUOTE % ("Also some companies and sections should also bring ammo resupply units. Some companies and sections bring infantry "
                      "ammo when they need to bring heavy ammo for their primary units")

LONG_LISTS = '\t\t\t(mod "as64_long_lists"'

ARMOUR = {"medium_tank", "light_tank", "heavy_tank", "assault_gun", "tank_destroyer"}
MOTOR = ARMOUR | {"light_vehicle"}
GUNS = {"artillery", "at_gun", "aa_gun", "infantry_gun"}
FOOT = {"rifle", "assault", "machine_gun", "at_infantry", "sniper", "engineer", "officer"}
WEAPONS = {"mortar", "machine_gun", "at_infantry", "at_gun", "aa_gun", "infantry_gun"}
SOURCES = {"heavy": "truck_ammo_%s_art", "truck": "truck_ammo_%s_inf", "inf": "box_ammo_%s_inf", "art": "box_ammo_%s_art"}
KINDS = {"heavy": "heavy truck", "truck": "truck", "inf": "infantry crate", "art": "artillery crate"}
# No weapon that a supply unit has to feed.
NO_AMMUNITION = re.compile(r"binocular|panzerfaust|faustpatrone|airstrike|lunge|_melee|melee_|throwable_gun|fuel|goliath|searchlight|"
                           r"flare|flaer|smoke")


# --- The table -------------------------------------------------------------------------------------------------------

def read_table():
    parts, part = collections.defaultdict(list), None
    with open(os.path.join(HERE, "logistics.txt"), encoding="utf-8") as f:
        for line in f:
            line = line.partition("#")[0].strip()
            if line.startswith("["):
                part = parts[line.strip("[]")]
            elif line:
                part.append([cell.strip() for cell in line.split("|")])
    return parts


TABLE = read_table()
LIMITS = {name: float(value) for name, value in TABLE["limits"]}
TANKS, SECTION_GUNS = (int(dict(TABLE["sections with ammunition"])[k]) for k in ("tanks", "guns"))
CRATES = {row[0] for row in TABLE["crates"]}
with open(os.path.join(HERE, "supply.json"), encoding="utf-8") as supply_file:
    SUPPLY_CARDS = json.load(supply_file)["cards"]
OTHER_CARDS = {(army, int(year), kind): card for army, year, kind, card in TABLE["supply cards"]}


# --- What the units need ---------------------------------------------------------------------------------------------

class Lists:
    """The lists, and what each card needs and brings."""

    def __init__(self):
        self.mod, self.atlas = C.Mod(K.MOD, None), C.Atlas(K.MOD + "/resource")
        self.companies = C.read_battalions(K.MOD + "/resource", True)[1]
        self.sections = C.read_sections(K.MOD + "/resource")
        self.results = {}

    def card(self, army, year, name):
        return self.mod.shop(self.atlas.presets[year], self.atlas.sides).find(army, name.lower())[0]

    def price(self, army, years, name):
        """The price of a card, None when it is not for sale or differs in these years."""
        cards = [self.card(army, year, name) for year in years]
        prices = {card and card.price for card in cards}
        return prices.pop() if len(prices) == 1 else None

    def supply_card(self, one, kind):
        year = one["years"][0]
        name = OTHER_CARDS.get((one["army"], year, kind)) or SUPPLY_CARDS[one["army"]][kind]
        return name if isinstance(name, str) else name[str(year)]

    @staticmethod
    def entities(card):
        for part in re.split(r"[\s()]+", card.content.strip().lower()):
            part = (card.name if part == "*" else part).partition(":")[0]
            if part:
                yield ("man", part) if part.startswith("mp/") else ("vehicle", re.sub("^(airborne_spawner_|paradrop_)", "", part))

    def work_out(self, saved):
        """The exact resupply of every unit of the companies and sections."""
        if saved:
            with open(saved, "rb") as f:
                self.results = pickle.load(f)[2]
        jobs = collections.defaultdict(set)
        for one in self.companies + self.sections:
            for line in one["lines"]:
                card = self.card(one["army"], one["years"][0], line[2])
                for entity in self.entities(card) if card else ():
                    if entity not in self.results:
                        jobs[entity] |= {table % K.SUPPLY[one["army"]] for table in SOURCES.values()}
        if jobs:
            with multiprocessing.Pool(min(8, os.cpu_count() or 1)) as pool:
                jobs = [entity + (tuple(sorted(tables)),) for entity, tables in sorted(jobs.items())]
                self.results.update((job[:2], result) for job, result in pool.imap_unordered(E.run, jobs, 12))

    def needs(self, army, card):
        """(a round that only heavy sources have, a gun of 20 to 47 mm on a vehicle or carriage, a round that the heavy truck lacks)"""
        shell = gun = other = False
        for entity in self.entities(card):
            result = self.results.get(entity)
            for weapon, filling in (result["fillings"].items() if result else ()):
                own = result["stored"][weapon] or result["own"][weapon]
                if not filling or not own or NO_AMMUNITION.search(weapon + " " + filling):
                    continue
                given = {}
                for kind, table in SOURCES.items():
                    state = result["tables"].get((table % K.SUPPLY[army], "empty"))
                    given[kind] = bool(state) and any(r in state["have"] for r in own)
                shell |= given["heavy"] and not given["truck"]
                other |= not given["heavy"]
                gun |= entity[0] == "vehicle" and bool(re.match(r"bullet(?!15)", filling))
        return shell, gun, other


# --- The rules -------------------------------------------------------------------------------------------------------

class Plan:
    """What one company or section has, and what it still needs: `add` [(kind, units)], `why` when it gets nothing."""

    def __init__(self, lists, one, section):
        self.one, self.section, self.lists, self.add, self.why = one, section, lists, [], ""
        army, year = one["army"], one["years"][0]
        self.price = sum(line[3] * line[6] for line in one["lines"])
        self.have, self.trucks, units = set(), [], []
        for line in one["lines"]:
            card = lists.card(army, year, line[2])
            kind = lists.mod.supply_kind(card) if card else ""
            only_supply = kind and card.men <= 2 and line[1] in ("transport", "supply")
            if kind:
                self.have.add(kind)
            if only_supply and kind == "truck":
                self.trucks.append(line)
            # A squad with its truck, a gun with its half-track: it brings ammunition and needs some too.
            if card and not only_supply:
                units.append((line[1], line[2], line[3]) + lists.needs(army, card))
        count = lambda wanted: sum(u[2] for u in units if wanted(u))
        self.units = count(lambda u: True)
        self.shell = count(lambda u: u[3])
        self.gun = count(lambda u: u[4] and not u[3])
        self.other = count(lambda u: u[5] and u[0] not in MOTOR)    # small arms that the heavy truck has nothing for
        self.infantry, self.weapons = count(lambda u: u[0] in FOOT), count(lambda u: u[0] in WEAPONS)
        self.tanks = count(lambda u: u[3] and u[0] in ARMOUR)
        self.guns = count(lambda u: u[3] and u[0] in GUNS)
        motor = any(u[0] in MOTOR for u in units) or self.have & {"truck", "carrier", "heavy truck"}
        self.crates = one["id"] in CRATES or army == "jap" and not motor
        (self.decide_section if section else self.decide_company)()

    def cost(self, kind):
        return self.lists.price(self.one["army"], self.one["years"], self.lists.supply_card(self.one, kind))

    def few(self, kind, units, least=1):
        """As many as the growth allows, at least `least`."""
        cost = self.cost(kind)
        while units > least and cost and units * cost > LIMITS["growth"] * self.price:
            units -= 1
        return units if cost and units * cost <= LIMITS["growth"] * self.price else 0

    def small_arms(self):
        self.add.append(("inf", 2 if (self.cost("inf") or 0) < 50 else 1))

    def decide_company(self):
        has_small = self.have & {"truck", "carrier", "infantry crate"}
        if self.shell:
            if self.have & {"heavy truck", "artillery crate"}:
                # The infantry crates that had no room while a company had six lines at most.
                if not has_small and (self.other * 3 >= self.units if "heavy truck" in self.have else self.infantry >= 6):
                    self.small_arms()
                    self.check_cards()
                else:
                    self.why = "has shells"
                return
            trucks, crates = next((int(t), int(c)) for most, t, c in TABLE["trucks"] if self.shell <= int(most))
            heavy = 0 if self.crates else self.few("heavy", trucks)
            if heavy:
                self.add.append(("heavy", heavy))
                small = self.other * 3 >= self.units
            else:
                self.add.append(("art", self.few("art", min(crates, 1 if self.shell <= 3 else crates)) or 1))
                small = self.infantry >= 6
            if small and not has_small:
                self.small_arms()
        elif self.have:
            self.why = "has infantry ammunition and fires no shells"
        elif self.gun or self.weapons >= LIMITS["weapons"] or self.units >= LIMITS["units"] and self.infantry >= 6:
            trucks = 0 if self.crates else self.few("truck", 2 if self.units > 16 else 1)
            self.add.append(("truck", trucks)) if trucks else self.small_arms()
        else:
            self.why = "small group without heavy weapons"
        self.check_cards()

    def decide_section(self):
        many = self.tanks + self.guns >= TANKS or self.guns >= SECTION_GUNS
        if self.one["supplied"] or self.have & {"heavy truck", "artillery crate"} or self.have and not many:
            self.why = "has ammunition"
        elif many:
            heavy = 0 if self.crates else self.few("heavy", 1)
            self.add.append(("heavy" if heavy else "art", 1))
            if self.price + (self.cost(self.add[0][0]) or 0) > 100 * C.MAX_SECTION_POINTS:
                self.add, self.why = [], "FULL: 40 points"
            else:
                self.check_cards()
        else:
            self.why = "small section"

    def swap(self):
        """The line of infantry trucks that gives way to heavy trucks: a company with shells had only the wrong ammunition."""
        if self.add and self.add[0][0] == "heavy" and self.trucks and self.other * 3 < self.units:
            return max(self.trucks, key=lambda line: line[3])
        return None

    def check_cards(self):
        if any(self.cost(kind) is None for kind, _ in self.add):
            self.add, self.why = [], "no supply card for sale at one price in these years"


# --- Writing ---------------------------------------------------------------------------------------------------------

class File:
    """A file with its line ends. `at` counts from 1."""

    def __init__(self, path):
        self.path = path
        with open(path, encoding="utf-8", newline="") as f:
            self.old = f.read()
        self.lines = self.old.split("\r\n")
        assert "\n" not in "".join(self.lines), "%s: mixed line ends" % path

    def save(self):
        new = "\r\n".join(self.lines)
        if new != self.old:
            with open(self.path, "w", encoding="utf-8", newline="") as f:
                f.write(new)
            return True
        return False


def unit_line(lists, army, years, role, name, units, platoon):
    card = lists.card(army, years[0], name)
    return '\t\t\t{%s "%s" %d %d %d %d}' % (role, name, units, platoon, card.men, card.price)


def supply_lines(lists, files, plan):
    """The new supply lines of one block; the lines below it move, so go from the end of a file to its beginning."""
    one = plan.one
    name, _, last = one["lines"][-1][7].rpartition(":")
    lines, last = files[name].lines, int(last)
    new = [unit_line(lists, one["army"], one["years"], "transport", lists.supply_card(one, kind), n, n) for kind, n in plan.add]
    # How many of them an older AS64 can read too.
    room = C.OLD_ATTACHED_LINES - len(one["lines"])
    if plan.section:
        room = min(C.OLD_SECTION_LINES - len(one["lines"]), C.OLD_SECTION_UNITS - sum(line[3] for line in one["lines"]))
    swap = plan.swap()
    if swap:
        at = int(swap[7].rpartition(":")[2]) - 1
        left = swap[3] - plan.add[0][1]
        if left > 0:
            old = '"%s" %d %d' % (swap[2], swap[3], swap[4])
            assert old in lines[at], lines[at]
            lines[at] = lines[at].replace(old, '"%s" %d %d' % (swap[2], left, min(left, swap[4])))
        else:
            del lines[at]
            last -= 1
            room += 1
    while lines[last] == "\t\t\t)":       # the last line stands in a (mod ...) of its own
        last += 1
    assert lines[last] == "\t\t}", (one["id"], lines[last])
    room = max(0, room)
    lines[last:last] = new[:room] + ([LONG_LISTS] + new[room:] + ["\t\t\t)"] if new[room:] else [])
    return new


def section_block(lists, army, section, years, cards):
    text = lambda group: "mp/conquest/%s/%s" % (group, "engineering" if group == "table" else section)
    return ['\t{section "sec_%s_%s" "%s" "%s"' % (army, section, army, text("section")), "\t\t{years %s}" % " ".join(map(str, years)),
            '\t\t{unit "%s"} {table "%s"}' % (text("unit"), text("table")), "\t\t{units"] + [
        unit_line(lists, army, years, role, name, int(units), int(platoon)) for role, name, units, platoon in cards] + ["\t\t}", "\t}"]


def support_sections(lists, files):
    """Adds the rows of [sections] that the lists do not have. Returns what was added and what waits for a card."""
    present = {(one["id"], year) for one in lists.sections for year in one["years"]}
    added, waiting, new = [], [], collections.defaultdict(list)
    for section, army, years, cards in TABLE["sections"]:
        cards = [card.split(":") for card in cards.split()]     # role, card, units, units of one platoon
        name = "sec_%s_%s" % (army, section)
        years = [year for year in map(int, years.split()) if (name, year) not in present]
        ready = [y for y in years if all(lists.card(army, y, card[1]) for card in cards)]
        waiting += ["%s %d: no card %s" % (name, y, ", ".join(c[1] for c in cards if not lists.card(army, y, c[1])))
                    for y in years if y not in ready]
        prices = collections.defaultdict(list)      # a block has one price for all its years
        for year in ready:
            prices[tuple(lists.card(army, year, card[1]).price for card in cards)].append(year)
        for group in prices.values():
            new[section].append(section_block(lists, army, section, group, cards))
            added.append((army, section, group))
    for section, blocks in new.items():
        lines = files["sections_supply.set" if section == "ammo" else "sections.set"].lines
        text = [line for block in blocks for line in block]
        if section == "trench_diggers":
            text = ["\t; Only AS64 with trenches has these cards (units/fw3_diggers.inc) and reads this part.",
                    '\t(mod "as64_trenches"'] + text + ["\t)"]
        at = max(i for i, line in enumerate(lines) if line == "}")
        lines[at:at] = ["\t" + (MINING if section in ("mine_layers", "engineering") else AMMUNITION if section == "ammo" else SUPPORT)] + text
    return added, waiting


def support_texts():
    """Puts the texts of the support sections from packs.json into the nine language files."""
    with open(os.path.join(HERE, "packs.json"), encoding="utf-8") as f:
        texts = json.load(f)["texts"]
    wanted = ["%s/%s" % (group, name) for name in sorted({"engineering"} | {row[0] for row in TABLE["sections"]} - {"ammo"})
              for group in ("section", "unit")]
    changed = []
    for language in ("english",) + LANGUAGES:
        path = K.MOD + "/as64/localization/" + ("#robz_conquest.lng" if language == "english" else "as64/#robz_conquest_%s.lng" % language)
        file = File(path)
        for key in wanted:
            group, _, name = key.partition("/")
            tab = "\t" * (4 if language == "english" else 5)
            line = tab + '{"%s" "%s"}' % (name, texts[key][language])
            start = file.lines.index(tab[1:] + '{"%s"' % group)
            end = file.lines.index(tab[1:] + "}", start)
            old = [i for i in range(start, end) if file.lines[i].startswith(tab + '{"%s" ' % name)]
            if old:
                file.lines[old[0]] = line
            else:
                file.lines.insert(end, line)
        if file.old != "\r\n".join(file.lines):
            changed.append(file)
    return changed


def personnel(blocks):
    """The number in "Representative detachment, N personnel": the men of the block's lines."""
    file = File(K.MOD + "/as64/localization/#robz_reinforcements.lng")
    men = collections.defaultdict(set)
    for one in blocks:
        men[one["table"].rpartition("/")[2]].add(sum(line[3] * line[5] for line in one["lines"]))
    changed = []
    for i, line in enumerate(file.lines):
        found = re.match(r'(\s*\{"(\w+)" "Representative detachment, )(\d+)( personnel"\})$', line)
        if found and len(men[found[2]]) == 1 and str(*men[found[2]]) != found[3]:
            changed.append("%s: %s -> %d personnel" % (found[2], found[3], *men[found[2]]))
            file.lines[i] = found[1] + str(*men[found[2]]) + found[4]
    return file, changed


# --- The program -----------------------------------------------------------------------------------------------------

def missing_sections(lists):
    """The support sections that an army with formations does not have in a year."""
    armies = collections.defaultdict(set)
    for one in C.read_battalions(K.MOD + "/resource", True)[0]:
        if one["id"]:
            armies[one["army"]] |= set(one["years"])
    present = {(one["id"], year) for one in lists.sections for year in one["years"]}
    names = ["ammo"] + sorted({"engineering"} | {row[0] for row in TABLE["sections"]} - {"ammo"})
    return ["sec_%s_%s %d" % (army, name, year) for army in armies for name in names for year in YEARS
            if year in armies[army] and ("sec_%s_%s" % (army, name), year) not in present]


def main():
    check, listing = "--check" in sys.argv, "--list" in sys.argv
    lists = Lists()
    lists.work_out(sys.argv[sys.argv.index("--rounds") + 1] if "--rounds" in sys.argv else None)
    files = {name: File(K.MOD + LISTS + name) for name in ("battalions.set", "battalions_pacific.set", "sections.set", "sections_supply.set")}
    plans = [Plan(lists, one, False) for one in lists.companies] + [Plan(lists, one, True) for one in lists.sections]

    todo, before, after = [], [], []
    for plan in sorted(plans, key=lambda p: -int(p.one["where"].rpartition(":")[2])):
        one, new = plan.one, []
        if plan.add:
            swap = plan.swap()
            new = supply_lines(lists, files, plan)
            todo.append("%s %s: %s%s" % (one["id"], one["years"], " ".join(line.strip() for line in new),
                                         "  in the place of %s" % swap[2] if swap else ""))
        if listing:
            print("%-30s %-10s %-18s shells %2d guns %2d units %2d %6d MP  %s" % (
                one["id"], one["army"], " ".join(map(str, one["years"])), plan.shell, plan.gun, plan.units, plan.price,
                " + ".join("%d %s" % (n, KINDS[k]) for k, n in plan.add) or plan.why))
    added, waiting = support_sections(lists, files)
    texts = support_texts()

    for name in ("battalions.set", "battalions_pacific.set", "sections.set"):
        if AMMUNITION not in files[name].lines:
            files[name].lines.insert(files[name].lines.index("{conquest"), AMMUNITION)
            todo.append("%s: the comment on the supply lines" % name)
    for army, section, years in added:
        todo.append("sec_%s_%s %s: new section" % (army, section, years))
    todo += ["texts: %s" % os.path.basename(file.path) for file in texts]
    if not check:
        for file in list(files.values()) + texts:
            file.save()
        lists = Lists()
    counts, changed = personnel(lists.companies + lists.sections)
    todo += changed
    if not check:
        counts.save()

    for line in todo:
        print(("MISSING  " if check else "added    ") + line)
    for line in waiting:
        print("waits    " + line)
    full = [plan for plan in plans if plan.why.startswith(("FULL", "no supply")) and (plan.shell or not plan.have)]
    for plan in full:
        print("note     %s %s: %s, %d units with shells stay without ammunition" % (plan.one["id"], plan.one["years"], plan.why, plan.shell))
    new = {"sec_%s_%s %d" % (army, section, year) for army, section, years in added for year in years}
    gaps = [gap for gap in missing_sections(lists) if gap not in new]
    for gap in gaps:
        print("note     %s: no such section, the army has no card for it in this year" % gap)
    print("%d changes %s, %d wait for a card, %d lists are full, %d sections without a card." % (
        len(todo), "missing" if check else "made", len(waiting), len(full), len(gaps)))
    return bool(check and todo)


if __name__ == "__main__":
    sys.exit(main())
