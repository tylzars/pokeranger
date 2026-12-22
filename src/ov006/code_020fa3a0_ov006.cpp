#include "ov006/code_020fa3a0_ov006.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_02001af4.h"
#include "main/code_0201800c.h"
#include "main/code_02001184.h"
#include "main/code_0206fd84.h"
#include "main/code_020af688.h"
#include "main/code_020b0a74.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "main/code_020b6508.h"
#include "main/code_020202dc.h"
#include "main/code_02020294.h"
#include "main/code_020201f0.h"
#include "main/code_02096248.h"
#include "code_020c1f28.h"
#include "code_020c2b08.h"
#include "code_020c39b8.h"
#include "code_020c4954.h"
#include "code_020c5094.h"
#include "code_020c52ec.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_02096af4.h"
#include "main/code_0209b0fc.h"
#include "main/code_020147d4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"

#pragma thumb on

static u16 data_ov006_020fac60[] = {0, 0x7fff, 0x318c, 0x7fff};
static char data_ov006_020fac94[] = "ptbl10x11.dat";
static char data_ov006_020fac84[] = "font10x11.dat";
static Unk020ebd00 data_ov006_020faca4[] = {{0, data_ov006_020fac84, data_ov006_020fac94, 10, 14}};
static ModeLetter *data_ov006_020faee0;
static s32 data_ov006_020faee4;

struct Unk020fa800B {
    u8 *mUnk_00;
};

struct Unk020fa800A {
    Unk020fa800A(u8 *a) : mUnk_00(a) {}
    ~Unk020fa800A() {
        ::operator delete(mUnk_00);
    }
    Unk020fa800B func_release() {
        u8 *p = mUnk_00;
        mUnk_00 = 0;
        Unk020fa800B r;
        r.mUnk_00 = p;
        return r;
    }

    u8 *mUnk_00;
};

static inline void func_020fa800_inline(ModeLetter *t, Unk020fa800B a) {
    u8 *b = a.mUnk_00;
    u8 *o = t->mUnk_40;
    if (o != a.mUnk_00) {
        ::operator delete(o);
        t->mUnk_40 = b;
    }
}

static inline s32 func_ov006_020fa800_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

