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
