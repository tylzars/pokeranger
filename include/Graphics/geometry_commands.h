#pragma once

#include "types.h"
#include "registers.h"

static inline void WriteTranslation(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

static inline void WriteScale(s32 x, s32 y, s32 z) {
    reg_G3_MTX_SCALE = x;
    reg_G3_MTX_SCALE = y;
    reg_G3_MTX_SCALE = z;
}

static inline void WriteVertex(s16 x, s16 y, s16 z) {
    reg_G3_VTX_16 = PACK_HALFWORDS_S16(x, y);
    reg_G3_VTX_16 = z;
}

static inline void WriteVertexXY(s16 x, s16 y) {
    reg_G3_VTX_XY = PACK_HALFWORDS_S16(x, y);
}

static inline void WriteTexCoord(s16 texS, s16 texT) {
    reg_G3_TEXCOORD = PACK_HALFWORDS_S16(texS, texT);
}
