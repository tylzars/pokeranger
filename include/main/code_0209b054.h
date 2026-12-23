#pragma once

#include "types.h"

struct Unk0209b1a4;

Vec3 GetMapPointPosition(Unk0209b1a4 *mgr, s32 pointId);

typedef struct MapPoint {
    /* 00 */ u16 mMapId;
    /* 02 */ u16 mX;
    /* 04 */ u16 mZ;
    /* 06 */ u16 mUnk_06;
} MapPoint;
