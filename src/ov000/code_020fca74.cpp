#include "ov000/code_020fca74.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b46fc.h"
#include "code_020c52ec.h"
#include "file_archive_access_7.h"
#include "main/code_02001184.h"
#include "main/code_02068fa4.h"
#include "registers.h"
#include "main/code_0209b0fc.h"
#include "main/code_020a2fb4.h"
#include "main/code_020b2bd4.h"
#include "main/code_020d93b4.h"
#include "code_020c1718.h"
#include "code_020c1750.h"
#include "code_020c39b8.h"
#include "code_020c1504.h"
#include "fixed_vector_math_4.h"
#include "code_020d2d1c.h"
#include "code_020c1734.h"
#include "main/code_02006e80.h"
#include "main/code_020b6508.h"
#include "ov000/code_020fa3a0.h"
#include "main/code_020b0be8.h"
#include "main/code_020a410c.h"
#include "main/code_020a5c54.h"
#include "main/code_020a604c.h"
#include "main/code_020346f0.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020a5584.h"

static const u16 data_ov000_02100fc4[2] = {0x7fff, 0x7fff};
static const u8 data_ov000_02101008[128] = {
    0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10,
    0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40,
    0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81,
    0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9,
    0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x78, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9,
    0xf1, 0x00, 0x08, 0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1, 0x00, 0x08,
    0x10, 0x20, 0x30, 0x40, 0x58, 0x68, 0x81, 0x91, 0xa1, 0xb9, 0xc9, 0xd9, 0xe9, 0xf1,
};

static Unk020fdb7cB *data_ov000_02101ec4;

inline Unk020fdb7cB::Unk020fdb7cB() : mUnk_00(0), mUnk_04(0) {
    data_ov000_02101ec4 = this;
    mUnk_08.func_ov000_02100d68(1, "/title/pokemonD_t.dat", 0x80, 0x80, "/title/pokemonD_p.dat", 0x40);
    mUnk_1c.func_ov000_02100d68(1, "/title/starC_t.dat", 0x20, 0x20, "/title/starC_p.dat", 0x40);
}

inline Unk020fdb7cB::~Unk020fdb7cB() {
    data_ov000_02101ec4 = 0;
}

inline Back::Back() {
    mUnk_04.func_ov000_02100d68(1, "/title/ranger_logo_final_t.dat", 0xc4, 0x66, "/title/ranger_logo_final_p.dat",
                                0x200);
    mUnk_18.func_ov000_02100d68(1, "/title/ranger_logo_final_back_t.dat", 0xb5, 0x73,
                                "/title/ranger_logo_final_back_p.dat", 0x200);
    mUnk_2c.func_ov000_02100d68(1, "/title/title_main_back_t.dat", 0x82, 0x5a, "/title/title_main_back_p.dat", 0x40);
    mUnk_40.func_ov000_02100d68(6, "/title/title_main_star_t.dat", 0xfd, 0x32, "/title/title_main_star_p.dat", 0x40);
    mUnk_54.func_ov000_02100ebc(6, (void *) data_ov000_02101008, 0x10, 8, (void *) data_ov000_02100fc4, 0x10);
    mUnk_68.func_ov000_02100d68(3, "/title/copyright_t.dat", 0x100, 0x20, "/title/copyright_p.dat", 0x20);
}

inline Land::Land() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonA_t.dat", 0x100, 0xc0, "/title/pokemonA_p.dat", 0x200);
    mUnk_90.func_ov000_02100d68(1, "/title/cloudA_t.dat", 0x6c, 0x2f, "/title/cloudA_p.dat", 0x40);
    mUnk_a4.func_ov000_02100d68(1, "/title/cloudB_t.dat", 0x6c, 0x2f, "/title/cloudB_p.dat", 0x40);
    mUnk_b8.func_ov000_02100d68(1, "/title/cloudC_t.dat", 0x6c, 0x2f, "/title/cloudC_p.dat", 0x40);
    mUnk_cc.func_ov000_02100d68(1, "/title/starA_t.dat", 0x12, 0x17, "/title/starA_p.dat", 0x40);
    mUnk_e0.func_ov000_02100d68(1, "/title/starB_t.dat", 6, 7, "/title/starB_p.dat", 0x40);
    mUnk_f4.func_ov000_02100d68(1, "/title/onidrill1_t.dat", 0x24, 0xb4, "/title/onidrill1_p.dat", 0x40);
}

inline Sea::Sea() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonB_t.dat", 256, 192, "/title/pokemonB_p.dat", 512);
    mUnk_90.func_ov000_02100d68(6, "/title/light_t.dat", 128, 150, "/title/light_p.dat", 64);
    mUnk_a4.func_ov000_02100d68(1, "/title/bubble_t.dat", 32, 32, "/title/bubble_p.dat", 64);
    mUnk_b8.func_ov000_02100d68(1, "/title/fish_t.dat", 32, 16, "/title/fish_p.dat", 64);
    mUnk_cc.func_ov000_02100d68(1, "/title/lovecass_t.dat", 16, 16, "/title/lovecass_p.dat", 64);
    mUnk_e0.func_ov000_02100d68(1, "/title/mantain_t.dat", 32, 16, "/title/mantain_p.dat", 64);
}

inline Forest::Forest() {
    mUnk_7c.func_ov000_02100d68(4, "/title/pokemonC_t.dat", 256, 192, "/title/pokemonC_p.dat", 512);
    mUnk_90.func_ov000_02100d68(6, "/title/sun_light_t.dat", 217, 160, "/title/sun_light_p.dat", 64);
    mUnk_a4.func_ov000_02100d68(3, "/title/treeA_00_t.dat", 100, 116, "/title/treeA_00_p.dat", 32);
    mUnk_b8.func_ov000_02100d68(3, "/title/treeA_01_t.dat", 108, 141, "/title/treeA_01_p.dat", 32);
    mUnk_cc.func_ov000_02100d68(3, "/title/treeB_00_t.dat", 256, 118, "/title/treeB_00_p.dat", 32);
    mUnk_e0.func_ov000_02100d68(3, "/title/treeC_00_t.dat", 57, 110, "/title/treeC_00_p.dat", 32);
    mUnk_f4.func_ov000_02100d68(3, "/title/treeC_01_t.dat", 72, 119, "/title/treeC_01_p.dat", 32);
    mUnk_108.func_ov000_02100d68(3, "/title/treeD_00_t.dat", 155, 78, "/title/treeD_00_p.dat", 32);
    mUnk_11c.func_ov000_02100d68(3, "/title/treeE_00_t.dat", 55, 31, "/title/treeE_00_p.dat", 32);
    mUnk_130.func_ov000_02100d68(3, "/title/treeE_01_t.dat", 45, 36, "/title/treeE_01_p.dat", 32);
    mUnk_144.func_ov000_02100d68(3, "/title/treeE_02_t.dat", 80, 50, "/title/treeE_02_p.dat", 32);
    mUnk_158.func_ov000_02100d68(3, "/title/treeE_03_t.dat", 74, 44, "/title/treeE_03_p.dat", 32);
    mUnk_16c.func_ov000_02100d68(3, "/title/leaf_00_t.dat", 25, 22, "/title/leaf_00_p.dat", 32);
    mUnk_180.func_ov000_02100d68(1, "/title/onidrill2_t.dat", 32, 32, "/title/onidrill2_p.dat", 64);
    mUnk_194.func_ov000_02100d68(1, "/title/manky_t.dat", 35, 189, "/title/manky_p.dat", 64);
}

