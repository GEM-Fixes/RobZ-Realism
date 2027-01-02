"""How well every soldier fights hand to hand: the level of the ability "melee" in every breed follows the rule of this file.

    python tests/check_breed_melee.py [mod folder]          exit 1 when a breed has another level or no level
    python tests/check_breed_melee.py [mod folder] --fix    writes the levels, and the swords and Auto charge tags of this file
    python tests/check_breed_melee.py [mod folder] --list   every breed with its level and the reasons, as a table

The rule: TRAINING (the level of the soldier's main weapon) + 1 for a unit of UNITS (once, not for militia) - 1 for a task of
TASKS, at least 2. Tank crews, vehicle supporters and charge troops have the numbers of their macros. Every Japanese soldier has
1 more than the same man would have in another army, on top of all that. Nobody has more than 7.
A Conquest variant (as64/, "; Conquest variant of ...") always has the level and the tags of its soldier.

Where the level stands: the macros of breed_soldier.inc hold TRAINING, and already the 1 less of machine gunners and assistants.
A breed that the macro does not fit has a line {"melee" lvl_N} after it: the game reads a perk that comes twice into one place,
the last one counts. --fix writes, changes and removes these lines, so a new breed needs only its soldier macro and a run of it.
Run it also after tests/conquest/experience.py, balance.py or variety.py wrote new variants.
"""
import functools
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tests" / "conquest"))
import check_conquest_data as data  # noqa: E402  RobZ's own reader of the .set files

# ---- the rule --------------------------------------------------------------------------------------------------------
# Level of his main weapon -> close combat. AS64 knows four kinds of men: 1 and 2, 3, 4 (the soldier of the line), 5, and 6 to 8.
TRAINING = {1: 2, 2: 2, 3: 3, 4: 4, 5: 5, 6: 5, 7: 6}
LEADER = {**TRAINING, 6: 6}     # the leader of a squad of level 5 stays above his men
CREW = {"crew_1": 3, "crew_2": 3, "crew_3": 4, "crew_4": 4, "support_1": 3, "support_2": 4}    # trained as infantry, once

# One more. The reason, the test of the path <side>/<breed>, of the nation and of the icon; the first that fits counts.
UNITS = (
    ("Finland: forest fighting, knife and submachine gun", r"", r"^fin$", r""),
    ("Australia and New Zealand: bayonet charges", r"", r"^anzac$", r""),
    ("Gurkhas: kukri", r"/gurk_", r"", r""),
    ("Guards", r"^rus_guard/", r"", r""),
    ("mountain troops", r"geb|alpini|_alp_|rom_(mtn|vdm)_", r"", r""),
    ("combat engineers", r"(_|/|fj_)(pio|pioneer|sturmpio)\d?(_|$)|guast|sapper_(rifle|smg|sl)|engineer|/skg_|paraeng", r"", r""),
    ("scouts", r"^rus/.*scout", r"", r""),
    ("assault grenadiers", r"sturmgren", r"", r""),
    ("shock troops", r"", r"", r"^smg3$"),
    ("landing and parachute troops", r"marine|paramar|abn_|para|fallschirm|/fj_|_fj_|commando|devil_brig|raider|ranger|sas_|snlf", r"", r""),
    ("landing and parachute troops", r"^(?!.*/airl_)", r"^(?!ger)", r"^(elite|devil|stormtrooper)"),    # the glider infantry is trained as infantry
    ("landing and parachute troops", r"", r"^ger$", r"^elite"),
)
# One less: what he learned is another trade, and his weapon is no help. The reason and the test of the path; also by weapon and icon, see task().
ASSISTANT = r"asst|assist|ammo|_as\d*$|_load$"
TASKS = (
    ("anti-tank man", r"panzershreck6|(at_rifle|bazooker|pzgren_at)2|((at_?rifle|[/_]atr|baz|piat|hreck|m18|boys|at).*(%s))" % ASSISTANT),
    ("radio man", r"radio"),
    ("sniper", r"sniper"),
    ("flamethrower man", r"flam"),
    ("mortar man", r"mortar|_mor_|mort_as"),
    ("machine gunner", r"(mg|mgun|bren|bar|dp|[/_]raider|para3b?_|paramarine3_).*(%s)|(mg|dp)as$|/skg_ma$" % ASSISTANT),
)
TASK_ICONS = {"at_rifle": "anti-tank man", "bazooker": "anti-tank man", "medics": "medic", "radioman": "radio man", "sniper": "sniper",
              "flamer": "flamethrower man", "mg": "machine gunner"}
