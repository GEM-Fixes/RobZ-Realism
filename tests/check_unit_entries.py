"""Finds vehicles, guns and mortars that a buy card brings and that have no entry of their own in the list of that year.

Why it matters: the engine looks an entity up in the unit list by its own name (GetUnitCard, src/game/multiplayer/mp_unit.cpp).
Without an entry the vehicle costs no army points, gives no score when it is destroyed, and captures with the weight 1.0.
An entry that only sets the capture weight (robz_capture_weight.inc) is not enough: army points stay at the engine's 1, score at 0.

The program reads each year as the game does: the preset file resource/set/multiplayer/games/presets_<year>.inc names the
list ({apply}) and the tags that are sold ({unitset}); the list is read with its includes and macros in the file order, and a
repeated name changes the first entry. Only the cards that this year sells are looked at, and the cards that Conquest adds
(set/multiplayer/conquest/<list>.set and <list>_pacific.set).

Fails (exit code 1) on:
  MISSING  a sold card brings a vehicle without an entry
  WEIGHT   the entry has a capture weight only, no score and no army points
  SHOWN    an entry of the macro "extra" can be bought or is counted (it has a button, an army or a year tag)
Repair: add {"<vehicle>" ("extra" t() sc(<score>) cw(<capture weight>) cp(<army points>))} below the card, with the figures of
the base vehicle in the same year, once in each list.

    python tests/check_unit_entries.py [mod folder] [--cards]

--cards writes every sold card of every year with all its fields instead, one per line: compare two of these outputs to prove
that a change left a list alone. Reads the mod only, never the game's own files.
"""
import pathlib
import re
import sys

YEARS = ("41", "42", "43", "44", "45", "44-45")
UNITS = "set/multiplayer/units/"
CONQUEST = "set/multiplayer/conquest/"
GAMES = "set/multiplayer/games/"
ARMIES = {"ger", "ger_ss", "ger2", "jap", "axis_minor", "usa", "eng", "rus", "rus_guard"}

TOKEN = re.compile(r'\s+|;[^\n]*|"((?:\\.|[^"\\])*)"|([{}()])|([^\s{}()";]+)', re.S)
CALL_WORD = re.compile(r'\s*([A-Za-z0-9_]+)\(')


class Reader:
    """Reads an SDL file with (include ...), (define ...) and macro calls into nested lists."""

    def __init__(self, mod):
        # as64/resource is read over resource: a file with the same path replaces the other one.
        self.roots = [mod / "as64" / "resource", mod / "resource"]
        self.macros = {}
        self.texts = {}

    def has(self, key):
        return any((r / key).is_file() for r in self.roots)

    def text(self, key):
        if key not in self.texts:
            path = next((r / key for r in self.roots if (r / key).is_file()), None)
            if path is None:
                raise SystemExit(f"No such file in the mod: {key}")
            self.texts[key] = path.read_bytes().decode("latin-1")
        return self.texts[key]

    def file(self, key):
        self.macros = {}
        out = []
        self.parse(self.text(key), 0, key, out, 0)
        return out

    @staticmethod
    def params(source, i):
        """The parameters of a call from `i` on, and the index behind the call's closing bracket."""
        found = {}
        while True:
            while (m := re.compile(r'\s+|;[^\n]*').match(source, i)):
                i = m.end()
            if source[i] == ")":
                return found, i + 1
            m = CALL_WORD.match(source, i)
            if not m:
                raise SystemExit(f"Cannot read the call near: {source[i:i + 80]!r}")
            end = source.index(")", m.end())  # the engine ends a value at the first bracket
            found[m.group(1)] = source[m.end():end]
            i = end + 1

    @staticmethod
    def fill(body, params):
        for name in sorted(params, reverse=True):  # the longest of two names with the same start first
            body = body.replace("%" + name, params[name])
        return body

    def parse(self, source, i, key, out, depth):
        """Appends the items from `i` on to `out`; stops behind the bracket that closes them. Blocks are lists, words are text."""
        if depth > 40:
            raise SystemExit(f"Macros or includes call each other in a circle: {key}")
        while i < len(source):
            m = TOKEN.match(source, i)
            if not m:
                raise SystemExit(f"{key}: cannot read {source[i:i + 60]!r}")
            i = m.end()
            text, sign, word = m.groups()
            if text is not None or word is not None:
                out.append(text if text is not None else word)
            elif sign == "{":
                block = []
                i = self.parse(source, i, key, block, depth + 1)
                out.append(block)
            elif sign == "}":
                return i
            elif sign == "(":
                i = self.command(source, i, key, out, depth)
        return i

    def command(self, source, i, key, out, depth):
        m = re.compile(r'\s*(define|include|mod)?\s*(?:not\s*)?"([^"]+)"').match(source, i)
        if not m:
            raise SystemExit(f"{key}: cannot read the call {source[i:i + 60]!r}")
        kind, name = m.groups()
        if kind == "define":
            end = self.close(source, m.end())
            self.macros[name] = source[m.end():end - 1]
            return end
        if kind == "mod":  # content for a mod or a feature that is on: read, as with AS64 Enhanced
            end = self.close(source, m.end())
            self.parse(source[m.end():end - 1], 0, key, out, depth + 1)
            return end
        params, i = self.params(source, m.end())
        if kind == "include":
            where = name.lstrip("/") if name.startswith("/") else key.rsplit("/", 1)[0] + "/" + name
            self.parse(self.fill(self.text(where), params), 0, where, out, depth + 1)
        elif name in self.macros:
            self.parse(self.fill(self.macros[name], params), 0, key, out, depth + 1)
        else:
            raise SystemExit(f'{key}: no macro "{name}"')
        return i

    @staticmethod
    def close(source, i):
        """The index behind the bracket that closes the one before `i`."""
        depth = 1
        while depth:
            m = TOKEN.match(source, i)
            depth += {"(": 1, ")": -1}.get(m.group(2), 0)
            i = m.end()
        return i


