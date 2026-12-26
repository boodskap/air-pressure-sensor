"""Adds a cut-open duct with a pleated filter, the two taps on it and the hoses, for the cutaway:
add_duct.py model.json duct_model.json   (needs numpy)"""
import base64, json, sys
import numpy as np

model = json.load(open(sys.argv[1], encoding="utf-8"))


def add(name, points, tris):
    model["shapes"][name] = {"positions": base64.b64encode(np.asarray(points, "<f4").tobytes()).decode(),
                             "indices": base64.b64encode(np.asarray(tris, "<u4").tobytes()).decode()}
    model["bodies"].append({"id": "x#" + name, "shape": name, "matrix": np.eye(4).ravel().tolist(), "color": "#cccccc"})


def box(name, lo, hi):
    c = [[(lo, hi)[i >> k & 1][k] for k in range(3)] for i in range(8)]
    add(name, c, [[0, 2, 1], [1, 2, 3], [4, 5, 6], [5, 7, 6], [0, 1, 4], [1, 5, 4], [2, 6, 3], [3, 6, 7], [0, 4, 2], [2, 4, 6], [1, 3, 5], [3, 7, 5]])


def tube(name, path, r):
    """A round hose along a line of points in one plane, z the same everywhere"""
    path = np.asarray(path, float)
    along = np.gradient(path, axis=0)
    along /= np.linalg.norm(along, axis=1)[:, None]
    side, n = np.cross(along, [0, 0, 1]), 24
    a = np.linspace(0, 2 * np.pi, n, endpoint=False)
    points = np.concatenate([p + r * (np.cos(a)[:, None] * s + np.sin(a)[:, None] * [0, 0, 1]) for p, s in zip(path, side)] + [path[:1], path[-1:]])
    tris, last = [], len(path) - 1
    for i in range(last):
        for j in range(n):
            k = (j + 1) % n
            tris += [[i * n + j, i * n + k, i * n + n + j], [i * n + k, i * n + n + k, i * n + n + j]]
    for j in range(n):
        k = (j + 1) % n
        tris += [[len(points) - 2, k, j], [len(points) - 1, last * n + j, last * n + k]]
    add(name, points, tris)


TOP, Z, HIGH, LOW = -48, 16.1, -78, -138          # the duct's top, the height of the ports, and where the two taps are
for body in model["bodies"]:                      # the taps stand on the duct, barbs up
    name = body["id"].split("#")[1]
    if name in ("tap_a", "tap_b"):
        x = HIGH if name == "tap_a" else LOW
        body["matrix"] = [1, 0, 0, 0, 0, 0, -1, 0, 0, 1, 0, 0, x, TOP, Z, 1]
for name, y, x in (("hose_high", 50.9, HIGH), ("hose_low", 63.5, LOW)):
    r, a = 22, np.linspace(0, np.pi / 2, 14)
    bend = [[x + r - r * np.cos(t), y - r + r * np.sin(t), Z] for t in a]
    tube(name, [[x, TOP + 7.5, Z], [x, 0, Z]] + bend + [[-60, y, Z], [-46, y, Z]], 3.4)
# The duct, 60 mm deep in the picture, with its front half left out
box("duct_top", [-205, TOP - 2.5, 0], [75, TOP, 16])
box("duct_bottom", [-205, TOP - 82.5, 0], [75, TOP - 80, 16])
box("duct_back", [-205, TOP - 80, 0], [75, TOP - 2.5, 1.5])
fold = [(-116 + (16 if i % 2 else 0), TOP - 3 - 76.5 * i / 17) for i in range(18)]   # the pleated filter between the taps
points = [[x + d, y, z] for x, y in fold for d in (0, 3) for z in (1.5, 15)]
tris = []
for i in range(17):
    a, b = 4 * i, 4 * i + 4
    for p, q in ((0, 1), (1, 3), (3, 2), (2, 0)):
        tris += [[a + p, a + q, b + p], [a + q, b + q, b + p]]
tris += [[0, 2, 1], [1, 2, 3], [68, 69, 70], [69, 71, 70]]
add("filter", points, tris)
json.dump(model, open(sys.argv[2], "w", encoding="utf-8"))
