"""Finish an experience overlay without renaming its public cards or formations."""

import re
from collections import Counter, defaultdict
from functools import lru_cache

import equipment


def build(g):
    root = g.source
    years = [41, 42, 43, 44, 45]
    local = root / "as64/localization"
    if any(local.glob("#robz_breeds_*.lng")):
        raise ValueError("Use the first-pass overlay as input to avoid applying skill offsets twice")
    names = {}
    for folder in ("vanilla/human/mp", "mod/human"):
        for file in sorted((root / "localization/desc" / folder).glob("*.inc")):
            for key, text in re.findall(
                r'^\s*\{"([^"]+)"\s+"([^"]+)"', file.read_text(encoding="utf8"), re.MULTILINE
            ):
                names["mp/" + file.stem + "/" + key] = text
    names.update({"mp/ger/43/jager_rifle": "Jäger", "mp/ger/ger_vehicle_supporter": "Geschützbedienung"})
    origins = {}
    bodies = {}
    for file in sorted((root / "as64/resource/set/breed/mp").rglob("cx_*.set")):
        path = file.relative_to(root / "as64/resource/set/breed").with_suffix("").as_posix()
        bodies[path] = file.read_text(encoding="utf8")
        origins[path] = bodies[path].splitlines()[0].split()[-1]

    @lru_cache(None)
    def level(path, crew):
        base = origins.get(path, path)
        data = g.analyze(base)
        if not data:
            return 5
        _, perks, bonus, _, _, key, _ = data
        if crew:
            key = "tankgun"
        value = perks.get(key, "")
        if path in bodies:
            m = re.search(r'\{"' + key + r'"\s+"?(lvl_\d+)\b', bodies[path])
            if m:
                value = m[1]
        return int(value[4:]) + bonus if value.startswith("lvl_") else None

    def vehicle(year, host):
        # Resolve tier, ammo-load, captured and issued aliases through the unmodified equipment family.
        model = equipment.original(host)
        base = re.sub("_(foreign|issue)$", "", model)
        for name in dict.fromkeys([host, model, base]):
            for y in sorted(years, key=lambda n: abs(n - year)):
                part = g.shops[y].cards.get(name)
                if part and "score" in part.fields and "cp" in part.fields and not part.is_special():
                    return part
        raise ValueError((year, host))

    lookup = {}
    for f in local.glob("#robz_experience_info_*.lng"):
        lookup.update(re.findall(r'\{"([^"]+)" "([^"]+)"\}', f.read_text(encoding="utf8")))
    results = {}
    prices = {}
    groups = defaultdict(list)
    for year in years:
        file = g.folder / ("experience_%s.inc" % ("44-45" if year == 44 else year))
        data = (root / file).read_text(encoding="utf8").splitlines()
        for row in data:
            if '{group "cx_' not in row:
                continue
            key = row.split('"')[1]
            card = g.shops[year].cards[key]
            desc = lookup[key]
            if "Starting weapon skill" not in desc or "(" in card.content:
                continue
            family = tuple(
                origins.get(x.partition(":")[0], x.partition(":")[0])
                for x in g.person.findall(card.content)
                for _ in range(int(x.partition(":")[2] or 1))
            )
            if len(family) >= 4:
                groups[tuple(sorted(family))].append((float(re.search(r"mean ([\d.]+)", desc)[1]), key))
    offsets = {}
    for rows in groups.values():
        for i, (_, key) in enumerate(sorted(rows)):
            offsets[key] = (i / (len(rows) - 1) - 0.5) * 1.5 if len(rows) > 1 else 0
    for year in years:
        file = g.folder / ("experience_%s.inc" % ("44-45" if year == 44 else year))
        data = (root / file).read_text(encoding="utf8").splitlines()
        shop = g.shops[year].cards
        hosts = {}
        new = []
        for row in data:
            if '{group "cx_' not in row:
                continue
            key = row.split('"')[1]
            card = shop[key]
            desc = lookup[key]
            stub = None
            for host in re.findall(r"(?:^|\s)([\w.-]+)\s*\(", card.content):
                if host in shop and not {"score", "cp"} <= shop[host].fields.keys():
                    assert set(shop[host].fields) == {"cw"}, host
                    stub = vehicle(year, host)
                if host not in shop:
                    src = vehicle(year, host)
                    hosts[host] = '{{"{}" {{score {}}} {{cp {}}} {{cw {}}} {{basic}}}}'.format(
                        host,
                        src.fields["score"],
                        src.fields["cp"],
                        src.fields.get("cw", "1"),
                    )
            if stub:
                assert card.content.split()[0] == host and "{cp " not in row, key
                row = row.replace(
                    '{tags "',
                    '{{cp {}}} {{score {}}} {{tags "cq_hull '.format(stub.fields["cp"], stub.fields["score"]),
                )
            if "Starting weapon skill" not in desc:
                new.append(row)
                continue
            army = next((a for a in card.tags if a in g.atlas.sides), "")
            if not army:
                army = g.person.search(card.content)[0].split("/")[1]
            people = []
            levels = []
            old_cost = new_cost = g.D(0)
            mounted = "(" in card.content

            def one(
                match,
                mounted=mounted,
                desc=desc,
                key=key,
                people=people,
                year=year,
                army=army,
                shop=shop,
                levels=levels,
            ):
                nonlocal old_cost, new_cost
                path, _, amount = match[0].partition(":")
                base = origins.get(path, path)
                counts = Counter()
                crew = mounted and bool(
                    re.search("tankman|tankcommander|vehicle_supporter|tank_commander|gunner|driver", base)
                )
                if mounted and "Equipment tier" in desc and "riders" not in key:
                    crew = True
                original = level(path, crew)
                for i in range(int(amount or 1)):
                    picked, actual = path, original
                    if not mounted and original and key in offsets:
                        # Keep the leader and weapon assignments. Widen within squads and across sister cards.
                        value = {3: 2.5, 4: 3.6, 5: 5, 6: 6.5, 7: 7.5}.get(original, original)
                        value += offsets[key]
                        target = max(2, min(8, int(value + g.code(key + "/" + str(len(people))) / 2**32)))
                        if "snip" in base:
                            target = max(6, target)
                        picked, mp, _, actual = g.soldier(year, base, target, False, army)
                        old_cost += g.D(shop[path].fields.get("score", "0"))
                        new_cost += mp
                    if actual:
                        levels.append(actual)
                    counts[picked] += 1
                    people.append((picked, base, crew, actual))
                return " ".join(f"{label}:{n}" for label, n in counts.items())

            content = g.person.sub(one, card.content)
            assert len(people) == card.men, (year, key)
            cost = card.price
            if old_cost and not card.is_special() and not re.search(r"hero|special", key):
                cost = max(1, int(g.rounded(g.D(cost) * new_cost / old_cost, "cost")))
            row = row.replace('{content "' + card.content + '"}', '{content "' + content + '"}')
            if cost != card.price:
                prices[key] = cost
                row = row.replace("{cost " + str(card.price) + "}", "{cost " + str(cost) + "}")
            if levels:
                floor = min(levels)
                tags = []
                # Use final content order after repeated breeds have been grouped together.
                lookup_person = {p: (b, c, a) for p, b, c, a in people}
                slot = 0
                for item in g.person.findall(content):
                    path, _, count = item.partition(":")
                    base, crew, actual = lookup_person[path]
                    for _ in range(int(count or 1)):
                        if actual and actual > floor:
                            recruit, _, _, effective = g.soldier(year, base, floor, crew, army, recruit=True)
                            assert effective == floor, (key, path, effective, floor)
                            if recruit != path and effective is not None and effective < actual:
                                tags.append(f"cqr{slot}_{recruit}")
                        slot += 1
                if tags:
                    row = row.replace('{tags "', '{tags "' + " ".join(tags) + " ")
                results[key] = levels, cost
            new.append(row)
        old = [l for l in data if '{group "cx_' not in l]
        extra = [v for k, v in g.people[year].items() if k not in shop]
        print(year, len(hosts), "vehicle parts", len(extra), "additional breeds", flush=True)
        g.save(file, "\n".join(old + list(hosts.values()) + extra + new) + "\n")

    for path, data in g.generated.items():
        origins[path] = data.splitlines()[0].split()[-1]
        if path not in bodies:
            g.save("as64/resource/set/breed/" + path + ".set", data)
    for i in range(0, len(origins), 900):
        entries = defaultdict(list)
        for path in sorted(origins)[i : i + 900]:
            _, nation, tail = path.split("/", 2)
            label = '{{"{}" "{}"}}'.format(tail.split("/")[-1], names[origins[path]])
            for part in reversed(tail.split("/")[:-1]):
                label = f'{{"{part}" {label}}}'
            entries[nation].append("\t\t\t\t" + label)
        lines = ["{tags", '\t{"desc"', '\t\t{"human"', '\t\t\t{"mp"']
        for nation, rows in entries.items():
            lines += ['\t\t\t{"' + nation + '"'] + rows + ["\t\t\t}"]
        g.save(
            f"as64/localization/#robz_breeds_{i // 900:02d}.lng",
            "\n".join(lines + ["\t\t\t}", "\t\t}", "\t}", "}"]) + "\n",
        )
    for f in local.glob("#robz_experience_*.lng"):

        def text(m):
            k, t = m.groups()
            if k not in results:
                return m[0]
            levels, cost = results[k]
            avg = "%.1f" % (sum(levels) / len(levels))
            spread = ", ".join(f"{n} x L{l}" for l, n in sorted(Counter(levels).items()))
            if "Starting weapon skill" in t:
                t = re.sub(r"[\d]+ MP", str(cost) + " MP", t)
                t = re.sub(r"rank - .*?\(mean [\d.]+\)", "rank - " + spread + " (mean " + avg + ")", t)
            else:
                t = re.sub(r"(Skill |Crew |Team )[\d.]+\]", lambda x: x[1] + avg + "]", t)
            return f'{{"{k}" "{t}"}}'

        g.save(f.relative_to(root), re.sub(r'\{"([^"]+)" "([^"]+)"\}', text, f.read_text(encoding="utf8")))
    for file in (root / g.folder).glob("*.set"):

        def reprice(m):
            return m[1] + str(prices[m[2]]) if m[2] in prices else m[0]

        text = file.read_text(encoding="utf8")
        new = re.sub(r'(\{\w+ "([^"]+)" \d+ \d+ \d+ )\d+', reprice, text)
        if text != new:
            g.save(file.relative_to(root), new)
    print(len(origins), "localized breeds", len(results), "rated cards")