def preset(reader, year):
    """The list file and the tags that the presets of `year` name."""
    source = re.sub(r";[^\n]*", "", reader.text(f"{GAMES}presets_{year}.inc"))
    lists = set(re.findall(r'\{apply\s+"([^"]+)"', source))
    tags = set(re.findall(r'\{unitset\s*\{value\s+"([^"]+)"', source))
    if len(lists) != 1 or len(tags) != 1:
        raise SystemExit(f"presets_{year}.inc: one list and one set of tags expected, found {lists} and {tags}")
    return lists.pop(), set(tags.pop().lower().split("|"))


def entries(reader, key):
    """A unit list as the engine holds it: name -> fields. A repeated name changes the first entry; tags add up (-tag removes)."""
    units = {}
    for top in reader.file(key):
        for item in top[1:]:
            if not isinstance(item, list) or not item or not isinstance(item[0], str):
                continue
            unit = units.setdefault(item[0].lower(), {"tags": []})
            for field in item[1:]:
                if not isinstance(field, list) or not field:
                    continue
                words = " ".join(str(x) for x in field[1:])
                if field[0] == "tags":
                    for tag in words.lower().split():
                        if tag.startswith("-"):
                            unit["tags"] = [t for t in unit["tags"] if t != tag[1:]]
                        elif tag not in unit["tags"]:
                            unit["tags"].append(tag)
                else:
                    unit[field[0]] = words
    return units


def conquest_cards(reader, name, units):
    """The cards that only Conquest sells beside the list `name` (loadConquestUnits); a name that the list has is passed over."""
    added = {}
    for suffix in ("", "_pacific"):
        key = f"{CONQUEST}{name}{suffix}.set"
        if reader.has(key):
            for card, unit in entries(reader, key).items():
                if card not in units:
                    added.setdefault(card, unit)
    return added


def brought(name, unit):
    """The names in the content of a card, as eGamePlayer::SpawnUnit reads them."""
    for word in unit.get("content", "*").replace("(", " ").replace(")", " ").split():
        part, _, count = word.partition(":")
        if count != "0":
            yield name if part.startswith("*") else part.lower()


def main():
    arguments = [a for a in sys.argv[1:] if not a.startswith("--")]
    default = pathlib.Path(__file__).resolve().parents[1] / "robz realism mod 1.31.0"
    reader = Reader(pathlib.Path(arguments[0]) if arguments else default)
    faults = {}
    for year in YEARS:
        file, tags = preset(reader, year)
        units = entries(reader, f"{UNITS}{file}.set")
        sold = {n: u for n, u in units.items() if tags & {n, *u["tags"]} and "button" in u and "not_for_sale" not in u}
        if "--cards" in sys.argv:
            for name, unit in sold.items():
                fields = " ".join(f"{k}={' '.join(v) if k == 'tags' else v}" for k, v in sorted(unit.items()))
                print(f"{year} {name} | {fields}")
            continue
        extra = conquest_cards(reader, file, units)
        known = {**extra, **units}
        parts = set()
        for card, unit in (*sold.items(), *extra.items()):
            # A Conquest card with the tag cq_hull lends its figures to a vehicle that has a capture weight only.
            lends = card in extra and "cq_hull" in unit["tags"]
            for part in dict.fromkeys(brought(card, unit)):
                parts.add(part)
                own = (known if card in extra else units).get(part)
                where = card + (" [Conquest]" if card in extra else "")
                if own is None:
                    faults.setdefault(("MISSING", part), {}).setdefault(year, []).append(where)
                elif not lends and not {"breed", "cp", "score", "content"} & own.keys():
                    faults.setdefault(("WEIGHT", part), {}).setdefault(year, []).append(where)
        for name, unit in units.items():
            if "content" not in unit and "breed" not in unit and "button" not in unit and (
                    set(unit["tags"]) & (tags | ARMIES)):
                faults.setdefault(("SHOWN", name), {}).setdefault(year, []).append(" ".join(unit["tags"]))
        print(f"{year:6} {file:12} {len(units):5} entries, {len(sold):5} cards sold, {len(extra):4} more in Conquest, {len(parts):4} names in their content")
    for (kind, part), years in sorted(faults.items()):
        print(f"{kind:8} {part}")
        for year, cards in years.items():
            print(f"           {year:6} {', '.join(cards)}")
    if "--cards" not in sys.argv:
        print(f"{len(faults)} faults" if faults else "Every vehicle of every card has its own entry")
    return bool(faults)


if __name__ == "__main__":
    sys.exit(main())
