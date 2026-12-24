"""Compares as64/resource/set/as64/barrage.set (the weapons that AS64 counts as artillery) with the weapon files.

Fails when the list names a weapon that has no file, names one twice, or when a vehicle or gun has a weapon that looks
like artillery (range over 250 m, {aimtype curved} or {burst ... {noaiming}}) and that the list does not name, neither
as a weapon nor under "never". Reads the mod only, never the game's own files.

    python tests/check_barrage_list.py [mod folder]
"""
import pathlib
import re
import sys

RANGE_M = 250


def text(path):
    return re.sub(r";[^\n]*", "", path.read_text(encoding="utf-8", errors="replace"))


def close(source, start):
    """The index behind the bracket that closes the one at `start`."""
    pairs = {"(": ")", "{": "}"}
    depth = 0
    for i in range(start, len(source)):
        if source[i] == source[start]:
            depth += 1
        elif source[i] == pairs[source[start]]:
            depth -= 1
            if depth == 0:
                return i + 1
    return len(source)


class Stuff:
    def __init__(self, folder):
        self.files = {}
        self.macros = {}
        for path in sorted(p for p in folder.rglob("*") if p.is_file()):
            tokens = frozenset(t for t in path.name.lower().split(".") if t)
            self.files[tokens] = path
            source = text(path)
            for found in re.finditer(r'\(define "([^"]+)"', source):
                whole = source[found.start():close(source, found.start())]
                self.macros[found.group(1)] = whole[found.end() - found.start():-1]

    def find(self, name):
        """The weapon files whose name holds every word of `name`, as the engine looks them up."""
        words = set(name.lower().split())
        return [path for tokens, path in self.files.items()
                if words <= tokens and not tokens & {"ammo", "pattern", "bullet"}]

    def expand(self, source, depth=0):
        source = re.sub(r'\(define "', "(\x00", source)
        def put(found):
            body = self.macros.get(found.group(1))
            return found.group(0) if body is None or depth > 6 else self.expand(body, depth + 1)
        return re.sub(r'\("([^"]+)"[^()]*\)', put, source)

    def resolve(self, path, depth=0):
        source = self.expand(text(path))
        base = re.search(r'\{from "([^"]+)"', source)
        if base and depth < 6:
            words = set(base.group(1).lower().split())
            for tokens, other in self.files.items():
                if words <= tokens and other != path:
                    return self.resolve(other, depth + 1) + source
        return source


def looks_like_artillery(source):
    aim = re.findall(r"\{aimtype\s+(\w+)", source, re.I)
    # {range <best> <furthest>}: the first number is the range the crew fires at.
    ranges = re.findall(r"\{(?:aim)?range\s+([\d.]+)", source, re.I)
    metres = float(ranges[-1]) if ranges else 0.0
    return bool(re.search(r"\{noaiming\}", source, re.I)) or aim[-1:] == ["curved"] or metres > RANGE_M


def main(argv):
    root = pathlib.Path(__file__).resolve().parents[1]
    mod = pathlib.Path(argv[0]) if argv else next(p for p in root.glob("robz realism mod *") if (p / "as64").is_dir())
    source = text(mod / "as64/resource/set/as64/barrage.set")
    listed = {}
    problems = []
    for kind, names in re.findall(r"\{(weapons|never)\b([^{}]*)\}", source):
        for name in re.findall(r'"([^"]+)"', names):
            if name in listed:
                problems.append(f"{name}: listed twice")
            listed[name] = kind
    stuff = Stuff(mod / "resource/set/stuff")
    known = set()
    for name in listed:
        found = stuff.find(name)
        known.update(found)
        if len(found) != 1:
            problems.append(f"{name}: {len(found)} weapon files")
    used = {}
    for path in sorted((mod / "resource/entity/-vehicle").rglob("*.def")):
        for name in re.findall(r'\{weapon\s+"([^"]+)"', text(path)):
            used.setdefault(name.lower(), path.name)
    checked = 0
    for name, where in sorted(used.items()):
        for path in stuff.find(name)[:1]:
            checked += 1
            if path not in known and looks_like_artillery(stuff.resolve(path)):
                problems.append(f"{name} ({where}): looks like artillery, but the list does not name it")
    for problem in problems:
        print(problem)
    print(f"{len(listed)} listed, {checked} vehicle weapons checked, {len(problems)} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
