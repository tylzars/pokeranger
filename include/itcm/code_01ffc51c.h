#pragma once

#include "types.h"

struct MapColl;

struct VecXz {
    /* 0 */ s32 mX;
    /* 4 */ s32 mZ;
};

extern "C" {
BOOL SweepProbeAgainstWalls(MapColl &probe, Vec3 *start, Vec3 *target);
}
