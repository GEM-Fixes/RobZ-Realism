"""Optional combined detachments. Keep the existing battalion rosters intact."""
import re
from pathlib import Path
from collections import namedtuple

import check_conquest_data as v
from equipment import definition, publish

Group = namedtuple('Group', 'key army year sectors profile title setting kind lines')
Line = namedtuple('Line', 'role card count load')


def groups(shops):
    seen = set()
    for line in Path(__file__).with_suffix('.txt').read_text(encoding='utf8').splitlines():
        if not line or line.startswith('#'):
            continue
        key, options, title, setting, parts = line.split('|')
        assert key not in seen, key
        seen.add(key)
        army, year, sectors, profile = options.split()
        shop = shops[int(year)]
        rows = []
        for item in parts.split():
            role, stem, count, *load = item.split(':')
            options = [shop.cards[n] for n in (stem, f'{stem}({army})') if n in shop.cards]
            card, = [c for c in options if army in c.tags and shop.sells(c)
                     and c.men and c.fields.get('button') and not c.is_special()]
            rows.append(Line(role, card, int(count), load[0] if load else None))
        kind = 'section' if key.startswith('sec_') else 'company'
        yield Group(key, army, int(year), sectors.split(','), profile, title, setting, kind, rows)


def append(shops, variant, blocks, labels):
    for g in groups(shops):
        company = g.kind == 'company'
        file = 'battalions.set' if company else 'sections.set'
        block = 'attached' if company else 'section'
        sectors = ' '.join('"%s"' % s for s in g.sectors)
        prefix = 'mp/conquest/'
        lines = [f'\t{{{block} "{g.key}" "{g.army}" "{prefix}{g.kind}/{g.key}"',
                 f'\t\t{{years {g.year}}} {{sectors {sectors}}}',
                 f'\t\t{{unit "{prefix}unit/{g.key}"}} {{table "{prefix}table/{g.key}"}}',
                 '\t\t{units']
        for i, row in enumerate(g.lines):
            name, price = variant(g.year, g.army, row.card, row.role, g.profile,
                                  (i * 5 + 2) % 6, row.load, specialist=True)
            call = min(row.count, 3 if row.role in ('rifle', 'assault') else 2)
            lines.append(f'\t\t\t{{{row.role} "{name}" {row.count} {call} {row.card.men} {price}}}')
        blocks[file].append(v.both_tunnels('\n'.join(lines + ['\t\t}', '\t}'])))
        labels[g.kind][g.key] = g.title
        labels['unit'][g.key] = g.setting
        men = sum(r.card.men * r.count for r in g.lines)
        labels['table'][g.key] = f'Representative detachment, {men} personnel'


# Reallocate only existing inventory items. Keep total carried rounds, loaded
# chamber, compatible shell types, crew, gun, sights, model and armour unchanged.
loads = {
    'zis3': ('ap', 'bullet76 rus wp', 'bullet76 rus br350b', 3),
    'np_pak40': ('ap', 'bullet75 gerp heatb', 'bullet75 gerp apcbc', 2),
    '75mm_leig18': ('he', 'bullet75 gerlg heat', 'bullet75 gerlg fg', 2),
    'type41_mountaingun': ('he', 'bullet75 japs wp', 'bullet75 japs fg', 4),
    'm4a3_75': ('he', 'ammo bullet75 us ap', 'ammo bullet75 us fg', 5),
}


def loaded_definition(raw, vehicle):
    load, donor, receiver, count = loads[vehicle]
    for item, change in [(donor, -count), (receiver, count)]:
        pattern = r'(?m)^(\s*\{item "' + re.escape(item) + r'"\s+)(\d+)(\})'
        def adjust(match):
            new = int(match[2]) + change
            assert new > 0
            return match[1] + str(new) + match[3]
        raw, edits = re.subn(pattern, adjust, raw)
        assert edits == 1, item
    return '\n'.join(line.rstrip() for line in raw.splitlines()).rstrip() + '\n'


def fit(source, save, catalog, content, load):
    vehicle = content.split()[0]
    expected, donor, receiver, count = loads[vehicle]
    assert load == expected
    raw = definition(source, catalog['data'][vehicle][0])
    assert re.search(r'\{extension\s+"[^"]+\.mdl"', raw, re.I)
    alias = vehicle + '_cq' + load
    publish(source, save, alias, vehicle, Path(catalog['data'][vehicle][0]), loaded_definition(raw, vehicle), load.upper() + ' load')
    return content.replace(vehicle+' (', alias+' (', 1), 'Standard '+load.upper()+' load'

# Some source cards inherit a vehicle or placeholder label through {info}.
# Use the entire purchase as the title for the new combined detachments.
titles = {
    'np_m5cannon_towed': '3-inch M5 with M3 tractor',
    'np_pak40_towed': 'PaK 40 with Sd.Kfz. 251',
    'zis3_towed_guard': 'ZiS-3 with M3 tractor',
    't34_2_riders': 'T-34-76 with four riders',
    't34_3_riders': 'T-34-85 with four riders',
    'motorcycle_infantry_cq': 'Dismounted motorcycle infantry',
    'mobile_obstacle_cq': 'Truck-borne mine party',
    'mech_rifles_44': 'Half-track rifle section',
    'bersaglieri_motorcycle_42': 'Bersaglieri motorcycle squad',
    'bersaglieri_mot_41': 'Truck-borne Bersaglieri',
    'krad_rifles': 'Motorcycle rifle squad',
    'captured_truck_rifle_cq': 'US rifles in captured Opel truck',
    'ind_lorried_rifle_cq': 'Indian lorried rifle section',
    'alarm_unit_cq': 'Alarm squad',
    'older_men_captured_cq': 'Security squad with captured weapons',
    'airmen_rifle_cq': 'Luftwaffe ground personnel',
    'papuan_infantry_cq': 'Papuan infantry patrol',
    'river_assault_smg_cq': 'River assault SMG squad',
    'beachhead_rifles_43_cq': 'Bridgehead rifle squad',
    'bangalore_party_cq': 'Bangalore pioneer party',
    'bridge_demolition_cq': 'Bridge demolition party',
    'demolition_team_cq': 'Demolition team',
}
