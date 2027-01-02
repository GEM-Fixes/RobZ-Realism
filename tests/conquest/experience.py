"""Build Conquest-only variants from a pristine mod folder into a separate mod overlay."""
import collections
import hashlib
import json
import re
import sys
from pathlib import Path
from functools import lru_cache
from decimal import Decimal as D, ROUND_HALF_UP

import check_conquest_data as v
import equipment
import reinforcements
import specialists

balance_only = sys.argv[1] == '--balance'
source, output = map(Path, sys.argv[2:] if balance_only else sys.argv[1:])
assert source.resolve() != output.resolve()
here = Path(__file__).parent
research = json.loads((here / 'experience.json').read_text(encoding='utf8'))
mod = v.Mod(str(source), None)
atlas = v.Atlas(mod.resource)
battalions, attached = v.read_battalions(mod.resource, atlas.extra, {})
sections = v.read_sections(mod.resource)
shops = {y: mod.shop(p, atlas.sides) for y, p in atlas.presets.items()}
folder = Path('as64/resource/set/multiplayer/conquest')
root = mod.resource
breed = Path('set/breed')
model = v.read(root, '/set/multiplayer/units/price_model.inc')[0]
rules = model.get('squad').blocks
groups = {g.values[0]: g for g in model.blocks if g.name == 'weapon_group'}
fixed = {'mp/'+p for g in model.blocks if g.name == 'special' for p in g.get('breeds').values}
priority = model.get('main_priority').values
rank = {q.name: q for q in v.read(root, '/set/ability/veterancy.set')}
reader = v.Reader(root)
for path in ['breed_macros.inc', 'mp/robz_vet.inc', 'mp/ger_ss/veterancy_generic.inc',
             'mp/ger/_body/jager_rifle.inc']:
    reader.open('/set/breed/' + path)
    reader.tree()


def save(file, text):
    dest = output / file
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(text, encoding='utf8')


def matches(block, field, name):
    return block.get(field) and any(re.search(p, name) for p in block.get(field).values)


def rounded(n, key='mp'):
    return n.quantize(D(model.get('rounding').value(key)), rounding=ROUND_HALF_UP)


def tier_price(tier, field, level):
    values = list(map(D, tier.get(field).values))
    return min((abs(i-level), i, price) for i, price in enumerate(values, 1) if price >= 0)[2]


stuff = collections.defaultdict(list)
for file in sorted((Path(root) / 'set/stuff').rglob('*')):
    if file.is_file() and file.suffix != '.pattern' and '_settings' not in file.parts:
        stuff[file.name.split('.')[0].lower()].append(file.relative_to(Path(root) / 'set/stuff').as_posix().lower())


@lru_cache(None)
def weapon_perk(item):
    """The skill a weapon uses in the game follows its stuff folder (the model's skill_from_item):
    an StG 44 fires with the smg perk, although the model prices it with the carbines."""
    words = item.split()
    found = [(10 + sum(w in p for w in words), -len(p), p) for p in stuff['_'.join(words)]]
    found += [((w == words[-1]) + sum(o in p for o in words if o != w), -len(p), p) for w in words for p in stuff[w]]
    if not found:
        return None
    path = max(found)[2]
    if path.startswith('rifle/ptr/'):
        return 'at_rifle'
    return {'smg': 'smg', 'rifle': 'rifle', 'mgun': 'mgun', 'pistol': 'pistol',
            'bazooka': 'rocketlauncher'}.get(path.split('/')[0])


