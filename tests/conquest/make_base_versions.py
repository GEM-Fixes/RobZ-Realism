"""Writes base_versions.set: what a Veteran or Elite vehicle or gun of AS64's Conquest mode becomes when its whole crew is gone.

    python3 make_base_versions.py "../../robz realism mod 1.31.0" [--check]

AS64 puts the base version of the vehicle or the gun and an ordinary crew in place of the card's own (public/Guides/MODDING.md,
"Conquest"). The card itself stays the same: its name, its number in the battalion and its men.

- {vehicle name base}: each Veteran or Elite make that a Conquest battalion has. `hardware.json` knows most of them, MAKES the
  others.
- {crew name base}: each crewman with more skill than CREW_SKILL, and one with the same clothes and things who has it. A crew that
  starts below it stays as it is.
- {cards ...}: the cards that this changes: with such a make, or with a crew whose least skilled man is above CREW_SKILL + 1.
- {card name less}: one of them that costs more than the army's cards of the base version in the same year, by so many MP.
  Where the army has none, another army's. Of a tank that brings riders, the saving of the tank without them.

Run it after experience.py or a change of the battalions. --check writes nothing and fails when the file is not what it would write."""
import collections
import glob
import os
import re
import sys
from functools import lru_cache
from pathlib import Path

import check_conquest_data as v
import equipment

CREW_SKILL = 4      # the weapon skill of an ordinary crewman: most crews of the Standard cards have 3 to 5
LEAST_SKILL = 3
# The makes of RobZ that hardware.json does not have.
MAKES = {
    "bs3_guard": "bs3", "hetzer_ger2": "hetzer", "is2_elite": "is2", "is2_guard": "is2", "isu122_guard_44": "isu122_44",
    "kv85_guard_43": "kv85_43", "pak40_ger2": "pak40", "pz5g_ger2": "pz5g", "pz6bh_ger2": "pz6bh", "pz6e_ger2": "pz6e",
    "su100_guard": "su100",
}
VETERAN_PART = re.compile(r'\{weapon "[^"]*_(?:vet|ace|elite|veteran|cx)"')
# The card of a tank can bring infantry too: only its crew gets other men.
CREWMAN = re.compile("tankman|tank_?commander|vehicle_supporter")
# RobZ's own crews for Veteran tanks: what they wear shows what they are.
ORDINARY = {"vet_tankman": "tankman", "vet_tankman2": "tankman2", "elite_tankman": "tankman", "elite_tankman2": "tankman2"}
MACRO_SKILL = {"crew_1": 2, "crew_2": 4, "crew_3": 7, "crew_4": 10, "support_1": 4, "support_2": 8}

mod_folder = sys.argv[1]
mod = v.Mod(mod_folder, None)
atlas = v.Atlas(mod.resource)
shops = {int(y): mod.shop(p, atlas.sides) for y, p in atlas.presets.items()}
target = os.path.join(mod_folder, "as64/resource/set/multiplayer/conquest/base_versions.set")


def base_of(make):
    """A card with more high explosive or armour piercing rounds is no Veteran card: it keeps its load."""
    if re.search("_cq(ap|he)$", make):
        return make
    found = equipment.original(make)
    return MAKES.get(found, found)


@lru_cache(None)
def breed_file(name):
    for top in ("as64/", ""):
        path = os.path.join(mod_folder, top + "resource/set/breed", name + ".set")
        if os.path.isfile(path):
            with open(path, encoding="latin-1") as file:
                return file.read()


@lru_cache(None)
def breed(name):
    """Where it comes from, its skill at the tank gun, and the rest of it without the skills that make the difference."""
    raw = breed_file(name)
    if raw is None:
        return None
    source = re.search(r"; Conquest variant of (\S+)", raw)
    text = re.sub(r";[^\n]*", "", raw)
    skill = re.search(r'"tankgun"\s+lvl_(\d+)', text)
    macro = re.search(r'\("((?:crew|support)_\d)"', text)
    level = int(skill[1]) if skill else MACRO_SKILL.get(macro[1]) if macro else None
    things = re.search(r"\{inventory(.*?)\n\t\}", text, re.S)
    rest = re.sub(r"\s+", "", re.sub(r'\{"(tankgun|mgun|cannon)"[^}]*\}|start\(\d+\)', "", text))
    return source[1] if source else name, level, re.sub(r"\s+", "", things[1]) if things else "", rest


def parts(card):
    """[(vehicle or gun, [its crew])] of a card."""
    content = card.content.strip().lower()
    content = re.sub(r"^\*", card.name.partition("(")[0], content)
    found = []
    for make, crew in re.findall(r"([\w.-]+)\s*\(([^()]*)\)", content):
        found.append((make, [n for n, k in re.findall(r"(mp/[\w/-]+)(?::(\d+))?", crew) for _ in range(int(k or 1))]))
    return found


