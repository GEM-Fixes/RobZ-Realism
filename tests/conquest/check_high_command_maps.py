#!/usr/bin/env python3
"""Checks the maps and missions of High Command and their data file.

    python3 check_high_command_maps.py "../../robz realism mod 1.31.0" [map ...] [--table] [--ends]

All distances come from the positions in the .mi files, not from the generator. Ends with "All correct." or a list of
faults and exit code 1. --table prints the table of high_command_maps.md, --ends the
one of the defended ends. Needs numpy; about 5 seconds for each map.
"""
import math
import os
import re
import sys
import warnings

import numpy as np

from high_command_missions import FLAT, MISSIONS, WIDE, WORKS, Ground, built_works, dry_ground, main_axis, mission_points, named_points, sketch
from high_command_plan import MAPS
from map_files import Grass, Net, Ply
from map_ground import COARSE, coarse, drivable, reach, slope_classes, under_faces
from map_text import load

RULE = 5200                 # 260 m, 20 units a metre
LEAST_SHARE = 0.60          # of the way between the two sides' start points, for the zone
START_GAP = 2000
OPEN = (1200, 800)          # open ground round a start point on new ground: along the edge, away from it
UNEVEN = 0.12               # an Encounter: how much longer the way of one side may be
EDGE = 2700                 # the last flag of an end lies so near to the edge of the original playable area, and inside it
SPAWN_OUT = (4400, 400)     # the start points are so far outside that edge, at least; the two ends differ by so much at most
HAZE = 500


def inside(point, box, margin=0):
    return box[0] + margin <= point[0] <= box[2] - margin and box[1] + margin <= point[1] <= box[3] - margin


def apart(one, two):
    """The distance between two boxes along the axis on which they are apart."""
    return max(two[0] - one[2], one[0] - two[2], two[1] - one[3], one[1] - two[3])


def of(points, kind):
    return {k: p for k, p in points.items() if k[0] == kind}


def read_entry(entry, faults):
    data = {'zone': {}, 'start': {}, 'hold': {}, 'point': {}, 'edge': {}}
    for block in entry.blocks():
        if block.name() in ('zone', 'start'):
            data[block.name()][block[1]] = [float(v) for v in block[2:]]
        elif block.name() == 'hold':
            data['hold'][block[1]] = block[2:]
        elif block.name() == 'point':
            data['point'][block[1]] = block[2:]
        elif block.name() == 'edge':
            data['edge'][block[1]] = block[2]
        elif block.name() == 'encounter':
            data['encounter'] = block[1:]
        elif block.name() != 'missions':
            faults.append('an unknown block ' + block.name())
    if not entry.first('missions'):
        faults.append('no {missions}')
    return data