@lru_cache(None)
def analyze(path):
    file = Path(root) / breed / (path + '.set')
    if not file.exists():
        assert path == 'mp/jap/jap_kanoeshidan_type38rifle', path
        return
    raw = equipment.read(file)
    parser = v.Reader(root, False)
    parser.defines = reader.defines.copy()
    parser.stack = [v.Source(raw, path)]
    body = next(q for q in parser.tree() if isinstance(q, v.Block))
    if 'breed_body_jager_rifle' in raw:
        inc = (Path(root) / breed / 'mp/ger/_body/jager_rifle.inc').read_text()
        raw = raw.splitlines()[0] + '\n' + inc[inc.index('{breed'):inc.rindex(')')]
    perks = {q.name: (q.values[0] if q.values else '') for q in body.get('perks').blocks}
    start = max((q.name for q in body.get('veterancy').blocks if float(q.values[0]) <= 0), default='')
    bonus = int(rank[start].value('weapon_skill')) if start else 0
    cannon = D(rank[start].value('cannon')) if start else D(0)
    items = [q.values[0].lower() for q in body.get('inventory').blocks if q.name == 'item']
    carried = {re.sub(r'^ammo\s+', '', item) for item in items}
    for cls in priority:
        group = groups[cls]
        tiers = {t.values[0]: t for t in group.blocks if t.name == 'tier'}
        for item in items:
            tier = next((t for t in tiers.values() if t.get('items') and item in t.get('items').values), None)
            if not tier:
                continue
            tier = next((t for t in tiers.values() for test in t.blocks if test.name == 'when_carried'
                         and test.values[0] == item and any(a in carried for a in test.values[1:])), tier)
            tier = tiers.get(tier.value('as'), tier)
            key = weapon_perk(item) if model.get('skill_from_item') else None
            if not perks.get(key, '').startswith('lvl_'):
                key = group.value('skill')
            if not perks.get(key, '').startswith('lvl_'):
                key = 'rifle'
            return raw, perks, bonus, cannon, cls, key, tier
    for item in items:
        # A weapon the price sheet does not list, like the PPD-40: the model's "undetermined" tier of its kind.
        key = weapon_perk(item)
        cls = {'smg': 'smg', 'rifle': 'rifles', 'mgun': 'mg'}.get(key)
        if cls and perks.get(key, '').startswith('lvl_') and path not in fixed:
            tiers = {t.values[0]: t for t in groups[cls].blocks if t.name == 'tier'}
            return raw, perks, bonus, cannon, cls, key, tiers[tiers['undetermined'].value('as')]
    return raw, perks, bonus, cannon, None, 'rifle', None


def code(text):
    return int(hashlib.sha256(text.encode()).hexdigest()[:8], 16)


people = collections.defaultdict(dict)
cards = collections.defaultdict(dict)
generated = {}
person = re.compile(r'\bmp/[\w/-]+(?::\d+)?')
perk_block = re.compile(r'(?ms)^([ \t]*)\{perks\s*\n.*?^\1\}')


# Perks that only some versions know, and the (mod ...) block that they stand in: the original game and an older AS64 would refuse them.
perk_mods = {'tunneling': 'as64_tunnels'}


def perk_line(name, value):
    """The game reads a perk's number or level bare and its text ("150%", "mp_soldier") quoted."""
    if name in perk_mods:
        return '\t\t(mod "%s" {"%s" %s})' % (perk_mods[name], name, value)
    if not value:
        return '\t\t{"%s"}' % name
    return ('\t\t{"%s" %s}' if v.BARE_PERK.fullmatch(value) else '\t\t{"%s" "%s"}') % (name, value)


@lru_cache(None)
def items_of(raw):
    parser = v.Reader(root, False)
    parser.defines = reader.defines.copy()
    parser.stack = [v.Source(raw, 'breed')]
    body = next(q for q in parser.tree() if isinstance(q, v.Block))
    return [q.values[0].lower() for q in body.get('inventory').blocks if q.name == 'item']


def rifles_of(path):
    return [x for x in dict.fromkeys(items_of(analyze(path)[0])) if x in equipment.armoury(source)[1]]


kit = dict(re.findall(r'(?ms)^\(define "([^"]+)"\s*\n(.*?)^\)', equipment.read(Path(root) / breed / 'breed_kit.inc')))


def exchange(raw, old, new):
    """The same soldier with another rifle. A kit macro that names the old one is written out."""
    before = items_of(raw)
    named = re.compile(r'(\{item\s+")' + re.escape(old) + '(?=")', re.I)
    raw = re.sub(r'(\bgun\()' + re.escape(old) + r'(?=\))', lambda m: m[1] + new, raw, flags=re.I)
    raw = re.sub(r'(?m)^([ \t]*)\("([\w-]+)"\)[^\n]*$', lambda m: '\n'.join(
        m[1] + line.strip() for line in kit[m[2]].splitlines() if line.strip())
        if named.search(kit.get(m[2], '')) else m[0], raw)
    raw = named.sub(lambda m: m[1] + new, raw)
    assert items_of(raw) == [new if x == old else x for x in before], (old, new, before, items_of(raw))
    return raw


def rifle_tier(cls, item, tier):
    """The price tier of a rifle. A make that RobZ has not is a Veteran rifle; scoped rifles have one price."""
    tiers = {t.values[0]: t for t in groups[cls].blocks if t.name == 'tier'}
    found = next((t for t in tiers.values() if t.get('items') and item in t.get('items').values), None)
    if found:
        return tiers.get(found.value('as'), found)
    return tiers['vet'] if cls == 'rifles' and item.endswith('_vet') else tier


