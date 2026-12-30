"""Audit a generated mod against its pristine source. Run from tests/conquest."""
import collections
from functools import lru_cache
import re
import sys
from pathlib import Path

import check_conquest_data as v
import equipment as hardware
from reinforcements import offers
import specialists


def load(path):
    mod = v.Mod(path, None)
    atlas = v.Atlas(mod.resource)
    b, a = v.read_battalions(mod.resource, atlas.extra, {})
    sections = v.read_sections(mod.resource)
    shops = {y: mod.shop(p, atlas.sides) for y, p in atlas.presets.items()}
    slots = {}
    for group, entries in [('battalion', b), ('company', a), ('section', sections)]:
        for x in entries:
            if x.get('supplied'):
                continue
            for y in x['years']:
                key = group, y, x['id'] or x['army']
                assert key not in slots, key
                slots[key] = x
    return slots, shops


base, output = sys.argv[1:]
before, originals = load(base)
after, shops = load(output)
root = str(Path(output) / 'resource')
reader = v.Reader(root)
for inc in ['breed_macros.inc', 'mp/robz_vet.inc', 'mp/ger_ss/veterancy_generic.inc',
            'mp/ger/_body/jager_rifle.inc']:
    reader.open('/set/breed/' + inc)
    reader.tree()


@lru_cache(None)
def parent(name):
    if '/cx_' not in name:
        return name
    file = Path(output) / 'as64/resource/set/breed' / (name + '.set')
    raw = file.read_text(encoding='utf8')
    assert raw.startswith('; Conquest variant of ')
    assert not v.quoted_perks(raw), (name, v.quoted_perks(raw))
    source = raw.splitlines()[0].split()[-1]
    parser = v.Reader(root, False)
    parser.defines = reader.defines.copy()
    parser.stack = [v.Source(raw, name)]
    body = next(q for q in parser.tree() if isinstance(q, v.Block))
    assert body.get('perks') and body.get('inventory') and body.get('veterancy'), name
    assert all('' not in perk.values for perk in body.get('perks').blocks), name
    return source


def manifest(card, shop):
    names = []
    for path, count in re.findall(r'\b(mp/[\w/-]+)(?::(\d+))?', card.content.lower()):
        assert path in shop.cards, path
        names.extend([parent(path)] * int(count or 1))
    return names


def equipment(card):
    raw = card.content.lower().replace('*', card.name)
    raw = re.sub(r"([\w.-]+)(?=\s*\()", lambda m: hardware.original(m[1]), raw)
    return re.sub(r'\bmp/[\w/-]+(?::\d+)?|\s+', '', raw)


seen = set()
roles = collections.Counter()
changed = collections.Counter()
moved = set()
# Validate the optional mixed detachments independently before comparing all
# baseline forces. A novel offer must not conceal a change to a baseline ID.
special = list(specialists.groups(originals))
atlas = v.Atlas(str(Path(output) / 'resource'))
sectors = {s['id']: (s['year'], road['armies']) for road in atlas.roads for s in road['sectors']}
coverage = set()
loads = set()
for g in special:
    key = g.kind, g.year, g.key
    assert key not in before, key
    force = after.pop(key)
    assert force['army'] == g.army and force['sectors'] == g.sectors
    assert len(force['lines']) == len(g.lines)
    for sector in g.sectors:
        year, armies = sectors[sector]
        assert year == g.year and g.army in armies, (key, sector)
        coverage.add(sector)
    for line, expected in zip(force['lines'], g.lines):
        card, why = shops[g.year].find(g.army, line[2])
        assert card and card.is_conquest, (key, why)
        source = expected.card
        assert equipment(card) == equipment(source), (key, card.name)
        assert manifest(card, shops[g.year]) == manifest(source, originals[g.year]), key
        assert (line[1], line[3], line[5], line[6]) == (
            expected.role, expected.count, source.men, card.price), key
        if expected.load:
            alias = card.content.split()[0]
            vehicle = hardware.original(alias)
            assert alias == vehicle + '_cq' + expected.load and card.price == source.price
            path = Path('resource/entity/-vehicle') / hardware.catalog['data'][vehicle][0]
            ref = hardware.definition(Path(base), hardware.catalog['data'][vehicle][0])
            new = (Path(output) / 'as64' / path.with_name(alias+'.def')).read_text(encoding='utf8')
            assert specialists.loaded_definition(ref, vehicle) == re.sub(r'(?m)^\t\{props "[^"]+"\}\t; the script blocks of .*\n', '', new)
            def rounds(text):
                return sum(map(int, re.findall(r'(?m)^\s*\{item "[^"]*bullet[^"]*" (\d+)\}', text)))
            assert rounds(ref) == rounds(new) > 0
            loads.add(vehicle)
