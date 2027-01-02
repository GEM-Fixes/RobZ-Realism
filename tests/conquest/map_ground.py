"""Where vehicles can drive: the slope classes and ground types of map.net, as the engine's pathfinding reads them."""
from collections import deque

import numpy as np

DRY = ('ground', 'road')
WET = ('shallow_water',)
# eHeightMap::UpdateNormals fits a plane through these cells; a class is 6 degrees.
AROUND = ((-3, 0), (-2, 2), (0, 3), (2, 2), (3, 0), (2, -2), (0, -3), (-2, -2))
STEEPEST = 5     # class 5 starts at 30 degrees: pather.set lets every vehicle drive up to there
COARSE = 4       # cells of map.net in one cell of the search: 2 m, the radius of a tank


def shifted(field, dx, dy):
    """field[y + dy, x + dx], clamped at the edges."""
    rows = np.clip(np.arange(field.shape[0]) + dy, 0, field.shape[0] - 1)
    columns = np.clip(np.arange(field.shape[1]) + dx, 0, field.shape[1] - 1)
    return field[rows][:, columns]


def slope_classes(heights):
    h = heights.astype(np.float32)
    along, across = np.zeros_like(h), np.zeros_like(h)
    for dx, dy in AROUND:
        part = shifted(h, dx, dy)
        along += dx * part
        across += dy * part
    along /= 340.0       # the sum of the squares, 34, and 10 units a cell
    across /= 340.0
    angle = np.degrees(np.arctan(np.hypot(along, across)))
    return np.clip(np.rint(angle / 6.0), 0, 14).astype(np.uint8)


def drivable(net, wet=True):
    kinds = [net.number(net.types, name) for name in DRY + (WET if wet else ())]
    return np.isin(net.t, [k for k in kinds if k is not None]) & (slope_classes(net.h) < STEEPEST)


def coarse(field, share=1.0):
    """Blocks of COARSE x COARSE cells: true where at least `share` of the block is."""
    height, width = field.shape[0] // COARSE, field.shape[1] // COARSE
    blocks = field[:height * COARSE, :width * COARSE].reshape(height, COARSE, width, COARSE)
    return blocks.mean(axis=(1, 3)) >= share


def reach(open_cells, start):
    """All cells (coarse) that a vehicle reaches from `start` (column, row)."""
    height, width = open_cells.shape
    seen = np.zeros((height, width), dtype=bool)
    x, y = start
    if not (0 <= x < width and 0 <= y < height and open_cells[y, x]):
        return seen
    cells = open_cells.tolist()
    seen_list = [[False] * width for _ in range(height)]
    seen_list[y][x] = True
    queue = deque([(x, y)])
    while queue:
        x, y = queue.popleft()
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= nx < width and 0 <= ny < height and cells[ny][nx] and not seen_list[ny][nx]:
                seen_list[ny][nx] = True
                queue.append((nx, ny))
    return np.array(seen_list)


def under_faces(corners, width, height, cell=10.0):
    """The cells whose points lie under triangles (n, 3, 3; x and y from the grid's own corner): columns, rows, heights."""
    points = corners[:, :, :2] / cell
    low = np.maximum(np.ceil(points.min(1) - 1e-6).astype(int), 0)
    span = (np.floor(points.max(1) + 1e-6).astype(int) - low).max(1)
    a, b, c = points[:, 0], points[:, 1], points[:, 2]
    area = (b[:, 1] - c[:, 1]) * (a[:, 0] - c[:, 0]) + (c[:, 0] - b[:, 0]) * (a[:, 1] - c[:, 1])
    found = []
    for i in range(span.max() + 1):
        for j in range(span.max() + 1):
            some = np.flatnonzero((span >= max(i, j)) & (area != 0))
            x, y = low[some, 0] + i, low[some, 1] + j
            first = ((b[some, 1] - c[some, 1]) * (x - c[some, 0]) + (c[some, 0] - b[some, 0]) * (y - c[some, 1])) / area[some]
            second = ((c[some, 1] - a[some, 1]) * (x - c[some, 0]) + (a[some, 0] - c[some, 0]) * (y - c[some, 1])) / area[some]
            third = 1 - first - second
            inside = (np.minimum(np.minimum(first, second), third) > -1e-6) & (x < width) & (y < height)
            z = corners[some][inside]
            found.append((x[inside], y[inside], first[inside] * z[:, 0, 2] + second[inside] * z[:, 1, 2] + third[inside] * z[:, 2, 2]))
    return tuple(np.concatenate(part) for part in zip(*found))
