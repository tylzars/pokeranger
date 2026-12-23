#include "main/code_02021cc0.h"
#include "main/code_02007048.h"
#include "main/code_0200568c.h"
#include "main/code_020b62ac.h"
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
#include "main/code_0200568c.h"
#include "main/code_020b5bec.h"
#include "main/code_020b494c.h"
#include "main/code_020b132c.h"
#include "main/code_02006fb8.h"
#include "main/code_02007010.h"
#include "main/code_020070c8.h"
#include "main/code_02066774.h"
#include "main/code_0206450c.h"
#include "main/code_02006e80.h"
#include "main/code_02064494.h"
#include "registers.h"
#include "code_020d3510.h"
#include "code_020d339c.h"
#include "main/code_02020478.h"
#include "fixed_vector_math.h"
#include "main/code_020021e8.h"
#include "main/code_02048acc.h"
#include "main/code_02047210.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_020b2bb8.h"
#include "main/code_02066e28.h"
#include "main/code_0201f8d4.h"
#include "main/code_02007818.h"
#include "main/code_0204307c.h"
#include "itcm/code_01ff9ddc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02003260.h"
#include "main/code_020c3d6c.h"
#include "main/code_020346f0.h"
#include "main/code_0206a390.h"
#include "fixed_arctangent.h"
#include "code_020c1504.h"
#include "code_020c1b28.h"
#include "main/code_0206b158.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"
#include "main/code_02001afc.h"
#include "main/code_020655e0.h"
#include "main/code_02065658.h"
#include "main/code_0206b4ac.h"
#include "main/code_0206eb08.h"
#include "main/code_0206ec18.h"
#include "main/code_0206efd8.h"
#include "main/code_020b12fc.h"
#include "fixed_vector_math_4.h"
#include "main/code_02065670.h"
#include "main/code_0206efac.h"
#include "main/code_02040018.h"
#include "main/code_0206b98c.h"
#include "main/code_0206e34c.h"
#include "main/code_020621d8.h"
#include "main/code_02021460.h"
#include "itcm/code_01ffa148.h"
#include "main/code_020207ac.h"
#include "main/code_02035760.h"
#include "main/code_020b2bfc.h"
#include "main/code_020b6508.h"
#include "main/code_02020ea8.h"

inline void Anchor::func_02027860_inline(s32 a) {
    static char *data_020e3ec4[17] = {
        "normal", "kakutou", "doku",  "jimen", "hikou", "musi", "iwa",    "normal", "normal",
        "honoo",  "mizu",    "denki", "kusa",  "koori", "esp",  "normal", "aku",
    };
    char s[32];
    CachedDataFile *p;
    sprintf(s, "anchor/anchor_%s.dat", data_020e3ec4[a]);
    p = mUnk_2b0->mFile;
    GetDataFileCache();
    if (p) {
        p->mFlags |= 1;
    }
    func_02066aa8(this, s);
    p = mUnk_2b0->mFile;
    GetDataFileCache();
    if (p) {
        p->mFlags &= ~1;
    }
    mUnk_2b8 = func_02066a98(this, "standObjDesc");
    SetBillboardDataAndRestart(this, mUnk_2b8);
}

static char *data_020e62dc[18] = {
    "normalObjDesc", "kakutouObjDesc", "dokuObjDesc",   "jimenObjDesc",  "hikouObjDesc", "musiObjDesc",
    "iwaObjDesc",    "ghostObjDesc",   "haganeObjDesc", "honooObjDesc",  "mizuObjDesc",  "denkiObjDesc",
    "kusaObjDesc",   "kooriObjDesc",   "espObjDesc",    "dragonObjDesc", "akuObjDesc",   0,
};
static const s32 data_020dd754[4] = {-0xc00, 0xc00, -0x1000, 0x1000};
static const u16 data_020dd764[16] = {0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff,
                                      0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff, 0x3ff};

static inline void func_02027860_inline2(Vec3 *a, Vec3 *b) {
    Vec3 t;
    t = *b;
    CopyVec(a, &t);
}