#pragma thumb on

s16 func_ov000_02100f84(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) * 2 + 1];
}

s16 func_ov000_02100f6c(s32 a) {
    return data_020df688[((a & 0xffff) >> 4) * 2];
}

Unk02101820B *Unk02101820B::func_ov000_02100ebc(s32 a, void *b, s32 c, s32 d, void *e, s32 f) {
    u32 i;
    mUnk_00 = a;
    mUnk_04 = c;
    mUnk_08 = d;
    mUnk_0c = data_ov000_02101ec4->mUnk_00;
    mUnk_10 = e != 0 ? data_ov000_02101ec4->mUnk_04 : -1;
    VBlankIntrWait();
    s32 h[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    i = (u32) (h[a] * (d * (2 << func_ov000_02100fa0(c - 1)))) >> 2;
    GX_BeginLoadTex();
    GX_LoadTex(b, data_ov000_02101ec4->mUnk_00, i);
    GX_EndLoadTex();
    if (e != 0) {
        GX_BeginLoadTexPltt();
        func_020c5548(e, data_ov000_02101ec4->mUnk_04, f);
        func_020c54f0();
        data_ov000_02101ec4->mUnk_04 += f;
    }
    data_ov000_02101ec4->mUnk_00 += i;
    return this;
}

static inline s32 func_ov000_02100d68_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

Unk02101820B *Unk02101820B::func_ov000_02100d68(s32 a, const char *b, s32 c, s32 d, const char *e, s32 f) {
    FSFile h;
    FSFile i;
    void *j;
    void *k;
    u32 m;
    mUnk_00 = a;
    mUnk_04 = c;
    mUnk_08 = d;
    mUnk_0c = data_ov000_02101ec4->mUnk_00;
    mUnk_10 = e != 0 ? data_ov000_02101ec4->mUnk_04 : -1;
    VBlankIntrWait();
    s32 t[8] = {0, 4, 1, 2, 4, 0, 4, 8};
    m = (u32) (t[a] * (d * (2 << func_ov000_02100fa0(c - 1)))) >> 2;
    func_020b46d8(&h, b);
    j = func_020b20e8(((func_020b4554(&h) >> 2) + 1) << 2);
    func_020b44a0(&h, j, 0);
    DC_FlushRange(j, func_020b4554(&h));
    GX_BeginLoadTex();
    GX_LoadTex(j, data_ov000_02101ec4->mUnk_00, m);
    GX_EndLoadTex();
    if (e != 0) {
        func_020b46d8(&i, e);
        k = func_020b20e8(((func_020b4554(&i) >> 2) + 1) << 2);
        func_020b44a0(&i, k, 0);
        DC_FlushRange(k, func_020b4554(&i));
        GX_BeginLoadTexPltt();
        func_020c5548(k, data_ov000_02101ec4->mUnk_04, f);
        func_020c54f0();
        data_ov000_02101ec4->mUnk_04 += f;
        func_020b20b0(k);
        if (func_ov000_02100d68_inline(&i) != 0) {
            FS_CloseFile(&i);
        }
    }
    data_ov000_02101ec4->mUnk_00 += m;
    func_020b20b0(j);
    if (func_ov000_02100d68_inline(&h) != 0) {
        FS_CloseFile(&h);
    }
    return this;
}

static s32 data_ov000_021017a0 = 0x8ca0;
static s32 data_ov000_02101798 = 0xc0000;
#pragma explicit_zero_data on
static s32 data_ov000_0210179c = 0;
#pragma explicit_zero_data reset
static s32 data_ov000_021017a4 = 0xfff;
static s32 data_ov000_02101790 = 0x1000;
static s32 data_ov000_02101794 = -0x200;
#pragma explicit_zero_data on
static s32 data_ov000_02101788 = 0;
#pragma explicit_zero_data reset
static s32 data_ov000_0210178c = 0x1f;

void Unk02101820B::func_ov000_02100c84(s32 b, s32 c, s32 d) {
    s32 e = _s32_div_f(b - 0x80000, 0x80);
    s32 f = _s32_div_f(-(c - 0x60000), 0x60);
    u32 g = (u32) (mUnk_04 << 12) >> 8;
    s32 h = _u32_div_f(mUnk_08 << 12, 0xc0);
    reg_G3_TEXCOORD = 0;
    u32 i = (u16) (s16) (f + h) << 16;
    u32 n = (u16) (s16) (e - g);
    reg_G3_VTX_16 = n | i;
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4);
    u32 o = (u16) (s16) (e + g);
    reg_G3_VTX_XY = o | i;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4) | (u16) (s16) (mUnk_08 << 4) << 16;
    u32 j = (u16) (s16) (f - h) << 16;
    reg_G3_VTX_XY = o | j;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = n | j;
}

void Unk02101820B::func_ov000_02100b68(s32 b, s32 c, s32 d, s32 e) {
    s32 f = _s32_div_f(b - 0x80000, 0x80);
    s32 g = _s32_div_f(-(c - 0x60000), 0x60);
    s64 h = e;
    s32 i = (s32) (((s64) (s32) ((u32) (mUnk_04 << 12) >> 8) * h + 0x800) >> 12);
    s64 m = _u32_div_f(mUnk_08 << 12, 0xc0);
    s32 j = (s32) ((m * h + 0x800) >> 12);
    reg_G3_TEXCOORD = 0;
    u32 k = (u16) (s16) (g + j) << 16;
    u32 n = (u16) (s16) (f - i);
    reg_G3_VTX_16 = n | k;
    reg_G3_VTX_16 = (u16) (s16) d;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4);
    u32 o = (u16) (s16) (f + i);
    reg_G3_VTX_XY = o | k;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_04 << 4) | (u16) (s16) (mUnk_08 << 4) << 16;
    u32 l = (u16) (s16) (g - j) << 16;
    reg_G3_VTX_XY = o | l;
    reg_G3_TEXCOORD = (u16) (s16) (mUnk_08 << 4) << 16;
    reg_G3_VTX_XY = n | l;
}

#pragma thumb on

static inline void func_ov000_020ffee4_inline2(Unk020ffee4 a, s32 b, s32 c, u32 d, u32 e) {
    reg_G3_TEXIMAGE_PARAM = ((c << 23) | ((b << 20) | ((d >> 3) | (a << 26) | 0x40000000))) | e;
}

