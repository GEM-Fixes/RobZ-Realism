"""The missions of High Command: which end of a map is defended, where the start points, flags and zones are, the .mi text.

A map has three missions with the same flags. high_command: the Encounter. high_command_a and high_command_b: that team
defends. The defender always has the same end of the map, the one that is built for the defence.
"""
import math
import os
import re

import numpy as np

from map_ground import COARSE, DRY, coarse, drivable, slope_classes
from map_text import load, parse

METRE = 20
RULE = 260 * METRE               # from the zone's front edge to every attacker's start point, and to the rearmost defender's
SPARE = 20                       # what the zones keep more than the rule
LEAST_SHARE = 0.60               # the zone's part of the way between the two sides' start points
MOST_SHARE = 0.80
BEHIND = 700                     # a zone reaches so far behind its last start point, at most to the end of the map
START_DEPTH = 1700               # the attackers' start zone in front of their start points
START_GAP = 2000                 # from there to the defenders' zone, at least
SPAWN_SPACE = (1200, 800)        # open ground round a new start point: along the edge, away from it
EDGE_DEPTH = (820, 620, 2400)    # the last flag of an end lies so far inside the original playable area: best, least, most
OUTPOSTS = (0.34, 0.66)          # the two positions before it, as parts of the original map from the attackers' edge
OUTPOST_ROOM = 0.10
SAME_PLACE = 1200                # an old flag so near to one of an order goes
MOST_FLAGS = 30                  # the game keeps 32
MOST_UNEVEN = 0.08               # an Encounter whose ways differ by more gets a flag of its own
MISSIONS = ('high_command', 'high_command_a', 'high_command_b')

# Entities that nobody drives into: things painted on the ground, small plants, water surfaces.
FLAT = re.compile(
    r'^(road|side_road|dirt_road|back_road|asphalt_road|path_|trace|clay|ground_|sand_|sand\d|grass|pla\d|pla_new|wheat'
    r'|weat|dried|cane\d|leaves|crater|grenade_|shellhole|crack|cobble\d|alley_|border_(?!post|tree)|town_border|field'
    r'|rainy_field|petals|delphinium|arctium|friability|thawed|shiny|water|pool|bog_|tram_rail|railroad|rail_crossing'
    r'|blind_area|aerostrip|burn_grass|steep_asf|river_snow|ice_rim|store_lend|house_floorpav|verba|town_sewerhatch|tillage'
    r'|flower|puddle|snow_|reed|kamysh|lily|fern)')
WIDE = re.compile(r'house|build|kaserne|hangar|factory|complex|station|barn|farm|reichstag|church|tower|ruin|bridge|viaduct')
TREE = re.compile(r'tree|bush|fir|pine|birch|palm|shrub|spruce|oak')
# Built for the defence. The second list: models that look at the enemy, with the turn from the model's own x axis.
WORKS = re.compile(r'^(trench|dot_|dot\d|dzot|sandbag|cover_gun|wires|barbed|mg34_tower|bunker)')
FACING = {'cover_gun': 0, 'cover_gun_h': 0, 'trench_tank': 0, 'trench_cannon_ls': 0, 'dot_sack_mg03_ruin': 0, 'dot2_v': 0,
          'dot2_v_ruin': 0, 'sandbag_woodbeam1': 0, 'wires_woods': 0, 'trench_tank_2_rs': 0, 'trench_ground_mgun': 90}


# ------------------------------------------------------------------------------------ reading
def named_points(tree):
    """[(name, entity)] of the start points and flags of a mission, in the order of the file."""
    found = []
    for item in tree.blocks('entity'):
        extender = item.first('extender')
        name = extender.first('name')[1] if extender and extender.first('name') else ''
        if re.fullmatch(r'[abf]\d+', name) and item.first('position'):
            found.append((name, item))
    return found


def mission_points(path):
    """The start points and flags of a mission by name."""
    return {name: tuple(item.first('position').numbers()[:2]) for name, item in named_points(load(path)[1][0])}


