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


def publish(source, save, name, base, path, raw, suffix):
    """Save a variant with all that the game finds by the name of a vehicle: sounds, smoke, wrecks, name, damage picture."""
    files, scripts = index(source)
    tag = next((n for n in relatives(base) if n in scripts), None)
    if tag:
        line = '\t{props "%s"}\t; the script blocks of %s: sounds, smoke\n' % (tag, tag)
        raw, count = re.subn(r'(?m)^(?=[ \t]*\{props\b)', lambda m: line, raw, count=1)
        if not count:
            raw, count = re.subn(r'(\{(?:game_)?entity[^\n]*\n)', lambda m: m[1] + line, raw, count=1, flags=re.I)
        assert count, name
    save(Path('as64/resource/entity/-vehicle') / path.with_name(name + '.def'), raw)
    for state in ('_x', '_xx'):
        # The base vehicle's file. Where only the base game has that one: the file the variant has now, or that of the
        # other make of the same vehicle.
        own = name + state
        donor = next((files[n] for n in [n + state for n in relatives(base)] + [own] +
                      [base + end + state for end in ('_cxv', '_cxe')] if n in files), None)
        if donor:
            top = next(t for t in ('as64', '.') if (source / t / 'resource' / donor).is_file())
            # A variant that has the file already keeps its folder: two files of one name are a fault.
            save(Path('as64/resource') / files.get(own, donor.with_name(own + '.def')), read(source / top / 'resource' / donor, 'cp1251'))
        else:
            print('no file for %s: copy one of the same model by hand, see tests/check_wrecks.py' % own)
    label = next((labels[n] for n in relatives(base) if n in labels), None)
    if label:
        vehicles[name] = re.sub(r'\s*\[(?:Veteran|Elite|Ace)\]', '', label, flags=re.I) + ' [%s]' % suffix
    pictures[name] = relatives(base)


def copies(source, save):
    """Write every copy of an overlay again and keep the names and pictures of the rest (second pass)."""
    folder = source / 'as64/localization'
    vehicles.update(re.findall(r'\{"([^"]+)" "([^"]+)"\}',
                               (folder / '#robz_experience_vehicles.lng').read_text(encoding='utf8')))
    for name in sorted(index(source)[0]):
        base = original(name)
        if re.search('_(cx[ve]|cqap|cqhe)$', name):
            pictures[name] = relatives(base)
        if re.search('_cx[ve]$', name):
            make(source, save, base, 'Veteran' if name.endswith('v') else 'Elite')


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
    (output / file).parent.mkdir(parents=True, exist_ok=True)
    (output / file).write_bytes(text.encode('latin-1'))


def bare(text):
    return re.sub(r';[^\n]*', '', text)


@lru_cache(None)
def armoury(source):
    """The guns and mortars, the rifles and the macros of the gun files, by name in lower case."""
    guns, rifles, macros = {}, {}, {}
    for top in ('', 'as64'):
        stuff = source / top / 'resource/set/stuff'
        for folder in ('gun', 'reactive'):
            for f in (stuff / folder).glob('*'):
                if f.is_file() and f.suffix != '.ammo':
                    guns[re.sub(r'\.weapon$', '', f.name.lower())] = f
        for f in (stuff / 'rifle').rglob('*'):
            if f.is_file():
                rifles[f.name.lower()] = f
    for f in (source / 'resource/set/stuff').rglob('.presets'):
        for name, body in re.findall(r'(?ms)^\(define "([^"]+)"(.*?)^\)', bare(read(f))):
            macros.setdefault(name.lower(), body)
    return guns, rifles, macros


# Vanilla guns without a file in RobZ: the gun that each one copies (gamelogic.pak, set/stuff/gun).
VANILLA = {'75mm_m6': '75mm_m3', '85mm_d5s': '85mm_zis53', '85mm_d5t': '85mm_zis53'}


def lineage(source, name, kind=0):
    """The files of a weapon: its own, then what it is made from."""
    files = armoury(source)[kind]
    chain = []
    name = name.lower()
    if not kind and name not in files:
        name = VANILLA.get(name, name)
    while name in files and files[name] not in chain:
        chain.append(files[name])
        parent = re.search(r'\{from\s+"([^"]+)"', bare(read(files[name])))
        name = parent[1].lower() if parent else ''
        if name.startswith('pattern '):
            name = name[8:] + '.pattern'
    return chain