def soldier(y, path, target, mounted, army, recruit=False):
    base = shops[y].cards[path]
    mp, cp, cw = [D(base.fields.get(k, '0')) for k in ('score', 'cp', 'cw')]
    data = analyze(path)
    if not data:
        return path, mp, 'rifles', 5
    raw, orig, bonus, cannon, cls, key, tier = data
    perks = orig.copy()
    if recruit and bonus >= target:
        # A recruit cannot have a base perk below one. Use the ordinary start of the same rank table.
        raw,n = re.subn(r'start\([235]\)', 'start(1)', raw)
        assert n, path
        bonus, cannon = 0, D(0)
    if mounted:
        level = max(1, target - bonus)
        perks['tankgun'] = perks['mgun'] = 'lvl_' + str(level)
        perks['cannon'] = str(D('0.75') + D('0.05') * target - cannon)
        if key != 'mgun':
            tier = None
    elif not tier or cls == 'radio' or cp < 0:
        value = orig.get(key, '')
        actual = int(value[4:]) + bonus if value.startswith('lvl_') else None
        if not recruit or not actual:
            return path, mp, cls, actual
        level = max(1, target-bonus)
        perks[key] = 'lvl_' + str(level)
        tier = None
    else:
        level = max(1, target - bonus)
        perks[key] = 'lvl_' + str(level)
    effective = level + bonus
    # The rifle follows the skill of the man, up and down.
    carried = tier
    if not mounted and tier and cls in ('rifles', 'snipers') and key == 'rifle':
        own = int(orig[key].split('_')[-1]) + data[2]
        for item in rifles_of(path):
            other = equipment.rifle_for(source, save, item, effective, own)
            if other != item:
                raw = exchange(raw, item, other)
                carried = rifle_tier(cls, other, tier)
    # The loadout, health, rank and add-ons are identical. Only the main tier changes.
    if tier and tier.get('mp') and path not in fixed:
        old = min(10, int(orig[key].split('_')[-1]) + bonus)
        def delta(field):
            return tier_price(carried, field, effective) - tier_price(tier, field, old)
        factor = next((D(z.value('factor')) for z in model.blocks if z.name == 'class_mp_factor'
                       and army in z.get('sides').values and cls in z.get('classes').values), D(1))
        # Conquest gives no special discounts: take the class discount off the RobZ price too.
        mp += rounded(tier_price(carried, 'mp', effective) - tier_price(tier, 'mp', old) * factor)
        change = rounded(delta('cp'), 'cp')
        if not any(g.name == 'fixed_cp' and matches(g, 'match', path.split('/')[-1]) for g in model.blocks):
            cp += change
            cw += change * D(model.value('cw_factor'))
        assert cp >= 0 and cw >= 0, path
    if perks == orig and raw == data[0]:
        return path, mp, cls, effective
    name = path.rsplit('/', 1)[0] + '/cx_%08x' % code(path + str(perks) + (
        '_rookie' if 'start(1)' in raw and 'start(1)' not in data[0] else '') + ''.join(
        ' ' + x for x in re.findall(r'\w+_(?:vet|elite)\b', raw) if x not in data[0]) + (
        ' plain' if len(re.findall(r'_(?:vet|elite)\b', raw)) < len(re.findall(r'_(?:vet|elite)\b', data[0])) else ''))
    values = '\n'.join(perk_line(k, val) for k, val in perks.items())
    new, count = perk_block.subn('\t{perks\n' + values + '\n\t}', raw)
    assert count == 1, path
    text = '; Conquest variant of ' + path + '\n' + new.rstrip() + '\n'
    assert generated.setdefault(name, text) == text
    key_year = 44 if y == 445 else y
    entry = ('{"%s" {tags "%s"} {score %s} {cp %s} {cw %s} {basic} {breed}}'
             % (name, ' '.join(base.tags), mp, cp, cw))
    assert people[key_year].setdefault(name, entry) == entry
    return name, mp, cls, effective


