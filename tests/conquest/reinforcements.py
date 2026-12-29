"""Optional historical support. Counts are playable detachments, not whole parent units."""
from collections import namedtuple
import specialists

Offer = namedtuple('Offer', 'kind army year sectors card role count platoon profile phase title unit source')
offers = {
    'ger_kursk_panther_d': Offer(
        'company', 'ger', 43, 'kharkov', 'pz5d', 'heavy_tank', 5, 2, 'M', 2,
        'Panther D detachment (July 1943)', 'Panzer-Regiment 39, southern Kursk sector',
        'https://www.39-45.org/files3945c/4510_Newton_-_Kursk_-_The_German_View.pdf#page=400'),
    'rus_dnieper_su85': Offer(
        'company', 'rus', 43, 'dnieper', 'su85', 'tank_destroyer', 4, 2, 'M', 1,
        'SU-85 battery (autumn 1943)', 'Medium self-propelled artillery, Dnieper crossings',
        'https://losthistory.net/vif2/su85.html'),
    'sec_rus_kiev_su76': Offer(
        'section', 'rus', 43, 'dnieper', 'su76', 'assault_gun', 2, 2, 'A', 2,
        'SU-76 pair (December 1943)', 'Light self-propelled artillery west of Kiev',
        'https://battlefield.ru/en/memoirs/376-kolombina.html'),
    'grd_sandomierz_t34': Offer(
        'company', 'rus_guard', 44, 'vistula', 't34_3_guard', 'medium_tank', 10, 3, 'V', 1,
        'Guards T-34-85 company (August 1944)', '53rd Guards Tank Brigade, Sandomierz bridgehead',
        'https://www.o5m6.de/redarmy/battleofogledow.php'),
    'sec_usa_cobra_76': Offer(
        'section', 'usa', 44, 'normandy seine', 'm4a1_76w', 'medium_tank', 3, 3, 'M', 2,
        '76 mm Shermans (from July 1944)', '2nd Armored Division, Operation Cobra and pursuit',
        'https://erenow.org/ww/armored-attack-1944-us-army-tank-combat-european-theater/5.php'),
    'sec_eng_normandy_achilles': Offer(
        'section', 'eng', 44, 'normandy', 'achilles', 'tank_destroyer', 4, 2, 'M', 2,
        '17-pounder M10 troop (June 1944)', '62nd Anti-Tank Regiment, Royal Artillery, Normandy',
        'https://files01.core.ac.uk/download/pdf/143686878.pdf#page=3'),
    'sec_usa_saipan_scott': Offer(
        'section', 'usa', 44, 'saipan', 'm8', 'assault_gun', 2, 2, 'A', 1,
        'M8 howitzer pair (June-July 1944)', 'US Army tank battalion fire support, Saipan',
        'https://mikesresearch.com/2021/06/27/saipan-1944/'),
    'sec_usa_leyte_scott': Offer(
        'section', 'usa', 445, 'leyte', 'm8', 'assault_gun', 2, 2, 'M', 2,
        'M8 howitzer pair (October 1944)', 'Support for 1st Cavalry Division, Leyte landings',
        'https://www.cuttersguide.com/pdf/ww2/Concord%20-%20Armor%20at%20War%207038%20-%20US%20Light%20Tanks%20at%20War%201941-45.pdf#page=51'),
}


def build(shops, variant, save):
    blocks = {'battalions.set': [], 'sections.set': []}
    labels = {'company': {}, 'section': {}, 'unit': {}, 'table': {}}
    for key, offer in offers.items():
        o = offer
        shop = shops[o.year]
        card, why = shop.find(o.army, o.card)
        assert card and shop.sells(card), (key, why)
        name, price = variant(o.year, o.army, card, o.role, o.profile, o.phase)
        company = o.kind == 'company'
        file = 'battalions.set' if company else 'sections.set'
        block = 'attached' if company else 'section'
        sectors = ' '.join('"%s"' % sector for sector in o.sectors.split())
        blocks[file].append(
            f'\t{{{block} "{key}" "{o.army}" "mp/conquest/{o.kind}/{key}"\n'
            f'\t\t{{years {o.year}}} {{sectors {sectors}}}\n'
            f'\t\t{{unit "mp/conquest/unit/{key}"}} {{table "mp/conquest/table/{key}"}}\n'
            f'\t\t{{units\n\t\t\t{{{o.role} "{name}" {o.count} {o.platoon} {card.men} {price}}}\n\t\t}}\n\t}}')
        labels[o.kind][key] = o.title
        labels['unit'][key] = o.unit
        labels['table'][key] = f'Game detachment of {o.count} vehicles, {o.platoon} per call'
    specialists.append(shops, variant, blocks, labels)
    text = ['{tags', '\t{"mp"', '\t\t{"conquest"']
    for group, entries in labels.items():
        text.append('\t\t\t{"%s"' % group)
        text.extend('\t\t\t\t{"%s" "%s"}' % pair for pair in entries.items())
        text.append('\t\t\t}')
    save('as64/localization/#robz_reinforcements.lng', '\n'.join(text)+'\n\t\t}\n\t}\n}\n')
    return blocks