def heavy_cards():
    """{(name, year): (card, army, the price of its line)} of the vehicles and guns in all battalions, companies and sections."""
    battalions, attached = v.read_battalions(mod.resource, atlas.extra, {})
    found = {}
    for force in battalions + attached + v.read_sections(mod.resource):
        for role, name, *_, price in ((line[1], line[2], line[6]) for line in force["lines"]):
            for year in force["years"] or shops:
                card = shops[year].cards.get(name.lower()) if role in v.HEAVY else None
                if card:
                    found[card.name, year] = card, force["army"], price
    return found


def has_riders(men):
    """Infantry on a tank stands with its crew in the card."""
    crewmen = [bool(CREWMAN.search(breed(n)[0])) for n in men if breed(n)]
    return any(crewmen) and not all(crewmen)


def prices():
    """{(vehicle, army, year): the highest price in MP of the cards that bring it alone, without riders}."""
    found = collections.defaultdict(int)
    for year, shop in shops.items():
        for card in shop.cards.values():
            own = parts(card)
            if len(own) == 1 and not card.is_special() and not has_riders(own[0][1]):
                for army in atlas.sides:
                    if army in card.tags:
                        found[own[0][0], army, year] = max(card.price, found[own[0][0], army, year])
    return found


def ordinary(name, skilled):
    """The crewman in place of `name`; None: he stays."""
    source, level, things, rest = breed(name)
    folder, _, kind = source.rpartition("/")
    plain = folder + "/" + ORDINARY.get(kind, kind)
    if not CREWMAN.search(kind) or (level <= CREW_SKILL and plain == source):
        return None
    wanted = [n for n in skilled[plain] if LEAST_SKILL <= breed(n)[1] <= CREW_SKILL]
    alike = [n for n in wanted if breed(n)[3] == rest] or [n for n in wanted if breed(n)[2] == things] or wanted
    if not alike:
        sys.exit("%s: no ordinary %s" % (name, plain))
    return max(alike, key=lambda n: (breed(n)[1], n))


def make():
    skilled = collections.defaultdict(list)
    for top in ("", "as64/"):
        root = os.path.join(mod_folder, top + "resource/set/breed")
        for path in glob.glob(root + "/mp/**/*.set", recursive=True):
            name = os.path.relpath(path, root).replace(os.sep, "/")[:-4].lower()
            if "/cx_" in name or CREWMAN.search(name):
                known = breed(name)
                if known and known[1] and name not in skilled[known[0]]:
                    skilled[known[0]].append(name)
    vehicles, crews, changed, known = {}, {}, {}, prices()
    for (name, year), (card, army, price) in heavy_cards().items():
        own = parts(card)
        crew = [n for _, men in own for n in men if breed(n) and breed(n)[1]]
        makes = [m for m, _ in own if base_of(m) != m]
        vehicles.update((m, base_of(m)) for m in makes)
        # A captured vehicle has the crew of an own one, so all of them have to be here.
        crews.update((n, o) for n in crew for o in [ordinary(n, skilled)] if o)
        if makes or (any(n in crews for n in crew) and min(breed(n)[1] for n in crew) > CREW_SKILL + 1):
            changed.setdefault(name, [])
            def price_of(make):
                return known.get((make, army, year)) or max((p for (m, _, y), p in known.items() if (m, y) == (make, year)), default=0)
            asked = price_of(base_of(own[0][0]))
            price = price_of(own[0][0]) if has_riders(own[0][1]) else price
            if makes and len(own) == 1 and asked:
                changed[name].append(max(0, price - asked))
    return vehicles, crews, {name: min(less, default=0) for name, less in changed.items()}  # the least of its years


def write():
    vehicles, crews, changed = make()
    files = equipment.index(Path(mod_folder))[0]
    for name, base in vehicles.items():
        assert base in files and base not in vehicles, (name, base)
        own = Path(mod_folder) / "as64/resource" / files[base]
        text = (own if own.is_file() else Path(mod_folder) / "resource" / files[base]).read_text(encoding="latin-1")
        assert not VETERAN_PART.search(text), (base, "has a gun of a Veteran version")
    assert not set(crews.values()) & set(crews), "a base version has one itself"
    lines = [";SDL", "; What a Veteran or Elite vehicle or gun of the Conquest mode is once its whole crew is gone. Made by",
             "; tests/conquest/make_base_versions.py: run it again after a change of the battalions or of the crews.", "{conquest"]
    lines += ['\t{vehicle "%s" "%s"}' % pair for pair in sorted(vehicles.items())]
    lines += ['\t{crew "%s" "%s"}' % pair for pair in sorted(crews.items())]
    lines += ['\t{card "%s" %d}' % pair for pair in sorted(changed.items()) if pair[1]]
    lines += ["\t{cards"] + ['\t\t"%s"' % name for name, less in sorted(changed.items()) if not less] + ["\t}", "}", ""]
    return "\n".join(lines), vehicles, crews, changed


if __name__ == "__main__":
    text, vehicles, crews, changed = write()
    print("%d vehicles and guns, %d crewmen, %d cards" % (len(vehicles), len(crews), len(changed)))
    if "--check" in sys.argv:
        with open(target, encoding="utf-8") as file:
            sys.exit(None if file.read() == text else "base_versions.set is not what this program writes: run it again")
    with open(target, "w", encoding="utf-8", newline="\n") as file:
        file.write(text)
