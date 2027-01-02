#!/usr/bin/env python3
"""Makes the maps and missions of the Conquest mode High Command.

    python3 make_high_command_maps.py "../../robz realism mod 1.31.0" [map ...]

Every map has an end that is always defended. Written:
    as64/resource/map/multi/high_command/<map>/   all files of a map with new open ground, most of it at the attackers' end
    as64/resource/map/multi/<map>/                only the three missions, for normal maps that are long enough
    as64/resource/set/multiplayer/conquest/high_command.set   (only when all maps are made)
The original maps are only read. The same input gives the same files. Needs numpy.
How it works, and the numbers: high_command_maps.md. The check: check_high_command_maps.py.
"""
import math
import os
import re
import sys
import zlib

import numpy as np

import dds
from high_command_missions import (FLAT, LEAST_SHARE, METRE, SPAWN_SPACE, WIDE, Ground, atlas_sectors, entry, mission_places,
                                   mission_text, named_points, natural, plan_missions)
from high_command_plan import MAPS, SPAWN_LINE_GAP
from map_files import Grass, Net, Ply, string
from map_ground import drivable, slope_classes, under_faces
from map_text import load, parse

HERE = os.path.dirname(os.path.abspath(__file__))
OLD_MISSIONS = os.path.join(HERE, 'frontline_maps', 'a_frontlines')

SPAWN_OUT = 230 * METRE          # from the edge of the original playable area to the start points, the same at both ends
FOLDS = (1000, 2150, 3300)       # low ridges across the new ground, so far in front of the start points
FOLD_HEIGHT = 75                 # a little higher than a tank
FOLD_WIDTH = 270                 # the slopes have 13 degrees at most
BEHIND_SPAWN = 700               # from the start points to the end of the ground that units may enter
HAZE = 500                       # r_hazeBoundaryDistance: the border that fades out behind it
LANE = 620                       # half the width of a way through the old border strip

SEA = re.compile(r'^(water_sea|ocean|sky)')
# Textures that are no open ground.
HARSH = re.compile(r'road|asf|asphalt|grid001|cliff|rock|stone|bottom|brick|cobble|steep|\?|town|masonry|floorpav|plat')


def noise(seed, s, t, wave):
    """Smooth noise from -1 to 1 at the places s, t (world units); the same for the same seed."""
    table = np.random.default_rng(zlib.crc32(seed.encode())).uniform(-1, 1, (64, 64))
    u, v = np.asarray(s) / wave + 1000.0, np.asarray(t) / wave + 1000.0
    i, j = np.floor(u).astype(int), np.floor(v).astype(int)
    a, b = u - i, v - j
    a, b = a * a * (3 - 2 * a), b * b * (3 - 2 * b)
    at = lambda di, dj: table[(i + di) % 64, (j + dj) % 64]
    return (at(0, 0) * (1 - a) + at(1, 0) * a) * (1 - b) + (at(0, 1) * (1 - a) + at(1, 1) * a) * b


