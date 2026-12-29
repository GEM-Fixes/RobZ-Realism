"""Audit a generated mod against its pristine source. Run from tests/conquest."""
import collections
from functools import lru_cache
import re
import sys
from pathlib import Path

import check_conquest_data as v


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
    return re.sub(r'\bmp/[\w/-]+(?::\d+)?|\s+', '', raw)


seen = set()
roles = collections.Counter()
changed = collections.Counter()
moved = set()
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
