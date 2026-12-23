#include "main/code_0206634c.h"
#include "main/code_02065b34.h"
#include "main/code_0209b2f0.h"
#include "matrix_2x2_identity.h"
#include "registers.h"
#include "main/code_02053f70.h"
#include "main/code_0206672c.h"
#include "itcm/code_01ffece4.h"

#pragma thumb off

void SetLineScrollLayerType(s32 layer, s32 type) {
    gLineScrollLayers[layer].mKind = type;
}

BOOL GetLineScrollLayerAffine(s32 layer) {
    return gLineScrollLayers[layer].mAffine;
}

void SetLineScrollLayerAffine(s32 layer, s32 affine) {
    gLineScrollLayers[layer].mAffine = affine;
}

void SetSubBg3Offset(s32 x, s32 y) {
    reg_G2S_DB_BG3OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetSubBg2Offset(s32 x, s32 y) {
    reg_G2S_DB_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetSubBg1Offset(s32 x, s32 y) {
    reg_G2S_DB_BG1OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetSubBg0Offset(s32 x, s32 y) {
    reg_G2S_DB_BG0OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg3Offset(s32 x, s32 y) {
    reg_G2_BG3OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg2Offset(s32 x, s32 y) {
    reg_G2_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg1Offset(s32 x, s32 y) {
    reg_G2_BG1OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void SetMainBg0Offset(s32 x, s32 y) {
    reg_G2_BG0OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

void ResetLineScrollBgOffset(s32 layer) {
    void (*setters[LINE_SCROLL_LAYER_COUNT])(s32, s32) = {SetMainBg0Offset, SetMainBg1Offset, SetMainBg2Offset,
                                                          SetMainBg3Offset, SetSubBg0Offset,  SetSubBg1Offset,
                                                          SetSubBg2Offset,  SetSubBg3Offset};
    setters[layer](0, 4);
}

void WriteShiftedBgAffineX(s32 layer, s32 shift) {
    vu32 *reg = &reg_G2_BG3X;
    Unk020c1404 matrix;
    s32 refX;
    switch (layer) {
        case 0:
        case 1:
            return;
        case 2:
            reg = &reg_G2_BG2X;
            break;
        case 3:
            reg = &reg_G2_BG3X;
            break;
        case 4:
        case 5:
            return;
        case 6:
            reg = &reg_G2S_DB_BG2X;
            break;
        case 7:
            reg = &reg_G2S_DB_BG3X;
            break;
    }
    matrix = gBgAffineMgr->mCurrentMatrices.mMatrices[layer];
    refX = matrix.mUnk_00[0] * -128 + matrix.mUnk_00[1] * -96 + (gBgAffineMgr->mCurrentScrollX.mValues[layer] << 12);
    *reg = (refX >> 4) + (shift << 7);
}

void ApplyLineScrollWave(s32 line, s32 layer) {
    s32 *params = &gLineScrollLayers[layer].mOffset;
    if (params[1] <= 0) {
        return;
    }
    if (line == 0) {
        params[0] = params[0] + params[2];
    }
    s32 phase = (line + params[0]) << params[3];
    while (phase > 192) {
        phase -= 192;
    }
    s32 radians = (phase * 0x3244) / 192;
    s32 amplitude = params[1] << 12;
    s32 sine;
    if (radians >= 0) {
        sine = gSinCosTable[(((radians << 16) / 0x6488 & 0xffff) >> 4) * 2];
    } else {
        sine = -gSinCosTable[(((-radians << 16) / 0x6488 & 0xffff) >> 4) * 2];
    }
    s32 shift = MUL_FIXED12_ROUNDED(amplitude, sine);
    if (GetLineScrollLayerAffine(layer) == 0) {
        WriteShiftedBgOffset(layer, shift >> 12, 0);
    } else {
        WriteShiftedBgAffineX(layer, shift >> 12);
    }
}
