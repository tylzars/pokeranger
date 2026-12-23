#pragma once

#include "types.h"
#include "Map/map_bg.h"
#include "Message/text_printer.h"
#include "Collision/map_coll_types.h"
#include "identity_and_scale_matrices.h"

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
