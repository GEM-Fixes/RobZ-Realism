"""Checks that the script lines of set/interaction_entity keep their numbers, so that saves keep their running timers.

A save names a running script timer ({delay ...} and the like) by the number of its action, counted over all files that
entity.set includes, macros expanded. One action more or less in the middle moves every timer behind it: a unit in an
older save then loses its timer or runs another one. New script lines belong at the end of robz_load.inc; a second block
with the same props adds its {on ...} to the first one.

Compares the names of all actions, in their order, with tests/script_numbers.json, the list of the last packed version,
for the three ways the mod is read:
    root   the original game and AS64 Classic (resource/)
    as64   AS64 1.3.0 in Enhanced (as64/resource/ over resource/)
    older  AS64 before 1.3.0 in Enhanced: skips the lists (mod "as64_enhanced" ...)
and "as64" with "older": a save of AS64 1.2.31 is loaded in 1.3.0.

    python tests/check_script_numbers.py [mod folder]            exit 1 when a number moved
    python tests/check_script_numbers.py [mod folder] --write    makes the list anew: only when a version is packed

Reads the mod only. Files of the base game that entity.set includes are left out: they are the same in every version. A
moved number is no fault of its own, a repair in the middle can need it: then say in CHANGES.md that running timers of
older saves are lost once, and leave the list as it is until the next version is packed.
"""
import functools
import hashlib
import json
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LIST = pathlib.Path(__file__).resolve().parent / "script_numbers.json"
ENTITY_SET = "set/interaction_entity/entity.set"
CHUNK = 256
# The actions whose blocks are actions again; the blocks of every other action are data (AS64, eComplexAction).
COMPLEX = {"delay", "delay_ex", "spawn", "tear", "take_off", "spawn_human", "for_each_link", "for_each_volume",
           "with_linked_entity", "with_effector", "if"}
# The actions that a save can name: those that wait.
TIMERS = {"delay", "delay_ex", "hide", "scale", "tex_morph", "for_each_volume", "tear"}
TOKEN = re.compile(r'"[^"\n]*"|;[^\n]*|\{#[\w#-]*|[(){}]|[^\s(){};"=]+')


@functools.lru_cache(maxsize=4096)
def lex(text):
    """[(token, start, end)] without comments."""
    return [(m.group(), m.start(), m.end()) for m in TOKEN.finditer(text) if m.group()[0] != ";"]


class Script:
    """The tokens of entity.set with its includes, macros and (mod ...) lists resolved, as the game's reader does."""

    def __init__(self, folders, enhanced):
        self.files = {}
        for folder in folders:  # the later folder's file wins
            for path in (folder / "set" / "interaction_entity").rglob("*"):
                if path.is_file():
                    self.files[path.relative_to(folder).as_posix().lower()] = path
        self.folders = folders
        self.enhanced = enhanced
        self.macros = {}
        self.stack = []
        self.open(ENTITY_SET, {})

    def open(self, name, values):
        path = self.files.get(name.lower())
        if path is None:
            path = next((f / name for f in reversed(self.folders) if (f / name).is_file()), None)
        if path is not None:
            self.push(path.read_text(encoding="latin-1"), values, name.rpartition("/")[0])

    def push(self, text, values, folder):
        for key in sorted(values, key=str.lower, reverse=True):
            text = text.replace("%" + key, values[key])
        self.stack.append([text, lex(text), 0, folder])

    def values(self, frame):
        """The parameters of a macro or include, up to and with its closing bracket."""
        text, tokens, at, _ = frame
        found = {}
        if tokens[at][0].lower() == "args":
            at += 1
            index = 0
            while tokens[at][0] != ")":
                end = at
                if tokens[at][0] == "(":
                    while tokens[end][0] != ")":
                        end += 1
                found[str(index)] = text[tokens[at][1]:tokens[end][2]]
                index += 1
                at = end + 1
        while tokens[at][0] != ")":
            name = tokens[at][0]
            at += 1
            found[name] = ""
            if tokens[at][0] == "(" and tokens[at][1] == tokens[at - 1][2]:
                close = text.index(")", tokens[at][1])
                found[name] = text[tokens[at][2]:close]
                while tokens[at][1] < close:
                    at += 1
                at += 1
        frame[2] = at + 1
        return found

    def skip(self, frame, brackets="()"):
        """Past the end of the list whose inside starts at the frame's place; the place of its closing bracket."""
        depth = 1
        while depth:
            token = frame[1][frame[2]][0]
            depth += (token[0] == brackets[0]) - (token == brackets[1])
            frame[2] += 1
        return frame[2] - 1

    def __iter__(self):
        while self.stack:
            frame = self.stack[-1]
            text, tokens, at, folder = frame
            if at >= len(tokens):
                self.stack.pop()
                continue
            token = tokens[at][0]
            frame[2] = at + 1
            if token == ")":  # the end of a (mod ...) list that is read
                continue
            if token[:2] == "{#":  # a block that is switched off
                self.skip(frame, "{}")
                continue
            if token != "(":
                yield token
                continue
            word = tokens[at + 1][0]
            frame[2] = at + 2
            if word[0] == '"':
                values = self.values(frame)
                if word in self.macros:
                    body, home = self.macros[word]
                    self.push(body, values, home)
                else:
                    print("macro not found:", word)
            elif word.lower() == "include":
                name = tokens[at + 2][0][1:-1].replace("\\", "/")
                frame[2] = at + 3
                values = self.values(frame)
                self.open(name[1:] if name.startswith("/") else folder + "/" + name, values)
            elif word.lower() == "define":
                frame[2] = at + 3
                start = tokens[at + 2][2]
                self.macros[tokens[at + 2][0]] = (text[start:tokens[self.skip(frame)][1]], folder)
            elif word.lower() == "mod":
                negate = tokens[at + 2][0].lower() == "not"
                name = tokens[at + 2 + negate][0]
                frame[2] = at + 3 + negate
                if (self.enhanced and name == '"as64_enhanced"') == negate:
                    self.skip(frame)
            else:  # a calculation: one number
                self.skip(frame)
                yield "0"


