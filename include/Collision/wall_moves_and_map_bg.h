#pragma once

#include "types.h"
#include "Message/text_printer.h"
#include "Collision/cell_terrain.h"
#include "matrix_2x2_identity.h"

struct HitNormal : Vec3 {
    HitNormal() {}
};

extern Matrix2x2 gBg2Matrix;
extern Matrix2x2 gBg3Matrix;

extern "C" {
void AdvanceMapBgScroll(MapBg *mapBg);
void AdvanceMapBgAnims(MapBg *mapBg);
BOOL IsProbeFreeAt(MapColl &probe, Vec3 *position, s32 radius);
HitNormal GetHitNormal(MapColl &probe);
BOOL MoveAndSlideAlongWalls(MapColl &probe, Vec3 *start, Vec3 *target, Vec3 *result);
BOOL MoveAndSidestepAtWalls(MapColl &probe, Vec3 *start, Vec3 *target, Vec3 *result);
}
