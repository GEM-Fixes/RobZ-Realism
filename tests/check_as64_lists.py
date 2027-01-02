"""Checks the lists of as64/resource/set/as64 and the mod.info files for control lists, (mod ...), (include ...), (define ...), and for
missing brackets.

AS64 reads these files strictly. One control list, and it refuses the whole file with a line in game.log: in dig_in.set that
took Dig in out of the Spread rule wheel (1.31.8, 1.31.9). A condition belongs in a file that the game reads the usual way.

works.set and tunnels.set are read another way (AS64 with its own tunnels): an (include ...) is allowed there, but these files are
read before the switches are known, so (mod "as64_tunnels" ...) and (mod "as64_burst_mode" ...) make AS64 refuse the whole file.

    python tests/check_as64_lists.py [mod folder]            exit 1 when a file has a fault
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
MOD = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "robz realism mod 1.31.0"
TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|;[^\n]*|\(\s*mod\s+(?:not\s+)?"[^"\n]*"|[(){}]|\n')
LAYERED = {"works.set", "tunnels.set"}          # AS64 puts these files of all mods together
NOT_KNOWN_YET = {"as64_tunnels", "as64_burst_mode"}


def check(text, is_layered):
    """The first control list that AS64 does not take, and a bracket without its other half: [(line, what is wrong)]."""
    line, depth, control, faults = 1, 0, False, []
    for token in TOKEN.findall(text):
        if token == "\n":
            line += 1
        elif token in "{}":
            depth += 1 if token == "{" else -1
            if depth < 0:
                return faults + [(line, "a } too many, AS64 refuses the whole file")]
        elif token.startswith("(") and not control:
            mod = token.split('"')[1].lower() if '"' in token else ""
            if not is_layered:
                faults.append((line, "control list, AS64 refuses the whole file"))
                control = True
            elif mod in NOT_KNOWN_YET:
                faults.append((line, f'(mod "{mod}" ...) is not known yet here, AS64 refuses the whole file'))
                control = True
    return faults + ([(line, "a } is missing, AS64 refuses the whole file")] if depth else [])


def main():
    files = sorted((MOD / "as64/resource/set/as64").glob("*.set")) + [MOD / "mod.info", MOD / "as64/mod.info"]
    files = [file for file in files if file.is_file()]
    faults = 0
    for file in files:
        for line, text in check(file.read_text(encoding="utf-8", errors="replace"), file.name in LAYERED):
            print(f"{file.relative_to(MOD)}:{line}: {text}")
            faults += 1
    print(f"{len(files)} files, {faults} faults")
    return 1 if faults else 0


if __name__ == "__main__":
    sys.exit(main())
