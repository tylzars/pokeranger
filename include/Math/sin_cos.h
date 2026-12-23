#pragma once

#include "types.h"

extern s16 gSinCosTable[];

#define SIN_OF_ANGLE(angle) gSinCosTable[((angle) >> 4) * 2]
#define COS_OF_ANGLE(angle) gSinCosTable[((angle) >> 4) * 2 + 1]
#define RADIANS_SIN_COS_INDEX(angle) (((((angle) << 16) / RADIANS_FULL_TURN & 0xffff) >> 4) * 2)

inline s32 LookupSin(s32 angle) {
    if (angle >= 0) {
        return gSinCosTable[RADIANS_SIN_COS_INDEX(angle)];
    }
    return -gSinCosTable[RADIANS_SIN_COS_INDEX(-angle)];
}

inline s32 LookupCos(s32 angle) {
    if (angle < 0) {
        angle = -angle;
    }
    return gSinCosTable[RADIANS_SIN_COS_INDEX(angle) + 1];
}

static inline void MoveAlongHeading(Vec3 *position, s32 step, s32 heading) {
    s32 trig;

    trig = LookupSin(heading);
    position->x = position->x + (-(step * trig) >> 12);
    trig = LookupCos(heading);
    position->z = position->z + (-(step * trig) >> 12);
}

static inline Vec3 GetHeadingVector(s32 angle) {
    s32 sine;
    sine = LookupSin(angle);
    Vec3 direction;
    direction.x = -sine;
    direction.y = 0;
    direction.z = -LookupCos(angle);
    return direction;
}
