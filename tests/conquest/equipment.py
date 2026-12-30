"""Conquest weapon and entity variants. Use a complete matching RobZ definition first."""
import collections
import json
import re
from functools import lru_cache
from pathlib import Path

here = Path(__file__).parent
catalog = json.loads((here / 'hardware.json').read_text())
variants = catalog['variants']
parents = {child: base for base, choices in variants.items() for child in choices.values()}
labels = json.loads((here / 'card_names.json').read_text(encoding='utf8'))
names = {}
created = {}
used = collections.Counter()
weapons = {}
vehicles = {}
pictures = {}


def original(name):
    return parents.get(name, re.sub('(_cx[ve]|_cqap|_cqhe)$', '', name))


def read(file, old='cp1252'):
    """The text of a mod file. Some comments still have the code page of the original mod."""
    data = file.read_bytes()
    try:
        raw = data.decode('utf-8-sig')
    except UnicodeDecodeError:
        raw = data.decode(old, 'replace')
    return raw.replace('\r\n', '\n')


def definition(source, path):
    """The text AS64 reads for a vehicle: its own copy in as64/, which holds the drive keys, or the root file."""
    file = next(f for f in (source / top / 'resource/entity/-vehicle' / path for top in ('as64', '.')) if f.is_file())
    # A variant has no root file, so it is no pair of build/as64twin and must not carry its mark.
    lines = [line for line in read(file, 'cp1251').split('\n') if not line.startswith('; as64-keys copy')]
    return '\n'.join(lines).replace('as64-keys', 'AS64 keys')


def relatives(name):
    """The name, then the vehicle it copies: pz4g_42_foreign is a pz4g_42."""
    return [name] + [name[:-len(end)] for end in ('_foreign', '_issue') if name.endswith(end)]


@lru_cache(None)
def index(source):
    """The .def files of the vehicles by name (the copy in as64/ first) and the names in the script blocks."""
    files = {}
    for top in ('', 'as64'):
        files.update((f.stem.lower(), f.relative_to(source / top / 'resource'))
                     for f in (source / top / 'resource/entity/-vehicle').rglob('*.def'))
    scripts = set()
    for top in ('', 'as64'):
        for f in (source / top / 'resource/set/interaction_entity').rglob('*.inc'):
            for tags in re.findall(r'(?m)^\{"([^"]+)"', f.read_text(encoding='latin-1')):
                scripts.update(tags.split())
    return files, scripts


def publish(source, save, name, base, raw, suffix):
    """Save a variant with all that the game finds by the name of a vehicle: sounds, smoke, wrecks, name, damage picture."""
    files, scripts = index(source)
    path = Path(catalog['data'][base][0])
    tag = next((n for n in relatives(base) if n in scripts), None)
    if tag:
        line = '\t{props "%s"}\t; the script blocks of %s: sounds, smoke\n' % (tag, tag)
        raw, count = re.subn(r'(?m)^(?=[ \t]*\{props\b)', lambda m: line, raw, count=1)
        if not count:
            raw, count = re.subn(r'(\{game_entity[^\n]*\n)', lambda m: m[1] + line, raw, count=1)
        assert count, name
    save(Path('as64/resource/entity/-vehicle') / path.with_name(name + '.def'), raw)
    for state in ('_x', '_xx'):
        donor = next((files[n + state] for n in relatives(base) if n + state in files), None)
        if donor:
            top = next(t for t in ('as64', '.') if (source / t / 'resource' / donor).is_file())
            save(Path('as64/resource') / donor.with_name(name + state + '.def'), read(source / top / 'resource' / donor, 'cp1251'))
    label = next((labels[n] for n in relatives(base) if n in labels), None)
    if label:
        vehicles[name] = re.sub(r'\s*\[(?:Veteran|Elite|Ace)\]', '', label, flags=re.I) + ' [%s]' % suffix
    pictures[name] = relatives(base)


