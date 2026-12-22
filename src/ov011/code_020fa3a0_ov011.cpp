#include "ov011/code_020fa3a0_ov011.h"
#include "ov011/code_020fb024.h"
#include "main/code_02001184.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f034.h"
#include "main/code_0201800c.h"
#include "main/code_0201f8d4.h"
#include "main/code_020201cc.h"
#include "main/code_020202dc.h"
#include "main/code_020346f0.h"
#include "main/code_020a604c.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b46d8.h"
#include "main/code_020b6508.h"
#include "main/code_020b7ce0.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02095b14.h"
#include "main/code_020295fc.h"
#include "main/code_020b46fc.h"
#include "code_020c22f0.h"
#include "code_020c39b8.h"
#include "code_020c52ec.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0201b854.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_02007bc4.h"
#include "main/code_02001afc.h"

static const u16 data_ov011_020fb060[2] = {0x7fff, 0x7fff};
static const u8 data_ov011_020fb0a4[128] = {
    0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10,
    0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40,
    0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81,
    0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9,
    0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9,
    0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08,
    0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1,
};
static UnkStruct_020fb6e0 *data_ov011_020fb6e0;

inline UnkStruct_020fb6e0::UnkStruct_020fb6e0() {
    mUnk_00 = 0;
    mUnk_04 = 0;
    data_ov011_020fb6e0 = this;
}

inline UnkStruct_020fb6e0::~UnkStruct_020fb6e0() {
    data_ov011_020fb6e0 = 0;
}

inline ModeTravelInit::~ModeTravelInit() {}

static inline s32 func_ov011_020fae20_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