def number(source, name, key, kind=0):
    """A number of a weapon as the game has it: the last one its own file sets, a macro's included, or the parent's."""
    macros = armoury(source)[2]

    def last(text, depth, level):
        found = None
        for m in re.finditer(r'\{(\w+)[ \t]+([\d.]+)[^{}]*\}|\{|\}|\("([\w-]+)"', text):
            if m[1]:
                if m[1].lower() == key.lower() and depth == level:
                    found = float(m[2])
            elif m[3]:
                if depth == level and m[3].lower() in macros:
                    value = last(macros[m[3].lower()], 0, 0)
                    found = value if value is not None else found
            else:
                depth += 1 if m[0] == '{' else -1
        return found

    for file in lineage(source, name, kind):
        value = last(bare(read(file)), 0, 1)
        if value is not None:
            return value


@lru_cache(None)
def gun_texts(source):
    """The text keys of the guns, by name in lower case."""
    found = {}
    for f in (source / 'localization/desc').rglob('*.inc'):
        if 'weapon' in f.parts or f.name == 'weapon.inc':
            found.update((key.lower(), key) for key in re.findall(r'(?m)^\s*\{"([^"]+)"\s+"[^"]+', read(f)))
    return found


def gun_text(source, chain):
    """The text key of a gun: its own, or that of the nearest gun it is made from."""
    texts = gun_texts(source)
    stems = [re.sub(r'\.weapon$', '', f.name.lower()) for f in chain]
    stems += [re.sub('_(vet|veteran|elite|ace)$', '', stem) for stem in stems]
    return next((texts[stem] for stem in stems if stem in texts), None)


def known(source, gun, ends):
    guns = armoury(source)[0]
    # A gun with a second, indirect mount is x and x_2; its better makes are x_2_vet and so on.
    return next((gun + end for end in ends if (gun + end).lower() in guns), None)


def gun_for(source, gun, tier, save, now=None):
    """The Veteran or Elite make of a gun: RobZ's own, or a copy that only loads faster, 85 % and 70 % of the time as
    in the ZiS-S-53 family. Artillery also zeroes in as RobZ's Veteran artillery does."""
    vet = known(source, gun, ('_vet', '_veteran'))
    if now and now.lower() != gun.lower() and tier == 'Elite':
        vet = now  # a vehicle with a Veteran gun of its own
    if tier == 'Veteran' and vet:
        return vet
    best = known(source, gun, ('_elite', '_ace'))
    if tier == 'Elite' and best:
        return best
    seconds = number(source, gun, 'rechargeTime')
    if not seconds:
        return None
    base = vet or gun
    time = seconds * (.85 if tier == 'Veteran' else .70)
    if vet:
        time = min(time, number(source, vet, 'rechargeTime') * .9)
    chain = lineage(source, base)
    text = ''.join(bare(read(f)) for f in chain)
    reactive = chain[0].parent.name == 'reactive'
    lines = ['{rechargeTime %.3f}' % time]
    pause = number(source, base, 'recoveryTime')
    if pause and pause > time:
        lines.append('{recoveryTime %.3f}' % time)
    if (reactive or re.search(r'pattern gun2?_art"', text)) and 'zeroing_us_vet' not in text:
        lines.append(ZEROING)
    tag = re.search(r'\{tag "(gc_he\d+)"', text)
    if tag:
        lines.insert(0, '{tag "%s"}' % tag[1])
    # The copy has a file name of its own, so without this line the game looks for a text under that name.
    text_key = gun_text(source, chain)
    if text_key:
        lines.insert(0, '{desc "desc/weapon/%s"}' % text_key)
    stem = gun.lower() + ('_at' if base.lower().endswith('_vet_at') else '')
    name = stem + ('_cxv' if tier == 'Veteran' else '_cxe')
    save('as64/resource/set/stuff/%s/%s%s' % (chain[0].parent.name, name, '.weapon' if reactive else ''),
         '{from "%s"\n%s}\n' % (chain[0].name.removesuffix('.weapon'), ''.join('\t%s\n' % x for x in lines)))
    weapons[name] = base
    return name


# RobZ's zeroing_us_vet, which it gives to its Veteran and Elite artillery.
ZEROING = '{ZeroingAccuracy 1 1 0.9 0.85 0.75 0.7 0.65 0.65 0.65 0.6}'
# What RobZ gives its Veteran and Elite makes for the spread of the gun on the move, by the standard one.
STEADY = r'\("abm_(medium|high|low\w*|direct_how)"\)'


