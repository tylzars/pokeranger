#include "ov008/code_020fb0c0_ov008.h"
#include "ov008/code_020fa3a0_ov008.h"
#include "ov008/code_020fbe64.h"
#include "ov008/code_020fc4f4.h"
#include "ov008/code_020fcb78.h"
#include "main/code_02006e80.h"
#include "main/code_02001af4.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
#include "main/code_02096248.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_02074ad4.h"
#include "main/code_02096610.h"
#include "main/code_02096524.h"
#include "main/code_020965f0.h"
#include "main/code_0209654c.h"
#include "main/code_02097160.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b6714.h"
#include "main/code_020d93b4.h"
#include "main/code_020dac8c.h"
#include "code_020c1f28.h"
#include "code_020c39b8.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "code_020c5678.h"
#include "code_020c54f0.h"
#include "vram_load_3d_graphics.h"
#include "display_blend_affine_setup.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "ov008/code_020fa8b0.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020a2fb4.h"
#include "main/code_020878ac.h"

extern s16 data_020df688[];

#pragma thumb off

static inline s32 func_ov008_020fb0c0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_ov008_020fb0c0_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const u8 *u;
    Unk020f4fd0 *g;
    UnkStruct_020e89dc *e;
    s32 i;
    Unk02096248B *r;
    g = data_020f4fd0;
    if (g->mUnk_00 == 0) {
        e = data_ov008_020fcfac;
        for (i = 0; i < 1; i++) {
            if (data_ov008_020fcfac[i].mUnk_00 == 0) {
                e = &data_ov008_020fcfac[i];
                break;
            }
        }
        r = func_020b2118(12);
        if (r != 0) {
            u8 b = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f, u);
            n = func_020b4554(&f);
            r->mUnk_00 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, n);
            func_020b45b8(&f, (u8 *) s);
            n = func_020b4554(&f);
            r->mUnk_04 = (u8 *) func_020b20e8(n);
            func_020b44a0(&f, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, n);
            if (func_ov008_020fb0c0_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g->mUnk_00 = r;
    }
    return g;
}