def smooth(values, width):
    """A moving mean over `width` entries along the first axis, applied twice."""
    width = max(1, int(width)) | 1
    kernel = np.ones(width) / width
    for _ in range(2):
        padded = np.pad(values, (width // 2, width // 2), mode='edge')
        values = np.convolve(padded, kernel, mode='valid')
    return values


def blur(field, width):
    """A box of `width` cells each way, applied twice."""
    half = width // 2
    for _ in range(2):
        for axis in (0, 1):
            total = np.cumsum(np.pad(field, [(half + 1, half) if a == axis else (0, 0) for a in (0, 1)], mode='edge'), axis=axis)
            total = np.moveaxis(total, axis, 0)
            field = np.moveaxis((total[2 * half + 1:] - total[:-2 * half - 1]) / (2 * half + 1), 0, axis)
    return field


def sample(field, columns, rows):
    """Bilinear, clamped: field[rows, columns] at fractional places."""
    columns = np.clip(columns, 0, field.shape[1] - 1.001)
    rows = np.clip(rows, 0, field.shape[0] - 1.001)
    x, y = columns.astype(int), rows.astype(int)
    a, b = columns - x, rows - y
    return ((field[y, x] * (1 - a) + field[y, x + 1] * a) * (1 - b)
            + (field[y + 1, x] * (1 - a) + field[y + 1, x + 1] * a) * b)


def envelope(field, fixed, along, across, lower):
    """The highest (or lowest) ground that keeps the slopes `along` and `across` from the fixed cells."""
    sign = -1.0 if lower else 1.0
    out = np.where(fixed, field * sign, np.inf)
    for i in range(1, len(out)):
        np.minimum(out[i], out[i - 1] + along * 10, out=out[i])
    for i in range(len(out) - 2, -1, -1):
        np.minimum(out[i], out[i + 1] + along * 10, out=out[i])
    for j in range(1, out.shape[1]):
        np.minimum(out[:, j], out[:, j - 1] + across * 10, out=out[:, j])
    for j in range(out.shape[1] - 2, -1, -1):
        np.minimum(out[:, j], out[:, j + 1] + across * 10, out=out[:, j])
    return out * sign


class End:
    """One end of a map: `sign` is -1 at the low end of the axis; all distances go outwards from the old edge."""

    def __init__(self, sign, team, edge, options):
        self.sign, self.team, self.edge = sign, team, edge
        self.options = options
        self.limit = edge                # the edge of the original playable area, set by the map
        self.back = 0                    # from the old edge to the start points

    def out(self, s):
        return (s - self.edge) * self.sign


class Map:
    def __init__(self, mod, name):
        self.name, self.plan = name, MAPS[name]
        self.is_normal = 'from' in self.plan
        self.source = os.path.join(mod, 'resource/map/multi', self.plan.get('from', 'a_frontlines/' + name))
        self.target = os.path.join(mod, 'as64/resource/map/multi/high_command', name)
        self.net = Net.read(self.bytes('map.net'))
        self.ply = Ply.read(self.bytes('map.ply'))
        self.text, tree = load(os.path.join(self.source, 'map'))
        self.tree = tree[0]
        self.mission_text, tree = load(os.path.join(self.source if self.is_normal else os.path.join(OLD_MISSIONS, name), 'battle_zones.mi'))
        self.points, self.renamed = points_of(tree[0])
        self.old_points = dict(self.points)
        starts = {team: [p for k, p in self.points.items() if k[0] == team] for team in 'ab'}
        middle = {team: np.mean(starts[team], 0) for team in 'ab'}
        self.axis = int(abs(middle['a'][1] - middle['b'][1]) > abs(middle['a'][0] - middle['b'][0]))
        self.log = []
        clip = self.tree.first('clips')[1]
        self.world = clip.first('world').numbers()
        self.pather = clip.first('pather').numbers()
        self.old_pather = list(self.pather)
        # what the old minimap shows; the game always lays it over the pather box and the haze round it
        self.old_picture = list(self.world) if self.plan.get('picture') == 'world' else \
            [self.pather[0] - HAZE, self.pather[1] - HAZE, self.pather[2] + HAZE, self.pather[3] + HAZE]
        water = clip.first('water')
        self.water = water.numbers()[0] if water else 0.0

        # the mesh: world places (y is mirrored in the file), the part of every face
        self.place = self.ply.field(0, 0, '<f4', 3).astype(np.float64) * [1, -1, 1]
        self.alpha = self.ply.raw[:, self.alpha_at()].astype(np.float64)
        self.part_of = np.repeat(np.arange(len(self.ply.parts)), [p.faces for p in self.ply.parts])
        corner = self.place[self.ply.triangles][:, :, :2]
        self.size = (corner.max(1) - corner.min(1)).max(1)
        steps, count = np.unique(self.size.round(), return_counts=True)
        self.step = float(steps[count > 0.05 * len(self.size)].max())
        if self.step == 176:
            self.step = 44.0
        self.layers = [self.textures(p) for p in self.ply.parts]

        low = 'a' if middle['a'][self.axis] < middle['b'][self.axis] else 'b'
        self.ends = []
        self.defended = self.plan.get('defended', 'b')
        for sign, team in ((-1, low), (1, 'b' if low == 'a' else 'a')):
            options = self.plan.get(team, {})
            limit = self.world[self.axis + (2 if sign > 0 else 0)]
            for point in starts[team]:
                limit = max(limit * sign, point[self.axis] * sign) * sign
            if 'edge' in options:
                limit = options['edge']
            self.ends.append(End(sign, team, self.edge_line(sign, limit), options))
        for end in self.ends:
            played = self.pather[self.axis + (2 if end.sign > 0 else 0)]
            end.limit = min(played * end.sign, end.options.get('edge', played) * end.sign) * end.sign
        # what the ground reaches over the whole length, new ground included
        lines = [self.place[self.line_vertices(end.edge), 1 - self.axis] for end in self.ends]
        across = -self.net.offset[1 - self.axis]
        width = (self.net.height, self.net.width)[self.axis] * 10
        self.full = [max(across, *(line[0] for line in lines)), min(across + width - 10, *(line[-1] for line in lines))]
        self.side = [max(self.world[1 - self.axis], self.full[0]), min(self.world[3 - self.axis], self.full[1])]

    def bytes(self, name):
        with open(os.path.join(self.source, name), 'rb') as file:
            return file.read()

    def alpha_at(self):
        """The byte of a vertex' colour that blends the two textures: 255 is the first one alone."""
        offsets = self.ply.parts[0].offsets
        return offsets.get((2, 0), offsets.get((10, 0)))[0] + 3

    # ---------------------------------------------------------------- materials
    def material_blocks(self):
        library = os.path.join(self.source, '.materials')
        if os.path.exists(library):
            text, tree = load(library)
            return {b[0].lower() + '.mtl': (text, b) for b in tree[0].blocks()}
        found = {}
        for name in os.listdir(self.source):
            if name.endswith('.mtl'):
                text, tree = load(os.path.join(self.source, name))
                found[name.lower()] = (text, tree[0])
        return found

    def textures(self, part):
        if part.kind == b'MESH':
            return tuple(name.lower() for name in part.names)
        text, block = self.material_blocks()[part.names[0].lower()]
        found = []
        for layer in block.blocks('layer'):
            diffuse = layer.first('diffuse')
            found.append(diffuse[1].lower() if diffuse and len(diffuse) > 1 else '?')
        return tuple(found)

    def new_part(self, first, second):
        """A part that blends two textures of the map for which it has no part yet."""
        part = type(self.ply.parts[0])()
        like = next(p for p, l in zip(self.ply.parts, self.layers) if first in l)
        for slot in like.__slots__:
            setattr(part, slot, getattr(like, slot))
        part.faces = part.first_vertex = part.vertices = 0
        if like.kind == b'MESH':
            part.names = [first, second]
            part.tail = string(first) + string(second)
        else:
            blocks = []
            for texture in (first, second):
                for index, layers in enumerate(self.layers):
                    if texture in layers:
                        text, block = self.made_blocks[self.ply.parts[index].names[0].lower()]
                        layer = block.blocks('layer')[layers.index(texture)]
                        blocks.append(text[layer.start:layer.end])
                        break
            title = 'mtl%d' % len(self.ply.parts)
            part.names = [title + '.mtl']
            part.tail = string(title + '.mtl')
            self.made_materials[title] = blocks
        self.ply.parts.append(part)
        self.layers.append((first, second))
        self.ply.order.insert(self.ply.order.index(b'BAS2'), part.kind)
        self.log.append('new material %s / %s' % (first.split('/')[-1], second.split('/')[-1]))
        return len(self.ply.parts) - 1

    # ---------------------------------------------------------------- the old edge
    def line_vertices(self, line):
        on = np.flatnonzero(np.abs(self.place[:, self.axis] - line) < 0.5)
        return on[np.argsort(self.place[on, 1 - self.axis])]

    def edge_line(self, sign, limit):
        """The outermost line of the mesh's grid, not beyond `limit`, that the ground reaches over the whole width."""
        ground = self.size < 10 * self.step
        along = self.place[self.ply.triangles][:, :, self.axis]
        low, high = along.min(1), along.max(1)
        across = self.place[self.ply.triangles][:, :, 1 - self.axis]
        wanted = (max(self.world[1 - self.axis], across.min()), min(self.world[3 - self.axis], across.max()))
        start = math.floor(limit * sign / self.step + 0.3) * self.step
        # the lines of a square grid, then those of a grid of equal triangles, which has other distances
        rows = np.unique((self.place[:, self.axis] * sign).round(1))
        lines = [start - back * self.step for back in range(60)] + list(rows[rows <= limit * sign + 0.3 * self.step][::-1][:400])
        # a map whose ground ends before its frame does: the part that units may enter is enough
        played = (self.pather[1 - self.axis] - 480, self.pather[3 - self.axis] + 480)
        for line, wanted in [(l, wanted) for l in lines] + [(l, played) for l in lines]:
            line = float(line) * sign
            if (ground & (low < line - 0.5) & (high > line + 0.5)).any():
                continue
            outer, inner = (high, low) if sign > 0 else (low, high)
            touching = np.flatnonzero(ground & (np.abs(outer - line) < 0.5) & (np.abs(inner - line) > 1))
            ends = []
            for face in touching:
                on = np.abs(along[face] - line) < 0.5
                if on.sum() == 2:
                    ends.append(sorted(across[face][on]))
            if not ends:
                continue
            ends = np.array(sorted(ends))
            gaps = ends[1:, 0] - ends[:-1, 1]
            if ends[0, 0] <= wanted[0] + 3 * self.step and ends[-1, 1] >= wanted[1] - 3 * self.step and (abs(gaps) < 1).all():
                return line
        raise ValueError('%s: no full line of ground near %d' % (self.name, limit))

    # ---------------------------------------------------------------- views: rows go outwards
    def view(self, field, end):
        turned = field.T if self.axis == 0 else field
        return turned if end.sign > 0 else turned[::-1]

    def row_places(self, end):
        """The world places of the rows of view(), and of its columns."""
        count = (self.net.width, self.net.height)
        rows = np.arange(count[self.axis]) * 10 - self.net.offset[self.axis]
        columns = np.arange(count[1 - self.axis]) * 10 - self.net.offset[1 - self.axis]
        return (rows if end.sign > 0 else rows[::-1]), columns

    def grow_net(self):
        net, lows, highs = self.net, [0, 0], [0, 0]
        size = (net.width, net.height)[self.axis]
        for end in self.ends:
            wall = end.edge + end.sign * (end.depth + 60)
            if end.sign < 0:
                lows[self.axis] = max(0, math.ceil((-net.offset[self.axis] - wall) / 10))
            else:
                highs[self.axis] = max(0, math.ceil((wall + net.offset[self.axis]) / 10) - size + 1)
        pad = ((lows[1], highs[1]), (lows[0], highs[0]))
        net.h, net.t, net.m = (np.pad(f, pad, mode='edge') for f in (net.h, net.t, net.m))
        net.height, net.width = net.h.shape
        net.offset = (net.offset[0] + 10 * lows[0], net.offset[1] + 10 * lows[1])

    # ---------------------------------------------------------------- where the start points go
    def entities(self):
        for block in self.tree.blocks('entity'):
            position = block.first('position')
            yield block, block[1].lower(), position.numbers() if position else None

    def choose_spawns(self, end):
        names = sorted((k for k in self.points if k[0] == end.team), key=lambda k: self.old_points[k][1 - self.axis])
        olds = [self.old_points[k][1 - self.axis] for k in names]
        most = max(sum(k[0] == team for k in self.points) for team in 'ab')
        if len(olds) < most:                       # one place for each start point of the side that has more of them
            olds = list(np.linspace(min(olds), max(olds) + 1, most))
        rows, columns = self.row_places(end)
        inner = [end.out(self.old_points[k][self.axis]) for k in names]
        end.inner = -min(1500, max(300, *(-i for i in inner), -end.out(self.pather[self.axis + (2 if end.sign > 0 else 0)])) + 100)
        if min(inner) < -1500:
            end.inner = min(0, end.out(self.pather[self.axis + (2 if end.sign > 0 else 0)])) - 300
        band = (end.out(rows) >= end.inner) & (end.out(rows) <= 0)
        bad = ~self.view(drivable(self.net, wet=False), end)[band]
        steep = self.view(slope_classes(self.net.h), end)[band] >= 3
        hard = np.zeros(len(columns))
        for block, name, p in self.entities():
            if p and end.inner <= end.out(p[self.axis]) <= 0 and not FLAT.match(name):
                hard[np.clip(np.searchsorted(columns, p[1 - self.axis]), 0, len(columns) - 1)] += 4 if WIDE.search(name) else 1
        total = np.concatenate([[0], np.cumsum(bad.mean(0) * 40 + steep.mean(0) * 15 + hard * 40)])
        limits = self.lateral
        half = SPAWN_SPACE[0] // 2
        spots = np.arange(limits[0] + half, limits[1] - half + 1, 25.0)
        first, last = np.searchsorted(columns, spots - 550), np.searchsorted(columns, spots + 550)
        price = total[last] - total[first]
        gap = min(SPAWN_LINE_GAP, (spots[-1] - spots[0]) / max(1, len(olds) - 1))
        if 'spawns' in end.options:
            chosen = sorted(end.options['spawns'])
        else:
            best, trace = np.zeros(len(spots)), []
            for index, old in enumerate(olds):
                cost = np.abs(spots - old) * 0.5 + price
                if index:
                    reachable = np.searchsorted(spots, spots - gap + 1, side='right') - 1
                    lowest = np.minimum.accumulate(best)
                    where = np.array([np.flatnonzero(best[:i + 1] == lowest[i])[-1] if i >= 0 else -1 for i in range(len(spots))])
                    trace.append(np.where(reachable >= 0, where[np.maximum(reachable, 0)], -1))
                    cost = cost + np.where(reachable >= 0, lowest[np.maximum(reachable, 0)], np.inf)
                best = cost
            at = int(best.argmin())
            chosen = [spots[at]]
            for back in reversed(trace):
                at = back[at]
                chosen.insert(0, spots[at])
        end.spawns = [float(t) for t in chosen]

    # ---------------------------------------------------------------- the ground
    def shape(self, end):
        """New heights and ground types from the ways through the old border strip to the new end."""
        net = self.net
        rows, columns = self.row_places(end)
        out = end.out(rows)
        view_h, view_t, view_m = (self.view(f, end) for f in (self.field, net.t, net.m))
        first = int(np.searchsorted(out, end.inner - 1))
        edge = int(np.searchsorted(out, 0.01))        # the first row beyond the edge
        area = view_h[first:].copy()
        inside = (columns >= self.side[0] - 5) & (columns <= self.side[1] + 5)
        left, right = np.flatnonzero(inside)[[0, -1]]
        fixed = np.ones(area.shape, dtype=bool)
        fixed[edge - first:] = False
        edge_profile = view_h[edge - 1].copy()
        edge_profile[:left], edge_profile[right + 1:] = edge_profile[left], edge_profile[right]

        # the ways: only where the old strip is steep, wet or closed
        flat = self.view(drivable(net, wet=False), end)[first:edge]
        gentle = self.view(slope_classes(net.h), end)[first:edge] < 3
        band = np.arange(left, right + 1)
        dry = view_h[max(0, edge - 120):edge, left:right + 1][
            np.isin(view_t[max(0, edge - 120):edge, left:right + 1], [n for n, k in net.types if k in ('ground', 'road')])]
        # keep out of the water, where the dry ground of this end lies above its level
        lowest = self.water + 14 if len(dry) and np.median(dry) > self.water else -1e9
        half = end.options.get('lane', LANE)
        lanes = []
        for t in sorted(end.options.get('ways', end.spawns)):
            near = np.abs(columns - t) <= half
            if (flat & gentle)[:, near].all():
                continue
            if lanes and t - half - lanes[-1][1] < 900:
                lanes[-1][1] = t + half
            else:
                lanes.append([t - half, t + half])
        end.lanes = lanes
        in_lane = np.zeros(len(columns), dtype=bool)
        for low, high in lanes:
            in_lane |= (columns >= low) & (columns <= high)
        in_lane &= inside
        fixed[1:edge - first][:, in_lane] = False
        s_grid, t_grid = np.meshgrid(rows[first:], columns, indexing='ij')
        distance = out[first:][:, None]
        waves = 7 * noise(self.name + end.team, s_grid, t_grid, 700) + 2.5 * noise(self.name + end.team + '2', s_grid, t_grid, 260)
        # far from the edge low swells of up to 2.5 m, so that the attackers have some cover on a deep end
        waves += (0 if 'flat' in end.options else 50) * noise(self.name + end.team + '3', s_grid, t_grid, 1500) * np.clip((distance - 500) / 1200, 0, 1)
        # folds across the new ground hide what starts behind them, and give cover on the way; everybody can drive over them
        fold = np.zeros(distance.shape)
        for index, before in enumerate(FOLDS):
            middle = end.back - before + 160 * noise('%s%s fold %d' % (self.name, end.team, index), t_grid, s_grid * 0, 900)
            high = FOLD_HEIGHT * (1 + 0.2 * noise('%s%s high %d' % (self.name, end.team, index), t_grid, s_grid * 0, 700))
            fold = np.maximum(fold, high * np.exp(-((distance - middle) / FOLD_WIDTH) ** 2) * np.clip((middle - 600) / 400, 0, 1))
        waves += fold * np.clip(distance / 300, 0, 1)
        known = area.copy()
        known[:, :left], known[:, right + 1:] = known[:, left:left + 1], known[:, right:right + 1]
        known[edge - first - 1] = edge_profile
        known[edge - first:] = edge_profile
        spots = sorted(end.spawns)
        away = np.maximum(0, np.min([np.abs(columns - t) for t in spots], axis=0) - half)
        # as little smoothing as makes the ways gentle; then one level from the inner end of a way, and at a cliff one even slope
        for width in (0, 9, 21, 41, 71, 'level', 'slope') if lanes else (0,):
            if width in ('level', 'slope'):
                old = known.copy()
                old[:, in_lane] = np.interp(columns[in_lane], spots, [np.median(area[:20][:, np.abs(columns - t) <= 300])
                                                                      for t in spots])
            else:
                old = blur(known, width) if width else known.copy()
            old = np.where(fixed, known, np.maximum(old, lowest))
            level = old[edge - first - 1]
            anchor = np.interp(columns, spots, [level[np.abs(columns - t) <= 300].mean() for t in spots])
            anchor = envelope(np.maximum(anchor, lowest)[None, :], np.ones((1, len(columns)), dtype=bool), 0, 0.15, False)[0]
            profile = np.clip(smooth(edge_profile, 41), anchor - 0.12 * away, anchor + 0.12 * away)
            profile = smooth(np.maximum(profile, lowest), 61)
            target = np.maximum(profile[None, :] + waves * np.clip(distance / 500, 0, 1), lowest - 4)
            target[:edge - first] = old[:edge - first]
            if width == 'slope':
                every = np.ones(target.shape, dtype=bool)
                even = (envelope(target, every, 0.3, 0.95, False) + envelope(target, every, 0.3, 0.95, True)) / 2
                target[:, in_lane] = even[:, in_lane]
            # beside the ways a high bank ends in a steep slope, so that the new ground is open soon behind it
            along = np.where((np.abs(edge_profile - profile) > 120) & ~in_lane, 0.95, 0.32)
            top = envelope(known, fixed, along, 0.95, False)
            bottom = envelope(known, fixed, along, 0.95, True)
            shaped = np.where(top >= bottom, np.clip(target, bottom, np.maximum(top, bottom)), (top + bottom) / 2)
            for _ in range(6):                         # round the creases
                soft = shaped.copy()
                soft[1:-1, 1:-1] = (shaped[1:-1, 1:-1] * 2 + shaped[:-2, 1:-1] + shaped[2:, 1:-1] + shaped[1:-1, :-2]
                                    + shaped[1:-1, 2:]) / 6
                shaped = np.where(fixed, known, soft)
            slope = slope_classes(shaped)
            steep = [(slope[:edge - first + 60][:, np.abs(columns - t) <= half - 150] >= 3).mean()
                     for t in end.options.get('ways', spots)] if lanes else [0]
            if max(steep) < (0.25 if width == 'level' else 0.004):
                break
        end.profile = (columns, profile)
        fixed[:, :left] |= np.arange(first, first + len(area))[:, None] < edge
        fixed[:, right + 1:] |= np.arange(first, first + len(area))[:, None] < edge
        view_h[first:] = np.where(fixed, area, shaped)

        ground = net.number(net.types, 'ground')
        near = view_t[max(0, edge - 120):edge, left:right + 1]
        soils = view_m[max(0, edge - 120):edge, left:right + 1][near == ground]
        soil = int(np.bincount(soils).argmax()) if len(soils) else net.number(net.materials, 'ground')
        names = dict(net.materials)
        if names[soil] in ('road', 'country_road', 'rock', 'bridge', 'shallow_water', 'water', 'ice', 'puddle', 'mud'):
            soil = net.number(net.materials, 'ground')
        beyond = np.arange(first, first + len(area)) >= edge
        view_t[first:][beyond], view_m[first:][beyond] = ground, soil
        lane = ~fixed & ~beyond[:, None]
        closed = lane & ~np.isin(view_t[first:], [n for n in (ground, net.number(net.types, 'road')) if n is not None])
        view_t[first:][closed], view_m[first:][closed] = ground, soil
        # what lies under the water level at the new edge stays water, and dries out where the ground rises
        wet = beyond[:, None] & (view_h[first:] < self.water - 1) & (lowest > -1e8)
        pool = next(n for n in (net.number(net.types, k) for k in ('water', 'shallow_water', 'deep_water', 'ground')) if n is not None)
        sea = next(n for n in (net.number(net.materials, k) for k in ('water', 'shallow_water', 'deep_water', 'ground')) if n is not None)
        view_t[first:][wet], view_m[first:][wet] = pool, sea
        self.log.append('%s end: edge %d, soil %s, ways graded at %s (width %s, steep %.3f)' % (
            end.team, end.edge, dict(net.materials)[soil], [tuple(map(int, l)) for l in lanes] or 'none', width, max(steep)))

    def at_cells(self, field, x, y):
        return sample(field, (x + self.net.offset[0]) / 10, (y + self.net.offset[1]) / 10)

    # ---------------------------------------------------------------- the mesh
    def ground_texture(self, end):
        """The part that covers the new ground: the most common open one near the edge."""
        middle = self.place[self.ply.triangles].mean(1)
        near = np.abs(end.out(middle[:, self.axis]) + 900) < 900
        area = np.bincount(self.part_of[near], weights=self.size[near] ** 2, minlength=len(self.layers))
        wanted = end.options.get('texture')
        order = np.argsort(-area)
        for index in order:
            layers = self.layers[index]
            if wanted:
                if wanted in '/'.join(l.split('/')[-1] for l in layers):
                    break
            elif area[index] and not any(HARSH.search(l.split('/')[-1]) for l in layers):
                break
        else:
            index = order[0]
        used = np.unique(self.ply.triangles[near & (self.part_of == index)])
        if not len(used):
            used = np.unique(self.ply.triangles[self.part_of == index])
        blend = self.alpha[used]
        main = 0 if blend.mean() >= 127 else 1
        if 'main' in end.options:
            main = [l.split('/')[-1] for l in self.layers[index]].index(end.options['main'])
        weight = self.alpha[self.ply.triangles].mean(1) if main == 0 else 255 - self.alpha[self.ply.triangles].mean(1)
        has = np.array([self.layers[index][main] in l and l.index(self.layers[index][main]) == main for l in self.layers])
        end.samples = middle[has[self.part_of] & (weight > 200)]
        share = np.clip(np.mean(blend) / 255 if main == 0 else 1 - np.mean(blend) / 255, 0.6, 1.0)
        self.log.append('%s ground: %s, mostly %s (%.2f)' % (
            end.team, ' / '.join(l.split('/')[-1] for l in self.layers[index]), self.layers[index][main].split('/')[-1], share))
        return int(index), main, float(share)

    def bridge(self, start, wanted):
        """From a part without the wanted texture: (its layer to fade to, the part that has both)."""
        for layer, name in enumerate(self.layers[start]):
            for index, layers in enumerate(self.layers):
                if name in layers and wanted in layers and name != wanted:
                    return layer, index
        layer = next((i for i, n in enumerate(self.layers[start]) if n != '?'), 0)
        return layer, self.new_part(self.layers[start][layer], wanted)

    def build_mesh(self):
        triangles, parts = [], []
        middle = self.place[self.ply.triangles].mean(1)[:, self.axis]
        keep = np.ones(len(middle), dtype=bool)
        for end in self.ends:
            keep &= end.out(middle) < 0
        # vertices in the ways take the new heights
        changed = np.zeros(len(self.place), dtype=bool)
        for end in self.ends:
            out = end.out(self.place[:, self.axis])
            band = (out > end.inner) & (out <= 0.5)
            new = self.at_cells(self.field, self.place[band, 0], self.place[band, 1])
            old = self.at_cells(self.old_field, self.place[band, 0], self.place[band, 1])
            moved = np.abs(new - old) > 0.6
            where = np.flatnonzero(band)[moved]
            self.place[where, 2] = new[moved]
            changed[where] = True
            changed[np.flatnonzero(np.abs(out) < 0.5)] = True
        places, blends = [self.place], [self.alpha]
        total = len(self.place)
        for end in self.ends:
            new_places, new_blends, new_faces, new_parts = self.strip(end, total)
            places.append(new_places)
            blends.append(new_blends)
            triangles.append(new_faces)
            parts.append(new_parts)
            total += len(new_places)
        place, blend = np.concatenate(places), np.concatenate(blends)
        faces = np.concatenate([self.ply.triangles[keep]] + triangles)
        part = np.concatenate([self.part_of[keep]] + parts)
        fresh = np.concatenate([changed, np.ones(total - len(self.place), dtype=bool)])

        # map.net shows the mesh: the cells under new or moved faces take the heights of these faces
        touched = faces[fresh[faces].any(1)]
        columns, rows, heights = under_faces(place[touched] + [self.net.offset[0], self.net.offset[1], 0], self.net.width, self.net.height)
        self.field[rows, columns] = heights

        # drop the vertices that no face uses, put the faces in the order of the parts
        order = np.argsort(part, kind='stable')
        faces, part = faces[order], part[order]
        used = np.zeros(total, dtype=bool)
        used[faces.ravel()] = True
        number = np.cumsum(used) - 1
        faces = number[faces]
        raw = np.zeros((total, self.ply.raw.shape[1]), dtype=np.uint8)
        raw[:len(self.ply.raw)] = self.ply.raw
        offsets = self.ply.parts[0].offsets
        normal_at = offsets.get((1, 0), offsets.get((3, 0)))[0]
        uv_at = offsets.get((3, 0) if (1, 0) in offsets else (5, 0))[0]

        def put(rows, at, values, form):
            data = np.ascontiguousarray(values.astype(form))
            raw[np.ix_(rows, np.arange(at, at + data.dtype.itemsize * values.shape[1]))] = \
                data.view(np.uint8).reshape(len(rows), -1)

        rows = np.flatnonzero(fresh)
        put(rows, 0, place[rows] * [1, -1, 1], '<f4')
        x, y, wide = place[rows, 0], place[rows, 1], self.step
        slope_x = (self.at_cells(self.field, x + wide, y) - self.at_cells(self.field, x - wide, y)) / (2 * wide)
        slope_y = (self.at_cells(self.field, x, y + wide) - self.at_cells(self.field, x, y - wide)) / (2 * wide)
        normal = np.stack([-slope_x, slope_y, np.ones(len(rows))], 1)
        put(rows, normal_at, normal / np.linalg.norm(normal, axis=1, keepdims=True), '<f4')
        added = np.arange(len(self.place), total)
        put(added, uv_at, np.stack([place[added, 0] / 300, place[added, 1] / 300], 1), '<f4')
        raw[len(self.place):, self.alpha_at() - 3:self.alpha_at()] = 127
        raw[len(self.place):, self.alpha_at()] = np.clip(np.rint(blend[len(self.place):]), 0, 255)
        self.ply.raw = raw[used]
        self.ply.triangles = faces
        count = np.bincount(part, minlength=len(self.ply.parts))
        first = 0
        for p, n in zip(self.ply.parts, count):
            p.first, p.faces = first, int(n)
            first += int(n)
        # A part without faces would stay an empty draw: take it out, as the editor does.
        kept = [p for p in self.ply.parts if p.faces]
        self.ply.order = [t for t in self.ply.order if t not in (b'SUBM', b'MESH')]
        at = self.ply.order.index(b'BAS2')
        self.ply.order[at:at] = [p.kind for p in kept]
        self.ply.parts = kept
        points = place[used] * [1, -1, 1]
        self.ply.bounds = np.concatenate([points.min(0), points.max(0)])

    def strip(self, end, base):
        """Vertices, blends, faces and parts of the new ground at one end; vertex numbers start at `base`."""
        step, count = self.step, end.rows
        on = self.line_vertices(end.edge)
        middle = self.place[self.ply.triangles].mean(1)[:, self.axis]
        inner = np.flatnonzero((end.out(middle) < 0) & (end.out(middle) > -self.size) & (self.size < 10 * step))
        edges = {}
        lookup = set(on.tolist())
        for face in inner:
            ends = [v for v in self.ply.triangles[face].tolist() if v in lookup]
            if len(ends) == 2:
                ends.sort(key=lambda v: self.place[v, 1 - self.axis])
                edges[ends[0]] = (ends[1], int(self.part_of[face]))
        chain, segment_part = [], []
        vertex = min(edges, key=lambda v: self.place[v, 1 - self.axis])
        while vertex in edges:
            chain.append(vertex)
            vertex, p = edges[vertex]
            segment_part.append(p)
        chain.append(vertex)
        t_chain = self.place[chain, 1 - self.axis]
        if t_chain[0] > self.side[0] + 1 or t_chain[-1] < self.side[1] - 1:
            raise ValueError('the old edge at %d ends too early: %d to %d' % (end.edge, t_chain[0], t_chain[-1]))
        lines = np.arange(math.ceil(t_chain[0] / step - 0.01), math.floor(t_chain[-1] / step + 0.01) + 1) * step
        lines[0], lines[-1] = t_chain[0], t_chain[-1]

        cover, main, share = self.ground_texture(end)
        wanted = self.layers[cover][main]
        fade = max(4, int(round(320 / step)))
        half = fade // 2
        table, places, blends, faces, parts = {}, [], [], [], []
        chain_blend = np.interp(lines, t_chain, self.alpha[chain])

        def pure(part, texture):
            return 255.0 if self.layers[part][0] == texture else 0.0

        def corner(r, c, blend):
            key = (r, c, int(round(blend)))
            if key not in table:
                table[key] = base + len(places)
                s = end.edge + end.sign * r * step
                places.append((s, lines[c]) if self.axis == 0 else (lines[c], s))
                blends.append(blend)
            return table[key]

        def cover_blend(r, c):
            s = end.edge + end.sign * r * step
            ragged = 0.5 + 0.5 * noise(self.name + 'tex', s, lines[c], 330) + 0.35 * noise(self.name + 'fine', s, lines[c], 120)
            other = np.clip((1 - share) * 2.0 * np.clip(ragged, 0, 1.2), 0, 0.7) * np.clip((r - fade) / fade, 0, 1)
            return 255 * (1 - other) if main == 0 else 255 * other

        ways = {}

        def way(t):
            """How the old part at `t` of the edge fades: (part, second part or None, the texture between them)."""
            p = segment_part[int(np.clip(np.searchsorted(t_chain, t) - 1, 0, len(segment_part) - 1))]
            if p not in ways:
                if wanted in self.layers[p]:
                    ways[p] = p, None, None
                else:
                    layer, joint = self.bridge(p, wanted)
                    ways[p] = p, joint, self.layers[p][layer]
            return ways[p]

        def blend(old, row, column):
            p, joint, between = old
            if row >= fade:
                return float(cover_blend(row, column))
            wobble = 1 + 0.35 * float(noise(self.name + 'edge', lines[column], end.sign * 500.0, 180))
            stop = half if joint is not None else fade
            if row <= stop:
                k = min(1, row / stop * wobble) if row < stop else 1
                return chain_blend[column] * (1 - k) + pure(p, between if joint is not None else wanted) * k
            k = min(1, (row - half) / (fade - half) * wobble)
            return pure(joint, between) * (1 - k) + pure(joint, wanted) * k

        # the first row joins the old edge's vertices, closer or wider than the grid, to the grid
        i = j = 0
        while i < len(chain) - 1 or j < len(lines) - 1:
            old_next = t_chain[i + 1] if i < len(chain) - 1 else np.inf
            new_next = lines[j + 1] if j < len(lines) - 1 else np.inf
            if old_next <= new_next + 0.01:
                old = way((t_chain[i] + t_chain[i + 1]) / 2)
                faces.append((chain[i], chain[i + 1], corner(1, j, blend(old, 1, j))))
                i += 1
            else:
                old = way((lines[j] + lines[j + 1]) / 2)
                faces.append((chain[i], corner(1, j + 1, blend(old, 1, j + 1)), corner(1, j, blend(old, 1, j))))
                j += 1
            parts.append(old[0])
        for c in range(len(lines) - 1):
            old = way((lines[c] + lines[c + 1]) / 2)
            for r in range(1, count):
                # at the row where the second part takes over its own blend counts, not the first one's
                def value(row, column):
                    if old[1] is not None and row == half and r >= half:
                        return pure(old[1], old[2])
                    if row == fade and r >= fade:
                        return pure(cover, wanted)
                    if row == fade:
                        return pure(old[0] if old[1] is None else old[1], wanted)
                    return blend(old, row, column)

                part = cover if r >= fade else old[0] if old[1] is None or r < half else old[1]
                near = [corner(r, c, value(r, c)), corner(r, c + 1, value(r, c + 1))]
                far = [corner(r + 1, c, value(r + 1, c)), corner(r + 1, c + 1, value(r + 1, c + 1))]
                if (r + c) & 1:
                    faces += [(near[0], near[1], far[0]), (near[1], far[1], far[0])]
                else:
                    faces += [(near[0], near[1], far[1]), (near[0], far[1], far[0])]
                parts += [part, part]
        places = np.array(places)
        heights = self.at_cells(self.field, places[:, 0], places[:, 1])
        places = np.column_stack([places, heights])
        faces = np.array(faces, dtype=np.int64)
        # the same winding as the old faces: clockwise in the file's plane
        everything = np.concatenate([self.place, np.zeros((base - len(self.place), 3)), places])[:, :2] * [1, -1]
        a, b, c = (everything[faces[:, i]] for i in range(3))
        turn = (b[:, 0] - a[:, 0]) * (c[:, 1] - a[:, 1]) - (b[:, 1] - a[:, 1]) * (c[:, 0] - a[:, 0])
        assert (np.abs(turn) > 1).all()
        faces[turn > 0] = faces[turn > 0][:, ::-1]
        return places, np.array(blends), faces, np.array(parts)

    # ---------------------------------------------------------------- the map's text
    def floods(self, p):
        """A piece of the sea would lie over dry new ground."""
        x, y = (a.ravel() for a in np.meshgrid(np.arange(-1000, 1001, 100.0) + p[0], np.arange(-1000, 1001, 100.0) + p[1]))
        s = x if self.axis == 0 else y
        columns, rows = ((x + self.net.offset[0]) // 10).astype(int), ((y + self.net.offset[1]) // 10).astype(int)
        fits = (columns >= 0) & (rows >= 0) & (columns < self.net.width) & (rows < self.net.height)
        fits &= np.any([(e.out(s) > 100) & (e.out(s) < e.depth) for e in self.ends], axis=0)
        cells = rows[fits], columns[fits]
        dry = self.net.t[cells] == self.net.number(self.net.types, 'ground')
        return bool(dry.any() and (self.field[cells][dry] < p[2]).mean() > 0.02) if len(p) > 2 else False

    def make_text(self):
        for end in self.ends:
            end.cleared = [(t - LANE + 40, t + LANE - 40) for t in end.options.get('ways', end.spawns)] + end.lanes
        gone, cut = set(), []
        removed, cleared = 0, 0
        for block, name, p in self.entities():
            if not p:
                continue
            s, t = p[self.axis], p[1 - self.axis]
            for end in self.ends:
                out = end.out(s)
                margin = 260 if WIDE.search(name) else 60 if not FLAT.match(name) else 0
                if -margin < out < end.depth + 300 and self.side[0] - 300 < t < self.side[1] + 300:
                    if (SEA.match(name) and not self.floods(p)) or (not SEA.match(name) and name.startswith('water') and out < 700):
                        continue
                    removed += 1
                elif end.inner <= out <= 0 and not FLAT.match(name) and \
                        any(low - margin < t < high + margin for low, high in end.cleared):
                    cleared += 1
                else:
                    continue
                gone.add(block[2].lower())
                cut.append(block)
                break
        links = [(b, b[1].lower(), b[2][0].lower()) for b in self.tree.blocks('link') if len(b) > 2]
        growing = True
        while growing:                                 # what hangs on a removed thing goes with it
            children = {child for _, child, host in links if host in gone} - gone
            gone |= children
            growing = bool(children)
        known = {b.start for b in cut}
        for block in self.tree.blocks('entity'):
            if block.start not in known and len(block) > 2 and block[2].lower() in gone:
                cut.append(block)
        cut += [b for b, child, host in links if child in gone or host in gone]
        for kind in ('slicer', 'inventory'):
            cut += [b for b in self.tree.blocks(kind) if b[1].lower() in gone]
        self.log.append('entities: %d on the new ground and %d in the ways removed' % (removed, cleared))

        clips = self.tree.first('clips')
        cut.append(clips)
        text, out, at = self.text, [], 0
        for block in sorted(cut, key=lambda b: b.start):
            start = block.start
            while text[start - 1] in ' \t':
                start -= 1
            stop = block.end + (text[block.end:block.end + 1] == '\n')
            out.append(text[at:start])
            if block is clips:
                out.append(self.make_clips())
            at = stop
        out.append(text[at:])
        return ''.join(out)

    def make_clips(self):
        old = self.tree.first('clips')[1]
        camera = [self.pather[0] + 60, self.pather[1] + 60, self.pather[2] - 60, self.pather[3] - 60]
        rows = ['\t{Clips', '\t\t{"[auto]"']
        for name, box in (('world', self.world), ('camera', camera), ('pather', self.pather)):
            rows.append('\t\t\t{%s %s}' % (name, ' '.join('%g' % round(v, 2) for v in box)))
        for block in old.blocks():
            if block.name() not in ('world', 'camera', 'pather'):
                rows.append('\t\t\t' + self.text[block.start:block.end])
        return '\n'.join(rows + ['\t\t}', '\t}', ''])

    # ---------------------------------------------------------------- the start points, flags and zones of the three missions
    def plan_battles(self):
        attack = next(end for end in self.ends if end.team != self.defended)
        defended = next(end for end in self.ends if end.team == self.defended)
        ground = Ground(self.net, self.pather, self.axis, self.tree.blocks('entity'))
        ends = {key: [self.point(end.edge + end.sign * end.back, t) for t in end.spawns] for key, end in (('defended', defended), ('attack', attack))}
        ground.start_from(ends['attack'][0])
        flags = {k: p for k, p in self.points.items() if k[0] == 'f'}
        for name in sorted(flags, key=natural):
            if not ground.near_reached(flags[name]):
                p = flags[name]
                flags[name] = ground.find_flag(p[self.axis], p[1 - self.axis], 400)
                self.log.append('%s moved from %s to %s' % (name, p, flags[name]))
                if flags[name] is None:
                    del flags[name]
        starts = {defended.team: ends['defended'], attack.team: ends['attack']}
        plan, fault = plan_missions(ground, ends, (defended.limit, attack.limit), starts, flags, other_flags(self.source), self.plan['seats'])
        if fault or plan['line'].share < LEAST_SHARE:
            raise ValueError('%s: %s' % (self.name, fault or 'the zone is too small'))
        self.battle_plan = plan
        self.missions = mission_places(plan, ends, self.points)
        self.log.append(describe(plan, self.defended))

    def mission_files(self):
        entities = self.tree.blocks('entity')
        numbers = {int(block[2], 16) for block in entities}
        marks = {int(block.first('mid')[1]) for block in entities if block.first('mid')}
        texts = {mission: mission_text(self.mission_text, places, self.battle_plan['new'], numbers, marks, self.axis, self.renamed)
                 for mission, places in self.missions.items()}
        self.missions = {mission: points_of(parse(text)[0])[0] for mission, text in texts.items()}
        return {mission + '.mi': text.encode('latin-1') for mission, text in texts.items()}

    def point(self, s, t):
        return (float(round(s)), float(round(t))) if self.axis == 0 else (float(round(t)), float(round(s)))

    # ---------------------------------------------------------------- grass and pictures
    def make_grass(self):
        path = os.path.join(self.source, 'map.grs')
        if not os.path.exists(path):
            return None
        grass = Grass.read(self.bytes('map.grs'))
        size = grass.size
        lo = [min(grass.rect[i], math.floor(self.world[i] / size)) for i in (0, 1)]
        hi = [max(grass.rect[i + 2], math.ceil(self.world[i + 2] / size)) for i in (0, 1)]
        cells = np.zeros((hi[1] - lo[1], hi[0] - lo[0]), dtype=np.uint32)
        y, x = grass.rect[1] - lo[1], grass.rect[0] - lo[0]
        cells[y:y + grass.cells.shape[0], x:x + grass.cells.shape[1]] = grass.cells
        for end in self.ends:
            view = cells.T if self.axis == 0 else cells
            place = (np.arange(view.shape[0]) + lo[self.axis] + 0.5) * size
            if end.sign < 0:
                view, place = view[::-1], place[::-1]
            out = end.out(place)
            first = int(np.searchsorted(out, 0))
            for i in range(first, len(out)):           # the grass inside the edge, mirrored
                mirror = 2 * first - 1 - i
                view[i] = view[mirror] if out[i] < end.depth and mirror >= 0 else 0
            across = (np.arange(view.shape[1]) + lo[1 - self.axis] + 0.5) * size
            view[first:, (across < self.side[0]) | (across > self.side[1])] = 0
        grass.cells = cells
        grass.rect = (lo[0], lo[1], hi[0], hi[1])
        return grass.write()

    def make_minimap(self):
        """The game lays the picture over the pather box and 500 units round it; so was the old one."""
        picture = dds.read(self.bytes('minimap.dds')).astype(np.float32)
        height, width = picture.shape[:2]
        old = self.old_picture
        new = [self.pather[0] - HAZE, self.pather[1] - HAZE, self.pather[2] + HAZE, self.pather[3] + HAZE]
        scale = min(width / (old[2] - old[0]), 2048 / max(new[2] - new[0], new[3] - new[1]))
        size = [max(4, int(round((new[i + 2] - new[i]) * scale / 4)) * 4) for i in (0, 1)]
        xs = new[0] + (np.arange(size[0]) + 0.5) / size[0] * (new[2] - new[0])
        ys = new[1] + (np.arange(size[1]) + 0.5) / size[1] * (new[3] - new[1])
        fine = dds.resize(picture.astype(np.uint8), max(1, round((old[2] - old[0]) / (new[2] - new[0]) * size[0])),
                          max(1, round((old[3] - old[1]) / (new[3] - new[1]) * size[1]))).astype(np.float32)
        fh, fw = fine.shape[:2]
        column = (xs - old[0]) / (old[2] - old[0]) * fw - 0.5
        row = (ys - old[1]) / (old[3] - old[1]) * fh - 0.5
        cc, rr = np.meshgrid(column, row)
        out = np.stack([sample(fine[:, :, i], cc, rr) for i in range(3)], -1)
        x_grid, y_grid = np.meshgrid(xs, ys)
        s_grid, t_grid = (x_grid, y_grid) if self.axis == 0 else (y_grid, x_grid)
        # light from the slope, as the old pictures have it
        light = self.at_cells(self.field, x_grid - 15, y_grid - 15) - self.at_cells(self.field, x_grid + 15, y_grid + 15)
        clean = out
        for end in self.ends:
            d = end.out(s_grid)
            pixels = self.tones(end, clean, new)
            grey = pixels.mean(1)
            low, high = np.percentile(grey, (35, 75))
            tone = pixels[(grey >= low) & (grey <= high)].mean(0)
            grain = np.random.default_rng(zlib.crc32((self.name + end.team).encode())).normal(0, 1, d.shape)
            shade = 1 + 0.03 * noise(self.name + 'tex', s_grid, t_grid, 330) + 0.05 * noise(self.name + 'far', s_grid, t_grid, 1300) \
                + 0.02 * grain - 0.004 * light
            new_ground = tone[None, None, :] * np.clip(shade, 0.5, 1.5)[:, :, None]
            # the old picture ends in the haze of the old border: the new ground begins a little inside
            outer = min(50, end.out(self.old_picture[self.axis + (2 if end.sign > 0 else 0)]))
            line = min(-120, outer - 170 - self.plan.get('frame', 0)) + 90 * noise(self.name + end.team + 'line', s_grid * 0 + end.sign * 77, t_grid, 240)
            k = np.clip((d - line) / 160, 0, 1)[:, :, None]
            out = out * (1 - k) + new_ground * k
        return np.clip(np.rint(out), 0, 255).astype(np.uint8)

    def tones(self, end, picture, box):
        """The picture where the old ground has the texture of the new one: the nearest 1,500 places."""
        place = end.samples
        inside = (end.out(place[:, self.axis]) < -350) & (place[:, 1 - self.axis] > self.side[0] + 300) \
            & (place[:, 1 - self.axis] < self.side[1] - 300)
        place = place[inside]
        place = place[np.argsort(-end.out(place[:, self.axis]))][:1500]
        column = ((place[:, 0] - box[0]) / (box[2] - box[0]) * picture.shape[1]).astype(int)
        row = ((place[:, 1] - box[1]) / (box[3] - box[1]) * picture.shape[0]).astype(int)
        fits = (column >= 0) & (row >= 0) & (column < picture.shape[1]) & (row < picture.shape[0])
        return picture[row[fits], column[fits]]

    # ---------------------------------------------------------------- all of it
    def set_depths(self):
        """Both ends have the same way from the original playable area to the start points."""
        for end in self.ends:
            end.back = max(500, 10 * round((end.sign * (end.limit - end.edge) + SPAWN_OUT) / 10))

    def make(self):
        self.field = None
        self.set_depths()
        for end in self.ends:
            end.rows = math.ceil((end.back + BEHIND_SPAWN + HAZE) / self.step)
            end.depth = end.rows * self.step
        lateral = [max(self.pather[1 - self.axis], self.side[0] + 480), min(self.pather[3 - self.axis], self.side[1] - 480)]
        if self.pather[1 - self.axis] <= self.world[1 - self.axis] + 1:     # a map without a border of its own
            lateral = [max(self.pather[1 - self.axis], self.full[0] + 480), min(self.pather[3 - self.axis], self.full[1] - 480)]
            self.side = [max(self.full[0], lateral[0] - HAZE), min(self.full[1], lateral[1] + HAZE)]
        self.lateral = lateral
        self.grow_net()
        self.old_field = self.net.h.astype(np.float64)
        for end in self.ends:
            self.choose_spawns(end)
        self.field = self.old_field.copy()
        for end in self.ends:
            self.shape(end)
        for end in self.ends:
            axis = self.axis + (2 if end.sign > 0 else 0)
            self.world[axis] = end.edge + end.sign * end.depth
            self.pather[axis] = self.world[axis] - end.sign * HAZE
        for i, sign in ((1 - self.axis, 1), (3 - self.axis, -1)):
            self.world[i] = self.side[0 if sign > 0 else 1]
            self.pather[i] = lateral[0 if sign > 0 else 1]
        self.made_blocks = self.material_blocks() if self.ply.parts[0].kind == b'SUBM' else {}
        self.made_materials = {}
        self.build_mesh()
        self.net.h = np.clip(np.rint(self.field), -32768, 32767).astype('<i2')
        text = self.make_text()
        self.tree = parse(text)[0]
        self.plan_battles()
        files = {'map': text.encode('latin-1'), **self.mission_files(),
                 'map.net': self.net.write(), 'map.ply': self.ply.write(), 'map.info': self.bytes('map.info')}
        grass = self.make_grass()
        if grass:
            files['map.grs'] = grass
        picture = self.make_minimap()
        files['minimap.dds'] = dds.write(picture)
        half = [max(1, side // 8) * 4 for side in picture.shape[:2]]
        files['preview.dds'] = dds.write(dds.resize(picture, half[1], half[0]))
        self.write_materials(files)
        os.makedirs(self.target, exist_ok=True)
        for name in os.listdir(self.target):
            if name not in files:
                os.remove(os.path.join(self.target, name))
        for name, data in files.items():
            with open(os.path.join(self.target, name), 'wb') as file:
                file.write(data)

    def write_materials(self, files):
        if self.ply.parts[0].kind != b'SUBM':
            return
        library = os.path.join(self.source, '.materials')
        if os.path.exists(library):
            text = self.bytes('.materials').decode('latin-1')
            stop = parse(text)[0].end - 1
            new = ''.join('\t{"%s"\n\t\t%s\n\t\t%s\n\t}\n' % (title, *blocks) for title, blocks in self.made_materials.items())
            files['.materials'] = (text[:stop] + new + text[stop:]).encode('latin-1')
            return
        used = {p.names[0].lower() for p in self.ply.parts}
        for name in os.listdir(self.source):
            if name.lower() in used:
                files[name] = self.bytes(name)
        for title, blocks in self.made_materials.items():
            files[title + '.mtl'] = ('{material\n\t%s\n\t%s\n}\n' % tuple(blocks)).encode('latin-1')

    def entry(self):
        return entry('high_command/' + self.name, self.plan['title'], self.plan['seats'], self.battle_plan, self.missions['high_command_a'])


# ------------------------------------------------------------------------------------ normal maps
def points_of(tree):
    """The start points and flags by name, and {place in the list: new name} where two flags have one name."""
    points, renamed = {}, {}
    found = named_points(tree)
    names = {name for name, _ in found}
    for index, (name, entity) in enumerate(found):
        if name in points:
            name = next('f%d' % i for i in range(1, 99) if 'f%d' % i not in names)
            names.add(name)
            renamed[index] = name
        points[name] = tuple(entity.first('position').numbers()[:2])
    return points, renamed


def other_flags(folder):
    """Places of flags in the other missions of a map: its maker knew that they are good ones."""
    found = []
    for name in ('frontline.mi', 'combat.mi', 'captureflag.mi'):
        path = os.path.join(folder, name)
        if not os.path.exists(path):
            continue
        for entity in load(path)[1][0].blocks('entity'):
            extender = entity.first('extender')
            title = extender.first('name') if extender and len(extender) > 1 and extender[1] == 'map_point' else None
            if title and re.match(r'f\d', title[1]) and entity.first('position'):
                found.append(tuple(float(round(v)) for v in entity.first('position').numbers()[:2]))
    return list(dict.fromkeys(found))


def describe(plan, defended):
    line = plan['line']
    return 'defended end %s, way %d m, zone %d%%, hold %s at %s, encounter %s (one way is %.0f%% longer), edges %s, new flags %s' % (
        defended, line.length / METRE, 100 * line.share, ' '.join(plan['hold']),
        ' '.join('%d%%' % (100 * plan['share'](plan['flags'][f])) for f in plan['hold']), ' '.join(plan['encounter']), 100 * plan['uneven'],
        ' '.join(plan['edges'][k] for k in 'ab'), ' '.join(plan['new']) or 'none')


def make_one(job):
    mod, name = job
    try:
        made = Map(mod, name)
        made.make()
    except Exception as error:                      # the others are made all the same
        return name, None, ['FAILED: %r' % error]
    return name, made.entry(), made.log


HEAD = """; Conquest, mode High Command: its maps, by road and sector. Read by AS64 only.
; Made by tests/conquest/make_high_command_maps.py from tests/conquest/high_command_plan.py: change them there.
; {sector road sector maps...}  An operation needs 3 or 5 different maps of a sector with enough seats.
; {map folder title seats}      missions: the map has high_command.mi (the Encounter), high_command_a.mi (team a defends) and
; high_command_b.mi. The defender always has the end of the map that is built for the defence. encounter: the middle flags of
; battle 1. edge: in battle 1, the flag of that team at its own edge of the original map. hold: the side that defends, its last
; position at the edge of the original map, the outpost nearest to the attackers, the next one. zone: where the defender deploys,
; most of the map. start: where the attacker starts. World units, 20 are a metre.
; point: the sketch of high_command_a, 0 to 1000 from the left and from the top.
"""


def main():
    mod, names = os.path.abspath(sys.argv[1]), sys.argv[2:]
    from multiprocessing import Pool
    with Pool(int(os.environ.get('MAP_JOBS', 2))) as pool:
        made = pool.map(make_one, [(mod, name) for name in MAPS if not names or name in names], chunksize=1)
    for name, _, log in made:
        print(name + '\n    ' + '\n    '.join(log))
    write_list(mod, {'high_command/' + name: text for name, text, _ in made if text})
    failed = [name for name, text, _ in made if not text]
    if failed:
        sys.exit('not made: ' + ' '.join(failed))


def write_list(mod, made):
    """The data file: the new entries, and the old ones of the maps that were not made now."""
    path = os.path.join(mod, 'as64/resource/set/multiplayer/conquest/high_command.set')
    entries = {}
    if os.path.exists(path):
        text, tree = load(path)
        entries = {block[1]: '\t' + text[block.start:block.end] for block in tree[0].blocks('map')}
    entries.update(made)
    names = ['high_command/' + name for name in MAPS]
    entries = {name: entries[name] for name in names if name in entries}
    sectors, used = [], set()
    for (road, sector), maps in atlas_sectors(mod).items():
        maps = [name.lower() for name in maps]
        chosen = [name for name, plan in zip(names, MAPS.values())
                  if name in entries and (sector in plan.get('sectors', ()) or plan.get('from', '').lower() in maps)]
        used |= set(chosen)
        sectors.append('\t{sector "%s" "%s" %s}' % (road, sector, ' '.join('"%s"' % m for m in chosen)))
    with open(path, 'w', encoding='utf-8', newline='\n') as file:
        file.write(HEAD + '{high_command\n' + '\n'.join(sectors) + '\n\n' + '\n\n'.join(entries.values()) + '\n}\n')
    print('high_command.set: %d maps in %d sectors' % (len(entries), len(sectors)))
    if set(entries) - used:
        print('in no sector: ' + ', '.join(sorted(set(entries) - used)))


if __name__ == '__main__':
    main()