@lru_cache(None)
def defines(source, macro):
    """The property files that define a macro: only a vehicle that includes one can call it."""
    return {f.name.lower() for f in (source / 'resource/properties').rglob('*.*')
            if '(define "%s"' % macro in read(f)}


def host_data(source, base):
    """The .def file of a gun or vehicle and its main gun."""
    if base in catalog['data']:
        return catalog['data'][base]
    # Some standard makes keep their weapons in an include: take the Veteran one's.
    for name in (base, variants.get(base, {}).get('Veteran')):
        path = index(source)[0].get(name)
        if not path:
            continue
        path = path.relative_to('entity/-vehicle')
        for gun in re.findall(r'\{weapon\s+"(?:weapon )?([^"]+)"', bare(definition(source, path)), re.I):
            if gun.lower() in armoury(source)[0]:
                return [path.as_posix(), plain(gun)]


def plain(gun):
    return re.sub(r'_(vet_at|vet|veteran|elite|ace)$', '', gun, flags=re.I)


def make(source, save, base, tier):
    """RobZ's Veteran or Elite make of a gun or vehicle, or else a copy of the standard one with better guns. The model,
    armour, crew, ammunition and machine guns stay. Gives its name and its real tier, or None."""
    choices = variants.get(base, {})
    if tier in choices:
        return choices[tier], tier
    if (base, tier) in created:
        return created[base, tier]
    data = host_data(source, base)
    if not data:
        return None
    path, main = data
    better = re.search(r'_(vet|veteran|elite|ace)$', main, re.I)
    if better and (tier == 'Veteran' or better[1].lower() in ('elite', 'ace')):
        return None
    if tier == 'Elite' and choices.get('Veteran') in index(source)[0]:
        path = index(source)[0][choices['Veteran']].relative_to('entity/-vehicle')
    raw = definition(source, path)
    guns = armoury(source)[0]
    changed = {}

    def swap(m):
        gun = m[3]
        stock = plain(gun)
        if stock.lower() != plain(main).lower() and (not stock.endswith('_2') or gun.lower() not in guns):
            return m[0]
        new = gun_for(source, stock, tier, save, gun)
        if not new:
            return m[0]
        changed[stock.lower()] = new
        return m[1] + (m[2] or '') + new + '"'

    new = re.sub(r'(\{weapon\s+")(weapon )?([^"]+)"', swap, raw, flags=re.I)
    if plain(main).lower() not in changed:
        return None
    new = new.replace('("abm_field_gun")', '("abm_field_gun_veteran")', 1)
    steady = 'abm_ace' if tier == 'Elite' else 'abm_veteran'
    body = new
    for inc in re.findall(r'\(include "([^"/]+)"', new):
        found = next((f for top in ('as64', '.') for f in
                      [source / top / 'resource/entity/-vehicle' / Path(path).parent / inc] if f.is_file()), None)
        body += read(found) if found else ''
    includes = {x.split('/')[-1].lower() for x in re.findall(r'\(include "([^"]+)"', body)}
    if includes & defines(source, steady):
        new = re.sub(STEADY if tier == 'Veteran' else STEADY.replace('(medium', '(veteran|medium'),
                     '("%s")' % steady, new, count=1)
    newname = base + ('_cxv' if tier == 'Veteran' else '_cxe')
    publish(source, save, newname, base, Path(path),
            '\n'.join(re.sub(r'^ +(?=\t)', '', line.rstrip()) for line in new.splitlines()).rstrip() + '\n', tier)
    created[base, tier] = newname, tier
    return newname, tier


def select(source, save, name, level):
    base = original(name)
    if name != base and name in variants.get(base, {}).values():
        # A card that already sells the Veteran or Elite gun keeps at least that gun.
        level = max(level, 7 if variants[base].get('Elite') == name else 6)
    tier = 'Elite' if level >= 7 else 'Veteran' if level >= 6 else 'Standard'
    if tier == 'Standard':
        return base, tier
    return make(source, save, base, tier) or make(source, save, base, 'Veteran') or (name, 'Standard')


RANKS = ('Standard', 'Veteran', 'Elite')


