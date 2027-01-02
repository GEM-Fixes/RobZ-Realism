#!/usr/bin/env python3
"""Writes as64/resource/set/multiplayer/conquest/designer_lists.set: what the mod's own files decide for the custom units. Groups and
prices of things, weapons that are one kind, and soldiers that are never on offer. It changes no soldier, no card and no price of RobZ.

    python3 make_designer.py "../../robz realism mod 1.31.0"            writes the file
    python3 make_designer.py "../../robz realism mod 1.31.0" --check    writes nothing; ends with 1 when the file is not up to date

AS64 reads the file before designer.set, so what a person writes there counts more. After a new weapon, grenade or soldier run it
again, and then check_conquest_data.py --designer.
"""
import argparse
import os
import re
import sys

import check_conquest_data as C
import designer as D

HEAD = """;SDL
; Made by tests/conquest/make_designer.py: change the tables in that program, not this file. What designer.set says counts more.
{conquest
"""

# ---- What a person decides -------------------------------------------------------------------------------------------

# Anti-tank weapons thrown by hand: the price by the armour that they go through, in mm ({damage cumulative} of their files).
# RobZ's own formula takes 0.05 to 0.2 MP for one, which is no price for one that a player chooses.
AT_TIERS = ((30, 2, None), (90, 4, None), (1000, 6, 1))     # up to so many mm, MP, the most of one man
# Their files say less about them than people know, or they are only in the original game's files.
AT_BY_HAND = {"grenade type3at_a": (70, "the original game's file: a shaped charge of 0.85 kg"),
              "grenade kasapanos_2kg": (60, "25 mm, but 12.5 kg of blast"),
              "grenade type99at": (60, "20 mm, but it stays on the armour"),
              "grenade n74at": (60, "25 mm, but it stays on the armour")}
# A launcher for one shot, by its range.
LAUNCHERS = {"faustpatrone_30 weapon": 6, "panzerfaust_30 weapon": 6, "panzerfaust_60 weapon": 8, "panzerfaust weapon": 10}
# Things whose tags do not say what they are.
GROUPS = {"grenade m15_smoke": "smoke", "grenade n77_smoke": "smoke", "grenade smoke_candle": "smoke", "grenade ccm34smoke": "smoke",
          "grenade molotov_coctail": "grenade", "grenade oto42flam": "grenade", "grenade satchel": "charge", "dynamite": "charge",
          "dynamite_ladung": "charge", "grenade kasapanos_4kg": "charge", "grenade thermite_m14": "charge"}
# Tools and bandages have no tag that the game could go by. MP for one; None: who has it keeps it, and nobody can get it.
TOOLS = {"bandage": ("medical", None), "small_shovel": ("tool", 0), "sandbag_kit": ("tool", 1), "barbwire_kit": ("tool", 1),
         "hedgehog_kit": ("tool", 2), "mine_detector": ("tool", 2), "repair_kit": ("tool", 2), "trench_spade": ("tool", 2),
         "spider_hole_spade": ("tool", 2)}
# Never on offer. A tunnel spade is what a card of 150 MP is for. The smoke of these two calls an aircraft with ammunition.
NEVER = ("tunnel_spade", "grenade smoke_paradrop_ammo", "grenade smoke_paradrop_ammo_heavy")
# The same weapon under two names: another magazine, sight, bayonet or finish. A side that has one of them never captures the other.
# Names that differ only by an end of ENDS go together by themselves.
ENDS = re.compile(r"_(?:vet|elite|bayonet|melee|silencer|scoped|optic)$")
FAMILIES = (("mg42_inf", "mg42_inf_250"), ("ppsh", "ppsh41"), ("mp38", "mp40"), ("mp43", "sg44"), ("zb30", "zb_30lmg"),
            ("mosin", "mosin_fin"), ("mosin_s", "mosin_s_fin"), ("thompson", "thompson_50"), ("m1_carbine", "m1a1_carbine"),
            ("fg42_rifle", "fg42_sc"), ("suomi_m31", "suomi_m31r"), ("m38_carcano", "m9138_carcano"))
