#include "main/code_020555a8.h"
#include "main/code_020b20e8.h"
#include "main/code_02006e80.h"
#include "main/code_0201d69c.h"
#include "main/code_020878ac.h"
#include "cpu_copy_fill_2.h"
#include "code_020c833c.h"

#pragma thumb on

enum Unk020555a8A { Unk020555a8A_0 };

MapBg::MapBg(Unk02096248C *b) {
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 i;
    s32 j;
    s32 k;
    Unk02096248D t;
    mUnk_0c = 0;
    mUnk_10 = *b;
    mUnk_40 = 0;
    mUnk_41 = 1;
    mUnk_42 = 1;
    mUnk_43 = 1;
    mUnk_44 = 0;
    mUnk_58 = 0;
    mUnk_5a = 0;
    mUnk_60 = 0;
    mUnk_64 = 0;
    mUnk_68 = 0;
    mUnk_74 = 0;
    mUnk_78 = 0;
    mUnk_7c = 0;
    mUnk_80 = 0;
    mUnk_8c = 0;
    mUnk_90 = 0;
    mUnk_94 = 0;
    mUnk_d8 = 0x7fff;
    mUnk_dc = 0;
    mUnk_e0 = 0x1000;
    Unk02096248E *p = mUnk_f8;
    do {
        p->mUnk_34 = 0;
        p->mUnk_30 = p->mUnk_34;
        p->mUnk_38 = 0;
        p++;
    } while (p != &mUnk_f8[16]);
    func_0205539c(this, b->mUnk_02, 0x40, 0x40, 0x10000);
    if (mUnk_10.mUnk_01 != 0) {
        mUnk_64 = func_020b20e8(2);
        *(s16 *) mUnk_64 = 0;
        DC_FlushRange(mUnk_64, 1);
        mUnk_68 = func_020b20e8(0x80);
        for (c = 0; c < 32; c++) {
            ((s16 *) mUnk_68)[c] = 0;
        }
        DC_FlushRange(mUnk_68, 32);
        mUnk_88 = mUnk_64;
        mUnk_70 = mUnk_68;
    } else if (((const Unk02096248C *) &mUnk_10)->mUnk_28 == 0) {
        mUnk_e4.mUnk_00 = 0;
        mUnk_e4.mUnk_02 = 0xff;
        mUnk_e4.mUnk_0c[1] = 0;
        mUnk_e4.mUnk_0c[0] = mUnk_e4.mUnk_0c[1];
        mUnk_e4.mUnk_0c[2] = 15;
        mUnk_e4.mUnk_0c[3] = 31;
        mUnk_e4.mUnk_04[1] = 0;
        mUnk_e4.mUnk_04[0] = mUnk_e4.mUnk_04[1];
        mUnk_e4.mUnk_04[2] = mUnk_10.mUnk_20 - 1;
        mUnk_e4.mUnk_04[3] = mUnk_10.mUnk_22 - 1;
        if (mUnk_10.mUnk_00 != 0) {
            t = mUnk_e4;
        } else {
            t = func_02055b20(mUnk_10.mUnk_2c, mUnk_10.mUnk_20, mUnk_10.mUnk_10);
        }
        if (((const Unk02096248D *) &t)->mUnk_0c[0] != -1) {
            mUnk_e4.mUnk_0c[0] = t.mUnk_0c[0];
            mUnk_e4.mUnk_0c[1] = t.mUnk_0c[1];
            mUnk_e4.mUnk_0c[2] = t.mUnk_0c[2];
            mUnk_e4.mUnk_0c[3] = t.mUnk_0c[3];
            d = mUnk_e4.mUnk_0c[2] - mUnk_e4.mUnk_0c[0] + 1;
            e = mUnk_e4.mUnk_0c[3] - mUnk_e4.mUnk_0c[1] + 1;
            f = mUnk_10.mUnk_10;
            f = f * (d * e);
            mUnk_60 = func_020b20e8(f);
            if (d == 16) {
                MI_CpuCopy8((u8 *) mUnk_10.mUnk_08 + mUnk_10.mUnk_10 * (mUnk_e4.mUnk_0c[0] + mUnk_e4.mUnk_0c[1] * 16),
                            mUnk_60, f);
            } else {
                for (c = 0; c < e; c++) {
                    MI_CpuCopy8((u8 *) mUnk_10.mUnk_08 +
                                    mUnk_10.mUnk_10 * (mUnk_e4.mUnk_0c[0] + (mUnk_e4.mUnk_0c[1] + c) * 16),
                                (u8 *) mUnk_60 + mUnk_10.mUnk_10 * (c * d), d * mUnk_10.mUnk_10);
                }
            }
            DC_FlushRange(mUnk_60, f);
        } else {
            mUnk_60 = 0;
        }
        if (((const Unk02096248D *) &t)->mUnk_00 != -1) {
            mUnk_e4.mUnk_00 = t.mUnk_00;
            mUnk_e4.mUnk_02 = t.mUnk_02;
            g = (mUnk_e4.mUnk_02 - mUnk_e4.mUnk_00 + 1) * 2;
            mUnk_64 = func_020b20e8(g * 2);
            MI_CpuCopy8((u8 *) mUnk_10.mUnk_14 + mUnk_e4.mUnk_00, mUnk_64, g);
            DC_FlushRange(mUnk_64, g);
        } else {
            mUnk_64 = 0;
        }
        if (((const Unk02096248D *) &t)->mUnk_04[0] != -1) {
            mUnk_e4.mUnk_04[0] = t.mUnk_04[0];
            mUnk_e4.mUnk_04[1] = t.mUnk_04[1];
            mUnk_e4.mUnk_04[2] = t.mUnk_04[2];
            mUnk_e4.mUnk_04[3] = t.mUnk_04[3];
            h = mUnk_e4.mUnk_04[2] - mUnk_e4.mUnk_04[0] + 1;
            i = mUnk_e4.mUnk_04[3] - mUnk_e4.mUnk_04[1] + 1;
            j = h * i * 2;
            mUnk_68 = func_020b20e8(j * 2);
            if (h == mUnk_10.mUnk_20) {
                MI_CpuCopy8((u8 *) mUnk_10.mUnk_1c + (mUnk_e4.mUnk_04[0] + mUnk_e4.mUnk_04[1] * mUnk_10.mUnk_20) * 2,
                            mUnk_68, j);
            } else {
                for (c = 0; c < i; c++) {
                    MI_CpuCopy8((u8 *) mUnk_10.mUnk_1c +
                                    (mUnk_e4.mUnk_04[0] + mUnk_10.mUnk_20 * (mUnk_e4.mUnk_04[1] + c)) * 2,
                                (u8 *) mUnk_68 + c * h * 2, h * 2);
                }
            }
            DC_FlushRange(mUnk_68, j);
        } else {
            mUnk_68 = 0;
        }
        if (mUnk_10.mUnk_00 != 0) {
            mUnk_6c = mUnk_60;
            mUnk_88 = mUnk_64;
            mUnk_70 = mUnk_68;
        } else {
            mUnk_6c = (void *) mUnk_10.mUnk_08;
            mUnk_88 = (void *) mUnk_10.mUnk_14;
            mUnk_70 = (void *) mUnk_10.mUnk_1c;
        }
    } else {
        c = mUnk_10.mUnk_28 * 8;
        mUnk_84 = 256 / c;
        mUnk_86 = 192 / c;
        while (mUnk_10.mUnk_28 * (mUnk_10.mUnk_28 * ((mUnk_84 + 1) * (mUnk_86 + 1))) < 0x400) {
            mUnk_84++;
            mUnk_86++;
        }
        c = (mUnk_84 * mUnk_86) * 2;
        mUnk_78 = func_020b20e8(c);
        mUnk_7c = func_020b20e8(c);
        c = mUnk_10.mUnk_24 * mUnk_10.mUnk_26;
        mUnk_80 = (s16 *) func_020b20e8(c * 2);
        for (d = 0; d < c; d++) {
            mUnk_80[d] = -1;
        }
        c = c * mUnk_10.mUnk_28;
        mUnk_74 = func_020b20e8(mUnk_10.mUnk_28 * c * 2);
        mUnk_88 = (void *) mUnk_10.mUnk_14;
    }
    k = 0;
    if (mUnk_10.mUnk_01 == 0) {
        if (mUnk_10.mUnk_28 == 0 || mUnk_10.mUnk_28 > 0) {
            s32 m;
            s32 v;
            s32 u;
            s32 r;
            s32 w;
            u16 *q;
            s32 n;
            m = 31;
            q = (u16 *) ((u8 *) mUnk_10.mUnk_14 + 2);
            n = (u32) mUnk_10.mUnk_18 >> 1;
            s32 x = 31;
            s32 y = 31;
            s32 z = 31;
            for (c = 1; c < n; c++, q++) {
                u = *q;
                v = u & x;
                w = (u >> 5) & y;
                r = (u >> 10) & z;
                if (v > w) {
                    if (v <= r) {
                        v = r;
                    }
                } else {
                    if (w <= r) {
                        w = r;
                    }
                    v = w;
                }
                if (m > v) {
                    m = v;
                    k = c;
                }
            }
        }
    }
    u8 *o = mUnk_98;
    for (Unk020555a8A l = Unk020555a8A_0; (u32) l < 0x40; l = (Unk020555a8A) (l + 1)) {
        *o = k;
        o++;
    }
    mUnk_dc = func_020b20e8(mUnk_10.mUnk_18 & ~1);
    MIi_CpuCopy16((u8 *) mUnk_10.mUnk_14, mUnk_dc, mUnk_10.mUnk_18);
}
