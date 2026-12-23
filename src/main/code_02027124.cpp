#include "main/code_02027124.h"
#include "main/code_02022808.h"
#include "main/code_02053f40.h"
#include "main/code_020027b8.h"
#include "main/code_0206facc.h"
#include "main/code_0206fd84.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020b46d8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5bec.h"
#include "main/code_020b62ac.h"
#include "main/code_020b494c.h"
#include "main/code_020b132c.h"
#include "main/code_02006fb8.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02066774.h"
#include "main/code_0206450c.h"
#include "main/code_02006e80.h"
#include "main/code_02028004.h"
#include "main/code_02064494.h"
#include "registers.h"
#include "code_020d3510.h"
#include "code_020d339c.h"
#include "main/code_02020478.h"
#include "fixed_vector_math.h"
#include "main/code_020021e8.h"
#include "main/code_02048acc.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02026558.h"
#include "main/code_02026570.h"
#include "main/code_020b2bb8.h"
#include "main/code_02066e28.h"
#include "main/code_0201f8d4.h"

const u8 data_020dc684[18] = {0, 0, 1, 0, 2, 0, 0, 3, 0, 4, 5, 6, 7, 8, 9, 0, 10, 0};
char *data_020e3ec4[17] = {
    "normal", "kakutou", "doku",  "jimen", "hikou", "musi", "iwa",    "normal", "normal",
    "honoo",  "mizu",    "denki", "kusa",  "koori", "esp",  "normal", "aku",
};
static const s32 data_020dd754[4] = {-0xc00, 0xc00, -0x1000, 0x1000};
static const u16 data_020dd764[16] = {0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff,
                                      0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff};
static char *data_020e62dc[18] = {
    "normalObjDesc", "kakutouObjDesc", "dokuObjDesc",   "jimenObjDesc",  "hikouObjDesc", "musiObjDesc",
    "iwaObjDesc",    "ghostObjDesc",   "haganeObjDesc", "honooObjDesc",  "mizuObjDesc",  "denkiObjDesc",
    "kusaObjDesc",   "kooriObjDesc",   "espObjDesc",    "dragonObjDesc", "akuObjDesc",   0,
};
char data_020e6404[] = "standObjDesc";
char data_020e6414[] = "anchor/anchor_%s.dat";

static inline void func_02027860_inline(Anchor *m) {
    char s[32];
    Unk02027124B *p;
    sprintf(s, data_020e6414, data_020e3ec4[0]);
    p = (Unk02027124B *) m->mUnk_2b0->mFile;
    GetDataFileCache();
    if (p) {
        p->mUnk_52 |= 1;
    }
    func_02066aa8(m, s);
}

static inline void func_02027860_inline2(Vec3 *a, Vec3 *b) {
    Vec3 t;
    t = *b;
    func_020b144c(a, &t);
}

inline Anchor::Anchor() : EffectBase((const void *) 0x898, 0) {
    Vec3 v0;
    Unk02027124B *p;
    AllocTextureVram(GetBillboardTexture(this), 0x2800, 0x200);
    func_020669d8(this, 0x15);
    func_020669d0(this, 0x1e);
    func_02027860_inline(this);
    p = (Unk02027124B *) mUnk_2b0->mFile;
    GetDataFileCache();
    if (p) {
        p->mUnk_52 &= ~1;
    }
    mUnk_2b8 = func_02066a98(this, data_020e6404);
    SetBillboardDataAndRestart(this, mUnk_2b8);
    func_020b1468(&v0, 0, 0, 0x800);
    SetBillboardPosition(this, &v0);
}

inline LineFlash::LineFlash() : EffectBase("flash.dat") {
    Vec3 v1;
    GetBillboardTexture(this)->mFlags |= 0x20;
    func_020669d8(this, 0x15);
    func_020669d0(this, 0x1e);
    mUnk_2b8 = func_02066a98(this, "standObjDesc");
    mUnk_2bc = func_02066a98(this, "hideObjDesc");
    SetBillboardDataAndRestart(this, mUnk_2b8);
    func_020b1468(&v1, 0, 0, 0x800);
    SetBillboardPosition(this, &v1);
}