def write_vehicles(source, output, save):
    save('as64/localization/#robz_experience_vehicles.lng', '{tags\n\t{"desc"\n\t\t{"entity"\n' +
         ''.join('\t\t\t{"%s" "%s"}\n' % pair for pair in sorted(vehicles.items())) + '\t\t}\n\t}\n}\n')
    # The damage picture. Only pictures that the mod has or already uses: the game takes the entry without a check.
    file = Path('resource/set/registry/unit.reg')
    text = (source / file).read_bytes().decode('latin-1')
    known = dict(re.findall(r'\{"([^"]+)"\s*\{structure\s+"([^"]+)"\}', re.sub(r';[^\r\n]*', '', text)))
    have = {f.name.lower() for f in (source / 'resource/interface/scene/structure').iterdir()} | set(known.values())
    rows = []
    for name, bases in sorted(pictures.items()):
        picture = next((known.get(b, b) for b in bases if b in known or b in have), None)
        if picture:
            rows.append('\t{"%s"\t{structure "%s"}}' % (name, picture))
        else:
            print('no damage picture found:', name)
    nl = '\r\n' if '\r\n' in text else '\n'
    start, end = '\t; Conquest variants, written by tests/conquest/experience.py', '\t; end of the Conquest variants'
    if start in text:
        text = text[:text.index(start)] + text[text.index(end) + len(end):].lstrip('\r\n')
    cut = text.rindex('}')
    text = text[:cut] + nl.join([start] + rows + [end]) + nl + text[cut:]
    (output / file).write_bytes(text.encode('latin-1'))


def gun_for(gun, tier, save):
    suffix = '_cxv' if tier == 'Veteran' else '_cxe'
    guns = catalog['guns']
    vet = next((gun+s for s in ('_vet', '_veteran') if gun+s in guns), None)
    if tier == 'Veteran' and vet:
        return vet
    if tier == 'Elite':
        for s in ('_elite', '_ace'):
            if gun+s in guns:
                return gun+s
    # Inherit all ammunition, ballistics and effects. A missing tier only changes
    # reload, using the 85% / 70% progression of the ZiS-S-53 family.
    if gun not in guns:
        return
    node = gun
    visited = set()
    while node in catalog['reload'] and node not in visited:
        visited.add(node)
        node, seconds, tag = catalog['reload'][node]
        if seconds:
            break
    else:
        return
    base = vet or gun
    time = float(seconds) * (.85 if tier == 'Veteran' else .70)
    if vet:
        reload = catalog['reload'].get(vet, [None, None])[1]
        if not reload:
            return vet
        time = min(time, float(reload) * .9)
    name = gun + suffix
    tag = catalog['reload'][gun][2]
    tags = '\n\t{tag "%s"}' % tag if tag else ''
    save('as64/resource/set/stuff/gun/' + name,
         '{from "%s"%s\n\t{rechargeTime %.3f}\n}\n' % (base, tags, time))
    weapons[name] = base
    return name


def select(source, save, name, level):
    base = original(name)
    if name != base and name in variants.get(base, {}).values():
        # A card that already sells the Veteran or Elite gun keeps at least that gun.
        level = max(level, 7 if variants[base].get('Elite') == name else 6)
    tier = 'Elite' if level >= 7 else 'Veteran' if level >= 6 else 'Standard'
    choices = variants.get(base, {})
    if tier == 'Standard':
        return base, tier
    if tier in choices:
        return choices[tier], tier
    if (base, tier) in created:
        return created[base, tier]
    if 'Veteran' in choices:
        return choices['Veteran'], 'Veteran'
    if base not in catalog['data']:
        return name, 'Original'
    path, gun = catalog['data'][base]
    if re.search(r'_(vet|veteran|elite|ace)$', gun):
        return name, 'Veteran'
    raw = definition(source, path)
    if not re.search(r'\{extension\s+"[^"]+\.mdl"', raw, re.I):
        return name, 'Standard'
    upgraded = gun_for(gun, tier, save)
    if not upgraded:
        return name, 'Standard'
    # Preserve the model, armour, crew, inventory, wreck and all secondary mounts.
    new = re.sub(r'(\{weapon\s+")' + re.escape(gun) + '"',
                 lambda m: m[1]+upgraded+'"', raw, flags=re.I)
    assert new != raw
    new = new.replace('("abm_field_gun")', '("abm_field_gun_veteran")', 1)
    suffix = '_cxv' if tier == 'Veteran' else '_cxe'
    newname = base + suffix
    actual = 'Veteran' if upgraded.endswith(('_vet', '_veteran')) else tier
    publish(source, save, newname, base,
            '\n'.join(re.sub(r'^ +(?=\t)', '', line.rstrip()) for line in new.splitlines()).rstrip() + '\n', actual)
    created[base, tier] = newname, actual
    return newname, actual