static inline void func_ov000_020ffee4_inline(Unk02101820B *a, u32 b) {
    func_ov000_020ffee4_inline2((Unk020ffee4) a->mUnk_00, func_ov000_02100fa0(a->mUnk_04 - 1) - 2,
                                func_ov000_02100fa0(a->mUnk_08 - 1) - 2, a->mUnk_0c, b);
    if (a->mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = (u32) a->mUnk_10 >> (4 - (a->mUnk_00 == 2));
    }
}

static inline const s32 &func_ov000_020ffb78_inline(const s32 &a, const s32 &b) {
    return a < b ? a : b;
}

static inline const s32 &func_ov000_02100500_inline(const s32 &a, const s32 &b) {
    return a < b ? b : a;
}

void func_ov000_02100a5c(Unk02101820B *a, s32 b, s32 c, s32 d, s16 e, s32 f, s32 g, s32 h) {
    f = (f - 0x80000) / 0x80;
    g = -(g - 0x60000) / 0x60;
    s32 k = Abs(((d - b) << 12) / 0x100);
    s32 l = Abs((((s32) e - c) << 12) / 0xc0);
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_16 = (u16) (s16) (f - k) | (u16) (s16) (g + l) << 16;
    reg_G3_VTX_16 = (u16) (s16) h;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (c << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f + k) | (u16) (s16) (g + l) << 16;
    reg_G3_TEXCOORD = (u16) (d << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f + k) | (u16) (s16) (g - l) << 16;
    reg_G3_TEXCOORD = (u16) (b << 20 >> 16) | (u16) (e << 20 >> 16) << 16;
    reg_G3_VTX_XY = (u16) (s16) (f - k) | (u16) (s16) (g - l) << 16;
}

void func_ov000_02100910(Unk02101820B *a, s32 b, s16 c, s32 d, s16 e, s32 f, s32 g, s32 h, s32 i) {
    f = (f - 0x80000) / 0x80;
    g = -(g - 0x60000) / 0x60;
    s32 m = Abs((s32) ((_ll_mul(((d - b) << 12) / 0x100, i) + 0x800) >> 12));
    s32 n = Abs((s32) ((_ll_mul((((s32) e - c) << 12) / 0xc0, i) + 0x800) >> 12));
    u32 o = (u16) (s16) (c << 4) << 16;
    u32 p = (u16) (s16) (b << 4);
    reg_G3_TEXCOORD = p | o;
    u32 q = (u16) (s16) (g + n) << 16;
    u32 w = (u16) (s16) (f - m);
    reg_G3_VTX_16 = w | q;
    reg_G3_VTX_16 = (u16) (s16) h;
    u32 r = (u16) (s16) (d << 4);
    reg_G3_TEXCOORD = r | o;
    u32 t = (u16) (s16) (f + m);
    reg_G3_VTX_XY = t | q;
    u32 u = (u16) (s16) (e << 4) << 16;
    reg_G3_TEXCOORD = r | u;
    u32 v = (u16) (s16) (g - n) << 16;
    reg_G3_VTX_XY = t | v;
    reg_G3_TEXCOORD = p | u;
    reg_G3_VTX_XY = w | v;
}

static inline s32 func_ov000_021005d0_inline(Unk020b2bfc *r, u32 n) {
    u32 a;
    r->mUnk_04 *= 0x5d588b65;
    a = r->mUnk_04;
    r->mUnk_04 *= 0x5d588b65;
    return (u64) ((s64) ((a & 0xffff0000) | (r->mUnk_04 >> 16)) * n) >> 32;
}