# Soldiers that are never on offer: what they have in their hands or on them is no equipment of a squad.
SUICIDE = ("lunge_mine weapon", "throwable_gun")
NO_MEN = ((lambda breed: breed.weapon() and breed.weapon().name in SUICIDE, "they die with their weapon"),
          (lambda breed: "tunnel_spade" in breed.things() or origin(breed) == "jap_tunneler", "tunnels: a card of its own"),
          (lambda breed: "tankman" in origin(breed) or "tankcommander" in origin(breed), "crews without their vehicle"))

ORIGINS = {}


def origin(breed):
    """The soldier that a Conquest variant (cx_...) was made from, by the first line of its file."""
    return ORIGINS.get(breed.name, breed.name).rpartition("/")[2]


def read_origins(folder):
    base = os.path.join(folder, "as64", "resource", "set", "breed")
    for path, _, files in os.walk(base):
        for file in files:
            with open(os.path.join(path, file), encoding="latin-1") as f:
                line = re.match(r"; Conquest variant of (\S+)", f.readline())
            if line:
                ORIGINS[os.path.relpath(os.path.join(path, file), base).replace("\\", "/")[:-4].lower()] = line[1].lower()


def armour(stuffs, thing):
    """mm of armour that it goes through, by its file or the one that it is made from."""
    words = thing.words
    while words:
        path = next((path for each, path in stuffs.files if each == words), None)
        text = D.plain(path) if path else ""
        found = re.search(r"\{\s*damage\s+(?:add\s+)?cumulative\s*\{\s*damage\s+(\d+)", text)
        if found:
            return int(found[1])
        parent = re.match(r'\s*\{\s*from\s+"([^"]*)"', text)
        words = parent and stuffs.words(tuple(parent[1].lower().split()), True)
    return 0


class Survey:
    """The soldiers of the squads and teams of the mode's lists, and the weapons and things of every soldier of the years' lists:
    a captured weapon can come from any enemy."""
    def __init__(self, folder):
        self.mod = C.Mod(folder, None)
        self.resource = os.path.join(folder, "resource")
        self.atlas = C.Atlas(self.resource)
        self.stuffs = D.Stuffs(self.resource)
        rules = D.Rules(self.stuffs)
        battalions, attached = C.read_battalions(self.resource, self.atlas.extra, {})
        self.breeds, self.weapons, self.things, everybody = {}, {}, set(), {}
        for year, preset in sorted(self.atlas.presets.items()):
            lists = D.Lists(self.mod, self.mod.shop(preset, self.atlas.sides), rules, year)
            for role, name in dict.fromkeys((line[1], line[2]) for one in battalions + attached if year in one["years"]
                                            for line in one["lines"] if line[1] in D.ROLES):
                squad = lists.squad(name, role)
                for man in squad.men if squad else ():
                    self.breeds[man.breed.name] = man.breed
            for card in lists.shop.cards.values():
                if "breed" in card.fields and lists.breed(card.name):
                    everybody[card.name] = lists.breed(card.name)
        for breed in list(self.breeds.values()) + list(everybody.values()):
            for name in breed.things():
                thing = self.stuffs.find(name)
                self.things.add(name)
                if thing.is_weapon():
                    self.weapons[name] = thing


def surveys(folder):
    """What both versions of the mod have: AS64 with its own tunnels, where the Tunnel Diggers are other soldiers without a tunnel spade,
    and AS64 without them. One file of lists serves both."""
    both = Survey(folder)
    C.ACTIVE_MODS.discard("as64_tunnels")
    try:
        without = Survey(folder)
    finally:
        C.ACTIVE_MODS.add("as64_tunnels")
    both.breeds.update((name, breed) for name, breed in without.breeds.items() if name not in both.breeds)
    both.weapons = {**without.weapons, **both.weapons}
    both.things |= without.things
    return both


def families(survey):
    """Each family with all weapons of the squads that belong to it."""
    found = {}
    for name, weapon in sorted(survey.weapons.items()):
        plain = name.replace(" weapon", "")
        while ENDS.search(plain):
            plain = ENDS.sub("", plain)
        # A rifle with a telescope is no rifle for everybody.
        head = next((i for i, family in enumerate(FAMILIES) if plain in family), None)
        found.setdefault((weapon.kind(), head if head is not None else plain), []).append(name)
    return [names for _, names in sorted(found.items(), key=lambda each: each[1]) if len(names) > 1]


