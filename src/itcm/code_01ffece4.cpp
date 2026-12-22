#include "itcm/code_01ffece4.h"
#include "main/code_02066774.h"
#include "main/code_02066e28.h"
#include "main/code_020f4730.h"
#include "registers.h"
#include "main/code_020904dc.h"

#pragma thumb off

static inline void func_01ffef2c_inline(s32 v1, s32 v2, s32 v3, s32 v4, s32 v5, s32 v6, s32 v7, u32 v8) {
    reg_G3_TEXIMAGE_PARAM =
        (v8 >> 3) | (v1 << 26) | (v2 << 30) | (v3 << 20) | (v4 << 23) | (v5 << 16) | (v6 << 18) | (v7 << 29);
}

static inline void func_01ffef2c_inline2(u32 addr) {
    reg_G3_TEXPLTT_BASE = addr >> 4;
}

static inline void func_01ffef2c_inline3(s32 x, s32 y, s32 z) {
    reg_G3_MTX_TRANS = x;
    reg_G3_MTX_TRANS = y;
    reg_G3_MTX_TRANS = z;
}

static inline void func_01ffef2c_inline4(s32 x, s32 y, s32 z) {
    reg_G3_MTX_SCALE = x;
    reg_G3_MTX_SCALE = y;
    reg_G3_MTX_SCALE = z;
}

static inline void func_01ffef2c_inline5(s16 s, s16 t) {
    reg_G3_TEXCOORD = (u16) s | ((u16) t << 16);
}

static inline void func_01ffef2c_inline6(s16 x, s16 y) {
    reg_G3_VTX_XY = (u16) x | ((u16) y << 16);
}

extern "C" void func_01ffef2c(void *p) {
    Unk02090a0c *a = (Unk02090a0c *) p;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    u32 f;
    if (a->mUnk_33 != 0) {
        return;
    }
    f = a->mAlpha;
    if (f == 0) {
        return;
    }
    if (data_020f4730 != 0 && data_020f4730->mUnk_00 != 0) {
        return;
    }
    if (gLastShadowAlpha != f) {
        reg_G3_POLYGON_ATTR = 0x130000c0 | (f << 16);
        gLastShadowAlpha = a->mAlpha;
    }
    if (gLastShadowTexture != a->mTextureAddress) {
        func_01ffef2c_inline(3, 1, a->mSizeShiftS, a->mSizeShiftT, 3, 3, 1, a->mTextureAddress);
        func_01ffef2c_inline2(a->mPaletteAddress);
        gLastShadowTexture = a->mTextureAddress;
    }
    b = data_020f4730->mUnk_34[a->mSizeClass].mUnk_04 >> 8;
    c = data_020f4730->mUnk_34[a->mSizeClass].mUnk_08 >> 8;
    d = data_020f4730->mUnk_34[a->mSizeClass].mUnk_0c >> 8;
    e = data_020f4730->mUnk_34[a->mSizeClass].mUnk_10 >> 8;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    func_01ffef2c_inline3(a->mUnk_04.x + a->mOffsetX, a->mUnk_04.y - a->mOffsetY, a->mUnk_04.z);
    reg_G3_MTX_MODE = 1;
    func_01ffef2c_inline4(a->mScaleX, a->mScaleY, a->mScaleZ);
    reg_G3_BEGIN_VTXS = 1;
    func_01ffef2c_inline5(d, e);
    reg_G3_VTX_10 = 0;
    func_01ffef2c_inline5(d, c);
    func_01ffef2c_inline6(0, a->mQuadHeight);
    func_01ffef2c_inline5(b, c);
    func_01ffef2c_inline6(a->mQuadWidth, a->mQuadHeight);
    func_01ffef2c_inline5(b, e);
    func_01ffef2c_inline6(a->mQuadWidth, 0);
    reg_G3_END_VTXS = 0;
    reg_G3_MTX_POP = 1;
}
extern "C" void func_01ffece4(s32 a, s32 b, s32 c) {
    u32 x, y;
    switch (a) {
        case 0:
            func_02066960(&x, &y);
            reg_G2_BG0OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
        case 1:
            func_0206691c(&x, &y);
            reg_G2_BG1OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
        case 2:
            func_020668d8(&x, &y);
            reg_G2_BG2OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
        case 3:
            func_02066894(&x, &y);
            reg_G2_BG3OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
        case 4:
            func_02066850(&x, &y);
            reg_G2S_DB_BG0OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
        case 5:
            func_0206680c(&x, &y);
            reg_G2S_DB_BG1OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
        case 6:
            func_020667c8(&x, &y);
            reg_G2S_DB_BG2OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
        case 7:
            func_02066784(&x, &y);
            reg_G2S_DB_BG3OFS = ((x + b) & 0x1ff) | (((y + c) << 16) & 0x1ff0000);
            break;
    }
}
