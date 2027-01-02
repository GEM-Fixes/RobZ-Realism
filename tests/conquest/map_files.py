"""Readers and writers for the terrain files of a map: map.ply, map.net and map.grs.

The formats follow the engine's own code: eBigMesh / eMultiMesh / eMeshPart (map.ply), eHeightMap
(map.net) and Scene::Grass::eManager (map.grs). A file that is read and written without a change is
the same, byte for byte.
"""
import struct

import numpy as np

CELL_UNITS = 10
NO_GRID = -1000

# eVertexDeclaration: a type's size in bytes, and the usages a ground vertex has
TYPE_SIZE = {0: 4, 1: 8, 2: 12, 3: 16, 4: 4, 5: 4, 6: 4}
FLAG_LIGHT_TEXTURE = 0x1
FLAG_MATERIAL = 0x4


class Reader:
    def __init__(self, data):
        self.data = data
        self.at = 0

    def take(self, size):
        if self.at + size > len(self.data):
            raise ValueError('the file ends too early')
        part = self.data[self.at:self.at + size]
        self.at += size
        return part

    def get(self, form):
        form = '<' + form
        values = struct.unpack(form, self.take(struct.calcsize(form)))
        return values[0] if len(values) == 1 else values

    def count(self):
        """eStream::ReadCount."""
        size = self.get('B')
        if size < 0x80:
            return size
        raise ValueError('a long string')

    def string(self):
        return self.take(self.count()).decode('latin-1')

    def left(self):
        return len(self.data) - self.at


def string(text):
    data = text.encode('latin-1')
    assert len(data) < 0x80
    return struct.pack('<B', len(data)) + data


