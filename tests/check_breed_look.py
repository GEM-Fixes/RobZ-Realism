"""Every icon and nation that a breed gives to breed_look has its macro in breed_macros.inc, and the macro writes that name.

breed_look calls breed_icon_<icon> and breed_nation_<nation> (who takes part in the Auto charge of AS64's close combat). The game
ends on a macro that does not exist, so a new icon or nation needs its line there first.

    python tests/check_breed_look.py [mod folder]            exit 1 when one is missing
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
MOD = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "robz realism mod 1.31.0"
CALL = re.compile(r'\("breed_look"((?:[^()\n]|\([^()\n]*\))*)\)')
WORDS = {"icon": "icon", "nation": "nationality"}


def read(path):
    return re.sub(r";[^\n]*", "", path.read_text(encoding="latin-1"))


def main():
    macros = read(MOD / "resource/set/breed/breed_macros.inc")
    known = {word: set() for word in WORDS}
    faults = calls = 0
    for word, name, field, value in re.findall(r'\(define "breed_(icon|nation)_([^"]+)" \{(\w+) "?([^"}\s]+)', macros):
        known[word].add(name)
        if field != WORDS[word] or value != name:
            print(f"breed_{word}_{name}: writes {{{field} {value}}}")
            faults += 1
    # Icons of two kinds of troops: their macro calls one more, by the nation.
    defined = set(re.findall(r'\(define "([^"]+)"', macros))
    by_nation = dict(re.findall(r'\(define "breed_icon_([^"]+)"[^\n]*\("(\w+_)%nation"\)', macros))
    for folder in ("resource", "as64/resource"):
        for path in sorted((MOD / folder / "set/breed").rglob("*")):
            if path.suffix not in (".set", ".inc"):
                continue
            for call in CALL.findall(read(path)):
                calls += 1
                icon, nation = (re.search(r'\b%s\("?([^")]*)' % word, call) for word in WORDS)
                if icon and nation and icon[1] in by_nation and by_nation[icon[1]] + nation[1] not in defined:
                    print(f"{path.relative_to(MOD)}: no macro {by_nation[icon[1]]}{nation[1]}")
                    faults += 1
                for word in WORDS:
                    used = re.search(r'\b%s\("?([^")]*)"?\)' % word, call)
                    if not used or used[1] not in known[word]:
                        print(f"{path.relative_to(MOD)}: no macro for {word}({used[1] if used else ''})")
                        faults += 1
    print(f"{calls} calls, {faults} faults")
    return 1 if faults or not calls else 0


if __name__ == "__main__":
    sys.exit(main())