def actions(folders, enhanced):
    """[(action, props of its block, event)] in the order of their numbers."""
    found = []
    kinds = []  # the open blocks: "file", "props", "actions" or "data"
    props = event = ""
    opened = False
    in_event = False
    for token in Script(folders, enhanced):
        if opened:
            opened = False
            depth = len(kinds)
            if depth == 0:
                kinds.append("file")
            elif depth == 1:
                props = token
                kinds.append("props")
            elif depth == 2:
                in_event = token.lower() == "on"
                event = ""
                kinds.append("actions" if in_event else "data")
                continue
            elif kinds[-1] == "actions":
                in_event = False
                name = token.lower()
                found.append((name, props, event.strip()))
                kinds.append("actions" if name in COMPLEX else "data")
            else:
                kinds.append("data")
            if token == "}":
                kinds.pop()
            continue
        if token == "{":
            opened = True
        elif token == "}":
            kinds.pop()
        elif in_event and len(kinds) == 3:
            event += " " + token
    return found


def chunks(found):
    names = [a[0] for a in found]
    return [hashlib.md5(" ".join(names[i:i + CHUNK]).encode()).hexdigest()[:8] for i in range(0, len(names), CHUNK)]


def main():
    arguments = [a for a in sys.argv[1:] if a != "--write"]
    mod = pathlib.Path(arguments[0]) if arguments else ROOT / "robz realism mod 1.31.0"
    root, own = mod / "resource", mod / "as64" / "resource"
    ways = {"root": actions([root], False), "as64": actions([root, own], True), "older": actions([root, own], False)}
    problems = 0
    if "--write" in sys.argv:
        info = (mod / "mod.info").read_text(encoding="latin-1")
        data = {"version": " ".join(re.findall(r"1\.\d+\.\d+", info)[:1]), "chunk": CHUNK}
        for way, found in ways.items():
            data[way] = {"actions": len(found), "hashes": "".join(chunks(found))}
        LIST.write_text(json.dumps(data, indent=1) + "\n", encoding="utf-8")
        print("written:", LIST.name)
    data = json.loads(LIST.read_text(encoding="utf-8"))
    for way, found in ways.items():
        old = data[way]
        hashes = [old["hashes"][i:i + 8] for i in range(0, len(old["hashes"]), 8)]
        now = chunks(found[:old["actions"]])
        moved = next((i * CHUNK for i, h in enumerate(hashes) if now[i:i + 1] != [h]), None)
        if moved is not None:
            problems += 1
            near = found[min(moved, len(found) - 1):moved + CHUNK] or found[-1:]
            print("%s: the numbers of version %s moved; the first change is in one of these blocks:"
                  % (way, data["version"]))
            for place in dict.fromkeys(a[1:] for a in near):
                print("    {%s {on %s" % place)
    new, older = ways["as64"], ways["older"]
    same = min(len(new), len(older))
    first = next((i for i in range(same) if new[i] != older[i]), None)
    if first is not None:
        problems += 1
        print("AS64 1.3.0 and older versions count differently from {%s {on %s: such lines belong in robz_late.inc"
              % older[first][1:])
    elif any(a[0] in TIMERS for a in new[same:] + older[same:]):
        problems += 1
        print("robz_late.inc starts a timer that only one version of AS64 has")
    print("%s actions, compared with version %s, %d problems"
          % (" / ".join(str(len(f)) for f in ways.values()), data["version"], problems))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