NO_TASK = ("jap/otsu_rifle",)        # a rifleman who digs; only his icon is that of a machine gunner
LEADERS = re.compile(r"(^|_)(sl\d*|squadleader\d*|sqldr|sqlead\d|leader|sgt|2ic|sic|cpl|oficer|officer|plt)(_|$)|slassist|pzg?_asst_pf|raiderchad")

# Auto charge (see breed_macros.inc): most soldiers have it by their icon or nation, these by their name. Only troops whose trade is the
# assault at close range: assault grenadiers, the German and Italian assault pioneers, and the scouts of the Guards, as the other Soviet
# scouts have it by their icon. Of them only the men with a rifle or a submachine gun. Whoever has a task of TASKS or belongs to a gun or a
# vehicle does not leave it by himself: where his icon or nation gives him the tag, his breed takes it away. A player can switch it on for
# him. Machine gunners and others with a heavy weapon need no line, AS64 leaves them out itself.
CHARGES = re.compile(r"^mp/ger.*(sturmgren|pio(\d|_|$)|/skg_)|guast|guard_recon")
# The Japanese squad leaders and officers, all with a sword.
SWORD = ("oficer", "jap_officer", "super_officer", "squadleader", "jap_squadleader", "squadleader2", "jap_squadleader2",
         "sqlead2_44smg", "sqlead2_y42", "otsu_sl", "ki_sl", "jap_snlf_type100_44")

SOLDIER = re.compile(r'\("(?:soldier|assistant|crew|support)_[^\n]*')
CALL = re.compile(r'\("((?:soldier|assistant)_\w+?_(\d)|(?:crew|support)_\d)"')
MELEE = re.compile(r'(\{"melee"\s+"?lvl_)(\d)')
CHARGE_LINE = '\t{tags "as64_auto_charge"}\t; assault troops: in AS64\'s close combat an AI player\'s man charges by himself\n'
STAYS_LINE = '\t{tags "-as64_auto_charge"}\t; he stays at his gun or with the man he helps: no charge by himself in AS64\'s close combat\n'
SWORD_LINES = ('\t\t(mod "as64_close_combat"\t; his sword, for AS64\'s close combat only: no other game has a blow for it\n'
               '\t\t\t{item "gunto"}\n\t\t)\n')


def read(path):
    return path.read_bytes().decode("latin-1")


def uncommented(text):
    return re.sub(r";[^\n]*", "", text)


class Mod:
    def __init__(self, folder):
        self.root = folder / "resource"
        self.base = self.root / "set/breed"
        self.variants = folder / "as64/resource/set/breed"
        self.kinds = {}
        for path in (self.root / "set/stuff").rglob("*"):
            parts = path.relative_to(self.root / "set/stuff").parts
            if parts[0] in ("rifle", "smg", "mgun", "pistol", "bazooka", "flame") and path.suffix in ("", ".weapon"):
                self.kinds[path.name.split(".")[0].lower()] = "at" if "ptr" in parts else parts[0]
        prelude = data.Reader(str(self.root))
        prelude.open("/set/breed/breed_macros.inc")
        prelude.tree()
        self.defines = prelude.defines

    def parse(self, path, text=None):
        """The block of a breed with every macro written out. The files that a variant includes stand in the folder of its soldier."""
        reader = data.Reader(str(self.root))
        reader.defines = dict(self.defines)     # breed_macros.inc is read once, not for each of the 7000 files
        text = (text or read(path)).replace('(include "/set/breed/breed_macros.inc")', "")
        place = self.base / path.relative_to(self.variants) if self.variants in path.parents else path
        reader.stack.append(data.Source(text, str(place)))
        return next(b for b in reader.tree() if isinstance(b, data.Block))

    def weapons(self, block):
        """The kinds of his weapons. A man with a Panzerfaust is a rifleman."""
        found = []
        for item in (i.values[0].lower() for i in block.get("inventory").blocks if i.name == "item"):
            words = item.split()
            if words[0] in ("ammo", "mine", "grenade") or "faust" in item or "lunge" in item:
                continue
            name = next((w for w in words if w in self.kinds), None)
            if name:
                found.append("mgun" if name.startswith("bar_") else self.kinds[name])
        return found

    @functools.lru_cache(None)
    def source(self, name):
        """The file that holds the soldier: an alias or a copy includes another one."""
        path = self.base / (name + ".set")
        text = uncommented(read(path))
        for other in re.findall(r'\(include "(/set/breed/mp/[^"]+)"\)', text):
            return self.root / other[1:]
        return path


