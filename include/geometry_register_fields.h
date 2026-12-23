// Fields of the 3D geometry registers. Plain C with no includes.
#pragma once

// Polygon attribute: the polygon's id.
#define POLYGON_ID(id) ((id) << 24)
// Polygon attribute: alpha, 0 to 31.
#define POLYGON_ALPHA(alpha) ((alpha) << 16)
// Polygon attribute: the cull mode number.
#define POLYGON_FACES(faces) ((faces) << 6)
// Polygon attribute: the polygon mode number.
#define POLYGON_MODE(mode) ((mode) << 4)
// Polygon attribute: bit 14.
#define POLYGON_BIT14 0x4000
// Polygon attribute: id, alpha and faces together.
#define POLYGON_ATTRIBUTES(id, alpha, faces) (POLYGON_ID(id) | POLYGON_ALPHA(alpha) | POLYGON_FACES(faces))

// Texture parameter: format number and size codes (0 is 8 texels, each step doubles).
#define TEXTURE_SHAPE(format, sizeS, sizeT) (((format) << 26) | ((sizeS) << 20) | ((sizeT) << 23))
// Texture parameter: the two pairs of wrap bits.
#define TEXTURE_WRAP(lowBits, highBits) (((lowBits) << 16) | ((highBits) << 18))
// Texture parameter: bit 29.
#define TEXTURE_BIT29 0x20000000
