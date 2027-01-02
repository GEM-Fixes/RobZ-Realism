"""Checks what tests/conquest/variety.py wrote.

    python tests/conquest/check_variety.py "<mod folder>" [--quick] [--spec "<file>"]

    python tests/conquest/check_variety.py "<mod folder>" --balance [--spec "<file>"]

    --balance runs check_balance.py with the table of --spec, for a trial copy.
    --quick leaves out the second run; --spec reads this file in place of variety.json, for a trial on a copy.

  1. Each rifle or assault squad has one skill, the leader one more; no more than 3 skills in a company, 36 lines in an entry.
  2. The recruit of each man on foot comes at the skill of the weakest squad of the formation, or at his own when that is
     lower, and carries the same weapons as the man he replaces.
  3. The cards, the soldiers and their rows of git HEAD are all still there. Soldier files and names have not changed.
     A soldier may only change with the kit of the RobZ soldier he copies.
  4. The normal multiplayer list 44-45 sells the same cards in the same order as that of git HEAD, with the same men, prices,
     soldiers, vehicles and guns. The year tags are left out: they only say which other lists have the card.
     Owner, 2026-12-30: "Only normal assault zones is 44-45. Conquest is each year individually".
  5. At most one platoon of Das Reich squads in an entry, no PIAT in Libya and Tunisia.
  6. No list names a vehicle or a soldier that the year tables replace for its army; no Panzerfaust 100 in 1944.
  7. Each vehicle and gun of a Conquest card is in the list of its year with CP and score.
  8. A second run of variety.py changes nothing.
"""
import collections
import re
import runpy
import subprocess
import sys
import tempfile
from pathlib import Path

sys.dont_write_bytecode = True
here = Path(__file__).parent
sys.path.insert(0, str(here))
import variety  # noqa: E402

REPO = here.parent.parent
MOD = "robz realism mod 1.31.0"
DESERT = {"tripoli", "tunisia", "benghazi", "el_alamein", "tobruk"}


def git(*args, data=None):
    return subprocess.run(["git", "-c", "core.quotepath=off", "-C", str(REPO), *args], input=data, capture_output=True, check=True).stdout


def old_files(folder):
    """{path below the mod folder: bytes with \\n} of git HEAD."""
    names = [x for x in git("ls-tree", "-r", "-z", "--name-only", "HEAD", "--", MOD + "/" + folder).decode("utf8").split("\0") if x]
    out = git("cat-file", "--batch", data="".join("HEAD:%s\n" % x for x in names).encode("utf8"))
    found, at = {}, 0
    for name in names:
        end = out.index(b"\n", at)
        size = int(out[at:end].split()[-1])
        found[name[len(MOD) + 1:]] = out[end + 1:end + 1 + size].replace(b"\r\n", b"\n")
        at = end + size + 2
    return found


def normal_list(folder):
    """What the normal list 44-45 of this mod folder sells, in its order: {card: its fields and tags without the years}."""
    v = variety.v
    mod = v.Mod(str(folder), None)
    atlas = v.Atlas(mod.resource)
    preset = mod.presets[atlas.presets[445]]
    lists = v.LISTS
    v.LISTS = "/none/"  # without the cards of Conquest
    try:
        shop = v.Shop(mod.resource, preset, atlas.sides)
    finally:
        v.LISTS = lists
    years = {"39", "40", "41", "42", "43", "44", "45", "y44", "y45", "sf"}
    return {name: (dict(card.fields), [x for x in card.tags if x not in years], card.price) for name, card in shop.cards.items()
            if shop.sells(card) and card.fields.get("button")}