// non-matching: size: the local at fp+108 vs fp+96; the local at fp+104 vs fp+92; 16 stores to fp+16..fp+96 vs 14
// stores to fp+16..fp+88; 0xdf0 bytes vs 0xda4; 331 words differ (first +0x150)
ModeStaffroll::ModeStaffroll() {
    Unk020fc4f4G m[3];
    u32 *r7;
    u32 *r3;
    u16 **t1;
    u16 **t2;
    void *b3;
    u8 *s;
    u32 n;
    u32 i;
    u32 j;
    u32 k;
    s32 a0;
    s32 b0;
    s32 v1;
    s32 v2;
    s32 w;
    s32 d;
    s32 cnt;
    s16 x;
    s16 y;
    s16 z;
    u16 c;
    u16 *p;
    mUnk_40 = 0;
    mUnk_44 = 0;
    mUnk_48.mUnk_00 = 0;
    Unk020a9b4cA *p0 = &mUnk_48;
    p0->mUnk_04 = 0;
    p0->mUnk_08 = 0;
    mUnk_54 = (Unk020fa8b0A *) func_020b20e8(0x400);
    mUnk_58 = (Unk020fa8b0A *) func_020b20e8(0x400);
    data_ov008_020fd320 = this;
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    func_0201ef40(&(Unk0201f034 &) *this);
    func_0201f114(&(Unk0201f034 &) *this, 4);
    func_0201f0f4(&(Unk0201f034 &) *this, 2);
    func_0201f054(&(Unk0201f034 &) *this, 8);
    func_0201f0b4(&(Unk0201f034 &) *this, 1);
    func_0201f094(&(Unk0201f034 &) *this, 16);
    GX_SetGraphicsMode(1, 0, 1);
    func_020b6714(data_020f5008, 50, 0x00200010);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x00200010;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x84;
    reg_G2_BG0CNT = reg_G2_BG0CNT & ~3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~0xe000;
    r7 = (u32 *) func_020b20e8(0x9880);
    Unk020f4fd0 g;
    Unk02096248 font;
    Unk020b4f84 u;
    u32 buf[32];
    FSFile f1;
    FSFile f2;
    FSFile f3;
    Unk020f4fd0 *gp = func_ov008_020fb0c0_inline2();
    func_02096468(&font, gp->mUnk_00);
    for (i = 0; i < 0x131; i++) {
        func_02096610(&font, 1, 2, (u32 *) ((u8 *) r7 + i * 128));
        func_02096524(&font);
        func_020965f0(&font, 1, 1);
        c = i + 32;
        if (c == 94) {
            c = 0x1a9;
        }
        func_0209654c(&font, c);
        func_02096610(&font, 1, 2, buf);
        func_02096524(&font);
        for (j = 0; j < 32; j++) {
            s32 t = ((j << 12) & 0xffff) >> 4;
            a0 = data_020df688[t * 2 + 1];
            b0 = data_020df688[t * 2];
            if (a0 > 0x800) {
                a0 = 1;
            } else if (a0 < -0x800) {
                a0 = -1;
            } else {
                a0 = 0;
            }
            if (b0 > 0x800) {
                b0 = 1;
            } else if (b0 < -0x800) {
                b0 = -1;
            } else {
                b0 = 0;
            }
            func_020965f0(&font, a0 + 1, b0 + 1);
            c = i + 32;
            if (c == 94) {
                c = 0x1a9;
            }
            func_0209654c(&font, c);
            for (k = 0; k < 128; k++) {
                ((u8 *) r7)[i * 128 + k] |= (((u8 *) buf)[k] << 1) & 0xff;
            }
        }
    }
    DC_FlushRange(r7, 0x9880);
    GX_LoadOBJ(r7, 0, 0x9880);
    GXS_LoadOBJ(r7, 0, 0x9880);
    func_020b20b0(r7);
    u16 pal[4] = {0, 0x7fff, 0x318c, 0x7fff};
    func_020b6674(data_020f5008, 55, (s32) pal, 0, 8);
    func_020b6674(data_020f5008, 104, (s32) pal, 0, 8);
    for (i = 0; i < 128; i += 4) {
        v1 = data_020df688[((i << 9) >> 4) * 2];
        v2 = data_020df688[((i << 9) >> 4) * 2 + 1];
        ((s16 *) (mUnk_54 + i))[3] = (v2 << 12) >> 16;
        ((s16 *) (mUnk_54 + i))[7] = (-v1 << 12) >> 16;
        ((s16 *) (mUnk_54 + i))[11] = (v1 << 12) >> 16;
        ((s16 *) (mUnk_54 + i))[15] = (v2 << 12) >> 16;
        ((s16 *) (mUnk_58 + i))[3] = (v2 << 12) >> 16;
        ((s16 *) (mUnk_58 + i))[7] = (-v1 << 12) >> 16;
        ((s16 *) (mUnk_58 + i))[11] = (v1 << 12) >> 16;
        ((s16 *) (mUnk_58 + i))[15] = (v2 << 12) >> 16;
    }
    VBlankIntrWait();
    func_020b46d8(&f1, data_ov008_020fd1b4);
    n = func_020b4554(&f1);
    r7 = (u32 *) func_020b20e8(n * 1);
    func_020b44a0(&f1, r7, 0);
    DC_FlushRange(r7, func_020b4554(&f1));
    GX_BeginLoadTex();
    GX_LoadTex(r7, 0, func_020b4554(&f1));
    GX_EndLoadTex();
    func_020b20b0(r7);
    func_020b46d8(&f2, data_ov008_020fd1d4);
    n = func_ov008_020fc4fc(func_020b4554(&f2));
    r7 = (u32 *) func_020b20e8(n * 1);
    func_020b44a0(&f2, r7, 0);
    DC_FlushRange(r7, func_020b4554(&f2));
    GX_BeginLoadTexPltt();
    func_020c5548(r7, 0, func_ov008_020fc4fc(func_020b4554(&f2)));
    func_020c54f0();
    func_020b20b0(r7);
    if (func_ov008_020fb0c0_inline(&f2) != 0) {
        FS_CloseFile(&f2);
    }
    if (func_ov008_020fb0c0_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    func_020b46d8(&f3, data_ov008_020fd1f4);
    b3 = func_020b20e8(func_020b4554(&f3) * 1);
    func_020b44a0(&f3, b3, 0);
    n = func_020b4554(&f3);
    func_020b5124(&u);
    func_020b5148(&u, b3, n);
    t1 = (u16 **) func_020b4fb0(&u, data_ov008_020fd210);
    t2 = (u16 **) func_020b4fb0(&u, data_ov008_020fd21c);
    cnt = 0;
    i = 0;
    while (t1[i] != 0 && *t1[i] != 0) {
        for (j = 0; t1[i][j] != 0; j++) {
            if (t1[i][j] != 32) {
                cnt++;
            }
        }
        for (j = 0; t2[i][j] != 0; j++) {
            if (t2[i][j] != 32 && t2[i][j] != 10) {
                cnt++;
            }
        }
        i++;
    }
    mUnk_38 = cnt;
    mUnk_34 = (Unk020fa8b0B *) __cxa_vec_new(mUnk_38, 0x24, 0, (void (*)(void *)) func_ov008_020fbe64, 0);
    k = 0;
    y = 0;
    i = 0;
    while (t1[i] != 0 && *t1[i] != 0) {
        w = 0;
        for (j = 0; t1[i][j] != 0; j++) {
            w += func_02096248(&font, t1[i][j]) + 1;
        }
        x = (256 - w) / 2;
        for (j = 0; t1[i][j] != 0; j++) {
            c = t1[i][j];
            if (c == 32 || c == 95) {
                x += 10;
            } else {
                u8 e = 1;
                if (t1[i + 1] != 0 && *t1[i + 1] != 0) {
                    e = 0;
                }
                new (&mUnk_34[k++]) Unk020fa8b0B(x, y, c == 95 ? 32 : c, e);
                x = x + func_02096248(&font, c) + 1;
            }
        }
        p = t2[i];
        y += 30;
        while (*p != 0) {
            d = 0;
            for (j = 0; p[j] != 10 && p[j] != 32 && p[j] != 0; j++) {
                d += func_02096248(&font, p[j]) + 1;
            }
            if (p[j] == 32) {
                z = 123 - d;
                for (j = 0; p[j] != 32; j++) {
                    c = p[j];
                    new (&mUnk_34[k++]) Unk020fa8b0B(z, y, c == 95 ? 32 : c, 0);
                    z = z + func_02096248(&font, c) + 1;
                }
                p = p + (j + 1);
                x = 133;
            } else {
                x = (256 - d) / 2;
            }
            for (j = 0; p[j] != 10 && p[j] != 0; j++) {
                c = p[j];
                new (&mUnk_34[k++]) Unk020fa8b0B(x, y, c == 95 ? 32 : c, 0);
                x = x + func_02096248(&font, c) + 1;
            }
            while (*p != 10 && *p != 0) {
                p++;
            }
            while (*p == 10) {
                y += 24;
                p++;
            }
        }
        y += 88;
        i++;
    }
    mUnk_3c = y;
    func_020b20b0(b3);
    if (func_ov008_020fb0c0_inline(&f3) != 0) {
        FS_CloseFile(&f3);
    }
    m[1] = *(Unk020fc4f4G *) func_020d93b4(&m[0], 1);
    n = mUnk_48.mUnk_04;
    if (n < 12) {
        func_ov008_020fc510(&mUnk_48, 12 - n, m[1]);
    } else if (n > 12) {
        func_020d93b4(&m[2], 1);
        mUnk_48.mUnk_04 = mUnk_48.mUnk_04 - (n - 12);
    }
    for (i = 0; i < 12; i++) {
        Unk020fc4f4B *q = (Unk020fc4f4B *) func_020b2118(0x24);
        if (q != 0) {
            q = func_ov008_020fbf0c(q, i);
        }
        mUnk_48.mUnk_00[i] = (Unk020a9b4cB *) q;
    }
    VBlankIntrWait();
    GX_DispOn();
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT | 0x10000;
    G3X_InitMtxStack();
    G2x_SetBlendBrightnessExt_(&reg_G2_BLDCNT, 1, 2, 25, 10, 0);
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 0, 0x7fff, 0, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    {
        Unk020fb0c0A h;
        void *q = func_020b2118(1);
        if (q != 0) {
            q = func_ov008_020fcb78(q);
        }
        h.mUnk_00 = q;
        h.mUnk_00 = 0;
        h.mUnk_08 = q;
        h.mUnk_04 = q;
        if (mUnk_44 != q) {
            if (mUnk_44 != 0) {
                func_020b20cc(mUnk_44);
            }
            mUnk_44 = h.mUnk_04;
        }
        if (h.mUnk_00 != 0) {
            func_020b20cc(h.mUnk_00);
        }
    }
    func_020202dc(this, 60);
    func_02020294(this, 60);
    func_020b1074(1, func_ov008_020fa3a0);
    func_02001ab8(&data_020f1878->mUnk_1c);
    data_020f1878->mUnk_1c.mUnk_00 = 0;
    data_020f1878->mUnk_1c.mUnk_01 = data_020f1878->mUnk_1c.mUnk_00;
}