ModeLetter::ModeLetter() {
    s32 i;
    mUnk_34 = 0;
    mUnk_38 = 0;
    mUnk_40 = 0;
    data_ov006_020faee0 = this;
    data_ov006_020faee4 = 0;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    func_0201ef40(&(ModeBank &) *this);
    func_0201f114(&(ModeBank &) *this, 2);
    func_0201f074(&(ModeBank &) *this, 4);
    func_0201f0b4(&(ModeBank &) *this, 1);
    func_0201f094(&(ModeBank &) *this, 0x40);
    VBlankIntrWait();
    GX_SetGraphicsMode(1, 0, 1);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    func_020b6714(data_020f5008, 0x28, 3);
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 4;
    reg_G2S_DB_BG0CNT &= ~3;
    func_020b6714(data_020f5008, 0x2c, 1);
    GX_LoadBGPltt(data_ov006_020fac60, 0, 8);
    GXS_LoadBGPltt(data_ov006_020fac60, 0, 8);
    u16 *p1 = (u16 *) G2_GetBG1ScrPtr();
    u16 *p0 = (u16 *) G2S_GetBG0ScrPtr();
    for (u32 m = 0; m < 0x400; m++) {
        u16 *q = p0;
        *p0++ = m;
        *p1++ = *q;
    }
    UnkStruct_020b0a74 u(0x800);
    u16 *p = (u16 *) func_020b090c(&u, 0xd00006, 0xd0);
    FSFile f1;
    FSFile f2;
    Unk020f4fd0 l;
    Unk02096248 s;
    func_020965e8(&s, 0, 0);
    if (l.mUnk_00 == 0) {
        Unk020ebd00 *e = data_ov006_020faca4;
        Unk02096248B *r;
        for (i = 0; i < 1; i++) {
            Unk020ebd00 *h = &data_ov006_020faca4[i];
            if (0 == h->mUnk_00) {
                e = h;
                break;
            }
        }
        r = (Unk02096248B *) ::operator new(12);
        if (r != 0) {
            FSFile f3;
            u32 k;
            u8 b = e->mUnk_0d;
            const char *w = e->mUnk_08;
            const char *x = e->mUnk_04;
            r->mUnk_08 = e->mUnk_0c;
            r->mUnk_09 = b;
            func_020b46d8(&f3, x);
            k = func_020b4554(&f3);
            r->mUnk_00 = (u8 *) func_020b20e8(k);
            func_020b44a0(&f3, r->mUnk_00, 0);
            DC_FlushRange(r->mUnk_00, k);
            func_020b45b8(&f3, w);
            k = func_020b4554(&f3);
            r->mUnk_04 = (u8 *) func_020b20e8(k);
            func_020b44a0(&f3, r->mUnk_04, 0);
            DC_FlushRange(r->mUnk_04, k);
            if (func_ov006_020fa800_inline(&f3) != 0) {
                FS_CloseFile(&f3);
            }
        }
        l.mUnk_00 = r;
    }
    func_02096468(&s, l.mUnk_00);
    mUnk_3c = 1;
    for (i = 0; p[i] != 0; i++) {
        if (p[i] == 10) {
            mUnk_3c++;
        }
    }
    {
        Unk020fa800A m((u8 *) func_020b20e8(mUnk_3c * 0xc00));
        func_020fa800_inline(this, m.func_release());
    }
    s32 z = 0;
    for (s32 j = 0; (u32) j < (u32) mUnk_3c; j++) {
        func_02096610(&s, 0x20, 3, (u32 *) (mUnk_40 + j * 0xc00));
        func_02096524(&s);
        func_020965f0(&s, 0x10, z);
        u16 c;
        while ((c = *p) != 0 && c != 10) {
            func_0209654c(&s, c);
            p++;
        }
        p++;
    }
    DC_FlushRange(mUnk_40, mUnk_3c * 0xc00);
    func_02096610(&s, 0x20, 0x18, (u32 *) G2_GetBG1CharPtr());
    func_02096524(&s);
    i = 0;
    u16 *t = (u16 *) func_020b090c(&u, 0xd00005, 0xd0);
    for (;;) {
        u16 c;
        func_020965f0(&s, 0x20, i * 24 + 0x40);
        while ((c = *t) != 0 && c != 10) {
            func_0209654c(&s, c);
            t++;
        }
        if (c == 0) {
            break;
        }
        t++;
        i++;
    }
    func_020b46d8(&f1, "/letter/letter_t.dat");
    u8 *buf = (u8 *) func_020b20e8(((func_020b4554(&f1) >> 2) + 1) << 2);
    func_020b44a0(&f1, buf, 0);
    DC_FlushRange(buf, func_020b4554(&f1));
    GX_BeginLoadTex();
    GX_LoadTex(buf, 0, func_020b4554(&f1));
    GX_EndLoadTex();
    ::operator delete(buf);
    func_020b46d8(&f2, "/letter/letter_p.dat");
    buf = (u8 *) func_020b20e8(((func_020b4554(&f2) >> 2) + 1) << 2);
    func_020b44a0(&f2, buf, 0);
    DC_FlushRange(buf, func_020b4554(&f2));
    GX_BeginLoadTexPltt();
    func_020c5548(buf, 0, func_020b4554(&f2));
    func_020c54f0();
    ::operator delete(buf);
    if (func_ov006_020fa800_inline(&f2) != 0) {
        FS_CloseFile(&f2);
    }
    if (func_ov006_020fa800_inline(&f1) != 0) {
        FS_CloseFile(&f1);
    }
    func_020202dc(this, 60);
    func_02020294(this, 60);
    func_020b1074(1, func_ov006_020fa3a0);
    VBlankIntrWait();
    GX_DispOn();
    reg_GXS_DB_DISPCNT |= 0x10000;
}

ModeLetter::~ModeLetter() {
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
    func_020b6750(data_020f5008, 26);
    func_020b6750(data_020f5008, 33);
    func_020b1074(1, 0);
    func_020b1074(1, 0);
    data_ov006_020faee0 = 0;
    ::operator delete(mUnk_40);
}

