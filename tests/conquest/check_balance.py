"""Validate the finished RobZ overlay, including the keys and slot order used at runtime."""

import re
import sys
from collections import Counter
from pathlib import Path

import check_conquest_data as v

root = Path(sys.argv[1])
# The generator's own reading of RobZ breeds and prices, without a run of it.
code = (Path(__file__).parent / "experience.py").read_text(encoding="utf8")
g = {"__file__": str(Path(__file__).parent / "experience.py"), "__name__": "experience"}
argv, sys.argv = sys.argv, ["experience.py", "--balance", str(root), "nowhere"]
exec(compile(code[: code.index("if balance_only:\n    import balance")], "experience.py", "exec"), g)
sys.argv = argv
import balance  # noqa: E402
import variety  # noqa: E402

exchanged = variety.read_spec()[1].get("breed_rows", ())  # the soldiers that variety.py gave to the cards of a year

origins = {}
values = {}
for file in (root / "as64/resource/set/breed").rglob("cx_*.set"):
    path = file.relative_to(root / "as64/resource/set/breed").with_suffix("").as_posix()
    values[path] = file.read_text(encoding="utf8")
    origins[path] = values[path].splitlines()[0].split()[-1]


def skill(path):
    """The starting skill with the weapon the man fires, rank included, and the class of that weapon."""
    base = origins.get(path, path)
    data = g["analyze"](base)
    if not data:
        return None, "rifles"
    raw, perks, bonus, _, cls, key, _ = data
    value = perks.get(key, "")
    if path in values:
        value = re.search(r'\{"' + key + r'"\s+"?(lvl_\d+)\b', values[path])[1]
        if re.search(r"start\([235]\)", raw) and not re.search(r"start\([235]\)", values[path]):
            bonus = 0  # a recruit
    return int(value[4:]) + bonus if value.startswith("lvl_") else None, cls


def rifle(path):
    """The rifle a man carries, when RobZ has bolt or scoped rifles of its kind in several makes."""
    raw = values.get(path) or g["analyze"](path)[0]
    for item in g["items_of"](raw):
        if item in g["equipment"].armoury(root)[1]:
            chain = "".join(g["equipment"].bare(g["equipment"].read(f)) for f in g["equipment"].lineage(root, item, 1))
            scope = '{tag "sniper"}' in chain
            if scope or '{tag "bolt"}' in chain:
                yield item, scope


def check_rifles(path):
    """The make of a rifle is the one of the man's skill."""
    base = origins.get(path, path)
    level, cls = skill(path)
    if cls not in ("rifles", "snipers") or not level or g["analyze"](base)[5] != "rifle":
        return 0
    for item, scope in rifle(path):
        want = "_elite" if scope and level >= 7 else "_vet" if level >= 6 else ""
        have = re.search("(_vet|_elite)?$", item)[0]
        kept = have and not want and level >= skill(base)[0]  # RobZ's own choice at this skill
        assert have == want or kept, (path, base, level, item)
        counts[have or "standard"] += 1
    return 1


def check_make(name, content, detail):
    """The first man on a gun or vehicle decides its make, and a make that is named exists."""
    for host, crew in re.findall(r"([\w.-]+)\s*\(([^()]*)\)", content):
        end = re.search("_cx([ve])$", host)
        if end:
            assert host in hosts, (name, host)
            counts["copies sold"] += 1
            tier = "Veteran" if end[1] == "v" else "Elite"
            assert tier in detail or " load" in detail or on_foot(detail), (name, host, detail)


def on_foot(detail):
    return detail.split(" |")[0] in balance.INFANTRY


