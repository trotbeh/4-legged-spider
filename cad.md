# CAD

Onshape document (view only):
https://cad.onshape.com/documents/153984804e74e9b5a9d4293f/w/12ffd013f9da701c8b3a1ced/e/5bee4737b928441ba94aef47

The document holds the full printed plate as a mesh import, units mm.
Every printed part of the robot is in it.

## The cover

The cover in that plate is built from the base STL by `design/make_v4.py`.
It adds:

- a 30.4 x 30.4 mm pocket, 1.0 mm deep, with a raised 1.2 mm bezel
- a 24 x 13.5 mm screen window through the pocket floor
- four 2 x 12 mm vent slots at the rear
- eight side slots in the cover walls

Run `python make_v4.py` in the same folder as the base `1xbodycover.stl`
to get `v4_02_cover.stl` again.
