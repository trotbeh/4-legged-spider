"""v4 cover: raised screen bezel + rear vent slots.

Takes the reference cover (public domain) and adds:
  - a 30 x 30 mm pocket, 1.0 mm deep, with a raised 1.2 mm bezel frame
  - a 24 x 13.5 mm window through the pocket floor
  - four 2 x 12 mm louvre slots at the rear for heat

Run: python make_v4.py
Output: v4_02_cover.stl, v4_cover.png
"""

import os

import numpy as np
import trimesh

OUT = os.path.dirname(os.path.abspath(__file__))

POCKET = (30.4, 30.4)      # outer size of the raised frame
POCKET_DEPTH = 1.0
BEZEL_H = 1.2
LIP = (26.0, 16.0)         # frame opening
WINDOW = (24.0, 13.5)      # through window
SLOT_W = 2.0
SLOT_L = 12.0
SLOT_X = (-9.0, -3.0, 3.0, 9.0)
SLOT_Y = -26.0
GILL_Y = (-12.0, -4.0, 4.0, 12.0)
GILL_Z = 15.0
GILL_H = 1.8
GILL_L = 7.0


def box(sx, sy, sz, at):
    b = trimesh.creation.box(extents=(sx, sy, sz))
    b.apply_translation(at)
    return b


def top_z(mesh, x, y):
    origin = np.array([[x, y, 500.0]])
    d = np.array([[0.0, 0.0, -1.0]])
    loc, _, _ = mesh.ray.intersects_location(origin, d)
    if len(loc) == 0:
        return None
    return float(loc[:, 2].max())


def bottom_z(mesh, x, y):
    origin = np.array([[x, y, -500.0]])
    d = np.array([[0.0, 0.0, 1.0]])
    loc, _, _ = mesh.ray.intersects_location(origin, d)
    if len(loc) == 0:
        return None
    return float(loc[:, 2].min())


def main():
    cover = trimesh.load(os.path.join(OUT, "1xbodycover.stl"), force="mesh")
    cover.merge_vertices()
    lo, hi = cover.bounds
    cx = (lo[0] + hi[0]) / 2.0
    cy = (lo[1] + hi[1]) / 2.0
    T = top_z(cover, cx, cy)
    print(f"kapak {hi[0]-lo[0]:.1f} x {hi[1]-lo[1]:.1f} x {hi[2]-lo[2]:.1f} mm")
    print(f"tepe z={T:.1f}  merkez ({cx:.1f}, {cy:.1f})")

    # 1. flat pocket
    pocket = box(POCKET[0], POCKET[1], POCKET_DEPTH + 1.0,
                 (cx, cy, T - POCKET_DEPTH / 2.0 + 0.5))
    out = cover.difference(pocket)

    # 2. raised bezel ring sitting in the pocket
    slab_h = POCKET_DEPTH + BEZEL_H
    slab = box(POCKET[0], POCKET[1], slab_h,
               (cx, cy, T - POCKET_DEPTH + slab_h / 2.0))
    opening = box(LIP[0], LIP[1], slab_h + 4.0,
                  (cx, cy, T - POCKET_DEPTH + slab_h / 2.0))
    slab = slab.difference(opening)
    out = out.union(slab)

    # 3. screen window through the floor
    out = out.difference(box(WINDOW[0], WINDOW[1], 40.0, (cx, cy, T - 20.0)))

    # 4. rear louvre slots, cut through the shell only
    for dx in SLOT_X:
        x = cx + dx
        y = cy + SLOT_Y
        zt, zb = -1e9, 1e9
        for dy in np.linspace(-SLOT_L / 2.0, SLOT_L / 2.0, 7):
            a, b = top_z(cover, x, y + dy), bottom_z(cover, x, y + dy)
            if a is None or b is None:
                continue
            zt, zb = max(zt, a), min(zb, b)
        if zt < -1e8:
            print(f"kanal atlandi x={dx:+.1f}")
            continue
        h = (zt - zb) + 2.0
        cut = box(SLOT_W, SLOT_L, h, (x, y, (zt + zb) / 2.0))
        out = out.difference(cut)
        print(f"kanal x={dx:+.1f}  z {zb:.1f}..{zt:.1f}")

    # 5. side gills, cut through both side walls
    for dy in GILL_Y:
        cut = box(60.0, GILL_L, GILL_H, (cx, cy + dy, GILL_Z))
        out = out.difference(cut)

    out.merge_vertices()
    out.fix_normals()

    path = os.path.join(OUT, "v4_02_cover.stl")
    out.export(path)
    print(f"hacim {cover.volume/1000:.2f} -> {out.volume/1000:.2f} cm3")
    print(f"kapali {out.is_watertight}  parca {len(out.split(only_watertight=False))}")
    print(path)

    render(out, os.path.join(OUT, "v4_cover.png"))


def render(mesh, png_path):
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    from mpl_toolkits.mplot3d.art3d import Poly3DCollection

    v, f = mesh.vertices, mesh.faces
    tri = v[f]
    n = np.cross(tri[:, 1] - tri[:, 0], tri[:, 2] - tri[:, 0])
    ln = np.linalg.norm(n, axis=1)
    ln[ln == 0] = 1
    n = n / ln[:, None]
    light = np.array([0.3, -0.5, 0.8])
    light = light / np.linalg.norm(light)
    shade = 0.45 + 0.55 * np.clip(n @ light, 0, 1)
    colors = np.clip(shade[:, None] * np.array([0.24, 0.24, 0.26]) + 0.06, 0, 1)

    lo, hi = v.min(axis=0), v.max(axis=0)
    ctr = (lo + hi) / 2.0
    r = (hi - lo).max() * 0.52

    fig = plt.figure(figsize=(15, 6), dpi=130)
    for i, (elev, azim, title) in enumerate(
        [(32, -62, "on-ust"), (75, -90, "ustten"), (18, 95, "arka")], start=1
    ):
        ax = fig.add_subplot(1, 3, i, projection="3d")
        ax.add_collection3d(
            Poly3DCollection(tri, facecolors=colors, edgecolors="none", linewidths=0)
        )
        ax.set_xlim(ctr[0] - r, ctr[0] + r)
        ax.set_ylim(ctr[1] - r, ctr[1] + r)
        ax.set_zlim(ctr[2] - r, ctr[2] + r)
        ax.set_box_aspect((1, 1, 1))
        ax.view_init(elev=elev, azim=azim)
        ax.set_axis_off()
        ax.set_title(title, fontsize=11)
    fig.patch.set_facecolor("white")
    fig.tight_layout()
    fig.savefig(png_path, facecolor="white")
    print(png_path)


if __name__ == "__main__":
    main()