def build(folder):
    survey = surveys(folder)
    read_origins(folder)
    stuffs, lines, notes = survey.stuffs, [], []
    there = {name: stuffs.find(name) for name in survey.things}

    def used(name):
        if stuffs.find(name).name in there:
            return True
        notes.append("%s: no soldier has it" % name)
        return False

    lines.append("\t{equipment")
    lines.append("\t\t; Anti-tank weapons thrown by hand: the price by the armour that they go through")
    done = set()
    by_hand = {stuffs.find(name).name: value for name, value in AT_BY_HAND.items()}
    group_by_hand = {stuffs.find(name).name for name in GROUPS}
    for name in sorted(there):
        if (there[name].group() == "anti_tank" or name in by_hand) and name not in group_by_hand:
            mm, why = by_hand.get(name) or (armour(stuffs, there[name]), "")
            _, price, man = next(tier for tier in AT_TIERS if mm <= tier[0])
            lines.append('\t\t{item "%s" {group "anti_tank"} {price %d}%s}\t; %s' %
                         (name, price, " {man %d}" % man if man else "", why or "%d mm" % mm))
            done.add(name)
    lines.append("\t\t; One-shot launchers: the price by their range")
    for name, price in LAUNCHERS.items():
        if used(name):
            lines.append('\t\t{item "%s" {group "launcher"} {price %d}}' % (stuffs.find(name).name, price))
            done.add(stuffs.find(name).name)
    lines.append("\t\t; What the tags do not say")
    for name, group in GROUPS.items():
        if used(name):
            lines.append('\t\t{item "%s" {group "%s"}}' % (stuffs.find(name).name, group))
            done.add(stuffs.find(name).name)
    lines.append("\t\t; Tools and bandages")
    for name, (group, price) in TOOLS.items():
        if used(name):
            lines.append('\t\t{item "%s" {group "%s"}%s}' % (name, group, "" if price is None else " {price %d}" % price))
            done.add(name)
    lines.append("\t\t; Who has one keeps it, and nobody else gets one")
    for name in NEVER:
        if used(name):
            line = '{item "%s" {group "none"}}' % stuffs.find(name).name
            # Nobody has a tunnel spade where AS64's own tunnels are on.
            lines.append('\t\t' + ('(mod not "as64_tunnels" %s)' % line if name == "tunnel_spade" else line))
            done.add(stuffs.find(name).name)
    lines += ["\t}", "", "\t; One weapon under several names"]
    for names in families(survey):
        lines.append("\t{same_weapon %s}" % " ".join('"%s"' % name for name in names))
    carriers = sorted(name for name, breed in survey.breeds.items() if breed.special() and breed.special() is not breed.weapon() and
                      breed.special().kind() != "sniper")
    lines += ["", "\t; Their special weapon is not in their hands: a PIAT or a rocket launcher beside a rifle"]
    lines += ['\t{soldier "%s" {special}}\t; %s' % (name, survey.breeds[name].special().name) for name in carriers]
    for test, why in NO_MEN:
        names = sorted(name for name, breed in survey.breeds.items() if test(breed))
        if names:
            lines += ["", "\t; Never on offer: %s" % why, "\t{no_men"] + ['\t\t"%s"' % name for name in names] + ["\t}"]
    left = sorted(name for name, thing in there.items() if name not in done and not thing.is_weapon() and thing.group() == "none")
    notes.append("no group, so never on offer: " + ", ".join(left))
    return lines, notes


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("mod")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    path = os.path.join(args.mod, "as64", "resource", "set", "multiplayer", "conquest", "designer_lists.set")
    text = ""
    if os.path.isfile(path):
        with open(path, encoding="utf-8", newline="") as f:
            text = f.read()
    lines, notes = build(args.mod)
    new = HEAD + "\n".join(lines) + "\n}\n"
    for note in notes:
        print("NOTE     " + note)
    if args.check:
        print("up to date" if new == text else "designer_lists.set is not up to date: run make_designer.py")
        return int(new != text)
    if new != text:
        with open(path, "w", encoding="utf-8", newline="") as f:
            f.write(new)
    print("designer_lists.set: %s, %d lines" % ("written" if new != text else "no change", len(lines)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
