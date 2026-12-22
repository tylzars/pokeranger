#include "ov008/code_020fa3a0_ov008.h"
#include "ov008/code_020fbe64.h"
#include "main/code_020b6508.h"
#include "main/code_020b1064.h"
#include "main/code_020b7ce0.h"
#include "main/code_020b20b0.h"
#include "main/code_020a410c.h"
#include "main/code_02001af4.h"
#include "main/code_020201f0.h"
#include "main/code_020aef18.h"
#include "main/code_02073eb8.h"
#include "code_020c1734.h"
#include "code_020c39b8.h"
#include "registers.h"
#include "main/code_02001184.h"
#include "code_020c5094.h"
#include "main/code_020b44a0.h"

#pragma thumb off

ModeStaffroll::~ModeStaffroll() {
    u32 i;
    Unk020fc4f4B *e;
    for (i = 0; i < 12; i++) {
        e = (Unk020fc4f4B *) mUnk_48.mUnk_00[i];
        if (e != 0) {
            func_ov008_020fc560(&e->mUnk_18);
            func_ov008_020fc560(&e->mUnk_0c);
            func_ov008_020fc560(&e->mUnk_00);
            ::operator delete(e);
        }
    }
    func_020b20b0(mUnk_54);
    func_020b20b0(mUnk_58);
    func_020b20b0(mUnk_34);
    func_020b6750(data_020f5008, 27);
    func_020b6750(data_020f5008, 26);
    func_020b6750(data_020f5008, 34);
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
    func_020b7d1c(data_020f500c, 0);
    func_020b1074(1, 0);
    data_ov008_020fd320 = 0;
    func_020af21c(&mUnk_48);
    if (mUnk_44 != 0) {
        ::operator delete(mUnk_44);
    }
}

UnkStruct_0201e8d0B *ModeStaffroll::func_v118() {
    Unk02001af4 *r4;
    s32 q;
    s32 c;
    s32 h;
    u32 i;
    s32 w;
    s32 v;
    u32 r8;
    bool r9;
    u32 old = mUnk_40;
    u32 cur;
    mUnk_40 = old + 1;
    cur = mUnk_40;
    if (old < 120 && cur >= 120) {
        func_v84(0x441049, 0);
    }
    if (mUnk_40 >= 240 && mUnk_40 < 0x1860) {
        r4 = &data_020f1878->mUnk_1c;
        q = MUL_FIXED12_ROUNDED(mUnk_3c + 0x180, func_020c1734((mUnk_40 - 240) << 12, 0x01770000));
        for (c = 100; c > 0; c--) {
            if (func_020a5a10(data_020f4fb0, c) != 0) {
                break;
            }
        }
        v = (c << 12) / 100;
        r8 = func_02001af4(r4) != 0;
        r9 = func_02001af8(r4) != 0;
        if (mUnk_40 > 0x17e8) {
            r8 = 0;
            v = 0;
        }
        w = r4->mUnk_04 + (q - 192);
        h = r4->mUnk_02;
        for (i = 0; i < mUnk_38; i++) {
            func_ov008_020fc1e4(&mUnk_34[i], h, w, r8, r9, 128, q - 96, v);
        }
    }
    if (mUnk_40 == 0x1a4e) {
        func_02020214(this, 60);
        func_020201f0(this, 60);
    }
    return mUnk_40 >= 0x1a8a ? data_020f18d8 : 0;
}

void ModeStaffroll::func_v119() {
    u32 r5;
    u32 v;
    u32 x = mUnk_40;
    if (x < 0x1860) {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        func_020b6714(data_020f5008, 40, 19);
        func_020b6714(data_020f5008, 44, 16);
        x = mUnk_40;
    }
    if (x >= 540 && x < 0x1860) {
        G3X_InitMtxStack();
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        reg_G3_COLOR = 0;
        reg_G3_TEXIMAGE_PARAM = 0x7ad00000;
        reg_G3_TEXPLTT_BASE = 0;
        reg_G3_POLYGON_ATTR = 0x001f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_TEXCOORD = 0x1000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_TEXCOORD = 0x0c001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_TEXCOORD = 0x0c000000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
        v = (mUnk_40 - 540) % 475;
        v = v > 0x1bd ? ((v - 0x1bd) * 31) / 30 : (v >= 30 ? 0 : 31 - (v * 31) / 30);
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x010000c0 | (v << 16);
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0x1000f000;
        reg_G3_VTX_16 = 0;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0xf000f000;
        reg_G3_END_VTXS = 0;
    }
    if (mUnk_40 >= 540 && mUnk_40 < 0x1860) {
        r5 = mUnk_40 - 540;
        if (r5 % 475 == 0) {
            func_ov008_020fbe94((Unk020fc4f4B *) mUnk_48.mUnk_00[r5 / 475]);
        }
    }
    if (mUnk_40 >= 0x1860 && mUnk_40 < 0x1a8a) {
        reg_G2_BLDCNT = 0;
        func_020b6714(data_020f5008, 40, 1);
        func_ov008_020fc8d8(mUnk_44, mUnk_40 - 0x1860);
    }
}