def main():
    if "--spec" in sys.argv:
        variety.SPEC = Path(sys.argv[sys.argv.index("--spec") + 1])
    root = Path(sys.argv[1])
    if "--balance" in sys.argv:
        sys.argv = ["check_balance.py", str(root)]
        runpy.run_path(str(here / "check_balance.py"), run_name="__main__")
        return 0
    problems, notes = [], collections.Counter()
    spec, tables = variety.read_spec()
    work = variety.Pass(root, tables)
    now = {}

    def current(path):
        if path not in now:
            file = root / path
            now[path] = file.read_bytes().replace(b"\r\n", b"\n") if file.is_file() else None
        return now[path]

    # 1, 2 and 5
    items = work.g["items_of"]
    checked = 0
    for one in work.entries:
        key, year = variety.key_of(one), one["years"][0]
        shop = work.shops[year].cards
        squads = [l for l in one["lines"] if l[1] in variety.SQUADS]
        if not squads:
            continue
        checked += 1
        levels = {l[2].lower(): work.squad_of(year, l[2].lower()) for l in squads}
        rated = [x["now"] for x in levels.values() if x["now"]]
        floor = min(rated)
        for company in variety.v.COMPANIES:
            skills = {levels[l[2].lower()]["now"] for l in squads if l[0] == company}
            if len(skills) > variety.MOST_SKILLS:
                problems.append("%s: %d skills in the %s company" % (key, len(skills), company))
        if len(one["lines"]) > 36:
            problems.append("%s: %d lines" % (key, len(one["lines"])))
        dr = sum(-(-l[3] // l[4]) for l in squads if work.origin(year, l[2].lower()).name.startswith("dr_"))
        if dr > 1:
            problems.append("%s: %d platoons of Das Reich squads" % (key, dr))
        for company, role, name, units, *_ in one["lines"]:
            card = shop[name.lower()]
            if not card.fields.get("group", "").startswith("cx_") or card.is_special() or not work.on_foot(card, role):
                continue
            if " load" in work.details.get(card.name, "") or "Starting weapon skill" not in work.details.get(card.name, ""):
                continue
            info = work.squad_of(year, card.name)
            if role in variety.SQUADS and info["now"]:  # no skill: men who carry a blade alone
                for n in info["foot"]:
                    path, base = info["everyone"][n]
                    want = info["now"] + (n == info["lead"])
                    if work.g["analyze"](base)[4] not in (None, "radio") and work.level(path) != want:
                        problems.append("%s: %s: man %d has skill %s, not %d" % (key, card.name, n + 1, work.level(path), want))
            if year == 43 and set(one["sectors"]) and set(one["sectors"]) <= DESERT and "piat" in card.content.lower():
                problems.append("%s: %s has a PIAT" % (key, card.name))
            marks = dict((int(m[1]), m[2]) for m in (re.fullmatch(r"cqr(\d+)_(mp/.+)", t) for t in card.tags) if m)
            for slot, path in enumerate(work.men(card)):
                base = work.origins.get(path, path)
                crew = info["is_crew"](base)
                level = work.level(path, crew)
                new = marks.get(slot)
                if new:
                    if new not in shop:
                        problems.append("%s: %s: no price row for the recruit %s" % (key, card.name, new))
                        continue
                    if work.origins.get(new, new) != base:
                        problems.append("%s: %s: the recruit of man %d is another kind of soldier" % (key, card.name, slot + 1))
                    if items(work.breed_text(new)) != items(work.breed_text(path)):
                        problems.append("%s: %s: the recruit of man %d has another kit" % (key, card.name, slot + 1))
                    if work.level(new, crew) != min(floor, level or floor):
                        problems.append("%s: %s: the recruit of man %d has skill %s, the weakest squad %d" % (
                            key, card.name, slot + 1, work.level(new, crew), floor))
                elif level and level > floor:
                    notes["men above the weakest squad without a recruit of their own: %s (skill %d for %d)" % (base, level, floor)] += units
    # The vehicles and guns of every Conquest card are in the shop of its year, with CP and score.
    for year, card, host in variety.no_points(work):
        problems.append("%s: the card %s has %s, which has no CP and score in that year" % (year, card, host))
    # 3
    lists = variety.LISTS.as_posix()
    rows = re.compile(rb'(?m)^\s*\{"([^"]+)"[^\n]*')
    hosts = bool(tables.get("year_units") or tables.get("breed_rows"))
    for path, old in old_files(lists).items():
        name = path.rsplit("/", 1)[1]
        if not name.startswith(("experience_", "units_")):
            continue
        new = current(path) or b""
        if hosts:
            lost = {m[1] for m in rows.finditer(old)} - {m[1] for m in rows.finditer(new)}
        else:
            lost = {m[1] for m in rows.finditer(old)} - {m[1] for m in rows.finditer(new) if m[0] in old}
        # A vehicle, gun or soldier whose row stands in the normal list of the year now, with the same figures, is not lost.
        shops = [s.cards for year, s in work.shops.items() if "_%s." % variety.tag_of(year) in name]
        olds = {m[1]: m[0].decode("latin-1") for m in rows.finditer(old) if m[1] in lost and b"{button " not in m[0]}
        for x, row in olds.items():
            figures = {k: float(n) for k, n in re.findall(r"\{(score|cp|cw) ([\d.]+)\}", row)}
            there = [s.get(x.decode().lower()) for s in shops]
            if there and all(c and all(float(c.fields.get(k, -1)) == n for k, n in figures.items()) for c in there):
                lost.discard(x)
                notes["rows of git HEAD that stand in the normal list of the year now"] += 1
        for x in sorted(lost):
            problems.append("%s: the row %s of git HEAD is gone or changed" % (name, x.decode()))
    for path, old in old_files("as64/resource/set/breed/mp").items():
        if "/cx_" not in path or current(path) == old:
            continue
        new, pack = current(path) or b"", re.compile(rb"(?ms)^\t\{inventory.*?^\t\}")
        base = "resource/set/breed/%s.set" % old.split(b"\n")[0].split()[-1].decode()
        if pack.sub(b"", new) == pack.sub(b"", old) and (b"year split" in new or git("status", "--porcelain", "--", MOD + "/" + base)):
            notes["soldiers with the changed kit of their RobZ soldier"] += 1
        else:
            problems.append("%s: gone or changed" % path)
    # 4
    shop = work.shops[445]
    with tempfile.TemporaryDirectory() as folder:
        for path, data in {**old_files("resource/set"), **old_files("as64/resource/set/multiplayer")}.items():
            if "/set/multiplayer/" in path:
                (Path(folder) / path).parent.mkdir(parents=True, exist_ok=True)
                (Path(folder) / path).write_bytes(data)
        was, now_sold = normal_list(folder), normal_list(root)
    if list(was) != list(now_sold):
        problems.append("the normal list 44-45 sells other cards or another order: %s" % (sorted(set(was) ^ set(now_sold)) or "order"))
    for name in was:
        if name in now_sold and was[name] != now_sold[name]:
            problems.append("the normal list 44-45: the card %s has changed: %s -> %s" % (name, was[name], now_sold[name]))
    notes["cards of the normal list 44-45 compared with git HEAD"] = len(was)
    words = set()
    for card in shop.cards.values():
        if not card.is_conquest and shop.sells(card) and card.fields.get("button"):
            words |= set(re.findall(r"[^\s():]+", card.content.lower().replace("*", card.name)))
    changed = [x[3:].strip('"') for x in git("status", "--porcelain", "-uno", "--", MOD).decode("utf8").splitlines()]
    for path in changed:
        short = path[len(MOD) + 1:]
        stem = Path(short).stem.lower()
        if "/set/breed/" in short:
            stem = short.split("/set/breed/")[1].rsplit(".", 1)[0]
        if stem in words:
            text = "the normal list 44-45 uses %s, and that file differs from git HEAD" % short
            # variety.py writes no vehicle and no gun: what another task did to one is for its author to answer.
            problems.append(text) if "/set/breed/" in short else notes.update([text + " (not by variety.py)"])
    # 6
    for year in (41, 42, 43, 44, 445, 45):
        cards = work.shops[year].cards
        for file, i, m in work.block_lines({year}):
            card = cards.get(m[3].lower())
            if not card:
                continue
            words = set(re.findall(r"[^\s():]+", card.content.lower().replace("*", card.name)))
            words |= {work.origins[w] for w in words if w in work.origins}
            hosts, swaps = work.rows_of(year, work.armies_of(card))
            old = words & (set(hosts) | {a for each, a, _ in swaps if not each})
            if old:
                problems.append("%s:%d (%d): %s has %s" % (file, i + 1, year, card.name, ", ".join(sorted(old))))
            if year == 44:
                late = [w for w in words if w.startswith("mp/") and w not in work.origins and "panzerfaust weapon" in items(work.breed_text(w))]
                if late:
                    problems.append("%s:%d (44): %s has the Panzerfaust 100: %s" % (file, i + 1, card.name, ", ".join(late)))
    # New cards that no list uses, and the lists that read them
    used = {m[3].lower() for _, _, m in work.block_lines({41, 42, 43, 44, 445, 45})}
    for tag in ("41", "42", "43", "44-45", "45"):
        text = current(lists + "/variety_%s.inc" % tag)
        if text:
            names = [m[1].decode() for m in rows.finditer(text) if b"{button " in m[0]]
            notes["cards of variety_%s.inc" % tag] = len(names)
            notes["  of them in no list today (older saves may use them)"] += sum(n not in used for n in names)
            if b'(include "variety_%s.inc")' % tag.encode() not in current(lists + "/units_%s.set" % tag):
                problems.append("units_%s.set does not read variety_%s.inc" % (tag, tag))
    # 7
    if "--quick" not in sys.argv:
        work.attached = set()
        work.run(spec)
        problems += work.problems
        for path, text in work.files.items():
            if (current(path) or b"").decode("utf8") != text.replace("\r\n", "\n"):
                problems.append("a second run would change %s" % path)
    for text, n in sorted(notes.items(), key=str):
        print("NOTE     %5d  %s" % (n, text))
    for text in problems:
        print("PROBLEM  " + text)
    print("%d entries checked. %s" % (checked, "%d problems" % len(problems) if problems else "All correct."))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
