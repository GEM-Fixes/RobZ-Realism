"""Pictures of the engine: reads DXT1 and DXT5, writes DXT1 with its smaller levels."""
import struct

import numpy as np

HEADER_FLAGS = 0x1007 | 0x20000 | 0x80000     # caps, height, width, format, levels, size of the data


def unpack565(value):
    value = value.astype(np.int32)
    red, green, blue = value >> 11 & 31, value >> 5 & 63, value & 31
    return np.stack([red * 255 // 31, green * 255 // 63, blue * 255 // 31], -1)


def read(data):
    """The first level as an array (rows, columns, 3)."""
    assert data[:4] == b'DDS ' and data[84:88] in (b'DXT1', b'DXT5')
    height, width = struct.unpack('<2I', data[12:20])
    size = 8 if data[84:88] == b'DXT1' else 16
    rows, columns = (height + 3) // 4, (width + 3) // 4
    blocks = np.frombuffer(data, dtype='u1', count=rows * columns * size, offset=128).reshape(-1, size)[:, size - 8:]
    ends = blocks[:, :4].copy().view('<u2')
    first, second = unpack565(ends[:, 0]), unpack565(ends[:, 1])
    four = (ends[:, 0] > ends[:, 1])[:, None] | (size == 16)
    table = np.stack([first, second, np.where(four, (2 * first + second) // 3, (first + second) // 2),
                      np.where(four, (first + 2 * second) // 3, 0)], 1)
    codes = blocks[:, 4:].copy().view('<u4')[:, 0]
    picks = np.stack([codes >> 2 * i & 3 for i in range(16)], 1)
    pixels = np.take_along_axis(table, picks[:, :, None].astype(np.int64), 1)
    image = pixels.reshape(rows, columns, 4, 4, 3).transpose(0, 2, 1, 3, 4).reshape(rows * 4, columns * 4, 3)
    return image[:height, :width].astype(np.uint8)


def level(image):
    height, width = image.shape[:2]
    padded = np.pad(image, ((0, -height % 4), (0, -width % 4), (0, 0)), mode='edge').astype(np.int32)
    rows, columns = padded.shape[0] // 4, padded.shape[1] // 4
    blocks = padded.reshape(rows, 4, columns, 4, 3).transpose(0, 2, 1, 3, 4).reshape(-1, 16, 3)
    # the ends: the two pixels farthest apart along the direction in which the block's colours spread
    centred = blocks - blocks.mean(1, keepdims=True)
    spread = np.einsum('nij,nik->njk', centred, centred)
    axis = np.ones((len(blocks), 3))
    for _ in range(4):
        axis = np.einsum('njk,nk->nj', spread, axis) + 1e-3
        axis /= np.linalg.norm(axis, axis=1, keepdims=True)
    along = np.einsum('nij,nj->ni', centred, axis)
    which = np.arange(len(blocks))
    ends = []
    for index in (along.argmax(1), along.argmin(1)):
        colour = blocks[which, index]
        ends.append((colour[:, 0] * 31 + 127) // 255 << 11 | (colour[:, 1] * 63 + 127) // 255 << 5
                    | (colour[:, 2] * 31 + 127) // 255)
    high, low = np.maximum(*ends), np.minimum(*ends)
    first, second = unpack565(high), unpack565(low)
    table = np.stack([first, second, (2 * first + second) // 3, (first + 2 * second) // 3], 1)
    distance = ((blocks[:, :, None, :] - table[:, None, :, :]) ** 2).sum(-1)
    picks = np.where((high == low)[:, None], 0, distance.argmin(-1)).astype(np.uint32)
    codes = np.zeros(len(blocks), dtype=np.uint32)
    for i in range(16):
        codes |= picks[:, i] << 2 * i
    out = np.empty(len(blocks), dtype=[('a', '<u2'), ('b', '<u2'), ('c', '<u4')])
    out['a'], out['b'], out['c'] = high, low, codes
    return out.tobytes()


def write(image):
    height, width = image.shape[:2]
    assert height % 4 == 0 and width % 4 == 0
    levels, part = [], image
    while True:
        levels.append(level(part))
        if part.shape[0] == 1 and part.shape[1] == 1:
            break
        part = resize(part, max(1, part.shape[1] // 2), max(1, part.shape[0] // 2))
    header = struct.pack('<4s7I44x', b'DDS ', 124, HEADER_FLAGS, height, width, len(levels[0]), 0, len(levels))
    header += struct.pack('<2I4s5I', 32, 4, b'DXT1', 0, 0, 0, 0, 0)
    header += struct.pack('<5I', 0x401008, 0, 0, 0, 0)
    assert len(header) == 128
    return header + b''.join(levels)


def resize(image, width, height):
    """Area average when it gets smaller, bilinear when it gets larger."""
    for axis, size in ((0, height), (1, width)):
        old = image.shape[axis]
        if size == old:
            continue
        source = np.moveaxis(image.astype(np.float32), axis, 0)
        if size < old:
            total = np.concatenate([np.zeros_like(source[:1]), np.cumsum(source, 0, dtype=np.float64)])
            edges = np.arange(size + 1) * old / size
            low = np.minimum(edges.astype(int), old)
            share = (edges - low).reshape(-1, *[1] * (source.ndim - 1))
            sums = total[low] * (1 - share) + total[np.minimum(low + 1, old)] * share
            out = np.diff(sums, axis=0) * (size / old)
        else:
            places = np.clip((np.arange(size) + 0.5) * old / size - 0.5, 0, old - 1)
            low = places.astype(int)
            share = (places - low).reshape(-1, *[1] * (source.ndim - 1))
            out = source[low] * (1 - share) + source[np.minimum(low + 1, old - 1)] * share
        image = np.moveaxis(out, 0, axis)
    return np.clip(np.rint(image), 0, 255).astype(np.uint8)