# ---------------------------------------------------------------------------------------- map.net
class Net:
    """heights (rows by y, int16, world units), types and materials (file numbers), the names."""

    @classmethod
    def read(cls, data):
        self = cls()
        r = Reader(data)
        self.cell, version, self.width, self.height = r.get('BBHH')
        self.offset = r.get('ff')
        if version != 2:
            raise ValueError('map.net version %d' % version)
        self.types = self.names(r, b'MAP0')
        self.materials = self.names(r, b'MAP1')
        if r.take(4) != b'GRID':
            raise ValueError('no GRID')
        grid = np.frombuffer(r.take(self.width * self.height * 4),
                             dtype=[('h', '<i2'), ('t', 'u1'), ('m', 'u1')]).reshape(self.height, self.width)
        self.tail = r.take(r.left())
        self.h = grid['h'].copy()
        self.t = grid['t'].copy()
        self.m = grid['m'].copy()
        return self

    @staticmethod
    def names(r, tag):
        if r.take(4) != tag:
            raise ValueError('no table ' + tag.decode())
        return [(r.get('B'), r.string()) for _ in range(r.get('B'))]

    def write(self):
        assert self.width < 32768 and self.height < 32768      # read as int16
        out = [struct.pack('<BBHHff', self.cell, 2, self.width, self.height, *self.offset)]
        for tag, names in ((b'MAP0', self.types), (b'MAP1', self.materials)):
            out.append(tag + struct.pack('<B', len(names)))
            out += [struct.pack('<B', index) + string(name) for index, name in names]
        grid = np.empty((self.height, self.width), dtype=[('h', '<i2'), ('t', 'u1'), ('m', 'u1')])
        grid['h'], grid['t'], grid['m'] = self.h, self.t, self.m
        return b''.join(out + [b'GRID', grid.tobytes(), self.tail])

    def number(self, names, wanted):
        return next((index for index, name in names if name == wanted), None)

    def cell_at(self, x, y):
        """The cell (column, row) under a point of the world: eHeightMap::GetCell."""
        return int((x + self.offset[0]) // self.cell), int((y + self.offset[1]) // self.cell)

    def world(self, column, row):
        return column * self.cell - self.offset[0], row * self.cell - self.offset[1]


# ---------------------------------------------------------------------------------------- map.ply
class Part:
    """One material of the ground: `head` is all before the face numbers, `tail` all behind them."""
    __slots__ = ('kind', 'head', 'first', 'faces', 'first_vertex', 'vertices', 'flags', 'tail', 'names',
                 'offsets', 'stride')


class Ply:
    """The ground's mesh: parts, `raw` vertices (bytes, one row each) and triangles (n, 3)."""

    @classmethod
    def read(cls, data):
        self = cls()
        r = Reader(data)
        self.parts, self.order, self.raw, self.triangles = [], [], None, None
        self.basis = self.bounds = None
        self.other = {}
        while r.left():
            tag = r.take(4)
            self.order.append(tag)
            if tag == b'BNDS':
                self.bounds = np.array(r.get('6f'), dtype='<f4')
            elif tag == b'SUBM':
                self.parts.append(cls.part(r, len(self.parts)))
            elif tag == b'MESH':
                self.parts.append(cls.old_part(r))
            elif tag == b'BAS2':
                self.basis = np.array(r.get('12f'), dtype='<f4')
            elif tag == b'BASS':
                self.basis = np.array(r.get('12f'), dtype='<f4')
                self.other[tag] = r.take(24)
            elif tag == b'VERT':
                count, stride = r.get('ii')
                self.raw = np.frombuffer(r.take(count * stride), dtype='u1').reshape(count, stride).copy()
            elif tag in (b'IND4', b'INDX'):
                count = r.get('i')
                form = '<u4' if tag == b'IND4' else '<u2'
                self.triangles = np.frombuffer(r.take(count * np.dtype(form).itemsize), dtype=form)
                self.triangles = self.triangles.astype(np.int64).reshape(-1, 3)
            elif tag == b'ADJA':
                size = r.get('i')
                self.other[tag] = struct.pack('<i', size) + r.take(size * 6)
            elif tag not in (b'BPLY', b'MROR'):
                raise ValueError('map.ply: chunk %r' % tag)
        return self

    @staticmethod
    def part(r, number):
        part, start = Part(), r.at
        part.kind, part.offsets, part.stride = b'SUBM', {}, 0
        code = r.get('B')
        while code != 0xff:
            index, stream = r.get('BB')
            part.offsets[(code >> 4, index)] = (part.stride, code & 0xf)
            part.stride += TYPE_SIZE[code & 0xf]
            code = r.get('B')
        while r.get('B') != 0xff:
            pass
        part.head = r.data[start:r.at]
        part.first, part.faces, part.first_vertex, part.vertices, part.flags = r.get('iiiiI')
        start = r.at
        part.names = [r.string()]
        part.tail = r.data[start:r.at]
        if not part.names[0]:                       # the textures stand here, not in a material of `.materials`
            for layer in range(r.get('i')):
                if r.string() != 'bump' or r.get('B') != 4:
                    raise ValueError('map.ply: a layer of an unknown kind')
                for text in range(4):
                    r.string(), r.string()
                if r.take(8) != b'\xff\xff\xff\xff\0\0\0\0':
                    raise ValueError('map.ply: a layer with a colour of its own')
            title = 'mtl%d.mtl' % number            # `.materials` has the same ones, in the order of the parts
            part.names, part.tail = [title], string(title)
        return part

    @staticmethod
    def old_part(r):
        """The older form: a vertex format of Direct3D 9, and the two textures by name."""
        part, start = Part(), r.at
        fvf = r.get('I')
        part.kind, part.head = b'MESH', r.data[start:r.at]
        part.first_vertex = part.vertices = 0
        part.first, part.faces, part.flags = r.get('iiI')
        part.stride, part.offsets = 12, {(0, 0): (0, 2)}
        if fvf & 0x10:
            part.offsets[(3, 0)] = (part.stride, 2)
            part.stride += 12
        if fvf & 0x40:
            part.offsets[(10, 0)] = (part.stride, 4)
            part.stride += 4
        for index in range(fvf >> 8 & 0xf):
            part.offsets[(5, index)] = (part.stride, 1)
            part.stride += 8
        start = r.at
        part.names = [r.string(), r.string()]
        part.tail = r.data[start:r.at]
        return part

    def write(self):
        out, parts = [], iter(self.parts)
        for tag in self.order:
            out.append(tag)
            if tag == b'BNDS':
                out.append(np.asarray(self.bounds, dtype='<f4').tobytes())
            elif tag == b'SUBM':
                p = next(parts)
                out.append(p.head + struct.pack('<iiiiI', p.first, p.faces, p.first_vertex, p.vertices, p.flags) + p.tail)
            elif tag == b'MESH':
                p = next(parts)
                out.append(p.head + struct.pack('<iiI', p.first, p.faces, p.flags) + p.tail)
            elif tag in (b'BAS2', b'BASS'):
                out.append(np.asarray(self.basis, dtype='<f4').tobytes() + self.other.get(tag, b''))
            elif tag == b'VERT':
                out.append(struct.pack('<ii', *self.raw.shape) + self.raw.tobytes())
            elif tag == b'IND4':
                out.append(struct.pack('<i', self.triangles.size) + self.triangles.astype('<u4').tobytes())
            elif tag == b'INDX':
                assert self.triangles.max() < 65536
                out.append(struct.pack('<i', self.triangles.size) + self.triangles.astype('<u2').tobytes())
            elif tag == b'ADJA':
                out.append(self.other[tag])
        return b''.join(out)

    def field(self, usage, index=0, form='<f4', count=1):
        """A view on one field of all vertices."""
        at = self.parts[0].offsets[(usage, index)][0]
        size = np.dtype(form).itemsize * count
        return self.raw[:, at:at + size].copy().view(form).reshape(len(self.raw), count)


# ---------------------------------------------------------------------------------------- map.grs
class Grass:
    """The grass grid: `cells` rows of headers; `rect` left, top, right, bottom in grass cells."""

    @classmethod
    def read(cls, data):
        self = cls()
        r = Reader(data)
        self.tag = r.take(4)
        self.map_tag = None
        self.patterns = []
        start = r.at
        rest = r.take(4)
        if rest.isalpha() or rest[::-1].isalpha():
            self.map_tag = rest
            self.patterns = [r.string() for _ in range(r.get('i'))]
        else:
            r.at = start
        self.rect = r.get('4i')
        self.size = r.get('f')
        width, height = self.rect[2] - self.rect[0], self.rect[3] - self.rect[1]
        self.cells = np.frombuffer(r.take(width * height * 4), dtype='<u4').reshape(height, width).copy()
        self.tail = r.take(r.left())
        return self

    def write(self):
        out = [self.tag]
        if self.map_tag:
            out += [self.map_tag, struct.pack('<i', len(self.patterns))] + [string(p) for p in self.patterns]
        out += [struct.pack('<4if', *self.rect, self.size), self.cells.astype('<u4').tobytes(), self.tail]
        return b''.join(out)