assert loads == set(specialists.loads) and coverage == set(sectors)
print('Specialists', len(special), 'sectors', len(coverage), 'ammo variants', len(loads))
for name, offer in offers.items():
    row = after.pop((offer.kind, offer.year, name))
    assert row['army'] == offer.army and row['sectors'] == offer.sectors.split()
    line, = row['lines']
    card, why = shops[offer.year].find(offer.army, line[2])
    base_card = originals[offer.year].cards[offer.card]
    assert card and card.is_conquest and equipment(card) == equipment(base_card), name
    assert manifest(card, shops[offer.year]) == manifest(base_card, originals[offer.year])
    assert line[1] == offer.role and line[3:7] == (offer.count, offer.platoon, base_card.men, base_card.price)
print('Checked', len(offers), 'reinforcements')
for key, row in after.items():
    kind, y, name = key
    original = kind, y, re.sub(r'_s\d+$', '', name) if key not in before else name
    x = before[original]
    if x['army'] != row['army']:
        assert (x['army'], row['army']) == ('rus', 'rus_guard')
        moved.add(original)
    assert len(row['lines']) == len(x['lines']), key
    for old, new in zip(x['lines'], row['lines']):
        assert old[:2] == new[:2] and old[3:6] == new[3:6], (key, old, new)
        source = originals[y].cards[old[2]]
        card, why = shops[y].find(row['army'], new[2])
        assert card and card.is_conquest, (key, new, why)
        assert equipment(source) == equipment(card), (key, source.name, card.name)
        assert manifest(source, originals[y]) == manifest(card, shops[y]), (key, new)
        assert new[6] == (old[6] if card.is_special() else card.price)
        roles[new[1]] += 1
        if '/cx_' in card.content:
            changed[new[1]] += 1
    seen.add(original)
assert seen == set(before)
print('Covered', collections.Counter(k[0] for k in seen))
print('Extra sector entries', len(after) - len(before))
print('Moved to Guards', sorted(moved))
print('Role, reviewed lines, lines with changed breeds')
for role in sorted(roles):
    print(role, roles[role], changed[role])

# Each year may sell different contents for the same source card. All new
# keys must remain unambiguous, even when all language files load together.
overlay = Path(output) / 'as64'
card_names = set()
entities = set()
for inc in (overlay / 'resource/set/multiplayer/conquest').glob('experience_*.inc'):
    for line in inc.read_text(encoding='utf8').splitlines():
        if '{group "cx_' not in line:
            continue
        key = line.split('"')[1]
        assert key not in card_names and '{info "' + key + '"}' in line, key
        card_names.add(key)
        entities.update(re.findall(r'([\w.-]+_cx[ve]) \(', line))
for field in ('desc', 'info'):
    keys = collections.Counter()
    for f in (overlay / 'localization').glob('#robz_experience_'+field+'_*.lng'):
        for kind in v.read(str(f.parent), '/' + f.name)[0].blocks[0].blocks:
            for item in kind.blocks:
                assert len(item.values) == 1 and item.values[0], item.name
                keys[kind.name, item.name] += 1
    assert keys == collections.Counter((k, n) for k in ['squad', 'entity'] for n in card_names)
gun_dir = overlay / 'resource/set/stuff/gun'
new_guns = {g.name for g in gun_dir.glob('*_cx[ve]')}
for gun in new_guns:
    raw = (gun_dir / gun).read_text()
    assert re.search(r'\{from "([^"]+)"', raw)[1] in hardware.catalog['guns']
    assert float(re.search(r'rechargeTime ([\d.]+)', raw)[1]) > 0
for unit in entities:
    rel, gun = hardware.catalog['data'][hardware.original(unit)]
    path = overlay / 'resource/entity/-vehicle' / rel
    raw = path.with_name(unit+'.def').read_text(encoding='utf8')
    assert re.search(r'\{extension\s+"[^"]+\.mdl"', raw, re.I)
    arms = re.findall(r'\{weapon\s+"([^"]+)"', raw, re.I)
    assert any(w.lower().startswith(gun+'_') and w.lower() in new_guns.union(hardware.catalog['guns'])
               for w in arms), unit
print('Checked', len(card_names), 'localized cards,', len(entities), 'new definitions and', len(new_guns), 'guns')
