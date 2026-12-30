"""Validate the finished RobZ overlay, including the keys and slot order used at runtime."""

import re
import sys
from collections import Counter
from pathlib import Path

import check_conquest_data as v

root = Path(sys.argv[1])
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
