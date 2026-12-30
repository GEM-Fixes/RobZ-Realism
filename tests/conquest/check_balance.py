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


def check_squad(shop, card, detail, title):
    """One skill for the squad and one more for its leader, the name it has earned, and the price of the formula."""
    origin = balance.source(shop, card.name, origins, g["person"])
    men = [p.partition(":")[0] for p in g["person"].findall(card.content) for _ in range(int(p.partition(":")[2] or 1))]
    addon = None
    if "(" in card.content:
        host = origin.content.lower().replace("*", origin.name).partition("(")[0].strip()
        addon = next((z for z in g["rules"] if z.name == "addon" and g["matches"](z, "match", host)), None)
    crew = addon.value("crew", "(?!)") if addon else balance.DRIVERS if "(" in card.content else "(?!)"
    men = [p for p in men if not re.search(crew, origins.get(p, p).split("/")[-1])]
    rated = [skill(p)[0] for p in men if skill(p)[0] and g["analyze"](origins.get(p, p))[4] not in (None, "radio")]
    army = next((a for a in card.tags if a in atlas.sides), "") or g["person"].search(card.content)[0].split("/")[1]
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
