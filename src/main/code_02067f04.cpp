#include "main/code_02067f04.h"
#include "main/code_02067a20.h"
#include "main/code_02066e28.h"
#include "main/code_020b2bb8.h"
#include "main/code_020b2bd4.h"
#include "registers.h"

#pragma thumb off

static const s16 gBeamJitterByVariant[8] = {
    0x0400, 0x0800, 0x0000, 0x1000, 0x1400, 0x1400, 0x1400, 0x0000,
};

static inline void func_02067f04_inline(s32 a, s32 b) {
    reg_G3_TEXCOORD = (u16) (s16) (a >> 8) | ((u16) (s16) (b >> 8) << 16);
}

static inline void func_02067f04_inline2(s16 a, s16 b, s16 c) {
    reg_G3_VTX_16 = (u16) a | ((u16) b << 16);
    reg_G3_VTX_16 = (u16) c;
}

static inline void func_02067f04_inline3(s16 a, s16 b) {
    reg_G3_VTX_XZ = (u16) a | ((u16) b << 16);
}

static inline void func_02067f04_inline4(s32 a, s32 b, s32 c) {
    reg_G3_MTX_TRANS = a;
    reg_G3_MTX_TRANS = b;
    reg_G3_MTX_TRANS = c;
}

static inline s32 func_02067f04_inline5(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s16 func_02067f04_inline6(s32 a) {
    return data_020df688[(a >> 4) * 2];
}

static inline s16 func_02067f04_inline7(s32 a) {
    return data_020df688[(a >> 4) * 2 + 1];
}

static inline void func_02067f04_inline8() {
    reg_G3_MTX_PUSH = 0;
}

static inline void func_02067f04_inline9(s32 a) {
    reg_G3_BEGIN_VTXS = a;
}

static inline void func_02067f04_inline10() {
    reg_G3_END_VTXS = 0;
}

static inline void func_02067f04_inline11(s32 a) {
    reg_G3_MTX_POP = a;
}

void DrawJaggedBeamEffect(Unk02068fa4 *effect) {
    Unk02068fa4_B *params = &effect->mUnk_3c;
    Unk020b2bfc random(params->mUnk_10);
    u32 texAddress;
    s32 stepZ;
    s32 lowField;
    u32 plttAddress;
    s32 posX;
    s32 textureIndex;
    s32 one;
    s32 texHeight;
    s32 angle;
    s32 texT;
    s32 posZ;
    s32 midField;
    s32 stepX;
    s16 sideZ;
    s32 highField;
    Unk020f46b0 *effects;

    lowField = 1;
    texHeight = 16;
    midField = 0;
    highField = 0;
    effects = data_020f46b0;
    one = 1;

    switch (params->mUnk_c_0) {
        case 0:
            textureIndex = one;
            break;
        case 2:
            textureIndex = 3;
            break;
        case 1:
            textureIndex = 2;
            texHeight = 32;
            lowField = textureIndex;
            midField = textureIndex;
            highField = one;
            break;
        case 3:
            textureIndex = 4;
            lowField = 2;
            midField = one;
            break;
        case 4:
            textureIndex = 5;
            lowField = 3;
            midField = 2;
            texHeight = 32;
            highField = one;
            break;
        case 5:
        case 6:
            textureIndex = 6;
            highField = one;
            lowField = 3;
            midField = 2;
            texHeight = 32;
            break;
        case 7:
            textureIndex = 8;
            break;
    }
    func_02066f78(effects, textureIndex, &texAddress, &plttAddress);

    reg_G3_TEXIMAGE_PARAM =
        (texAddress >> 3) | 0xc000000 | (lowField << 20) | (midField << 23) | 0xb0000 | (highField << 29);
    if (params->mUnk_c_4 == 0) {
        reg_G3_TEXPLTT_BASE = plttAddress >> 4;
    } else if (params->mUnk_c_0 == 1) {
        reg_G3_TEXPLTT_BASE = func_02066ef0(effects, 1) >> 4;
    } else {
        reg_G3_TEXPLTT_BASE = func_02066ef0(effects, 0) >> 4;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x140000c0 | (params->mUnk_1a << 16);

    s32 texS;
    s16 width;
    s32 length;
    s32 segmentZ;
    s32 dirX;
    s16 sideX;
    s32 rest;
    s32 dirZ;
    u32 roll;
    s32 stepLength;
    s16 jitterZ;
    s16 jitterX;
    posX = params->mUnk_00;
    posZ = params->mUnk_08;
    jitterX = 0;
    jitterZ = 0;
    width = params->mUnk_16;
    texS = ((params->mUnk_0d << 2) & 0x3f) << 12;
    sideX = ((s64) func_02067f04_inline6(params->mUnk_12) * width + 0x800) >> 12;
    sideZ = func_02067f04_inline5(width, (s16) -func_02067f04_inline7(params->mUnk_12));
    length = 0x1000;
    dirX = func_02067f04_inline5(length, func_02067f04_inline7(params->mUnk_12));
    dirZ = func_02067f04_inline5(length, func_02067f04_inline6(params->mUnk_12));
    texT = (texHeight << 12) + 0x800;
    func_02067f04_inline8();
    func_02067f04_inline9(1);
    func_02067f04_inline4(posX, params->mUnk_04, posZ);
    func_02067f04_inline(texS, -0x800);
    s32 edgeX = sideX;
    s32 edgeZ = sideZ;
    func_02067f04_inline2(dirX + edgeX, 0, dirZ + edgeZ);
    func_02067f04_inline(texS, texT);
    segmentZ = posZ + dirZ;
    posX += dirX;
    texS -= 0x8000;
    edgeX = -edgeX;
    edgeZ = -edgeZ;
    func_02067f04_inline3(dirX + edgeX, dirZ + edgeZ);
    func_02067f04_inline(texS, texT);
    func_02067f04_inline3(0, 0);
    func_02067f04_inline(texS, -0x800);
    func_02067f04_inline3(0, 0);
    func_02067f04_inline10();
    func_02067f04_inline11(1);
    while (length < *(s32 *) &params->mUnk_1c - 0x2000) {
        roll = func_020b2bd4(&random, 16);
        stepLength = (roll << 11 >> 4) + 0x1000;
        stepX = func_02067f04_inline5(func_02067f04_inline7(params->mUnk_12), stepLength);
        stepZ = func_02067f04_inline5(func_02067f04_inline6(params->mUnk_12), stepLength);
        func_02067f04_inline8();
        func_02067f04_inline9(1);
        func_02067f04_inline4(posX, params->mUnk_04, segmentZ);
        func_02067f04_inline(texS, -0x800);
        func_02067f04_inline2(sideX + jitterX, 0, sideZ + jitterZ);
        func_02067f04_inline(texS, texT);
        func_02067f04_inline3(jitterX - sideX, jitterZ - sideZ);
        texS -= stepLength << 3;
        s16 jitter = (gBeamJitterByVariant[params->mUnk_c_0] * func_020b2bb8(&random, 16)) >> 4;
        length += stepLength;
        jitterX = func_02067f04_inline5(jitter, func_02067f04_inline6(params->mUnk_12));
        jitterZ = func_02067f04_inline5(jitter, -func_02067f04_inline7(params->mUnk_12));
        func_02067f04_inline(texS, texT);
        func_02067f04_inline3(stepX + (jitterX - sideX), stepZ + (jitterZ - sideZ));
        func_02067f04_inline(texS, -0x800);
        posX += stepX;
        func_02067f04_inline3(stepX + (sideX + jitterX), stepZ + (sideZ + jitterZ));
        segmentZ += stepZ;
        func_02067f04_inline10();
        func_02067f04_inline11(1);
    }
    rest = params->mUnk_1c - length;
    if (rest > 0) {
        angle = params->mUnk_12;
        stepZ = func_02067f04_inline5(func_02067f04_inline6(angle), rest);
        func_02067f04_inline8();
        func_02067f04_inline9(1);
        func_02067f04_inline4(posX, params->mUnk_04, segmentZ);
        func_02067f04_inline(texS, -0x800);
        func_02067f04_inline2(sideX + jitterX, 0, sideZ + jitterZ);
        func_02067f04_inline(texS, texT);
        texS -= rest << 3;
        func_02067f04_inline3(jitterX - sideX, jitterZ - sideZ);
        stepX = func_02067f04_inline5(func_02067f04_inline7(angle), rest);
        func_02067f04_inline(texS, texT);
        func_02067f04_inline3(stepX, stepZ);
        func_02067f04_inline(texS, -0x800);
        func_02067f04_inline3(stepX, stepZ);
        func_02067f04_inline10();
        func_02067f04_inline11(1);
    }
}