# RobZ records a rule above each buy. Resolve by actual alias before trying
# the model's older name patterns (e.g. sappers_sb, at_riflesv2_43).
receipts = {}
for file in (Path(root) / 'set/multiplayer/units').rglob('*.set'):
    previous = ''
    for line in file.read_text(encoding='utf8', errors='replace').splitlines():
        if previous.startswith(';{price '):
            fields = dict(re.findall(r'\{(\w+) "?([^{}"]+?)"?\}', previous.split('}}')[0]+'}'))
            args = dict(re.findall(r'(\w+)\(([\w.-]+)\)', line.split(';')[0]))
            raw_card = re.match(r'\s*\{"([^"(]+)\((\w+)\)"', line)
            if raw_card and 'cost' in fields:
                args.update(name=raw_card[1], side=raw_card[2], cost=fields['cost'])
            if all(k in args for k in ('side', 'name', 'cost')):
                if '{manual}' in previous:
                    fields['hand'] = 'manual'
                receipts[args['side'], args['name'], args['cost']] = fields
        previous = line.strip()


def price(card, army, members, addon):
    """The RobZ formula without its special discounts (owner, 2026-12-30): a Conquest card costs its men, transport and
    single buy factor. A buy sequence, a squad or side factor below 1 does not apply. Surcharges and hand prices do."""
    name = card.name.partition('(')[0]
    receipt = receipts.get((army, name, str(card.price)), {})
    if receipt.get('hand') or receipt.get('rule') == 'hand' or name in (
            'air_controller_cq', 'usaaf_thunderbolt_airstrike_cq', 'sappers_cq'):
        return card.price
    if card.is_special() or ('(' in card.content and not addon):
        return card.price
    if any(r.name == 'hand_priced' and matches(r, 'cards', name) for r in rules):
        return card.price
    def applies(rule):
        return next((r for r in rules if r.name == rule and army in r.get('sides').values
                     and matches(r, 'cards', name)), None)
    total = sum(p for _, p, _, _ in members)
    if addon:
        total *= 1 + D(addon.value('share', '0'))
        total += D(addon.value('price'))
    if len(members) == 1 or receipt.get('single_buy') or applies('single_buy') or name == 'guards_anti_tank_rifle_cq':
        _, _, cls, level = min(members, key=lambda m: priority.index(m[2]) if m[2] in priority else 100)
        single = next(r for r in rules if r.name == 'single'
                      and (cls in r.get('classes').values or '*' in r.get('classes').values)
                      and level >= int(r.value('min_level', '0')))
        total *= D(single.value('mult'))
    modifier = applies('modifier')
    if 'scale' in receipt or 'percent' in receipt:
        total *= max(D(1), D(receipt.get('scale', '1')))
    elif modifier:
        total *= max(D(1), D(modifier.value('scale')))
    return int(rounded(total, 'cost'))


if balance_only:
    import balance
    balance.build(sys.modules[__name__])
    sys.exit(0)


def sample(profile, size, offset):
    weights = research['profiles'][profile]
    result = []
    for i in range(size):
        q = (i + offset) * 100 / size
        result.append(next(3 + j for j in range(6) if sum(weights[:j+1]) > q))
    # Lead crews and squad leaders usually get the more experienced positions.
    return result[::-1]


def suffix(index):
    digits = ''
    while index:
        index, digit = divmod(index-1, 3)
        digits += ('_2', '_vet', '_cq')[digit]
    return digits + '_cq'


