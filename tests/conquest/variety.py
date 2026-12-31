"""Gives the platoons of the Conquest formations their own skill, and their replacements the skill of the weakest squad.

    python tests/conquest/variety.py "<mod folder>" --dry                    figures only, nothing is written
    python tests/conquest/variety.py "<mod folder>"                          applies variety.json to the mod folder
    python tests/conquest/variety.py "<mod folder>" --research "<folder>"    checks the research files, merges them into
                                                                             variety.json, then applies it
    python tests/conquest/variety.py "<mod folder>" --tables "<folder>"      takes year_units_*.json and breed_rows_*.json too
    ... --spec "<file>"      reads and writes this file in place of variety.json, for a trial on a copy
    options: --fallback   entries without research get the pattern of their group (tests only)
             --keep-going leave entries with errors as they are and do the rest (without it nothing is written)

Owner, 2026-12-30: "Would they realistically not have even more variation in skill?" and "Replacements should arrive at
the skill of the lowest infantry card in the formation."

The pass is incremental and can run again: a second run changes nothing. It changes the lines of battalions.set and
battalions_pacific.set and adds cards. It never deletes or changes a card, an id or a soldier: older saves use them.

What it writes
  battalions*.set                          the lines of the 642 named entries that have rifle or assault squads
  variety_<year>.inc                       the new cards and soldiers, read by units_<year>.set
  set/breed/mp/<army>/cx_*.set             the new soldiers
  localization/#robz_experience_*_variety_<n>.lng and #robz_breeds_<10 and up>.lng    their names
  tests/conquest/variety.json              for each entry the spec, its lines before the pass and its lines after it.
                                           "before" makes a second run, or a run with a new spec, start from the same lines

Every year of Conquest gets the changes, 445 (44-45) too. The normal list 44-45 stays as it is; owner, 2026-12-30: "Only
normal assault zones is 44-45. Conquest is each year individually". The pass writes no normal list at all.

Year tables (--tables, kept in variety.json): "year_units" names the vehicle that a year has in place of another, and
"breed_rows" the soldier. The normal lists of 41, 42, 43, 44 and 45 are changed first, by their own builders. The old cards
of Conquest get the new names. The years 44 and 44-45 read one file of cards: where their tables differ, the lines of 44 get
a card of their own with the tag y44. Applied twice the tables change nothing.

Rules
  - One skill for each squad, the leader one more, prices by the RobZ formula: as balance.py.
  - The values of "platoons" go to the platoons of a company in the order of its lines. Platoons with the same card and
    skill share a line. At most three skills in a company and 30 lines in an entry: the two nearest skills are joined.
  - Limits: Veteran 5, Elite 7, Ace 9 by name; 9 only for Ace cards; four levels from the RobZ card; and one more than the
    highest starting rank in the squad gives by itself.
  - The game reads the recruit of a man from a tag of his CARD (cqr<place>_<breed>), so a card has one copy for each
    recruit level. ConquestMatch.cpp gives a recruit only the abilities of his breed, not its kit, and then compares his
    kit with that breed: the recruit must have the same weapon make as the man he replaces. recruit() sees to that.
  - Teams keep their skill. Their recruits come at the skill of the weakest squad too, never above the man's own.
  - Crews of guns and vehicles, cards for special points and cards without a known skill keep what they have.
"""
import collections
import json
import re
import sys
import traceback
from pathlib import Path

sys.dont_write_bytecode = True
here = Path(__file__).parent
sys.path.insert(0, str(here))
import check_conquest_data as v  # noqa: E402

SPEC = here / "variety.json"
LISTS = Path("as64/resource/set/multiplayer/conquest")
FILES = ("battalions.set", "battalions_pacific.set")
SQUADS = ("rifle", "assault")
MOST_LINES = 30
MOST_SKILLS = 3
MOST_SHIFT = 4
MOST_PRICE = 0.10  # what tanks, guns and added squads of the changes may add to the full price of an entry
CARRIED = {"eng_west": True, "usa_europe": False, "ss_ost_minor": False}  # files whose changes of 44 also count for 445
BLOCK_FILES = (*FILES, "sections.set", "sections_supply.set", "supply.set")
LINE = re.compile(r'(\s*\{(\w+) ")([^"]+)(" \d+ \d+ \d+ )(\d+)(.*)')
ARMIES = ("ger", "ger_ss", "ger2", "eng", "usa", "rus", "rus_guard", "jap", "axis_minor")
# A table file acts on the cards of its own armies: the armies carry different loads of the same vehicle in one year.
TABLE_ARMIES = {"ger": ["ger", "ger_ss", "ger2"], "eng": ["eng"], "usa": ["usa"]}  # the others name them in the key "armies"
YEAR_NAMES = {"44-45": 445, "1944-45": 445, "4445": 445}
STAMP = ('; 2026-12-30: platoons with their own skill and replacements at the skill of the weakest squad of the formation, '
         'made by tests/conquest/variety.py.\n; Owner: "Would they realistically not have even more variation in skill?" '
         '"Replacements should arrive at the skill of the lowest infantry card in the formation."\n')


def load_generator(root):
    """The generator's own reading of RobZ breeds, prices and makes, without a run of it (as check_balance.py)."""
    code = (here / "experience.py").read_text(encoding="utf8")
    g = {"__file__": str(here / "experience.py"), "__name__": "experience"}
    argv, sys.argv = sys.argv, ["experience.py", "--balance", str(root), "nowhere"]
    try:
        exec(compile(code[: code.index("if balance_only:\n    import balance")], "experience.py", "exec"), g)
    finally:
        sys.argv = argv
    return g


class SameMen(dict):
    """Breed file -> the RobZ breed it copies. The breeds of a year (table "breed_rows") count as the ones they stand for."""

    def __init__(self, origins, rows):
        super().__init__()
        self.origins, self.old = origins, {x["new_breed"]: x["old_breed"] for x in rows}

    def get(self, path, default=None):
        base = self.origins.get(path, path)
        return self.old.get(base, base)


def tag_of(year):
    return "44-45" if year in (44, 445) else str(year)


def no_points(work):
    """(list, card, vehicle) of each Conquest card with a vehicle or gun that the list of its year does not have with CP and score."""
    for year, shop in work.shops.items():
        if year == 445:  # one list with 44
            continue
        for name, card in shop.cards.items():
            if card.is_conquest and "content" in card.fields:
                for host in re.findall(r"(?:^|\s)([\w.*-]+)\s*\(", card.content.lower()):
                    host = name if host == "*" else host
                    part = card if "cq_hull" in card.tags else shop.cards.get(host)
                    if part is None or not {"cp", "score"} <= part.fields.keys():
                        yield tag_of(year), name, host


def key_of(entry):
    return "%s:%s:%s" % (entry["id"], "+".join(map(str, entry["years"])), "+".join(entry["sectors"]))


def year_of(text):
    return YEAR_NAMES.get(str(text)) or int(str(text)[-2:] if len(str(text)) == 4 else str(text))


def expanded(content):
    """The content with one word for each man, so that two ways to write a crew compare equal."""
    words = []
    for word in content.lower().replace("(", " ( ").replace(")", " ) ").split():
        name, _, count = word.partition(":")
        words += [name] * (int(count) if name.startswith("mp/") and count else 1)
    return tuple(words)


