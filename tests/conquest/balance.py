"""Finish an experience overlay without renaming its public cards or formations."""

import re
from collections import Counter, defaultdict
from functools import lru_cache

import equipment

# What a squad is called, by the skill of its men (the leader has one more), as RobZ's own cards are:
# its Veteran squads start at 5, its Elite ones at 7 to 8. Guards count as Veteran.
STANDING = ((9, "Ace"), (7, "Elite"), (5, "Veteran"))
# The same for the first man on a gun or vehicle: equipment.select gives Veteran equipment from 6.
CREW_STANDING = {"Veteran": 6, "Elite": 7, "Ace": 8}
# Who drives a squad's own vehicle.
DRIVERS = "tankman|tankcommander|tank_commander|vehicle_supporter|driver"
INFANTRY = ("Rifle", "Assault", "Engineer", "At infantry", "Sniper", "Machine gun")
LEADER = re.compile(r"squad_?leader|(?:^|_)sl(?:_|\d|$)|(?:^|_)sgt|sergeant|officer|commander")
# Mean of the trained formation profile (A) in the first pass. Better and worse formations move from here.
TRAINED = 4.7
RANKED = re.compile(r"\b(Veteran|Elite|Ace)\b", re.IGNORECASE)


def standing(level):
    return next((name for least, name in STANDING if level >= least), "")


def named(title, card):
    """The standing that the name or army of a RobZ card promises."""
    word = RANKED.search(title)
    if word:
        return word[1].capitalize()
    sides = set(card.tags)
    if "rus_guard" in sides and "rus" not in sides or re.search(r"(?<!Home )\bGuards?\b", title):
        return "Veteran"
    return ""


def on_foot(card, desc):
    """A squad or team, with or without a transport. The rest are crews of guns and vehicles."""
    return "(" not in card.content or desc.split(" |")[0] in INFANTRY


def half_up(value):
    return int(value + 100.5) - 100


def source(shop, key, origins, person):
    """The RobZ card behind a generated one: the name without the suffix, with the same men."""
    stem, ends, side = re.fullmatch(r"(.*?)((?:_2|_vet|_cq)*_cq)(\(.*\))?", key).groups()

    def men(card):
        return sorted(
            origins.get(x.partition(":")[0], x.partition(":")[0])
            for x in person.findall(card.content.lower())
            for _ in range(int(x.partition(":")[2] or 1))
        )

    while True:
        card = shop.get(stem + ends + (side or ""))
        if card and card.name != key and not card.fields.get("group", "").startswith("cx_"):
            if men(card) == men(shop[key]):
                return card
        if not ends:
            raise ValueError(key)
        ends = re.sub("(_2|_vet|_cq)$", "", ends)


