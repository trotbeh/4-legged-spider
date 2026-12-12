"""Battery tray for a 2S 18650 pack.

The two cells lie side by side in a half-pipe cradle. Four slots take a zip
tie, so the pack can be strapped to the belly of the robot.

Cell: 18.4 mm diameter, 65 mm long (with a little room for the wrap).
Outer: 40 x 68 x 12 mm.

Run: python make_tray.py
Output: 5xbatterytray.stl, tray.png
"""

import os

import numpy as np
import trimesh

OUT = os.path.dirname(os.path.abspath(__file__))

CX = 9.9        # half the distance between cell centres
R = 9.6         # cradle radius = cell radius + clearance
LEN = 68.0      # length along Y
WID = 42.0      # width along X
H = 22.0        # height
FLOOR = 3.0     # floor thickness


def box(sx, sy, sz, at):
    b = trimesh.creation.box(extents=(sx, sy, sz))
    b.apply_translation(at)
    return b


def cyl(radius, length, at, axis="y"):
    c = trimesh.creation.cylinder(radius=radius, height=length, sections=64)
    if axis == "y":
        c.apply_transform(trimesh.transformations.rotation_matrix(np.pi / 2, [1, 0, 0]))
    c.apply_translation(at)
    return c


def main():
    body = box(WID, LEN, H, (0, 0, H / 2))

    # two half pipes for the cells; the groove dips 1 mm below the floor
    # line so the cut never ends in a knife edge
    for sx in (-CX, CX):
        body = body.difference(cyl(R, LEN + 4, (sx, 0, FLOOR + R - 1.0)))

    # open the gap between the two grooves, but keep a 7 mm web at the
    # bottom so the tray stays one piece
    web = 7.0
    body = body.difference(box(2.4, LEN + 2, H - web, (0, 0, web + (H - web) / 2)))

    # four zip tie slots through the floor
    for sx in (-16.0, 16.0):
        for sy in (-22.0, 22.0):
            body = body.difference(box(7.0, 3.0, 8.0, (sx, sy, 1.0)))

    body.merge_vertices()
    body.fix_normals()

    path = os.path.join(OUT, "5xbatterytray.stl")
    body.export(path)
    ext = body.bounds[1] - body.bounds[0]
    print(f"olcu {ext[0]:.1f} x {ext[1]:.1f} x {ext[2]:.1f} mm")
    print(f"hacim {body.volume/1000:.2f} cm3  kapali {body.is_watertight}")
    print(path)

    # clearance around each cell, in mm
    print(f"  hucre yaricapi 9.2, yatak {R:.1f} -> bosluk {R - 9.2:.1f} mm")

    render(body, os.path.join(OUT, "tray.png"))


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
    light = np.array([0.3, -0.5, 0.85])
    light = light / np.linalg.norm(light)
    shade = 0.45 + 0.55 * np.clip(n @ light, 0, 1)
    colors = np.clip(shade[:, None] * np.array([0.24, 0.24, 0.26]) + 0.06, 0, 1)

    lo, hi = v.min(axis=0), v.max(axis=0)
    ctr = (lo + hi) / 2.0
    r = (hi - lo).max() * 0.55
    fig = plt.figure(figsize=(9, 7), dpi=130)
    ax = fig.add_subplot(111, projection="3d")
    ax.add_collection3d(
        Poly3DCollection(tri, facecolors=colors, edgecolors="none", linewidths=0)
    )
    ax.set_xlim(ctr[0] - r, ctr[0] + r)
    ax.set_ylim(ctr[1] - r, ctr[1] + r)
    ax.set_zlim(ctr[2] - r, ctr[2] + r)
    ax.set_box_aspect((1, 1, 1))
    ax.view_init(elev=28, azim=-55)
    ax.set_axis_off()
    fig.patch.set_facecolor("white")
    fig.tight_layout()
    fig.savefig(png_path, facecolor="white")
    print(png_path)


if __name__ == "__main__":
    main()