def rules(data, team, points, limits, faults):
    """The rules of one mission with the defender `team`. `limits`: the low and the high edge of the original playable area.
    Returns (share, front to the attackers, depth, position) for the table."""
    other = 'b' if team == 'a' else 'a'
    axis = main_axis(points)
    own, enemy = of(points, team), of(points, other)
    middle = np.mean([p[axis] for p in own.values()])
    attack = np.mean([p[axis] for p in enemy.values()])
    way = 1 if attack > middle else -1
    zone, start = data['zone'][team], data['start'][other]
    front = zone[axis + 2] if way > 0 else zone[axis]
    to_enemy = min((p[axis] - front) * way for p in enemy.values())
    depth = max((front - p[axis]) * way for p in own.values())
    share = (front - middle) / (attack - middle)
    say = lambda text: faults.append('%s defends: %s' % (team, text))
    if to_enemy < RULE:
        say('the front of the zone is %d m from a start point of the attackers' % (to_enemy / 20))
    if depth < RULE:
        say('the front of the zone is %d m from the last start point' % (depth / 20))
    if share < LEAST_SHARE:
        say('the zone has %d%% of the way' % (100 * share))
    if not all(inside(p, zone) for p in own.values()):
        say('the zone does not hold its start points')
    if not all(inside(p, start) for p in enemy.values()):
        say('the start zone does not hold its start points')
    if apart(start, zone) < START_GAP:
        say('the start zone is %d m from the zone' % (apart(start, zone) / 20))
    for box in (zone, start):
        if not (box[0] < box[2] and box[1] < box[3]):
            say('a box is inside out')
    home, away = (limits[0], limits[1]) if way > 0 else (limits[1], limits[0])
    outside = [(home - middle) * way, (attack - away) * way]
    if min(outside) < SPAWN_OUT[0] or abs(outside[0] - outside[1]) > SPAWN_OUT[1]:
        say('the start points are %d m and %d m outside the original map' % (outside[0] / 20, outside[1] / 20))
    flags = {k: (away - p[axis]) / (away - home) for k, p in of(points, 'f').items()}
    hold = data['hold'][team]
    if any(f not in flags for f in hold) or len(set(hold)) != 3 or len(hold) != 3:
        say('hold names wrong flags')
        return None
    last = (points[hold[0]][axis] - home) * way
    if not 0 < last <= EDGE:
        say('the last position is %d m from the edge of the original map' % (last / 20))
    if min((points[hold[0]][axis] - p[axis]) * way for p in own.values()) < RULE:
        say('the last position is less than 260 m from a start point of the defenders')
    if not 0.20 <= flags[hold[1]] <= 0.48 or not 0.52 <= flags[hold[2]] <= 0.80:
        say('the first two positions are at %d%% and %d%% of the original map' % (100 * flags[hold[1]], 100 * flags[hold[2]]))
    if min(math.dist(points[m], points[n]) for m, n in ((hold[0], hold[1]), (hold[0], hold[2]), (hold[1], hold[2]))) < 600:
        say('two flags of the order are less than 30 m apart')
    return share, to_enemy / 20, depth / 20, flags[hold[0]]


def edges(data, points, limits, faults):
    """In the Encounter each side has a flag at its own edge of the original playable area."""
    axis = main_axis(points)
    if set(data['edge']) != {'a', 'b'} or any(f not in points for f in data['edge'].values()) or \
            set(data['edge'].values()) & set(data['encounter']) or len(set(data['edge'].values())) != 2:
        faults.append('edge names wrong flags')
        return
    for team, flag in data['edge'].items():
        start = np.mean([p[axis] for p in of(points, team).values()])
        low = abs(start - limits[0]) < abs(start - limits[1])
        inside = points[flag][axis] - limits[0] if low else limits[1] - points[flag][axis]
        if not 0 < inside <= EDGE:
            faults.append('encounter: the edge of %s is %d m inside the original map' % (team, inside / 20))


def encounter(data, points, seats, ground, faults):
    """The middle flags: both sides have the same way. Returns how much longer the way of one side is."""
    flags = data['encounter']
    if len(flags) != (1 if seats < 3 else 2) or any(f not in points for f in flags):
        faults.append('encounter names wrong flags')
        return 0
    total = []
    for team in 'ab':
        total.append(sum(np.mean([ground.at(field, p) for p in of(points, team).values()])
                         for field in (ground.ways(points[f]) for f in flags)))
    uneven = abs(total[0] - total[1]) * 2 / sum(total)
    if not uneven <= UNEVEN:
        faults.append('encounter: the way of one side is %.0f%% longer' % (100 * uneven))
    return uneven