CaptureLine::CaptureLine()
    : mUnk_48(0), mUnk_1000(-1), mUnk_1004(-1), mUnk_1008(0), mUnk_100c(0xb000), mUnk_1010(100), mUnk_4c78(0),
      mUnk_4c7c(5), mUnk_4c80(0), mUnk_4c81(0), mUnk_4c82(0), mUnk_4c83(0), mUnk_4c88(0), mUnk_4c8c(0), mUnk_4c90(0),
      mUnk_4c94(0), mUnk_4c98(0), mUnk_4c9c(0), mUnk_4ca0(0, 0, 0), mUnk_4cac(0, 0, 0), mUnk_4da8(0), mUnk_4dac(0),
      mUnk_4db0(0), mUnk_4db4(0), mUnk_4dbc(0), mUnk_55c0(0, 0, 0x400), mUnk_dd48(0), mUnk_dd4c(0),
      mUnk_dd50(-100, -100, 0), mUnk_dd5c(0) {
    Vec3 v2;
    Vec3 v3;
    DataFile u;
    CompressibleFile f;
    s32 i;
    mUnk_e1c8 = 0;
    mUnk_e1cc = 0;
    mUnk_e1d0 = 0;
    mUnk_e1d4.x = mUnk_e1d4.y = mUnk_e1d4.z = 0;
    mUnk_e1e0.x = mUnk_e1e0.y = mUnk_e1e0.z = 0;
    mUnk_e1ec.x = mUnk_e1ec.y = mUnk_e1ec.z = 0;
    mUnk_e2a8 = 0;
    mUnk_e2ac = 1;
    mUnk_e2b0 = 0;
    mUnk_e2b4 = 0;
    mUnk_e2b8 = 0;
    mUnk_e2bc = 0;
    mUnk_e2c0 = 0;
    mUnk_e3b0 = 2;
    mUnk_e3b4 = 3;
    mUnk_e3b8 = 0;
    mUnk_e3bc = 0;
    mUnk_e3c0 = 1;
    mUnk_e3c4 = 0;
    mUnk_e3c8 = 4;
    mUnk_0004.mUnk_40 = 2;
    mUnk_0004.mUnk_30 = data_020dd754[0];
    mUnk_0004.mUnk_34 = data_020dd754[1];
    mUnk_0004.mUnk_38 = data_020dd754[2];
    mUnk_0004.mUnk_3c = data_020dd754[3];
    func_020b1468(&v2, 0, 0, 0x1000);
    SetCameraPosition(&mUnk_0004, &v2);
    func_020b1468(&v3, 0, 0, 0);
    func_02027860_inline2(&mUnk_0004.mUnk_10, &v3);
    InitAndOpenFile(&f, "line.dat");
    mUnk_48 = func_020b20e8(((GetFileDataSize(&f) >> 2) + 1) << 2);
    ReadFileData(&f, mUnk_48, 0);
    DC_FlushRange(mUnk_48, GetFileDataSize(&f));
    ClearDataFile(&u);
    LoadDataFileData(&u, mUnk_48, GetFileDataSize(&f));
    for (i = 0; i < 18; i++) {
        mUnk_004c[i] = data_020e62dc[i] ? (u32) FindDataFileEntry(&u, data_020e62dc[i]) : 0;
    }
    for (i = 0; i < 18; i++) {
        if (mUnk_004c[i]) {
            func_020b5f7c(&mUnk_0094[i], ((Unk02007048B *) mUnk_004c[i])->mUnk_0c->mUnk_00,
                          ((Unk02007048B *) mUnk_004c[i])->mUnk_0c->mUnk_04);
            func_020b5fcc(&mUnk_0094[i], 3, ((Unk02007048B *) mUnk_004c[i])->mUnk_08->mUnk_00->mData,
                          ((Unk02007048B *) mUnk_004c[i])->mUnk_08->mUnk_00->mSize, 0, 0);
        }
    }
    func_020b5f7c(&mUnk_0094[18], data_020dd764, 0x20);
    mUnk_4c86 = 0;
    mUnk_4c84 = mUnk_4c86;
    func_020d342c(mUnk_0400, 0, 0xc00);
    func_020d342c(mUnk_1014, 0, 0x3c00);
    func_020d342c(mUnk_4c14, 0, 100);
    func_020d342c(mUnk_4cb8, 0, 0x78);
    func_020d342c(mUnk_4d30, 0, 0x78);
    func_020d342c(mUnk_4dc0, 0, 0x800);
    func_020d342c(&pad_e2c4, 0, 0xec);
    func_020d342c(mUnk_de78, 0, 0xc8);
    for (i = 0; i < 5; i++) {
        mUnk_4c14[i].mUnk_00 = -1;
    }
    mUnk_55cc.mUnk_84 |= 1;
    mUnk_5888.mUnk_84 |= 1;
    ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
    reg_G2_BG3CNT |= 0x40;
    mUnk_e3cc = func_020200e8(data_020f18c8);
    func_020273bc(this, 0, 0, 0);
    if ((f.mStat & 0x10) != 0 ? 1 : 0) {
        FS_CloseFile(&f);
    }
}