UnkStruct_020faf74::UnkStruct_020faf74(s32 a, const u8 *b, s32 c, s32 d, const u16 *e, s32 f) {
    u32 n;
    mUnk_00 = a;
    mUnk_04 = c;
    mUnk_08 = d;
    mUnk_0c = data_ov011_020fb6e0->mUnk_00;
    mUnk_10 = e != 0 ? data_ov011_020fb6e0->mUnk_04 : -1;
    VBlankIntrWait();
    u32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    n = (t[a] * (d * (2 << func_ov011_020fb024(c - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(b, data_ov011_020fb6e0->mUnk_00, n);
    GX_EndLoadTex();
    if (e != 0) {
        GX_BeginLoadTexPltt();
        func_020c5548(e, data_ov011_020fb6e0->mUnk_04, f);
        func_020c54f0();
        data_ov011_020fb6e0->mUnk_04 += f;
    }
    data_ov011_020fb6e0->mUnk_00 += n;
}

UnkStruct_020fae20::UnkStruct_020fae20(s32 a, const char *b, s32 c, s32 d, const char *e, s32 f) {
    u32 n;
    FSFile g;
    void *p;
    mUnk_00 = a;
    mUnk_04 = c;
    mUnk_08 = d;
    mUnk_0c = data_ov011_020fb6e0->mUnk_00;
    mUnk_10 = e != 0 ? data_ov011_020fb6e0->mUnk_04 : -1;
    VBlankIntrWait();
    u32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    n = (t[a] * (d * (2 << func_ov011_020fb024(c - 1)))) >> 2;
    func_020b46d8(&g, (const char *) b);
    p = func_020b20e8(((func_020b4554(&g) >> 2) + 1) << 2);
    func_020b44a0(&g, p, 0);
    DC_FlushRange(p, func_020b4554(&g));
    GX_BeginLoadTex();
    GX_LoadTex(p, data_ov011_020fb6e0->mUnk_00, n);
    GX_EndLoadTex();
    ::operator delete(p);
    if (e != 0) {
        FSFile h;
        func_020b46d8(&h, (const char *) e);
        p = func_020b20e8(((func_020b4554(&h) >> 2) + 1) << 2);
        func_020b44a0(&h, p, 0);
        DC_FlushRange(p, func_020b4554(&h));
        GX_BeginLoadTexPltt();
        func_020c5548(p, data_ov011_020fb6e0->mUnk_04, f);
        func_020c54f0();
        data_ov011_020fb6e0->mUnk_04 += f;
        ::operator delete(p);
        if (func_ov011_020fae20_inline(&h) != 0) {
            FS_CloseFile(&h);
        }
    }
    data_ov011_020fb6e0->mUnk_00 += n;
    if (func_ov011_020fae20_inline(&g) != 0) {
        FS_CloseFile(&g);
    }
}

enum Unk020fada8A {};

static inline void func_ov011_020fada8_inline(Unk020fada8A f, u32 w, u32 q, u32 h, u32 a, u32 b, u32 c) {
    reg_G3_TEXIMAGE_PARAM =
        (w >> 3) | (f << 26) | 0x40000000 | (q << 20) | (h << 23) | (b << 16) | (c << 18) | (a << 29);
}

void UnkStruct_020fada8::func_ov011_020fada8(u32 a, u32 b, u32 c) {
    u32 h, q;
    u32 w = mUnk_0c;
    h = func_ov011_020fb024(mUnk_08 - 1) - 2;
    q = func_ov011_020fb024(mUnk_04 - 1) - 2;
    func_ov011_020fada8_inline((Unk020fada8A) mUnk_00, w, q, h, a, b, c);
    if (mUnk_10 != -1) {
        u32 s = 0;
        if (mUnk_00 == 2) {
            s = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_10 >> (4 - s);
    }
}

void UnkStruct_020fada8::func_ov011_020facc4(s32 a, s32 b, s32 c) {
    s32 t1 = (a - 0x80000) / 128;
    s32 t2 = -(b - 0x60000) / 96;
    s32 r4 = (u32) (mUnk_04 << 12) >> 8;
    s32 r2 = (u32) (mUnk_08 << 12) / 192;
    reg_G3_TEXCOORD = 0;
    reg_G3_VTX_16 = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_VTX_16 = (u16) (s16) c;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 + r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4) | ((u16) (s16) (mUnk_08 << 4) << 16);
    reg_G3_VTX_XY = (u16) (s16) (t1 + r4) | ((u16) (s16) (t2 - r2) << 16);
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = (u16) (s16) (t1 - r4) | ((u16) (s16) (t2 - r2) << 16);
}

ModeTravelInit::ModeTravelInit() {
    func_0201ef40(&(ModeBank &) *this);
    VBlankIntrWait();
    func_0201f0b4(&(ModeBank &) *this, 3);
    func_0201f094(&(ModeBank &) *this, 0x10);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1100;
    func_020200cc(this, 0);
    func_020b6674(data_020f5008, 0x27, 1, 4, 1);
    func_020b6714(data_020f5008, 0x55, 0);
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    func_0201f0f4(&(ModeBank &) *this, 0x60);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    func_020b1074(1, func_ov011_020fabc4);
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e590(&data_020f18c8->mUnk_08, 3);
    func_0201e590(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 6);
}

void func_ov011_020fabc4() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

ModeTravel::ModeTravel()
    : mUnk_03c(1, "/title/ranger_logo_final_t.dat", 196, 0x66, "/title/ranger_logo_final_p.dat", 0x200),
      mUnk_050(1, "/title/ranger_logo_final_back_t.dat", 181, 0x73, "/title/ranger_logo_final_back_p.dat", 0x200),
      mUnk_064(1, "/title/title_main_back_t.dat", 130, 0x5a, "/title/title_main_back_p.dat", 0x40),
      mUnk_078(6, "/title/title_main_star_t.dat", 253, 0x32, "/title/title_main_star_p.dat", 0x40),
      mUnk_08c(6, data_ov011_020fb0a4, 16, 8, data_ov011_020fb060, 16),
      mUnk_0a0(4, "/title/pokemonA_t.dat", 256, 0xc0, "/title/pokemonA_p.dat", 0x200), mUnk_0bc(0, 0), mUnk_10c(0, 0),
      mUnk_15c(0) {
    func_02095b20((Unk020b51f8 *) ((u8 *) data_020f197c + 0x418), 0x8000);
    if (data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[0]].mUnk_000 == 0) {
        mUnk_0bc.func_02029390("/travel/hero.dat");
    } else {
        mUnk_0bc.func_02029390("/travel/heroine.dat");
    }
    func_0202a088(&mUnk_0bc, (s32) mUnk_0bc.func_02029380((u8 *) "standObjDesc"), 8, 1);
    func_02029f5c(&mUnk_0bc, 1);
    mUnk_10c.func_02029390("/travel/spark.dat");
    func_0202a088(&mUnk_10c, (s32) mUnk_10c.func_02029380((u8 *) "standObjDesc"), 2, 1);
    func_02029f5c(&mUnk_10c, 1);
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
}

ModeTravel::~ModeTravel() {
    func_020c23d8();
    func_020c23c4();
    func_020c2434();
    func_020b1074(1, 0);
    func_020b7d1c(data_020f500c, 0x50);
    func_020b1074(1, 0);
}

FactoryBase *ModeTravel::func_v118() {
    if (mUnk_15c == 90) {
        func_020202dc(this, 60);
    } else if (mUnk_15c == 0x582) {
        func_020201cc(this, 60);
    }
    if (mUnk_15c == 150) {
        func_0201e54c(&data_020f18c8->mUnk_08, 41);
        mUnk_160.func_v2(108);
    }
    if (mUnk_15c > 0x3a2 && mUnk_15c < 0x492) {
        if (mUnk_15c % 49 == 20) {
            mUnk_160.func_v2(78);
        }
    }
    if (mUnk_15c == 0x492) {
        mUnk_160.func_v2(79);
    }
    mUnk_15c++;
    if (mUnk_15c >= 0x5be) {
        func_020180f0(data_020f18ac);
        return data_020f18f8;
    }
    return 0;
}

void ModeTravel::func_v119() {
    u32 c;
    s32 q;
    s32 s;
    s32 r4;
    s32 r6;
    s32 r7;
    if (mUnk_15c != 0) {
        G3X_InitMtxStack();
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
        reg_G3_COLOR = 0x7fff;
        mUnk_0a0.func_ov011_020fada8(0, 3, 3);
        reg_G3_POLYGON_ATTR = 0x1f00d0;
        reg_G3_BEGIN_VTXS = 1;
        mUnk_0a0.func_ov011_020facc4(0x80000, 0x60000, 0);
        reg_G3_END_VTXS = 0;
        c = mUnk_15c;
        if (c > 0x3a2 && c < 0x492) {
            func_02029f5c(&mUnk_0bc, 0);
            q = (s32) ((240 - (c - 0x3a2)) << 9) / 240;
            func_02029f10(&mUnk_0bc, q - 128,
                          data_020df688[((((s32) (mUnk_15c * 100) & 0xffff) >> 4) * 2)] / 0x400 + 100);
        } else {
            func_02029f5c(&mUnk_0bc, 1);
        }
        c = mUnk_15c;
        if (c > 150 && c < 0x10e) {
            if (c > 210) {
                s32 u;
                if (c == 211) {
                    func_02029eb4(&mUnk_10c);
                }
                u = ((mUnk_15c - 210) << 12) / 60;
                func_02029f5c(&mUnk_10c, 0);
                r6 = (u << 7) / 0x1000;
                func_02029f10(&mUnk_10c, r6 + 200, 120 - MUL_FIXED12_ROUNDED(u, u) / 100);
            } else if (c > 174) {
                func_02029f5c(&mUnk_10c, 1);
            } else if (c == 151) {
                func_02029eb4(&mUnk_10c);
            } else {
                func_02029f10(&mUnk_10c, 200, 120);
                func_02029f5c(&mUnk_10c, 0);
            }
        } else if (c > 0x492 && c < 0x582) {
            s32 i;
            s32 j;
            r7 = 0x1000 - (s32) ((c - 0x492) << 12) / 240;
            func_02029f5c(&mUnk_10c, 0);
            r4 = 54;
            r6 = 144;
            i = (r7 >> 4) * 2;
            r4 += data_020df688[i + 1] * 256 / 0x1000 - 256;
            r6 += -data_020df688[i] * 256 / 0x1000;
            j = (((r7 * 36) & 0xffff) >> 4) * 2;
            r4 += MUL_FIXED12_ROUNDED_S64(-data_020df688[j], (r7 * 10 / 0x200));
            r6 += MUL_FIXED12_ROUNDED_S64(data_020df688[j + 1], (r7 * 10 / 0x200));
            func_02029f10(&mUnk_10c, r4, r6);
        } else {
            func_02029f5c(&mUnk_10c, 1);
        }
        c = mUnk_15c;
        if (c > 0x10e && c < 0x3a2) {
            s32 d = c - 0x10e;
            s32 v;
            if (d == 60) {
                func_020a60ec(&mUnk_170, 0xe3, 1);
            }
            if (d <= 120) {
                v = 0;
            } else if (d > 120 && d < 240) {
                v = (d - 120) * 30 / 120;
            } else if (d > 0x21c) {
                v = (0x294 - d) * 30 / 120;
            } else {
                v = 30;
            }
            if (v != 0) {
                u32 a = v << 16;
                u32 b = a | 0x210000c0;
                reg_G3_POLYGON_ATTR = b;
                mUnk_03c.func_ov011_020fada8(1, 3, 3);
                reg_G3_BEGIN_VTXS = 1;
                mUnk_03c.func_ov011_020facc4(0x92000, 0x44000, -10);
                reg_G3_END_VTXS = 0;
                reg_G3_POLYGON_ATTR = b;
                mUnk_050.func_ov011_020fada8(1, 3, 3);
                reg_G3_BEGIN_VTXS = 1;
                mUnk_050.func_ov011_020facc4(0x89000, 0x42000, -9);
                reg_G3_END_VTXS = 0;
                mUnk_08c.func_ov011_020fada8(0, 1, 1);
                reg_G3_POLYGON_ATTR = a | 0x40c0;
                if (((d - 80) / 40) % 16 == 0) {
                    reg_G3_BEGIN_VTXS = 1;
                    d -= 80;
                    s = ((d % 40) * 9000) / 40 - 4500;
                    reg_G3_TEXCOORD = 0;
                    reg_G3_VTX_16 = (u16) (s16) (s - 0x52c);
                    reg_G3_VTX_16 = 0xfff6;
                    reg_G3_TEXCOORD = 0x200;
                    reg_G3_VTX_XY = (u16) (s16) (s + 0x2d4);
                    reg_G3_TEXCOORD = 0x00800200;
                    reg_G3_VTX_XY = (u16) (s16) (s + 0x52c) | 0x3e800000;
                    reg_G3_TEXCOORD = 0x800000;
                    reg_G3_VTX_XY = (u16) (s16) (s - 0x2d4) | 0x3e800000;
                    reg_G3_END_VTXS = 0;
                }
            }
        }
    }
}