def check_squad(shop, card, detail, title):
    """One skill for the squad and one more for its leader, the name it has earned, and the price of the formula."""
    try:
        origin = balance.source(shop, card.name, origins, g["person"])
    except ValueError:
        # 2026-12-30 owner: "Check shells by year for every unit and split where needed": a card of 1943 can have usa_bazooker_43
        # where its RobZ card has usa_bazooker. Only the pairs of the year table of this year count as the same man.
        rows = [x for x in exchanged if x["year"] == str(year)]
        origin = balance.source(shop, card.name, variety.SameMen(origins, rows), g["person"])
    men = [p.partition(":")[0] for p in g["person"].findall(card.content) for _ in range(int(p.partition(":")[2] or 1))]
    addon = None
    if "(" in card.content:
        host = origin.content.lower().replace("*", origin.name).partition("(")[0].strip()
        addon = next((z for z in g["rules"] if z.name == "addon" and g["matches"](z, "match", host)), None)
    crew = addon.value("crew", "(?!)") if addon else balance.DRIVERS if "(" in card.content else "(?!)"
    men = [p for p in men if not re.search(crew, origins.get(p, p).split("/")[-1])]
    rated = [skill(p)[0] for p in men if skill(p)[0] and g["analyze"](origins.get(p, p))[4] not in (None, "radio")]
    army = next((a for a in card.tags if a in atlas.sides), "") or g["person"].search(card.content)[0].split("/")[1]
    for path in set(men):
        if g["analyze"](origins.get(path, path)):
            check_rifles(path)
    if rated and not card.is_special():
        squad = min(rated)
        assert sorted(rated)[1:-1] == [squad] * (len(rated) - 2) and max(rated) - squad <= 1, (card.name, rated)
        promise = balance.named(balance.card_title(origin), origin) or balance.named("", card)
        assert squad >= next((n for n, name in balance.STANDING if name == promise), 1), (card.name, promise, squad)
        rank = balance.standing(squad)
        assert title.endswith("[%sSkill %d]" % (rank + " | " if rank else "", squad)), (card.name, title, squad)
        members = []
        for path in men:
            mp = g["D"](shop[path].fields.get("score", "0"))
            level, cls = skill(path)
            if path not in values and army == "jap" and cls == "snipers":
                mp /= g["D"]("0.8")  # RobZ's own row has the discount
            members.append((path, mp, cls, level))
        price = g["price"](origin, army, members, addon)
        if "(" in card.content and not addon:
            price += int(g["rounded"](sum(mp - g["D"](shop[origins.get(p, p)].fields.get("score", "0"))
                                          for p, mp, _, _ in members), "cost"))
        assert card.price == price, (card.name, card.price, price)
    return True


overlay = root / "as64"
mod = v.Mod(str(root), None)
atlas = v.Atlas(mod.resource)
points = {}
b, a = v.read_battalions(mod.resource, atlas.extra, points)
s = v.read_sections(mod.resource)
v.check_battalions(mod, atlas, b)
v.check_attached(mod, atlas, a, b)
v.check_sections(mod, atlas, s)
v.check_choice(atlas, b, a)
assert not v.problems, v.problems[:8]

local = overlay / "localization"
labels = {}


def walk(node, path):
    for child in node.blocks:
        key = path + "/" + child.name
        if child.blocks:
            walk(child, key)
        else:
            assert child.values and child.values[0] and key not in labels, key
            labels[key] = child.values[0]


for file in local.glob("#robz_breeds_*.lng"):
    walk(v.read(str(local), "/" + file.name)[0], "")