def skill(block, name):
    found = next((b.values[0] for b in reversed(block.get("perks").blocks) if b.name == name and b.values), "")
    return int(found[4:]) if found.startswith("lvl_") else 0


def task(path, icon, weapons):
    if path in NO_TASK:
        return None
    for kind, reason in (("at", "anti-tank man"), ("bazooka", "anti-tank man"), ("flame", "flamethrower man")):
        if kind in weapons:
            return reason
    for key, reason in TASK_ICONS.items():
        if icon == "mg2_eng" and key == "mg" or re.fullmatch(key + r"s?\d*", icon):
            return reason
    return next((reason for reason, test in TASKS if re.search(test, path)), "machine gunner" if "mgun" in weapons else None)


def rule(mod, name, block, code):
    """The level of a soldier and the reasons for it."""
    level, why = trade(mod, name, block, code)
    if name.startswith("mp/jap/"):
        return min(level + 1, 7), why + ["+1 Japan"]
    return level, why


def trade(mod, name, block, code):
    """The same without the army he belongs to."""
    path, last = name[3:], name.rsplit("/", 1)[1]
    icon, nation = block.value("icon", ""), block.value("nationality", "")
    call = CALL.search(code)
    if "soldier_charge_" in code:
        return (4 if "soldier_charge_1" in code else 6), ["charge troops"]     # 7 with the 1 of Japan; level 1: hastily trained men
    if call and not call[2]:
        return CREW[call[1]], ["crew"]
    weapons = mod.weapons(block)
    own = next((w for w in weapons if w in ("rifle", "smg", "pistol")), None)
    training = int(call[2]) if call else skill(block, own) if own and not {"mgun", "at", "bazooka"} & set(weapons) else max(
        skill(block, w) for w in ("pistol", "smg", "mgun", "rifle"))
    training = min(max(training, 1), 7)
    if icon.startswith("tankman"):      # without the macro
        return CREW["crew_3" if training > 3 else "crew_1"], ["crew"]
    leads = bool(LEADERS.search(last)) or icon.startswith(("squadleader", "officer", "oficer"))
    less = None if leads else task(path, icon, weapons)
    level, why = (LEADER if leads else TRAINING)[training], ["level %d" % training] + ["leader"] * leads
    more = training > 1 and next((u[0] for u in UNITS if re.search(u[1], path) and re.search(u[2], nation) and re.search(u[3], icon)), None)
    if more:
        level += 1
        why.append("+1 " + more)
    if less:
        level -= 1
        why.append("-1 " + less)
    return min(max(level, 2), 7), why


def tags(block):
    """His tags for AS64. "-" before a tag takes it away."""
    found = set()
    for tag in " ".join(v for b in block.blocks if b.name == "tags" for v in b.values).split():
        (found.discard if tag[0] == "-" else found.add)(tag.lstrip("-"))
    return {t for t in found if t.startswith("as64_")}


def charge_line(name, why, weapons):
    """The line that his breed needs beside the macro breed_look, which gives the tags of his icon and nation."""
    if any(w.startswith("-1") or w == "crew" for w in why):
        return STAYS_LINE if {"rifle", "smg"} & set(weapons) and not {"mgun", "at", "bazooka", "flame"} & set(weapons) else None
    return CHARGE_LINE if CHARGES.search(name) else None


def is_right(line, found):
    if line == STAYS_LINE:
        return "as64_auto_charge" not in found or "as64_no_charge" in found     # the second one is stronger
    return line is None or "as64_auto_charge" in found


def put_level(text, level, why, standard):
    """The text of a base breed with the level: in its own line, or none where the macro has the same one."""
    lines = text.split("\n")
    at = next((i for i, l in enumerate(lines) if SOLDIER.search(l.split(";")[0])), None)
    if at is None:
        return MELEE.sub(r"\g<1>%d" % level, text)
    own = at + 1 < len(lines) and '{"melee"' in lines[at + 1].split(";")[0]
    if own:
        del lines[at + 1]
    if level != standard:
        reasons = ", ".join(w for w in why if not w.startswith("level "))
        lines.insert(at + 1, '\t\t{"melee" lvl_%d}\t; close combat: %s' % (level, reasons))
    return "\n".join(lines)