class Pass:
    def __init__(self, root, tables=None):
        self.tables = tables or {}
        self.root = Path(root)
        self.g = load_generator(self.root)
        self.files = {}  # what is to be written: path below the mod folder -> text with \n
        self.g["save"] = self.keep
        import balance

        self.balance = balance
        self.equipment = self.g["equipment"]
        read, known = self.equipment.read, {}  # each file of the mod once: they do not change during the run
        self.equipment.read = lambda file, old="cp1252": known.setdefault((file, old), None) or known.update({(file, old): read(file, old)}) or known[file, old]
        self.card_labels()
        self.shops = self.g["shops"]
        self.atlas = self.g["atlas"]
        self.person = self.g["person"]
        self.D = self.g["D"]
        self.origins, self.bodies = {}, {}
        base = self.root / "as64/resource/set/breed"
        for file in sorted((base / "mp").rglob("cx_*.set")):
            path = file.relative_to(base).with_suffix("").as_posix()
            self.bodies[path] = file.read_text(encoding="utf8")
            self.origins[path] = self.bodies[path].splitlines()[0].split()[-1]
        self.titles, self.details = {}, {}
        for column, texts in (("desc", self.titles), ("info", self.details)):
            for file in sorted((self.root / "as64/localization").glob("#robz_experience_%s_*.lng" % column)):
                texts.update(re.findall(r'\{"([^"]+)" "([^"]+)"\}', file.read_text(encoding="utf8")))
        self.reserved = {name for shop in self.shops.values() for name in shop.cards}
        self.new_cards = collections.defaultdict(dict)   # tag of the year -> name -> row
        self.new_people = collections.defaultdict(dict)  # tag of the year -> breed -> row
        self.new_hulls = collections.defaultdict(dict)
        self.new_breeds = {}
        self.signs = {}
        self.sisters = {}
        self.sources = {}
        self.memo = {}
        self.notes = collections.Counter()
        self.problems = []
        self.odd, self.joins, self.tells, self.trims, self.flat, self.told = [], [], [], [], [], []
        self.borrowed, self.strength, self.told_blocks = set(), {}, []
        self.pictures = {}
        self.supplies, self.lister = {}, None
        self.exchange, self.plain = self.tables.get("exchange", []), self.tables.get("plain", {})
        self.renamed = {}  # card of a line of 44 -> its new card with the vehicles and soldiers of that year
        battalions, _ = v.read_battalions(str(self.root / "resource"), self.atlas.extra, {})
        self.entries = [x for x in battalions if x["id"]]
        self.refreshed, self.outside = [], collections.defaultdict(list)
        self.refresh()
        self.year_tables()
        for year, shop in self.shops.items():
            for name, card in shop.cards.items():
                if card.fields.get("group", "").startswith("cx_"):
                    self.signs.setdefault((tag_of(year), self.sign(card.fields, card.tags)), name)

    def keep(self, path, text):
        self.files[Path(path).as_posix()] = text

    def card_labels(self):
        """The English names of the cards that card_names.json does not have, from the texts of the mod."""
        base, found = self.root / "localization/desc", {}
        for file in sorted(base.rglob("*.inc")) + [self.root / "as64/localization/#robz_conquest_cards.lng", self.root / "localization/#marder_2.lng"]:
            if file.is_file() and not {"human", "weapon"} & set(file.parts):
                for name, text in re.findall(r'(?m)^\s*\{"([^"\s]+)"\s+"([^"]+)"\}', self.equipment.read(file)):
                    found.setdefault(name, text)
        for name, text in found.items():
            self.equipment.labels.setdefault(name, text)

    def text(self, path):
        """A file of the mod as this run has it."""
        path = Path(path).as_posix()
        return self.files[path] if path in self.files else (self.root / path).read_text(encoding="utf8")

    # --- The vehicles and soldiers of a year -------------------------------------------------------------------------------

    def year_tables(self):
        """Gives the cards of Conquest the vehicles and soldiers that the tables name for their year."""
        units, breeds = self.tables.get("year_units", []), self.tables.get("breed_rows", [])
        done = self.tables.setdefault("done", {}) if units or breeds else {}
        entity = {f.stem.lower() for f in (self.root / "resource/entity").rglob("*.def")} | {
            f.stem.lower() for f in (self.root / "as64/resource/entity").rglob("*.def")} if units else set()
        for x in units:
            if x["new"].lower() not in entity:
                self.problems.append("year table %s: the mod has no vehicle or gun %s (for %s)" % (x["year"], x["new"], x["old"]))
        for row in breeds:
            if not any((self.root / x / "set/breed" / (row["new_breed"] + ".set")).is_file() for x in ("resource", "as64/resource")):
                self.problems.append("breed table %s: the mod has no soldier %s" % (row["year"], row["new_breed"]))
            if any(row["new_breed"] == x["old_breed"] and row["year"] == x["year"] and set(row["armies"]) & set(x["armies"]) for x in breeds):
                self.problems.append("breed table %s: %s is an old and a new name" % (row["year"], row["new_breed"]))
        if self.problems:
            return
        # The Veteran and Elite copies of a year's vehicle have the name of the copies they replace.
        path = Path("as64/localization/#robz_experience_vehicles.lng")
        text = self.text(path)
        for x in units:
            row = re.search(r'(?m)^([ \t]*\{")%s(" "[^"]*"\}.*)$' % re.escape(x["old"]), text)
            if re.search(r"_cx\w$", x["new"]) and row and '{"%s"' % x["new"] not in text:
                text = text[:row.end()] + "\n" + row[1] + x["new"] + row[2].rstrip("\r") + text[row.end():]
        if text != self.text(path):
            self.keep(path, text)
        shared = self.shops[445]
        for year in sorted(self.shops, key=lambda y: (y == 445, y)):
            prices, changed, copied = {}, {}, {}
            tag = str(year) if year != 445 else "44-45"
            if not any(self.rows_of(year)) and not (year == 44 and any(self.rows_of(445))):
                continue
            shop, used = self.shops[year], {m[3].lower() for _, _, m in self.block_lines({year})} if year == 44 else ()
            memory = done.setdefault(tag, {})
            self.star_cards(year)
            for name, card in list(shop.cards.items()):
                if not shop.sells(card):
                    continue
                if card.fields.get("button"):
                    self.outside_names(year, name, card)
                if not card.is_conquest:
                    if card.fields.get("button") and not (tag_of(year) == "44-45" and shared.sells(card)):
                        self.old_names(year, name, card, memory.get(name, ()))
                    continue
                if year == 44 and shared.sells(card):
                    if name in used:
                        mine = self.swapped(year, name, card, memory)
                        if mine != self.swapped(445, name, card, done.setdefault("44-45", {})):
                            copied[name] = mine or (card.content.lower(), list(card.tags), card.price)
                    continue
                new = self.swapped(year, name, card, memory)
                if new:
                    changed[name] = new
            for name, (content, tags, cost) in copied.items():
                card = shop.cards[name]
                (stem, left, side), i = self.origin(445, name).name.partition("("), 0
                while stem + self.suffix(i) + left + side in self.reserved:
                    i += 1
                new = stem + self.suffix(i) + left + side
                fields = {k: x for k, x in card.fields.items() if k not in ("icon", "group", "tags")}
                fields.update(content=content, cost=str(cost))
                tags = [t for t in tags if t not in ("44", "45", "sf", "y44")] + ["y44"]
                copy = v.Card(new)
                copy.fields, copy.tags, copy.is_conquest = dict(fields, group="cx_v", info=new), tags, True
                shop.cards[new] = shared.cards[new] = copy
                self.new_cards[tag_of(year)][new] = self.card_row(new, fields, tags)
                self.titles[new] = self.titles.get(name, name)
                self.details[new] = re.sub(r"\d+ MP", "%d MP" % cost, self.details.get(name, ""), count=1)
                self.reserved.add(new)
                if name in memory:
                    memory[new] = memory.pop(name)
                self.renamed[name], prices[year, new] = new, cost
            for name, (content, tags, cost) in changed.items():
                card = shop.cards[name]
                if cost != card.price:
                    prices[year, name] = cost
                    self.notes["prices of old cards changed by the soldier table"] += 1
                old = card.fields["content"], " ".join(card.tags), card.fields.get("cost")
                for each, others in self.shops.items():
                    if tag_of(each) == tag_of(year) and name in others.cards:
                        others.cards[name].fields.update(content=content, cost=str(cost))
                        others.cards[name].tags = tags
                self.rewrite(tag_of(year), name, old, (content, " ".join(tags), str(cost)), self.rows_of(year, self.armies_of(card))[0])
            if changed or copied:
                self.notes["cards with the vehicles or soldiers of %s" % tag] += len(changed) + len(copied)
                self.relined(year, self.renamed if year == 44 else {}, prices)

    def rows_of(self, year, armies=ARMIES):
        """The rows of a year for these armies: {vehicle: its name in this year}, [(card, soldier, soldier of this year)]."""
        tag = str(year) if year != 445 else "44-45"
        mine = [[x for x in self.tables.get(name, []) if x["year"] == tag and set(x["armies"]) & set(armies)] for name in ("year_units", "breed_rows")]
        return {x["old"].lower(): x["new"].lower() for x in mine[0]}, [(x["card"].lower(), x["old_breed"], x["new_breed"]) for x in mine[1]]

    @staticmethod
    def armies_of(card):
        """The armies that buy a card; without a tag those of its soldiers."""
        found = [t for t in card.tags if t in ARMIES]
        return found or [a for a in ARMIES if "mp/%s/" % a in card.content.lower()]

    def named_now(self, year, card, word, army):
        """The name that a vehicle or soldier of a normal card has in this year of Conquest."""
        hosts, rows = self.rows_of(year, [army])
        if word.startswith("mp/"):
            return next((b for each, a, b in rows if a == word and each in ("", card, card.partition("(")[0])), word)
        if word in hosts:
            self.hull(year, word, hosts[word])
        return hosts.get(word, word)

    def outside_names(self, year, name, card):
        """Notes the cards of other armies that keep the vehicle or soldier which this year's tables replace for some armies."""
        words = set(re.findall(r"[^\s():]+", card.content.lower()))
        words |= {self.origins[w] for w in words if w in self.origins}
        (every, men), (hosts, rows) = self.rows_of(year), self.rows_of(year, self.armies_of(card))
        old = sorted(words & (set(every) - set(hosts)) | words & ({a for each, a, _ in men if not each} - {a for _, a, _ in rows}))
        if old:
            self.outside[tag_of(year) if year != 44 else "44", ", ".join(old), "/".join(self.armies_of(card))].append(name)

    def refresh(self):
        """Gives the soldiers of Conquest the kit of the RobZ soldier they copy, when that one was changed in place. Their
        skill and their makes of the rifles stay. Coordinator, 2026-12-30: bazooka men of 1942 and 1943 without the WP rocket."""
        pack = re.compile(r"(?ms)^\t\{inventory.*?^\t\}")
        items, same = self.g["items_of"], self.equipment.plain

        def load(text):
            """All items with their numbers, macros written out; the makes of a rifle count as one."""
            parser = v.Reader(self.g["root"], False)
            parser.defines = self.g["reader"].defines.copy()
            parser.stack = [v.Source(text, "breed")]
            body = next(q for q in parser.tree() if isinstance(q, v.Block))
            return [[same(q.values[0].lower()), *q.values[1:]] for q in body.get("inventory").blocks if q.name == "item"]

        for path, base in self.origins.items():
            data = self.g["analyze"](base)
            mine, now = pack.search(self.bodies[path]), data and pack.search(data[0].replace("\r", ""))
            if not mine or not now or load(self.bodies[path]) == load(data[0]):
                continue
            text, has = data[0], dict.fromkeys(items(self.bodies[path]))
            for item in dict.fromkeys(items(text)):
                make = next((x for x in has if x != item and same(x) == same(item)), None)
                if make and item not in has:
                    text = self.g["exchange"](text, item, make)
            text = pack.search(text.replace("\r", ""))[0]
            self.bodies[path] = self.bodies[path].replace(mine[0], text)
            self.keep("as64/resource/set/breed/%s.set" % path, self.bodies[path])
            self.refreshed.append("%s (%s)" % (path, base))

    def block_lines(self, years):
        """The unit lines of all blocks of these years: (file, number of the line, match)."""
        for name in BLOCK_FILES:
            if not (self.root / LISTS / name).is_file():
                continue
            here = set()
            for i, line in enumerate(self.text(LISTS / name).split("\n")):
                if re.match(r"\t\{\w+ ", line):
                    here = set()
                found = re.search(r"\{years ([\d ]+)\}", line)
                if found:
                    here = set(map(int, found[1].split()))
                m = LINE.fullmatch(line)
                if m and here & years:
                    if m[3].lower() in self.renamed and here - years:
                        self.problems.append("%s:%d: one list for the years %s: separate them first" % (name, i + 1, sorted(here)))
                    yield name, i, m

    def swapped(self, year, name, card, done):
        """The content, tags and price of a card with the names of its year, or None when nothing changes."""
        keep, chain, delta = done.get(name, []), [], 0
        stem = re.sub(r"((_2|_vet|_cq)*_cq)(?=\(|$)", "", name)
        hosts, rows = self.rows_of(year, self.armies_of(card))
        rows = [(old, new) for each, old, new in rows if each in ("", name, stem, stem.partition("(")[0])]
        army = next(iter(self.armies_of(card)), "ger")

        def man(path):
            nonlocal delta
            base = self.origins.get(path, path)
            new = next((b for a, b in rows if a == base), None)
            if not new:
                return path
            if new not in self.shops[year].cards:
                self.problems.append("breed table: %s has no price row in the list of %s" % (new, tag_of(year)))
                return path
            crew = bool(re.search("tankman|crew|driver|vehicle_supporter", base))
            level = self.level(path, crew)
            text = self.bodies.get(path, "")
            recruit = "start(1)" in text and path not in card.content.lower()
            made = self.g["soldier"](year, new, level, crew, army, recruit=recruit)[0] if level and path != base else new
            if made != new:
                self.origins[made] = new
                self.use_breed(year, made)
            return made

        def score(path):
            row = self.shops[year].cards.get(path)
            text = self.new_people[tag_of(year)].get(path, "")
            found = re.search(r"\{score ([\d.-]+)\}", text)
            return self.D(found[1] if found else row.fields.get("score", "0") if row else "0")

        def word(m):
            nonlocal delta
            part = m[0]
            if part.startswith("mp/"):
                new = man(part)
                delta += (score(new) - score(part)) if new != part else 0
                return new
            if part in hosts and part not in keep:
                new = hosts[part]
                if new in hosts:
                    chain.append(new)
                self.hull(year, part, new)
                return new
            return part

        old = card.content.lower()
        content = re.sub(r"[^\s():]+", word, old)
        places = [p.partition(":")[0] for p in self.person.findall(content) for _ in range(int(p.partition(":")[2] or 1))]
        tags = []
        for tag in card.tags:
            mark = re.match(r"(cqr\d+_)(mp/.+)", tag)
            new = man(mark[2]) if mark else ""
            # A recruit equal to the man himself needs no tag.
            if not mark or new != places[int(mark[1][3:-1])]:
                tags.append(mark[1] + new if mark else tag)
        if content == old and tags == card.tags:
            return None
        if chain:
            done[name] = chain
        cost = card.price
        if delta:
            cost += int(self.g["rounded"](delta, "cost"))
        return content, tags, cost

    def old_names(self, year, name, card, keep):
        hosts, rows = self.rows_of(year, self.armies_of(card))
        words = set(re.findall(r"[^\s():]+", card.content.lower())) - set(keep)
        old = sorted((words & (set(hosts) - set(hosts.values()))) | {a for each, a, _ in rows if a in words and each in ("", name, name.partition("(")[0])})
        if old:
            self.tells.append("normal list %s: the card %s still has %s: run its builder first" % (tag_of(year), name, ", ".join(old)))

    def hull(self, year, old, new):
        """The points of a new vehicle: those of the old one, when the list of the year has none."""
        cards = self.shops[year].cards
        if not {"score", "cp"} <= getattr(cards.get(new), "fields", {}).keys() and {"score", "cp"} <= getattr(cards.get(old), "fields", {}).keys():
            part = cards[old]
            self.new_hulls[tag_of(year)][new] = '{"%s" {score %s} {cp %s} {cw %s} {basic}}' % (
                new, part.fields["score"], part.fields["cp"], part.fields.get("cw", "1"))
            copy = v.Card(new)
            copy.fields = {k: part.fields[k] for k in ("score", "cp", "cw") if k in part.fields}
            cards[new] = copy

    def rewrite(self, tag, name, old, new, hosts):
        """Puts the new content, tags and price into the row of a card, in the file that has it."""
        for file in ("experience_%s.inc", "variety_%s.inc", "units_%s.set", "units_%s_pacific.set"):
            path = LISTS / (file % tag)
            if not (self.root / path).is_file():
                continue
            lines = self.text(path).split("\n")
            for i, line in enumerate(lines):
                if re.match(r'\s*\{"%s" ' % re.escape(name), line, re.I) and '{content "' in line:
                    line = re.sub(r'\{content "[^"]*"\}', lambda m: '{content "%s"}' % new[0], line)
                    line = re.sub(r'\{tags "[^"]*"\}', lambda m: '{tags "%s"}' % new[1], line) if old[1] != new[1] else line
                    lines[i] = re.sub(r"\{cost \d+\}", "{cost %s}" % new[2], line) if old[2] != new[2] else line
                elif re.search(r"\bname\(%s\)" % re.escape(name.partition("(")[0]), line, re.I) and (
                        "(" not in name or "side(%s)" % name.partition("(")[2].rstrip(")") in line):
                    lines[i] = re.sub(r"\b(vehicle\d?)\(([^)]+)\)", lambda m: "%s(%s)" % (m[1], hosts.get(m[2].lower(), m[2])), line)
                    if old[1] != new[1] or old[2] != new[2]:
                        self.problems.append("%s: %s is a macro row: change its soldiers by hand" % (path.name, name))
                else:
                    continue
                self.keep(path, "\n".join(lines))
                return
        self.problems.append("no row of the card %s in the files of %s" % (name, tag))

    def points(self):
        """CP and score for the vehicles of Conquest cards that the list of the year does not have, from the nearest year that has them."""
        for tag, card, host in list(no_points(self)):
            year = 445 if tag == "44-45" else int(tag)
            names = (host, host + "_cxv", re.sub("_(foreign|issue)$", "", self.equipment.original(host)))
            part = next((self.shops[y].cards[n] for n in names for y in sorted(self.shops, key=lambda y: abs(min(y, 45) - min(year, 45)))
                         if {"score", "cp"} <= getattr(self.shops[y].cards.get(n), "fields", {}).keys()), None)
            if part is None:
                self.problems.append("%s: no CP and score in any year for %s (card %s)" % (tag, host, card))
                continue
            if host in self.shops[year].cards:  # the list has only its {cw}: the card itself brings the points, as balance.py does it
                for file in ("units_%s.set", "units_%s_pacific.set", "experience_%s.inc", "variety_%s.inc"):
                    path = LISTS / (file % tag)
                    text = self.text(path) if (self.root / path).is_file() else ""
                    new = re.sub(r'(?m)^(\s*\{"%s" .*?)\{tags "' % re.escape(card), lambda m: '%s{cp %s} {score %s} {tags "cq_hull ' % (
                        m[1], part.fields["cp"], part.fields["score"]), text, count=1)
                    if new != text:
                        self.keep(path, new)
                        break
                else:
                    self.problems.append("%s: no row of the card %s" % (tag, card))
            else:
                self.new_hulls[tag][host] = '{"%s" {score %s} {cp %s} {cw %s} {basic}}' % (
                    host, part.fields["score"], part.fields["cp"], part.fields.get("cw", "1"))
            self.told.append("list %s: %s of the card %s had no CP and score: %s, %s as %s" % (
                tag, host, card, part.fields["cp"], part.fields["score"], part.name))

    def star_cards(self, year):
        """A card of several lines whose content is "*" is the vehicle of its own name: it gets the vehicle of the year too."""
        for path in (LISTS / (x % tag_of(year)) for x in ("units_%s.set", "units_%s_pacific.set")):
            text = self.text(path) if (self.root / path).is_file() else ""

            def named(m):
                card = self.shops[year].cards.get(m[2].lower())
                new = self.rows_of(year, self.armies_of(card))[0].get(m[2].lower()) if card else None
                if not new:
                    return m[0]
                self.hull(year, m[2].lower(), new)
                card.fields["content"] = card.fields["content"].replace("*", new, 1)
                return m[1] + new + m[3]

            new = re.sub(r'(?m)(^\t\{"([^"]+)"\n(?:\t\t.*\n)*?\t\t\{content ")\*( \()', named, text)
            if new != text:
                self.keep(path, new)

    def relined(self, year, names, prices):
        """New names and prices in the lines of a year."""
        for name, i, m in list(self.block_lines({year})):
            card = names.get(m[3].lower(), m[3])
            price = prices.get((year, card.lower()), int(m[5]))
            if card != m[3] or price != int(m[5]):
                lines = self.text(LISTS / name).split("\n")
                lines[i] = "%s%s%s%d%s" % (m[1], card, m[4], price, m[6])
                self.keep(LISTS / name, "\n".join(lines))
        for one in self.entries:
            if one["years"][0] == year:
                one["lines"] = [(*l[:2], names.get(l[2].lower(), l[2]), *l[3:6],
                                 prices.get((year, names.get(l[2].lower(), l[2]).lower()), l[6]), *l[7:]) for l in one["lines"]]

    # --- Attached companies, sections and texts ------------------------------------------------------------------------------

    def is_supply(self, year, role, name, known=None):
        """A line of ammunition trucks or crates. logistics.py writes them; they stay as the list has them now.

        known: the (role, card) of the lines that this program found and wrote earlier; a transport that is not there is from others.
        """
        if role == "supply":
            return True
        if role != "transport":
            return False
        if known:
            return (role, name.lower()) not in known
        at = tag_of(year), name.lower()
        if at not in self.supplies:
            if self.lister is None:
                self.lister = v.Mod(str(self.root), None)
            card = self.shops[year].cards.get(name.lower())
            self.supplies[at] = bool(card and self.lister.supply_kind(card)) or bool(re.search("ammo|supply|crate", name.lower()))
        return self.supplies[at]

    def blocks(self):
        """The changed and the new attached companies and sections of the table "blocks"."""
        for item in self.tables.get("blocks", ()):
            path, year, label = LISTS / item["file"], item["year"], "%s:%d" % (item["id"], item["year"])
            text = self.text(path)
            found = {}
            for m in re.finditer(r'(?ms)^\t\{(?:attached|section) "%s" "(\w+)".*?^\t\}\n' % re.escape(item["id"]), text):
                for y in re.search(r"\{years ([\d ]+)\}", m[0])[1].split():
                    found[int(y)] = m
            here = found.get(year)
            now = re.findall(r"(?m)^\t\t\t(\{.*\})$", here[0]) if here else []
            parts = [(x, *re.match(r'\{(\w+) "([^"]+)"', x).groups()) for x in now]
            known = {re.match(r'\{(\w+) "([^"]+)"', x.lower()).groups() for x in (item.get("before") or []) + (item.get("after") or [])}
            guests = [x for x, role, name in parts if self.is_supply(year, role, name, known)]
            now = [x for x in now if x not in guests]
            if here and now == item.get("after"):
                continue
            if here and now != item.setdefault("before", now):
                self.problems.append(label + ": its lines were changed by hand since the last run")
                continue
            like = here or found.get(item.get("like"))
            if not like:
                self.problems.append(label + ": no block to copy")
                continue
            army, rows, skills = like[1], [], []
            for role, name, *_ in item["lines"]:
                card, reason = self.robz_card(year, army, name) if not re.search(r"_cq(\(|$)", name) else (self.shops[year].cards.get(name), "no such card")
                if not card:
                    self.problems.append("%s: %s" % (label, reason))
                    break
                skills.append((card, role))
            if len(skills) < len(item["lines"]):
                continue
            for (card, role), (_, name, units, platoon) in zip(skills, item["lines"]):
                if not re.search(r"_cq(\(|$)", name):
                    skill = item.get("skill", 4)
                    if self.on_foot(card, role):
                        copy = self.sister(year, army, card)
                        if self.squad_of(year, copy)["own"] is not None:
                            skill = self.limit(year, copy, skill, army)
                            name = self.squad_card(year, army, copy, role, skill, skill)
                        else:
                            name = copy
                    else:
                        name = self.crew_card(year, army, card, role, skill)
                made = self.shops[year].cards[name.lower()]
                rows.append('{%s "%s" %d %d %d %d}' % (role, made.name, units, platoon, max(made.men, 1), made.price))
            head = re.match(r"(?s).*?\n\t\t\{units\n", like[0])[0]
            head = re.sub(r"\{years [\d ]+\}", "{years %d}" % year, head)
            for key in ("sectors", "roads"):
                if item.get(key):
                    head = re.sub(r"\{%s [^}]*\}" % key, "{%s %s}" % (key, " ".join('"%s"' % x for x in item[key])), head)
            most = v.MAX_SECTION_LINES if re.match(r"\s*\{section", like[0]) else v.MAX_ATTACHED_LINES
            if len(rows) + len(guests) > most:
                self.problems.append("%s: %d lines and %d supply lines, at most %d" % (label, len(rows), len(guests), most))
                continue
            block = head + "".join("\t\t\t%s\n" % x for x in rows + guests) + "\t\t}\n\t}\n"
            start, end = like.span() if here else (like.end(), like.end())
            self.keep(path, text[:start] + block + text[end:])
            item["after"] = rows
            self.told_blocks.append("%s (%s): %s" % (label, "changed" if here else "new", "; ".join(rows)))

    def texts(self):
        """The rows of the table "texts": {file, old, new}, each a whole row of a language file."""
        for item in self.tables.get("texts", ()):
            path = "as64/localization/" + item["file"]
            text = self.text(path)
            if item["new"] in text:
                continue
            if text.count(item["old"]) != 1:
                self.problems.append("%s: the text %s is there %d times" % (item["file"], item["old"], text.count(item["old"])))
                continue
            self.keep(path, text.replace(item["old"], item["new"]))

    # --- Cards ---------------------------------------------------------------------------------------------------------

    @staticmethod
    def sign(fields, tags):
        rest = tuple(sorted((k, val) for k, val in fields.items() if k not in ("content", "info", "group", "tags")))
        return expanded(fields.get("content", "")), frozenset(t.lower() for t in tags), rest

    def origin(self, year, name):
        """The RobZ card behind a card of Conquest."""
        at = tag_of(year), name
        if at not in self.sources:
            shop = self.shops[year].cards
            card = shop[name]
            self.sources[at] = (self.balance.source(shop, name, SameMen(self.origins, self.tables.get("breed_rows", ())), self.person)
                                if card.fields.get("group", "").startswith("cx_") else card)
        return self.sources[at]

    def men(self, card):
        return [part.partition(":")[0] for part in self.person.findall(card.content.lower())
                for _ in range(int(part.partition(":")[2] or 1))]

    def level(self, path, crew=False):
        """The starting skill of a breed with the weapon that counts, rank included."""
        base = self.origins.get(path, path)
        data = self.g["analyze"](base)
        if not data:
            return None
        _, perks, bonus, _, _, key, _ = data
        text = self.bodies.get(path) or self.g["generated"].get(path)
        key = "tankgun" if crew else key
        value = perks.get(key, "")
        if text:
            found = re.search(r'\{"' + key + r'"\s+"?(lvl_\d+)\b', text)
            value = found[1] if found else value
            if "start(1)" in text and "start(1)" not in data[0]:
                bonus = 0  # a recruit
        return int(value[4:]) + bonus if value.startswith("lvl_") else None

    def addon(self, origin):
        if "(" not in origin.content:
            return None
        host = origin.content.lower().replace("*", origin.name).partition("(")[0].strip()
        return next((z for z in self.g["rules"] if z.name == "addon" and self.g["matches"](z, "match", host)), None)

    def crew_test(self, origin):
        """Which breeds drive the squad's own vehicle."""
        if "(" not in origin.content:
            return lambda base: False
        addon = self.addon(origin)
        words = re.compile(addon.value("crew", "(?!)") if addon else self.balance.DRIVERS)
        return lambda base: bool(words.search(base.split("/")[-1]))

    def squad_of(self, year, name):
        """What a squad card is: the RobZ card, who leads, its lowest possible skill, its own and its present one."""
        at = tag_of(year), name, "squad"
        if at in self.memo:
            return self.memo[at]
        shop = self.shops[year].cards
        card, origin = shop[name], self.origin(year, name)
        promise = self.balance.named(self.balance.card_title(origin), origin) or self.balance.named("", card)
        is_crew = self.crew_test(origin)
        everyone = [(path, self.origins.get(path, path)) for path in self.men(card)]
        foot = [n for n, (_, base) in enumerate(everyone) if not is_crew(base) and self.level(base)]
        lead = None
        own = now = None
        least = 1
        if foot:
            # The same choice of a leader as balance.py.
            skill = {n: self.level(everyone[n][1]) for n in foot}
            named = [n for n in foot if self.balance.LEADER.search(everyone[n][1].split("/")[-1])]
            usual = collections.Counter(skill.values()).most_common(1)[0][0]
            if len(foot) > 1:
                if named and len(named) * 2 <= len(foot):
                    lead = named[0]
                elif not named and skill[foot[0]] > usual:
                    lead = foot[0]
            common = collections.Counter(skill[n] for n in foot if n != lead)
            own = max(common, key=lambda n: (common[n], n))
            # Men whose skill no price tier sets, like radio men, stay as RobZ made them.
            rated = [n for n in foot if self.g["analyze"](everyone[n][1])[4] not in (None, "radio")]
            now = min((self.level(everyone[n][0]) for n in rated), default=None)
            least = next((n for n, word in self.balance.STANDING if word == promise), 1)
            least = max(least, max(self.g["analyze"](everyone[n][1])[2] for n in foot) + 1)
        self.memo[at] = {"origin": origin, "promise": promise, "everyone": everyone, "is_crew": is_crew, "foot": foot,
                         "lead": lead, "own": own, "now": now, "least": least}
        return self.memo[at]

    def limit(self, year, name, skill, army=None):
        info = self.squad_of(year, name)
        top = 9 if info["promise"] == "Ace" else 8
        wished = skill
        skill = max(info["own"] - MOST_SHIFT, min(info["own"] + MOST_SHIFT, skill))
        skill = max(info["least"], 5 if army == "rus_guard" else 1, min(top, skill))
        if skill != wished:
            self.notes["platoon skills moved by a limit (name, starting rank, 9 for Aces, 4 levels)"] += 1
        return skill

    def breed_text(self, path):
        return self.bodies.get(path) or self.g["generated"].get(path) or self.g["analyze"](path)[0]

    def recruit(self, year, path, base, skill, crew, army):
        """The breed of the man who takes this one's place: the same loadout with a lower skill."""
        try:
            name, mp, cls, level = self.g["soldier"](year, base, skill, crew, army, recruit=True)
        except AssertionError:
            self.notes["no recruit breed possible: " + base] += 1
            return None
        if level != skill:
            return None
        kit, other = self.g["items_of"](self.breed_text(path)), self.g["items_of"](self.breed_text(name))
        if name == base and kit != other:  # the RobZ soldier himself has this skill, but the standard make: a copy of him
            raw, perks = self.g["analyze"](base)[:2]
            lines = "\n".join(self.g["perk_line"](k, val) for k, val in perks.items())
            plain = "; Conquest variant of %s\n%s\n" % (base, self.g["perk_block"].sub(lambda m: "\t{perks\n" + lines + "\n\t}", raw).rstrip())
        if kit == other:
            return name
        # The skill of the recruit would give him the standard make of the rifle: he takes over the dead man's.
        text, changes = plain if name == base else self.g["generated"].get(name) or self.bodies[name], []
        assert len(kit) == len(other), (path, name)
        for have, want in zip(other, kit):
            if have != want and (have, want) not in changes:
                assert self.equipment.plain(have) == self.equipment.plain(want), (path, have, want)
                changes.append((have, want))
                text = self.g["exchange"](text, have, want)
        year_key = 44 if year == 445 else year
        part = self.shops[year].cards.get(name)
        row = self.g["people"][year_key][name] if name != base else '{"%s" {tags "%s"} {score %s} {cp %s} {cw %s} {basic} {breed}}' % (
            name, " ".join(part.tags), *(part.fields.get(k, "0") for k in ("score", "cp", "cw")))
        _, _, _, _, _, _, tier = self.g["analyze"](base)
        mp, cp = (self.D(re.search(r"\{%s ([\d.-]+)\}" % k, row)[1]) for k in ("score", "cp"))
        if tier and cls in ("rifles", "snipers"):
            for have, want in changes:
                was, will = (self.g["rifle_tier"](cls, item, tier) for item in (have, want))
                if was.get("mp") and will.get("mp"):
                    mp += self.g["rounded"](self.g["tier_price"](will, "mp", skill) - self.g["tier_price"](was, "mp", skill))
                    if was.get("cp") and will.get("cp"):
                        cp += self.g["rounded"](self.g["tier_price"](will, "cp", skill) - self.g["tier_price"](was, "cp", skill), "cp")
        new = path.rsplit("/", 1)[0] + "/cx_%08x" % self.g["code"](name + " keeps " + " ".join(w for _, w in changes))
        row = re.sub(r"\{score [\d.-]+\}", "{score %s}" % mp, row.replace(name, new))
        row = re.sub(r"\{cp [\d.-]+\}", "{cp %s}" % max(cp, self.D(0)), row)
        assert self.g["generated"].setdefault(new, text) == text, new
        self.g["people"][year_key].setdefault(new, row)
        self.origins[new] = base
        return new

    def use_breed(self, year, path):
        """Writes a soldier that the year's list does not have yet."""
        if path in self.shops[year].cards:
            return
        year_key = 44 if year == 445 else year
        self.new_people[tag_of(year)][path] = self.g["people"][year_key][path]
        if path in self.bodies:
            text = self.g["generated"].get(path)
            if text and text != self.bodies[path]:
                self.notes["soldier files whose RobZ original changed since they were made (kept as they are)"] += 1
        else:
            self.new_breeds[path] = self.g["generated"][path]
            self.origins[path] = self.new_breeds[path].splitlines()[0].split()[-1]

    def card_row(self, name, fields, tags):
        fields = dict(fields, tags=" ".join(tags), info=name)
        order = list(fields)
        return '{"%s" {group "cx_v"} %s}' % (name, " ".join(
            ("{%s %s}" if k in ("charge", "level", "score", "cp", "cw", "cost", "fore") else '{%s "%s"}') % (k, fields[k])
            for k in order if k not in ("group", "icon")))

    def add_card(self, year, origin, fields, tags, title, detail):
        """The name of the card with these men, price and tags: one that the list has, or a new one."""
        at = tag_of(year), self.sign({k: x for k, x in fields.items() if k != "icon"}, tags)
        if at in self.signs:
            return self.signs[at]
        stem, left, side = origin.name.partition("(")
        i = 0
        while stem + self.suffix(i) + left + side in self.reserved:
            i += 1
        name = stem + self.suffix(i) + left + side
        self.reserved.add(name)
        self.signs[at] = name
        self.new_cards[tag_of(year)][name] = self.card_row(name, fields, tags)
        self.titles[name], self.details[name] = title, detail
        card = v.Card(name)
        card.fields = dict(fields, group="cx_v", info=name)
        card.fields.pop("icon", None)
        card.tags, card.is_conquest = [t.lower() for t in tags], True
        for each, shop in self.shops.items():
            if tag_of(each) == tag_of(year):
                shop.cards[name] = card
        self.sources[tag_of(year), name] = origin
        return name

    @staticmethod
    def suffix(index):
        digits = ""
        while index:
            index, digit = divmod(index - 1, 3)
            digits += ("_2", "_vet", "_cq")[digit]
        return digits + "_cq"

    def label(self, origin, name):
        """The plain name of a card, without its skill."""
        if name in self.titles:
            text = self.titles[name]
            text = text[: text.rindex(" [")]
        else:
            labels = self.equipment.labels
            info = origin.fields.get("info", origin.name)
            found = [labels[k] for k in (origin.name, info, info.partition("(")[0], origin.content.split()[0]) if k in labels]
            if not found:
                self.problems.append("no English name for the card %s: add it to card_names.json" % origin.name)
                found = [origin.name.partition("(")[0].replace("_", " ").title()]
            text = re.sub(r"<[^>]+>", "", re.sub(r"\s*\[(?:Veteran|Elite|Ace)\]", "", found[0], flags=re.I)).strip()
        return text

    def fields_of(self, year, card, army):
        """The fields and tags of a new card made from this one."""
        fields = {k: x for k, x in card.fields.items() if k not in ("icon", "group", "tags")}
        fields["content"] = card.content.lower().replace("*", card.name)
        tags = [army if t == "rus" and army == "rus_guard" else t for t in card.tags if not t.startswith("cqr")]
        shop = self.shops[year]
        if not shop.sells(card) and shop.allowed[0] not in tags:
            tags.append(shop.allowed[0])
        if not card.is_conquest:
            # The normal list 44-45 stays as it is and a card of another year may be borrowed: both have the names from before
            # the year tables.
            fields["content"] = re.sub(r"[^\s():]+", lambda m: self.named_now(year, card.name, m[0], army), fields["content"])
        return fields, tags

    def squad_card(self, year, army, name, role, skill, floor):
        """The card with these men at this skill (None: as they are), whose recruits come at `floor`."""
        at = tag_of(year), year, army, name, role, skill, floor
        if at in self.memo:
            return self.memo[at]
        info = self.squad_of(year, name)
        shop = self.shops[year].cards
        card, origin = shop[name], info["origin"]
        generated = card.fields.get("group", "").startswith("cx_")
        fields, tags = self.fields_of(year, card, army)
        content = fields["content"]
        everyone = list(info["everyone"])
        if fields["content"] != card.content.lower().replace("*", card.name):
            everyone = [(self.named_now(year, card.name, path, army), self.named_now(year, card.name, base, army)) for path, base in everyone]
        remake = skill is not None and (skill != info["now"] or not generated)
        cost = card.price
        if remake:
            members, changes, number = [], [], iter(range(len(everyone)))

            def one(match):
                counts = collections.Counter()
                for _ in range(int(match[0].partition(":")[2] or 1)):
                    n = next(number)
                    path, base = everyone[n]
                    if not info["is_crew"](base):
                        target = skill + (n == info["lead"])
                        if self.level(base):
                            path, mp, cls, actual = self.g["soldier"](year, base, target, False, army)
                            changes.append(self.D(mp) - self.D(shop[base].fields.get("score", "0")))
                        else:
                            data = self.g["analyze"](base)
                            mp, cls = self.D(shop[path].fields.get("score", "0")), data[4] if data else "rifles"
                            actual = None
                        members.append((path, mp, cls, actual))
                        everyone[n] = path, base
                    counts[path] += 1
                return " ".join("%s:%d" % pair for pair in counts.items())

            content = self.person.sub(one, content)
            addon = self.addon(origin)
            if not card.is_special() and members:
                cost = self.g["price"](origin, army, members, addon)
                if "(" in content and not addon:
                    cost += int(self.g["rounded"](sum(changes), "cost"))
        fields["content"], fields["cost"] = content, str(cost)
        for path, _ in everyone:
            if path not in shop:
                self.origins.setdefault(path, self.g["generated"][path].splitlines()[0].split()[-1])
        # The recruits, by the place of the man in the final order.
        paths = [part.partition(":")[0] for part in self.person.findall(content)
                 for _ in range(int(part.partition(":")[2] or 1))]
        marks, levels = [], []
        for slot, path in enumerate(paths):
            base = self.origins.get(path, path)
            crew = info["is_crew"](base)
            level = self.level(path, crew)
            if level:
                levels.append(level)
            if floor and level and level > floor:
                new = self.recruit(year, path, base, floor, crew, army)
                if new and new != path:
                    marks.append("cqr%d_%s" % (slot, new))
        if floor is None:
            marks = [t for t in card.tags if t.startswith("cqr")]
        count = collections.Counter(levels)
        mean = "%.1f" % (sum(levels) / len(levels))
        spread = ", ".join("%d x L%d" % (n, level) for level, n in sorted(count.items()))
        now = skill if skill is not None else info["now"]
        if remake or name not in self.titles:
            word = self.balance.standing(now)
            title = "%s [%sSkill %d]" % (self.label(origin, name), word + " | " if word else "", now)
        else:
            title = self.titles[name]
        lines = ["%s | %d personnel | %d MP" % (role.replace("_", " ").capitalize(), card.men, cost)]
        if generated:
            lines = self.details[name].split(r"\n")
            lines = [x for x in lines if not x.startswith("Replacements - ")]
            lines[0] = re.sub(r"\d+ MP", "%d MP" % cost, lines[0])
            lines = [x for x in lines if not x.startswith("Starting weapon skill")]
        lines.append("Starting weapon skill including rank - %s (mean %s)" % (spread, mean))
        if floor and marks:
            lines.append("Replacements - Skill %d" % floor)
        before = len(self.signs)
        new = self.add_card(year, origin, fields, marks + tags, title, r"\n".join(lines))
        if len(self.signs) != before:
            for path in set(paths) | {m.partition("_")[2] for m in marks}:
                self.use_breed(year, path)
        self.memo[at] = new
        return new

    # --- Guns and vehicles of a change -----------------------------------------------------------------------------------

    def crew_card(self, year, army, origin, role, skill):
        """A gun or vehicle for a new line: the card of the year whose crew is nearest to the formation's skill, or a new one."""
        at = tag_of(year), year, army, origin.name, "crew", skill
        if at in self.memo:
            return self.memo[at]
        shop = self.shops[year]
        found = []
        for name, card in shop.cards.items():
            # Not the cards of this program: a second run would choose others. The same crew gives the same card below.
            if re.match("cx_(?!v$)", card.fields.get("group", "")) and army in card.tags and shop.sells(card):
                if name.startswith(origin.name.partition("(")[0]) and getattr(self.source_or_none(year, name), "name", "") == origin.name:
                    mean = re.search(r"mean ([\d.]+)", self.details.get(name, ""))
                    if mean and " load" not in self.details[name]:
                        found.append((abs(float(mean[1]) - skill), len(name), name))
        if found:
            self.memo[at] = min(found)[2]
            return self.memo[at]
        fields, tags = self.fields_of(year, origin, army)
        content = fields["content"]
        for level in dict.fromkeys((max(1, min(8, skill)), 5)):
            number = iter(range(origin.men))
            levels = []

            def one(match):
                counts = collections.Counter()
                for _ in range(int(match[0].partition(":")[2] or 1)):
                    next(number)
                    path, _, _, actual = self.g["soldier"](year, match[0].partition(":")[0], level, True, army)
                    counts[path] += 1
                    levels.append(actual or level)
                return " ".join("%s:%d" % pair for pair in counts.items())

            made = self.person.sub(one, content)
            have, makes = set(self.files), dict(self.equipment.created)
            made, tier = self.equipment.fit(self.root, self.keep, made, levels, role)
            if set(self.files) == have:
                break
            # A better make that no file has yet would need a new gun and vehicle: the crew stays below Veteran instead.
            for path in set(self.files) - have:
                del self.files[path]
            self.equipment.created.clear()
            self.equipment.created.update(makes)
        fields["content"] = made
        for host in re.findall(r"(?:^|\s)([\w.-]+)\s*\(", made):
            if host in shop.cards and {"score", "cp"} <= shop.cards[host].fields.keys():
                continue
            family = re.sub("_(foreign|issue)$", "", self.equipment.original(host))
            part = next((self.shops[y].cards[n] for n in (host, self.equipment.original(host), family)
                         for y in sorted(self.shops, key=lambda y: abs(min(y, 45) - min(year, 45)))
                         if {"score", "cp"} <= getattr(self.shops[y].cards.get(n), "fields", {}).keys()
                         and not self.shops[y].cards[n].is_special()), None)
            if not part:
                self.problems.append("%s in %d: no CP and score for %s" % (origin.name, year, host))
            elif host in shop.cards:
                fields.update(cp=part.fields["cp"], score=part.fields["score"])
                tags.insert(0, "cq_hull")
            else:
                self.new_hulls[tag_of(year)][host] = '{"%s" {score %s} {cp %s} {cw %s} {basic}}' % (
                    host, part.fields["score"], part.fields["cp"], part.fields.get("cw", "1"))
        count = collections.Counter(levels)
        mean = sum(levels) / len(levels) if levels else 0
        title = "%s [%s%.1f]" % (self.label(origin, ""), (tier + " | Crew ") if tier else "Skill ", mean)
        detail = "%s | %d personnel | %d MP" % (role.replace("_", " ").capitalize(), origin.men, origin.price)
        if tier:
            detail += r"\nEquipment tier - " + tier
        detail += r"\nStarting weapon skill including rank - %s (mean %.1f)" % (
            ", ".join("%d x L%d" % (n, x) for x, n in sorted(count.items())), mean)
        fields["cost"] = str(origin.price)
        name = self.add_card(year, origin, fields, tags, title, detail)
        for part in self.person.findall(made):
            path = part.partition(":")[0]
            self.use_breed(year, path)
        self.memo[at] = name
        return name

    def source_or_none(self, year, name):
        try:
            return self.origin(year, name)
        except (ValueError, KeyError):
            return None

    # --- Entries ---------------------------------------------------------------------------------------------------------

    def robz_card(self, year, army, name):
        """The RobZ card that a change names, with or without its army, or None and the reason."""
        shop = self.shops[year]
        reason = "the list of %s has no card %s" % (tag_of(year), name)
        stem, left, side = name.lower().partition("(")
        side = left + side or "(%s)" % army
        for each in (name.lower(), stem + side, stem + "_cq" + side, stem + "_cq"):  # _cq: a card that only Conquest has
            card = shop.cards.get(each)
            if not card:
                continue
            if not card.fields.get("button") or not {army, "rus" if army == "rus_guard" else army} & set(card.tags):
                reason = "%s in %d: not a card of this army" % (each, year)
            elif card.is_special():
                reason = "%s costs special points: Conquest needs a price by hand" % each
            elif card.price <= 1:
                reason = "%s has no price" % each
            else:
                if not shop.sells(card):
                    # The list of a year holds the cards of all years: men, kit and price are there, the year tag is not.
                    # The generated copy gets the tag; it is a card of Conquest only, so the normal shop stays as it is.
                    self.borrowed.add("%s in %s" % (each, tag_of(year)))
                return self.source_or_none(year, each) or card, ""
        return None, reason

    def on_foot(self, card, role):
        return "(" not in card.content or role.replace("_", " ").capitalize() in self.balance.INFANTRY

    def sister(self, year, army, origin):
        """The card to copy: the first one that Conquest already has of this RobZ card, else the RobZ card itself."""
        at = tag_of(year), army, origin.name
        if at not in self.sisters:
            stem = origin.name.partition("(")[0]
            self.sisters[at] = next((n for n, c in self.shops[year].cards.items() if n.startswith(stem)
                                     and c.fields.get("group", "").startswith("cx_") and army in c.tags
                                     and c.fields["group"] != "cx_v" and getattr(self.source_or_none(year, n), "name", "") == origin.name
                                     and "Starting weapon skill" in self.details.get(n, "")), origin.name)
        return self.sisters[at]

    @staticmethod
    def cut(units, platoon):
        """The squads of each platoon of a line."""
        count = max(1, -(-units // platoon))
        return [units // count + (i < units % count) for i in range(count)]

    def exchanged(self, one, card):
        """The RobZ card that takes the place of this one in these sectors and this year (table "exchange"), or None."""
        year, army = one["years"][0], one["army"]
        for row in self.exchange:
            if row["year"] == year and row["army"] == army and one["sectors"] and set(one["sectors"]) <= set(row["sectors"]):
                origin = self.source_or_none(year, card.lower())
                if origin is not None and origin.name == row["card"]:
                    return row["new"]
        return None

    def change(self, one, spec, lines, rest=0):
        """The lines after the changes of the spec, and plain errors. `rest` is the price of the lines outside `lines`.

        Tanks, guns and added squads may not raise the full price by more than 10 percent: the change that costs most
        gives up units until it fits, one unit at least stays."""
        shop, trim = self.shops[one["years"][0]].cards, collections.Counter()
        was = rest + sum(shop[x["card"].lower()].price * x["units"] for x in lines)
        wanted = None
        while True:
            self.told = []
            done, sizes, errors = self.apply(one, spec, lines, trim)
            if errors:
                return done, errors
            will = rest + sum(shop[x["card"].lower()].price * x["units"] for x in done)
            wanted = wanted or will
            big = [(d["more"] * d["units"], n) for n, d in sizes.items() if d["units"] > 1 and d["more"] > 0]
            if will <= was * (1 + MOST_PRICE) or not big:
                break
            trim[max(big)[1]] += 1
        self.tells += self.told
        for n, less in trim.items():
            self.trims.append("%s: %s %d units in place of %d; full price %+.1f%%, without the limit %+.1f%%" % (
                key_of(one), spec["changes"][n]["card"], sizes[n]["units"], sizes[n]["units"] + less,
                (will / was - 1) * 100, (wanted / was - 1) * 100))
        if will > was * (1 + MOST_PRICE):
            self.trims.append("%s: the changes raise the full price by %.1f%%; nothing is left to take out" % (
                key_of(one), (will / was - 1) * 100))
        self.strength[key_of(one)] = [sum(shop[x["card"].lower()].men * x["units"] for x in part) for part in (lines, done)]
        return done, []

    def find_line(self, one, lines, ch, units):
        """The index of the line that a change names, or None. Of equal lines: the one that "why" names, else the last large enough."""
        year, company, role = one["years"][0], ch["company"], ch["role"]
        named = str(ch.get("line_card")).lower()
        here = [i for i, x in enumerate(lines) if x["company"] == company and not x.get("new")]
        same = [i for i in here if lines[i]["card"].lower() == named]
        if not same:  # the plain name of the RobZ card will do too
            stem = re.sub("_cq$", "", named.partition("(")[0])
            same = [i for i in here if re.sub("_cq$", "", self.origin(year, lines[i]["card"].lower()).name.partition("(")[0]) == stem]
        same = [i for i in same if lines[i]["role"] == role] or same
        size = re.search(r"line of (\d+)", str(ch.get("why")))
        if size and len(same) > 1:
            same = [i for i in same if lines[i]["units"] == int(size[1])] or same
        large = [i for i in same if lines[i]["units"] >= (units or 1)]
        return (large or same or [None])[-1]

    def apply(self, one, spec, lines, trim):
        """One pass over the changes: (lines, {number of a change that the price limit can cut: units and price}, errors)."""
        year, army = one["years"][0], one["army"]
        errors, sizes = [], {}
        lines = [dict(line) for line in lines]
        shop = self.shops[year].cards
        for n, ch in enumerate(spec.get("changes") or ()):
            where = "%s, change %d (%s %s)" % (key_of(one), n + 1, ch.get("op"), ch.get("card") or ch.get("line_card"))
            op, company, role = ch.get("op"), ch.get("company"), ch.get("role")
            if op not in ("split", "replace", "add", "remove"):
                errors.append(where + ": op must be split, replace, add or remove")
                continue
            if company not in (*v.COMPANIES, "attached") or role not in v.ROLES:
                errors.append("%s: unknown company %s or role %s" % (where, company, role))
                continue
            units = ch.get("units")
            if op != "replace" and (not isinstance(units, int) or not 1 <= units <= v.MAX_LINE_UNITS):
                errors.append("%s: units must be a number from 1 to 99" % where)
                continue
            card = None
            if op != "remove":
                card, reason = self.robz_card(year, army, str(ch.get("card")))
                if not card:
                    errors.append("%s: %s" % (where, reason))
                    continue
            at = None
            if op != "add":
                at = self.find_line(one, lines, ch, units if op != "replace" else None)
                if at is None:
                    errors.append("%s: the %s company has no line %s" % (where, company, ch.get("line_card")))
                    continue
            if op == "remove":
                if units > lines[at]["units"]:
                    errors.append("%s: the line has %d units" % (where, lines[at]["units"]))
                elif units == lines[at]["units"]:
                    del lines[at]
                else:
                    lines[at]["units"] -= units
                    lines[at]["platoon"] = min(lines[at]["platoon"], lines[at]["units"])
                continue
            platoon = ch.get("platoon") or (lines[at]["platoon"] if at is not None else 1)
            if not isinstance(platoon, int) or not 1 <= platoon <= v.MAX_PLATOON:
                errors.append("%s: a platoon has 1 to %d units" % (where, v.MAX_PLATOON))
                continue
            old = lines[at] if at is not None else None
            goes = 0 if op == "add" else old["units"] if op == "replace" else units
            comes = units if op == "add" else goes
            gun = not self.on_foot(card, role)
            more = card.price
            if op != "add":
                was = shop[old["card"].lower()]
                more -= was.price
                asked = ch.get("new_units") or (units if op == "replace" else None) or goes
                gun = gun or not self.on_foot(was, old["role"])
                if not gun:
                    # Coordinator, 2026-12-30: a formation keeps its men: the number of squads that comes nearest to the men
                    # that go, at least one and at most twice the old number. "new_units" of a research file stands.
                    near = min(range(1, 2 * goes + 1), key=lambda k: (abs(k * card.men - goes * was.men), k))
                    comes = ch.get("new_units") or near
                    if near != comes or comes != asked:
                        self.told.append("%s: %d x %s (%d men) for %d x %d men; the research asks for %d, the rule for %d" % (
                            where, comes, card.name, card.men, goes, was.men, asked, near))
                    if comes != asked:  # the same number of platoons
                        platoon = max(1, min(v.MAX_PLATOON, -(-comes // -(-asked // platoon))))
            if gun or op == "add":
                comes -= trim[n]
                goes = 0 if op == "add" else comes
                sizes[n] = {"units": comes, "more": more}
            platoon = min(platoon, comes)
            new = {"company": company, "role": role, "card": card.name, "units": comes, "platoon": platoon, "new": True,
                   "attached": bool(ch.get("attached", old["attached"] if old else gun and company == "support"))}
            if op == "add":
                last = [i for i, x in enumerate(lines) if x["company"] == company and x["role"] == role]
                lines.insert(last[-1] + 1 if last else len(lines), new)
                continue
            new["like"] = old["card"]
            if goes == old["units"] and op == "replace" or not gun and op == "replace":
                lines[at] = new
                continue
            if goes >= old["units"]:
                errors.append("%s: the line has %d units, a split of %d leaves none (use replace)" % (where, old["units"], goes))
                continue
            # The platoon that goes: the one that the research names, else the last.
            parts = self.cut(old["units"], old["platoon"])
            takes = ch.get("takes") or ch.get("platoon_index") or len(parts)
            takes = takes[0] if isinstance(takes, list) else takes
            ahead = sum(-(-x["units"] // x["platoon"]) for x in lines[:at] if x["company"] == company and x["role"] in SQUADS)
            takes = takes - ahead if takes > len(parts) else takes
            left = old["units"] - goes
            first = min(sum(parts[: takes - 1]), left) if ch.get("takes") or ch.get("platoon_index") else left
            pieces = [dict(old, units=first), new, dict(old, units=left - first)]
            lines[at:at + 1] = [dict(x, platoon=min(x["platoon"], x["units"])) for x in pieces if x["units"]]
        if not errors:
            for i, x in enumerate(lines):
                name = self.exchanged(one, x["card"])
                if name:
                    card, reason = self.robz_card(year, army, name)
                    if card:
                        self.told.append("%s, %s: %d x %s in place of %s (table \"exchange\")" % (
                            key_of(one), x["company"], x["units"], card.name, self.origin(year, x["card"].lower()).name))
                        lines[i] = dict(x, card=card.name, new=True, like=x.get("like") or x["card"])
                    else:
                        errors.append("%s: exchange: %s" % (key_of(one), reason))
        return lines, sizes, errors

    def tracked(self, one, spec):
        """The roles whose lines the pass writes."""
        roles = set(SQUADS)
        for ch in spec.get("changes") or ():
            roles.add(ch.get("role"))
            stem = re.sub(r"((_2|_vet|_cq)*_cq)$", "", str(ch.get("line_card")).lower().partition("(")[0])
            if ch.get("op") != "add":
                roles.update(role for company, role, card, *_ in one["lines"]
                             if company == ch.get("company") and card.lower().startswith(stem))
        roles.update(role for _, role, card, *_ in one["lines"] if self.exchanged(one, card))
        return roles

    def lines_of(self, one, roles=None):
        rows = []
        for company, role, card, units, platoon, _, _, where in one["lines"]:
            if roles is None or role in roles:
                rows.append({"company": company, "role": role, "card": card, "units": units, "platoon": platoon,
                             "attached": where in self.attached})
        return rows

    def plan(self, one, spec, before, rest=0):
        """The lines of an entry by its spec: (lines, errors). Pieces of squads have their skill, nothing has its final card."""
        year, army = one["years"][0], one["army"]
        lines, errors = self.change(one, spec, before, rest)
        if errors:
            return None, errors
        mean = spec.get("mean")
        now = [(self.squad_of(year, x["card"].lower())["now"], x["units"]) for x in before if x["role"] in SQUADS]
        average = sum(s * n for s, n in now) / sum(n for _, n in now) if now else 4
        mean = mean if isinstance(mean, (int, float)) else average
        values = spec.get("platoons") or {}
        pieces = []
        for company in v.COMPANIES:
            squads = [x for x in lines if x["company"] == company and x["role"] in SQUADS]
            wanted = values.get(company)
            parts = [(x, size) for x in squads for size in self.cut(x["units"], x["platoon"])]
            if wanted and squads:
                sizes = [len(self.cut(x["units"], x["platoon"])) for x in squads]
                if len(wanted) == len(parts):
                    skills = wanted
                elif len(squads) > 1 and len(wanted) <= min(sizes):  # one value for each platoon, for all its kinds of squads
                    skills = [wanted[i * len(wanted) // size] for size in sizes for i in range(size)]
                else:
                    self.odd.append("%s, %s: %d skills for %d platoons" % (key_of(one), company, len(wanted), len(parts)))
                    skills = [wanted[i * len(wanted) // len(parts)] if len(parts) >= len(wanted)
                              else wanted[round(i * (len(wanted) - 1) / max(1, len(parts) - 1))] for i in range(len(parts))]
            else:
                skills = [None] * len(parts)
            took = 0
            for line in squads:
                card = line["card"].lower()
                card = self.sister(year, army, self.shops[year].cards[card]) if line.get("new") else card
                count = len(self.cut(line["units"], line["platoon"]))
                for (_, size), skill in list(zip(parts, skills))[took:took + count]:
                    if skill is None:
                        old = self.squad_of(year, line["like"].lower())["now"] if line.get("like") else None
                        skill = self.squad_of(year, card)["now"] if not line.get("new") else old or round(mean)
                    asked = int(round(skill))
                    skill = self.limit(year, card, asked, army)
                    pieces.append(dict(line, card=card, origin=self.origin(year, card).name, units=size, skill=skill, asked=asked))
                took += count
            pieces += [dict(x, skill=None) for x in lines if x["company"] == company and x["role"] not in SQUADS]
        self.plain_cards(one, pieces)
        return self.join(one, pieces), []

    def plain_cards(self, one, pieces):
        """Worn platoons of a formation whose name floors leave less than two levels get the plain card of their squad (table "plain")."""
        squads = [x for x in pieces if x["skill"] is not None]
        skills = [x["skill"] for x in squads]
        raised = [x for x in squads if x["skill"] > x["asked"]]
        if not raised or max(skills) - min(skills) >= 2:
            return
        year, done = one["years"][0], 0
        low = min(x["asked"] for x in squads)
        for x in raised:
            plain = self.plain.get("%s:%s" % (tag_of(year), x["origin"]))
            if x["asked"] <= low + 1 and plain:
                card, reason = self.robz_card(year, one["army"], plain)
                if not card:
                    self.problems.append("%s: plain card: %s" % (key_of(one), reason))
                    return
                name = self.sister(year, one["army"], card)
                x.update(card=name, origin=card.name, skill=self.limit(year, name, x["asked"], one["army"]))
                done += x["units"]
        self.flat.append("%s: %d squads have the plain card" % (key_of(one), done) if done else "%s: spread %d, no plain card for %s" % (
            key_of(one), max(skills) - min(skills), sorted({x["origin"] for x in raised})))

    def join(self, one, pieces):
        """Platoons with the same card and skill share a line; then at most 3 skills in a company and 30 lines."""
        def same(a, b):
            return all(a[k] == b[k] for k in ("company", "role", "origin", "platoon", "attached"))

        rows = []
        for piece in pieces:
            other = next((r for r in rows if piece["skill"] is not None and r["skill"] == piece["skill"] and same(r, piece)), None)
            if other:
                other["units"] += piece["units"]
            else:
                rows.append(dict(piece))

        def nearest(rows, company=None):
            """The two lines of one card and company whose skills are nearest; of those the smaller ones."""
            pairs = [(abs(a["skill"] - b["skill"]), a["units"] + b["units"], i, j) for i, a in enumerate(rows)
                     for j, b in enumerate(rows[:i]) if a["skill"] is not None and b["skill"] is not None and same(a, b)
                     and company in (None, a["company"])]
            return min(pairs, default=None)

        def merge(pair, why):
            _, _, i, j = pair
            a, b = rows[j], rows[i]
            skill = a["skill"] if a["units"] >= b["units"] else b["skill"]
            others = {r["skill"] for r in rows if r is not a and r is not b and r["company"] == a["company"] and r["skill"] is not None}
            if a["units"] == b["units"] and abs(a["skill"] - b["skill"]) == 2 and len(others | {(a["skill"] + b["skill"]) // 2}) <= MOST_SKILLS:
                skill = (a["skill"] + b["skill"]) // 2
            self.joins.append("%s, %s, %s: skills %d and %d joined as %d (%s)" % (
                key_of(one), a["company"], a["origin"], a["skill"], b["skill"], skill, why))
            a["skill"] = skill
            a["units"] += b["units"]
            del rows[i]
            for k, c in enumerate(rows):
                if c is not a and c["skill"] == skill and same(a, c):
                    a["units"] += c["units"]
                    del rows[k]
                    break

        for company in v.COMPANIES:
            while len({r["skill"] for r in rows if r["company"] == company and r["skill"] is not None}) > MOST_SKILLS:
                pair = nearest(rows, company)
                if pair:
                    merge(pair, "three skills in a company")
                    continue
                # No two lines of one card are left: the smallest step that takes all platoons of one skill to another one.
                here = [r for r in rows if r["company"] == company and r["skill"] is not None]
                groups = collections.Counter()
                for r in here:
                    groups[r["skill"]] += r["units"]
                steps = [(abs(a - b), groups[a], a, b) for a in groups for b in groups if a != b and all(
                    self.limit(one["years"][0], r["card"], b, one["army"]) == b for r in here if r["skill"] == a)]
                if not steps:
                    self.joins.append("%s, %s: %d skills, no two can be joined" % (key_of(one), company, len(groups)))
                    break
                _, units, old, new = min(steps)
                self.joins.append("%s, %s: the %d squads of skill %d have %d (three skills in a company)" % (key_of(one), company, units, old, new))
                for r in here:
                    if r["skill"] == old:
                        r["skill"] = new
                        twin = next((x for x in rows if x is not r and x["skill"] == new and same(x, r)), None)
                        if twin:
                            twin["units"] += r["units"]
                            rows.remove(r)
        while len(rows) + self.untracked > MOST_LINES:
            pair = nearest(rows)
            if not pair:
                self.joins.append("%s: %d lines, nothing left to join" % (key_of(one), len(rows) + self.untracked))
                break
            merge(pair, "30 lines")
        return rows

    def finish(self, one, rows, roles):
        """The final cards of all lines: {company: [(role, card, units, platoon, men, price, attached)]}, the squads' skills."""
        year, army = one["years"][0], one["army"]
        shop = self.shops[year].cards
        squads = [r["skill"] for r in rows if r["skill"] is not None]
        floor = min(squads) if squads else None
        out = []
        for r in rows:
            card = shop[r["card"].lower()]
            if r["skill"] is not None:
                name = self.squad_card(year, army, card.name, r["role"], r["skill"], floor)
            elif r.get("new") and self.on_foot(card, r["role"]):
                if self.squad_of(year, self.sister(year, army, card))["own"] is None:  # no rated weapon, like a flamethrower team
                    out.append(dict(r, card=self.crew_card(year, army, card, r["role"], round(sum(squads) / len(squads)) if squads else 4)))
                    continue
                like = shop.get(str(r.get("like", "")).lower())
                info = self.squad_of(year, like.name) if like is not None and self.on_foot(like, r["role"]) else {}
                skill = info.get("now") or round(sum(squads) / len(squads)) if squads else info.get("now") or 4
                copy = self.sister(year, army, card)
                name = self.squad_card(year, army, copy, r["role"], self.limit(year, copy, skill, army), floor)
            elif r.get("new"):
                like = re.search(r"mean ([\d.]+)", self.details.get(str(r.get("like", "")).lower(), ""))
                skill = round(float(like[1])) if like else round(sum(squads) / len(squads)) if squads else 4
                name = self.crew_card(year, army, card, r["role"], skill)
            else:
                name = self.team(year, army, card.name, r["role"], floor)
            out.append(dict(r, card=name))
        for r in out:
            r["platoon"] = min(r["platoon"], r["units"])
        return out, floor

    def team(self, year, army, name, role, floor):
        """The card of a team on foot with the recruits of the formation; anything else as it is."""
        card = self.shops[year].cards[name]
        if floor is None or card.is_special() or not self.on_foot(card, role) or "Starting weapon skill" not in self.details.get(name, ""):
            return name
        if not card.fields.get("group", "").startswith("cx_") or " load" in self.details[name]:
            return name
        return self.squad_card(year, army, name, role, None, floor)

    def run(self, spec, keep_going=False):
        """Works out the new text of the lists. Gives the statistics of each entry."""
        self.attached = set()
        texts = {f: self.text(LISTS / f).split("\n") for f in FILES}
        for name, lines in texts.items():
            self.attached |= {"%s:%d" % (name, i + 1) for i, line in enumerate(lines) if re.search(r" attached\s*\}", line)}
        self.report, edits = [], collections.defaultdict(dict)
        for one in self.entries:
            key = key_of(one)
            item = spec.get(key)
            if not item or not any(role in SQUADS for _, role, *_ in one["lines"]):
                continue
            year = one["years"][0]
            roles = self.tracked(one, item)
            here_now = self.lines_of(one)
            before, after = item.get("before"), item.get("after")
            known = {(x["role"], x["card"].lower()) for x in (before or []) + (after or [])}
            # Some half-tracks carry ammunition too: a line that a change of the spec names is not a supply line.
            named = [(ch.get("company"), re.sub(r"((_2|_vet|_cq)*_cq)$", "", str(ch.get("line_card")).lower().partition("(")[0]))
                     for ch in item.get("changes") or () if ch.get("op") != "add"]
            for x in here_now:
                x["guest"] = self.is_supply(year, x["role"], x["card"], known) and (bool(known) or not any(
                    x["company"] == company and x["card"].lower().startswith(stem) for company, stem in named))
            here_all = here_now
            guests = [x for x in here_now if x["guest"]]
            here_now = [{k: y for k, y in x.items() if k != "guest"} for x in here_now if not x["guest"]]
            supplies = {x["card"].lower() for x in guests}
            found = [x for x in here_now if x["role"] in roles]
            if year == 44 and self.renamed:
                before, after = ([dict(x, card=self.renamed.get(x["card"].lower(), x["card"])) for x in part] if part else part
                                 for part in (before, after))
            if before and found not in (before, after):
                old = [x for x in here_now if x["role"] in {y["role"] for y in before}]
                if old not in (before, after):
                    self.problems.append(key + ": its lines were changed by hand since the last run. Delete \"before\" and "
                                         "\"after\" of this entry in variety.json to start from the lines of today")
                    continue
                before = None if old == before else before
                if before is not None:  # a new spec with more roles, after an earlier run
                    before = before + [x for x in here_now if x["role"] in roles - {y["role"] for y in before}]
                roles |= {y["role"] for y in before or ()}
            before = before or found
            self.untracked = sum(x["role"] not in roles for x in here_now) + len(guests)
            rest = sum(l[6] * l[3] for l in one["lines"] if l[1] not in roles or l[2].lower() in supplies)
            try:
                rows, errors = self.plan(one, item, before, rest)
                if errors:
                    self.problems += errors
                    continue
                out, floor = self.finish(one, rows, roles)
            except (AssertionError, KeyError, TypeError, ValueError, StopIteration) as error:
                place = traceback.extract_tb(error.__traceback__)[-1]
                self.problems.append("%s: %s %s (%s, line %d)" % (key, type(error).__name__, error, Path(place.filename).name, place.lineno))
                continue
            fields = ("company", "role", "card", "units", "platoon", "attached")
            final = [{k: x[k] for k in fields} for x in out]
            item["before"] = before
            # The new order of the lines: each role stands where its first line stands today.
            order = []
            for company in v.COMPANIES:
                current = [x for x in here_all if x["company"] == company]
                seen, last = [], []
                while current and current[-1]["guest"]:  # supply lines that are the last ones of the company stay the last
                    last.insert(0, current.pop())
                for x in current:
                    if x["guest"]:
                        order.append(x)
                    elif x["role"] not in roles:
                        name = self.team(year, one["army"], x["card"].lower(), x["role"], floor)
                        order.append(dict(x, card=x["card"] if name == x["card"].lower() else name))
                    elif x["role"] not in seen:
                        seen.append(x["role"])
                        order += [y for y in final if y["company"] == company and y["role"] == x["role"]]
                order += [y for y in final if y["company"] == company and y["role"] not in seen]
                order += last
            item["after"] = [x for x in order if x["role"] in roles and x["card"].lower() not in supplies]
            shop = self.shops[year].cards
            blocks = []
            for company in v.COMPANIES:
                rows = [x for x in order if x["company"] == company]
                if rows:
                    blocks += ["\t\t{" + company]
                    for x in rows:
                        card = shop[x["card"].lower()]
                        price = card.price
                        if card.is_special():
                            price = next(l[6] for l in one["lines"] if l[2] == x["card"])
                        blocks.append('\t\t\t{%s "%s" %d %d %d %d%s}' % (x["role"], x["card"], x["units"], x["platoon"],
                                                                        max(card.men, 1), price, " attached" if x["attached"] else ""))
                    blocks.append("\t\t}")
            name, line = one["where"].split(":")
            start = int(line) - 1
            end = next(i for i in range(start + 1, len(texts[name])) if texts[name][i].rstrip() == "\t}")
            head = next(i for i in range(start, end) if re.match(r"\t\t\{(%s)\s*$" % "|".join(v.COMPANIES), texts[name][i]))
            assert not any(";" in x for x in texts[name][head:end]), "a comment inside the lines of " + key
            edits[name][start] = head, end, blocks
            old = [(self.squad_of(year, x["card"].lower())["now"], x["units"], shop[x["card"].lower()].price, x) for x in before if x["role"] in SQUADS]
            new = [(self.squad_of(year, x["card"].lower())["now"], x["units"], shop[x["card"].lower()].price, x) for x in final if x["role"] in SQUADS]
            self.report.append({"key": key, "army": one["army"], "old": old, "new": new, "floor": floor, "lines": len(order), "order": order,
                                "mean": item.get("mean"), "evidence": item.get("evidence")})
        for name, changes in edits.items():
            lines = texts[name]
            for start, (head, end, blocks) in sorted(changes.items(), reverse=True):
                lines[head:end] = blocks
            text = "\n".join(lines)
            if STAMP not in text:
                text = text.replace("{conquest\n", STAMP + "{conquest\n", 1)
            self.keep(LISTS / name, text)
        self.blocks()
        self.points()
        self.texts()
        for x in self.tables.get("pictures", ()):
            for folder in ("unit_icon", "unit_icon_small"):
                spot = "resource/interface/scene/%s/%%s.ebm" % folder
                source = next((f for f in (self.root / "as64" / (spot % x["from"]), self.root / (spot % x["from"])) if f.is_file()), None)
                if source:
                    self.pictures["as64/" + spot % x["to"]] = source.read_bytes()
                else:
                    self.problems.append("picture: no %s of %s" % (folder, x["from"]))
        self.write_lists()

    # --- Files -------------------------------------------------------------------------------------------------------------

    def write_lists(self):
        for tag in sorted(set(self.new_cards) | set(self.new_people) | set(self.new_hulls)):
            path = LISTS / ("variety_%s.inc" % tag)
            old = self.text(path) if (self.root / path).is_file() else ""
            text = old or STAMP + "; Read by units_%s.set. Never delete a card or a soldier of this file: older saves use them.\n" % tag
            for title, rows in (("soldiers", self.new_people[tag]), ("vehicle parts", self.new_hulls[tag]), ("cards", self.new_cards[tag])):
                if rows:
                    text += "\n; --- %s ---\n" % title + "\n".join(rows.values()) + "\n"
            if text != old:
                self.keep(path, text)
            units = LISTS / ("units_%s.set" % tag)
            text = self.text(units)
            line = '\t(include "variety_%s.inc")\n' % tag
            if line not in text:
                cut = text.rindex("}")
                self.keep(units, text[:cut] + line + text[cut:])
        for path, text in self.new_breeds.items():
            self.keep("as64/resource/set/breed/%s.set" % path, text)
        folder = self.root / "as64/localization"
        added = [name for rows in self.new_cards.values() for name in rows]
        for column, texts in (("desc", self.titles), ("info", self.details)):
            taken = len(list(folder.glob("#robz_experience_%s_variety_*.lng" % column)))
            for i in range(0, len(added), 1500):
                rows = "\n".join('\t\t\t{"%s" "%s"}' % (name, texts[name]) for name in sorted(added)[i:i + 1500])
                self.keep("as64/localization/#robz_experience_%s_variety_%d.lng" % (column, taken + i // 1500), '{tags\n\t{"%s"\n' % column + "".join(
                    '\t\t{"%s"\n%s\n\t\t}\n' % (kind, rows) for kind in ("squad", "entity")) + "\t}\n}\n")
        if self.new_breeds:
            names = self.breed_names()
            taken = [int(f.stem[-2:]) for f in folder.glob("#robz_breeds_*.lng")]
            first = max(9, *taken) + 1
            paths = sorted(self.new_breeds)
            for i in range(0, len(paths), 900):
                entries = collections.defaultdict(list)
                for path in paths[i:i + 900]:
                    _, nation, tail = path.split("/", 2)
                    label = '{"%s" "%s"}' % (tail.split("/")[-1], names[self.origins[path]])
                    for part in reversed(tail.split("/")[:-1]):
                        label = '{"%s" %s}' % (part, label)
                    entries[nation].append("\t\t\t\t" + label)
                lines = ["{tags", '\t{"desc"', '\t\t{"human"', '\t\t\t{"mp"']
                for nation, rows in entries.items():
                    lines += ['\t\t\t{"' + nation + '"'] + rows + ["\t\t\t}"]
                self.keep("as64/localization/#robz_breeds_%02d.lng" % (first + i // 900),
                          "\n".join(lines + ["\t\t\t}", "\t\t}", "\t}", "}"]) + "\n")
        if self.equipment.rifles:
            path = Path("as64/localization/#robz_experience_weapons.lng")
            text = (self.root / path).read_text(encoding="utf8")
            found = {}
            for f in (self.root / "localization/desc").rglob("*.inc"):
                if "weapon" in f.parts:
                    found.update(re.findall(r'(?m)^\s*\{"([^"]+)"\s+"([^"]+)"\}', self.equipment.read(f)))
            rows = "".join('\t\t\t{"%s" "%s [%s]"}\n' % (name, found[base], "Elite" if name.endswith("_elite") else "Veteran")
                           for name, base in sorted(self.equipment.rifles.items()) if '"%s"' % name not in text)
            cut = text.rindex("\t\t}\n\t}\n}")
            self.keep(path, text[:cut] + rows + text[cut:])

    def breed_names(self):
        """What a soldier is called: as the RobZ soldier he copies (balance.py)."""
        names = {}
        for folder in ("vanilla/human/mp", "mod/human"):
            for file in sorted((self.root / "localization/desc" / folder).glob("*.inc")):
                for key, text in re.findall(r'^\s*\{"([^"]+)"\s+"([^"]+)"', file.read_text(encoding="utf8"), re.MULTILINE):
                    names["mp/" + file.stem + "/" + key] = text
        names.update({"mp/ger/43/jager_rifle": "Jäger", "mp/ger/ger_vehicle_supporter": "Geschützbedienung"})
        return names

    def write(self):
        """Writes what differs, each file with the line ends it has (CRLF for a new one)."""
        written = added = grown = 0
        for path, data in self.pictures.items():
            if not (self.root / path).is_file():
                (self.root / path).write_bytes(data)
                written, added, grown = written + 1, added + 1, grown + len(data)
        for path, text in sorted(self.files.items()):
            file = self.root / path
            old = file.read_bytes() if file.is_file() else None
            crlf = old is None or b"\r\n" in old
            data = text.replace("\r\n", "\n").replace("\n", "\r\n" if crlf else "\n").encode("utf8")
            if data == old:
                continue
            file.parent.mkdir(parents=True, exist_ok=True)
            file.write_bytes(data)
            written += 1
            added += old is None
            grown += len(data) - len(old or b"")
        print("%d files written, %d of them new, %+d bytes" % (written, added, grown))

    # --- Figures -------------------------------------------------------------------------------------------------------------

    def print_figures(self):
        rows = self.report
        if not rows:
            print("no entry in the spec")
            return

        def mean(squads):
            return sum(s * n for s, n, *_ in squads) / sum(n for _, n, *_ in squads)

        def cost(squads):
            return sum(p * n for _, n, p, _ in squads)

        print("\nEntries changed by the spec: %d of %d (evidence: %s)" % (len(rows), len(self.entries), dict(
            collections.Counter(r["evidence"] for r in rows))))
        print("New cards: %d (%s)" % (sum(map(len, self.new_cards.values())), ", ".join(
            "%s: %d" % (t, len(c)) for t, c in sorted(self.new_cards.items()))))
        roles = collections.Counter(self.details[n].split(" |")[0] for c in self.new_cards.values() for n in c)
        print("  by role: " + ", ".join("%s %d" % pair for pair in roles.most_common()))
        print("New soldier files: %d; soldier rows: %d; new rifle makes: %s" % (
            len(self.new_breeds), sum(map(len, self.new_people.values())), sorted(self.equipment.rifles) or "none"))
        lines = [r["lines"] for r in rows]
        print("Lines of an entry: middle %d, most %d; over 30: %d" % (sorted(lines)[len(lines) // 2], max(lines), sum(x > 30 for x in lines)))
        was, will = collections.Counter(), collections.Counter()
        for r in rows:
            for s, n, *_ in r["old"]:
                was[s] += n
            for s, n, *_ in r["new"]:
                will[s] += n
        print("Squads by skill   " + "".join("%7d" % s for s in range(1, 10)) + "   mean")
        for title, c in (("before", was), ("after", will)):
            total = sum(c.values())
            print("  %-8s %5d   " % (title, total) + "".join("%6.1f%%" % (100 * c[s] / total) for s in range(1, 10)) +
                  "   %.2f" % (sum(s * n for s, n in c.items()) / total))
        gap = [collections.Counter(max(s for s, *_ in r[k]) - min(s for s, *_ in r[k]) for r in rows) for k in ("old", "new")]
        print("Levels between the weakest and the strongest squad (entries): before %s, after %s" % tuple(
            ", ".join("%d: %d" % pair for pair in sorted(c.items())) for c in gap))
        print("Recruit level (entries): " + ", ".join("%d: %d" % pair for pair in sorted(collections.Counter(r["floor"] for r in rows).items())))
        moves = sorted(((cost(r["new"]) / cost(r["old"]) - 1) * 100, r["key"]) for r in rows)
        middle = moves[len(moves) // 2][0]
        sizes = sorted(abs(m) for m, _ in moves)
        print("Price of the squads of an entry: middle %+.1f%%, 90%% within %.1f%%, lowest %+.1f%% (%s), highest %+.1f%% (%s)" % (
            middle, sizes[int(len(sizes) * 0.9)], *moves[0], *moves[-1]))
        far = [(mean(r["new"]) - mean(r["old"]), r) for r in rows]
        far = sorted(((d, r) for d, r in far if abs(d) > 0.4), key=lambda x: -abs(x[0]))
        print("Entries whose mean moved more than 0.4: %d" % len(far))
        for d, r in far:
            wish = "" if r["mean"] is None else ", the spec wants %.1f" % r["mean"]
            print("  %-70s %.1f -> %.1f%s" % (r["key"], mean(r["old"]), mean(r["new"]), wish))
        off = [(mean(r["new"]) - r["mean"], r) for r in rows if r["mean"] is not None and abs(mean(r["new"]) - r["mean"]) > 0.4]
        print("Entries more than 0.4 from the mean of the spec: %d" % len(off))
        for d, r in sorted(off, key=lambda x: -abs(x[0])):
            print("  %-70s spec %.1f, result %.1f" % (r["key"], r["mean"], mean(r["new"])))
        armies = collections.defaultdict(lambda: ([], []))
        for r in rows:
            armies[r["army"]][0].extend(r["old"])
            armies[r["army"]][1].extend(r["new"])
        print("Mean skill by army: " + ", ".join("%s %.2f -> %.2f" % (a, mean(o), mean(n)) for a, (o, n) in armies.items()))
        off = []
        for r in rows:
            shop = self.shops[int(r["key"].split(":")[1])].cards
            total = sum(shop[x["card"].lower()].men * x["units"] for x in r["order"])
            a, b = self.strength[r["key"]]
            if abs(b - a) > 0.03 * (total - b + a):
                off.append("%s: %d -> %d men (%+.1f%%)" % (r["key"], total - b + a, total, 100 * (b - a) / (total - b + a)))
        for title, items in (("Joined platoons", self.joins), ("Number of skills and platoons differ", self.odd),
                             ("Entries whose men change by more than 3%", off), ("Units set by the men rule, and exchanged cards", self.tells),
                             ("10% price limit", self.trims), ("Spread under two levels because of a floor", self.flat),
                             ("Attached companies and sections", self.told_blocks),
                             ("Cards that the year does not sell (Conquest copies only)", sorted(self.borrowed))):
            print("%s: %d" % (title, len(items)))
            for text in items:
                print("  " + text)
        for text, n in sorted(self.notes.items()):
            print("NOTE %d x %s" % (n, text))


# --- The spec --------------------------------------------------------------------------------------------------------------

def check_entry(item, one):
    """Plain errors of a research entry, apart from its changes (Pass.change finds those)."""
    errors = []
    key = key_of(one)
    mean = item.get("mean")
    if not isinstance(mean, (int, float)) or not 1 <= mean <= 9:
        errors.append("%s: mean %r is no number from 1 to 9" % (key, mean))
    platoons = item.get("platoons")
    if not isinstance(platoons, dict):
        return errors + ["%s: no platoons" % key]
    companies = {company for company, role, *_ in one["lines"] if role in SQUADS}
    changed = {ch.get("company") for ch in item.get("changes") or ()}
    for company, values in platoons.items():
        if company not in v.COMPANIES:
            errors.append("%s: unknown company %s" % (key, company))
        elif not values:
            continue
        elif company not in companies | changed:
            print("NOTE     %s: the %s company has no rifle or assault squads, its values %s are not used" % (key, company, values))
        elif not isinstance(values, list) or not all(isinstance(x, int) and 1 <= x <= 9 for x in values):
            errors.append("%s, %s: skills must be whole numbers from 1 to 9, not %s" % (key, company, values))
    if item.get("evidence") not in ("source", "estimate"):
        errors.append("%s: evidence must be source or estimate" % key)
    elif item["evidence"] == "source" and not item.get("sources"):
        errors.append("%s: evidence is source, but no source is named" % key)
    return errors


def read_research(folder, entries):
    """{key of an entry: its spec} from the research files, and plain errors."""
    known = {key_of(x): x for x in entries}
    found, errors = {}, []
    for file in sorted(Path(folder).glob("[!_]*.json")):
        try:
            data = json.loads(file.read_text(encoding="utf-8-sig"))
        except ValueError as error:
            errors.append("%s: not readable: %s" % (file.name, error))
            continue
        for item in data.get("entries", ()):
            try:
                key = key_of({"id": item["id"], "years": [year_of(y) for y in item["years"]], "sectors": item.get("sectors") or []})
            except (KeyError, ValueError, TypeError) as error:
                errors.append("%s: an entry without a good id or years: %s" % (file.name, error))
                continue
            if key not in known:
                same = [k for k in known if k.split(":")[0] == item["id"]]
                near = [k for k in same if k.split(":")[1] == key.split(":")[1] and set(k.split(":")[2].split("+")) == set(key.split(":")[2].split("+"))]
                if len(near) != 1:
                    errors.append("%s: no entry %s in the lists%s" % (file.name, key, "; there are: " + ", ".join(same) if same else ""))
                    continue
                key = near[0]
            if key in found:
                errors.append("%s: %s comes twice (also in %s)" % (file.name, key, found[key]["file"]))
                continue
            bad = check_entry(item, known[key])
            errors += ["%s: %s" % (file.name, text) for text in bad]
            if not bad:
                found[key] = {k: item[k] for k in ("mean", "platoons", "evidence", "confidence", "sources", "why", "changes") if item.get(k)}
                found[key]["file"] = file.stem
                if file.stem == "eng_east":  # its note: the first values belong to the split card where a line is split
                    found[key]["changes"] = [dict(c, takes=[1]) if c["op"] == "split" and not c.get("takes") else c for c in found[key].get("changes", ())]
    return found, errors


# Tests only: what each platoon of the 1st, 2nd and 3rd company is above or below the present skill, by the groups of
# notes/robz-conquest-squad-experience-plan.md, widened to three skills in a company.
PATTERNS = {"green": ((0, -1, 2), (-1, 0, 1), (1, -1, 0)), "worn": ((-2, 2, 0), (-1, 0, 1), (-1, 3, -2)),
            "line": ((0, -2, 2), (1, 0, -1), (1, -2, 1)), "elite": ((0, -2, 1), (1, 1, -1), (0, 1, -1))}
GROUPS = {**dict.fromkeys("IGC", "green"), **dict.fromkeys("RW", "worn"), **dict.fromkeys("AT", "line")}


def fallback(work):
    settings = json.loads((here / "experience.json").read_text(encoding="utf8"))["settings"]
    found = {}
    for one in work.entries:
        year = one["years"][0]
        squads = [x for x in work.lines_of(one) if x["role"] in SQUADS]
        if not squads:
            continue
        rows = settings.get("%s/%d" % (re.sub(r"_s\d$", "", one["id"]), year), {})
        letter = next((rows[s][0] for s in one["sectors"] if s in rows), "A")
        shape = PATTERNS["line" if letter == "X" else GROUPS.get(letter, "elite")]
        platoons = {}
        for company in v.COMPANIES:
            lines = [x for x in squads if x["company"] == company]
            i, values = 0, []
            for x in lines:
                base = work.squad_of(year, x["card"].lower())["now"]
                for _ in work.cut(x["units"], x["platoon"]):
                    values.append(max(1, min(8, base + shape[v.COMPANIES.index(company) % 3][i % 3])))
                    i += 1
            if values:
                platoons[company] = values
        found[key_of(one)] = {"platoons": platoons, "evidence": "fallback pattern"}
    return found


def write_spec(spec, tables):
    head = ('The spec of tests/conquest/variety.py. "platoons": the skill of each platoon of rifle or assault squads. '
            '"before" and "after": the lines that the program found and wrote; do not edit them.')
    rows = []
    if any(tables.values()):
        rows.append(' "tables": {\n%s\n }' % ",\n".join('  %s: %s' % (json.dumps(k), "[\n%s\n  ]" % ",\n".join(
            "   " + json.dumps(x, ensure_ascii=False) for x in x_all) if isinstance(x_all, list) else json.dumps(x_all, ensure_ascii=False))
            for k, x_all in tables.items() if x_all))
    for key, item in spec.items():
        parts = []
        for field, value in item.items():
            if field in ("before", "after", "changes"):
                parts.append('  "%s": [\n%s\n  ]' % (field, ",\n".join("   " + json.dumps(x, ensure_ascii=False) for x in value)))
            else:
                parts.append('  "%s": %s' % (field, json.dumps(value, ensure_ascii=False)))
        rows.append(" %s: {\n%s\n }" % (json.dumps(key), ",\n".join(parts)))
    text = '{\n "about": %s,\n%s\n}\n' % (json.dumps(head), ",\n".join(rows))
    if not SPEC.is_file() or SPEC.read_text(encoding="utf8") != text:
        SPEC.write_text(text, encoding="utf8", newline="\n")


def read_spec():
    if not SPEC.is_file():
        return {}, {}
    data = json.loads(SPEC.read_text(encoding="utf8"))
    data.pop("about", None)
    tables = data.pop("tables", {})
    return data, tables


def add_row(rows, row, old, new, where):
    """Puts a row into a table. Two names for one thing in the same year and army are an error."""
    for x in rows:
        if x["year"] == row["year"] and x[old] == row[old] and x.get("card") == row.get("card") and x[new] != row[new] and set(x["armies"]) & set(row["armies"]):
            return ["%s, %s: %s is %s in one table and %s in another" % (where, row["year"], row[old], x[new], row[new])]
    if row not in rows:
        rows.append(row)
    return []


def read_tables(folder, tables):
    """Takes the year_units_*.json and breed_rows_*.json of a folder into the tables; gives plain errors."""
    errors, units, breeds = [], tables.setdefault("year_units", []), tables.setdefault("breed_rows", [])
    years = ("41", "42", "43", "44", "44-45", "45")
    for file in sorted(Path(folder).glob("year_units_*.json")):
        data = json.loads(file.read_text(encoding="utf-8-sig"))
        named, whole = data.pop("armies", {}), TABLE_ARMIES.get(file.stem.split("_")[-1])
        for tag, rows in data.items():
            if tag not in years:
                errors.append("%s: unknown year %s" % (file.name, tag))
                continue
            for old, new in rows.items():
                armies = named.get(old) or whole
                if not armies or set(armies) - set(ARMIES):
                    errors.append("%s: no armies, or unknown ones, for %s" % (file.name, old))
                    continue
                errors += add_row(units, {"year": tag, "armies": armies, "old": old, "new": new}, "old", "new", file.name)
    for file in sorted(Path(folder).glob("breed_rows_*.json")):
        for row in json.loads(file.read_text(encoding="utf-8-sig")):
            armies = row.get("armies") or TABLE_ARMIES.get(file.stem.split("_")[-1])
            if not {"year", "old_breed", "new_breed"} <= row.keys() or not armies or str(row["year"]) not in years:
                errors.append("%s: a row needs year, card, old_breed and new_breed, and the file or the row its armies: %s" % (file.name, row))
                continue
            row = {"year": str(row["year"]), "armies": armies, "card": row.get("card") or "", "old_breed": row["old_breed"], "new_breed": row["new_breed"]}
            errors += add_row(breeds, row, "old_breed", "new_breed", file.name)
    return errors


def carry(work, found):
    """Gives 445 the changes of 44 (or 45) of the same formation where the research says nothing about that part. A card that
    the list 44-45 does not sell becomes a card of Conquest. Each is marked "derived" and can be struck as the others."""
    entries, told = {key_of(x): x for x in work.entries}, []

    def plain(name):
        return re.sub(r"((_44|_43|_45)+|(_2|_vet|_cq)*_cq)$", "", re.sub(r"((_2|_vet|_cq)*_cq)$", "", str(name).lower().partition("(")[0]))

    def formation(key):
        return re.sub(r"_s\d$", "", key.split(":")[0])

    for key in [k for k in found if k.split(":")[1] == "445" and CARRIED.get(found[k]["file"]) is not None]:
        spec, one = found[key], entries[key]
        own = {(c["company"], c["role"]) for c in spec.get("changes", ())}
        lines = work.lines_of(one)
        for year in ("44", "45"):
            source = [k for k in found if k.split(":")[1] == year and formation(k) == formation(key)]
            source = sorted(source, key=lambda k: k.split(":")[0] != key.split(":")[0])[:1]
            fresh = []
            for ch in found[source[0]].get("changes", ()) if source else ():
                if (ch["company"], ch["role"]) in own or ch["op"] == "remove":
                    continue
                stem, left, side = ch["card"].lower().partition("(")
                names = dict.fromkeys((stem, re.sub("_44$", "", stem), re.sub("_44$", "", stem) + "_cq", stem + "_cq"))
                shop = work.shops[445]
                sold = [n + left + side for n in names if n + left + side in shop.cards and shop.sells(shop.cards[n + left + side])
                        and shop.cards[n + left + side].fields.get("group") != "cx_v" and not shop.cards[n + left + side].fields.get("group", "").startswith("cx_")]
                if CARRIED[found[key]["file"]] and sold and year == "44":
                    continue  # the file had this card at hand and did not ask for it
                if any(plain(x["card"]) == plain(ch["card"]) and x["company"] == ch["company"] for x in lines):
                    continue
                new = dict(ch, card=(sold or [ch["card"]])[0], derived="from %s, coordinator 2026-12-30" % source[0], confidence="estimate")
                for name in ("takes", "platoon_index", "new_units"):
                    if name in new and ch["op"] == "split":
                        new.pop(name) if name != "new_units" else None
                if ch["op"] != "add":
                    here = [x for x in lines if x["company"] == ch["company"] and x["role"] == ch["role"]]
                    same = [x for x in here if plain(work.origin(445, x["card"].lower()).name) == plain(ch.get("line_base") or ch["line_card"])]
                    line = (same or here or [None])[-1] if same or len(here) == 1 else None
                    if not line:
                        told.append("%s: NOT carried, no such line: %s %s %s for %s" % (key, ch["op"], ch["company"], ch["card"], ch["line_card"]))
                        continue
                    new["line_card"] = line["card"]
                    if ch["op"] == "split" and line["units"] <= ch["units"]:
                        told.append("%s: NOT carried, the line has %d units: %s %s" % (key, line["units"], ch["company"], ch["card"]))
                        continue
                    if ch["op"] == "replace":
                        new["units"] = line["units"]
                fresh.append(new)
                told.append("%s: %s %s %s %d x %s (from %s)" % (key, ch["op"], ch["company"], ch["role"], new["units"], new["card"], year))
            if fresh:
                spec["changes"] = spec.get("changes", []) + fresh
                break
    return told


def override(folder, found, entries, tables, only_tables=False):
    """The corrections of _overrides.json: strikes and more changes for entries, and the tables. Gives plain errors."""
    file, errors = Path(folder) / "_overrides.json", []
    if not file.is_file():
        return errors
    data = json.loads(file.read_text(encoding="utf-8-sig"))
    for name in ("exchange", "plain", "texts", "blocks", "pictures"):
        fresh = data.get(name) or ([] if name != "plain" else {})
        if name == "blocks":  # keeps what an earlier run found and wrote
            old = {(x["id"], x["year"]): x for x in tables.get(name, ())}
            fresh = [dict(x, **{k: old[x["id"], x["year"]][k] for k in ("before", "after") if k in old.get((x["id"], x["year"]), {})}) for x in fresh]
        tables[name] = fresh
    # "more_units": rows beside those of the year_units files, for the armies they name.
    for x in data.get("more_units", ()):
        for tag in x["years"]:
            errors += add_row(tables.setdefault("year_units", []), {"year": tag, "armies": x["armies"], "old": x["old"], "new": x["new"]}, "old", "new", file.name)
    for x in data.get("more_breeds", ()):
        row = {"year": x["year"], "armies": x["armies"], "card": x.get("card", ""), "old_breed": x["old"], "new_breed": x["new"]}
        errors += add_row(tables.setdefault("breed_rows", []), row, "old_breed", "new_breed", file.name)
    for item in () if only_tables else data.get("entries", ()):
        keys = [key_of(x) for x in entries if x["id"] == item["id"] and x["years"] == [year_of(y) for y in item["years"]]
                and set(item.get("sectors") or x["sectors"]) == set(x["sectors"])]
        if len(keys) != 1 or keys[0] not in found:
            errors.append("_overrides.json: %s %s names %d entries" % (item["id"], item["years"], len(keys)))
            continue
        spec = found[keys[0]]
        for row in item.get("strike", ()):
            hit = [c for c in spec.get("changes", ()) if c.get("company") == row["company"] and row["card"] in (c.get("card"), c.get("line_card"))]
            if len(hit) != 1:
                errors.append("_overrides.json: %s: %d changes with %s" % (keys[0], len(hit), row["card"]))
                continue
            spec["changes"].remove(hit[0])
            spec.setdefault("struck", []).append(dict(hit[0], struck=row["why"]))
        if item.get("changes"):
            spec["changes"] = spec.get("changes", []) + item["changes"]
        spec.update({k: item[k] for k in ("mean", "platoons") if k in item})
    return errors


def main():
    global SPEC
    args = sys.argv[1:]
    if "--spec" in args:  # a trial run on a copy of the mod keeps its own spec
        SPEC = Path(args[args.index("--spec") + 1])
    if not args or args[0].startswith("-"):
        sys.exit(__doc__)
    folder = args[args.index("--research") + 1] if "--research" in args else None
    spec, tables = read_spec()
    errors = read_tables(args[args.index("--tables") + 1], tables) if "--tables" in args else []
    if folder:
        file = Path(folder) / "_overrides.json"
        if file.is_file():
            data = json.loads(file.read_text(encoding="utf-8-sig"))
            tables.update({k: data[k] for k in ("exchange", "plain") if k in data})
            errors += override(folder, {}, [], tables, only_tables=True)
    work = Pass(args[0], tables)
    work.attached = set()
    if folder:
        found, bad = read_research(folder, work.entries)
        errors += bad + override(folder, found, work.entries, tables)
        carried = carry(work, found)
        print("Changes of 44 and 45 carried over to 445: %d" % len(carried))
        for text in carried:
            print("  " + text)
        for key, item in found.items():
            old = spec.get(key, {})
            spec[key] = dict(item, **{k: old[k] for k in ("before", "after") if k in old})
        print("%d entries in the research files, %d errors" % (len(found), len(errors)))
    if "--fallback" in args:
        for key, item in fallback(work).items():
            spec.setdefault(key, item)
    order = {key_of(x): i for i, x in enumerate(work.entries)}
    errors += ["%s: no entry of the lists" % key for key in spec if key not in order]
    spec = {key: spec[key] for key in sorted(spec, key=lambda k: order.get(k, 0)) if key in order}
    work.run(spec)
    missing = [key_of(x) for x in work.entries if key_of(x) not in spec and any(l[1] in SQUADS for l in x["lines"])]
    errors += work.problems
    work.print_figures()
    print("Soldiers with the changed kit of their RobZ soldier: %d %s" % (len(work.refreshed), ", ".join(work.refreshed)))
    print("Cards of armies outside a table row that keep the old name (list only): %d" % sum(map(len, work.outside.values())))
    for (tag, old, army), cards in sorted(work.outside.items()):
        print("  %s %s, %s: %s" % (tag, old, army, ", ".join(cards)))
    print("Entries without a spec: %d %s" % (len(missing), missing[:20] or ""))
    for text in errors:
        print("ERROR    " + text)
    print("%d errors" % len(errors))
    if "--dry" in args:
        return 1 if errors else 0
    if errors and "--keep-going" not in args:
        print("Nothing written: correct the errors, or use --keep-going to leave those entries as they are")
        return 1
    work.write()
    write_spec(spec, tables)
    return 0


if __name__ == "__main__":
    sys.exit(main())