def variant(y, army, card, role, profile, phase, load=None, specialist=False):
    year = 44 if y == 445 else y
    content = card.content.lower().replace('*', card.name)
    vehicle = content.partition('(')[0].strip() if '(' in content else ''
    addon = next((z for z in rules if z.name == 'addon' and matches(z, 'match', vehicle)), None)
    if role not in ('rifle', 'assault', 'engineer', 'at_infantry', 'sniper', 'machine_gun'):
        addon = None
    mounted = bool(vehicle and not addon)
    offset = (phase + .5) / 6
    # Avoid always giving the best skill to the same gun seat or the
    # weakest skill to the MG and assistant at the end of a rifle squad.
    slots = sample(profile, card.men, offset)
    if mounted:
        cut = phase % len(slots)
        slots = slots[cut:] + slots[:cut]
    elif len(slots) > 3:
        slots[1:] = sorted(slots[1:], key=lambda n: code('%s/%d/%d' % (card.name, phase, n)))
    targets = iter(slots)
    members = []
    levels = []
    def replace(match):
        path, _, count = match.group().partition(':')
        new = collections.Counter()
        for _ in range(int(count or 1)):
            target = next(targets)
            crew = mounted or (addon and re.search(addon.value('crew', '(?!)'), path.split('/')[-1]))
            if specialist and mounted:
                # Distinguish riding infantry from tank and transport crews.
                crew = bool(re.search('tankman|tankcommander|vehicle_supporter|tank_commander', path))
            if role == 'sniper' and 'snip' in path:
                target = max(6, target)
            row = soldier(y, path, target, crew, army)
            if row[3] is not None:
                levels.append(row[3])
            new[row[0]] += 1
            if not crew:
                members.append(row)
        return ' '.join('%s:%d' % pair for pair in new.items())
    changed = person.sub(replace, content) if role != 'supply' else content
    cost = price(card, army, members, addon) if members else card.price
    tier = ''
    if load:
        changed, tier = specialists.fit(source, save, equipment.catalog, changed, load)
    elif mounted and role != 'supply':
        changed, tier = equipment.fit(source, save, changed, levels, role)
    fields = dict(card.fields)
    fields.pop('icon', None)
    fields.update(content=changed, cost=str(cost), info=fields.get('info') or card.name)
    fields['tags'] = ' '.join(army if t == 'rus' and army == 'rus_guard' else t for t in card.tags)
    if not shops[y].sells(card):
        fields['tags'] += ' ' + shops[y].allowed[0]
    fields.pop('group', None)
    spec = ' '.join(('{%s %s}' if k in ('charge', 'level', 'score', 'cp', 'cw', 'cost', 'fore')
                     else '{%s "%s"}') % (k, val) for k, val in fields.items())
    key = card.name, spec
    if key not in cards[year]:
        stem, left, side = card.name.partition('(')
        i = 0
        while True:
            name = stem + suffix(i) + left + side
            if name not in reserved:
                break
            i += 1
        reserved.add(name)
        equipment.describe(name, card, role, levels, tier, cost)
        if specialist:
            stem = card.name.partition('(')[0]
            if stem in specialists.titles:
                title, detail = equipment.names[name]
                suffix_text = title[title.rindex(' ['):]
                if 'riders' in stem:
                    suffix_text = suffix_text.replace('Crew ', 'Team ')
                    detail += r'\nFour crew and four SMG riders'
                equipment.names[name] = specialists.titles[stem] + suffix_text, detail
        cards[year][key] = name
    return cards[year][key], cost


occupied = {y: set(shop.cards) for y, shop in shops.items()}
reserved = set.union(*occupied.values())
guards = {'rus_3_airborne', 'rus_9_guards_airborne', 'rus_48_churchill',
          'rus_guards_airborne_company', 'rus_grain_elevator', 'sec_rus_graudenz_lead',
          'sec_rus_pavlov', 'sec_rus_partisan_drop'}
aliases = {}
changes = collections.defaultdict(dict)
sources = {f.name: equipment.read(f).splitlines() for f in (source / folder).glob('*.set')}
coverage = collections.Counter()


def block(x):
    filename, line = x['where'].split(':')
    start = int(line)-1
    lines = sources[filename]
    end = next(i for i in range(start+1, len(lines)) if lines[i].rstrip() == '\t}')
    return filename, start, end, lines[start:end+1]


def fallback(x, army):
    label = x['id'] + ' ' + x['title']
    if re.search('recruit|militia|volkssturm|partisan|last_reserve|rag_tag|workers', label):
        return 'I'
    if re.search('penal|depleted|pocket|remnant|garrison', label):
        return 'C'
    if re.search('lrdg|_sas|commando|ranger|raider|brandenburg|chindit', label):
        return 'V'
    if re.search('airborne|para|marine|usmc|fallschirm|guards_airborne', label):
        return 'S'
    if re.search('engineer|sapper|pioneer|assault_gun|heavy_panzer|tank_destroyer|tank_hunter', label):
        return 'M'
    return 'M' if army in ('rus_guard', 'ger_ss') else 'A'


