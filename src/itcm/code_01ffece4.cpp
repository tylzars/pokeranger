#include "itcm/code_01ffece4.h"
#include "main/code_02066774.h"
#include "main/code_020f4730.h"
#include "registers.h"
#include "main/code_020904dc.h"

#pragma thumb off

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

// non-matching: size, frame: push of r4-r9 vs r4-sl; sub sp #4 vs no sub sp; the ldrh at +0x68: r6 vs r3; the ldr at
// +0xd4: r5 vs ip; the halfword values at +0x134: shifted at the use vs lsl and asr at +0x104; 4 bytes larger
extern "C" void func_01ffef2c(void *p) {
    Unk02090a0c *a = (Unk02090a0c *) p;
    s16 b;
    s16 c;
    s16 d;
    s16 e;
    u32 f;
    if (a->mUnk_33 != 0) {
        return;
    }
    f = a->mUnk_31;
    if (f == 0) {
        return;
    }
    if (data_020f4730 != 0 && data_020f4730->mUnk_00 != 0) {
        return;
    }
    if (data_020f472c != f) {
        reg_G3_POLYGON_ATTR = 0x130000c0 | (f << 16);
        data_020f472c = a->mUnk_31;
    }
    if (data_020f4728 != a->mUnk_20) {
        reg_G3_TEXIMAGE_PARAM =
            0x200f0000 | (a->mUnk_30_4 << 23) | (a->mUnk_30_0 << 20) | 0x4c000000 | (a->mUnk_20 >> 3);
        reg_G3_TEXPLTT_BASE = a->mUnk_22 >> 4;
        data_020f4728 = a->mUnk_20;
    }
    b = data_020f4730->mUnk_34[a->mUnk_32].mUnk_04 >> 8;
    c = data_020f4730->mUnk_34[a->mUnk_32].mUnk_08 >> 8;
    d = data_020f4730->mUnk_34[a->mUnk_32].mUnk_0c >> 8;
    e = data_020f4730->mUnk_34[a->mUnk_32].mUnk_10 >> 8;
    reg_G3_MTX_PUSH = 0;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = a->mUnk_04.x + a->mUnk_24;
    reg_G3_MTX_TRANS = a->mUnk_04.y - a->mUnk_28;
    reg_G3_MTX_TRANS = a->mUnk_04.z;
    reg_G3_MTX_MODE = 1;
    reg_G3_MTX_SCALE = a->mUnk_10;
    reg_G3_MTX_SCALE = a->mUnk_14;
    reg_G3_MTX_SCALE = a->mUnk_18;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_TEXCOORD = (u16) d | ((u16) e << 16);
    reg_G3_VTX_10 = 0;
    reg_G3_TEXCOORD = (u16) d | ((u16) c << 16);
    reg_G3_VTX_XY = a->mUnk_2e << 16;
    reg_G3_TEXCOORD = (u16) b | ((u16) c << 16);
    reg_G3_VTX_XY = a->mUnk_2c | (a->mUnk_2e << 16);
    reg_G3_TEXCOORD = (u16) b | ((u16) e << 16);
    reg_G3_VTX_XY = a->mUnk_2c;
    reg_G3_END_VTXS = 0;
    reg_G3_MTX_POP = 1;
}