s32 func_ov008_020fa9d0(Unk020fa8b0B *a) {
    return a->mUnk_00 + (a->mUnk_08 >> 12);
}

s32 func_ov008_020fa9c0(Unk020fa8b0B *a) {
    return a->mUnk_04 + (a->mUnk_0c >> 12);
}

void func_ov008_020fa8b0(Unk020fa8b0A *a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l) {
    if (g == 0x100 || g == 0x300) {
        if (e == 3) {
            a->mUnk_00 = g | ((h | ((((c & 0xff) | (l << 25)) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        } else {
            a->mUnk_00 =
                g | ((h | ((((c & 0xff) | ((l << 25) | (i << 13))) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        }
    } else {
        if (e == 3) {
            a->mUnk_00 = g | ((h | ((((c & 0xff) | (e << 10))) | (f << 12))) | ((b & 0x1ff) << 16));
        } else {
            a->mUnk_00 = g | ((h | ((((c & 0xff) | (i << 13)) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        }
    }
    a->mUnk_04 = j | (d << 10) | (k << 12);
}
#pragma thumb on

#pragma thumb off

void func_ov008_020fa3a0() {
    u32 v1;
    u32 i;
    Unk020fa8b0B *p;
    u32 r7;
    u32 r6;
    s32 x;
    s32 y;
    r7 = 0;
    v1 = data_ov008_020fd320->mUnk_40;
    r6 = 0;
    x = MUL_FIXED12_ROUNDED(data_ov008_020fd320->mUnk_3c + 0x180, func_020c1734((v1 - 240) << 12, 0x01770000));
    for (i = 0; i < data_ov008_020fd320->mUnk_38; i++) {
        p = &data_ov008_020fd320->mUnk_34[i];
        if (p->mUnk_22 == 0) {
            y = p->mUnk_04 + (p->mUnk_0c >> 12);
            if (416 - x + y >= 0 && 384 - x + y <= 192 && r7 < 128) {
                Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                s32 a = func_ov008_020fa9d0(p);
                s32 b = func_ov008_020fa9c0(p);
                func_ov008_020fa8b0(q, (s16) a, (s16) (384 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                    (p->mUnk_18 >> 7) & 31);
            }
        } else {
            y = p->mUnk_04 + (p->mUnk_0c >> 12);
            if (384 - x + y <= 192 && r7 < 128) {
                if (y + 384 - x > 66) {
                    Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                    s32 a = func_ov008_020fa9d0(p);
                    s32 b = func_ov008_020fa9c0(p);
                    func_ov008_020fa8b0(q, (s16) a, (s16) (384 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                        (p->mUnk_18 >> 7) & 31);
                } else {
                    Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                    s32 a = func_ov008_020fa9d0(p);
                    s32 b = func_ov008_020fa9c0(p);
                    func_ov008_020fa8b0(q, (s16) a, (s16) (66 - y + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                        (p->mUnk_18 >> 7) & 31);
                }
            }
        }
        y = p->mUnk_04 + (p->mUnk_0c >> 12);
        if (408 - x + y >= 192 && 384 - x + y <= 384 && r6 < 128) {
            Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_54[r6++];
            s32 a = func_ov008_020fa9d0(p);
            s32 b = func_ov008_020fa9c0(p);
            func_ov008_020fa8b0(q, (s16) a, (s16) (192 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                (p->mUnk_18 >> 7) & 31);
        }
    }
    for (; r6 < 128; r6++) {
        data_ov008_020fd320->mUnk_54[r6].mUnk_00 = (data_ov008_020fd320->mUnk_54[r6].mUnk_00 & 0xc1fffcff) | 0x200;
    }
    for (; r7 < 128; r7++) {
        data_ov008_020fd320->mUnk_58[r7].mUnk_00 = (data_ov008_020fd320->mUnk_58[r7].mUnk_00 & 0xc1fffcff) | 0x200;
    }
    if (v1 == 0x1860) {
        reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    }
    DC_FlushRange(data_ov008_020fd320->mUnk_54, 0x400);
    if (v1 < 0x1860) {
        GXS_LoadOAM(data_ov008_020fd320->mUnk_54, 0, 0x400);
    } else {
        GX_LoadOAM(data_ov008_020fd320->mUnk_54, 0, 0x400);
    }
    DC_FlushRange(data_ov008_020fd320->mUnk_58, 0x400);
    if (v1 < 0x1860) {
        GX_LoadOAM(data_ov008_020fd320->mUnk_58, 0, 0x400);
    } else {
        GXS_LoadOAM(data_ov008_020fd320->mUnk_58, 0, 0x400);
    }
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
    func_ov008_020fc868(data_ov008_020fd320->mUnk_44, v1 - 0x1860);
}
#pragma thumb on