void Unk020fdb7cB::func_ov000_021005d0(s32 b) {
    Unk020b2bfc r;
    s32 q;
    s32 n;
    s32 k;
    u32 i;
    s32 x;
    s32 w;
    s32 y;
    s32 z;
    s32 c;
    Vec3 u;
    Vec3 v;
    Vec3 p;
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    func_ov000_020ffee4_inline(&mUnk_1c, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    x = (b + 300) * (b + 300) * (b + 300) / 0x493e0;
    y = (x - 250) / 50;
    i = func_ov000_02100500_inline(y, data_ov000_0210179c);
    z = x / 50;
    for (; i <= z; i++) {
        r.mUnk_00 = i * 130 + 0x10e1;
        r.mUnk_04 = i * 130 + 0x10e1;
        __clear(&p, 12);
        n = func_ov000_021005d0_inline(&r, 0x10000);
        u.x = func_ov000_02100f84(n);
        u.y = func_ov000_02100f6c(n);
        u.z = func_020b2bd4(&r, 0x1000) - 0x800;
        VEC_Normalize(&u, &u);
        v.y = 0;
        v.x = 0;
        v.z = 0x1000;
        VEC_CrossProduct(&u, &v, &v);
        VEC_Normalize(&v, &v);
        q = (u32) (x - i * 50 << 12) / 300;
        n = 0x1000 - q << 8;
        VEC_MultAdd(_ll_mul(func_ov000_02100f84(q = q * 5), n) + 0x800 >> 12, &u, &p, &p);
        VEC_MultAdd(_ll_mul(func_ov000_02100f6c(q), n) + 0x800 >> 12, &v, &p, &p);
        if (n < 100000) {
            n = func_ov000_02100f6c((n << 14) / 100000);
        } else {
            n = 0x1000;
        }
        k = func_020b2bd4(&r, 4);
        func_ov000_02100500(k, p.x, p.y, p.z / 32, n);
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x031f00c0;
    w = (u32) (b << 12) / 300;
    w = 0x1000 - w;
    z = FX_Sqrt(FX_Sqrt(FX_Sqrt(FX_Sqrt(w))));
    w = _ll_mul(FX_Sqrt(FX_Sqrt(w)), z) + 0x800 >> 12;
    if (w > 0) {
        w = func_020c1718(w);
    }
    func_ov000_020ffee4_inline(&mUnk_08, 0x200f0000);
    w = func_ov000_020ffb78_inline(data_ov000_021017a0, w);
    c = w - 0x1000;
    reg_G3_MTX_SCALE = c / 4;
    reg_G3_MTX_SCALE = c / 8;
    reg_G3_MTX_SCALE = 0x1000;
    reg_G3_COLOR = 0x7fff;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_08.func_ov000_02100b68(0x80000, 0x60000, -4, w);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

void Unk020fdb7cB::func_ov000_02100500(s32 b, s32 c, s32 d, s32 e, s32 f) {
    u32 g;
    e = func_ov000_02100500_inline(e, data_ov000_02101794);
    e = func_ov000_020ffb78_inline(data_ov000_02101790, e);
    switch (b) {
        case 0:
            g = 0x7fff;
            break;
        case 1:
            g = 0x3dff;
            break;
        case 2:
            g = 0x3fef;
            break;
        case 3:
            g = 0x7def;
            break;
    }
    s32 h = func_020c1718(e * 4 + 0x1000);
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = g;
    mUnk_1c.func_ov000_02100b68(c + 0x80000, d + 0x60000, -1, (s32) (((s64) h * f + 0x800) >> 12));
    reg_G3_END_VTXS = 0;
}

void Back::func_ov000_0210021c(s32 b) {
    G3X_InitMtxStack();
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_COLOR = 0x7fff;
    func_v0(b);
    func_ov000_020ffee4_inline(&mUnk_68, 0x200f0000);
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_68.func_ov000_02100c84(0x80000, 0xb0000, -10);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    func_ov000_020ffee4_inline(&mUnk_18, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_18.func_ov000_02100c84(0x89000, 0x42000, -9);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x211f00c0;
    func_ov000_020ffee4_inline(&mUnk_04, 0x200f0000);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_04.func_ov000_02100c84(0x92000, 0x44000, -10);
    reg_G3_END_VTXS = 0;
    func_ov000_020ffee4_inline(&mUnk_54, 0x00050000);
    reg_G3_POLYGON_ATTR = 0x211f40c0;
    s32 g = b - 0x1c2;
    if ((_u32_div_f(g, 40) & 15) == 0) {
        reg_G3_BEGIN_VTXS = 1;
        s32 h = (u32) g % 40 * 0x2328;
        s32 i = _u32_div_f(h, 40) - 0x1194;
        reg_G3_TEXCOORD = 0;
        reg_G3_VTX_16 = (u16) (s16) (i - 0x52c);
        reg_G3_VTX_16 = 0xfff6;
        reg_G3_TEXCOORD = 0x200;
        reg_G3_VTX_XY = (u16) (s16) (i + 0x2d4);
        reg_G3_TEXCOORD = 0x800200;
        reg_G3_VTX_XY = (u16) (s16) (i + 0x52c) | 0x3e800000;
        reg_G3_TEXCOORD = 0x800000;
        reg_G3_VTX_XY = (u16) (s16) (i - 0x2d4) | 0x3e800000;
        reg_G3_END_VTXS = 0;
    }
}

void Land::func_v0(u32 b) {
    Unk020b2bfc c;
    s32 q;
    s32 n;
    s32 k;
    u32 i;
    s32 s;
    s32 e;
    s32 d;
    s32 g;
    s32 h;
    s32 j;
    func_ov000_020ffee4_inline(&mUnk_7c, 0x000f0000);
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_7c.func_ov000_02100c84(0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    func_ov000_020ffee4(this, &mUnk_cc, 87, 18, (s16) (0x1000 - (func_ov000_02100f84(b * 8000) + 0x1000) / 4));
    func_ov000_020ffee4(this, &mUnk_cc, 216, 34, (s16) (0x1000 - (func_ov000_02100f84(b * 7000) + 0x1000) / 4));
    func_ov000_020ffee4(this, &mUnk_e0, 40, 20, (s16) (0x1000 - (func_ov000_02100f84(b * 6000) + 0x1000) / 4));
    func_ov000_020ffee4(this, &mUnk_e0, 15, 10, (s16) (0x1000 - (func_ov000_02100f84(b * 5000) + 0x1000) / 4));
    func_ov000_020ffee4(this, &mUnk_e0, 240, 15, (s16) (0x1000 - (func_ov000_02100f84(b * 4000) + 0x1000) / 4));
    s = b * 4;
    c.mUnk_00 = 1;
    c.mUnk_04 = 1;
    for (i = 0; i < 12; i++) {
        s32 x = func_020b2bd4(&c, 3);
        s32 y = func_020b2bd4(&c, 0x6000);
        s32 z = func_020b2bd4(&c, 0x8000);
        func_ov000_020ffcfc(x, y - 0x3000, (s + z) & 0xfff);
    }
    d = b * 48;
    e = (b >> 3) & 3;
    if (((b >> 7) & 1) == 0) {
        e = 4;
    }
    g = func_ov000_02100f84(d);
    h = func_ov000_02100f6c(d);
    j = func_ov000_02100f84(d);
    func_ov000_020ffbf4(e, (_ll_mul(g, 0x1770) + 0x800) >> 12, h - 0xfa0, -2, (0x1000 - j) / 2, 0x4000);
}

void func_ov000_020ffee4(void *a, Unk02101820B *b, s32 c, s32 d, s16 e) {
    func_ov000_020ffee4_inline(b, 0x000f0000);
    reg_G3_POLYGON_ATTR = (_s32_div_f(e * 31, 0x1000) << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    b->func_ov000_02100c84(c << 12, d << 12, -1);
    reg_G3_END_VTXS = 0;
}

void Land::func_ov000_020ffcfc(s32 b, s16 c, s16 d) {
    s32 e;
    switch (b) {
        case 0: {
            func_ov000_020ffee4_inline(&mUnk_90, 0x200f0000);
            break;
        }
        case 1: {
            func_ov000_020ffee4_inline(&mUnk_a4, 0x200f0000);
            break;
        }
        case 2: {
            func_ov000_020ffee4_inline(&mUnk_b8, 0x200f0000);
            break;
        }
    }
    e = func_020c1718(d * 8 + 0x1000);
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    reg_G3_BEGIN_VTXS = 1;
    s32 g = (c << 8) / 2;
    s64 f = (s64) g * e;
    mUnk_90.func_ov000_02100b68((s32) ((f + 0x800) >> 12) + 0x80000, e * 150 + 0x32000, -e / 1000 - 1, e * 2);
    reg_G3_END_VTXS = 0;
}

void Land::func_ov000_020ffbf4(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x011e00d0;
    func_ov000_020ffee4_inline(&mUnk_f4, 0x200c0000);
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = d;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f84(g), func_ov000_02100f6c(g));
    func_ov000_02100910(&mUnk_f4, 0, b * 36, 36, (b + 1) * 36, 0x80000, 0x60000, e, f);
    G3X_InitMtxStack();
}

void func_ov000_020ffb78(s32 a, s16 b, s16 c) {
    s32 d = a * 200 + (b + c) * 0x960;
    s32 e = c + 5;
    s32 f = (c << 16) + _s32_div_f((e * func_ov000_02100f6c(d)) << 12, 0x2800);
    s32 g = func_ov000_020ffb78_inline(data_ov000_02101798, f);
    s32 h = (b << 16) + _s32_div_f((e * func_ov000_02100f84(d)) << 12, 0x2800);
    reg_G3_TEXCOORD = (u16) (h << 8 >> 16) | (u16) (g << 8 >> 16) << 16;
}

void Sea::func_v0(u32 b) {
    u32 s28;
    s32 t5;
    s32 t6;
    s32 s40;
    u32 v1;
    u32 v2;
    u32 v3;
    s32 s56;
    s32 s60;
    u32 k;
    s32 z0;
    s32 z1;
    s32 z2;
    s32 t3;
    s32 t1;
    s32 t2;
    s32 c1;
    s32 c2;
    u32 n;
    s32 t4;
    s32 i;
    s32 j;
    u32 m;
    u32 b6;
    func_ov000_020ffee4_inline(&mUnk_7c, 0xf0000);
    reg_G3_POLYGON_ATTR = 0x021f00d0;
    z1 = 0;
    z2 = 0;
    z0 = 0;
    for (i = 0; i < 12; i++) {
        reg_G3_BEGIN_VTXS = 3;
        j = z0;
        v1 = (u16) (s16) (((96 - i * 16) << 12) / 96) << 16;
        v2 = (u16) (s16) (((96 - (i + 1) * 16) << 12) / 96) << 16;
        do {
            func_ov000_020ffb78(b, j, i);
            v3 = (u16) (s16) (((j * 16 - 128) << 12) / 128);
            reg_G3_VTX_16 = v3 | v1;
            reg_G3_VTX_16 = z1;
            func_ov000_020ffb78(b, j, i + 1);
            v3 = v3 | v2;
            reg_G3_VTX_16 = v3;
            reg_G3_VTX_16 = z2;
            j++;
        } while (j < 17);
        reg_G3_END_VTXS = z2;
    }
    func_ov000_020ffee4_inline(&mUnk_90, 0x200f0000);
    reg_G3_POLYGON_ATTR = ((func_ov000_02100f84(b * 0xfa0) + 0x1000) / 2 * 12 / 0x1000 + 19 << 16) | 0x010000c0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_90.func_ov000_02100c84(0x5e000, 0x55000, -1);
    reg_G3_END_VTXS = 0;
    Unk020b2bfc r(13);
    s56 = b * 16;
    c1 = func_ov000_02100f84(s56);
    func_ov000_020ff448(0, c1 * 2, -func_ov000_02100f6c(s56) / 2, -2, 0x1000, 0x4000);
    for (m = 0; m < 8; m++) {
        t1 = func_ov000_021005d0_inline(&r, 0x9c4);
        t2 = func_ov000_021005d0_inline(&r, 0x9c4);
        t3 = func_ov000_02100f6c(s56);
        t4 = -func_ov000_02100f84(s56) / 2;
        func_ov000_020ff448(1, t2 + t3 * 2, t4 + t1, -1, 0x1000, 0xc000);
    }
    s28 = b * 8;
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    for (k = 0; k < 32; k++) {
        b6 = (s28 + func_020b2bd4(&r, 0x8000)) & 0xfff;
        t1 = func_ov000_021005d0_inline(&r, 0x1f4000);
        s60 = b6 * 500;
        t5 = t1 + func_ov000_02100f84(s60) * 2;
        t2 = func_ov000_021005d0_inline(&r, 0x1f4000);
        t6 = t2 + func_ov000_02100f6c(s60) * 2;
        func_ov000_020ff5d8(t5, t6, b6, 0x1000 - func_020b2bd4(&r, 0x800));
        n = 0;
        s40 = b6 * 800;
        for (; n < func_020b2bd4(&r, 4); n++) {
            t1 = func_ov000_021005d0_inline(&r, 0x40);
            t2 = func_ov000_021005d0_inline(&r, 0x40000);
            t3 = func_ov000_021005d0_inline(&r, 0x40000);
            c1 = func_ov000_02100f84(s40);
            c2 = func_ov000_02100f6c(s40);
            func_ov000_020ff5d8(t5 + t3 - 0x20000 + c1 * 5, t6 + t2 - 0x20000 + c2 * 5, b6 + t1 - 32,
                                (0x1000 - func_020b2bd4(&r, 0x800)) >> 2);
        }
    }
}

void Sea::func_ov000_020ff5d8(s32 a, s32 b, s32 c, s32 d) {
    s32 f = func_020c1718(c * 8 + 0x1000);
    s32 e = (s32) (((s64) f * d + 0x800) >> 12);
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_a4.mUnk_00, func_ov000_02100fa0(mUnk_a4.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_a4.mUnk_08 - 1) - 2, mUnk_a4.mUnk_0c, 0xf);
    if (mUnk_a4.mUnk_10 != -1) {
        s32 z = 0;
        if (mUnk_a4.mUnk_00 == 2) {
            z = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_a4.mUnk_10 >> (4 - z);
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_a4.func_ov000_02100b68((s32) (((s64) a * e + 0x800) >> 12) + 0x28000,
                                (s32) (((s64) b * e + 0x800) >> 12) + 0x28000, -3, e);
    reg_G3_END_VTXS = 0;
}

void Sea::func_ov000_020ff448(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    if (c > 0x400) {
        return;
    }
    G3X_InitMtxStack();
    reg_G3_POLYGON_ATTR = 0x021f00c0;
    if (a == 0) {
        func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_e0.mUnk_00, func_ov000_02100fa0(mUnk_e0.mUnk_04 - 1) - 2,
                                   func_ov000_02100fa0(mUnk_e0.mUnk_08 - 1) - 2, mUnk_e0.mUnk_0c, 0xc);
        if (mUnk_e0.mUnk_10 != -1) {
            s32 z = 0;
            if (mUnk_e0.mUnk_00 == 2) {
                z = 1;
            }
            reg_G3_TEXPLTT_BASE = mUnk_e0.mUnk_10 >> (4 - z);
        }
    } else {
        func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_cc.mUnk_00, func_ov000_02100fa0(mUnk_cc.mUnk_04 - 1) - 2,
                                   func_ov000_02100fa0(mUnk_cc.mUnk_08 - 1) - 2, mUnk_cc.mUnk_0c, 0xc);
        if (mUnk_cc.mUnk_10 != -1) {
            s32 z = 0;
            if (mUnk_cc.mUnk_00 == 2) {
                z = 1;
            }
            reg_G3_TEXPLTT_BASE = mUnk_cc.mUnk_10 >> (4 - z);
        }
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = b;
    reg_G3_MTX_TRANS = c;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f84(f), func_ov000_02100f6c(f));
    reg_G3_BEGIN_VTXS = 1;
    if (a == 0) {
        mUnk_e0.func_ov000_02100b68(0x80000, 0x60000, d, e);
    } else {
        mUnk_cc.func_ov000_02100b68(0x80000, 0x60000, d, e);
    }
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

static inline const s32 &func_ov000_020ff30c_inline(const s32 &a, const s32 &b) {
    return a < b ? a : b;
}

static inline const s32 &func_ov000_020ff30c_inline2(const s32 &a, const s32 &b) {
    return a < b ? b : a;
}

void func_ov000_020ff30c(s32 a, s32 b, s32 c, s32 d, u32 e, s32 *f, s32 *g, s32 *h) {
    s32 s = e;
    s32 t;
    s32 r;
    t = func_020c1734((e & 0xfff) - 0x200, 0xc00);
    e = (e & 0xfffff000) |
        func_ov000_020ff30c_inline2(func_ov000_020ff30c_inline(data_ov000_021017a4, t), data_ov000_02101788);
    *f = a + (s32) ((_ll_mul(c - a, s) + 0x800) >> 12);
    r = (s32) ((_ll_mul((s & 0xfff) << 2, (s & 0xfff) - 0x1000) + 0x800) >> 12) / 0x100;
    *g = b + (r + (s32) ((_ll_mul(d - b, s) + 0x800) >> 12));
    e &= 0xfff;
    if (e < 0x55) {
        *h = 0;
    } else if (e < 0xaa) {
        *h = 1;
    } else if (e < 0x100) {
        *h = 2;
    } else if (e < 0xf00) {
        *h = 3;
    } else if (e < 0xf56) {
        *h = 4;
    } else if (e < 0xfab) {
        *h = 5;
    } else {
        *h = 6;
    }
}

#pragma thumb on

static inline void func_ov000_020fe058_inline(Unk020ffee4 d, s32 c, s32 b, u32 a, u32 e) {
    reg_G3_TEXIMAGE_PARAM = (b << 23) | ((c << 20) | ((a >> 3) | (d << 26) | 0x40000000)) | e;
}

static inline s32 func_ov000_020fe058_inline2(s32 a, s32 b, s32 c) {
    s32 q = (func_ov000_02100f84(a) + 0x1800) / 3;
    s32 w = func_ov000_02100f84(b) + 0x1000;
    s32 t = c;
    if (t != 0) {
        w /= t;
    }
    return MUL_FIXED12_ROUNDED(w, q);
}

void Forest::func_v0(u32 a) {
    func_ov000_020fe058_inline((Unk020ffee4) mUnk_7c.mUnk_00, func_ov000_02100fa0(mUnk_7c.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_7c.mUnk_08 - 1) - 2, mUnk_7c.mUnk_0c, 0x000f0000);
    if (mUnk_7c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_7c.mUnk_10 >> (4 - (mUnk_7c.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = 0x001f00d0;
    reg_G3_BEGIN_VTXS = 1;
    mUnk_7c.func_ov000_02100c84(0x80000, 0x60000, 0);
    reg_G3_END_VTXS = 0;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_POLYGON_ATTR = 0x001f00c0;
    s32 d = a * 0x50;
    reg_G3_POLYGON_ATTR = 0x041f00c0;
    reg_G3_MTX_MODE = 2;
    s32 r = -func_ov000_02100f84(d) / 3 + 1000;
    reg_G3_MTX_TRANS = func_ov000_02100f6c(d) / 6;
    reg_G3_MTX_TRANS = r;
    reg_G3_MTX_TRANS = 0;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x800;
    reg_G3_MTX_SCALE = 0x1000;
    G3_RotZ(func_ov000_02100f6c(d), func_ov000_02100f84(d));

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_180.mUnk_00, func_ov000_02100fa0(mUnk_180.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_180.mUnk_08 - 1) - 2, mUnk_180.mUnk_0c, 0xf);
    if (mUnk_180.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_180.mUnk_10 >> (4 - (mUnk_180.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    func_ov000_02100a5c(&mUnk_180, 0, 0, 0x20, 0x20, 0x80000, 0x60000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
    r = func_ov000_020fe058_inline2(a * 0x190, a * 0x7d0, 0x3c);
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_a4.mUnk_00, func_ov000_02100fa0(mUnk_a4.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_a4.mUnk_08 - 1) - 2, mUnk_a4.mUnk_0c, 0xf);
    if (mUnk_a4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_a4.mUnk_10 >> (4 - (mUnk_a4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_a4.func_ov000_02100c84(r * 100 + 0x32000, 0x3a000, -1);
    reg_G3_END_VTXS = 0;

    r = func_ov000_020fe058_inline2(a * 0x190 + 100, a * 0x9c4, 0x3c) / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_b8.mUnk_00, func_ov000_02100fa0(mUnk_b8.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_b8.mUnk_08 - 1) - 2, mUnk_b8.mUnk_0c, 0xf);
    if (mUnk_b8.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_b8.mUnk_10 >> (4 - (mUnk_b8.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    mUnk_b8.func_ov000_02100c84(0xca000, r + 0x50000, -1);
    reg_G3_END_VTXS = 0;

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_cc.mUnk_00, func_ov000_02100fa0(mUnk_cc.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_cc.mUnk_08 - 1) - 2, mUnk_cc.mUnk_0c, 0xf);
    if (mUnk_cc.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_cc.mUnk_10 >> (4 - (mUnk_cc.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_cc.func_ov000_02100c84(0x80000, 0x85000, -2);
    reg_G3_END_VTXS = 0;

    r = func_ov000_020fe058_inline2(a * 100, a * 0xfa0, 30) / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_e0.mUnk_00, func_ov000_02100fa0(mUnk_e0.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_e0.mUnk_08 - 1) - 2, mUnk_e0.mUnk_0c, 0xf);
    if (mUnk_e0.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_e0.mUnk_10 >> (4 - (mUnk_e0.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    mUnk_e0.func_ov000_02100c84(0xe4000, r + 0x43000, -3);
    reg_G3_END_VTXS = 0;

    r = func_ov000_020fe058_inline2(a * 100 + 25, a * 0x1194, 30) / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_f4.mUnk_00, func_ov000_02100fa0(mUnk_f4.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_f4.mUnk_08 - 1) - 2, mUnk_f4.mUnk_0c, 0xf);
    if (mUnk_f4.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_f4.mUnk_10 >> (4 - (mUnk_f4.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r *= 100;
    mUnk_f4.func_ov000_02100c84(0x24000, r + 0x3c000, -3);
    reg_G3_END_VTXS = 0;

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_108.mUnk_00, func_ov000_02100fa0(mUnk_108.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_108.mUnk_08 - 1) - 2, mUnk_108.mUnk_0c, 0xf);
    if (mUnk_108.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_108.mUnk_10 >> (4 - (mUnk_108.mUnk_00 == 2));
    }
    reg_G3_BEGIN_VTXS = 1;
    r = func_ov000_020fe058_inline2(a * 100, a * 0x1f40, 50) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xe74);
    reg_G3_MTX_TRANS = (-0x514);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0xe74);
    reg_G3_MTX_TRANS = (0x514);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 0, 0, 32, 24, 0x1a000, 0x7f000, -4);
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100 + 5, a * 0x2134, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xc1c);
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0xc1c);
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 16, 24, 42, 50, 0x27000, 0x98000, -4);
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100 + 10, a * 0x1b58, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 40, 30, 73, 55, 0x43000, 0xa2000, -4);
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100 + 15, a * 0x2328, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x7d0);
    reg_G3_MTX_TRANS = (-0xe10);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0x7d0);
    reg_G3_MTX_TRANS = (0xe10);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 55, 57, 77, 70, 0x4c000, 0xb2000, -4);
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100 + 20, a * 0x251c, 70) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x258);
    reg_G3_MTX_TRANS = (-0xed8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0x258);
    reg_G3_MTX_TRANS = (0xed8);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 95, 61, 119, 72, 0x75000, 0xb5000, -4);
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100 + 25, a * 0x1770, 150) * 30 / 2;
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (-0xfa0);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0xfa0);
    reg_G3_MTX_TRANS = (0);
    func_ov000_02100a5c(&mUnk_108, 122, 49, 155, 78, 0x94000, 0xb3000, -4);
    G3X_InitMtxStack();
    reg_G3_END_VTXS = 0;

    r = func_ov000_020fe058_inline2(a * 100 + 5, a * 0xbb8, 80) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_11c.mUnk_00, func_ov000_02100fa0(mUnk_11c.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_11c.mUnk_08 - 1) - 2, mUnk_11c.mUnk_0c, 0xf);
    if (mUnk_11c.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_11c.mUnk_10 >> (4 - (mUnk_11c.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0x9c4);
    reg_G3_MTX_TRANS = (-0xc80);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (-0x9c4);
    reg_G3_MTX_TRANS = (0xc80);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_11c.func_ov000_02100c84(0xb1000, 0xa5000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100 + 15, a * 0xbb8, 70) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_130.mUnk_00, func_ov000_02100fa0(mUnk_130.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_130.mUnk_08 - 1) - 2, mUnk_130.mUnk_0c, 0xf);
    if (mUnk_130.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_130.mUnk_10 >> (4 - (mUnk_130.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0x3e8);
    reg_G3_MTX_TRANS = (-0xbb8);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0x3e8);
    reg_G3_MTX_TRANS = (0xbb8);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_130.func_ov000_02100c84(0x70000, 0x9e000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100, a * 0xdac, 80) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_144.mUnk_00, func_ov000_02100fa0(mUnk_144.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_144.mUnk_08 - 1) - 2, mUnk_144.mUnk_0c, 0xf);
    if (mUnk_144.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_144.mUnk_10 >> (4 - (mUnk_144.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (-0x320);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (0x320);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_144.func_ov000_02100c84(0xc6000, 0x7d000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    r = func_ov000_020fe058_inline2(a * 100 + 25, a * 0xaf0, 50) * 30 / 2;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_158.mUnk_00, func_ov000_02100fa0(mUnk_158.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_158.mUnk_08 - 1) - 2, mUnk_158.mUnk_0c, 0xf);
    if (mUnk_158.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_158.mUnk_10 >> (4 - (mUnk_158.mUnk_00 == 2));
    }
    reg_G3_MTX_MODE = 2;
    reg_G3_MTX_TRANS = (-0xd48);
    reg_G3_MTX_TRANS = (-0x1f4);
    reg_G3_MTX_TRANS = (0);
    G3_RotZ(func_ov000_02100f6c(r), func_ov000_02100f84(r));
    reg_G3_MTX_TRANS = (0xd48);
    reg_G3_MTX_TRANS = (0x1f4);
    reg_G3_MTX_TRANS = (0);
    reg_G3_BEGIN_VTXS = 1;
    mUnk_158.func_ov000_02100c84(0x35000, 0x70000, -4);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();

    s32 n = a + 0x9c;
    u32 z, c;
    s32 x = func_ov000_02100f84(n * 200) / 0x100 + 8;
    s32 y = func_ov000_02100f84(n * 1000);
    z = n * 4 + MUL_FIXED12_ROUNDED(y, x);
    s32 l = func_ov000_02100f84(n * 200) / 0x80 + 8;
    y = func_ov000_02100f84(n * 1000);
    c = n * 2 + MUL_FIXED12_ROUNDED(y, l);
    z = z * 10 / 10;
    c = c * 10 / 10 % 0xc0;
    func_ov000_020fdf3c(z & 0xff, c, 0x1000, (s16) (n * 1000 + func_ov000_02100f6c(n * 1000)));

    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_90.mUnk_00, func_ov000_02100fa0(mUnk_90.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_90.mUnk_08 - 1) - 2, mUnk_90.mUnk_0c, 0xf);
    if (mUnk_90.mUnk_10 != -1) {
        reg_G3_TEXPLTT_BASE = mUnk_90.mUnk_10 >> (4 - (mUnk_90.mUnk_00 == 2));
    }
    reg_G3_POLYGON_ATTR = (((func_ov000_02100f84(a * 0x1f40) + 0x1000) / 2 * 7) / 0x1000 + 24) << 16 | 0xc0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_COLOR = 0x7fff;
    mUnk_90.func_ov000_02100c84(0x8c000, 0x6e000, -5);
    reg_G3_END_VTXS = 0;
    reg_G3_POLYGON_ATTR = 0x011f00c0;
    s32 s1;
    s32 s2;
    s32 s3;
    s16 h1 = a * 96 + 0xdcc6;
    func_ov000_020ff30c(0xc0, 0x78, 0x40, 96, h1, &s1, &s2, &s3);
    func_ov000_020fde14((s16) s1, (s16) s2, -3, 0x1000, (s16) s3, 0);
    s16 h5 = d + 0xd477;
    func_ov000_020ff30c(0x46, 0x9b, 0xaa, 0xa0, h5, &s1, &s2, &s3);
    func_ov000_020fde14((s16) s1, (s16) s2, -3, 0x800, (s16) s3, 1);
    h5 = d + 0xb3b2;
    func_ov000_020ff30c(0xc0, 0x64, 0x74, 0xa0, h5, &s1, &s2, &s3);
    func_ov000_020fde14((s16) s1, (s16) s2, -1, 0x800, (s16) s3, 0);
}

#pragma thumb off
#pragma thumb on

void Forest::func_ov000_020fdf3c(s16 a, s16 b, s32 c, s32 d) {
    reg_G3_MTX_MODE = 3;
    reg_G3_MTX_TRANS = 0xd0000;
    reg_G3_MTX_TRANS = 0xb0000;
    reg_G3_MTX_TRANS = 0;
    G3_RotZ(func_ov000_02100f6c(d), func_ov000_02100f84(d));
    reg_G3_MTX_TRANS = 0xfff30000;
    reg_G3_MTX_TRANS = 0xfff50000;
    reg_G3_MTX_TRANS = 0;
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_16c.mUnk_00, func_ov000_02100fa0(mUnk_16c.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_16c.mUnk_08 - 1) - 2, mUnk_16c.mUnk_0c, 0xf);
    if (mUnk_16c.mUnk_10 != -1) {
        s32 z = 0;
        if (mUnk_16c.mUnk_00 == 2) {
            z = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_16c.mUnk_10 >> (4 - z);
    }
    reg_G3_BEGIN_VTXS = 1;
    mUnk_16c.func_ov000_02100b68(a << 12, b << 12, (-c * 5) / 0x1000, c);
    reg_G3_END_VTXS = 0;
    G3X_InitMtxStack();
}

void Forest::func_ov000_020fde14(s16 a, s16 b, s32 c, s16 d, s32 e, u8 f) {
    e = (s16) (6 - e % 7);
    func_ov000_020fdf3c_inline((Unk020ffee4) mUnk_194.mUnk_00, func_ov000_02100fa0(mUnk_194.mUnk_04 - 1) - 2,
                               func_ov000_02100fa0(mUnk_194.mUnk_08 - 1) - 2, mUnk_194.mUnk_0c, 0xf);
    if (mUnk_194.mUnk_10 != -1) {
        s32 z = 0;
        if (mUnk_194.mUnk_00 == 2) {
            z = 1;
        }
        reg_G3_TEXPLTT_BASE = mUnk_194.mUnk_10 >> (4 - z);
    }
    reg_G3_BEGIN_VTXS = 1;
    if (f == 0) {
        func_ov000_02100910(&mUnk_194, 0, (s16) (e * 27), 0x23, (s16) ((e + 1) * 27), a << 12, b << 12, c, d);
    } else {
        func_ov000_02100910(&mUnk_194, 0x23, (s16) (e * 27), 0, (s16) ((e + 1) * 27), a << 12, b << 12, c, d);
    }
    reg_G3_END_VTXS = 0;
}

UnkStruct_020fdb7c::UnkStruct_020fdb7c()
    : mUnk_08(0), mUnk_0c(0), mUnk_0e(1), mUnk_0f(0), mUnk_14(0), mUnk_18(0), mUnk_1c(0) {
    G3X_InitMtxStack();
    reg_G2_BLDCNT = 0;
    reg_G3_SWAP_BUFFERS = 2;
    G3X_SetClearColor(0, 31, 0x7fff, 63, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    mUnk_00 = new Unk020fdb7cB;
    mUnk_04 = (Back *) func_020b20e8(sizeof(Forest));
    new (mUnk_04) Land;
}

UnkStruct_020fdb7c::~UnkStruct_020fdb7c() {
    func_020b20b0(mUnk_04);
    delete mUnk_00;
    func_020b6750(data_020f5008, 30);
    func_020b6750(data_020f5008, 31);
}

#pragma thumb on

void UnkStruct_020fdb7c::func_ov000_020fcc28() {
    s32 v;
    u32 b;
    u32 c;
    s32 d;
    s32 e;

    if (mUnk_1c != 0) {
        func_020a60ec(&mUnk_10, 226, 1);
        mUnk_1c = 0;
    }
    if (((reg_GX_POWCNT & 0x8000) >> 15) == 0) {
        if (mUnk_0e == 0) {
            v = 1;
        } else {
            v = 0;
        }
    } else {
        v = mUnk_0e;
    }
    mUnk_0e = ((reg_GX_POWCNT & 0x8000) >> 15) == 0 ? 1 : 0;
    if (v != 0) {
        mUnk_00->~Unk020fdb7cB();
        new (mUnk_00) Unk020fdb7cB;
        switch (mUnk_0c) {
            case 0:
                new (mUnk_04) Land;
                break;
            case 1:
                new (mUnk_04) Sea;
                break;
            case 2:
                new (mUnk_04) Forest;
                break;
        }
        mUnk_08 = 0;
    }
    s32 f = func_020a5a10(data_020f4fb0, 50);
    b = mUnk_08;
    mUnk_08 = mUnk_08 + (f != 0 ? 2 : 1);
    if (mUnk_0e != 0) {
        c = mUnk_08;
        if (c % 3180 > 132 && c % 3180 < 300) {
            d = (u32) mUnk_08 % 3180 + 300;
            e = b % 3180 + 300;
            if (d * d * d / 300000 / 50 != e * e * e / 300000 / 50) {
                mUnk_20.func_v2(80);
            }
        }
        if (b % 3180 < 300 && mUnk_08 % 3180 >= 300) {
            func_020a5c0c(data_020f4fb8, 127);
            func_020a5d28(data_020f4fb8, 0x2012);
        }
        if (b / 3180 != mUnk_08 / 3180) {
            mUnk_00->~Unk020fdb7cB();
            new (mUnk_00) Unk020fdb7cB;
            mUnk_0c = (mUnk_0c + 1) % 3;
            switch (mUnk_0c) {
                case 0:
                    new (mUnk_04) Land;
                    break;
                case 1:
                    new (mUnk_04) Sea;
                    break;
                case 2:
                    new (mUnk_04) Forest;
                    break;
            }
        }
        if (v != 0 || (b - 1) / 3180 != (mUnk_08 - 1) / 3180) {
            mUnk_18 = 60;
        }
        if (func_020a60dc(&mUnk_10) == 0 && (b - 1) % 3180 < 360 && (mUnk_08 - 1) % 3180 >= 360) {
            mUnk_1c = 1;
            mUnk_18 = 0;
            mUnk_14 = 127;
        }
    } else {
        if (mUnk_0f == 0 && func_020a60dc(&mUnk_10) == 0 && mUnk_08 % 3180 > 13) {
            mUnk_1c = 1;
            mUnk_18 = 0;
            mUnk_14 = 127;
        }
    }
    if (mUnk_18 != 0) {
        mUnk_18 = mUnk_18 - 1;
        if (mUnk_18 == 0) {
            func_020a60cc(&mUnk_10, 1);
        }
        func_020a5f3c(data_020f4fb4, mUnk_14 * mUnk_18 / 60);
    } else {
        func_020a5f3c(data_020f4fb4, mUnk_14);
    }
}

void func_ov000_020fcb50(s32 a, s16 b) {
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 8;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    s32 c = (s32) (((s64) b * 31 + 0x800) >> 12);
    s32 *d = &data_ov000_0210178c;
    if (*d >= c) {
        d = &c;
    }
    s16 e = *d;
    if (e != 0) {
        reg_G3_POLYGON_ATTR = (e << 16) | 0x0a0000c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_COLOR = a ? 0 : 0x7fff;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0xffec;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    }
}

void UnkStruct_020fdb7c::func_ov000_020fca8c() {
    if (mUnk_0e != 0) {
        u32 x = mUnk_08 % 0xc6c;
        if (x < 0x12c) {
            mUnk_00->func_ov000_021005d0(x);
        } else if (x < 0x168) {
            func_ov000_020fcb50(0, 0x1000);
        } else {
            mUnk_04->func_ov000_0210021c(x);
            if (x < 0x5a) {
                func_ov000_020fcb50(1, (s16) (((0x5a - x) << 12) / 0x5a));
            } else if (x >= 0x168 && x < 0x1d6) {
                func_ov000_020fcb50(0, (s16) (((0x1d6 - x) << 12) / 0x5a));
            } else if (x >= 0xc12 && x < 0xc6c) {
                func_ov000_020fcb50(1, (s16) (((x - 0xc12) << 12) / 0x5a));
            }
        }
    } else {
        mUnk_04->func_ov000_0210021c(mUnk_08);
    }
}

void UnkStruct_020fdb7c::func_ov000_020fca84() {
    mUnk_1c = 1;
}

void UnkStruct_020fdb7c::func_ov000_020fca7c(s32 a) {
    mUnk_0f = 1;
    mUnk_18 = a;
}

s32 UnkStruct_020fdb7c::func_ov000_020fca78() {
    return mUnk_14;
}

void UnkStruct_020fdb7c::func_ov000_020fca74(s32 a) {
    mUnk_14 = a;
}

#pragma thumb off
#pragma thumb on