UnkStruct_0201e8d0B *ModeLetter::func_v118() {
    u32 a = mUnk_38++;
    if ((func_02001af4(&data_020f1878->mUnk_1c) & 0x4001) != 0) {
        mUnk_34 = mUnk_38;
    }
    if (mUnk_38 >= 0x294 && mUnk_38 < 0xf50 && mUnk_34 != 0) {
        if ((func_02001af8(&data_020f1878->mUnk_1c) & 0x4001) != 0) {
            mUnk_38 += 4;
        }
    }
    if (mUnk_38 > 0xf8c) {
        func_020180f0(data_020f18ac);
        return (UnkStruct_0201e8d0B *) data_020f18f0;
    }
    if (mUnk_38 >= 0x1a4 && a < 0x1a4) {
        func_v84(0x331032, 0x28);
        u16 *p = (u16 *) G2_GetBG1CharPtr();
        for (u32 i = 0; i < 0x3000; i++) {
            *p++ = 0;
        }
    }
    if ((a == 0 && mUnk_38 != 0) || (a <= 0x1a4 && mUnk_38 > 0x1a4)) {
        func_020202dc(this, 60);
        func_02020294(this, 60);
    } else if ((a <= 0xf50 && mUnk_38 > 0xf50) || (a <= 0x168 && mUnk_38 > 0x168)) {
        func_02020214(this, 60);
        func_020201f0(this, 60);
    }
    if (mUnk_38 >= 0x294) {
        u32 w = mUnk_3c * 24 + 0xc0;
        u32 d = w * (mUnk_38 - 0x294) / 0xcf8;
        data_ov006_020faee4 = d;
        if (d <= w + 0xc0) {
            w -= 0xc0;
            if (d < w) {
                s32 x = (((s32) d / 8) << 11) / 2;
                s32 y = ((((s32) d + 0xc0) / 8) << 11) / 2;
                func_020c4b5c(mUnk_40 + x, y & 0x7fff, 0x400);
            } else {
                u8 *b = (u8 *) func_020b20e8(0x400);
                for (u32 i = 0; i < 0x400; i++) {
                    b[i] = 0;
                }
                DC_FlushRange(b, 0x400);
                func_020c4b5c(b, ((((data_ov006_020faee4 + 0xc0) / 8) << 11) / 2) & 0x7fff, 0x400);
                func_020b20b0(b);
            }
        }
        s32 m = data_ov006_020faee4;
        if (m >= 0xc0) {
            s32 x = (((m - 0xc0) / 8 << 11)) / 2;
            s32 y = ((m / 8) << 11) / 2;
            func_020c4bc4(mUnk_40 + x, y & 0x7fff, 0x400);
        }
    }
    return 0;
}

void ModeLetter::func_v119() {
    if (mUnk_38 >= 0xf8c) {
        return;
    }
    {
        if (mUnk_38 >= 0x1a4) {
            if (mUnk_38 < 0x258) {
                reg_G3_COLOR = 0x7fff;
            } else if (mUnk_38 < 0x294) {
                s32 d = mUnk_38 - 0x258;
                s32 e = 31 - d * 11 / 60;
                s32 f = 31 - d * 21 / 60;
                reg_G3_COLOR = (u16) ((f << 10) | (e | (e << 5)));
            } else {
                reg_G3_COLOR = 0x2a94;
            }
            G3X_InitMtxStack();
            reg_G3_TEXIMAGE_PARAM = 0x4e4f0000;
            reg_G3_TEXPLTT_BASE = 0;
            reg_G3_POLYGON_ATTR = 0x1f00c0;
            reg_G3_BEGIN_VTXS = 1;
            reg_G3_TEXCOORD = 0;
            reg_G3_VTX_16 = 0x0955f800;
            reg_G3_VTX_16 = 0;
            reg_G3_TEXCOORD = 0x800;
            reg_G3_VTX_XY = 0x09550800;
            reg_G3_TEXCOORD = 0x07000800;
            reg_G3_VTX_XY = 0xf6ab0800;
            reg_G3_TEXCOORD = 0x07000000;
            reg_G3_VTX_XY = 0xf6abf800;
            reg_G3_END_VTXS = 0;
        }
        u32 g = mUnk_38;
        if (g < 60) {
            reg_G2_BG1CNT |= 0x40;
            u32 h = (60 - g) * 15 / 60;
            ((vu8 *) &reg_G2_MOSAIC)[0] = h | (h << 4);
        } else {
            reg_G2_BG1CNT &= ~0x40;
            ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
        }
    }
}

void func_ov006_020fa3a0() {
    reg_G2_BG1OFS = (data_ov006_020faee4 << 16) & 0x1ff0000;
    reg_G2S_DB_BG0OFS = ((data_ov006_020faee4 - 0xc0) << 16) & 0x1ff0000;
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}