breeds = overlay / "resource/set/breed"
paths = {f.relative_to(breeds).with_suffix("").as_posix() for f in breeds.rglob("cx_*.set")}
assert paths == {k.removeprefix("/desc/human/") for k in labels}, len(labels)
details = {
    k: t
    for f in local.glob("#robz_experience_info*.lng")
    for k, t in re.findall(r'\{"([^"]+)" "([^"]+)"\}', f.read_text(encoding="utf8"))
}
titles = {
    k: t
    for f in local.glob("#robz_experience_desc*.lng")
    for k, t in re.findall(r'\{"([^"]+)" "([^"]+)"\}', f.read_text(encoding="utf8"))
}
counts = Counter()
hosts = {f.stem for f in (overlay / "resource/entity/-vehicle").rglob("*_cx[ve].def")}
means = []
for year, preset in atlas.presets.items():
    if year == 445:
        continue
    shop = mod.shop(preset, atlas.sides).cards
    for name, card in shop.items():
        if not card.fields.get("group", "").startswith("cx_"):
            continue
        counts["cards"] += 1
        detail = details[name]
        check_make(name, card.content, detail)
        if "Starting weapon skill" in detail and balance.on_foot(card, detail):
            counts["squads"] += check_squad(shop, card, detail, titles[name])
        if re.match(r"(Rifle|Assault|Engineer) \| ([4-9]|\d\d) personnel", detail) and "mean" in detail:
            means.append(float(re.search(r"mean ([\d.]+)", detail)[1]))
        for host in re.findall(r"(?:^|\s)([\w.-]+)\s*\(", card.content):
            part = shop[host]
            if "cq_hull" in card.tags:
                assert set(part.fields) == {"cw"}
                part = card
            assert {"cp", "score"} <= part.fields.keys(), (year, name, host)
            if host == "nashorn_foreign_cxv":
                assert (part.number("cp"), part.number("score")) == (30, 1400)
            counts["vehicle references"] += 1
        slots = [
            p for p, n in re.findall(r"\b(mp/[\w/-]+)(?::(\d+))?", card.content) for _ in range(int(n or 1))
        ]
        assigned = set()
        for tag in card.tags:
            match = re.fullmatch(r"cqr(\d+)_(mp/.+)", tag)
            if not match:
                continue
            slot, recruit = int(match[1]), match[2]
            assert "_cq" in name and slot < len(slots) and slot not in assigned, (name, tag)
            assigned.add(slot)
            assert recruit in shop and recruit != slots[slot], (year, name, tag)
            for breed in (slots[slot], recruit):
                assert breed in shop and ("/cx_" not in breed or breed in paths), breed
        counts["replacement slots"] += len(assigned)
        counts["mixed cards"] += bool(assigned)
assert counts["mixed cards"] and min(means) <= 3 and max(means) >= 7
print(len(paths), "localized breeds", counts, len(means), "squad means", min(means), max(means))

# Only Conquest sells the generated soldiers: the lists of normal multiplayer, 44-45 included, never name them.
for shops in (root / "resource/set/multiplayer", root / "as64/resource/set/multiplayer"):
    for file in shops.rglob("*"):
        if file.is_file() and "conquest" not in file.relative_to(shops).parts:
            assert b"/cx_" not in file.read_bytes() and b"experience_4" not in file.read_bytes(), file

# Every copy names weapons that exist, loads faster than the make it comes from, and is named for the player.
equipment = g["equipment"]
guns = equipment.armoury(root)[0]
named = (local / "#robz_experience_vehicles.lng").read_text(encoding="utf8")
for file in (overlay / "resource/entity/-vehicle").rglob("*_cx[ve].def"):
    refs = re.findall(r'\{weapon\s+"(?:weapon )?([^"]+_cx[ve])"', file.read_text(encoding="utf8"), re.IGNORECASE)
    assert all(r.lower() in guns for r in refs), (file, refs)
    assert '"%s"' % file.stem in named, file.stem
for file in (overlay / "resource/set/stuff").rglob("*"):
    stem = file.name.removesuffix(".weapon")
    if re.search("_cx[ve]$", stem):
        parent = re.search(r'\{from "([^"]+)"', file.read_text(encoding="utf8"))[1]
        new, old = (equipment.number(root, n, "rechargeTime") for n in (stem, parent))
        assert new and old and new < old, (stem, new, parent, old)
    elif re.search("_(vet|elite)$", stem):
        parent = re.search(r'\{from "([^"]+)"', file.read_text(encoding="utf8"))[1]
        assert equipment.lineage(root, parent, 1), stem
        assert stem in (local / "#robz_experience_weapons.lng").read_text(encoding="utf8"), stem
print(len(hosts), "vehicle copies", counts)
