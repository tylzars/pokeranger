#include "ov008/code_020fa3a0_ov008.h"
#include "ov008/code_020fbe64.h"
#include "main/code_02006e80.h"
#include "main/code_02001af4.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
#include "main/code_02096248.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_0206fd84.h"
#include "main/code_02096af4.h"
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
#include "main/code_020b6508.h"
#include "main/code_020d93b4.h"
#include "main/code_020dac8c.h"
#include "code_020c1f28.h"
#include "code_020c39b8.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "code_020c52ec.h"
#include "display_blend_affine_setup.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_020201f0.h"
#include "main/code_020aef18.h"
#include "code_020c1734.h"
#include "code_020c5094.h"

extern s16 data_020df688[];

static ModeStaffroll *data_ov008_020fd320;

static char data_ov008_020fcf9c[] = "ptbl10x11.dat";
static char data_ov008_020fcf8c[] = "font10x11.dat";
static UnkStruct_020e89dc data_ov008_020fcfac[1] = {{0, data_ov008_020fcf8c, (s32) data_ov008_020fcf9c, 10, 14}};

#pragma thumb off

static inline s32 func_ov008_020fb0c0_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline Unk020f4fd0 *func_ov008_020fb0c0_inline2() {
    FSFile f;
    u32 n;
    s32 s;
    const char *u;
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
        r = (Unk02096248B *) ::operator new(12);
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
            func_020b45b8(&f, (const char *) s);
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

static inline u32 func_ov008_020fb0c0_inline3(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

static inline u32 func_ov008_020fb0c0_inline4(FSFile *f, s32 n) {
    return func_ov008_020fc4fc(func_020b4554(f)) * n;
}

static inline void func_ov008_020fb0c0_inline5(void **a, Unk020fb0c0A b) {
    void *p = b.mUnk_00;
    void *o = *a;
    if (o != b.mUnk_00) {
        if (o != 0) {
            ::operator delete(o);
        }
        *a = p;
    }
}

static inline void func_ov008_020fb0c0_inline6(Unk02001af4 *a) {
    a->mUnk_00 = 0;
    a->mUnk_01 = a->mUnk_00;
}

static inline void func_ov008_020fb0c0_inline7(Unk02096248 *a, u32 b) {
    if (b == 94) {
        b = 0x1a9;
    }
    func_0209654c(a, (u16) b);
}

ModeStaffroll::ModeStaffroll() {
    Unk020fc4f4G m[3];
    u8 *r7;
    void *b3;
    u16 **t1;
    u16 **t2;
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
    func_0201ef40(&(ModeBank &) *this);
    func_0201f114(&(ModeBank &) *this, 4);
    func_0201f0f4(&(ModeBank &) *this, 2);
    func_0201f054(&(ModeBank &) *this, 8);
    func_0201f0b4(&(ModeBank &) *this, 1);
    func_0201f094(&(ModeBank &) *this, 16);
    GX_SetGraphicsMode(1, 0, 1);
    func_020b6714(data_020f5008, 50, 0x00200010);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x00200010;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x84;
    reg_G2_BG0CNT = reg_G2_BG0CNT & ~3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & ~0xe000;
    r7 = (u8 *) func_020b20e8(0x9880);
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
        func_02096610(&font, 1, 2, (u32 *) r7 + i * 32);
        func_02096524(&font);
        func_020965f0(&font, 1, 1);
        func_ov008_020fb0c0_inline7(&font, i + 32);
        func_02096610(&font, 1, 2, buf);
        func_02096524(&font);
        for (j = 0; j < 32; j++) {
            s32 t = (s32) ((j << 12) & 0xffff) >> 4;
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
            func_ov008_020fb0c0_inline7(&font, i + 32);
            for (k = 0; k < 128; k++) {
                ((u8(*)[128]) r7)[i][k] |= (((u8 *) buf)[k] << 1) & 0xff;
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
        s32 t = (s32) (i << 9) >> 4;
        v1 = data_020df688[t * 2];
        v2 = data_020df688[t * 2 + 1];
        s32 a1 = v2 >> 4;
        s32 a2 = -v1 >> 4;
        s32 a3 = v1 >> 4;
        s16 *o = (s16 *) (mUnk_54 + i);
        o[3] = a1;
        o[7] = a2;
        o[11] = a3;
        o[15] = a1;
        o = (s16 *) (mUnk_58 + i);
        o[3] = a1;
        o[7] = a2;
        o[11] = a3;
        o[15] = a1;
    }
    VBlankIntrWait();
    func_020b46d8(&f1, "/staffroll/staffroll_frame_t");
    r7 = (u8 *) func_020b20e8(func_ov008_020fb0c0_inline3(&f1, 1));
    func_020b44a0(&f1, r7, 0);
    DC_FlushRange(r7, func_020b4554(&f1));
    GX_BeginLoadTex();
    GX_LoadTex(r7, 0, func_020b4554(&f1));
    GX_EndLoadTex();
    func_020b20b0(r7);
    func_020b46d8(&f2, "/staffroll/staffroll_frame_p");
    r7 = (u8 *) func_020b20e8(func_ov008_020fb0c0_inline4(&f2, 1));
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
    func_020b46d8(&f3, "/staffroll/staffroll_name");
    b3 = func_020b20e8(func_ov008_020fb0c0_inline3(&f3, 1));
    func_020b44a0(&f3, b3, 0);
    n = func_020b4554(&f3);
    func_020b5124(&u);
    func_020b5148(&u, b3, n);
    t1 = (u16 **) func_020b4fb0(&u, "table_post");
    t2 = (u16 **) func_020b4fb0(&u, "table_name");
    cnt = 0;
    i = 0;
    while (t1[i] != 0 && *t1[i] != 0) {
        u16 *p = t1[i];
        for (j = 0; p[j] != 0; j++) {
            if (p[j] != 32) {
                cnt++;
            }
        }
        p = t2[i];
        for (j = 0; p[j] != 0; j++) {
            if (p[j] != 32 && p[j] != 10) {
                cnt++;
            }
        }
        i++;
    }
    mUnk_38 = cnt;
    mUnk_34 = (Unk020fa8b0B *) __cxa_vec_new(cnt, 0x24, 0, (void (*)(void *)) func_ov008_020fbe64, 0);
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
            if (c != 32 && c != 95) {
                u8 e = 1;
                if ((t1 + i)[1] != 0 && *(t1 + i)[1] != 0) {
                    e = 0;
                }
                Unk020fa8b0B *o = &mUnk_34[k++];
                if (c == 95) {
                    c = 32;
                }
                new (o) Unk020fa8b0B(x, y, c, e);
                x += func_02096248(&font, c) + 1;
            } else {
                x += 10;
            }
        }
        u16 *p = t2[i];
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
                    Unk020fa8b0B *o = &mUnk_34[k++];
                    if (c == 95) {
                        c = 32;
                    }
                    new (o) Unk020fa8b0B(z, y, c, 0);
                    z += func_02096248(&font, c) + 1;
                }
                p = p + (j + 1);
                x = 133;
            } else {
                x = (256 - d) / 2;
            }
            for (j = 0; p[j] != 10 && p[j] != 0; j++) {
                c = p[j];
                Unk020fa8b0B *o = &mUnk_34[k++];
                if (c == 95) {
                    c = 32;
                }
                new (o) Unk020fa8b0B(x, y, c, 0);
                x += func_02096248(&font, c) + 1;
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
    m[1] = *(Unk020fc4f4G *) __clear(&m[0], 1);
    n = mUnk_48.mUnk_04;
    if (n < 12) {
        func_ov008_020fc510(&mUnk_48, 12 - n, m[1]);
    } else if (n > 12) {
        __clear(&m[2], 1);
        mUnk_48.mUnk_04 = mUnk_48.mUnk_04 - (n - 12);
    }
    for (i = 0; i < 12; i++) {
        Unk020fc4f4B *q = (Unk020fc4f4B *) ::operator new(0x24);
        if (q != 0) {
            q = func_ov008_020fbf0c(q, i);
        }
        mUnk_48.mUnk_00[i] = (Com *) q;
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
        void *q = ::operator new(1);
        if (q != 0) {
            q = func_ov008_020fcb78(q);
        }
        Unk020fb0c0B h(q);
        func_ov008_020fb0c0_inline5(&mUnk_44, h.func_release());
    }
    func_020202dc(this, 60);
    func_02020294(this, 60);
    func_020b1074(1, func_ov008_020fa3a0);
    func_02001ab8(&data_020f1878->mUnk_1c);
    func_ov008_020fb0c0_inline6(&data_020f1878->mUnk_1c);
}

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

s32 Unk020fa8b0B::func_ov008_020fa9d0() {
    return mUnk_00 + (mUnk_08 >> 12);
}

s32 Unk020fa8b0B::func_ov008_020fa9c0() {
    return mUnk_04 + (mUnk_0c >> 12);
}

void Unk020fa8b0A::func_ov008_020fa8b0(u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l) {
    if (g == 0x100 || g == 0x300) {
        if (e == 3) {
            mUnk_00 = g | ((h | ((((c & 0xff) | (l << 25)) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        } else {
            mUnk_00 =
                g | ((h | ((((c & 0xff) | ((l << 25) | (i << 13))) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        }
    } else {
        if (e == 3) {
            mUnk_00 = g | ((h | ((((c & 0xff) | (e << 10))) | (f << 12))) | ((b & 0x1ff) << 16));
        } else {
            mUnk_00 = g | ((h | ((((c & 0xff) | (i << 13)) | (e << 10)) | (f << 12))) | ((b & 0x1ff) << 16));
        }
    }
    mUnk_04 = j | (d << 10) | (k << 12);
}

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
                s32 a = p->func_ov008_020fa9d0();
                s32 b = p->func_ov008_020fa9c0();
                q->func_ov008_020fa8b0((s16) a, (s16) (384 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                       (p->mUnk_18 >> 7) & 31);
            }
        } else {
            y = p->mUnk_04 + (p->mUnk_0c >> 12);
            if (384 - x + y <= 192 && r7 < 128) {
                if (y + 384 - x > 66) {
                    Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                    s32 a = p->func_ov008_020fa9d0();
                    s32 b = p->func_ov008_020fa9c0();
                    q->func_ov008_020fa8b0((s16) a, (s16) (384 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                           (p->mUnk_18 >> 7) & 31);
                } else {
                    Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_58[r7++];
                    s32 a = p->func_ov008_020fa9d0();
                    s32 b = p->func_ov008_020fa9c0();
                    q->func_ov008_020fa8b0((s16) a, (s16) (66 - y + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
                                           (p->mUnk_18 >> 7) & 31);
                }
            }
        }
        y = p->mUnk_04 + (p->mUnk_0c >> 12);
        if (408 - x + y >= 192 && 384 - x + y <= 384 && r6 < 128) {
            Unk020fa8b0A *q = &data_ov008_020fd320->mUnk_54[r6++];
            s32 a = p->func_ov008_020fa9d0();
            s32 b = p->func_ov008_020fa9c0();
            q->func_ov008_020fa8b0((s16) a, (s16) (192 - x + b), 0, 0, 0, 0x300, 0x8000, 0, p->mUnk_20 - 32, 0,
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
