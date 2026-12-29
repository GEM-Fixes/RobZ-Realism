"""Conquest weapon and entity variants. Use a complete matching RobZ definition first."""
import collections
import json
import re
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


def original(name):
    return parents.get(name, re.sub('(_cx[ve]|_cqap|_cqhe)$', '', name))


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
    raw = (source / 'resource/entity/-vehicle' / path).read_text(encoding='utf8')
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
    save('as64/resource/entity/-vehicle/' + path[:-4] + suffix + '.def',
         '\n'.join(re.sub(r'^ +(?=\t)', '', line.rstrip()) for line in new.splitlines()).rstrip() + '\n')
    actual = 'Veteran' if upgraded.endswith(('_vet', '_veteran')) else tier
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