inline Anchor::Anchor() : EffectBase((const void *) 0x898, 0) {
    Vec3 v0;
    AllocTextureVram(GetBillboardTexture(this), 0x2800, 0x200);
    func_020669d8(this, 0x15);
    func_020669d0(this, 0x1e);
    func_02027860_inline(0);
    SetVec(&v0, 0, 0, 0x800);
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
    SetVec(&v1, 0, 0, 0x800);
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
    SetVec(&v2, 0, 0, 0x1000);
    SetCameraPosition(&mUnk_0004, &v2);
    SetVec(&v3, 0, 0, 0);
    func_02027860_inline2(&mUnk_0004.mUnk_10, &v3);
    InitAndOpenFile(&f, "line.dat");
    mUnk_48 = AllocBlock(((GetFileDataSize(&f) >> 2) + 1) << 2);
    ReadFileData(&f, mUnk_48, 0);
    DC_FlushRange(mUnk_48, GetFileDataSize(&f));
    ClearDataFile(&u);
    LoadDataFileData(&u, mUnk_48, GetFileDataSize(&f));
    for (i = 0; i < 18; i++) {
        mUnk_004c[i] = data_020e62dc[i] ? (Unk02007048B *) FindDataFileEntry(&u, data_020e62dc[i]) : 0;
    }
    for (i = 0; i < 18; i++) {
        if (mUnk_004c[i]) {
            func_020b5f7c(&mUnk_0094[i], mUnk_004c[i]->mUnk_0c->mUnk_00, mUnk_004c[i]->mUnk_0c->mUnk_04);
            func_020b5fcc(&mUnk_0094[i], 3, mUnk_004c[i]->mUnk_08->mUnk_00->mData,
                          mUnk_004c[i]->mUnk_08->mUnk_00->mSize, 0, 0);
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

static inline Vec3 func_02027124_inline(Map *p) {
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
inline CaptureNumberMgr::~CaptureNumberMgr() {
    FreeBlock(mMarkFile);
    FreeBlock(mOkFile);
    FreeBlock(mDigitFile);
}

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
    SetVec(&w, v.x + ((b->mUnk_4c84 + 8) << 9), 0, v.z + ((b->mUnk_4c86 + 3) << 9));
    return w;
}

inline void LineFlash::func_020273bc_inline(s32 a) {
    static const u8 data_020dc684[18] = {0, 0, 1, 0, 2, 0, 0, 3, 0, 4, 5, 6, 7, 8, 9, 0, 10, 0};
    mUnk_87 = data_020dc684[a];
}

void func_020273bc(CaptureLine *a, s32 b, s32 c, s32 d) {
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
    a->mUnk_55cc.func_02027860_inline(a->mUnk_e1f8);
    a->mUnk_5888.func_020273bc_inline(func_02026558(a));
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
        RandomState *p = &data_020f44bc->mUnk_04;
        s32 k = RandomBelow(p, 0x6488);
        RandomState *q;
        if (k >= 0) {
            e = gSinCosTable[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -gSinCosTable[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= RandomBelow(p, 20) + 20;
        f = (e << 4) >> 16;
        q = &data_020f44bc->mUnk_04;
        h = RandomBelow(q, 0x6488);
        h = (h < 0) ? -h : h;
        g = RandomBelow(q, 20);
        g = (gSinCosTable[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * func_02027124_inline2(g) << 4) >> 16;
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
        RandomState *p = &data_020f44bc->mUnk_04;
        s32 k = RandomBelow(p, 0x6488);
        RandomState *q;
        if (k >= 0) {
            e = gSinCosTable[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -gSinCosTable[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= RandomBelow(p, 20) + 20;
        f = (s16) (e >> 12);
        q = &data_020f44bc->mUnk_04;
        h = RandomSigned(q, 0x1922);
        h = (h < 0) ? (-h) : (h);
        g = RandomBelow(q, 20);
        g = (s16) -
            ((u32) (gSinCosTable[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] * func_02027124_inline2(g)) >> 12);
        if (func_02026608(a, 11, c, d, f, g * 3, 60) == ~j) {
            break;
        }
    }
}

// Spawns the effect of a capture line mode number; numbers without one spawn nothing
void SpawnCaptureLineTypeEffect(CaptureLine *captureLine, Unk02003260A *character, Vec3 *position, s32 type, s32 e) {
    s32 effectId = 0;
    switch (type) {
        case 2:
            effectId = 0x163;
            break;
        case 4:
            effectId = 0x164;
            break;
        case 7:
            effectId = 0x165;
            break;
        case 9:
            effectId = 0x166;
            break;
        case 10:
            effectId = 0x167;
            break;
        case 11:
            effectId = 0x168;
            break;
        case 14:
            effectId = 0x169;
            break;
        case 12:
            effectId = 0x16a;
            break;
        case 13:
            effectId = 0x16b;
            break;
        case 16:
            effectId = 0x16c;
            break;
        case 0:
            effectId = 0x16d;
            break;
    }
    if (effectId != 0) {
        func_02023634(captureLine, character, effectId, position, type, e);
    }
}

void RemoveLineCharacter(CaptureLine *line, void *character) {
    s32 i;
    s32 j;
    s32 noLooped = 0;
    Unk02003260A *emptyLooped = NULL;
    s32 noRepeat = 0;
    Unk02003260A *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;

    for (i = 0; i < 10; i++) {
        entry = &line->mUnk_4cb8[i];
        if (IsCharacterHandleValid(entry) != 0) {
            s32 current;
            if (IsCharacterHandleValid(entry) != 0) {
                current = (s32) entry->mCharacter.mCharacter;
            } else {
                current = noLooped;
            }
            if ((s32) character == current) {
                SetCharacterHandle(&entry->mCharacter, emptyLooped);
            }
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mUnk_4d30[j];
        if (IsCharacterHandleValid(repeatEntry) != 0) {
            s32 repeatCurrent;
            if (IsCharacterHandleValid(repeatEntry) != 0) {
                repeatCurrent = (s32) repeatEntry->mCharacter.mCharacter;
            } else {
                repeatCurrent = noRepeat;
            }
            if ((s32) character == repeatCurrent) {
                SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
            }
        }
    }
}

void RemoveAllLineCharacters(CaptureLine *line) {
    s32 i;
    s32 j;
    Pokemon *noCharacter = NULL;
    Unk02003260A *emptyLooped = NULL;
    Unk02003260A *emptyRepeat = NULL;
    LineCharacter *entry;
    LineCharacter *repeatEntry;
    for (i = 0; i < 10; i++) {
        entry = &line->mUnk_4cb8[i];
        if (IsCharacterHandleValid(entry) != 0) {
            Pokemon *character;
            if (IsCharacterHandleValid(entry) != 0) {
                character = (Pokemon *) entry->mCharacter.mCharacter;
            } else {
                character = noCharacter;
            }
            character->ResetCaptureCount();
            SetCharacterHandle(&entry->mCharacter, emptyLooped);
        }
    }
    for (j = 0; j < 10; j++) {
        repeatEntry = &line->mUnk_4d30[j];
        if (IsCharacterHandleValid(repeatEntry) != 0) {
            SetCharacterHandle(&repeatEntry->mCharacter, emptyRepeat);
        }
    }
}

s32 GetLineLengthLimit(CaptureLine *line) {
    if (line->mUnk_e1f8 == 16) {
        return line->mUnk_1010 << 1;
    }
    return line->mUnk_1010;
}

#pragma thumb off

void func_02026ca8(Unk02022808K *a, s32 b) {
    s32 i;
    Unk02022808K *e;
    for (i = 0; i < b; i++) {
        switch (a[i].mUnk_00) {
            case 1:
            case 2:
            case 3:
                e = &a[i];
                if (e->mUnk_01 != 0) {
                    e->mUnk_01--;
                    break;
                }
                e->mUnk_02 -= 12;
                if (e->mUnk_02 < 4) {
                    a[i].mUnk_00 = 0;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 4:
            case 5:
            case 6:
                e = &a[i];
                e->mUnk_02--;
                if (e->mUnk_02 < 1) {
                    a[i].mUnk_00 = 0;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 7:
                e = &a[i];
                e->mUnk_01--;
                if (e->mUnk_01 < 1) {
                    a[i].mUnk_00 = 0;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 8:
                e = &a[i];
                e->mUnk_01--;
                if (e->mUnk_01 < 1) {
                    a[i].mUnk_00 = 9;
                    e->mUnk_0c = -e->mUnk_0c >> 1;
                    e->mUnk_0e = -e->mUnk_0e >> 1;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 9:
                e = &a[i];
                e->mUnk_02 -= 8;
                if (e->mUnk_02 < 1) {
                    a[i].mUnk_00 = 0;
                    break;
                }
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 10:
                e = &a[i];
                e->mUnk_02 -= 12;
                if (e->mUnk_02 < 1) {
                    a[i].mUnk_00 = 0;
                    break;
                }
                e->mUnk_06 += 0x600;
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                break;
            case 11:
                e = &a[i];
                e->mUnk_02 -= 12;
                if (e->mUnk_02 < 1) {
                    a[i].mUnk_00 = 0;
                    break;
                }
                e->mUnk_06 += 0x600;
                e->mUnk_08 += e->mUnk_0c;
                e->mUnk_0a += e->mUnk_0e;
                e->mUnk_0e += 8;
                break;
        }
    }
}

void func_02026864(Unk02022808K *a, s32 b, s32 c) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 n;
    s32 o;
    s32 p;
    s32 q;
    s32 r;
    s32 s;
    s32 t;
    s32 u;
    s32 v;
    s32 w;
    m = (c << 13 & 0xffff) >> 4 << 1;
    o = ((c << 13) + 0x5555 & 0xffff) >> 4 << 1;
    n = ((c << 13) + 0xaaaa & 0xffff) >> 4 << 1;
    reg_G3_TEXIMAGE_PARAM = 0x20000000;
    k = gSinCosTable[m + 1];
    l = gSinCosTable[m];
    p = gSinCosTable[o + 1];
    q = gSinCosTable[o];
    r = gSinCosTable[n + 1];
    s = gSinCosTable[n];
    for (i = 0; i < b; i++) {
        Unk02022808K *e;
        w = a[i].mUnk_00;
        if (w == 0) {
            continue;
        }
        if (w == 1 && a[i].mUnk_01 != 0) {
            continue;
        }
        e = &a[i];
        j = e->mUnk_08;
        t = e->mUnk_0a;
        u = e->mUnk_02;
        v = e->mUnk_04;
        switch (w) {
            case 4:
            case 5:
            case 6:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = v;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) j | (u16) (s16) (t - u) << 16;
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY = (u16) (s16) (j - u) | (u16) (s16) (t + u) << 16;
                reg_G3_VTX_XY = (u16) (s16) (j + u) | (u16) (s16) (t + u) << 16;
                reg_G3_END_VTXS = 0;
                break;
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
                reg_G3_POLYGON_ATTR = 0x031e00c0;
                reg_G3_COLOR = v;
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) (s16) (j + (s16) (l * u >> 12)) | (u16) (s16) (t + (s16) (k * u >> 12)) << 16;
                reg_G3_VTX_16 = 0xfc00;
                reg_G3_VTX_XY = (u16) (s16) (j + (s16) (q * u >> 12)) | (u16) (s16) (t + (s16) (p * u >> 12)) << 16;
                reg_G3_VTX_XY = (u16) (s16) (j + (s16) (s * u >> 12)) | (u16) (s16) (t + (s16) (r * u >> 12)) << 16;
                reg_G3_END_VTXS = 0;
                break;
            case 10:
            case 11:
                m = (e->mUnk_06 & 0xffff) >> 4 << 1;
                reg_G3_POLYGON_ATTR = 0x031700c0;
                reg_G3_COLOR = v;
                reg_G3_MTX_PUSH = 0;
                reg_G3_MTX_TRANS = j;
                reg_G3_MTX_TRANS = t;
                reg_G3_MTX_TRANS = -1024;
                s32 x = gSinCosTable[m + 1];
                s32 y = gSinCosTable[m];
                MultRotationX(y, x);
                MultRotationY(y, x);
                reg_G3_BEGIN_VTXS = 0;
                reg_G3_VTX_16 = (u16) (s16) -u << 16;
                reg_G3_VTX_16 = 0;
                reg_G3_VTX_XY = (u16) (s16) -u | (u16) u << 16;
                reg_G3_COLOR = 0x7fff;
                reg_G3_VTX_XY = (u16) u | (u16) u << 16;
                reg_G3_END_VTXS = 0;
                reg_G3_MTX_POP = 1;
                break;
        }
    }
}

s32 func_02026608(CaptureLine *a, s32 b, s16 c, s16 d, s16 e, s16 f, u8 g) {
    s32 i;
    for (i = a->mUnk_4dbc; i < 128; i++) {
        if (a->mUnk_4dc0[i].mUnk_00 == 0) {
            break;
        }
    }
    a->mUnk_4dbc = i;
    if (i >= 128) {
        return -1;
    }
    a->mUnk_4dc0[i].mUnk_00 = b;
    a->mUnk_4dc0[i].mUnk_08 = c;
    a->mUnk_4dc0[i].mUnk_0a = d;
    a->mUnk_4dc0[i].mUnk_0c = e;
    a->mUnk_4dc0[i].mUnk_0e = f;
    a->mUnk_4dc0[i].mUnk_01 = g;
    switch (b) {
        case 1:
        case 2:
        case 3:
            a->mUnk_4dc0[i].mUnk_0c >>= 1;
            a->mUnk_4dc0[i].mUnk_0e >>= 1;
            a->mUnk_4dc0[i].mUnk_02 = 192;
            switch (b) {
                case 1:
                    a->mUnk_4dc0[i].mUnk_04 = 0x7fff;
                    break;
                case 2:
                    a->mUnk_4dc0[i].mUnk_04 = 0x3ff;
                    break;
                case 3:
                    a->mUnk_4dc0[i].mUnk_04 = 0x1f;
                    break;
            }
            break;
        case 4:
        case 5:
        case 6:
            a->mUnk_4dc0[i].mUnk_02 = 64;
            switch (b) {
                case 4:
                    a->mUnk_4dc0[i].mUnk_04 = 0x7fff;
                    break;
                case 5:
                    a->mUnk_4dc0[i].mUnk_04 = 0x3ff;
                    break;
                case 6:
                    a->mUnk_4dc0[i].mUnk_04 = 0x1f;
                    break;
            }
            break;
        case 7:
        case 8:
            a->mUnk_4dc0[i].mUnk_04 = 0x7fff;
            a->mUnk_4dc0[i].mUnk_02 = 128;
            break;
        case 10:
        case 11:
            a->mUnk_4dc0[i].mUnk_08 += e * RandomBelow(&data_020f44bc->mUnk_04, 8);
            a->mUnk_4dc0[i].mUnk_0a += f * RandomBelow(&data_020f44bc->mUnk_04, 8);
            a->mUnk_4dc0[i].mUnk_06 = NextRandom(&data_020f44bc->mUnk_04);
            a->mUnk_4dc0[i].mUnk_02 = RandomBelow(&data_020f44bc->mUnk_04, 128) + 256;
            if (b == 10) {
                a->mUnk_4dc0[i].mUnk_04 = 0x3ff;
            } else {
                a->mUnk_4dc0[i].mUnk_04 = 0x7fe0;
            }
            break;
    }
    return i;
}

void func_020265c8(CaptureLine *a, Unk02022808B *b, s32 c, s32 d) {
    s32 i;
    for (i = 0; i < c; i++) {
        SetLineEdgePoints(a, b, i, d);
    }
}

void func_02026570(CaptureLine *a) {
    s32 i;
    s32 j;
    j = a->mUnk_4c78;
    for (i = 0; i < a->mUnk_4c7c; i++) {
        a->mUnk_4c14[j].mUnk_10 = -4096 - (i << 9);
        j--;
        if (j < 0) {
            j = a->mUnk_4c7c - 1;
        }
    }
}

static const u32 data_020dd784[18] = {0, 0, 3, 0, 5, 0, 0, 0, 0, 6, 9, 2, 8, 7, 4, 0, 1, 0};

u32 func_02026558(CaptureLine *captureLine) {
    return data_020dd784[captureLine->mUnk_e1f8];
}

// Counts down what is left of the mode, then starts the next queued mode or mode 0
void AdvanceCaptureLineType(CaptureLine *captureLine) {
    s32 i;
    if (captureLine->mUnk_e1f8 == 0) {
        return;
    }
    if (captureLine->mUnk_e200 != 0) {
        if (captureLine->mUnk_e2ac != 0) {
            (*(s32 *) &captureLine->mUnk_e200)--;
        }
    }
    if (captureLine->mUnk_e200 != 0) {
        return;
    }
    captureLine->mUnk_0178[1].func_v2(13);
    if (captureLine->mUnk_e2a8 > 0) {
        func_020273bc(captureLine, captureLine->mUnk_e208[0].mUnk_00, captureLine->mUnk_e208[0].mUnk_04, 0);
        captureLine->mUnk_e2a8--;
        for (i = 0; i < captureLine->mUnk_e2a8; i++) {
            captureLine->mUnk_e208[i].mUnk_00 = captureLine->mUnk_e208[i + 1].mUnk_00;
            captureLine->mUnk_e208[i].mUnk_04 = captureLine->mUnk_e208[i + 1].mUnk_04;
            captureLine->mUnk_e208[i].mUnk_08 = captureLine->mUnk_e208[i + 1].mUnk_08;
            captureLine->mUnk_e208[i].mUnk_0c = captureLine->mUnk_e208[i + 1].mUnk_0c;
        }
    } else {
        data_020f18c8->vfunc_79(0);
        func_020273bc(captureLine, 0, 0, 0);
    }
}

#pragma thumb on

void Map::vfunc_61() {}

void Map::vfunc_70(s32 a) {}

void Map::vfunc_60() {}

#pragma thumb off

void func_020261d0(CaptureLine *a) {
    s32 i;
    s32 j;
    s32 k;
    Unk0206a318C p;
    Unk0206a318C q;
    Vec3 v;
    LineCharacter *r;
    LineCharacter *u;
    func_0202601c(a);
    if (a->mUnk_4c94 != 0) {
        v = a->mUnk_4cac;
        SetEffectHandle(&p, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbb, 0, &v, 0, 0, 0xffff, 0, 0, 6));
        SetEffectHandle(&q, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0xbc, 0, &v, 0, 0, 0xffff, 0, 0, 6));
        for (i = 0; i < a->mUnk_4c94; i++) {
            data_020f44bc->mUnk_6f2c->vfunc_61();
        }
        if (data_020f44bc->mUnk_6f2c != 0) {
            data_020f44bc->mUnk_6f2c->vfunc_70(2);
        }
    } else {
        data_020f44bc->mUnk_6f2c->vfunc_60();
    }
    func_02025bbc(a);
    for (j = 0; j < 10; j++) {
        r = &a->mUnk_4cb8[j];
        if (IsCharacterHandleValid(r) != 0) {
            Pokemon *x;
            if (IsCharacterHandleValid(r) != 0) {
                x = (Pokemon *) r->mCharacter.mCharacter;
            } else {
                x = 0;
            }
            x->ReactToLineBreak();
            x->ResetCaptureCount();
            SetCharacterHandle(&r->mCharacter, 0);
        }
    }
    for (k = 0; k < 10; k++) {
        u = &a->mUnk_4d30[k];
        if (IsCharacterHandleValid(u) != 0) {
            SetCharacterHandle(&u->mCharacter, 0);
        }
    }
    func_02020478(a);
    a->mUnk_55cc.mUnk_84 |= 1;
    a->mUnk_5888.mUnk_84 |= 1;
    a->mUnk_1008 = 0;
    a->mUnk_1000 = -1;
}

void func_0202601c(CaptureLine *a) {
    s32 j = 4;
    s16 x;
    s16 y;
    s32 i;
    if (a->mUnk_4c94 > 0) {
        if (a->mUnk_4c94 <= 4) {
            j = 5;
        } else {
            j = 6;
        }
    }
    x = (s16) ((a->mUnk_4ca0.x - 128) << 5);
    y = (s16) ((a->mUnk_4ca0.z - 96) << 5);
    for (i = 0; i < 32; i++) {
        s32 e;
        s16 f;
        s32 g;
        s32 h;
        RandomState *p = &data_020f44bc->mUnk_04;
        s32 k = RandomBelow(p, 0x6488);
        RandomState *q;
        if (k >= 0) {
            e = gSinCosTable[(((k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        } else {
            e = -gSinCosTable[(((-k << 16) / 0x6488 & 0xffff) >> 4) * 2];
        }
        e *= RandomBelow(p, 20) + 20;
        f = (s16) (e >> 12);
        q = &data_020f44bc->mUnk_04;
        h = RandomBelow(q, 0x6488);
        h = (h < 0) ? -h : h;
        g = RandomBelow(q, 20);
        h = gSinCosTable[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
        h *= g + 20;
        if (func_02026608(a, j, x, y, f, (s16) (h >> 12), 0) == -1) {
            break;
        }
    }
}

void func_02025bbc(CaptureLine *a) {
    s32 j = 0;
    s32 z = 0;
    s32 i;
    for (i = 1; i <= a->mUnk_1000; i++) {
        s32 k = j + a->mUnk_0400[i].mUnk_14;
        if (k >= 0x4000) {
            s32 t = j;
            j = k;
            s32 u = 0x4000;
            s32 l = (s16) ((a->mUnk_0400[i - 1].mUnk_00_s - 128) << 5);
            s32 m = (s16) ((a->mUnk_0400[i - 1].mUnk_02_s - 96) << 5);
            s32 m1 = (s16) ((a->mUnk_0400[i].mUnk_00_s - 128) << 5);
            s32 m2 = (s16) ((a->mUnk_0400[i].mUnk_02_s - 96) << 5);
            s32 n = FX_Atan2(l - m1, m - m2);
            s32 o;
            if (n >= 0) {
                o = gSinCosTable[(((n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                o = -gSinCosTable[(((-n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            s32 p = -(o << 5);
            s32 q = -(gSinCosTable[((((n < 0 ? -n : n) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 5);
            s32 x = l << 12;
            s32 y = m << 12;
            n += 0x1922;
            if ((n < 0 ? -n : n) >= 0x6488) {
                n = n % 0x6488;
            }
            if (n > 0x3244) {
                n -= 0x6488;
            }
            if (n <= -0x3244) {
                n += 0x6488;
            }
            s32 f;
            if (n >= 0) {
                f = gSinCosTable[(((n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            } else {
                f = -gSinCosTable[(((-n << 16) / 0x6488 & 0xffff) >> 4) * 2];
            }
            s32 r = -(f << 14) >> 12;
            if (n < 0) {
                n = -n;
            }
            s32 s = -(gSinCosTable[(((n << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 14) >> 12;
            s32 v = 1;
            if (a->mUnk_4c94 > 0) {
                if (a->mUnk_4c94 <= 4) {
                    v = 2;
                } else {
                    v = 3;
                }
            }
            s32 c0 = s << 3 >> 12;
            s32 c1 = r << 3 >> 12;
            s32 c2 = -s << 3 >> 12;
            s32 c3 = -r << 3 >> 12;
            while (t <= k) {
                t += 0x1000;
                x += p;
                y += q;
                if (t >= u) {
                    u += 0x4000;
                    j -= 0x4000;
                    s32 w = a->mUnk_4ca0.x - ((x >> 17) + 128);
                    s32 b = a->mUnk_4ca0.z - ((y >> 17) + 96);
                    u8 c = (u16) (FX_Sqrt((w * w + b * b) << 12) >> 12) >> 3;
                    if (z != 0) {
                        if (func_02026608(a, v, (s16) (x + r >> 12), (s16) (y + s >> 12), (s16) c1, (s16) c0, c) ==
                            -1) {
                            break;
                        }
                    } else {
                        if (func_02026608(a, v, (s16) (x - r >> 12), (s16) (y - s >> 12), (s16) c3, (s16) c2, c) ==
                            -1) {
                            break;
                        }
                    }
                    if (z == 0) {
                        z = 1;
                    } else {
                        z = 0;
                    }
                }
            }
        } else {
            j = k;
        }
    }
}

static inline void func_020253a4_inline(Unk0206a318C *e, EffectEmitter *p) {
    e->mUnk_00 = p;
    if (p != 0) {
        e->mUnk_04 = p->mSerial;
    } else {
        e->mUnk_04 = 0;
    }
}

void func_02025a54(CaptureLine *a) {
    s32 x;
    s32 y;
    a->mUnk_4c81 = (GetPressedKeys(&gInputMgr->mUnk_54) & 0x4000) ? 1 : 0;
    a->mUnk_4c82 = (GetReleasedKeys(&gInputMgr->mUnk_54) & 0x4000) ? 1 : 0;
    a->mUnk_4c80 = (GetHeldKeys(&gInputMgr->mUnk_54) & 0x4000) ? 1 : 0;
    y = (s16) gInputMgr->mUnk_54.mTouchY;
    x = (s16) gInputMgr->mUnk_54.mTouchX;
    if (data_020f18c8->vfunc_91(x, y) != 0) {
        if (a->mUnk_4c81 != 0) {
            a->mUnk_4c80 = 0;
            a->mUnk_4c81 = a->mUnk_4c80;
        }
    }
    if (data_020f4724->mUnk_204 <= 0) {
        a->mUnk_4c80 = 0;
        a->mUnk_4c81 = a->mUnk_4c80;
    }
    if (a->mUnk_4c80 != 0 && x >= 0 && x <= 255 && y >= 0 && y <= 191) {
        a->mUnk_4c84 = x;
        a->mUnk_4c86 = y;
    }
    if (a->mUnk_4c80 != 0 && a->mUnk_4c81 == 0) {
        a->mUnk_e2bc++;
        return;
    }
    a->mUnk_e2bc = 0;
}

void func_02025858(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (a->mUnk_4c14[i].mUnk_00 > 0) {
            switch (a->mUnk_4c14[i].mUnk_04) {
                case 0:
                    a->mUnk_4c14[i].mUnk_04 = a->mUnk_4c14[i].mUnk_04 + 1;
                    break;
                case 1:
                    a->mUnk_4c14[i].mUnk_08 += 0x2000;
                    if (a->mUnk_4c14[i].mUnk_08 >= 0xc000) {
                        a->mUnk_4c14[i].mUnk_04++;
                    }
                    func_020265c8(a, a->mUnk_1014[i], a->mUnk_4c14[i].mUnk_00, a->mUnk_4c14[i].mUnk_08);
                    a->mUnk_1014[i][a->mUnk_4c14[i].mUnk_00] = a->mUnk_1014[i][0];
                    break;
                case 2:
                    a->mUnk_4c14[i].mUnk_08 -= 0x2000;
                    if (a->mUnk_4c14[i].mUnk_08 <= 0x4000) {
                        a->mUnk_4c14[i].mUnk_04++;
                    }
                    func_020265c8(a, a->mUnk_1014[i], a->mUnk_4c14[i].mUnk_00, a->mUnk_4c14[i].mUnk_08);
                    a->mUnk_1014[i][a->mUnk_4c14[i].mUnk_00] = a->mUnk_1014[i][0];
                    break;
                case 3:
                    a->mUnk_4c14[i].mUnk_0c -= 0x30000;
                    if (a->mUnk_4c14[i].mUnk_0c <= 0x100000) {
                        a->mUnk_4c14[i].mUnk_04++;
                    }
                    break;
                default:
                    a->mUnk_4c14[i].mUnk_00 = -1;
                    break;
            }
        }
    }
}

void func_020257e8(Unk02024a4c *a, Unk020655e0 *b) {
    Vec3 v;
    Vec3 *p;
    if (GetHitEffectAliveFrames((Unk020655e0 *) a) >= 60) {
        if (GetHitEffectId(b) == 138) {
            p = &a->mUnk_0c;
            SetVec(&v, -p->x, -p->y, -p->z);
            a->mUnk_0c.x = v.x;
            a->mUnk_0c.y = v.y;
            a->mUnk_0c.z = v.z;
        }
    }
}

void func_020254e8(CaptureLine *a) {
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    Unk0206a318C t;
    Vec3 w;
    Vec3 d;
    Vec3 v;
    s32 m;
    v = func_02027570(a);
    w.x = v.x;
    w.y = v.y;
    w.z = v.z;
    if (a->mUnk_e1f8 == 10) {
        if (a->mUnk_1000 >= 1) {
            SetVec(&d, (x - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_00) << 9, 0,
                   (y - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_02) << 9);
            m = VEC_Mag(&d);
            if (m > 0) {
                if (m < 0x800) {
                    m = 0x800;
                }
                ResizeVec(&d, m);
            }
            CopyVec(&a->mUnk_e1d4, &d);
        }
        if (a->mUnk_4c81 != 0) {
            w.y += GetEffectBaseHitExtent(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x156);
            SetEffectHandle(&t,
                            SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x156, 0, &w, 0, 0, 0xffff, 0x44, 0, 6));
            a->mUnk_ddd0.mUnk_00 = t.mUnk_00;
            a->mUnk_ddd0.mUnk_04 = t.mUnk_04;
            if (IsEffectAlive(&a->mUnk_ddd0)) {
                SetEffectHitCallbackBySerial(&data_020f44bc->mUnk_6f2c->mUnk_19b0, &a->mUnk_ddd0, func_020257e8);
                SetEffectUniformScale(&a->mUnk_ddd0, 0x4cc);
            }
        } else if (a->mUnk_4c80 != 0) {
            if (IsEffectAlive(&a->mUnk_ddd0)) {
                if (IsEffectFinishing(&a->mUnk_ddd0)) {
                    func_020253a4_inline(&a->mUnk_ddd0, 0);
                } else if (a->mUnk_1000 >= 0) {
                    SetEffectPos(&a->mUnk_ddd0, &w);
                    m = GetEffectScaleX(&a->mUnk_ddd0) + 0x5b;
                    if (m > 0x2000) {
                        m = 0x2000;
                    }
                    SetEffectUniformScale(&a->mUnk_ddd0, m);
                } else {
                    RequestEffectFinish(&a->mUnk_ddd0);
                    func_020253a4_inline(&a->mUnk_ddd0, 0);
                }
            }
        } else {
            func_020253a4(a, &w, &a->mUnk_e1d4);
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        func_020253a4(a, &w, &a->mUnk_e1d4);
    }
    func_020248b8(a, a->mUnk_e0f0, 6);
}

void func_020253a4(CaptureLine *a, Vec3 *b, Vec3 *c) {
    s32 r;
    Unk0206a318C t;
    if (IsEffectAlive(&a->mUnk_ddd0)) {
        if (IsEffectFinishing(&a->mUnk_ddd0)) {
            func_020253a4_inline(&a->mUnk_ddd0, 0);
        } else {
            r = GetEffectScaleX(&a->mUnk_ddd0);
            StopEffectBySerial(&data_020f44bc->mUnk_6f2c->mUnk_19b0, &a->mUnk_ddd0);
            func_020253a4_inline(&a->mUnk_ddd0, 0);
            b->y += GetEffectBaseHitExtent(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x157);
            func_020248fc(&t, a, 0x157, b, a->mUnk_e0f0, 6, c, 0x44);
            if (IsEffectAlive(&t)) {
                SetEffectUniformScale(&t, r);
            }
        }
    }
}

void func_02025140(CaptureLine *a) {
    s32 i;
    s32 m;
    Unk0206a318C t;
    Vec3 d;
    Vec3 w;
    Vec3 v;
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    if (a->mUnk_e1f8 == 6) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 1) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                SetVec(&d, (x - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_00) << 9, 0,
                       (y - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_02) << 9);
                m = VEC_Mag(&d);
                if (m > 0) {
                    a->mUnk_e1cc += m;
                    if (a->mUnk_e1cc > 0x5000) {
                        a->mUnk_e1cc = 0x4000;
                    }
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    ResizeVec(&d, m);
                    CopyVec(&a->mUnk_e1e0, &d);
                }
            } else {
                a->mUnk_e1cc -= 0x1000;
                if (a->mUnk_e1cc < 0) {
                    a->mUnk_e1cc = 0;
                }
            }
        } else {
            if (a->mUnk_4c82 != 0 && a->mUnk_e1cc >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (IsEffectAlive(&a->mUnk_e168[i]) == 0) {
                        v = func_02027570(a);
                        w.x = v.x;
                        w.y = v.y;
                        w.z = v.z;
                        w.y += GetEffectBaseHitExtent(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x86);
                        SetEffectHandle(&t, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x86, 0, &w,
                                                        &a->mUnk_e1e0, 0, 0xffff, 4, 0, 6));
                        a->mUnk_e168[i].mUnk_00 = t.mUnk_00;
                        a->mUnk_e168[i].mUnk_04 = t.mUnk_04;
                        break;
                    }
                }
            }
            a->mUnk_e1cc = 0;
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        a->mUnk_e1cc = 0;
    }
}

void func_02024edc(CaptureLine *a) {
    s32 i;
    s32 m;
    Unk0206a318C t;
    Vec3 d;
    Vec3 w;
    Vec3 v;
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    if (a->mUnk_e1f8 == 5) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 1) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                SetVec(&d, (x - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_00) << 9, 0,
                       (y - (s16) a->mUnk_0400[a->mUnk_1000 - 1].mUnk_02) << 9);
                m = VEC_Mag(&d);
                if (m > 0) {
                    a->mUnk_e1d0 += m;
                    if (a->mUnk_e1d0 > 0x5000) {
                        a->mUnk_e1d0 = 0x4000;
                    }
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    ResizeVec(&d, m);
                    CopyVec(&a->mUnk_e1ec, &d);
                }
            } else {
                a->mUnk_e1d0 -= 0x1000;
                if (a->mUnk_e1d0 < 0) {
                    a->mUnk_e1d0 = 0;
                }
            }
        } else {
            if (a->mUnk_4c82 != 0 && a->mUnk_e1d0 >= 0x4000) {
                for (i = 0; i < 6; i++) {
                    if (IsEffectAlive(&a->mUnk_e198[i]) == 0) {
                        v = func_02027570(a);
                        w.x = v.x;
                        w.y = v.y;
                        w.z = v.z;
                        w.y += GetEffectBaseHitExtent(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x85);
                        SetEffectHandle(&t, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x85, 0, &w,
                                                        &a->mUnk_e1ec, 0, 0xffff, 4, 0, 6));
                        a->mUnk_e198[i].mUnk_00 = t.mUnk_00;
                        a->mUnk_e198[i].mUnk_04 = t.mUnk_04;
                        break;
                    }
                }
            }
            a->mUnk_e1d0 = 0;
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        a->mUnk_e1d0 = 0;
    }
}

void func_02024d84(CaptureLine *a, Vec3 *b) {
    s32 i;
    Vec3 v;
    Unk0206a318C t;
    v.x = b->x;
    v.y = b->y;
    v.z = b->z;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&a->mUnk_dd60[i].mUnk_14) == 0) {
            v.y += GetEffectBaseHitExtent(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x87);
            SetEffectHandle(&t, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x87, 0, &v, 0, 0, 0xffff, 4, 0, 6));
            a->mUnk_dd60[i].mUnk_14.mUnk_00 = t.mUnk_00;
            a->mUnk_dd60[i].mUnk_14.mUnk_04 = t.mUnk_04;
            if (IsEffectAlive(&a->mUnk_dd60[i].mUnk_14)) {
                CopyVec(&a->mUnk_dd60[i].mUnk_08, &v);
                a->mUnk_dd60[i].mUnk_04 = 600;
                a->mUnk_dd60[i].mUnk_00 = 0;
                break;
            }
        }
    }
}

static inline s32 func_02024a4c_inline2(const Vec3 *w, const Vec3 *t) {
    s32 x = w->x - t->x;
    s32 z = w->z - t->z;
    return FX_Sqrt(MUL_FIXED12_NO_ROUND(x, x) + MUL_FIXED12_NO_ROUND(z, z));
}
void func_02024a4c(CaptureLine *a) {
    s32 i;
    s32 s;
    s32 m;
    s32 v1;
    Vec3 *q;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&a->mUnk_dd60[i].mUnk_14)) {
            s = 0;
            q = GetEffectPos(&a->mUnk_dd60[i].mUnk_14);
            if (q) {
                Vec3 t = *q;
                Vec3 o;
                a->mUnk_dd60[i].mUnk_04--;
                if (a->mUnk_dd60[i].mUnk_04 <= 0) {
                    s = 1;
                } else {
                    if (func_02024a4c_inline2(&a->mUnk_dd60[i].mUnk_08, &t) < 0x800) {
                        Vec3 g;
                        g = func_02024a4c_inline();
                        s32 x = RandomBelow(&data_020f44bc->mUnk_04, 256);
                        m = RandomBelow(&data_020f44bc->mUnk_04, 192);
                        SetVec(&o, g.x + ((x + 8) << 9), 0, g.z + ((m + 3) << 9));
                        CopyVec(&a->mUnk_dd60[i].mUnk_08, &o);
                    }
                    v1 = FX_Atan2(t.x - a->mUnk_dd60[i].mUnk_08.x, t.z - a->mUnk_dd60[i].mUnk_08.z);
                    if (v1 >= 0) {
                        m = gSinCosTable[(((v1 << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        m = -gSinCosTable[(((-v1 << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    t.x += -(m << 8) >> 12;
                    if (v1 < 0) {
                        v1 = -v1;
                    }
                    t.z += -(gSinCosTable[(((v1 << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 8) >> 12;
                    SetEffectPos(&a->mUnk_dd60[i].mUnk_14, &t);
                }
            }
            if (s != 0) {
                if (IsEffectAlive(&a->mUnk_dd60[i].mUnk_14)) {
                    StopEffectBySerial(&data_020f44bc->mUnk_6f2c->mUnk_19b0, &a->mUnk_dd60[i].mUnk_14);
                }
                func_020253a4_inline(&a->mUnk_dd60[i].mUnk_14, 0);
            }
        }
    }
    if (a->mUnk_e1f8 == 7) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_020248fc(Unk0206a318C *a, CaptureLine *b, s32 c, Vec3 *d, Unk02022808J *e, s32 f, Vec3 *g, u16 h) {
    s32 i;
    s32 j;
    s32 k;
    Unk0206a318C q;
    SetEffectHandle(a, 0);
    j = -1;
    k = -1;
    for (i = 0; i < f; i++) {
        if (IsEffectAlive(&e[i].mUnk_04) == 0) {
            break;
        }
        if (e[i].mUnk_00 > k) {
            j = i;
            k = e[i].mUnk_00;
        }
    }
    if (i >= f && j >= 0) {
        StopEffectBySerial(&data_020f44bc->mUnk_6f2c->mUnk_19b0, &e[j].mUnk_04);
        i = j;
    }
    if (i < f) {
        SetEffectHandle(&q, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, c, 0, d, g, 0, 0xffff, h, 0, 6));
        a->mUnk_00 = q.mUnk_00;
        a->mUnk_04 = q.mUnk_04;
        e[i].mUnk_04.mUnk_00 = a->mUnk_00;
        e[i].mUnk_04.mUnk_04 = a->mUnk_04;
        e[i].mUnk_00 = 0;
    }
}

void func_020248b8(CaptureLine *a, Unk02022808J *b, s32 c) {
    s32 i;
    for (i = 0; i < c; i++) {
        if (IsEffectAlive(&b[i].mUnk_04)) {
            b[i].mUnk_00++;
        }
    }
}

void func_020247a8(CaptureLine *a) {
    if (a->mUnk_e1f8 == 12) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s16 x = a->mUnk_4c84;
            s16 y = a->mUnk_4c86;
            s32 v1 = a->mUnk_dd50.y - y;
            s32 v2 = a->mUnk_dd50.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mUnk_dd50.x = x;
                a->mUnk_dd50.y = y;
                v = func_02027570(a);
                w = v;
                func_020248fc(&u, a, 0x8c, &w, a->mUnk_df40, 8, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_df40, 8);
}

void func_02024698(CaptureLine *a) {
    if (a->mUnk_e1f8 == 3) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s16 x = a->mUnk_4c84;
            s16 y = a->mUnk_4c86;
            s32 v1 = a->mUnk_dd50.y - y;
            s32 v2 = a->mUnk_dd50.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mUnk_dd50.x = x;
                a->mUnk_dd50.y = y;
                v = func_02027570(a);
                w = v;
                func_020248fc(&u, a, 0x83, &w, a->mUnk_dfa0, 10, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_dfa0, 10);
}

void func_02024550(CaptureLine *a) {
    if (a->mUnk_e1f8 == 2) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s16 x = a->mUnk_4c84;
            s16 y = a->mUnk_4c86;
            s32 v1 = a->mUnk_dd50.y - y;
            s32 v2 = a->mUnk_dd50.x - x;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x10000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                a->mUnk_dd50.x = x;
                a->mUnk_dd50.y = y;
                v = func_02027570(a);
                w = v;
                w.y += GetEffectBaseHitExtent(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x151);
                func_020248fc(&u, a, 0x151, &w, a->mUnk_e018, 8, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_e018, 8);
}

void func_020242a0(CaptureLine *a) {
    s16 x = a->mUnk_4c84;
    s16 y = a->mUnk_4c86;
    if (a->mUnk_e1f8 == 4) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 1) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                a->mUnk_e1c8++;
            }
            if (a->mUnk_e1c8 >= 4) {
                Unk02022808B *k;
                Vec3 v;
                s32 m;
                a->mUnk_e1c8 = 0;
                k = (Unk02022808B *) ((u8 *) &((Unk02022808B *) a)[a->mUnk_1000 - 1] + 0x400);
                SetVec(&v, (x - k->mUnk_00_s) << 9, 0, (y - k->mUnk_02_s) << 9);
                m = VEC_Mag(&v);
                if (m > 0) {
                    EffectControl *p;
                    s32 i;
                    a->mUnk_dd50.x = x;
                    a->mUnk_dd50.y = y;
                    if (m > 0x1000) {
                        m = 0x1000;
                    }
                    if (m < 0x800) {
                        m = 0x800;
                    }
                    ResizeVec(&v, m);
                    p = FindFirstEffectByIdOwner(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x84, 0);
                    while (p != 0) {
                        SetEffectSteerDirection(p, &v, 0x1000U / (((u32) p->mUnk_334 + 1) << 4));
                        p = FindNextEffectByIdOwner(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x84, 0);
                    }
                    for (i = 0; i < 6; i++) {
                        if (IsEffectAlive(&a->mUnk_e138[i]) == 0) {
                            Vec3 z;
                            Vec3 w;
                            Unk0206a318C u;
                            w = func_02027570(a);
                            z = w;
                            z.y += GetEffectBaseHitExtent(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x84);
                            SetEffectHandle(&u, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x84, 0, &z, &v, 0,
                                                            0xffff, 4, 0, 6));
                            a->mUnk_e138[i].mUnk_00 = u.mUnk_00;
                            a->mUnk_e138[i].mUnk_04 = u.mUnk_04;
                            break;
                        }
                    }
                }
            }
        } else {
            a->mUnk_e1c8 = 0;
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    } else {
        a->mUnk_e1c8 = 0;
    }
}

void func_02024278(CaptureLine *a) {
    if (a->mUnk_e1f8 == 1) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_02024244(CaptureLine *a) {
    if (a->mUnk_e1f8 == 15) {
        a->mUnk_4c9c = 10;
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_0202421c(CaptureLine *a) {
    if (a->mUnk_e1f8 == 11) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_02024114(CaptureLine *a) {
    if (a->mUnk_e1f8 == 9) {
        if (a->mUnk_4c80 != 0 && a->mUnk_1004 != a->mUnk_1000) {
            s32 v2 = a->mUnk_dd50.x - a->mUnk_4c84;
            s32 v1 = a->mUnk_dd50.y - a->mUnk_4c86;
            if (FX_Sqrt((v2 * v2 + v1 * v1) << 12) >= 0x18000) {
                Vec3 w;
                Vec3 v;
                Unk0206a318C u;
                v = func_02027570(a);
                w = v;
                func_020248fc(&u, a, 0x162, &w, a->mUnk_e078, 10, 0, 4);
            }
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_020248b8(a, a->mUnk_e078, 10);
}

void func_02023fc8(CaptureLine *a) {
    if (a->mUnk_e1f8 == 13) {
        s16 x = a->mUnk_4c84;
        s16 y = a->mUnk_4c86;
        s32 f = 0;
        if (a->mUnk_4c80 != 0) {
            if (a->mUnk_1004 != a->mUnk_1000) {
                s32 v1 = a->mUnk_dd50.x - x;
                s32 v2 = a->mUnk_dd50.y - y;
                if (FX_Sqrt((v1 * v1 + v2 * v2) << 12) >= 0x10000) {
                    a->mUnk_dd50.x = x;
                    a->mUnk_dd50.y = y;
                    f = 1;
                }
            }
            if ((a->mUnk_e2bc & 0x3f) == 0) {
                f = 1;
            }
        }
        if (f) {
            Vec3 w;
            Vec3 v;
            Unk0206a318C u;
            v = func_02027570(a);
            w = v;
            SetEffectHandle(&u,
                            SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x15e, 0, &w, 0, 0, 0xffff, 0x44, 0, 6));
        }
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
    func_02023d78(a);
}

void func_02023d78(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 10; i++) {
        Vec3 w;
        s32 x;
        s32 z;
        const Vec3 &v = func_02024a4c_inline();
        x = v.x;
        z = v.z;
        if (a->mUnk_de78[i].mUnk_00 != 0) {
            a->mUnk_de78[i].mUnk_04--;
            if (a->mUnk_de78[i].mUnk_04 <= 0) {
                s32 v1;
                s32 v2;
                a->mUnk_de78[i].mUnk_04 = 6;
                v1 = a->mUnk_de78[i].mUnk_0e - a->mUnk_de78[i].mUnk_06;
                v2 = a->mUnk_de78[i].mUnk_10 - a->mUnk_de78[i].mUnk_08;
                if (v1 * v1 + v2 * v2 >= 0x900) {
                    Unk0206a318C u;
                    s32 v3 = FX_Atan2Idx(v1 << 12, v2 << 12);
                    s32 v4 = (u16) (v3 + RandomSigned(&data_020f44bc->mUnk_04, 0x4000)) >> 4;
                    a->mUnk_de78[i].mUnk_06 += (s16) ((gSinCosTable[v4 * 2] * 16) >> 12);
                    a->mUnk_de78[i].mUnk_08 += (s16) ((gSinCosTable[v4 * 2 + 1] * 16) >> 12);
                    SetVec(&w, x + ((a->mUnk_de78[i].mUnk_06 + 8) << 9), 0, z + ((a->mUnk_de78[i].mUnk_08 + 3) << 9));
                    SetEffectHandle(
                        &u, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8d, 0, &w, 0, 0, 0xffff, 4, 0, 6));
                    if (IsEffectAlive(&u)) {
                        SetEffectUniformScale(&u, GetEffectScaleX(&u) >> 1);
                    }
                } else {
                    a->mUnk_de78[i].mUnk_00 = 0;
                }
            }
        }
    }
}

void func_02023c5c(CaptureLine *a, s32 b, s32 c) {
    s32 t = a->mUnk_4c78;
    s32 d = a->mUnk_4c14[t].mUnk_00;
    s32 h;
    s32 k = 0;
    s32 n = d >> 6;
    s32 i;
    s32 z = 0;
    s32 m;
    if (n == 0) {
        n = 1;
    }
    h = d >> 1;
    m = n + 2;
    for (i = 0; i <= n; i++) {
        s32 v;
        s16 x;
        s16 y;
        if (n <= 1) {
            v = (i == 0) ? z : h;
        } else {
            v = FX_DivS32(d * i, m);
        }
        x = a->mUnk_1014[t][v].mUnk_00_s;
        y = a->mUnk_1014[t][v].mUnk_02_s;
        for (; k < 10; k++) {
            if (a->mUnk_de78[k].mUnk_00 == 0) {
                a->mUnk_de78[k].mUnk_00 = 1;
                a->mUnk_de78[k].mUnk_04 = 1;
                a->mUnk_de78[k].mUnk_06 = b;
                a->mUnk_de78[k].mUnk_08 = c;
                a->mUnk_de78[k].mUnk_0a = b;
                a->mUnk_de78[k].mUnk_0c = c;
                a->mUnk_de78[k].mUnk_0e = x;
                a->mUnk_de78[k].mUnk_10 = y;
                break;
            }
        }
    }
}

struct Unk02023760A {
    s32 mUnk_00;
    s32 mUnk_04;
};

enum Unk02023760B { Unk02023760B_0 };

static inline Unk02023760A func_02023760_inline(Map *a, Vec3 *b) {
    Unk02023760A c;
    Unk02023760B d = (Unk02023760B) (((b->z - a->mUnk_1a10.z - a->mUnk_19ec.z) >> 9) -
                                     ((b->y - a->mUnk_1a10.y - a->mUnk_19ec.y) >> 9));
    s32 e = (b->x - a->mUnk_1a10.x - a->mUnk_19ec.x) >> 9;
    c.mUnk_00 = e + 128;
    c.mUnk_04 = (s32) d + 96;
    return c;
}

static inline Unk02023760A func_02023760_inline2(Map *a, Vec3 *b) {
    Unk02023760A c;
    if (a != 0) {
        c = func_02023760_inline(a, b);
    } else {
        c.mUnk_00 = 0;
        c.mUnk_00 = 0;
    }
    return c;
}

static inline void func_02023760_inline3(Unk0206a318C *a, EffectEmitter *b) {
    a->mUnk_00 = b;
    if (b != 0) {
        a->mUnk_04 = b->mSerial;
    } else {
        a->mUnk_04 = 0;
    }
}

void func_02023760(CaptureLine *a) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Vec3 *v1;
        s32 r8;
        s32 r7;
        s32 r6;
        s32 r4;
        if (IsEffectAlive(&a->mUnk_ddd8[i].mUnk_20) == 0) {
            continue;
        }
        v1 = GetEffectPos(&a->mUnk_ddd8[i].mUnk_20);
        if (v1 == 0) {
            continue;
        }
        Vec3 v2 = *v1;
        Vec3 v3;
        Unk02023760A k = func_02023760_inline2(data_020f44bc->mUnk_6f2c, &v2);
        r8 = a->mUnk_ddd8[i].mUnk_00;
        r7 = a->mUnk_ddd8[i].mUnk_04;
        r6 = a->mUnk_ddd8[i].mUnk_08;
        r4 = a->mUnk_ddd8[i].mUnk_14;
        v3.x = GetEffectScaleX(&a->mUnk_ddd8[i].mUnk_20);
        v3.y = GetEffectScaleY(&a->mUnk_ddd8[i].mUnk_20);
        v3.z = GetEffectScaleZ(&a->mUnk_ddd8[i].mUnk_20);
        switch (r8) {
            case 0: {
                s32 m = (k.mUnk_00 < 0x80) ? -0x1922 : 0x1922;
                r7 = m + RandomSigned(&data_020f44bc->mUnk_04, 0x648);
                r6 = 0x1000;
                r8 = 1;
            }
            case 1: {
                s32 s;
                if (r7 >= 0) {
                    s = gSinCosTable[((((r7 << 16) / 0x6488) & 0xffff) >> 4) * 2];
                } else {
                    s = -gSinCosTable[((((-r7 << 16) / 0x6488) & 0xffff) >> 4) * 2];
                }
                s32 e = -(s << 9) >> 12;
                s32 f = -(gSinCosTable[((((r7 < 0 ? -r7 : r7) << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1] << 9) >> 12;
                v2.x += e;
                v2.z += f;
                v2.y += r6;
                r6 -= 0x100;
                if (v2.y <= 0) {
                    v2.y = 0;
                    if (a->mUnk_ddd8[i].mUnk_0c == 0) {
                        r6 = (-r6 * 0xb2f) >> 12;
                    } else {
                        r4 = 7;
                        r6 = 0x1000;
                        r8 = 2;
                    }
                }
                break;
            }
            case 2:
                r4--;
                if (r4 <= 0) {
                    r8 = 3;
                } else {
                    v3.x = (v3.x * 0x69) / 100;
                    v3.y = (v3.y * 0x4b) / 100;
                }
                break;
            case 3: {
                s32 t;
                v3.x = (v3.x * 0x5f) / 100;
                t = (v3.z * 0x32) / 100;
                if (t > v3.x) {
                    v3.x = t;
                }
                v3.y = (v3.y * 0x78) / 100;
                t = (v3.z * 0x96) / 100;
                if (t < v3.y) {
                    v3.y = t;
                }
                v2.y += r6;
                if (v2.y > 0x18000) {
                    s32 q = a->mUnk_ddd8[i].mUnk_0c;
                    if (q != 0) {
                        func_020273bc(a, q, a->mUnk_ddd8[i].mUnk_10, 0);
                        IsCharacterHandleValid(&a->mUnk_ddd8[i].mUnk_18);
                    }
                    StopEffectBySerial(&data_020f44bc->mUnk_6f2c->mUnk_19b0, &a->mUnk_ddd8[i].mUnk_20);
                    func_02023760_inline3(&a->mUnk_ddd8[i].mUnk_20, 0);
                }
                break;
            }
        }
        if (IsEffectAlive(&a->mUnk_ddd8[i].mUnk_20)) {
            a->mUnk_ddd8[i].mUnk_00 = r8;
            a->mUnk_ddd8[i].mUnk_04 = r7;
            a->mUnk_ddd8[i].mUnk_08 = r6;
            a->mUnk_ddd8[i].mUnk_14 = r4;
            SetEffectPos(&a->mUnk_ddd8[i].mUnk_20, &v2);
            SetEffectScale(&a->mUnk_ddd8[i].mUnk_20, &v3);
        }
    }
}

void func_02023634(CaptureLine *a, Unk02003260A *b, s32 c, Vec3 *d, s32 e, s32 f) {
    Vec3 v = *d;
    Unk0206a318C t;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (IsEffectAlive(&a->mUnk_ddd8[i].mUnk_20) == 0) {
            SetEffectHandle(&t, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, c, 0, &v, 0, 0, 0xffff, 0, 0, 6));
            if (IsEffectAlive(&t) != 0) {
                a->mUnk_ddd8[i].mUnk_20.mUnk_00 = t.mUnk_00;
                a->mUnk_ddd8[i].mUnk_20.mUnk_04 = t.mUnk_04;
                a->mUnk_ddd8[i].mUnk_00 = 0;
                a->mUnk_ddd8[i].mUnk_0c = e;
                a->mUnk_ddd8[i].mUnk_10 = f;
                SetCharacterHandle(&a->mUnk_ddd8[i].mUnk_18, b);
                SetEffectViewCull(&t, 0);
            }
            break;
        }
    }
}

void func_0202360c(CaptureLine *a) {
    if (a->mUnk_e1f8 == 16) {
        AdvanceCaptureLineType(a);
        func_02023590(a);
    }
}

void func_02023590(CaptureLine *a) {
    u32 v = a->mUnk_e200;
    switch (v) {
        case 60:
        case 120:
        case 180:
            a->mUnk_0178[1].func_v2(22);
            break;
        case 0:
            a->mUnk_0178[1].func_v2(13);
            break;
    }
}

void func_020232e0(CaptureLine *a, s32 b, s32 c, s32 d) {
    Vec3 v1;
    Vec3 v;
    Unk0206a318C t1;
    Unk0206a318C t2;
    Unk0206a318C t3;
    Unk0206a318C t4;
    s32 i;
    v = func_02024a4c_inline();
    SetVec(&v1, v.x + ((b + 8) << 9), 0, v.z + ((c + 3) << 9));
    switch (a->mUnk_e1f8) {
        case 9:
            if (d > 0x100000) {
                SetEffectHandle(
                    &t1, SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x160, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            } else {
                SetEffectHandle(&t2,
                                SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x89, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            }
            break;
        case 11:
            SetEffectHandle(&t3,
                            SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8b, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            break;
        case 13:
            RequestEffectFinishByIdOwner(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8d, 0);
            for (i = 0; i < 10; i++) {
                a->mUnk_de78[i].mUnk_00 = 0;
            }
            SetEffectHandle(&t4,
                            SpawnEffect(&data_020f44bc->mUnk_6f2c->mUnk_19b0, 0x8d, 0, &v1, 0, 0, 0xffff, 4, 0, 6));
            func_02023c5c(a, b, c);
            break;
        case 7:
            func_02024d84(a, &v1);
            break;
    }
}

void func_02023168(CaptureLine *a) {
    s32 x = a->mUnk_4c84;
    s32 y = a->mUnk_4c86;
    if (a->mUnk_4c80 != 0 && a->mUnk_1000 >= 0) {
        if (a->mUnk_4c81 != 0) {
            a->mUnk_55c0.x = (x - 128) << 5;
            a->mUnk_55c0.y = (y - 96) << 5;
            a->mUnk_55cc.mUnk_84 &= ~1;
            SetBillboardPosition(&a->mUnk_55cc, &a->mUnk_55c0);
            SetBillboardDataAndRestart(&a->mUnk_55cc, a->mUnk_55cc.mUnk_2b8);
            a->mUnk_55cc.mUnk_80 = -0x8000;
            a->mUnk_5888.mUnk_84 &= ~1;
            SetBillboardPosition(&a->mUnk_5888, &a->mUnk_55c0);
            SetBillboardDataAndRestart(&a->mUnk_5888, a->mUnk_5888.mUnk_2b8);
            a->mUnk_5888.mUnk_80 = -0x8000;
        }
        Vec3 w;
        SetVec(&w, (x - 128) << 5, (y - 96) << 5, 0x400);
        SetBillboardPosition(&a->mUnk_55cc, &w);
        SetBillboardPosition(&a->mUnk_5888, &a->mUnk_55c0);
    } else if (a->mUnk_4c82 != 0) {
        a->mUnk_55cc.mUnk_84 |= 1;
        a->mUnk_5888.mUnk_84 |= 1;
    }
}

#pragma thumb on

void Map::vfunc_37() {}

void Map::vfunc_38() {}

#pragma thumb off

void func_02022ffc(CaptureLine *a) {
    if (a->mUnk_4c80 != 0) {
        if (a->mUnk_4c81 != 0) {
            func_02020788(a);
            Map *p = data_020f44bc->mUnk_6f2c;
            if (p != 0) {
                p->vfunc_37();
            }
            a->mUnk_4c88 = a->mUnk_4c84;
            a->mUnk_4c8c = a->mUnk_4c86;
            a->mUnk_4c90 = 0;
        }
        if (a->mUnk_1000 >= 0) {
            func_020205ac(a, a->mUnk_4c84, a->mUnk_4c86);
        }
    } else if (a->mUnk_4c82 != 0) {
        Map *p = data_020f44bc->mUnk_6f2c;
        if (p != 0) {
            p->vfunc_38();
        }
        if (a->mUnk_4c83 != 0) {
            func_02020764(a);
        }
        func_02020550(a);
    }
    if (a->mUnk_1000 >= 0) {
        data_020f4724->mUnk_0b4.mUnk_130 = 2;
        if (data_020f4724->mUnk_208.mUnk_60 != -1) {
            data_020f4724->mUnk_208.mUnk_61 = 3;
        }
    } else {
        data_020f4724->mUnk_0b4.mUnk_130 = 3;
        if (data_020f4724->mUnk_208.mUnk_60 != -1) {
            data_020f4724->mUnk_208.mUnk_61 = 1;
        }
    }
}

void func_02022f98(CaptureLine *a) {
    if (a->mUnk_e2c0 != 0) {
        a->mUnk_e2c0 = a->mUnk_e2c0 - 1;
        s32 t = a->mUnk_e2c0 >> 2;
        QueueCallTwoArgs(gCallQueue, 0x5d, t, t);
    } else {
        QueueCallTwoArgs(gCallQueue, 0x5d, 0, 0);
    }
}

void func_02022808(CaptureLine *a) {
    s32 n = a->mUnk_1000;
    if (n >= 2) {
        s32 x = a->mUnk_0400[n].mUnk_00_s;
        s32 y = a->mUnk_0400[n].mUnk_02_s;
        s32 p = a->mUnk_0400[n - 1].mUnk_00_s;
        s32 q = a->mUnk_0400[n - 1].mUnk_02_s;
        s32 v2 = x - p;
        s32 v1 = y - q;
        s32 d = FX_Sqrt((v2 * v2 + v1 * v1) << 12) >> 12;
        s32 i;
        if (d != 0) {
            s32 u = FX_DivS32(v2 << 12, d);
            s32 v = FX_DivS32(v1 << 12, d);
            x += (u << 2) >> 12;
            y += (v << 2) >> 12;
        }
        for (i = 0; i < a->mUnk_1000 - 2; i++) {
            s32 b0 = a->mUnk_0400[i].mUnk_00_s;
            s32 b1 = a->mUnk_0400[i].mUnk_02_s;
            s32 b2 = a->mUnk_0400[i + 1].mUnk_00_s;
            s32 b3 = a->mUnk_0400[i + 1].mUnk_02_s;
            if (func_01ffa668(b0, b1, b2, b3, x, y, p, q)) {
                s32 k = a->mUnk_1000 - i;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_00 = k;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_04 = 0;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_08 = 0x4000;
                a->mUnk_4c14[a->mUnk_4c78].mUnk_0c = 0x1f0000;
                func_02026570(a);
                s32 s1 = 0;
                s32 s2 = 0;
                s32 c = 0;
                s32 j = i;
                while (j <= a->mUnk_1000) {
                    a->mUnk_1014[a->mUnk_4c78][c] = a->mUnk_0400[j];
                    s1 += a->mUnk_0400[j].mUnk_00_s;
                    s2 += a->mUnk_0400[j].mUnk_02_s;
                    j++;
                    c++;
                }
                if (c > 0) {
                    s1 = FX_DivS32(s1, c);
                    s2 = FX_DivS32(s2, c);
                }
                s32 o1;
                s32 o2;
                s32 m;
                func_01ffa4f4(b0, b1, b2, b3, x, y, p, q, &o1, &o2);
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_00 = o1;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_00_s = a->mUnk_1014[a->mUnk_4c78][k].mUnk_00_s;
                a->mUnk_1014[a->mUnk_4c78][k].mUnk_02 = o2;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_02_s = a->mUnk_1014[a->mUnk_4c78][k].mUnk_02_s;
                for (m = 0; m <= k; m++) {
                    SetLineEdgePoints(a, a->mUnk_1014[a->mUnk_4c78], m, 0x4000);
                }
                a->mUnk_1014[a->mUnk_4c78][k] = a->mUnk_1014[a->mUnk_4c78][0];
                s32 t = 0;
                a->mUnk_1014[a->mUnk_4c78][0].mUnk_14 = 0;
                for (m = 1; m <= k; m++) {
                    s32 v3 = a->mUnk_1014[a->mUnk_4c78][m - 1].mUnk_00_s - a->mUnk_1014[a->mUnk_4c78][m].mUnk_00_s;
                    s32 v4 = a->mUnk_1014[a->mUnk_4c78][m - 1].mUnk_02_s - a->mUnk_1014[a->mUnk_4c78][m].mUnk_02_s;
                    s32 r = FX_Sqrt((v3 * v3 + v4 * v4) << 12);
                    a->mUnk_1014[a->mUnk_4c78][m].mUnk_14 = r;
                    t += r;
                }
                if (c > 0) {
                    func_020232e0(a, s1, s2, t);
                }
                if (!AddLoopAroundCharacters(a, a->mUnk_1014[a->mUnk_4c78], k + 1)) {
                    func_02020788(a);
                }
                a->mUnk_4c78++;
                if (a->mUnk_4c78 >= a->mUnk_4c7c) {
                    a->mUnk_4c78 = 0;
                }
                {
                    s32 v7 = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                    s32 v8 = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                    s32 v9 = a->mUnk_0400[i].mUnk_00_s;
                    s32 v10 = a->mUnk_0400[i].mUnk_02_s;
                    s32 v = (s16) o1;
                    s32 v11 = FX_Sqrt(((v9 - v7) * (v9 - v7) + (v10 - v8) * (v10 - v8)) << 12);
                    s32 v12 = FX_Sqrt(((v - v7) * (v - v7) + (v - v8) * (v - v8)) << 12);
                    s32 v13 = FX_Sqrt(((v9 - v) * (v9 - v) + (v10 - v) * (v10 - v)) << 12);
                    if (v11 < 0x4000) {
                        a->mUnk_0400[i].mUnk_00_s = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                        a->mUnk_0400[i].mUnk_02_s = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                        SetLineEdgePoints(a, a->mUnk_0400, i, 0x4000);
                        a->mUnk_1000 = i;
                    } else if (v12 < 0x4000 || v13 < 0x4000) {
                        a->mUnk_0400[i + 1].mUnk_00_s = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                        a->mUnk_0400[i + 1].mUnk_02_s = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                        SetLineEdgePoints(a, a->mUnk_0400, i + 1, 0x4000);
                        a->mUnk_1000 = i + 1;
                    } else {
                        a->mUnk_0400[i + 2].mUnk_00_s = a->mUnk_0400[a->mUnk_1000].mUnk_00_s;
                        a->mUnk_0400[i + 2].mUnk_02_s = a->mUnk_0400[a->mUnk_1000].mUnk_02_s;
                        a->mUnk_0400[i + 1].mUnk_00 = o1;
                        a->mUnk_0400[i + 1].mUnk_02 = o2;
                        SetLineEdgePoints(a, a->mUnk_0400, i + 1, 0x4000);
                        SetLineEdgePoints(a, a->mUnk_0400, i + 2, 0x4000);
                        a->mUnk_1000 = i + 2;
                    }
                }
                a->mUnk_1008 = 0;
                a->mUnk_0400[0].mUnk_14 = 0;
                for (m = 1; m <= a->mUnk_1000; m++) {
                    s32 v3 = a->mUnk_0400[m - 1].mUnk_00_s - a->mUnk_0400[m].mUnk_00_s;
                    s32 v4 = a->mUnk_0400[m - 1].mUnk_02_s - a->mUnk_0400[m].mUnk_02_s;
                    a->mUnk_0400[m].mUnk_14 = FX_Sqrt((v3 * v3 + v4 * v4) << 12);
                    a->mUnk_1008 += a->mUnk_0400[m].mUnk_14;
                }
                break;
            }
        }
    }
}

void TrimLineToLimit(CaptureLine *line) {
    s32 length;
    s32 limit;
    s32 i;
    s32 j;
    s32 dropCount;
    s32 room;
    s32 shift;
    s32 source;
    if (line->mUnk_1000 < 0) {
        return;
    }
    length = FX_DivS32(line->mUnk_1008, line->mUnk_100c);
    limit = GetLineLengthLimit(line);
    room = limit - length;
    if (room >= 0) {
        if (line->mUnk_1000 < 127) {
            return;
        }
        s32 firstLength = line->mUnk_0400[0].mUnk_14;
        line->mUnk_1008 -= firstLength;
        line->mUnk_e2b4 += firstLength;
        FX_DivS32(line->mUnk_1008, line->mUnk_100c);
        for (i = 1; i <= line->mUnk_1000; i++) {
            line->mUnk_0400[i - 1].mUnk_00 = line->mUnk_0400[i].mUnk_00;
            line->mUnk_0400[i - 1].mUnk_02 = line->mUnk_0400[i].mUnk_02;
            *((Unk02003260W *) (&line->mUnk_0400[i - 1].mUnk_04)) = *((Unk02003260W *) (&line->mUnk_0400[i].mUnk_04));
            line->mUnk_0400[i - 1].mUnk_14 = line->mUnk_0400[i].mUnk_14;
        }

        line->mUnk_0400[0].mUnk_14 = 0;
        line->mUnk_55c0.x = (s16) line->mUnk_0400[0].mUnk_00 - 128 << 5;
        line->mUnk_55c0.y = (s16) line->mUnk_0400[0].mUnk_02 - 96 << 5;
        SetBillboardPosition(&line->mUnk_5888, &line->mUnk_55c0);
        line->mUnk_1000--;
    } else {
        dropCount = 0;
        while (room < 0) {
            dropCount++;
            s32 droppedLength = line->mUnk_0400[dropCount].mUnk_14;
            line->mUnk_1008 -= droppedLength;
            line->mUnk_e2b4 += droppedLength;
            room = limit - FX_DivS32(line->mUnk_1008, line->mUnk_100c);
        }

        shift = dropCount;
        shift -= 1;
        for (j = 1; j <= line->mUnk_1000 - shift; j++) {
            line->mUnk_0400[j - 1].mUnk_00 = line->mUnk_0400[j + shift].mUnk_00;
            line->mUnk_0400[j - 1].mUnk_02 = line->mUnk_0400[j + shift].mUnk_02;
            source = j;
            source += shift;
            *((Unk02003260W *) (&line->mUnk_0400[j - 1].mUnk_04)) =
                *((Unk02003260W *) (&line->mUnk_0400[source].mUnk_04));
            line->mUnk_0400[j - 1].mUnk_14 = line->mUnk_0400[j + shift].mUnk_14;
        }

        line->mUnk_0400[0].mUnk_14 = 0;
        line->mUnk_55c0.x = (s16) line->mUnk_0400[0].mUnk_00 - 128 << 5;
        line->mUnk_55c0.y = (s16) line->mUnk_0400[0].mUnk_02 - 96 << 5;
        SetBillboardPosition(&line->mUnk_5888, &line->mUnk_55c0);
        line->mUnk_1000 -= dropCount;
    }
}

// Stylus lifted: rolls each looped Pokemon against its capture percent.
void FinishLineCaptures(CaptureLine *line) {
    Pokemon *looped[10];
    s32 loopedCount = 0;
    s32 failed = 0;
    s32 i = 0;
    Pokemon *noCharacter = 0;
    Unk02003260A *clearedHandle = 0;
    s32 one = 1;
    s32 rollRange = 100;
    s32 neededCount;
    s32 success;
    s32 specialPending;
    s32 capturedCount;
    s32 order;
    s32 noSuccess = 0;
    s32 notHandled = 0;
    s32 noSpecial = 0;
    s32 failRoll = 255;
    Pokemon *other;
    Pokemon *character;
    s32 index;
    for (i = 0; i < 10; i++) {
        LineCharacter *entry = &line->mUnk_4cb8[i];
        if (IsCharacterHandleValid(entry) != 0) {
            if (IsCharacterHandleValid(entry) != 0) {
                character = (Pokemon *) entry->mCharacter.mCharacter;
            } else {
                character = noCharacter;
            }
            if ((character->mCharacterFlags & 0x10) && (character->mFlags & COLLISION_FLAG_ENABLED) &&
                character->mCaptureStarted == 0 && character->mCaptureOrder == 0 && character->mCaptureCount != 0 &&
                character->IsIgnoringHits() == 0) {
                looped[loopedCount] = character;
                loopedCount++;
                character->SetCaptureRoll(RandomBelow(&data_020f44bc->mUnk_04, rollRange));
                if (line->mUnk_4da8 != 0) {
                    if (character->IsCaptureRollWon() == 0) {
                        failed = one;
                    }
                }
                SetCharacterHandle(&entry->mCharacter, clearedHandle);
            } else {
                character->ResetCaptureCount();
            }
        }
    }
    if (line->mUnk_4da8 != 0) {
        neededCount = 0;
        other = data_020f44bc->mUnk_6f2c->vfunc_10()->mFirst;
        while (other != 0) {
            if ((other->mCharacterFlags & 0x10) && other->mKind == 2) {
                neededCount++;
            }
            other = other->mNext;
        }
        if (loopedCount < neededCount) {
            failed = 1;
        }
    }
    specialPending = line->mUnk_e1f8 == 14;
    capturedCount = 0;
    for (order = 0; order < loopedCount; order++) {
        success = noSuccess;
        character = looped[order];
        if (failed != 0) {
            character->SetCaptureRoll(failRoll);
        } else if (character->IsCaptureRollWon() != 0) {
            success = one;
            capturedCount++;
        }
        s32 handled = notHandled;
        if (success == 0 && specialPending != 0) {
            character->SetState93();
            specialPending = noSpecial;
            handled = one;
            AdvanceCaptureLineType(line);
        }
        if (handled == 0) {
            character->mCaptureOrder = order + 1;
            if (character->IsCaptureRollWon() != 0) {
                ShowCaptureOk(&line->mUnk_5b48, character);
            }
        }
    }
    if (failed == 0) {
        for (index = 0; index < loopedCount; index++) {
            character = looped[index];
            if (character->IsCaptureRollWon() != 0) {
                character->mUnk_72c = capturedCount;
                data_020f44bc->mUnk_6f2c->vfunc_50((Unk02003260A *) character, capturedCount);
            }
        }
    }
    if (line->mUnk_4dac < capturedCount) {
        line->mUnk_4dac = capturedCount;
    }
    if (capturedCount >= 2) {
        line->mUnk_4db0++;
    }
}

#pragma thumb on

void func_020222a4() {}

#pragma thumb off

void UpdateCaptureLine(CaptureLine *line) {
    s32 hitCharacter;
    s32 hitArea;
    line->mUnk_1004 = line->mUnk_1000;
    line->mUnk_4dbc = 0;
    line->mUnk_4c83 = 0;
    if (line->mUnk_4c9c != 0) {
        line->mUnk_4c9c--;
    }
    func_02025a54(line);
    func_02025858(line);
    line->mUnk_e2b0 = 0;
    UpdateLinePoints(line, line->mUnk_4c84, line->mUnk_4c86, 0x4000);
    if (line->mUnk_4c80 != 0) {
        if (line->mUnk_1004 != line->mUnk_1000 && line->mUnk_1000 >= 0) {
            func_02022808(line);
            TrimLineToLimit(line);
        }
    }
    if (line->mUnk_4c82 != 0) {
        FinishLineCaptures(line);
        line->mUnk_dd50.y = -100;
        line->mUnk_dd50.x = line->mUnk_dd50.y;
    }
    line->mUnk_4c94 = 0;
    hitCharacter = CollideLineWithCharacters(line);
    hitArea = CollideLineWithHitAreas(line);
    if (hitCharacter != 0 || hitArea != 0) {
        func_020261d0(line);
    }
    UpdateRepeatLoops(line);
    func_020254e8(line);
    func_02025140(line);
    func_02024edc(line);
    func_02024a4c(line);
    func_020247a8(line);
    func_020242a0(line);
    func_02024698(line);
    func_02024278(line);
    func_02024244(line);
    func_02024550(line);
    func_0202421c(line);
    func_02024114(line);
    func_02023fc8(line);
    func_02023760(line);
    func_02023760(line);
    func_0202360c(line);
    func_02023168(line);
    func_02022ffc(line);
    func_02026ca8(line->mUnk_4dc0, 0x80);
    func_02022f98(line);
    UpdateFlyingEffects((FlyingEffectSet *) &line->mUnk_01f8);
    if (TryTakeArrivedEffect((FlyingEffectSet *) &line->mUnk_01f8) != 0) {
        func_02070808(data_020f4724, 5);
    }
    MenuBase *menu = data_020f4724->mUnk_09c;
    s32 typeTimer = line->mUnk_e200;
    if (menu != 0) {
        menu->func_v16(typeTimer);
    }
    line->mUnk_e2b8++;
}

void UpdateLinePoints(CaptureLine *line, s32 touchX, s32 touchY, s32 minDistance) {
    s32 segmentLength = 0;
    s32 previousHead = line->mUnk_1000;
    if (line->mUnk_4c80 != 0) {
        if (line->mUnk_4c81 != 0) {
            line->mUnk_1000 = segmentLength;
        } else if (previousHead >= 0) {
            s32 x = (s16) line->mUnk_0400[previousHead].mUnk_00;
            s32 y = (s16) line->mUnk_0400[previousHead].mUnk_02;
            s32 deltaX = touchX - x;
            s32 deltaY = touchY - y;
            segmentLength = FX_Sqrt(deltaX * deltaX + deltaY * deltaY << 12);
            if (segmentLength >= minDistance) {
                if (line->mUnk_1000 < 127) {
                    line->mUnk_1000++;
                }
            }
        }
        if (previousHead != line->mUnk_1000) {
            line->mUnk_0400[line->mUnk_1000].mUnk_00 = touchX;
            line->mUnk_0400[line->mUnk_1000].mUnk_02 = touchY;
            line->mUnk_0400[line->mUnk_1000].mUnk_14 = segmentLength;
            line->mUnk_1008 += segmentLength;
            line->mUnk_4db4 += segmentLength;
            SetLineEdgePoints(line, line->mUnk_0400, line->mUnk_1000, 0x4000);
        }
    }
    if (line->mUnk_4c82 != 0) {
        if (line->mUnk_1000 >= 0) {
            line->mUnk_4c83 = 1;
            line->mUnk_1000 = -1;
        }
        line->mUnk_1008 = 0;
    }
    line->mUnk_e2b0 += segmentLength;
}

void DrawScreenFlash(CaptureLine *line) {
    if (line->mUnk_4c98 != 0) {
        line->mUnk_4c98 = line->mUnk_4c98 - 1;
        if ((line->mUnk_4c98 & 3) != 0) {
            reg_G3_COLOR = 0x7fff;
        } else {
            reg_G3_COLOR = 31;
        }
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x1f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0x9000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    } else {
        func_02020114(data_020f18c8, line->mUnk_e3cc);
    }
}

void CaptureLine::Draw() {
    NopCaptureLine();
    if (mUnk_0004.func_v0() == 0) {
        return;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    DrawCaptureNumbers(&mUnk_5b48);
    s32 t = func_020669bc(&mUnk_55cc);
    if (t != 0) {
        reg_G3_POLYGON_ATTR = (func_020669c4(&mUnk_55cc) << 24) | 0xc0 | ((t & 0xff) << 16);
        mUnk_55cc.Draw();
    }
    s32 u = func_020669bc(&mUnk_5888);
    if (u != 0) {
        reg_G3_POLYGON_ATTR = (func_020669c4(&mUnk_5888) << 24) | 0xc0 | ((u & 0xff) << 16);
        mUnk_5888.Draw();
    }
    DrawFlashAndLine(this);
    func_02026864(mUnk_4dc0, 0x80, mUnk_e2b8);
    mUnk_0004.func_v1();
}