def ways(net, pather, missions, data, faults):
    """From every start point to every flag and to the front of the zone, on map.net: vehicles, and people on foot."""
    box = np.zeros(net.h.shape, dtype=bool)
    x0, y0 = net.cell_at(*pather[:2])
    x1, y1 = net.cell_at(*pather[2:])
    box[max(0, y0):y1, max(0, x0):x1] = True
    vehicle = coarse(drivable(net) & box)
    foot = np.isin(net.t, [k for k in (net.number(net.types, n) for n in ('ground', 'road', 'shallow_water')) if k is not None])
    foot = coarse(foot & (slope_classes(net.h) < 9) & box)
    at = lambda p: tuple(int(v) // COARSE for v in net.cell_at(*p))

    def near(field, p):
        x, y = at(p)
        return bool(field[max(0, y - 1):y + 2, max(0, x - 1):x + 2].any())

    orders = set(data['encounter']) | set(data['edge'].values()) | {f for flags in data['hold'].values() for f in flags}
    for cells, who in ((vehicle, 'vehicle'), (foot, 'man')):
        x, y = at(next(iter(of(missions['high_command_a'], 'b').values())))
        reached = reach(cells, (x, y))
        for mission, points in missions.items():
            for name, p in points.items():
                if not inside(p, pather, 40):
                    faults.append('%s: %s stands outside the clip' % (mission, name))
                elif not near(reached, p) and (who == 'man' or name[0] != 'f' or name in orders):
                    faults.append('%s: no way for a %s to %s' % (mission, who, name))
        # the front edge: at least a fifth of it can be reached
        for team in 'ab':
            zone, points = data['zone'][team], missions['high_command_' + team]
            axis = main_axis(points)
            forward = np.mean([p[axis] for p in of(points, 'b' if team == 'a' else 'a').values()]) > np.mean([p[axis] for p in of(points, team).values()])
            line = zone[axis + 2] if forward else zone[axis]
            places = np.arange(zone[1 - axis] + 100, zone[3 - axis] - 100, 40)
            hits = [reached[at((line, t) if axis == 0 else (t, line))[::-1]] for t in places]
            if np.mean(hits) < 0.2:
                faults.append('%s: only %d%% of the front edge is open for a %s' % (team, 100 * np.mean(hits), who))


def stands(net, tree, points, mission, known, faults):
    """No start point in water, on a cliff or in a house."""
    kinds, slope = drivable(net, wet=False) & dry_ground(net), slope_classes(net.h)
    houses = np.array([b.first('position').numbers()[:2] for b in tree.blocks('entity')
                       if b.first('position') and WIDE.search(b[1].lower()) and not FLAT.match(b[1].lower())
                       and not re.search(r'fence|wall|stone|bridge|ruin|floor|stairs|shiftman', b[1].lower())]).reshape(-1, 2)
    for name, p in points.items():
        column, row = net.cell_at(*p)
        if name[0] == 'f':
            if name not in known and not dry_ground(net)[row, column]:
                faults.append('%s: the new flag %s stands in water' % (mission, name))
            continue
        part = np.s_[max(0, row - 8):row + 9, max(0, column - 8):column + 9]
        if kinds[part].mean() < 0.8 or np.median(slope[part]) >= 4:
            faults.append('%s: %s stands in water or on a cliff' % (mission, name))
        if len(houses) and np.hypot(*(houses - p).T).min() < 120:
            faults.append('%s: %s stands in a house' % (mission, name))


def mission_faults(path, map_tree, faults):
    text = open(path, encoding='latin-1').read()
    title = os.path.basename(path)[:-3]
    if '(include "/map/_robz_all_missions.inc")' not in text:
        faults.append(title + ' lacks the line for all missions')
    tree = load(path)[1][0]
    numbers = [int(b[2], 16) for b in tree.blocks('entity')]
    marks = [b.first('mid')[1] for b in tree.blocks('entity') if b.first('mid')]
    names = [name for name, _ in named_points(tree)]
    if len(set(numbers)) != len(numbers) or len(set(marks)) != len(marks):
        faults.append(title + ': two things have one number')
    if len(set(names)) != len(names):
        faults.append(title + ': two points have one name')
    if set(numbers) & {int(b[2], 16) for b in map_tree.blocks('entity')}:
        faults.append(title + ' and the map share a number')
    if set(marks) & {b.first('mid')[1] for b in map_tree.blocks('entity') if b.first('mid')}:
        faults.append(title + ' and the map share a MID')


def own_ground(folder, source, plan, net, missions, faults):
    """A map with new ground: the mesh, the clips, the space round the start points."""
    read = lambda path: open(path, 'rb').read()
    ply = Ply.read(read(os.path.join(folder, 'map.ply')))
    text, tree = load(os.path.join(folder, 'map'))
    clips = tree[0].first('clips').blocks()
    if len(clips) != 1 or clips[0][0] != '[auto]':
        faults.append('other clips than [auto]')
    world, pather, camera = (clips[0].first(k).numbers() for k in ('world', 'pather', 'camera'))
    points = missions['high_command_a']
    axis = main_axis(points)
    attack = np.mean([p[axis] for p in of(points, 'b').values()]) > np.mean([p[axis] for p in of(points, 'a').values()])
    new_ends = (-1, 1)

    # the ground
    place = ply.field(0, 0, '<f4', 3).astype(np.float64) * [1, -1, 1]
    faces = ply.triangles
    if faces.min() < 0 or faces.max() >= len(place) or len(np.unique(faces)) != len(place):
        faults.append('the mesh has wrong or unused vertices')
    if sum(p.faces for p in ply.parts) != len(faces) or \
            [p.first for p in ply.parts] != list(np.cumsum([0] + [p.faces for p in ply.parts])[:-1]):
        faults.append('the parts of the mesh do not cover its faces')
    if not np.isfinite(ply.field(0, 0, '<f4', 3)).all() or np.abs(place).max() > 32000:
        faults.append('the mesh has impossible places')
    low, high = place.min(0), place.max(0)
    if np.abs(ply.bounds - [low[0], -high[1], low[2], high[0], -low[1], high[2]]).max() > 1:
        faults.append('the bounds of the mesh are wrong')
    if world[0] < low[0] - 1 or world[1] < low[1] - 1 or world[2] > high[0] + 1 or world[3] > high[1] + 1:
        faults.append('the clip is larger than the ground')
    for outer, box, what in ((world, pather, 'pather'), (pather, camera, 'camera')):
        if not (inside(box[:2], outer) and inside(box[2:], outer)):
            faults.append('the %s clip reaches out' % what)
    columns, rows, heights = under_faces(place[faces] + [net.offset[0], net.offset[1], 0], net.width, net.height)
    ground = np.full(net.h.shape, np.nan)
    ground[rows, columns] = heights
    x = np.arange(net.width) * 10 - net.offset[0]
    y = np.arange(net.height) * 10 - net.offset[1]
    part = np.ix_((y >= world[1]) & (y <= world[3]), (x >= world[0]) & (x <= world[2]))
    if part[0].size * 10 < world[3] - world[1] - 20 or part[1].size * 10 < world[2] - world[0] - 20:
        faults.append('map.net does not cover the clip')
    holes = np.isnan(ground[part])
    if holes.mean() > (0.005 if 'from' in plan else 0.0001):       # a normal map keeps its own holes beside the box
        faults.append('%.2f%% of the clip has no ground' % (100 * holes.mean()))
    old = load(os.path.join(source, 'map'))[1][0].first('clips')[1]
    old_pather = old.first('pather').numbers()
    with open(os.path.join(source, 'map.ply'), 'rb') as file:
        box = np.frombuffer(file.read(32)[8:], dtype='<f4')
    old_ground = [box[0], -box[4], box[3], -box[1]]
    # where units had to stop at each end, or where the ground ended before that
    ends = {-1: max(old_pather[axis], old_ground[axis]), 1: min(old_pather[axis + 2], old_ground[axis + 2])}
    along = y if axis else x
    grid = ground if axis else ground.T
    levels = net.h if axis else net.h.T
    kinds = drivable(net, wet=False)
    for sign in new_ends:
        new = ((along - ends[sign]) * sign > 600) & (along >= world[axis]) & (along <= world[axis + 2])
        across = (x if axis else y)
        width = (across >= world[1 - axis]) & (across <= world[3 - axis])
        difference = np.abs(grid[np.ix_(new, width)] - levels[np.ix_(new, width)])
        if np.isnan(difference).mean() > 0.0001:
            faults.append('the new ground has holes')
        if np.nanpercentile(difference, 99.5) > 1.5:
            faults.append('map.net and the mesh differ on the new ground (%.1f)' % np.nanpercentile(difference, 99.5))
    names = {n[:-4].lower() for n in os.listdir(folder) if n.endswith('.mtl')}
    if os.path.exists(os.path.join(folder, '.materials')):
        names |= {b[0].lower() for b in load(os.path.join(folder, '.materials'))[1][0].blocks()}
    for p in ply.parts:
        if p.kind == b'SUBM' and p.names[0][:-4].lower() not in names:
            faults.append('no material ' + p.names[0])

    # what stands near a start point on the new ground
    gentle = kinds & (slope_classes(net.h) < 3)
    solid = []
    ids, hosts = set(), []
    for block in tree[0].blocks('entity'):
        ids.add(block[2].lower())
        position = block.first('position')
        if position and not FLAT.match(block[1].lower()):
            solid.append(position.numbers()[:2] + [260 if WIDE.search(block[1].lower()) else 0])
    for block in tree[0].blocks('link'):
        hosts += [block[1].lower(), block[2][0].lower()]
    if len(ids) != len(tree[0].blocks('entity')):
        faults.append('two things have one number')
    before = load(os.path.join(source, 'map'))[1][0]
    were = {b[2].lower() for b in before.blocks('entity')}
    if (set(hosts) - ids) & were:
        faults.append('%d links name things that are gone' % len((set(hosts) - ids) & were))
    solid = np.array(solid)
    half = [OPEN[0] / 2, OPEN[1] / 2]
    if axis == 0:
        half.reverse()
    for mission, points in missions.items():
        for name, p in points.items():
            sign = 1 if p[axis] > (ends[1] + ends[-1]) / 2 else -1
            if name[0] == 'f':
                continue
            c0, r0 = net.cell_at(p[0] - half[0], p[1] - half[1])
            c1, r1 = net.cell_at(p[0] + half[0], p[1] + half[1])
            if r0 < 0 or c0 < 0 or not gentle[r0:r1 + 1, c0:c1 + 1].all():
                faults.append('%s: %s has no open ground of 60 by 40 m' % (mission, name))
            near = (np.abs(solid[:, 0] - p[0]) < half[0] + solid[:, 2]) & (np.abs(solid[:, 1] - p[1]) < half[1] + solid[:, 2])
            if near.any():
                faults.append('%s: %d things stand round %s' % (mission, near.sum(), name))
            if (p[axis] - ends[sign]) * sign < 500:
                faults.append('%s: %s does not stand behind the old edge' % (mission, name))
    path = os.path.join(folder, 'map.grs')
    if os.path.exists(path):
        Grass.read(read(path))
    elif os.path.exists(os.path.join(source, 'map.grs')):
        faults.append('no grass')
    for kind in ('minimap.dds', 'preview.dds', 'map.info'):
        if not os.path.exists(os.path.join(folder, kind)):
            faults.append('no ' + kind)
    return [abs(world[axis + (2 if sign > 0 else 0)] - ends[sign]) / 20 for sign in (-1, 1)] if attack else \
        [abs(world[axis + (2 if sign > 0 else 0)] - ends[sign]) / 20 for sign in (1, -1)]


def check(job):
    mod, name, entry, folders = job
    faults, title = [], os.path.basename(name)
    multi, extra = os.path.join(mod, 'resource/map/multi'), os.path.join(mod, 'as64/resource/map/multi')
    own = name.startswith('high_command/')
    plan = MAPS[title] if own else {}
    folder = os.path.join(extra, name) if own else os.path.join(extra, folders[name.lower()])
    source = os.path.join(multi, plan.get('from', 'a_frontlines/' + title)) if own else os.path.join(multi, folders[name.lower()])
    data = read_entry(entry, faults)
    seats = int(entry[3])
    files = {n[:-3] for n in os.listdir(folder) if n.endswith('.mi')}
    if files != set(MISSIONS):
        return name, ['the missions are ' + ' '.join(sorted(files))], None
    missions = {m: mission_points(os.path.join(folder, m + '.mi')) for m in MISSIONS}
    first, second = missions['high_command_a'], missions['high_command_b']
    if not of(first, 'f') == of(second, 'f') == of(missions['high_command'], 'f'):
        faults.append('the missions have different flags')
    for team, other in ('ab', 'ba'):
        one, two = sorted((of(first, team).values(), of(second, other).values()), key=len)
        if not all(any(math.dist(p, q) < 1.5 for q in two) for p in one):
            faults.append('the two sides do not change their places')
    if any(len(of(p, t)) < seats for p in missions.values() for t in 'ab'):
        faults.append('too few start points')
    if [' '.join(r.split()) for r in ('{point "%s" %s}' % (k, ' '.join(v)) for k, v in data['point'].items())] != \
            [r.strip() for r in sketch(first)]:
        faults.append('the sketch does not show the points of high_command_a')
    before = next(c for c in sorted(load(os.path.join(source, 'map'))[1][0].first('clips').blocks(), key=lambda c: c[0] != '[auto]'))
    axis = main_axis(first)
    limits = [before.first('pather').numbers()[axis + i] for i in (0, 2)]
    for team in 'ab':                              # where the plan says that the new ground begins inside the old area
        if 'edge' in plan.get(team, {}):
            line = plan[team]['edge']
            limits = [max(limits[0], line), limits[1]] if abs(line - limits[0]) < abs(line - limits[1]) else [limits[0], min(limits[1], line)]
    shown = [rules(data, team, missions['high_command_' + team], limits, faults) for team in 'ab']
    edges(data, missions['high_command'], limits, faults)
    ground_folder = folder if own else source
    with open(os.path.join(ground_folder, 'map.net'), 'rb') as file:
        net = Net.read(file.read())
    tree = load(os.path.join(ground_folder, 'map'))[1][0]
    clips = tree.first('clips').blocks()
    clip = next((c for c in clips if c[0] == '[auto]'), clips[0])
    pather = clip.first('pather').numbers()
    old = mission_points(os.path.join(source, 'battle_zones.mi') if not own or 'from' in plan else
                         os.path.join(os.path.dirname(os.path.abspath(__file__)), 'frontline_maps/a_frontlines', title, 'battle_zones.mi'))
    for m in MISSIONS:
        mission_faults(os.path.join(folder, m + '.mi'), tree, faults)
        stands(net, tree, missions[m], m, old, faults)
    ways(net, pather, missions, data, faults)
    ground = Ground(net, pather, main_axis(first), [])
    uneven = encounter(data, missions['high_command'], seats, ground, faults)
    new = own_ground(folder, source, plan, net, missions, faults) if own else None
    length = lambda p: abs(np.subtract(*(np.mean([q[main_axis(p)] for q in of(p, t).values()]) for t in 'ab'))) / 20
    row = None
    if all(shown):
        row = title, seats, length(old), length(first), *map(min, zip(*shown)), uneven, new
    return name, faults, row


def main():
    warnings.simplefilter('ignore', RuntimeWarning)
    arguments = [a for a in sys.argv[1:] if not a.startswith('--')]
    mod, wanted = os.path.abspath(arguments[0]), {a.lower() for a in arguments[1:]}
    tree = load(os.path.join(mod, 'as64/resource/set/multiplayer/conquest/high_command.set'))[1][0]
    entries = {b[1]: b for b in tree.blocks('map')}
    folders = {n.lower(): n for n in os.listdir(os.path.join(mod, 'resource/map/multi'))}
    bad = []
    if len(entries) != len(tree.blocks('map')):
        bad.append('a map stands twice')
    for sector in tree.blocks('sector'):
        maps = sector[3:]
        missing = [m for m in maps if m not in entries]
        if missing or len(set(maps)) != len(maps):
            bad.append('sector %s: wrong maps %s' % (sector[2], missing))
        few = [n for n in range(1, 7) if sum(int(entries[m][3]) >= n for m in maps if m in entries) < 3]
        if few:
            print('note: sector %s has fewer than 3 maps for %s players a side' % (sector[2], ', '.join(map(str, few))))
    named = {m for sector in tree.blocks('sector') for m in sector[3:]}
    bad += [name + ' is in no sector' for name in entries if name not in named]
    jobs = [(mod, name, block, folders) for name, block in entries.items() if not wanted or os.path.basename(name).lower() in wanted]
    from multiprocessing import Pool
    with Pool(int(os.environ.get('MAP_JOBS', 2))) as pool:
        results = pool.map(check, jobs, chunksize=1)
    bad += ['%s: %s' % (name, fault) for name, faults, _ in results for fault in faults]
    rows = [row for _, _, row in results if row]
    if '--table' in sys.argv:
        table(rows)
    if '--ends' in sys.argv:
        defended_ends(mod)
    print('%d maps checked, %d of them with new ground' % (len(jobs), sum(row[-1] is not None for row in rows)))
    if bad:
        print('\n'.join(bad))
        sys.exit(1)
    print('All correct.')


def defended_ends(mod):
    """What says that an end of the Frontlines maps is built for the defence, from the unchanged maps."""
    print('| Map | Defended end | Defenders\' flags, phase 1 and 2 | Works that look at the attackers | Works in this half | in the other |')
    print('| --- | --- | ---: | ---: | ---: | ---: |')
    for name, plan in MAPS.items():
        if 'from' in plan:
            continue
        source = os.path.join(mod, 'resource/map/multi/a_frontlines', name)
        points = mission_points(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'frontline_maps/a_frontlines', name, 'battle_zones.mi'))
        team = plan.get('defended', 'b')
        middle = {t: np.mean(list(of(points, t).values()), 0) for t in 'ab'}
        own, other = middle[team], middle['b' if team == 'a' else 'a']
        share = lambda p: float(np.dot(np.array(p[:2]) - other, own - other)) / float(np.dot(own - other, own - other))
        entities = load(os.path.join(source, 'map'))[1][0].blocks('entity')
        starts = {t: list(of(points, t).values()) for t in 'ab'}
        works = built_works(None, entities, starts)
        half = [0, 0]
        for block in entities:
            if WORKS.match(block[1].lower()) and block.first('position'):
                s = share(block.first('position').numbers())
                if -0.15 < s < 1.15:
                    half[s < 0.5] += 1
        lines = {'1': [], '2': []}
        for block in load(os.path.join(source, 'frontline.mi'))[1][0].blocks('entity'):
            extender = block.first('extender')
            if extender and extender[1] == 'map_point' and extender.first('phase') and extender.first('name')[1][0] == 'f':
                lines[extender.first('phase')[1]].append(share(block.first('position').numbers()))
        axis = main_axis(points)
        print('| %s | %s %s | %s | %d of %d | %d | %d |' % (
            name, 'low' if own[axis] < other[axis] else 'high', 'xy'[axis], ', '.join('%d%%' % (100 * np.mean(v)) for v in lines.values()),
            works[team][0], works['a'][0] + works['b'][0], *half))


def table(rows):
    head = '| Map | Seats | Way before | now | Zone, share of the way | Front to the attackers | to the last defender | Position | Encounter |'
    for own in (True, False):
        if not any((row[-1] is not None) == own for row in rows):
            continue
        print(head + (' New ground: attackers | defenders |' if own else ''))
        print('| --- |' + ' ---: |' * (10 if own else 8))
        for title, seats, before, now, share, front, depth, position, uneven, new in rows:
            if (new is not None) == own:
                print('| %s | %d | %d | %d | %d%% | %d | %d | %d%% | %.0f%% |%s' % (
                    title, seats, before, now, 100 * share, front, depth, 100 * position, 100 * uneven,
                    ' %d | %d |' % (new[1], new[0]) if own else ''))


if __name__ == '__main__':
    main()