def issued(source, save, host, level):
    """What a crew of this skill mans: Veteran equipment from 6, Elite from 7. Never less than the card already sells."""
    base = original(host)
    own = next((t for t, n in variants.get(base, {}).items() if n == host), 'Standard')
    if host.endswith(('_cxv', '_cxe')):
        own = 'Veteran' if host.endswith('_cxv') else 'Elite'
    elif '[Veteran]' in labels.get(host, '') or re.search(
            '_(vet|veteran)$', (host_data(source, host) or ['', ''])[1], re.I):
        own = 'Veteran'  # RobZ's own Veteran make, under a name of its own
    wanted = 'Elite' if level >= 7 else 'Veteran' if level >= 6 else 'Standard'
    for tier in RANKS[:0:-1]:
        if RANKS.index(tier) <= RANKS.index(wanted) and RANKS.index(tier) > RANKS.index(own):
            found = make(source, save, base, tier)
            if found:
                return found
    if host.endswith(('_cxv', '_cxe')):
        return make(source, save, base, own) or (host, own)
    return host, own


def scoped(source, item):
    """Whether a rifle has a sniper's aimed shot."""
    chain = lineage(source, item, 1)
    return any('{tag "sniper"}' in bare(read(f)) for f in chain)


def rifle_for(source, save, item, level, own):
    """The rifle for a man's skill, as RobZ gives them: a Veteran bolt or scoped rifle from 6 and, for a sniper, an Elite
    one from 7. Bolt rifles have no better make than the Veteran one: RobZ gives Elite the Veteran rate of fire. `own` is
    the skill of the RobZ man that carries it: at that skill he keeps his rifle, below it he has the standard one."""
    base = plain(item)
    files = armoury(source)[1]
    if item not in files or base not in files:
        return item
    chain = lineage(source, base, 1)
    text = ''.join(bare(read(f)) for f in chain)
    scope = scoped(source, base)
    if not scope and '{tag "bolt"}' not in text:
        return item
    tier = 'elite' if scope and level >= 7 else 'vet' if level >= 6 else ''
    if item != base and not tier and level >= own:
        return item
    if not tier or item.endswith('_elite'):
        return base if not tier else item
    name = base + '_' + tier
    if name in files or name in rifles:
        return name
    lines = []
    parent = base
    if tier == 'elite':
        parent = rifle_for(source, save, base, 6, 6)
    if scope:
        # One second less at each step, as from mosin_s to mosin_s_vet and mosin_s_elite.
        aim = next(float(m[1]) for f in chain for m in [re.search(r'\{PrepareTime\s+([\d.]+)', bare(read(f)))] if m)
        lines += ['{special', '\t{PrepareTime %.1f}' % (aim - (2 if tier == 'elite' else 1)), '}']
    if tier == 'vet':
        pause = number(source, base, 'recoveryTime', 1)
        lines.append('{recoveryTime %.2f}' % (pause * .75))
        if scope:
            lines.append('{range 150 150}')
        speed = re.search(r'\{tag "(bolt_r\d+)"', text)
        if speed:
            lines.append('{tag "-%s" "bolt_r%03d"}\t; bolt animation speed class' % (speed[1], round(pause * 75)))
    folder = 'rifle/sniper' if files[base].parent.name == 'sniper' else 'rifle'
    save('as64/resource/set/stuff/%s/%s' % (folder, name),
         '; %s make of %s for Conquest\n{from "%s"\n%s}\n' % (
             'Elite' if tier == 'elite' else 'Veteran', base, parent, ''.join('\t%s\n' % x for x in lines)))
    rifles[name] = base
    return name


rifles = {}


def write_rifles(source, save):
    found = {}
    for f in (source / 'localization/desc').rglob('*.inc'):
        if 'weapon' in f.parts:
            found.update(re.findall(r'(?m)^\s*\{"([^"]+)"\s+"([^"]+)"\}', read(f)))
    rows = ['\t\t\t{"%s" "%s [%s]"}\n' % (name, found[base], 'Elite' if name.endswith('_elite') else 'Veteran')
            for name, base in sorted(rifles.items())]
    save('as64/localization/#robz_experience_weapons.lng',
         '{tags\n\t{"desc"\n\t\t{"weapon"\n' + ''.join(rows) + '\t\t}\n\t}\n}\n')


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
        if name not in variants and name not in parents and not host_data(source, name):
            return m[0]
        chosen, tier = select(source, save, name, levels[seat])
        if chosen == name and re.search('_(vet|veteran)$', (host_data(source, name) or ['', ''])[1]):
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