def main_axis(points):
    middle = {team: np.mean([p for k, p in points.items() if k[0] == team], 0) for team in 'ab'}
    return int(abs(middle['a'][1] - middle['b'][1]) > abs(middle['a'][0] - middle['b'][0]))


def natural(name):
    return name[0], int(name[1:])


def turn(entity):
    form = entity.first('xform')
    words = form.words() if form else []
    return float(words[words.index('zl') + 1]) if 'zl' in words else 0.0


def dry_ground(net, part=np.s_[:]):
    """Ground that is no water, also where only its material says so, as in a pond that vehicles cross."""
    kinds = [index for index, name in net.types if name in DRY]
    wet = [index for index, name in net.materials if 'water' in name]
    return np.isin(net.t[part], kinds) & ~np.isin(net.m[part], wet)


# ------------------------------------------------------------------------------------ the ground
class Ground:
    """What map.net and the map's things say about places. `box` is the area that units may enter."""

    def __init__(self, net, box, axis, entities):
        self.net, self.box, self.axis = net, [float(v) for v in box], axis
        inside = np.zeros(net.h.shape, dtype=bool)
        x0, y0 = net.cell_at(box[0], box[1])
        x1, y1 = net.cell_at(box[2], box[3])
        inside[max(0, y0):y1, max(0, x0):x1] = True
        dry = drivable(net, wet=False) & inside
        firm = dry_ground(net)
        self.cells = coarse(drivable(net) & inside)
        self.dry = coarse(dry)
        self.firm = coarse(firm)
        self.gentle = dry & firm & (slope_classes(net.h) < 3)
        solid = []
        for block in entities:
            name, position = block[1].lower(), block.first('position')
            if position and not FLAT.match(name):
                p = position.numbers()
                solid.append((p[0], p[1], 260 if WIDE.search(name) else 0, 0.15 if TREE.search(name) else 1.0))
        self.solid = np.array(solid) if solid else np.zeros((0, 4))
        self.reached = None
        self.middle = (self.box[1 - axis] + self.box[3 - axis]) / 2

    def near(self, p):
        """The cell of the search (column, row) under a place."""
        return tuple(int(v) // COARSE for v in self.net.cell_at(*p))

    def holds(self, field, p):
        x, y = self.near(p)
        return 0 <= y < field.shape[0] and 0 <= x < field.shape[1] and bool(field[y, x])

    def start_from(self, p):
        self.reached = self.ways(p) >= 0

    def near_reached(self, p):
        x, y = self.near(p)
        return bool(self.reached[max(0, y - 1):y + 2, max(0, x - 1):x + 2].any())

    def is_dry(self, p):
        column, row = self.net.cell_at(*p)
        part = np.s_[max(0, row - 8):row + 9, max(0, column - 8):column + 9]
        return bool(self.net.t[part].size) and dry_ground(self.net, part).mean() >= 0.8

    def ways(self, p):
        """The length of the shortest way for a vehicle from p to every cell of the search, in world units; -1: none."""
        size = COARSE * self.net.cell
        found = np.full(self.cells.shape, -1, dtype=np.int32)
        x, y = self.near(p)
        front = np.zeros(self.cells.shape, dtype=bool)
        # a flag may stand beside something steep: begin with what is open round it
        front[max(0, y - 1):y + 2, max(0, x - 1):x + 2] = True
        front &= self.cells
        step, seen = 0, front.copy()
        while front.any():
            found[front] = step
            rows, columns = np.flatnonzero(front.any(1)), np.flatnonzero(front.any(0))
            r0, r1, c0, c1 = max(0, rows[0] - 1), rows[-1] + 2, max(0, columns[0] - 1), columns[-1] + 2
            part = front[r0:r1, c0:c1]
            wide = part.copy()
            wide[1:] |= part[:-1]
            wide[:-1] |= part[1:]
            if step & 1:                               # every other step goes to all eight sides: nearly a circle
                part = wide.copy()
            wide[:, 1:] |= part[:, :-1]
            wide[:, :-1] |= part[:, 1:]
            wide &= self.cells[r0:r1, c0:c1] & ~seen[r0:r1, c0:c1]
            front = np.zeros_like(front)
            front[r0:r1, c0:c1] = wide
            seen |= front
            step += 1
        return np.where(found < 0, -1, found * size)

    def at(self, field, p):
        x, y = self.near(p)
        part = field[max(0, y - 1):y + 2, max(0, x - 1):x + 2]
        part = part[part >= 0]
        return float(part.min()) if len(part) else math.inf

    def open_flag(self, p, metres=13):
        """0: no place for a flag; up to 1: the fewer things stand near, the better."""
        x, y = self.near(p)
        r = metres * METRE // (COARSE * 10)
        part = (self.dry & self.reached)[max(0, y - r):y + r + 1, max(0, x - r):x + r + 1]
        if part.shape != (2 * r + 1, 2 * r + 1) or part.mean() < 0.97:
            return 0
        if not self.firm[y - 1:y + 2, x - 1:x + 2].all() or self.firm[y - r:y + r + 1, x - r:x + r + 1].mean() < 0.4:
            return 0
        distance = np.hypot(self.solid[:, 0] - p[0], self.solid[:, 1] - p[1])
        near = distance < 160 + self.solid[:, 2] * 1.6
        return 1 / (1 + (near & (self.solid[:, 3] == 1)).sum())

    def find_flag(self, s, t, width, reach=1600):
        """The best open place near (s, t) of the axis, or None."""
        best = None
        for ds in range(-width, width + 1, 60):
            for dt in range(-reach, reach + 1, 80):
                place = s + ds, t + dt
                if not self.box[1 - self.axis] + 500 < place[1] < self.box[3 - self.axis] - 500:
                    continue
                p = place if self.axis == 0 else place[::-1]
                share = self.open_flag(p)
                if share:
                    cost = abs(ds) + 0.5 * abs(dt) + 500 * (1 / share - 1)
                    if best is None or cost < best[0]:
                        best = cost, tuple(float(round(v)) for v in p)
        return best and best[1]


# ------------------------------------------------------------------------------------ the defended end
def built_works(ground, entities, starts):
    """{team: (models that look from this end to the other one; trenches, bunkers and wire that a zone at this end would hold;
    houses there)}. The middle of the map counts for both."""
    middle = {team: np.mean(places, 0) for team, places in starts.items()}
    way = middle['b'] - middle['a']
    length = np.hypot(*way)
    angle = math.degrees(math.atan2(way[1], way[0]))
    found = {'a': [0, 0, 0], 'b': [0, 0, 0]}
    for block in entities:
        name, position = block[1].lower(), block.first('position')
        if not position:
            continue
        if name in FACING:
            off = (turn(block) + FACING[name] - angle + 180) % 360 - 180
            if abs(off) < 60:
                found['a'][0] += 1
            elif abs(off) > 120:
                found['b'][0] += 1
        share = float(np.dot(np.array(position.numbers()[:2]) - middle['a'], way)) / length ** 2
        kind = 1 if WORKS.match(name) else 2 if WIDE.search(name) and not re.search(r'bridge|fence|wall', name) else None
        if kind and -0.15 < share < 1.15:
            found['a'][kind] += int(share < 0.66)
            found['b'][kind] += int(share > 0.34)
    return found


def better_end(ground, works, starts):
    """The team whose end of a normal map is better for the defence: works that look at the enemy count most."""
    total = [max(1, works['a'][i] + works['b'][i]) for i in range(3)]
    level = {team: np.mean([ground.net.h[min(max(0, r), ground.net.height - 1), min(max(0, c), ground.net.width - 1)]
                            for c, r in (ground.net.cell_at(*p) for p in starts[team])]) for team in 'ab'}
    points = {}
    for team, other in ('ab', 'ba'):
        points[team] = (1.5 * works[team][0] / total[0] * min(1, total[0] / 6) + works[team][1] / total[1] * min(1, total[1] / 20)
                        + 0.6 * works[team][2] / total[2] * min(1, total[2] / 20)
                        + 0.4 * np.clip((level[team] - level[other]) / 200, 0, 1))
    return ('a' if points['a'] >= points['b'] else 'b'), {t: float(level[t]) for t in 'ab'}


# ------------------------------------------------------------------------------------ zones and flags
class Line:
    """Places on the way between the ends: along() grows from the defended end to the attackers."""

    def __init__(self, axis, defended, attack):
        self.axis = axis
        self.way = 1 if np.mean([p[axis] for p in attack]) > np.mean([p[axis] for p in defended]) else -1
        self.zero = float(np.mean([p[axis] for p in defended])) * self.way
        self.length = float(np.mean([p[axis] for p in attack])) * self.way - self.zero
        self.rear = min(p[axis] * self.way for p in defended) - self.zero
        self.fore = max(p[axis] * self.way for p in defended) - self.zero
        self.enemy = min(p[axis] * self.way for p in attack) - self.zero
        self.last = max(p[axis] * self.way for p in attack) - self.zero
        self.front = min(self.enemy - RULE - SPARE, MOST_SHARE * self.length)
        self.share = self.front / self.length

    def along(self, p):
        return p[self.axis] * self.way - self.zero

    def from_attackers(self, p):
        return 1 - self.along(p) / self.length

    def place(self, along):
        return (along + self.zero) * self.way

    def keeps(self):
        return self.front - self.rear >= RULE + SPARE and self.enemy - self.front >= RULE + SPARE

    def boxes(self, ground):
        """The zone and the attackers' start zone, over the whole width."""
        low, high = ground.box[self.axis] * self.way, ground.box[self.axis + 2] * self.way
        first, last = min(low, high) - self.zero, max(low, high) - self.zero

        def box(one, two):
            s0, s1 = sorted((self.place(one), self.place(two)))
            t0, t1 = ground.box[1 - self.axis], ground.box[3 - self.axis]
            values = (s0, t0, s1, t1) if self.axis == 0 else (t0, s0, t1, s1)
            return [int(round(v)) for v in values]

        # the zone ends a little before its limit, never behind it
        zone = box(max(first, min(self.rear - BEHIND, first + 200)), self.front)
        start = box(self.enemy - START_DEPTH, min(last, max(self.last + BEHIND, last - 200)))
        return zone, start


def choose_edge(ground, limit, inward, centre, places):
    """The last flag of an end, just inside the edge of the original playable area: (name or None, place)."""
    axis = ground.axis
    best = None
    for name, p, price in places:
        depth = (p[axis] - limit) * inward
        if EDGE_DEPTH[1] <= depth <= EDGE_DEPTH[2]:
            cost = abs(depth - EDGE_DEPTH[0]) + 0.3 * abs(p[1 - axis] - centre) + price
            if best is None or cost < best[0]:
                best = cost, (name, p)
    for depth, width in ((EDGE_DEPTH[0], 180), (1240, 420), (1940, 420)):
        p = ground.find_flag(limit + inward * depth, centre, width, 2400)
        if p:
            cost = abs((p[axis] - limit) * inward - EDGE_DEPTH[0]) + 0.3 * abs(p[1 - axis] - centre) + 350
            if best is None or cost < best[0]:
                best = cost, (None, p)
            break
    return best and best[1]


def choose_outposts(ground, share, place, last, places):
    """The first and the second position, inward from the attackers' edge. `share`: the part of the original map from there."""
    axis = ground.axis
    low, high = ground.box[1 - axis], ground.box[3 - axis]
    places = list(places)
    for want in OUTPOSTS:
        for part in (0.2, 0.35, 0.5, 0.65, 0.8):
            p = ground.find_flag(place(want), low * (1 - part) + high * part, 300, 480)
            if p:
                places.append((None, p, 600))
    length = abs(place(1) - place(0))
    groups = [[i for i in places if abs(share(i[1]) - want) <= OUTPOST_ROOM] for want in OUTPOSTS]
    best = None
    for one in groups[0]:
        for two in groups[1]:
            gap = math.dist(one[1], two[1])
            if gap < 900 or math.dist(two[1], last) < 900:
                continue
            sides = [p[1][1 - axis] - last[1 - axis] for p in (one, two)]
            cost = (sum(abs(share(p[1]) - want) * length for p, want in zip((one, two), OUTPOSTS))
                    + sum(0.15 * abs(p[1][1 - axis] - ground.middle) for p in (one, two))
                    + (300 if sides[0] * sides[1] > 0 else 0) + one[2] + two[2])
            if best is None or cost < best[0]:
                best = cost, one[:2], two[:2]
    return best and best[1:]


def choose_middle(ground, starts, flags, seats, fields):
    """The flags of the Encounter, the most even one first, and how much longer the way of one side is (0.1: 10%)."""
    line = Line(ground.axis, starts['a'], starts['b'])
    ways = {}
    for name, p in flags.items():
        if not 0.33 <= line.from_attackers(p) <= 0.67:
            continue
        one, two = (np.mean([ground.at(fields[name], q) for q in starts[team]]) for team in 'ab')
        if math.isfinite(one) and math.isfinite(two):
            ways[name] = one, two
    if not ways:
        return None
    uneven = lambda names: abs(sum(ways[n][0] for n in names) - sum(ways[n][1] for n in names)) * 2 / sum(map(sum, (ways[n] for n in names)))
    away = lambda n: 0.15 * abs(flags[n][1 - ground.axis] - ground.middle) / (ground.box[3 - ground.axis] - ground.box[1 - ground.axis])
    order = sorted(ways, key=lambda n: (uneven([n]) + away(n), natural(n)))
    if seats < 3 or len(order) < 2:
        return [order[0]], uneven(order[:1])
    pairs = [(uneven([m, n]) + 0.5 * (uneven([m]) + uneven([n])) + max(0, 1200 - math.dist(flags[m], flags[n])) / 4000
              + 0.3 * abs(away(m) + away(n)), [m, n]) for i, m in enumerate(order) for n in order[i + 1:]]
    chosen = min(pairs, key=lambda pair: pair[0])[1]
    return sorted(chosen, key=lambda n: uneven([n]) + away(n)), uneven(chosen)


def plan_missions(ground, ends, limits, starts, flags, others, seats):
    """All that the missions and the data file need. `ends`: {'defended': places, 'attack': places}, one place for each seat or
    more. `limits`: the edges of the original playable area at the defended end and at the attackers'. `starts`: the places of
    `ends` by the team that has them in the Encounter."""
    line = Line(ground.axis, ends['defended'], ends['attack'])
    if not line.keeps():
        return None, 'start points too close'
    axis = ground.axis
    share = lambda p: (p[axis] - limits[1]) / (limits[0] - limits[1])     # 0: the attackers' edge, 1: the defended one
    place = lambda part: limits[1] + part * (limits[0] - limits[1])
    places = [(name, flags[name], 0) for name in sorted(flags, key=natural) if ground.near_reached(flags[name])]
    places += [(None, p, 350) for p in others if ground.open_flag(p)]
    inward = 1 if limits[0] > limits[1] else -1
    centre = lambda key: float(np.mean([p[1 - axis] for p in ends[key]]))
    last = choose_edge(ground, limits[0], -inward, centre('defended'), places)
    rear = choose_edge(ground, limits[1], inward, centre('attack'), places)
    if not last or not rear:
        return None, 'no place for a flag at the %s edge' % ('attackers\'' if last else 'defended')
    outposts = choose_outposts(ground, share, place, last[1], [p for p in places if p[0] is None or p[0] not in (last[0], rear[0])])
    if not outposts:
        return None, 'no places for the outposts'
    flags, new, names = dict(flags), [], []

    def add(p):
        name = next('f%d' % i for i in range(1, 99) if 'f%d' % i not in flags)
        flags[name] = p
        new.append(name)
        return name

    for name, p in (last, *outposts, rear):
        names.append(name or add(p))
    hold, rear = names[:3], names[3]
    fields = {name: ground.ways(p) for name, p in flags.items() if 0.25 < share(p) < 0.75}
    best = choose_middle(ground, starts, {k: flags[k] for k in fields}, seats, fields)
    if best is None or best[1] > MOST_UNEVEN:           # no flag is in the middle of the two starts: add one
        near = Line(axis, starts['a'], starts['b'])
        choices = []
        far = best is None or best[1] > 0.1
        spots = [(part, 0, 200, 800) for part in (0.44, 0.5, 0.56)]
        if far:
            spots += [(part, side * 1000, 100, 300) for part in (0.44, 0.47, 0.5, 0.53, 0.56) for side in (-3, -2, -1, 1, 2, 3)]
        for part, aside, width, reach in spots:
            p = ground.find_flag(near.place((1 - part) * near.length), ground.middle + aside, width, reach)
            if p and min(math.dist(p, q) for q in flags.values()) > 700:
                field = ground.ways(p)
                one, two = (np.mean([ground.at(field, q) for q in starts[team]]) for team in 'ab')
                choices.append((abs(one - two) / (one + two), p, field))
        if choices:
            _, p, field = min(choices, key=lambda c: c[0])
            name = add(p)
            fields[name] = field
            found = choose_middle(ground, starts, {k: flags[k] for k in fields}, seats, fields)
            if found and (best is None or found[1] < best[1] - 0.03):
                best = found
            else:
                new.remove(name)
                del flags[name], fields[name]
    if best is None:
        return None, 'no flags for an encounter'
    ordered = [*hold, rear, *best[0]]
    for name in sorted(set(flags) - set(ordered), key=natural):      # an old flag beside one of an order says nothing more
        if min(math.dist(flags[name], flags[f]) for f in ordered) < SAME_PLACE:
            del flags[name]
    spare = sorted(set(flags) - set(ordered), key=lambda k: min(math.dist(flags[k], flags[f]) for f in ordered))
    for name in spare[:max(0, len(flags) - MOST_FLAGS)]:
        del flags[name]
    new = [name for name in new if name in flags]
    defended = 'a' if starts['a'] is ends['defended'] else 'b'
    zone, start = line.boxes(ground)
    return {'line': line, 'flags': flags, 'new': new, 'hold': hold, 'zone': zone, 'start': start, 'fields': fields, 'share': share,
            'edges': {defended: hold[0], 'b' if defended == 'a' else 'a': rear},
            'encounter': best[0], 'uneven': best[1], 'encounter_starts': starts}, ''


# ------------------------------------------------------------------------------------ the text of a mission
def mission_text(text, places, new_flags, map_numbers, map_marks, axis, renamed=None):
    """The mission `text` with its start points and flags at `places`; names that `places` lacks go. `renamed`: {place in the
    list of points: its new name}, for maps with two flags of one name. The game knows an entity by its number, so the map
    and its mission may not share one."""
    tree = parse(text)[0]
    points = named_points(tree)
    names = [(renamed or {}).get(i, name) for i, (name, _) in enumerate(points)]
    used = map_numbers | {int(block[2], 16) for block in tree.blocks('entity')}
    marks = map_marks | {int(block.first('mid')[1]) for block in tree.blocks('entity') if block.first('mid')}

    def free_number():
        number = next(n for n in range(0x8001, 0xffff) if n not in used)
        used.add(number)
        return number

    middle = {team: np.mean([places[k] for k in places if k[0] == team], 0) for team in 'ab'}
    changes, last, template = [], None, None
    for name, (old_name, entity) in zip(names, points):
        if name[0] == 'f':
            last, template = entity, text[entity.start:entity.end]
        if name not in places:
            changes.append((entity.start, entity.end, ''))
            continue
        if name != old_name:
            block = entity.first('extender').first('name')
            changes.append((block.start, block.end, '{name %s}' % name))
        if int(entity[2], 16) in map_numbers:
            at = text.index(entity[2], entity.start)
            changes.append((at, at + len(entity[2]), '0x%x' % free_number()))
        position, form = entity.first('position'), entity.first('xform')
        x, y = places[name]
        if math.dist((x, y), position.numbers()[:2]) < 0.6:
            continue
        changes.append((position.start, position.end, '{Position %d %d}' % (round(x), round(y))))
        if name[0] in 'ab':
            other = middle['b' if name[0] == 'a' else 'a']
            straight = [other[0] - x, other[1] - y]
            straight[1 - axis] *= 0.35
            angle = '{xform zl %d}' % round(math.degrees(math.atan2(straight[1], straight[0])))
            changes.append((form.start, form.end, angle) if form else (position.end, position.end, '\n\t\t' + angle))
    added = ''
    for name in new_flags:
        x, y = places[name]
        mark = next(n for n in range(1, 10000) if n not in marks)
        marks.add(mark)
        block = re.sub(r'(?i)^\{Entity "[^"]+" 0x\w+', '{Entity "%s" 0x%x' % (parse(template)[0][1], free_number()), template)
        block = re.sub(r'(?i)\{Position [^}]*\}', '{Position %d %d}' % (x, y), block)
        block = re.sub(r'(?i)\{name f\d+\}', '{name %s}' % name, block)
        block = re.sub(r'(?i)\{order \d+\}', '{order %s}' % name[1:], block)
        added += '\n\t' + re.sub(r'(?i)\{MID \d+\}', '{MID %d}' % mark, block)
    changes.append((last.end, last.end, added))
    for start, stop, new in sorted(changes, reverse=True):
        text = text[:start] + new + text[stop:]
    parse(text)
    return text


def mission_places(plan, ends, points):
    """{mission: {name: place}}: the teams change their ends, the flags stay."""
    found = {}
    names = {team: sorted((k for k in points if k[0] == team), key=natural) for team in 'ab'}
    for mission, starts in (('high_command', plan['encounter_starts']),
                            ('high_command_a', {'a': ends['defended'], 'b': ends['attack']}),
                            ('high_command_b', {'b': ends['defended'], 'a': ends['attack']})):
        found[mission] = dict(plan['flags'])
        for team in 'ab':
            for name, p in zip(names[team], starts[team]):
                found[mission][name] = tuple(float(v) for v in p)
    return found


# ------------------------------------------------------------------------------------ the data file
def sketch(points):
    """The {point} lines: 0..1000 over the points' own rectangle, y upwards, as in atlas.set."""
    x = [p[0] for p in points.values()]
    y = [p[1] for p in points.values()]
    rows = []
    for name in sorted(points, key=natural):
        px, py = points[name]
        rows.append('\t\t{point "%s" %d %d}' % (name, round((px - min(x)) / max(1, max(x) - min(x)) * 1000),
                                                round((max(y) - py) / max(1, max(y) - min(y)) * 1000)))
    return rows


def entry(folder, title, seats, plan, points):
    """The {map} block. `points`: those of high_command_a."""
    quoted = lambda names: ' '.join('"%s"' % n for n in names)
    rows = ['\t{map "%s" "%s" %d' % (folder, title, seats), '\t\t{missions}', '\t\t{encounter %s}' % quoted(plan['encounter'])]
    rows += ['\t\t{edge "%s" "%s"}' % (team, plan['edges'][team]) for team in 'ab']
    rows += ['\t\t{hold "%s" %s}' % (team, quoted(plan['hold'])) for team in 'ab']
    for key in ('zone', 'start'):
        rows += ['\t\t{%s "%s" %d %d %d %d}' % (key, team, *plan[key]) for team in 'ab']
    return '\n'.join(rows + sketch(points)) + '}'


def atlas_sectors(mod):
    """{(road, sector): maps} of the two atlas files."""
    found = {}
    for atlas in ('atlas.set', 'atlas_pacific.set'):
        tree = load(os.path.join(mod, 'as64/resource/set/multiplayer/conquest', atlas))[1]
        for road in tree[0].blocks('road'):
            for sector in road.blocks('sector'):
                maps = [m for kind in ('places', 'large', 'more') for b in sector.blocks(kind) for m in b.words()]
                found[road[1], sector[1]] = list(dict.fromkeys(maps))
    return found
