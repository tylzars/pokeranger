#pragma once

#include "types.h"
#include "Collision/map_coll_types.h"
// sides of a tested position that wall cells overlap
#define WALL_SIDE_POS_Z 1
#define WALL_SIDE_POS_X_POS_Z 2
#define WALL_SIDE_POS_X 4
#define WALL_SIDE_POS_X_NEG_Z 8
#define WALL_SIDE_NEG_Z 16
#define WALL_SIDE_NEG_X_NEG_Z 32
#define WALL_SIDE_NEG_X 64
#define WALL_SIDE_NEG_X_POS_Z 128
#define WALL_SIDES_ALL 255
#define WALL_SIDES_STUCK 0x1000
// wall on one edge of a map cell
#define CELL_EDGE_MIN_Z 0x100000
#define CELL_EDGE_MAX_Z 0x200000
#define CELL_EDGE_MIN_X 0x400000
#define CELL_EDGE_MAX_X 0x800000
#define CELL_EDGE_MASK 0xf00000

extern "C" {
s32 GetWallOverlapSides(MapColl &probe, s32 *pos, s32 *bounds, s32 *cell, s32 radius);
}
