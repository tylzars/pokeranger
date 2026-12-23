// Fields of the 3D geometry registers. Plain C with no includes.
#pragma once

// Polygon attribute: one bit for each of the four lights.
#define POLYGON_LIGHTS(lights) (lights)
// Polygon attribute: 0 modulate, 1 decal, 2 toon or highlight, 3 shadow.
#define POLYGON_MODE(mode) ((mode) << 4)
// Polygon attribute: faces to draw, 1 back, 2 front, 3 both.
#define POLYGON_FACES(faces) ((faces) << 6)
// Polygon attribute: translucent pixels write their depth.
#define POLYGON_TRANSLUCENT_DEPTH 0x800
// Polygon attribute: polygons that cross the far plane are drawn, clipped.
#define POLYGON_CLIP_AT_FAR_PLANE 0x1000
// Polygon attribute: one-dot polygons are drawn beyond the one-dot depth too.
#define POLYGON_DISTANT_DOTS 0x2000
// Polygon attribute: pixels of equal depth pass the depth test.
#define POLYGON_DEPTH_EQUAL 0x4000
// Polygon attribute: fog applies.
#define POLYGON_FOG 0x8000
// Polygon attribute: alpha, 0 wireframe, 1 to 30 translucent, 31 solid.
#define POLYGON_ALPHA(alpha) ((alpha) << 16)
// Polygon attribute: the polygon's id, 0 to 63.
#define POLYGON_ID(id) ((id) << 24)
// Polygon attribute: id, alpha and faces together.
#define POLYGON_ATTRIBUTES(id, alpha, faces) (POLYGON_ID(id) | POLYGON_ALPHA(alpha) | POLYGON_FACES(faces))

// Texture parameter: repeat and flip, each 1 for S, 2 for T, 3 for both. Flip needs repeat.
#define TEXTURE_WRAP(repeat, flip) (((repeat) << 16) | ((flip) << 18))
// Texture parameter: format number and size codes (0 is 8 texels, each step doubles).
// Formats: 0 none, 1 A3I5, 2 4 colors, 3 16 colors, 4 256 colors, 5 4x4 blocks, 6 A5I3, 7 direct color.
#define TEXTURE_SHAPE(format, sizeS, sizeT) (((format) << 26) | ((sizeS) << 20) | ((sizeT) << 23))
// Texture parameter: color 0 of the palette is transparent.
#define TEXTURE_COLOR0_TRANSPARENT 0x20000000
// Texture parameter: what the coordinates are computed from, 0 nothing, 1 texture coordinate, 2 normal, 3 vertex.
#define TEXTURE_COORDINATE_SOURCE(source) ((source) * 0x40000000u)
