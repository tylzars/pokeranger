#pragma once

#include "types.h"

extern s16 gSinCosTable[];

inline s32 LookupSin(s32 angle) {
    if (angle >= 0) {
        return gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    return -gSinCosTable[(((-angle << 16) / 0x6488 & 0xffff) >> 4) * 2];
}

inline s32 LookupCos(s32 angle) {
    if (angle < 0) {
        angle = -angle;
    }
    return gSinCosTable[(((angle << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
}

static inline void MoveAlongHeading(Vec3 *position, int step, int heading) {
    s32 trig;
    s32 index;

    trig = LookupSin(heading);
    position->x = position->x + (-(step * trig) >> 12);
    if (heading < 0) {
        heading = -heading;
    }
    index = (((heading << 16) / 0x6488) & 0xffff) >> 4;
    trig = gSinCosTable[(index << 1) + 1];
    position->z = position->z + (-(step * trig) >> 12);
}

static inline Vec3 GetFacingVector(s32 angle) {
    s32 sine;
    sine = LookupSin(angle);
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    direction.z = -LookupCos(angle);
    return direction;
}