def card_title(card):
    return next((equipment.labels[n] for n in (card.name, card.name.partition("(")[0]) if n in equipment.labels), "")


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
    kept = set()
    everywhere = set()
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
            if "Starting weapon skill" not in desc or not on_foot(card, desc):
                continue
            family = tuple(
                origins.get(x.partition(":")[0], x.partition(":")[0])
                for x in g.person.findall(card.content)
                for _ in range(int(x.partition(":")[2] or 1))
            )
            groups[tuple(sorted(family))].append((float(re.search(r"mean ([\d.]+)", desc)[1]), key))

    entities = {f.stem for f in (root / "as64/resource/entity/-vehicle").rglob("*_cx[ve].def")}

    def issued(host, wanted):
        """The Veteran or Elite make of a gun or vehicle that the mod or the first pass has."""
        base = equipment.original(host)
        choices = dict(equipment.variants.get(base, {}))
        for tier, end in (("Veteran", "_cxv"), ("Elite", "_cxe")):
            if base + end in entities:
                choices.setdefault(tier, base + end)
        order = ["Veteran", "Elite"]
        now = next((t for t in order if choices.get(t) == host), "Standard")
        if now == "Standard" and (
            "[Veteran]" in equipment.labels.get(host, "")
            or re.search("_(vet|veteran)$", equipment.catalog["data"].get(host, ["", ""])[1])
        ):
            now = "Veteran"  # RobZ's own Veteran make, under a name of its own
        for tier in order[order.index(wanted)::-1]:
            if tier in choices:
                return (choices[tier], tier) if now not in order or order.index(tier) > order.index(now) else (host, now)
        return host, now

    offsets = {}
    for rows in groups.values():
        for i, (_, key) in enumerate(sorted(rows)):
            offsets[key] = (i / (len(rows) - 1) - 0.5) * 2 if len(rows) > 1 else 0
    for year in years:
        file = g.folder / ("experience_%s.inc" % ("44-45" if year == 44 else year))
        data = (root / file).read_text(encoding="utf8").splitlines()
        shop = g.shops[year].cards
        hosts = {}
        new = []
        used = set()
        for row in data:
            if '{group "cx_' not in row:
                continue
            key = row.split('"')[1]
            card = shop[key]
            desc = lookup[key]
            army = next((a for a in card.tags if a in g.atlas.sides), "")
            if not army:
                army = g.person.search(card.content)[0].split("/")[1]
            rated = "Starting weapon skill" in desc
            content = card.content
            cost = card.price
            people = []
            levels = []
            squad = None
            make = ""
            if rated:
                origin = source(shop, key, origins, g.person)
                title = card_title(origin)
                promise = named(title, origin) or named("", card)
                infantry = on_foot(card, desc)
                mounted = "(" in content
                addon = None
                if mounted and infantry:
                    vehicle_name = origin.content.lower().replace("*", origin.name).partition("(")[0].strip()
                    addon = next(
                        (z for z in g.rules if z.name == "addon" and g.matches(z, "match", vehicle_name)), None
                    )
                everyone = []  # the path, its RobZ breed, whether it is a crew place, its skill now, the vehicle's number
                place = 0
                for part in re.finditer(r"\(|(mp/[\w/-]+)(?::(\d+))?", content):
                    if part[0] == "(":
                        place += 1
                        continue
                    base = origins.get(part[1], part[1])
                    tail = base.split("/")[-1]
                    if infantry:
                        crew = mounted and bool(re.search(addon.value("crew", "(?!)") if addon else DRIVERS, tail))
                    else:
                        crew = "riders" not in key or bool(
                            re.search("tankman|tankcommander|vehicle_supporter|tank_commander|gunner|driver", tail)
                        )
                    for _ in range(int(part[2] or 1)):
                        everyone.append((part[1], base, crew, level(part[1], crew), place))
                assert len(everyone) == card.men, (year, key)

                # Everyone in a squad has one skill and its leader one more, as in RobZ. The squads differ, not the
                # men: each starts from the skill of its RobZ card, moved by the formation and its sister cards.
                foot = [n for n, (_, base, crew, _, _) in enumerate(everyone) if not crew and level(base, False)]
                lead = None
                shift = 0
                if foot:
                    skill = {n: level(everyone[n][1], False) for n in foot}
                    named_lead = [n for n in foot if LEADER.search(everyone[n][1].split("/")[-1])]
                    usual = Counter(skill.values()).most_common(1)[0][0]
                    if len(foot) > 1:
                        if named_lead and len(named_lead) * 2 <= len(foot):
                            lead = named_lead[0]
                        elif not named_lead and skill[foot[0]] > usual:
                            lead = foot[0]
                    men = Counter(skill[n] for n in foot if n != lead)
                    own = max(men, key=lambda n: (men[n], n))
                    if infantry:
                        draft = float(re.search(r"mean ([\d.]+)", desc)[1])
                        shift = max(-2, min(2, half_up((draft - TRAINED) * 1.3 + offsets[key])))
                    least = next((n for n, name in STANDING if name == promise), 1)
                    # A starting rank already adds to the lowest skill a man can have.
                    rank = max(g.analyze(everyone[n][1])[2] for n in foot) + 1
                    squad = min(9, max(own + shift, least, rank))

                # A crew keeps its mix. A card that promises Veterans lifts it until the gunner is one.
                lift = 0
                crews = [n for n, man in enumerate(everyone) if man[2] and man[3]]
                if crews and not infantry:
                    first = everyone[crews[0]][3]
                    own_crew = [level(everyone[n][1], True) or 0 for n in crews]
                    now = [everyone[n][3] for n in crews]
                    lift = max(
                        0,
                        CREW_STANDING.get(promise, 0) - first,
                        half_up(sum(own_crew) / len(crews) - sum(now) / len(crews)),
                    )
                members = []
                changes = []
                number = iter(range(len(everyone)))

                def one(match, year=year, army=army, everyone=everyone, number=number, people=people,
                        levels=levels, squad=squad, lead=lead, lift=lift, members=members, changes=changes):
                    counts = Counter()
                    for _ in range(int(match[0].partition(":")[2] or 1)):
                        n = next(number)
                        path, base, crew, actual, _ = everyone[n]
                        if crew:
                            if lift and actual:
                                path, _, _, actual = g.soldier(year, base, min(10, actual + lift), True, army)
                        else:
                            target = squad + (n == lead) if squad else 1
                            if level(base, False):
                                path, mp, cls, actual = g.soldier(year, base, target, False, army)
                                changes.append(g.D(mp) - g.D(shop[base].fields.get("score", "0")))
                            else:
                                data = g.analyze(base)
                                mp, cls = g.D(shop[path].fields.get("score", "0")), data[4] if data else "rifles"
                            members.append((path, mp, cls, actual))
                        if actual:
                            levels.append(actual)
                        counts[path] += 1
                        people.append((path, base, crew, actual))
                    return " ".join(f"{name}:{n}" for name, n in counts.items())

                content = g.person.sub(one, content)
                if infantry and members and not card.is_special():
                    # The whole formula again, from the RobZ card: add-on, single buy, sequence, hand prices.
                    cost = g.price(origin, army, members, addon)
                    if mounted and not addon:
                        # RobZ priced this vehicle by hand: its price, and what the other skill of the men costs.
                        cost += int(g.rounded(sum(g.D(change) for change in changes), "cost"))
                if "Equipment tier" in desc and " load" not in desc:
                    make = re.search(r"Equipment tier - (.*?)\\n", desc)[1]
                    if promise:
                        makes = []
                        seat = 0

                        def refit(match, makes=makes, people=people):
                            nonlocal seat
                            host, crew = match.groups()
                            first = people[seat][3] if seat < len(people) else 0
                            seat += sum(int(n or 1) for n in re.findall(r"mp/[\w/-]+(?::(\d+))?", crew))
                            wanted = "Elite" if (first or 0) >= 7 else "Veteran" if (first or 0) >= 6 else ""
                            if wanted and "mp/" in crew:
                                host, tier = issued(host, wanted)
                                makes.append(tier)
                                if tier == "Standard":
                                    kept.add(host)
                            return host + crew

                        content = re.sub(r"([\w.-]+)(\s*\([^()]*\))", refit, content)
                        if makes and make in ("Standard", "Veteran", "Elite"):
                            make = "/".join(dict.fromkeys(makes))

            stub = None
            for host in re.findall(r"(?:^|\s)([\w.-]+)\s*\(", content):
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
                assert content.split()[0] == host and "{cp " not in row, key
                row = row.replace(
                    '{tags "',
                    '{{cp {}}} {{score {}}} {{tags "cq_hull '.format(stub.fields["cp"], stub.fields["score"]),
                )
            if not rated:
                new.append(row)
                used.update(x.partition(":")[0] for x in g.person.findall(content))
                continue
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
                                used.add(recruit)
                        slot += 1
                if tags:
                    row = row.replace('{tags "', '{tags "' + " ".join(tags) + " ")
                results[key] = levels, cost, squad if infantry else None, make
            new.append(row)
            used.update(x.partition(":")[0] for x in g.person.findall(content))
        # The breeds of the first pass that no card of this year still sells go.
        old = [
            l
            for l in data
            if '{group "cx_' not in l
            and ("/cx_" not in l.partition(" ")[0] or l.split('"')[1] in used and l.split('"')[1] not in g.people[year])
        ]
        extra = [v for k, v in g.people[year].items() if k in used]  # also those with a price of the first pass
        everywhere |= used
        print(year, len(hosts), "vehicle parts", len(extra), "additional breeds", flush=True)
        g.save(file, "\n".join(old + list(hosts.values()) + extra + new) + "\n")

    for path, data in g.generated.items():
        origins[path] = data.splitlines()[0].split()[-1]
        if path not in bodies and path in everywhere:
            g.save("as64/resource/set/breed/" + path + ".set", data)
    unused = sorted(path for path in bodies if path not in everywhere)
    origins = {path: base for path, base in origins.items() if path in everywhere}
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
    # What the overlay cannot take away by itself.
    count = -(-len(origins) // 900)
    stale = ["as64/resource/set/breed/" + path + ".set" for path in unused]
    stale += [f.relative_to(root).as_posix() for f in local.glob("#robz_breeds_*.lng") if int(f.stem[-2:]) >= count]
    g.save("unused_files.txt", "".join(path + "\n" for path in stale))
    for f in local.glob("#robz_experience_*.lng"):

        def text(m):
            k, t = m.groups()
            if k not in results:
                return m[0]
            levels, cost, squad, make = results[k]
            avg = "%.1f" % (sum(levels) / len(levels))
            spread = ", ".join(f"{n} x L{l}" for l, n in sorted(Counter(levels).items()))
            if "Starting weapon skill" in t:
                t = re.sub(r"[\d]+ MP", str(cost) + " MP", t)
                t = re.sub(r"rank - .*?\(mean [\d.]+\)", "rank - " + spread + " (mean " + avg + ")", t)
                if make:
                    t = re.sub(r"Equipment tier - .*?(?=\\n)", "Equipment tier - " + make, t)
            elif squad:
                # The name says what the squad is now, not what the RobZ card was.
                name = re.sub(r"\b(?:Veteran|Elite|Ace) (?=\S)", "", t[: t.rindex(" [")])
                rank = standing(squad)
                t = "%s [%sSkill %d]" % (name, rank + " | " if rank else "", squad)
            else:
                if make:
                    t = re.sub(r"\[[^\[|]+(?= \| (?:Crew|Team) )", "[" + make, t)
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
    if kept:
        print("no Veteran make for", *sorted(kept))
    print(len(unused), "breeds no longer used")
    print(len(origins), "localized breeds", len(results), "rated cards")