def fit(source, save, content, levels, role):
    index = 0
    tiers = []
    def change(m):
        nonlocal index
        name, crew = m.groups()
        seat = index
        index += sum(int(n or 1) for n in re.findall(r'mp/[\w/-]+(?::(\d+))?', crew))
        if index == seat or role in ('transport', 'supply'):
            return m[0]
        if name not in variants and name not in parents and name not in catalog['data']:
            return m[0]
        chosen, tier = select(source, save, name, levels[seat])
        if chosen == name and re.search('_(vet|veteran)$', catalog['data'].get(name, ['', ''])[1]):
            tier = 'Veteran'
        tiers.append(tier)
        used[name, chosen] += 1
        return chosen + crew
    result = re.sub(r'([\w.-]+)(\s*\([^()]*\))', change, content)
    return result, '/'.join(dict.fromkeys(tiers))


def describe(name, card, role, levels, tier, cost):
    lookup = card.fields.get('info', card.name)
    entity = card.content.strip().split()[0]
    candidates = [card.name, lookup, lookup.split('(')[0], entity]
    if tier and entity != '*' and card.content.count('(') == 1:
        candidates.insert(1, entity)
    base = next((labels[k] for k in candidates if k in labels), None)
    if not base:
        base = lookup.split('(')[0].replace('_', ' ').title()
    base = re.sub(r'\s*\[(?:Veteran|Elite|Ace)\]', '', base, flags=re.I)
    base = re.sub(r'<[^>]+>', '', base).strip()
    counts = collections.Counter(levels)
    spread = ', '.join('%d x L%d' % (counts[k], k) for k in sorted(counts))
    avg = sum(levels)/len(levels) if levels else 0
    short = ('%s | Crew ' % tier if tier else 'Skill ') + '%.1f' % avg
    if not levels:
        short = 'Supply crew'
    title = '%s [%s]' % (base, short)
    detail = '%s | %d personnel | %s' % (role.replace('_', ' ').capitalize(), card.men,
                                          'Special purchase' if card.is_special() else '%d MP' % cost)
    if tier:
        detail += r'\nEquipment tier - ' + tier
    if levels:
        detail += r'\nStarting weapon skill including rank - ' + spread + ' (mean %.1f)' % avg
    else:
        detail += r'\nOriginal supply crew. No skill adjustment.'
    if tier.endswith(' load'):
        detail += r'\nSame round count, more ' + ('high explosive' if 'HE' in tier else 'armour piercing')
    names[name] = title, detail


def write_text(save):
    for field, column in [('desc', 0), ('info', 1)]:
        entries = sorted(names.items())
        for start in range(0, len(entries), 1500):
            rows = ['\t\t\t{"%s" "%s"}' % (key, pair[column])
                    for key, pair in entries[start:start+1500]]
            text = '{tags\n\t{"'+field+'"\n'
            for kind in ('squad', 'entity'):
                text += '\t\t{"'+kind+'"\n'+'\n'.join(rows)+'\n\t\t}\n'
            save('as64/localization/#robz_experience_%s_%d.lng' % (field, start//1500),
                 text+'\t}\n}\n')
    print(len(names), 'card labels,', len(created), 'new entities,', len(weapons), 'new guns')
    print(sum(n for (a,b),n in used.items() if a != b), 'equipment substitutions')