for x in battalions + attached + sections:
    if x.get('supplied'):
        continue
    file, start, end, lines = block(x)
    out = []
    army = 'rus_guard' if x['id'] in guards else x['army']
    for y in x['years']:
        settings = research['settings'].get(x['id']+'/'+str(y), {})
        profiles = collections.defaultdict(list)
        for sector, (p, *rest) in settings.items():
            profiles[p if p != 'X' else fallback(x, army)].append(sector)
        if not profiles:
            profiles[fallback(x, army)] = []
        for j, (p, sectors) in enumerate(profiles.items()):
            copy = lines.copy()
            if x['id'] in guards:
                copy[0] = copy[0].replace('"rus"', '"rus_guard"')
            for ix, (company, role, original, units, platoon, men, old, where) in enumerate(x['lines']):
                card = shops[y].cards[original.lower()]
                phase = (code(x['id'] + str(y) + role) + ix * 5) % 6
                if men >= 6:
                    phase = {'first': 1, 'second': 4, 'third': 2}.get(company, 3)
                name, cost = variant(y, army, card, role, p, phase)
                if card.is_special():
                    cost = old
                index = int(where.split(':')[1])-1-start
                updated = copy[index].replace('"'+original+'"', '"'+name+'"')
                copy[index], count = re.subn(r' '+str(old)+r'(?= *(?:attached|\}))', ' '+str(cost), updated, count=1)
                assert count and name in copy[index], updated
                coverage[role] += 1
            text = '\n'.join(copy)
            text = re.sub(r'\{years [^}]+\}', '{years %d}' % y, text)
            if len(profiles) > 1:
                sect = '{sectors ' + ' '.join('"%s"' % a for a in sectors) + '}'
                if '{sectors ' in text:
                    text = re.sub(r'\{sectors [^}]+\}', sect, text)
                else:
                    text = text.replace('{years %d}' % y, '{years %d} %s' % (y, sect))
                if j:
                    alias = x['id'] + '_s' + str(j)
                    aliases.setdefault((y, x['id']), []).append(alias)
                    text = text.replace('{id "' + x['id'] + '"}', '{id "' + alias + '"}')
            out.append(text)
    changes[file][start] = end, '\n'.join(out)

for x in v.read_supplies(root):
    file, start, end, lines = block(x)
    text = '\n'.join(lines)
    moved = []
    for ident in x['formations']:
        for y in x['years']:
            for alias in aliases.get((y, ident), []):
                text = text.replace('"'+ident+'"', '"%s" "%s"' % (ident, alias))
        if ident in guards:
            moved.append(ident)
            text = text.replace(' "'+ident+'"', '')
    if moved:
        y, = x['years']
        guard = re.sub(r'\{formations [^}]+\}', '{formations ' + ' '.join('"%s"' % i for i in moved) + '}',
                       text.replace('"rus"', '"rus_guard"'))
        guard = guard.replace('\n\t\t{plain}', '')
        for _, role, original, *rest in x['lines']:
            name = original + '_guard(rus_guard)'
            if name not in shops[y].cards:
                name, _ = variant(y, 'rus_guard', shops[y].cards[original], 'supply', 'A', 0)
            cost = shops[y].cards.get(name, shops[y].cards[original]).price
            guard = re.sub(r'"' + re.escape(original) + r'"( \d+ \d+ \d+) \d+',
                           lambda m: '"%s"%s %d' % (name, m[1], cost), guard)
        text += '\n' + guard
    changes[file][start] = end, text

equipment.write_text(save)
original_keys = set(equipment.names)
extras = reinforcements.build(shops, variant, save)
for file, edits in changes.items():
    lines = sources[file]
    for start, (end, text) in sorted(edits.items(), reverse=True):
        lines[start:end+1] = [text]
    if file in extras:
        lines.insert(len(lines)-1, '\n'.join(extras[file]))
    save(folder / file, '\n'.join(lines)+'\n')
for name, text in generated.items():
    save('as64/resource/set/breed/'+name+'.set', text)
for year, entries in cards.items():
    tag = '44-45' if year == 44 else str(year)
    file = 'units_'+tag+'.set'
    inc = 'experience_'+tag+'.inc'
    text = '\n'.join(sources[file])
    save(folder / file, text[:text.rindex('}')] + '\t(include "'+inc+'")\n}\n')
    data = ['; Generated by tests/conquest/experience.py'] + list(people[year].values())
    for i, ((original, spec), name) in enumerate(entries.items()):
        if name in equipment.names:
            spec = re.sub(r'\{info "[^"]+"\}', '{info "' + name + '"}', spec)
        data.append('{"%s" {group "cx_%d"} %s}' % (name, i, spec))
    save(folder / inc, '\n'.join(data)+'\n')
print(coverage, len(generated), sum(map(len, cards.values())))

for key in original_keys:
    del equipment.names[key]
equipment.write_text(lambda path, data: save(path.replace('_0.lng', '_extra.lng'), data))
equipment.write_vehicles(source, output, save)
equipment.write_rifles(source, save)