static inline Vec3 func_02027124_inline(UnkStruct_020f44bc_2 *p) {
    Vec3 t;
    if (p) {
        return p->mUnk_19ec;
    }
    t.z = 0;
    t.y = 0;
    t.x = 0;
    return t;
}

CaptureLine::~CaptureLine() {
    if (mUnk_48) {
        ::operator delete(mUnk_48);
    }
    func_02020550(this);
}

inline Billboard::~Billboard() {
    DestructTextureVram(&mUnk_8c);
    DestructTextureVram(&mUnk_3c);
}
inline CaptureEffect::~CaptureEffect() {}

inline Unk02028004::~Unk02028004() {
    func_020b20b0(mUnk_18);
    func_020b20b0(mUnk_14);
    func_020b20b0(mUnk_10);
}

Unk02027124C::~Unk02027124C() {}

s32 func_02027668(CaptureLine *a, s32 *b) {
    s32 d;
    s32 e;
    s32 f;
    s32 k;
    s32 g;
    s32 h;
    if (a->mUnk_1000 >= 0) {
        d = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_3c : 0;
        d -= (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_38 : 0;
        k = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_30 : 0;
        f = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_34 : 0;
        e = k - f;
        g = (s16) a->mUnk_0400[a->mUnk_1000].mUnk_00;
        h = (s16) a->mUnk_0400[a->mUnk_1000].mUnk_02;
        g = (g - 128) << 5;
        h = (96 - h) << 5;
        b[0] = FX_DivS32((g + (d >> 1)) << 8, d);
        b[1] = FX_DivS32((h + (e >> 1)) * 192, e);
        return 1;
    }
    return 0;
}

s32 func_020275ec(CaptureLine *a, s32 *b) {
    s32 d;
    s32 e;
    s32 f;
    s32 k;
    s32 g;
    s32 h;
    if (a->mUnk_1000 >= 0) {
        d = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_3c : 0;
        d -= (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_38 : 0;
        k = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_30 : 0;
        f = (a->mUnk_0004.mUnk_40 == 2) ? a->mUnk_0004.mUnk_34 : 0;
        e = k - f;
        g = (s16) a->mUnk_0400[0].mUnk_00;
        h = (s16) a->mUnk_0400[0].mUnk_02;
        g = (g - 128) << 5;
        h = (96 - h) << 5;
        b[0] = FX_DivS32((g + (d >> 1)) << 8, d);
        b[1] = FX_DivS32((h + (e >> 1)) * 192, e);
        return 1;
    }
    return 0;
}

Vec3 func_02027570(CaptureLine *b) {
    Vec3 v;
    Vec3 w;
    v = func_02027124_inline(data_020f44bc->mUnk_6f2c);
    func_020b1468(&w, v.x + ((b->mUnk_4c84 + 8) << 9), 0, v.z + ((b->mUnk_4c86 + 3) << 9));
    return w;
}

void func_020273bc(CaptureLine *a, s32 b, s32 c, s32 d) {
    char v1[36];
    Unk02027124B *p;
    a->mUnk_e1f8 = b;
    a->mUnk_e1fc = c;
    a->mUnk_e204 = d;
    switch (b) {
        case 0:
            a->mUnk_e200 = 0;
            break;
        case 1:
            a->mUnk_e200 = c * 60;
            break;
        case 2:
            a->mUnk_e200 = c * 60;
            break;
        case 3:
            a->mUnk_e200 = c * 60;
            break;
        case 4:
            a->mUnk_e200 = c * 60;
            break;
        case 5:
            a->mUnk_e200 = c * 60;
            break;
        case 6:
            a->mUnk_e200 = c * 60;
            break;
        case 7:
            a->mUnk_e200 = c * 60;
            break;
        case 8:
            a->mUnk_e200 = c * 60;
            break;
        case 9:
            a->mUnk_e200 = c * 60;
            break;
        case 10:
            a->mUnk_e200 = c * 60;
            break;
        case 11:
            a->mUnk_e200 = c * 60;
            break;
        case 12:
            a->mUnk_e200 = c * 60;
            break;
        case 13:
            a->mUnk_e200 = c * 60;
            break;
        case 14:
            a->mUnk_e200 = c;
            break;
        case 15:
            a->mUnk_e200 = c * 60;
            break;
        case 16:
            a->mUnk_e200 = c;
            break;
        case 17:
            a->mUnk_e200 = c;
            break;
    }
    sprintf(v1, data_020e6414, data_020e3ec4[a->mUnk_e1f8]);
    p = (Unk02027124B *) a->mUnk_55cc.mUnk_2b0->mFile;
    GetDataFileCache();
    if (p) {
        p->mUnk_52 |= 1;
    }
    func_02066aa8(&a->mUnk_55cc, v1);
    p = (Unk02027124B *) a->mUnk_55cc.mUnk_2b0->mFile;
    GetDataFileCache();
    if (p) {
        p->mUnk_52 &= ~1;
    }
    a->mUnk_55cc.mUnk_2b8 = func_02066a98(&a->mUnk_55cc, data_020e6404);
    SetBillboardDataAndRestart(&a->mUnk_55cc, a->mUnk_55cc.mUnk_2b8);
    a->mUnk_5888.mUnk_87 = data_020dc684[func_02026558(a)];
    s32 e = a->mUnk_e200;
    MenuBase *q = data_020f4724->mUnk_09c;
    if (q) {
        q->func_v16(e);
    }
}

static inline s32 func_02027124_inline2(s32 g) {
    return g + 20;
}

void func_02027274(CaptureLine *a, Vec3 *b) {
    Vec3 v;
    s16 c;
    s16 d;
    s32 j = 0;
    s32 i;
    v = func_02027124_inline(data_020f44bc->mUnk_6f2c);
    c = (s16) ((((b->x - v.x - 0x1000) >> 9) - 128) << 5);
    d = (s16) ((((b->z - b->y - v.z - 0x600) >> 9) - 96) << 5);
    for (i = 0; i < 24; i++) {
        s32 e;
        s32 f;
        s32 g;
        s32 h;
        Unk020b2bfc *p = &data_020f44bc->mUnk_04;
        s32 k = func_020b2bd4(p, 0x6488);
        Unk020b2bfc *q;
        if (k >= 0) {
            e = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -data_020df688[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= func_020b2bd4(p, 20) + 20;
        f = (e << 4) >> 16;
        q = &data_020f44bc->mUnk_04;
        h = func_020b2bd4(q, 0x6488);
        h = (h < 0) ? -h : h;
        g = func_020b2bd4(q, 20);
        g = (data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * func_02027124_inline2(g) << 4) >> 16;
        if (func_02026608(a, 10, c, d, (s16) (f * 2), (s16) (g * 2), 60) == ~j) {
            break;
        }
    }
}

void func_02027124(CaptureLine *a, Vec3 *b) {
    Vec3 v;
    s16 c;
    s16 d;
    s32 j = 0;
    s32 i;
    v = func_02027124_inline(data_020f44bc->mUnk_6f2c);
    c = (s16) ((b->x - v.x - 0x1000 >> 9) - 128 << 5);
    d = (s16) ((b->z - b->y - v.z - 0x600 >> 9) - 96 << 5);
    for (i = 0; i < 24; i++) {
        s32 e;
        s16 f;
        s32 g;
        s32 h;
        Unk020b2bfc *p = &data_020f44bc->mUnk_04;
        s32 k = func_020b2bd4(p, 0x6488);
        Unk020b2bfc *q;
        if (k >= 0) {
            e = data_020df688[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -data_020df688[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= func_020b2bd4(p, 20) + 20;
        f = (s16) (e >> 12);
        q = &data_020f44bc->mUnk_04;
        h = func_020b2bb8(q, 0x1922);
        h = (h < 0) ? (-h) : (h);
        g = func_020b2bd4(q, 20);
        g = (s16) -
            ((u32) (data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * func_02027124_inline2(g)) >> 12);
        if (func_02026608(a, 11, c, d, f, g * 3, 60) == ~j) {
            break;
        }
    }
}
