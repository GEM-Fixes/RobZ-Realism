"""Checks the lists of as64/resource/set/as64 and the mod.info files for control lists: (mod ...), (include ...), (define ...).

AS64 reads these files strictly. One control list, and it refuses the whole file with a line in game.log: in dig_in.set that
took Dig in out of the Spread rule wheel (1.31.8, 1.31.9). A condition belongs in a file that the game reads the usual way.

    python tests/check_as64_lists.py [mod folder]            exit 1 when a file has one
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
MOD = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "robz realism mod 1.31.0"
TOKEN = re.compile(r'"(?:\\.|[^"\\\n])*"|;[^\n]*|[()]|\n')


def main():
    files = sorted((MOD / "as64/resource/set/as64").glob("*.set")) + [MOD / "mod.info", MOD / "as64/mod.info"]
    files = [file for file in files if file.is_file()]
    faults = 0
    for file in files:
        line = 1
        for token in TOKEN.findall(file.read_text(encoding="utf-8", errors="replace")):
            if token == "\n":
                line += 1
            elif token in "()":
                print(f"{file.relative_to(MOD)}:{line}: control list, AS64 refuses the whole file")
                faults += 1
                break
    print(f"{len(files)} files, {faults} faults")
    return 1 if faults else 0


if __name__ == "__main__":
    sys.exit(main())