def put_tag(text, line):
    """After the macro breed_look: the later tag counts."""
    text = text.replace(CHARGE_LINE, "").replace(STAYS_LINE, "")
    return re.sub(r'(?m)^(\t\("breed_look"[^\n]*\n)', lambda m: m[1] + line, text, count=1)


def put_sword(text):
    return re.sub(r"(?m)^(\t\t\{in_hands )", lambda m: SWORD_LINES + m[1], text, count=1)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    mod = Mod(pathlib.Path(args[0]) if args else ROOT / "robz realism mod 1.31.0")
    fix, show = "--fix" in sys.argv, "--list" in sys.argv
    faults, soldiers, changed = [], {}, 0

    def write(path, old, new):
        nonlocal changed
        if new != old:
            path.write_bytes(new.encode("latin-1"))
            changed += 1

    for path in sorted(mod.base.rglob("*.set")):
        name = path.relative_to(mod.base).as_posix()[:-4]
        block, source = mod.parse(path), mod.source(name)
        text = read(source)
        code = uncommented(text)
        level, why = rule(mod, name, block, code)
        line, sword = charge_line(name, why, mod.weapons(block)), name.startswith("mp/jap/") and name[7:] in SWORD
        if fix and source == path or fix and "/_body/" in source.as_posix():
            new = text
            call = CALL.search(code)
            standard = None
            if call:
                macro = data.Reader(str(mod.root))
                macro.defines = dict(mod.defines)
                macro.stack.append(data.Source("{x {perks %s}}" % SOLDIER.search(code)[0].split(";")[0], name))
                standard = skill(macro.tree()[0], "melee")
            new = put_level(new, level, why, standard)
            if not is_right(line, tags(block)):
                new = put_tag(new, line)
            if sword and '"gunto"' not in code:
                new = put_sword(new)
            write(source, text, new)
            text, block = new, mod.parse(path)
        have = skill(block, "melee")
        soldiers[name] = have, tags(block), sword, line
        if have != level:
            faults.append("%s: melee %s, the rule says %d (%s)" % (name, have or "missing", level, ", ".join(why)))
        if not is_right(line, tags(block)):
            faults.append("%s: tags %s, the rule says %s" % (name, sorted(tags(block)), line.split(";")[0].strip()))
        if sword and '"gunto"' not in uncommented(text):
            faults.append("%s: no sword" % name)
        if show:
            print("\t".join((name, block.value("icon", ""), block.value("nationality", ""), str(have), ", ".join(why), " ".join(sorted(tags(block))))))

    count = 0
    for path in sorted(mod.variants.rglob("*.set")):
        name = path.relative_to(mod.variants).as_posix()[:-4]
        text = read(path)
        first = re.match(r"; Conquest variant of (\S+)", text)
        count += 1
        if not first:
            faults.append("%s: the first line does not name its soldier" % name)
            continue
        if first[1] not in soldiers:            # the soldier is in the original game's files
            level, charge_tags, sword, line = None, None, False, None
        else:
            level, charge_tags, sword, line = soldiers[first[1]]
        if fix and level:
            new = MELEE.sub(r"\g<1>%d" % level, text)
            if line and tags(mod.parse(path, text)) != charge_tags:
                new = put_tag(new, line)
            if sword and '"gunto"' not in uncommented(new):
                new = put_sword(new)
            write(path, text, new)
            text = new
        block = mod.parse(path, text)
        have = skill(block, "melee")
        if not 2 <= have <= 7:
            faults.append("%s: melee %s" % (name, have or "missing"))
        if level and have != level:
            faults.append("%s: melee %d, its soldier %s has %d" % (name, have, first[1], level))
        if charge_tags is not None and tags(block) != charge_tags:
            faults.append("%s: tags %s, its soldier %s has %s" % (name, sorted(tags(block)), first[1], sorted(charge_tags)))
        if sword and '"gunto"' not in uncommented(text):
            faults.append("%s: no sword, its soldier %s has one" % (name, first[1]))
    for fault in faults:
        print(fault, file=sys.stderr)
    print("%d breeds, %d Conquest variants, %d files written, %d faults" % (len(soldiers), count, changed, len(faults)), file=sys.stderr)
    return 1 if faults or not soldiers or not count else 0


if __name__ == "__main__":
    sys.exit(main())
