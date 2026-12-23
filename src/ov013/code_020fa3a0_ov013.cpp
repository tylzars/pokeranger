#include "ov013/code_020fa3a0_ov013.h"
#include "ov013/code_02106fa0.h"
#include "ov015/code_02108400.h"
#include "main/code_0206fd84.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_02002274.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_020b62ac.h"
#include "main/code_02029ee4.h"
#include "main/code_01ff8000.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_02006fb8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "code_020cbe2c.h"
#include "code_020c6fb0.h"
#include "registers.h"
#include "main/code_02007048.h"
#include "main/code_020070c8.h"
#include "main/code_02001af4.h"
#include "code_020c7d94.h"
#include "main/code_02006e80.h"
#include "main/code_020b2bfc.h"
#include "main/code_020020d4.h"
#include "main/code_020b132c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020021e8.h"
#include "main/code_020b7ac8.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "file_archive_access_7.h"
#include "main/code_02047210.h"
#include "main/code_0200568c.h"
#include "main/code_0206facc.h"
#include "main/code_0208fc40.h"
#include "main/code_02001650.h"
#include "main/code_0202a088.h"
#include "main/code_0201f034.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_0201dba4.h"
#include "main/code_020b5504.h"
#include "main/code_020b494c.h"
#include "code_020cc1b8.h"
#include "main/code_02097f4c.h"
#include "main/code_020b6508.h"
#include "main/code_020b1064.h"
#include "main/code_02064824.h"
#include "main/code_02029f5c.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "main/code_0201f150.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0201b854.h"
#include "main/code_0201cf54.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_0209b2f0.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"
#include "main/code_0209ade8.h"
#include "main/code_0201f8d4.h"
#include "code_020c8100.h"
#include "main/code_0202ba08.h"
#include "main/code_02098a3c.h"
#include "main/code_02001afc.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "main/code_0206bfb4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "code_020c833c.h"
#include "main/code_0202b678.h"
#include "main/code_020295fc.h"
#include "main/code_02096248.h"
#include "code_020c5034.h"
#include "code_020c4fd4.h"
#include "code_020c4954.h"
#include "main/code_0201cf50.h"
#include "main/code_0202b680.h"
#include "ov015/code_0210a354.h"
#include "main/code_020346f0.h"
#include "main/code_0209abc0.h"
#include "main/code_02001418.h"
#include "ov015/code_02108000.h"
#include "main/code_020b0aa8.h"
#include "types.h"
#include "code_020cf3b4.h"
#include "main/code_0200f410.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_020d93b4.h"

static ModeCommu *data_ov013_021083e0;
static EffectMgr *data_ov013_021083e4;

inline Billboard::Billboard() {
    ConstructTextureVram(&mTexture);
    InitPaletteBlend(&mPaletteBlend);
    InitAnimPlayer(&mAnim);
    InitBillboard(this);
}

inline Billboard::~Billboard() {
    DestructTextureVram(&mPaletteBlend);
    DestructTextureVram(&mTexture);
}

void func_ov013_02106f20(u32 a) {
    data_ov013_021083e0->func_ov013_020fa704(a);
}

void CommuAntennaObj::UpdateObj() {
    s32 a = -1;
    if (mUnk_4d != 0) {
        switch (mUnk_4c) {
            case COMMU_ANTENNA_BEACON:
                a = GetBeaconLinkLevel();
                break;
            case COMMU_ANTENNA_PEER:
                if (HasConnectedPeer() != 0) {
                    a = GetLinkLevelUnlessFinished();
                }
                break;
        }
    }
    if (a < 0) {
        a = 0;
    }
    SetObjAnim(this, a);
}

void CommuAntennaObj::func_ov013_02106eb8(u8 a) {
    mUnk_4d = a;
    if (a == 0) {
        SetObjPosition(this, 0, 0xe0);
    }
}

static char data_ov013_0210711c[] = "standObjDesc";

static Unk0210570cB data_ov013_02107778[29] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0}, {3, 0, 0, 0},       {0, 0x258, 0, 0}, {1, 4, 4160, 4064}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4064, 4160}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 4064}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {1, 4, 4064, 4160}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4128, 4080}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4080, 4128}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {6, 0, 0, 0},
};

static char data_ov013_02107330[] = "mainmenu/menu_haishin_b.dat";

static char data_ov013_0210734c[] = "mainmenu/menu_rnet5_up1.dat";

static char data_ov013_02107368[] = "mainmenu/menu_rnet5_up2.dat";

static char data_ov013_02107204[] = "kyorokyoroObjDesc";

static char data_ov013_0210716c[] = "seikouObjDesc";

static char data_ov013_021071bc[] = "biribiriObjDesc";

static u32 data_ov013_021071cc[] = {0x00d50011, 0x00d50012, 0x00d50013, 0x00d50014};

static char data_ov013_0210712c[] = "yattaObjDesc";

static Unk0210570cB data_ov013_021078d4[29] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0}, {3, 0, 0, 0},       {0, 0x12c, 0, 0}, {1, 4, 4288, 3840}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 3840, 4288}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4224, 3904}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {1, 4, 3904, 4224}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},  {1, 4, 4160, 3968}, {0, 4, 0, 0},     {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 3968, 4160}, {0, 4, 0, 0},  {1, 4, 4096, 4096}, {0, 4, 0, 0},     {6, 0, 0, 0},
};

static char data_ov013_0210717c[] = "actionObjDesc";

static u16 data_ov013_021074dc[] = L"Recover the Precious Egg!";

static Unk0210570cB data_ov013_02107510[8] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},    {3, 0, 0, 0},    {2, 0x32, 30, 21},
    {0, 0x32, 0, 0},    {2, 0x32, 30, 0}, {0, 0x32, 0, 0}, {6, 0, 0, 0},
};

static char *data_ov013_0210706c[] = {data_ov013_0210711c, data_ov013_0210716c};

static char data_ov013_021072a8[] = "mainmenu/menu_rnet1.dat";

static Unk0210570cB data_ov013_02107570[8] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},    {3, 0, 0, 0},    {2, 0x1e, 30, 30},
    {0, 0x1e, 0, 0},    {2, 0x1e, 30, 0}, {0, 0x1e, 0, 0}, {7, 0, 2, 0},
};

static char *data_ov013_02107064[] = {data_ov013_0210711c, data_ov013_0210717c};

static Unk021075d0 data_ov013_021075d0[] = {
    {0x00d5001c, 0x00d5001d}, {0x00d5001c, 0x00d5001e}, {0x00d5001c, 0x00d5001f}, {0x00d5001c, 0x00d50020},
    {0x00d5001c, 0x00d50021}, {0x00d5001c, 0x00d50022}, {0x00d5001c, 0x00d50023}, {0x00d5001c, 0x00d50024},
    {0x00d5001c, 0x00d50025}, {0x00d50029, 0x00d5002a}, {0x00d5002d, 0x00d5002e}, {0x00d5002d, 0x00d50031},
    {0x00d50035, 0x00d50036}, {0x00d5002d, 0x00d50039},
};

static Unk021074ac data_ov013_021074ac[] = {
    {0, 0},
    {"mainmenu/menu_haishin.dat", data_ov013_02107330},
    {data_ov013_021072a8, 0},
    {data_ov013_0210734c, data_ov013_02107368},
    {"mainmenu/menu_rnet9_up1.dat", "mainmenu/menu_rnet9_up2.dat"},
    {data_ov013_0210734c, "mainmenu/password2.dat"},
};

static const Unk0210922c data_ov013_0210702c = {{0x16, 1, 0, 0x15}, 0, 0};

static u16 data_ov013_02107060[] = L" ";

static Unk0210570cB data_ov013_02107640[26] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},      {3, 0, 0, 0}, {3, 0, 910, 0},  {0, 1, 0, 0},   {3, 0, 1820, 0},
    {0, 1, 0, 0},       {3, 0, 3641, 0},    {0, 1, 0, 0}, {3, 0, 6372, 0}, {0, 1, 0, 0},   {3, 0, 10012, 0},
    {0, 1, 0, 0},       {3, 0, 64625, 0},   {0, 1, 0, 0}, {3, 0, 910, 0},  {0, 1, 0, 0},   {3, 0, 0, 0},
    {0, 0x26, 0, 0},    {1, 0, 4608, 3712}, {0, 8, 0, 0}, {4, 0, 0, 361},  {5, 0, 0, 146}, {1, 0, 3264, 4928},
    {0, 0xc, 0, 0},     {8, 0, 0, 0},
};

static Unk0210570cB data_ov013_02107c18[54] = {
    {1, 0, 4096, 4096}, {2, 0, 30, 0},      {3, 0, 0, 0},       {0, 0x12c, 0, 0},   {1, 4, 4288, 3840},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3840, 4288}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 4224, 3904}, {0, 4, 0, 0},       {1, 4, 4096, 4096},
    {0, 4, 0, 0},       {1, 4, 3904, 4224}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 3968}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3968, 4160},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {0, 0x10, 0, 0},    {1, 4, 4288, 3840},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3840, 4288}, {0, 4, 0, 0},
    {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 4224, 3904}, {0, 4, 0, 0},       {1, 4, 4096, 4096},
    {0, 4, 0, 0},       {1, 4, 3904, 4224}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},
    {1, 4, 4160, 3968}, {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {1, 4, 3968, 4160},
    {0, 4, 0, 0},       {1, 4, 4096, 4096}, {0, 4, 0, 0},       {6, 0, 0, 0},
};

static MenuFontRow data_ov013_0210718c[] = {{0, "font10x11.dat", "ptbl10x11.dat", 0x0a, 0x0e}};

static Unk0210570cB *data_ov013_02107260[] = {
    data_ov013_02107778, data_ov013_021078d4, data_ov013_02107c18,
    data_ov013_02107510, data_ov013_02107570, data_ov013_02107640,
};

static char *data_ov013_02107460[] = {
    "walkObjDesc",  "runObjDesc",        "hurimukiObjDesc",   data_ov013_02107204, "mitsuketaObjDesc",
    "junbiObjDesc", data_ov013_021071bc, data_ov013_0210712c, "zannenObjDesc",
};

static char *data_ov013_02107074[] = {data_ov013_0210711c, data_ov013_021071bc};

static inline BOOL IsCommuFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline FontHolder *LoadCommuFont() {
    CompressibleFile file;
    u32 size;
    const char *widthFileName;
    const char *glyphFileName;
    FontHolder *holder;
    MenuFontRow *row;
    MenuFontRow *candidate;
    s32 i;
    FontData *font;
    holder = gFontHolder;
    if (holder->mFont == NULL) {
        row = data_ov013_0210718c;
        for (i = 0; i < 1; i++) {
            candidate = &data_ov013_0210718c[i];
            if (candidate->mId == 0) {
                row = candidate;
                break;
            }
        }
        font = new FontData;
        if (font != NULL) {
            u8 b = row->mGlyphHeight;
            widthFileName = row->mWidthFileName;
            glyphFileName = row->mGlyphFileName;
            font->mCellWidth = row->mCellWidth;
            font->mGlyphHeight = b;
            InitAndOpenFile(&file, glyphFileName);
            size = GetFileDataSize(&file);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&file, widthFileName);
            size = GetFileDataSize(&file);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsCommuFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        holder->mFont = font;
    }
    return holder;
}

static inline u32 GetCommuCharBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

CommuCharCtrl::CommuChar::CommuChar(s32 a) {
    DataFile u;
    CompressibleFile f;
    s32 i;
    mUnk_2b0 = 0;
    mUnk_2d8 = 0;
    mUnk_2dc = 0;
    mUnk_2e0 = 0;
    mUnk_2e4 = 0;
    mUnk_2e8 = 0;
    mUnk_2e9 = 0;
    ClearDataFile(&u);
    InitFile(&f);
    if (a == 0) {
        OpenCompressibleFile(&f, "mainmenu/DLplusle.dat");
    } else {
        OpenCompressibleFile(&f, "mainmenu/DLminun.dat");
    }
    mUnk_2b0 = AllocBlock(GetCommuCharBufferSize(&f, 1));
    ReadFileData(&f, mUnk_2b0, 0);
    DC_FlushRange(mUnk_2b0, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_2b0, GetFileDataSize(&f));
    for (i = 0; i < 9; i++) {
        mUnk_2b4[i] = (ObjDescEntry *) FindDataFileEntry(&u, data_ov013_02107460[i]);
    }
    GetBillboardTexture(*this)->mFlags |= 0x20;
    func_ov013_02106bc0(mUnk_2e8);
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

CommuCharCtrl::CommuChar::~CommuChar() {
    if (mUnk_2b0 != 0) {
        FreeBlock(mUnk_2b0);
    }
}

void CommuCharCtrl::CommuChar::func_ov013_02106c2c() {
    if (mUnk_2e9 != 0) {
        Vec3 v = *vfunc_08();
        if (v.x > mUnk_2d8) {
            v.x -= mUnk_2e0;
            if (v.x <= mUnk_2d8) {
                v.x = mUnk_2d8;
            }
        } else if (v.x < mUnk_2d8) {
            v.x += mUnk_2e0;
            if (v.x >= mUnk_2d8) {
                v.x = mUnk_2d8;
            }
        }
        if (v.y > mUnk_2dc) {
            v.y -= mUnk_2e4;
            if (v.y <= mUnk_2dc) {
                v.y = mUnk_2dc;
            }
        } else if (v.y < mUnk_2dc) {
            v.y += mUnk_2e4;
            if (v.y >= mUnk_2dc) {
                v.y = mUnk_2dc;
            }
        }
        if (v.x == mUnk_2d8 && v.y == mUnk_2dc) {
            mUnk_2e9 = 0;
        }
        SetBillboardPosition(*this, v);
    }
    AdvanceBillboardAnim(this);
}

void CommuCharCtrl::CommuChar::func_ov013_02106be8() {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    DrawOrAddZSort(*this, -vfunc_08()->y, 3);
}

void CommuCharCtrl::CommuChar::func_ov013_02106bc0(s8 a) {
    mUnk_2e8 = a;
    ResetBillboardAnim(this);
    SetBillboardDataAndRestart(*this, mUnk_2b4[mUnk_2e8]);
}

void CommuCharCtrl::CommuChar::func_ov013_02106b24(s32 b, s32 c, s32 d) {
    Vec3 v = *vfunc_08();
    if (v.x >= b) {
        func_ov013_02106b00(0);
    } else {
        func_ov013_02106b00(1);
    }
    s32 e = v.x - b;
    if (e < 0) {
        e = -e;
    }
    v.x = e;
    e = v.y - c;
    if (e < 0) {
        e = -e;
    }
    v.y = e;
    mUnk_2e9 = 1;
    mUnk_2d8 = b;
    mUnk_2dc = c;
    mUnk_2e0 = d * v.x / (v.x + v.y) + 1;
    mUnk_2e4 = d * v.y / (v.x + v.y) + 1;
}

void CommuCharCtrl::CommuChar::func_ov013_02106b00(s32 a) {
    if (a != 0) {
        mScale.x = -0x1000;
        mScale.y = 0x1000;
        mScale.z = 0x1000;
    } else {
        mScale.x = 0x1000;
        mScale.y = 0x1000;
        mScale.z = 0x1000;
    }
}

BOOL CommuCharCtrl::CommuChar::func_ov013_02106a84(s32 a, s32 b) {
    if (mUnk_2ea == 1) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            Vec3 v = *vfunc_08();
            v.x = (v.x >> 5) + 128;
            v.y = 96 - (v.y >> 5);
            if (a >= v.x - 16 && a <= v.x + 16 && b >= v.y - 48 && b <= v.y) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

UnkStruct_02106a30::UnkStruct_02106a30() {
    s32 i;
    s32 t = OS_GetTickLo();
    mUnk_00 = new RandomState(t | 1);
    for (i = 0; i < 2; i++) {
        mUnk_04[i] = new CommuCharCtrl::CommuChar(i);
        mUnk_0c[i] = 0;
        mUnk_0e[i] = 0;
    }
}

UnkStruct_02106a30::~UnkStruct_02106a30() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_04[i] != 0) {
            delete mUnk_04[i];
        }
    }
    delete mUnk_00;
}

void UnkStruct_02106a30::func_ov013_02106878(s32 a, s32 b) {
    s32 i;
    s32 c = 0;
    CommuCharCtrl::CommuChar *p;
    for (i = 0; i < 2; i++) {
        switch (mUnk_0c[i]) {
            case 2:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
            case 1:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 3 || IsAnimEnding(&mUnk_04[i]->mAnim, mUnk_04[i]->mData) != 0) {
                        func_ov013_02106340(2, i);
                    }
                }
                break;
            case 3:
                if (IsAnimEnding(&mUnk_04[i]->mAnim, mUnk_04[i]->mData) != 0) {
                    func_ov013_02106340(mUnk_0e[i], i);
                }
                break;
            case 4:
                if (mUnk_04[i]->func_ov013_02106a84(a, b) != 0) {
                    func_ov013_02106340(3, i);
                    break;
                }
                p = mUnk_04[i];
                if (p->mUnk_2e9 == 0) {
                    if ((s8) p->mUnk_2e8 == 3) {
                        if (IsAnimEnding(&p->mAnim, p->mData) == 0) {
                            break;
                        }
                    }
                    func_ov013_02106340(4, i);
                }
                break;
            case 5:
                if (IsAnimEnding(&mUnk_04[i]->mAnim, mUnk_04[i]->mData) != 0) {
                    func_ov013_02106340(6, i);
                }
                break;
            case 6:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 5) {
                        func_ov013_02106340(6, i);
                    }
                }
                break;
            case 7:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    if ((s8) mUnk_04[i]->mUnk_2e8 != 6) {
                        func_ov013_02106340(7, i);
                    }
                }
                break;
            case 10:
                if (mUnk_04[i]->mUnk_2e9 == 0) {
                    func_ov013_02106340(c, i);
                }
                break;
        }
        mUnk_04[i]->func_ov013_02106c2c();
    }
}

void UnkStruct_02106a30::func_ov013_0210685c() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_04[i]->func_ov013_02106be8();
    }
}

void UnkStruct_02106a30::func_ov013_02106840(s32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_ov013_02106340(a, i);
    }
}

static inline void CopyCommuCharPosition(Vec3 *dest, Vec3 *source) {
    Vec3 copy;
    copy.x = source->x;
    copy.y = source->y;
    copy.z = source->z;
    CopyVec(dest, &copy);
}

void UnkStruct_02106a30::func_ov013_02106340(s32 a, s32 b) {
    s32 e;
    s32 f;
    s32 g;
    s32 j;
    s32 k;
    Vec3 v;
    Vec3 w;
    s32 h;
    s32 i;
    v.x = v.y = v.z = 0;
    w.x = w.y = w.z = 0;
    mUnk_0e[b] = mUnk_0c[b];
    mUnk_0c[b] = a;
    switch (mUnk_0c[b]) {
        case 0:
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 1:
            if (b == 0) {
                v.x = -0x1000;
                v.y = -0x400;
                v.z = 0x400;
                SetBillboardPosition(*mUnk_04[b], v);
                mUnk_04[b]->func_ov013_02106b24(-0x700, -0x400, 32);
            } else {
                v.x = 0x1000;
                v.y = -0x400;
                v.z = 0x400;
                SetBillboardPosition(*mUnk_04[b], v);
                mUnk_04[b]->func_ov013_02106b24(0x700, -0x400, 32);
            }
            mUnk_04[b]->func_ov013_02106bc0(1);
            mUnk_04[b]->mUnk_2ea = 1;
            break;
        case 2:
            CopyCommuCharPosition(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                f = mUnk_04[1]->mUnk_2d8;
                g = mUnk_04[1]->mUnk_2dc;
                CopyCommuCharPosition(&w, mUnk_04[1]->vfunc_08());
            } else {
                f = mUnk_04[0]->mUnk_2d8;
                g = mUnk_04[0]->mUnk_2dc;
                CopyCommuCharPosition(&w, mUnk_04[0]->vfunc_08());
            }
            for (i = 0; i < 10; i++) {
                h = (RandomBelow(mUnk_00, 5) * 44 - 96) << 5;
                e = (RandomBelow(mUnk_00, 4) * 24 - 44) << 5;
                if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, f, g) == 0) {
                    break;
                }
            }
            if (i == 10 || v.x == h) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                s32 d = v.x - h;
                if (d < 0) {
                    d = -d;
                }
                if (d > 0x800) {
                    mUnk_04[b]->func_ov013_02106b24(h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                } else {
                    mUnk_04[b]->func_ov013_02106b24(h, e, 8);
                    mUnk_04[b]->func_ov013_02106bc0(0);
                }
            }
            break;
        case 3:
            mUnk_04[b]->func_ov013_02106bc0(2);
            mUnk_04[b]->mUnk_2e9 = 0;
            break;
        case 4:
            if ((s8) mUnk_04[b]->mUnk_2e8 != 3) {
                mUnk_04[b]->mUnk_2e9 = 0;
                mUnk_04[b]->func_ov013_02106bc0(3);
            } else {
                CopyCommuCharPosition(&v, mUnk_04[b]->vfunc_08());
                if (b == 0) {
                    j = mUnk_04[1]->mUnk_2d8;
                    k = mUnk_04[1]->mUnk_2dc;
                    CopyCommuCharPosition(&w, mUnk_04[1]->vfunc_08());
                } else {
                    j = mUnk_04[0]->mUnk_2d8;
                    k = mUnk_04[0]->mUnk_2dc;
                    CopyCommuCharPosition(&w, mUnk_04[0]->vfunc_08());
                }
                for (i = 0; i < 10; i++) {
                    h = (RandomBelow(mUnk_00, 5) * 44 - 96) << 5;
                    e = (RandomBelow(mUnk_00, 4) * 24 - 44) << 5;
                    if (func_ov013_02106228(v.x, v.y, h, e, w.x, v.y, j, k) == 0) {
                        break;
                    }
                }
                if (i == 10 || v.x == h) {
                    mUnk_04[b]->mUnk_2e9 = 0;
                    mUnk_04[b]->func_ov013_02106bc0(3);
                } else {
                    mUnk_04[b]->func_ov013_02106b24(h, e, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                }
            }
            break;
        case 5:
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(4);
            break;
        case 6:
            CopyCommuCharPosition(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    mUnk_04[b]->func_ov013_02106b24(-0x700, -0x400, 64);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    mUnk_04[b]->func_ov013_02106b24(0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(5);
            break;
        case 7:
            CopyCommuCharPosition(&v, mUnk_04[b]->vfunc_08());
            if (b == 0) {
                if (v.x != -0x700) {
                    mUnk_04[b]->func_ov013_02106b24(-0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            } else {
                if (v.x != 0x700) {
                    mUnk_04[b]->func_ov013_02106b24(0x700, -0x400, 32);
                    mUnk_04[b]->func_ov013_02106bc0(1);
                    break;
                }
            }
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(6);
            break;
        case 8:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(7);
            break;
        case 9:
            mUnk_04[b]->func_ov013_02106b00(0);
            mUnk_04[b]->mUnk_2e9 = 0;
            mUnk_04[b]->func_ov013_02106bc0(8);
            break;
        case 10:
            CopyCommuCharPosition(&v, mUnk_04[b]->vfunc_08());
            if (v.x < 0) {
                h = -0x1000;
            } else {
                h = 0x1000;
            }
            if (v.y < 0) {
                e = -0xc00;
            } else {
                e = 0xc00;
            }
            mUnk_04[b]->func_ov013_02106b24(h, e, 128);
            mUnk_04[b]->func_ov013_02106bc0(1);
            break;
    }
}

BOOL UnkStruct_02106a30::func_ov013_02106228(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 m;
    s32 r;
    u32 s;
    if (c == g || d == h) {
        return TRUE;
    }
    if (a >= c) {
        if (a < e && a < g || c > e && c > g) {
            return FALSE;
        }
    } else {
        if (c < e && c < g || a > e && a > g) {
            return FALSE;
        }
    }
    if (b >= d) {
        if (b < f && b < h || d > f && d > h) {
            return FALSE;
        }
    } else {
        if (d < f && d < h || b > f && b > h) {
            return FALSE;
        }
    }
    i = b - d;
    j = a - c;
    k = j;
    k *= h - b;
    l = i;
    l *= a - g;
    if (k + l < 0) {
        m = 1;
    } else {
        m = 0;
    }
    j *= f - b;
    i *= a - e;
    r = j + i;
    if (r * m != 0) {
        return TRUE;
    }
    {
        s32 n = f - h;
        s32 o = e - g;
        s32 p = o * (d - f) + n * (e - c);
        s32 q;
        if (p < 0) {
            q = 1;
        } else {
            q = 0;
        }
        s = o * (b - f) + n * (e - a);
        if (s * q != 0) {
            return TRUE;
        }
        return FALSE;
    }
}

static inline u32 GetCommuMachineBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

CommuMachineCtrl::CommuMachine::CommuMachine(s32 a) {
    DataFile u;
    CompressibleFile f;
    s32 i;
    mUnk_2b0 = 0;
    mUnk_2bc = 0;
    mUnk_2c0 = 0;
    mUnk_2c4 = 0;
    mUnk_2c5 = 0;
    ClearDataFile(&u);
    InitFile(&f);
    if (a == 0) {
        OpenCompressibleFile(&f, "mainmenu/DLmachine.dat");
        mUnk_2b0 = AllocBlock(GetCommuMachineBufferSize(&f, 1));
        ReadFileData(&f, mUnk_2b0, 0);
        DC_FlushRange(mUnk_2b0, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_2b0, GetFileDataSize(&f));
        for (i = 0; i < 2; i++) {
            mUnk_2b4[i] = (ObjDescEntry *) FindDataFileEntry(&u, data_ov013_02107074[i]);
        }
    } else {
        OpenCompressibleFile(&f, "mainmenu/DLmachine_hyouji.dat");
        mUnk_2b0 = AllocBlock(GetCommuMachineBufferSize(&f, 1));
        ReadFileData(&f, mUnk_2b0, 0);
        DC_FlushRange(mUnk_2b0, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_2b0, GetFileDataSize(&f));
        for (i = 0; i < 2; i++) {
            mUnk_2b4[i] = (ObjDescEntry *) FindDataFileEntry(&u, data_ov013_0210706c[i]);
        }
    }
    GetBillboardTexture(*this)->mFlags |= 0x20;
    func_ov013_02105f08(mUnk_2c4);
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

CommuMachineCtrl::CommuMachine::~CommuMachine() {
    if (mUnk_2b0 != 0) {
        FreeBlock(mUnk_2b0);
    }
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105f6c() {
    if (mUnk_2c5 != 0) {
        Vec3 v = *vfunc_08();
        if (v.y != mUnk_2bc) {
            if (mUnk_2c0 != 0xc0) {
                mUnk_2c0 += 16;
                if (mUnk_2c0 > 0xc0) {
                    mUnk_2c0 = 0xc0;
                }
            }
            if (v.y > mUnk_2bc) {
                v.y -= mUnk_2c0;
                if (v.y <= mUnk_2bc) {
                    v.y = mUnk_2bc;
                    mUnk_2c5 = 0;
                }
            } else if (v.y < mUnk_2bc) {
                v.y += mUnk_2c0;
                if (v.y >= mUnk_2bc) {
                    v.y = mUnk_2bc;
                    mUnk_2c5 = 0;
                }
            }
        }
        SetBillboardPosition(*this, v);
    }
    AdvanceBillboardAnim(this);
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105f34() {
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3_POLYGON_ATTR = 0x151e00c0;
    Draw();
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105f08(s8 a) {
    mUnk_2c4 = a;
    ResetBillboardAnim(this);
    SetBillboardDataAndRestart(*this, mUnk_2b4[a]);
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105ef4(s32 a) {
    mUnk_2bc = a;
    mUnk_2c5 = 1;
}

UnkStruct_02105e88::UnkStruct_02105e88() : mUnk_00(1), mUnk_2c8(0) {
    Vec3 v;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    v.x = 0;
    v.y = 0xc00;
    v.z = 0x400;
    SetBillboardPosition(mUnk_00, v);
    mUnk_00.mAnim.mFlags |= ANIM_FLAG_PAUSED;
    SetBillboardPosition(mUnk_2c8, v);
    mUnk_2c8.mAnim.mFlags |= ANIM_FLAG_PAUSED;
}

void UnkStruct_02105e88::func_ov013_02105e70() {
    mUnk_00.func_ov013_02105f6c();
    mUnk_2c8.func_ov013_02105f6c();
}

void UnkStruct_02105e88::func_ov013_02105e58() {
    mUnk_00.func_ov013_02105f34();
    mUnk_2c8.func_ov013_02105f34();
}

void UnkStruct_02105e88::func_ov013_02105e08(s32 a) {
    if (a == 0) {
        mUnk_00.func_ov013_02105ef4(0xfffffc00);
        mUnk_2c8.func_ov013_02105ef4(0xfffffc00);
    } else {
        Vec3 v;
        v.z = 0;
        v.y = 0;
        v.x = 0;
        v.x = 0;
        v.y = 0xfffffc00;
        v.z = 0x400;
        SetBillboardPosition(mUnk_00, v);
        SetBillboardPosition(mUnk_2c8, v);
    }
}

void UnkStruct_02105e88::func_ov013_02105de4(s32 a) {
    mUnk_2c8.mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    mUnk_2c8.func_ov013_02105f08(a);
}

void CommuMachineCtrl::CommuMachine::func_ov013_02105d88(s32 a, s32 b) {
    mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
    if (a == 1) {
        SetAnim(&mAnim, mData, 0);
        func_ov013_02105f08(a);
        return;
    }
    if (a != mUnk_2c4) {
        func_ov013_02105f08(a);
    }
    SetAnim(&mAnim, mData, b);
}

CommuEggCtrl::CommuEgg::CommuEgg(u8 a) : mUnk_2b0(0), mUnk_2b4(0), mUnk_2b8(0) {
    mUnk_2cc = 0;
    mUnk_2d0 = 0;
    mUnk_2d4 = 0x1000;
    mUnk_2d8 = 0x1000;
    mUnk_2dc = 0x1000;
    mUnk_2e0 = 0x1000;
    mUnk_2e4 = 0;
    mUnk_2e8 = 0;
    mUnk_2ec = 0;
    mUnk_2f0 = 0;
    mUnk_2f4 = 0;
    mUnk_2f8 = 0;
    mUnk_2fc = 0;
    mUnk_300 = 0;
    mUnk_302 = 0;
    mUnk_304 = a;
    mUnk_305 = 0;
    GetBillboardTexture(*this)->mFlags |= 0x20;
}

void CommuEggCtrl::CommuEgg::func_ov013_02105b1c() {
    func_ov013_02105858();
    AdvanceBillboardAnim(this);
    if (mUnk_305 != 0) {
        Vec3 v = *vfunc_08();
        if (v.y != mUnk_2cc) {
            if (v.y > mUnk_2cc) {
                v.y -= mUnk_2d0;
                if (v.y <= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            } else if (v.y < mUnk_2cc) {
                v.y += mUnk_2d0;
                if (v.y >= mUnk_2cc) {
                    v.y = mUnk_2cc;
                    mUnk_305 = 0;
                }
            }
        }
        SetBillboardPosition(*this, v);
    }
    if (mUnk_2e4 != 0) {
        s32 q = (mUnk_2e0 - mUnk_2d8) / mUnk_2e4;
        mUnk_2d4 += (mUnk_2dc - mUnk_2d4) / mUnk_2e4;
        mUnk_2d8 += q;
        mUnk_2e4--;
        s32 t = mUnk_2d8;
        mScale.x = mUnk_2d4;
        mScale.y = t;
        mScale.z = 0x1000;
    }
    if (mUnk_2f0 != 0) {
        mUnk_2e8 += (mUnk_2ec - mUnk_2e8) / mUnk_2f0;
        mUnk_2f0--;
    }
    if (mUnk_2fc != 0) {
        mUnk_2f4 += (mUnk_2f8 - mUnk_2f4) / mUnk_2fc;
        mUnk_2fc--;
        mAngle = mUnk_2f4;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_02105adc() {
    s32 a = mUnk_2e8 >> 12;
    if (a != 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, 21, a, 0);
        DrawOrAddZSort(*this, vfunc_08()->z, 3);
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_02105aac(ObjDescEntry *a) {
    ResetBillboardAnim(this);
    SetBillboardDataAndRestart(*this, a);
    SetAnim(&mAnim, mData, mUnk_304);
}

void CommuEggCtrl::CommuEgg::func_ov013_02105a88(s32 a) {
    mUnk_2cc = a;
    mUnk_2d0 = 0x140;
    mUnk_305 = 1;
}

void CommuEggCtrl::CommuEgg::func_ov013_02105a68(s32 a, s32 b) {
    s32 c = a << 12;
    mUnk_2ec = c;
    mUnk_2f0 = b;
    if (b == 0) {
        mUnk_2e8 = c;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_02105a24(s32 a, s32 b, s32 c) {
    mUnk_2dc = a;
    mUnk_2e0 = b;
    mUnk_2e4 = c;
    if (c == 0) {
        mUnk_2d4 = a;
        mUnk_2d8 = b;
        s32 d = mUnk_2d8;
        mScale.x = mUnk_2d4;
        mScale.y = d;
        mScale.z = 0x1000;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_021059fc(s32 a, s32 b) {
    mUnk_2f8 = a;
    mUnk_2fc = b;
    if (b == 0) {
        mUnk_2f4 = a;
        mAngle = mUnk_2f4;
    }
}

void CommuEggCtrl::CommuEgg::func_ov013_021059c8(s32 a) {
    if (a == -1) {
        mUnk_2b0 = 0;
    } else {
        mUnk_2b0 = data_ov013_02107260[a];
    }
    mUnk_300 = 0;
    mUnk_302 = 0;
}

static inline u32 GetCommuEggBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsCommuEggFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void CommuEggCtrl::CommuEgg::func_ov013_02105858() {
    Unk0206a318C t;
    if (mUnk_2b0 == 0) {
        return;
    }
    if (mUnk_302 != 0) {
        mUnk_302 = mUnk_302 - 1;
    }
    if (mUnk_302 == 0) {
        while (mUnk_302 == 0) {
            s32 i = mUnk_300;
            Unk0210570cB *r = &mUnk_2b0[i];
            switch (mUnk_2b0[i].mUnk_00) {
                case 0:
                    mUnk_300++;
                    mUnk_302 = mUnk_2b0[(u32) i].mUnk_02;
                    break;
                case 1:
                    func_ov013_02105a24(r->mUnk_04, r->mUnk_08, r->mUnk_02);
                    mUnk_300++;
                    break;
                case 2:
                    if (mUnk_304 == 0) {
                        func_ov013_02105a68(r->mUnk_04, r->mUnk_02);
                    } else if (mUnk_304 == 1) {
                        func_ov013_02105a68(r->mUnk_08, r->mUnk_02);
                    }
                    mUnk_300++;
                    break;
                case 3:
                    func_ov013_021059fc(r->mUnk_04, r->mUnk_02);
                    mUnk_300++;
                    break;
                case 4:
                    if (mUnk_304 == r->mUnk_04) {
                        SetEffectHandle(&t, SpawnEffect(data_ov013_021083e4, r->mUnk_08, 0, 0, 0, 0, 0xffff, 0, 0, 6));
                        mUnk_2b4 = t.mUnk_00;
                        mUnk_2b8 = t.mUnk_04;
                    }
                    mUnk_300++;
                    break;
                case 5:
                    if (mUnk_304 == r->mUnk_04) {
                        mUnk_2bc.Play(r->mUnk_08);
                    }
                    mUnk_300++;
                    break;
                case 6:
                    mUnk_300 = 0;
                    break;
                case 7:
                    func_ov013_021059c8(r->mUnk_04);
                    break;
                case 8:
                    mUnk_2b0 = 0;
                    mUnk_302 = -1;
                    break;
            }
        }
    }
}

UnkStruct_02105784::UnkStruct_02105784() {
    DataFile u;
    CompressibleFile f;
    u8 i;
    s32 j;
    mUnk_00 = 0;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "mainmenu/tamago.dat");
    mUnk_00 = AllocBlock(GetCommuEggBufferSize(&f, 1));
    ReadFileData(&f, mUnk_00, 0);
    DC_FlushRange(mUnk_00, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_00, GetFileDataSize(&f));
    for (j = 0; j < 2; j++) {
        mUnk_04[j] = (ObjDescEntry *) FindDataFileEntry(&u, data_ov013_02107064[j]);
    }
    if (IsCommuEggFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
    for (i = 0; i < 2; i++) {
        mUnk_0c[i] = new CommuEggCtrl::CommuEgg(i);
        mUnk_14[i] = 0;
        mUnk_16[i] = 0;
        func_ov013_02105618(i);
    }
}

UnkStruct_02105784::~UnkStruct_02105784() {
    u8 i;
    for (i = 0; i < 2; i++) {
        if (mUnk_0c[i] != 0) {
            delete mUnk_0c[i];
        }
    }
    if (mUnk_00 != 0) {
        FreeBlock(mUnk_00);
    }
}

void UnkStruct_02105784::func_ov013_02105680() {
    s32 i;
    s32 a = 0;
    s32 b = 0;
    s32 c = -1;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105b1c();
        switch (mUnk_14[i]) {
            case 1:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(9, i);
                }
                break;
            case 7: {
                CommuEggCtrl::CommuEgg *q = mUnk_0c[i];
                if (IsAnimEnding(&q->mAnim, q->mData) != 0) {
                    func_ov013_02105500(a, i);
                }
                break;
            }
            case 8:
                if (mUnk_0c[i]->mUnk_305 == 0) {
                    func_ov013_02105500(b, i);
                    func_ov013_021054e4(c);
                }
                break;
        }
    }
}

void UnkStruct_02105784::func_ov013_02105664() {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_02105adc();
    }
}

void UnkStruct_02105784::func_ov013_02105618(s32 a) {
    Vec3 v;
    v.z = 0;
    v.y = 0;
    v.x = 0;
    if (a == 0) {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x200;
    } else {
        v.x = -128;
        v.y = 0x1200;
        v.z = 0x400;
    }
    SetBillboardPosition(*mUnk_0c[a], v);
}

void UnkStruct_02105784::func_ov013_021055fc(s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_ov013_02105500(b, i);
    }
}

void UnkStruct_02105784::func_ov013_02105500(s32 a, s32 b) {
    mUnk_16[b] = mUnk_14[b];
    mUnk_14[b] = a;
    switch (mUnk_14[b]) {
        case 0:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->mUnk_305 = 0;
            break;
        case 1:
            func_ov013_02105618(b);
            mUnk_0c[b]->func_ov013_02105a88(0x200);
            mUnk_0c[b]->func_ov013_02105aac(mUnk_04[0]);
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 2:
            mUnk_0c[b]->func_ov013_021059c8(0);
            break;
        case 3:
            mUnk_0c[b]->func_ov013_021059c8(1);
            break;
        case 4:
            mUnk_0c[b]->func_ov013_021059c8(2);
            break;
        case 5:
            mUnk_0c[b]->func_ov013_021059c8(3);
            break;
        case 6:
            mUnk_0c[b]->func_ov013_021059c8(4);
            break;
        case 7:
            if (b == 0) {
                mUnk_0c[b]->func_ov013_02105aac(mUnk_04[1]);
            }
            mUnk_0c[b]->func_ov013_021059c8(5);
            break;
        case 8:
            mUnk_0c[b]->func_ov013_02105a88(-0xe00);
            break;
        case 9:
            break;
    }
}

void UnkStruct_02105784::func_ov013_021054e4(s32 a) {
    s32 i;
    for (i = 0; i < 2; i++) {
        mUnk_0c[i]->func_ov013_021059c8(a);
    }
}

void CommuScrollBarCtrl::CommuArrowObj::UpdateObj() {
    ScrollBarBase::ArrowObj::UpdateObj();
    if (mUnk_70 != 0) {
        mUnk_70 -= 1;
        if (mUnk_70 == 0) {
            SetTouchObjParked(this, TRUE);
        }
    }
}

void CommuScrollBarCtrl::CommuArrowObj::func_ov013_021054b0() {
    mUnk_70 = 10;
    SetTouchObjParked(this, FALSE);
}

CommuScrollBarCtrl::CommuScrollBarCtrl(s32 a) : ScrollBarBase(a) {
    s32 i;
    mUnk_1c = 0;
    for (i = 0; i < 4; i++) {
        mUnk_20[i] = 0;
    }
}

CommuScrollBarCtrl::~CommuScrollBarCtrl() {
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (mUnk_20[i] != 0) {
            delete mUnk_20[i];
        }
    }
    if (mUnk_1c != 0) {
        FreeBlock(mUnk_1c);
    }
}

static inline u32 GetCommuInputBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsCommuScrollBarFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void CommuScrollBarCtrl::func_v2(s32 a, s32 b) {
    switch (a) {
        case 0:
            mUnk_15 = func_0208db44(this, b, 42, 115);
            if (mUnk_14 != 0) {
                if ((u32) b < 50) {
                    SetObjPosition(mUnk_20[0], 240, 50);
                } else if ((u32) b > 123) {
                    SetObjPosition(mUnk_20[0], 240, 123);
                } else {
                    SetObjPosition(mUnk_20[0], 240, b);
                }
            }
            break;
        case 1:
            mUnk_20[1]->func_ov013_021054b0();
            break;
        case 2:
            mUnk_20[2]->func_ov013_021054b0();
            break;
    }
}

void CommuScrollBarCtrl::func_v0() {
    DataFile c;
    CompressibleFile d;
    CommuScrollBarCtrl::CommuArrowObj *p;
    u8 *r;
    ClearDataFile(&c);
    InitFile(&d);
    OpenCompressibleFile(&d, "mainmenu/icon_rnet_obj.dat");
    if (mUnk_1c == 0) {
        mUnk_1c = AllocBlock(GetCommuInputBufferSize(&d, 1));
    }
    ReadFileData(&d, mUnk_1c, 0);
    DC_FlushRange(mUnk_1c, GetFileDataSize(&d));
    LoadDataFileData(&c, mUnk_1c, GetFileDataSize(&d));
    r = GetDataFileEntry(&c, 0);
    if (mUnk_20[0] == 0) {
        p = new CommuArrowObj(0);
        mUnk_20[0] = p;
        SetObjDesc(mUnk_20[0], r, 2, 1);
        SetObjPosition(mUnk_20[0], 240, 50);
        SetScrollArrowRestAnim(mUnk_20[0], 1);
        SetTouchObjArea(mUnk_20[0], TOUCH_AREA_AT_OBJ, -12, -8, 6, 8);
        mUnk_20[0]->mTouchEnabled = 1;
        SetTouchObjParked(mUnk_20[0], TRUE);
        func_02029ee4(mUnk_20[0], 2);
    }
    if (mUnk_20[1] == 0) {
        p = new CommuArrowObj(*mUnk_20[0]);
        mUnk_20[1] = p;
        SetScrollArrowRestAnim(mUnk_20[1], 3);
        SetObjPosition(mUnk_20[1], 240, 36);
        SetTouchObjArea(mUnk_20[1], TOUCH_AREA_AT_OBJ, -12, -8, 6, 8);
    }
    if (mUnk_20[2] == 0) {
        p = new CommuArrowObj(*mUnk_20[0]);
        mUnk_20[2] = p;
        SetScrollArrowRestAnim(mUnk_20[2], 4);
        SetObjPosition(mUnk_20[2], 240, 138);
        SetTouchObjArea(mUnk_20[2], TOUCH_AREA_AT_OBJ, -12, -8, 6, 8);
    }
    if (mUnk_20[3] == 0) {
        p = new CommuArrowObj(*mUnk_20[0]);
        mUnk_20[3] = p;
        SetScrollArrowRestAnim(mUnk_20[3], 0);
        SetObjPosition(mUnk_20[3], 231, 29);
        SetTouchObjArea(mUnk_20[3], TOUCH_AREA_ON_SCREEN, 227, 42, 243, 131);
        func_02029ee4(mUnk_20[3], 3);
    }
    if (IsCommuScrollBarFileOpen(&d) != 0) {
        FS_CloseFile(&d);
    }
}

void CommuScrollBarCtrl::func_v1(s32 a) {
    SetTouchObjParked(mUnk_20[0], a);
    if (a == 1) {
        SetTouchObjParked(mUnk_20[1], a);
        SetTouchObjParked(mUnk_20[2], a);
    }
    SetTouchObjParked(mUnk_20[3], a);
    mUnk_19 = a == 0 ? TRUE : FALSE;
}

void CommuScrollBarCtrl::func_v3() {
    SetObjPosition(mUnk_20[0], 240, mUnk_15 * 73 / mUnk_14 + 50);
}

s32 CommuScrollBarCtrl::func_v4(s32 a, s32 b) {
    s32 i;
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        if (IsPointInTouchArea(mUnk_20[0], a, b) != 0) {
            return 0;
        }
    }
    if ((mUnk_1a == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mUnk_1a != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        for (i = 1; i < 3; i++) {
            if (IsPointInTouchArea(mUnk_20[i], a, b) != 0) {
                mUnk_1a = 1;
                return i;
            }
        }
        mUnk_1a = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mUnk_1a = 0;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x40) != 0) {
        return 1;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x80) != 0) {
        return 2;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x20) != 0) {
        return 3;
    }
    if ((GetRepeatKeys(&gInputMgr->mInput) & 0x10) != 0) {
        return 4;
    }
    return -1;
}

s32 CommuScrollBarCtrl::func_v5(u32 a, u32 b) {
    if ((mUnk_1b == 0 && (GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) ||
        (mUnk_1b != 0 && (GetRepeatKeys(&gInputMgr->mInput) & 0x4000) != 0)) {
        if (IsPointInTouchArea(mUnk_20[3], a, b) != 0) {
            mUnk_1b = 1;
            return func_0208db44(this, b, 42, 115);
        }
        mUnk_1b = 0;
    }
    if ((GetHeldKeys(&gInputMgr->mInput) & 0x4000) == 0) {
        mUnk_1b = 0;
    }
    return -1;
}

UnkStruct_021048b0::UnkStruct_021048b0(u8 a) {
    DataFile u;
    CompressibleFile f;
    u8 *q;
    mUnk_10 = 0;
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
    mUnk_20 = 0;
    mUnk_24 = 0;
    mUnk_28 = a;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "mainmenu/charmake_cursor.dat");
    mUnk_20 = AllocBlock(GetCommuInputBufferSize(&f, 1));
    ReadFileData(&f, mUnk_20, 0);
    DC_FlushRange(mUnk_20, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_20, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, data_ov013_0210711c);
    mUnk_10 = new CommuSetString::CommuCursor((ObjDescEntry *) q);
    OpenCompressibleFile(&f, "mainmenu/password_cursor.dat");
    mUnk_24 = AllocBlock(GetCommuInputBufferSize(&f, 1));
    ReadFileData(&f, mUnk_24, 0);
    DC_FlushRange(mUnk_24, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_24, GetFileDataSize(&f));
    q = FindDataFileEntry(&u, data_ov013_0210711c);
    mUnk_14 = new CommuSetString::CommuCursorSub(q);
    mUnk_18 = new CommuSetString::CommuCursorSub(q);
    func_02029ee4(mUnk_18, 1);
    mUnk_1c = new CommuSetString::CommuCursorSub(q);
    func_ov013_02104df8();
    mUnk_2a = 0;
    if (IsCommuScrollBarFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

UnkStruct_021048b0::~UnkStruct_021048b0() {
    if (mUnk_10 != 0) {
        delete mUnk_10;
    }
    if (mUnk_14 != 0) {
        delete mUnk_14;
    }
    if (mUnk_18 != 0) {
        delete mUnk_18;
    }
    if (mUnk_1c != 0) {
        delete mUnk_1c;
    }
    if (mUnk_20 != 0) {
        FreeBlock(mUnk_20);
    }
    if (mUnk_24 != 0) {
        FreeBlock(mUnk_24);
    }
}

void UnkStruct_021048b0::func_ov013_02104df8() {
    mUnk_29 = 0;
    mUnk_2b = 0;
    mUnk_2c = 0;
}

static inline EffectMgr *ConstructCommuEffects(void *memory) {
    return new (memory) EffectMgr(0x2e, 14, 0x19000, 0);
}

BOOL UnkStruct_021048b0::func_ov013_02104b70(u16 *a, s32 b, s32 c) {
    InputMgr *s;
    s32 x;
    s32 y;
    s32 i;
    mUnk_10->func_ov013_021049ec(b);
    mUnk_2b = 0;
    mUnk_2c = 0;
    i = mUnk_29;
    if (i == mUnk_28 - 1 && a[i] != 0) {
        func_ov013_02104890(mUnk_18, 12, 128 - c, 82);
    } else {
        func_ov013_02104890(mUnk_18, i, 128 - c, 82);
    }
    i = mUnk_29;
    if (i < 4) {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 57 - c, 66);
    } else if (i < 8) {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 66 - c, 66);
    } else {
        func_ov013_02104890(mUnk_14, 13, i * 11 + 75 - c, 66);
    }
    func_ov013_02104890(mUnk_1c, 15, 136 - c, 81);
    if (mUnk_2a == 0) {
        return FALSE;
    }
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        s = gInputMgr;
        x = (u32) (s->mInput.mTouchX - 12) / 13;
        y = (u32) (s->mInput.mTouchY - 47) / 15;
        if (x >= 0 && x < 18 && y >= 0 && y < 5) {
            if (x >= 14 && x <= 17) {
                if (y == 4) {
                    mUnk_10->func_ov013_02104918(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    i = mUnk_29;
                    if (i != 0) {
                        s32 k = i;
                        while (k >= 0) {
                            if (a[k] != 0 && a[k] != 32) {
                                break;
                            }
                            k--;
                        }
                        if (k < 0) {
                            for (; i >= 0; i--) {
                                a[i] = 0;
                            }
                            mUnk_29 = 0;
                            mUnk_2b = 1;
                        }
                    } else {
                        mUnk_2b = 1;
                    }
                    mUnk_00.Play(34);
                    return TRUE;
                } else if (y == 3) {
                    mUnk_10->func_ov013_02104918(9, 195, 158 - (y + 1) * 15, 0x400, 15);
                    mUnk_2b = 1;
                    i = mUnk_29;
                    if (i == mUnk_28 - 1 && a[i] != 0) {
                        a[i] = 0;
                    } else {
                        if (i != 0) {
                            mUnk_29--;
                        }
                        a[mUnk_29] = 0;
                    }
                    mUnk_00.Play(32);
                    return FALSE;
                }
            }
            {
                u32 v;
                u16 *p = GetKindText(gMessageTextMgr, 17, 0xd50051) + (x + y * 18);
                v = *p;
                mUnk_10->func_ov013_02104918(8, x * 13 + 14, 157 - (y + 1) * 15, 0x400, 15);
                if (v != 0x144 && v != 0x145) {
                    a[mUnk_29] = *p;
                    if (mUnk_29 < mUnk_28 - 1) {
                        mUnk_29 = mUnk_29 + 1;
                    }
                }
                mUnk_00.Play(34);
                mUnk_2b = 1;
            }
        }
    }
    return FALSE;
}

void UnkStruct_021048b0::func_ov013_02104b64() {
    mUnk_10->func_ov013_021049b0();
}

CommuSetString::CommuCursor::CommuCursor(ObjDescEntry *a) {
    mUnk_2b0 = 0;
    mUnk_2b2 = 0;
    mUnk_2b4 = 0;
    mUnk_2b6 = 0;
    mUnk_2b8 = 15;
    SetBillboardDataAndRestart(*this, a);
    SetAnim(&mAnim, mData, 0);
    mDrawFlags |= 1;
}

CommuSetString::CommuCursor::~CommuCursor() {}

void CommuSetString::CommuCursor::func_ov013_021049ec(s32 a) {
    s16 b;
    Vec3 v;
    if (mUnk_2b7 > 0) {
        mUnk_2b7 = mUnk_2b7 - 1;
        if (mUnk_2b7 == 0) {
            mDrawFlags |= 1;
        }
    }
    b = mUnk_2b2 + a;
    if (b > 0x200) {
        b -= 0x200;
    } else if (b < 0) {
        b += 0x200;
    }
    SetVec(&v, (mUnk_2b0 - 128) << 5, (b - 96) << 5, mUnk_2b4);
    SetBillboardPosition(*this, v);
}

void CommuSetString::CommuCursor::func_ov013_021049b0() {
    if (mUnk_2b8 != 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, 21, mUnk_2b8, 0);
        DrawOrAddZSort(*this, vfunc_08()->z, 3);
    }
}

void CommuSetString::CommuCursor::func_ov013_02104918(u8 a, s32 b, s32 c, s32 d, s8 e) {
    Vec3 v;
    mUnk_2b0 = b;
    mUnk_2b2 = c;
    mUnk_2b4 = d;
    mUnk_2b6 = a;
    mUnk_2b7 = e;
    SetAnim(&mAnim, mData, mUnk_2b6);
    if (mUnk_2b7 == 0) {
        mDrawFlags |= 1;
    } else {
        mDrawFlags &= ~1;
    }
    SetVec(&v, (mUnk_2b0 - 128) << 5, (mUnk_2b2 - 96) << 5, mUnk_2b4);
    SetBillboardPosition(*this, v);
}

CommuSetString::CommuCursorSub::CommuCursorSub(u8 *a) : Obj(32) {
    SetObjDesc(this, a, 0, 1);
    SetObjAnim(this, 0);
    SetObjParked(this, 1);
}

CommuSetString::CommuCursorSub::~CommuCursorSub() {}

void func_ov013_02104890(Obj *a, s8 b, s32 c, s32 d) {
    SetObjAnim(a, b);
    SetObjParked(a, 0);
    SetObjPosition(a, c, d);
}

void func_ov013_02104878() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

ModeCommuInit::ModeCommuInit() {
    EffectMgr *p;
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 3);
    SetSubBgBank(*this, 4);
    SetBgBank(*this, 8);
    SetTexPlttBank(*this, 0x10);
    SetObjBank(*this, 0x60);
    SetSubObjBank(*this, 0x100);
    QueueCallThreeArgs(gCallQueue, 0x27, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x8008;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x410;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT &= ~3;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x518;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
    reg_G2S_DB_BG0OFS = 0;
    reg_G2S_DB_BG0CNT &= ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4208;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x40c;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x510;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    ResetVramHeaps(gTextureVramMgr, 0x20000, 0x10000);
    SetRegionRangesEx(gRegionAllocator, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0x4000,
                      0x8000, 0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    ResetRanges(gRangeAllocator);
    gModeMgr->mSoundLoad.ResetSoundGroups();
    gModeMgr->mSoundLoad.LoadKind1SoundGroup(3);
    gModeMgr->mSoundLoad.LoadKind1SoundGroup(2);
    gModeMgr->mSoundLoad.LoadKind1SoundGroup(0x46);
    SetIntrHandler(1, func_ov013_02104878);
    p = ConstructCommuEffects(::operator new(0x2c));
    data_ov013_021083e4 = p;
    FindOrLoadEffectFile(p->mFileCache.mCache, "ef/koori_pika_m.dat");
}

static inline void SetCommuCameraLookAt(Vec3 *dest, Vec3 *source) {
    Vec3 copy;
    copy.x = source->x;
    copy.y = source->y;
    copy.z = source->z;
    CopyVec(dest, &copy);
}

static inline u32 GetCommuBeaconWorkSize(s32 count) {
    return GetBeaconDownloadWorkSize() * count;
}

ModeCommu::ModeCommu()
    : mUnk_627c(0), mUnk_b400(0), mUnk_b404(0), mUnk_b408(0), mUnk_b40c(0), mUnk_b410(0), mUnk_b414(0), mUnk_b418(0),
      mUnk_b41c(0), mUnk_b444(0), mUnk_b46c(0), mUnk_b494(0), mUnk_b4bc(0), mUnk_b4e4(0), mUnk_b50c(0), mUnk_b534(0),
      mUnk_b538(0), mUnk_b53c(0), mUnk_b540(0, 2), mUnk_b5b0(0), mUnk_b5b4(0), mUnk_b5b8(0), mUnk_b5bc(0), mUnk_b5c0(0),
      mUnk_b5c4(0), mUnk_b5c8(0), mUnk_b5cc(0), mUnk_b5d0(0), mUnk_b5d4(0), mUnk_b5f8(0), mUnk_b5fc(0), mUnk_b600(0),
      mUnk_b618(0), mUnk_b61c(0), mUnk_b620(0), mUnk_b624(0), mUnk_b628(0), mUnk_b62c(0), mUnk_b630(0), mUnk_b634(0),
      mUnk_b638(0), mUnk_b63c(0), mUnk_b640(0), mUnk_b644(0), mUnk_b648(4) {
    u8 m[6];
    u32 s;
    s32 i;
    mUnk_bc30 = 0;
    mUnk_bc34 = 0;
    mUnk_bc38 = 0;
    mUnk_bc3c = 0;
    mUnk_bc40 = 0;
    mUnk_bc44 = 0;
    mUnk_bc48 = 0;
    mUnk_bc4c = 0;
    mUnk_bc50 = 0;
    mUnk_bc54 = 0;
    mUnk_bc58 = 0;
    mUnk_bc5c = 0;
    mUnk_bc60 = 0;
    mUnk_bc64 = 0;
    mUnk_bd30 = 0;
    mUnk_bd54 = 0;
    mUnk_bd58 = 0;
    mUnk_bd5c = -1;
    mUnk_bd60 = 0;
    mUnk_bd62 = 0;
    mUnk_bd64 = 0;
    mUnk_bd66 = 0;
    mUnk_bd68 = 0;
    mUnk_bd69 = 0;
    mUnk_bd6a = -1;
    mUnk_bd6b = 0;
    mUnk_bd6c = 0;
    mUnk_bd6d = 0;
    mUnk_bd6e = 0;
    mUnk_bd6f = 0;
    mUnk_bd70 = 0;
    mUnk_bd74 = -1;
    mUnk_bd78 = 0;
    mUnk_bd7c = 0;
    mUnk_bd7d = 0;
    mUnk_bd80 = -1;
    mUnk_bd84 = 0xffff0000;
    mUnk_bd88 = 0xffff0000;
    mUnk_bd8c = 0;
    mUnk_bd90 = 0;
    mUnk_bd94 = 0;
    mUnk_bd98 = 0;
    mUnk_bd9c = 0;
    mUnk_bda0 = 0;
    mUnk_bda1 = 0;
    mUnk_bda2 = IsPasswordUnlocked(gGameData);
    s = OS_GetTickLo();
    OS_GetMacAddress(m);
    s *= m[3] * (m[2] * (m[0] * m[1]));
    mUnk_bc30 = new RandomState(s | 1);
    for (i = 0; i < reg_GX_VCOUNT; i++) {
        NextRandom(mUnk_bc30);
    }
    Vec4 t = {0xc00, -0xc00, -0x1000, 0x1000};
    mUnk_00ac.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mUnk_00ac.mAspectOrTop = t.x;
    mUnk_00ac.mBottom = t.y;
    mUnk_00ac.mFovSinOrLeft = t.z;
    mUnk_00ac.mFovCosOrRight = t.wComponent;
    Vec3 v;
    SetVec(&v, 0, 0, 0x1000);
    SetCameraPosition(&mUnk_00ac, &v);
    Vec3 w;
    SetVec(&w, 0, 0, 0);
    SetCommuCameraLookAt(&mUnk_00ac.mLookAt, &w);
    Vec4 u = {0x10f81, 0, 0, 0x20000};
    mUnk_010c.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mUnk_010c.mAspectOrTop = u.x;
    mUnk_010c.mBottom = u.y;
    mUnk_010c.mFovSinOrLeft = u.z;
    mUnk_010c.mFovCosOrRight = u.wComponent;
    Vec3 y;
    y.x = 0xffff0000;
    y.y = 0;
    y.z = 0xc000;
    Vec3 z = y;
    z.y += 0x40000;
    z.z += 0x40000;
    SetCameraPosition(&mUnk_010c, &z);
    SetCommuCameraLookAt(&mUnk_010c.mLookAt, &y);
    for (i = 0; i < 3; i++) {
        mUnk_b5d8[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        mUnk_b5e4[i] = 0;
        mUnk_b604[i] = 0;
    }
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1c00;
    if (mUnk_b400 == 0) {
        mUnk_b400 = AllocBlock(0x3000);
    }
    if (mUnk_b408 == 0) {
        mUnk_b408 = AllocBlock(0x4000);
    }
    if (mUnk_b40c == 0) {
        mUnk_b40c = AllocBlock(0x4800);
    }
    if (mUnk_b410 == 0) {
        mUnk_b410 = AllocBlock(0x3c00);
    }
    func_ov013_02102fd0(0x00d50004);
    func_ov013_02102e28("mainmenu/menu_rnet4.dat");
    func_ov013_021029d0();
    func_ov013_02102af8();
    func_ov013_02102570();
    mUnk_bd64 = 0x100;
    reg_G2_BG1OFS = (mUnk_bd64 << 16) & 0x01ff0000;
    mUnk_bd66 = 0x100;
    reg_G2S_DB_BG0OFS = mUnk_bd66 & 0x1ff;
    reg_G2S_DB_BG1OFS = mUnk_bd66 & 0x1ff;
    mUnk_bc4c = GetCartridgeDataSize();
    if (mUnk_bc4c != 0) {
        mUnk_bc48 = (u8 *) AllocBlock(mUnk_bc4c);
        mUnk_bd6c = 5;
        mUnk_bd6d = 5;
    } else {
        mUnk_bc54 = AllocBlock(GetWirelessWorkSize());
        mUnk_bc58 = new Unk020fa440B;
        mUnk_bc5c = new Unk020fa440B;
        mUnk_bc44 = AllocBlock(GetCommuBeaconWorkSize(1));
        mUnk_bc48 = (u8 *) AllocBlock(0xf000);
        if (IsStampDated(gGameData) != 0) {
            mUnk_bd90 = func_ov013_020fa61c();
            if (mUnk_bd90 < 22) {
                if (RandomBelow(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 0;
                } else {
                    mUnk_bd94 = 1;
                }
            } else if (RandomBelow(mUnk_bc30, 16) == 0) {
                mUnk_bd94 = 8;
            } else if (mUnk_bd90 < 43) {
                if (RandomBelow(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 2;
                } else {
                    mUnk_bd94 = 3;
                }
            } else if (mUnk_bd90 < 64) {
                if (RandomBelow(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 3;
                } else {
                    mUnk_bd94 = 4;
                }
            } else if (mUnk_bd90 < 83) {
                if (RandomBelow(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 4;
                } else {
                    mUnk_bd94 = 5;
                }
            } else {
                if (RandomBelow(mUnk_bc30, 2) != 0) {
                    mUnk_bd94 = 6;
                } else {
                    mUnk_bd94 = 7;
                }
            }
        }
        for (i = 0; i < DELIVERY_MISSION_COUNT; i++) {
            if (IsDeliveryMissionUnlocked(gGameData, i + DELIVERY_MISSION_FIRST_ID) != 0) {
                mUnk_bda1 = 1;
                break;
            }
        }
    }
    func_ov013_020fa420(0x001d101a, 0);
    FadeInMainScreen(this, 0x3c);
    FadeInSubScreen(this, 0x3c);
    data_ov013_021083e0 = this;
}

static inline u32 GetCommuMainBgBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

ModeCommu::~ModeCommu() {
    CursorObjBase *p;
    Obj *q;
    EffectMgr *r;
    s32 i;
    if (IsMessageWindowAdded(gMessageWindowMgr, mUnk_627c) != 0) {
        delete mUnk_627c;
    }
    func_ov013_02101b18();
    func_ov013_02101adc();
    func_ov013_02101a98();
    func_ov013_02101a54();
    func_ov013_02101a1c();
    func_ov013_021019e4();
    if (mUnk_bd98 != 0) {
        ::operator delete(mUnk_bd98);
    }
    if (mUnk_bc48 != 0) {
        FreeBlock(mUnk_bc48);
    }
    if (mUnk_bc44 != 0) {
        FreeBlock(mUnk_bc44);
    }
    if (mUnk_bc54 != 0) {
        FreeBlock(mUnk_bc54);
    }
    if (mUnk_bc58 != 0) {
        ::operator delete(mUnk_bc58);
    }
    if (mUnk_bc5c != 0) {
        ::operator delete(mUnk_bc5c);
    }
    if (mUnk_bd30 != 0) {
        FreeBlock(mUnk_bd30);
    }
    if (mUnk_bd58 != 0) {
        FreeBlock(mUnk_bd58);
    }
    p = mUnk_b600;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
    }
    q = mUnk_b61c;
    if (q != 0) {
        delete q;
    }
    q = mUnk_b618;
    if (q != 0) {
        delete q;
    }
    q = mUnk_b620;
    if (q != 0) {
        delete q;
    }
    q = mUnk_b62c;
    if (q != 0) {
        delete q;
    }
    for (i = 0; i < 5; i++) {
        q = mUnk_b604[i];
        if (q != 0) {
            delete q;
        }
    }
    if (mUnk_b5b0 != 0) {
        delete mUnk_b5b0;
    }
    if (mUnk_b538 != 0) {
        FreeBlock(mUnk_b538);
    }
    if (mUnk_b53c != 0) {
        FreeBlock(mUnk_b53c);
    }
    if (mUnk_b5cc != 0) {
        FreeBlock(mUnk_b5cc);
    }
    if (mUnk_b5c8 != 0) {
        FreeBlock(mUnk_b5c8);
    }
    if (mUnk_b5bc != 0) {
        FreeBlock(mUnk_b5bc);
    }
    if (mUnk_b5b8 != 0) {
        FreeBlock(mUnk_b5b8);
    }
    if (mUnk_b5b4 != 0) {
        FreeBlock(mUnk_b5b4);
    }
    if (mUnk_b400 != 0) {
        FreeBlock(mUnk_b400);
    }
    if (mUnk_b404 != 0) {
        FreeBlock(mUnk_b404);
    }
    if (mUnk_b408 != 0) {
        FreeBlock(mUnk_b408);
    }
    if (mUnk_b40c != 0) {
        FreeBlock(mUnk_b40c);
    }
    if (mUnk_b410 != 0) {
        FreeBlock(mUnk_b410);
    }
    if (mUnk_b414 != 0) {
        FreeBlock(mUnk_b414);
    }
    if (mUnk_b418 != 0) {
        FreeBlock(mUnk_b418);
    }
    if (mUnk_bc30 != 0) {
        delete mUnk_bc30;
    }
    r = data_ov013_021083e4;
    if (r != 0) {
        delete r;
        data_ov013_021083e4 = 0;
    }
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
    RemoveUnusedDataFiles(GetDataFileCache());
    SetIntrHandler(1, 0);
    gModeMgr->mSleepEnabled = 1;
    gModeMgr->mResetEnabled = 1;
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
}

FactoryBase *ModeCommu::UpdateMode() {
    FactoryBase *r = 0;
    u16 c;
    u16 b;
    UpdateEffectMgr(data_ov013_021083e4);
    AdvanceAllEffectsAtPlayRate(data_ov013_021083e4);
    c = gInputMgr->mInput.mTouchY;
    b = gInputMgr->mInput.mTouchX;
    mUnk_b678.func_ov013_02106878(b, c);
    mUnk_b688.func_ov013_02105e70();
    func_0208ea0c(&mUnk_b540);
    func_ov013_020ff940();
    func_ov013_020ff89c();
    func_ov013_020ff848();
    if (mUnk_bc64 != 0) {
        UpdateWireless();
        if (IsWirelessFinished() != 0) {
            mUnk_bc64 = 0;
            mUnk_b618->func_ov013_02106eb8(0);
        }
    }
    if (mUnk_bd88 != 0xffff0000) {
        if (mUnk_bd84 != 0xffff0000) {
            StopCurrentSoundSeq(mUnk_bd8c);
            mUnk_bd84 = 0xffff0000;
        } else if (gModeMgr->mSoundLoad.IsModeSoundSeqPlaying() == 0) {
            StartSoundSeqById(mUnk_bd88, 0);
            mUnk_bd84 = mUnk_bd88;
            mUnk_bd88 = 0xffff0000;
        }
    }
    switch (mUnk_bd6c) {
        case 0:
            r = func_ov013_020ff10c(b, c);
            break;
        case 1:
            r = func_ov013_020feab8(b, c);
            break;
        case 2:
            r = func_ov013_020fe7e4(b, c);
            break;
        case 3:
            r = func_ov013_020fe45c(b, c);
            break;
        case 4:
            r = func_ov013_020fe158(b, c);
            break;
        case 5:
            r = func_ov013_020fdcec(b, c);
            break;
        case 6:
            r = func_ov013_020fdb10(b, c);
            break;
        case 7:
            r = func_ov013_020fd7b0(b, c);
            break;
        case 8:
            r = func_ov013_020fd61c(b, c);
            break;
        case 9:
            r = func_ov013_020fd4c4(b, c);
            break;
        case 10:
            r = func_ov013_020fd3dc(b, c);
            break;
        case 11:
            r = func_ov013_020fd164(b, c);
            break;
        case 12:
            r = func_ov013_020fcb10(b, c);
            break;
        case 13:
            r = func_ov013_020fc504(b, c);
            break;
        case 14:
            r = func_ov013_020fbebc(b, c);
            break;
        case 15:
            r = func_ov013_020fb840(b, c);
            break;
        case 16:
            r = func_ov013_020fb490(b, c);
            break;
        case 17:
            r = func_ov013_020fb2ac(b, c);
            break;
        case 18:
            r = func_ov013_020faff0(b, c);
            break;
    }
    mUnk_bc18.func_ov013_02105680();
    return r;
}

void ModeCommu::DrawMode() {
    if (mUnk_00ac.SetupView() != 0) {
        if (mUnk_bc34 != 0) {
            mUnk_bc34->func_ov013_02104b64();
        }
        mUnk_b678.func_ov013_0210685c();
        mUnk_b688.func_ov013_02105e58();
        mUnk_bc18.func_ov013_02105664();
        mUnk_00ac.ReleaseView();
    }
    if (mUnk_010c.SetupView() != 0) {
        DrawAllEffects(data_ov013_021083e4, 0x7fff);
        mUnk_010c.ReleaseView();
    }
}

void ModeCommu::func_ov013_02102fd0(u32 b) {
    DataFile u;
    CompressibleFile f;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "mainmenu/menu_rnet2.dat");
    if (mUnk_b404 == 0) {
        mUnk_b404 = AllocBlock(GetCommuMainBgBufferSize(&f, 1));
    }
    ReadFileData(&f, mUnk_b404, 0);
    DC_FlushRange(mUnk_b404, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b404, GetFileDataSize(&f));
    mUnk_b534 = (BgDesc *) FindDataFileEntry(&u, "menu_rnet2Desc");
    mUnk_b534->mChars->mSize = 0x600;
    SetBgScreenEntryCount(&mUnk_b444, 0x400);
    SetBgScreenMap(&mUnk_b444, mUnk_7400);
    InitBg(&mUnk_b444, 2, 0x4000, 0x40, 0x400);
    SetupBg(&mUnk_b444, mUnk_b534, 2, 0, 0);
    func_ov013_021004f0(GetKindText(gMessageTextMgr, 17, 0x00d50000));
    func_ov013_02100398(GetKindText(gMessageTextMgr, 17, b));
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102ee8(const char *a, s16 b, s32 c) {
    DataFile u;
    CompressibleFile f;
    BgDesc *p;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, a);
    ReadFileData(&f, mUnk_b400, 0);
    DC_FlushRange(mUnk_b400, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b400, GetFileDataSize(&f));
    p = (BgDesc *) GetDataFileEntry(&u, 0);
    if (c != 0) {
        p->mChars->mSize = c << 5;
    }
    SetBgScreenEntryCount(&mUnk_b41c, 0x800);
    SetBgScreenMap(&mUnk_b41c, mUnk_6400);
    InitBg(&mUnk_b41c, 1, 0x4000, 0x40, 0x800);
    SetupBg(&mUnk_b41c, p, 1, 0, 0);
    mUnk_bd64 = b;
    reg_G2_BG1OFS = (mUnk_bd64 << 16) & 0x1ff0000;
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102e28(const char *b) {
    DataFile u;
    CompressibleFile f;
    BgDesc *p;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, b);
    ReadFileData(&f, mUnk_b408, 0);
    DC_FlushRange(mUnk_b408, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b408, GetFileDataSize(&f));
    p = (BgDesc *) GetDataFileEntry(&u, 0);
    SetBgScreenEntryCount(&mUnk_b46c, 0x400);
    SetBgScreenMap(&mUnk_b46c, mUnk_7c00);
    InitBg(&mUnk_b46c, 3, 0x4000, 0x20, 0x400);
    SetupBg(&mUnk_b46c, p, 3, 0, 0);
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102c84(s32 a) {
    DataFile u;
    CompressibleFile f;
    BgDesc *p;
    vu16 z;
    vu16 y;
    ClearDataFile(&u);
    InitFile(&f);
    if (data_ov013_021074ac[a].mUnk_00 != 0) {
        z = 0;
        MIi_CpuClear16(z, mUnk_8400, 0x1000);
        OpenCompressibleFile(&f, data_ov013_021074ac[a].mUnk_00);
        ReadFileData(&f, mUnk_b40c, 0);
        DC_FlushRange(mUnk_b40c, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_b40c, GetFileDataSize(&f));
        p = (BgDesc *) GetDataFileEntry(&u, 0);
        SetBgScreenEntryCount(&mUnk_b494, 0x800);
        SetBgScreenMap(&mUnk_b494, mUnk_8400);
        InitBg(&mUnk_b494, 4, 0x4000, 0x60, 0x800);
        SetupBg(&mUnk_b494, p, 4, 0, 0);
    }
    if (data_ov013_021074ac[a].mUnk_04 != 0) {
        y = 0;
        MIi_CpuClear16(y, mUnk_9400, 0x1000);
        OpenCompressibleFile(&f, data_ov013_021074ac[a].mUnk_04);
        ReadFileData(&f, mUnk_b410, 0);
        DC_FlushRange(mUnk_b410, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_b410, GetFileDataSize(&f));
        p = (BgDesc *) GetDataFileEntry(&u, 0);
        SetBgScreenEntryCount(&mUnk_b4bc, 0x800);
        SetBgScreenMap(&mUnk_b4bc, mUnk_9400);
        InitBg(&mUnk_b4bc, 5, 0x4000, 0xa0, 0x800);
        SetupBg(&mUnk_b4bc, p, 5, 0, 0);
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

static inline u32 GetCommuFileBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

void ModeCommu::func_ov013_02102af8() {
    DataFile u;
    CompressibleFile f;
    BgDesc *p;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "mainmenu/menu_rnet4.dat");
    if (mUnk_b414 == 0) {
        mUnk_b414 = AllocBlock(GetCommuFileBufferSize(&f, 1));
    }
    ReadFileData(&f, mUnk_b414, 0);
    DC_FlushRange(mUnk_b414, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b414, GetFileDataSize(&f));
    p = (BgDesc *) GetDataFileEntry(&u, 0);
    SetBgScreenEntryCount(&mUnk_b4e4, 0x400);
    SetBgScreenMap(&mUnk_b4e4, mUnk_a400);
    InitBg(&mUnk_b4e4, 6, 0x4000, 0x20, 0x400);
    SetupBg(&mUnk_b4e4, p, 6, 0, 0);
    OpenCompressibleFile(&f, "mainmenu/menu_rnet_up.dat");
    if (mUnk_b418 == 0) {
        mUnk_b418 = AllocBlock(GetCommuFileBufferSize(&f, 1));
    }
    ReadFileData(&f, mUnk_b418, 0);
    DC_FlushRange(mUnk_b418, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b418, GetFileDataSize(&f));
    p = (BgDesc *) GetDataFileEntry(&u, 0);
    SetBgScreenEntryCount(&mUnk_b50c, 0x400);
    SetBgScreenMap(&mUnk_b50c, mUnk_ac00);
    InitBg(&mUnk_b50c, 7, 0x4400, 0x80, 0x400);
    SetupBg(&mUnk_b50c, p, 7, 0, 0);
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_021029d0() {
    DataFile u;
    CompressibleFile f;
    void *p;
    BgDesc *b;
    BgData *c;
    ClearDataFile(&u);
    InitFile(&f);
    if (mUnk_b538 == 0) {
        mUnk_b538 = AllocBlock(0xc0);
    }
    if (mUnk_b53c == 0) {
        mUnk_b53c = AllocBlock(0xc0);
    }
    OpenCompressibleFile(&f, data_ov013_0210734c);
    p = AllocBlock(GetCommuFileBufferSize(&f, 1));
    ReadFileData(&f, p, 0);
    DC_FlushRange(p, GetFileDataSize(&f));
    LoadDataFileData(&u, p, GetFileDataSize(&f));
    b = (BgDesc *) GetDataFileEntry(&u, 0);
    c = b->mPalette;
    MIi_CpuCopy16(c->mData, mUnk_b538, c->mSize);
    FreeBlock(p);
    OpenCompressibleFile(&f, data_ov013_02107368);
    p = AllocBlock(GetCommuFileBufferSize(&f, 1));
    ReadFileData(&f, p, 0);
    DC_FlushRange(p, GetFileDataSize(&f));
    LoadDataFileData(&u, p, GetFileDataSize(&f));
    b = (BgDesc *) GetDataFileEntry(&u, 0);
    c = b->mPalette;
    MIi_CpuCopy16(c->mData, mUnk_b53c, c->mSize);
    FreeBlock(p);
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_02102964(s32 b) {
    QueueCallThreeArgs(gCallQueue, 0x67, (s32) mUnk_b538 + (b << 5), (*GetBgPaletteBlock(&mUnk_b494))->mStart, 0x20);
    QueueCallThreeArgs(gCallQueue, 0x67, (s32) mUnk_b53c + ((b + 2) << 5),
                       (*GetBgPaletteBlock(&mUnk_b4bc))->mStart + 0x40, 0x20);
}

void ModeCommu::func_ov013_02102570() {
    DataFile u;
    CompressibleFile f;
    CursorObjBase *p;
    Obj *q;
    CommuAntennaObj *r;
    u8 *t;
    s32 i;
    ClearDataFile(&u);
    InitFile(&f);
    OpenCompressibleFile(&f, "mainmenu/icon_rnet_base1.dat");
    mUnk_b5b8 = AllocBlock(GetCommuFileBufferSize(&f, 1));
    ReadFileData(&f, mUnk_b5b8, 0);
    DC_FlushRange(mUnk_b5b8, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b5b8, GetFileDataSize(&f));
    mUnk_b630 = GetDataFileEntry(&u, 0);
    OpenCompressibleFile(&f, "mainmenu/icon_rnet_base2.dat");
    mUnk_b5bc = AllocBlock(GetCommuFileBufferSize(&f, 1));
    ReadFileData(&f, mUnk_b5bc, 0);
    DC_FlushRange(mUnk_b5bc, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b5bc, GetFileDataSize(&f));
    mUnk_b634 = GetDataFileEntry(&u, 0);
    OpenCompressibleFile(&f, "mainmenu/icon_rnet_base3.dat");
    mUnk_b5b4 = AllocBlock(GetCommuFileBufferSize(&f, 1));
    ReadFileData(&f, mUnk_b5b4, 0);
    DC_FlushRange(mUnk_b5b4, 4);
    LoadDataFileData(&u, mUnk_b5b4, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    p = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
    mUnk_b600 = p;
    func_0208e074(mUnk_b600, t, 0, 2, 2, 1, 1);
    func_0208e140(mUnk_b600, 210, 13);
    SetTouchObjArea(mUnk_b600, TOUCH_AREA_AT_OBJ, -40, -10, 40, 10);
    mUnk_b600->mTouchEnabled = 1;
    SetCursorObjPriority(mUnk_b600, 0, 0);
    func_ov013_02101878(0x00d50015);
    mUnk_b648.func_v0();
    for (i = 0; i < 5; i++) {
        q = new Obj(*mUnk_b648.mUnk_20[0]);
        mUnk_b604[i] = q;
        SetObjAnim(mUnk_b604[i], 2);
        func_02029ee4(mUnk_b604[i], 2);
        SetObjParked(mUnk_b604[i], 1);
    }
    OpenCompressibleFile(&f, "mainmenu/wireless_on.dat");
    mUnk_b5cc = AllocBlock(GetCommuFileBufferSize(&f, 1));
    ReadFileData(&f, mUnk_b5cc, 0);
    DC_FlushRange(mUnk_b5cc, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b5cc, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    mUnk_b620 = new Obj(0);
    SetObjDesc(mUnk_b620, t, 1, 1);
    SetObjAnim(mUnk_b620, 0);
    func_02029ee4(mUnk_b620, 2);
    SetObjParked(mUnk_b620, 1);
    OpenCompressibleFile(&f, "mainmenu/wireless_strength.dat");
    mUnk_b5c8 = AllocBlock(GetCommuFileBufferSize(&f, 1));
    ReadFileData(&f, mUnk_b5c8, 0);
    DC_FlushRange(mUnk_b5c8, GetFileDataSize(&f));
    LoadDataFileData(&u, mUnk_b5c8, GetFileDataSize(&f));
    t = GetDataFileEntry(&u, 0);
    r = new CommuAntennaObj(32);
    mUnk_b618 = r;
    SetObjDesc(mUnk_b618, t, 1, 1);
    SetObjAnim(mUnk_b618, 0);
    func_02029ee4(mUnk_b618, 0);
    SetObjPosition(mUnk_b618, 0, 0xe0);
    r = new CommuAntennaObj(0);
    mUnk_b61c = r;
    SetObjDesc(mUnk_b61c, t, 1, 1);
    SetObjAnim(mUnk_b61c, 0);
    func_02029ee4(mUnk_b61c, 0);
    SetObjPosition(mUnk_b61c, 0, 0xe0);
    mUnk_b678.func_ov013_02106840(1);
    if (IsCommuFileOpen(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void ModeCommu::func_ov013_021023dc() {
    CursorObjBase *p;
    if (mUnk_b5d8[0] == 0) {
        p = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
        mUnk_b5d8[0] = p;
        func_0208e074(mUnk_b5d8[0], mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5d8[0], 0xd2, 13);
        SetCursorObjAnim(mUnk_b5d8[0], 0);
        SetCursorObjPriority(mUnk_b5d8[0], 2, 1);
        SetTouchObjArea(mUnk_b5d8[0], TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
        mUnk_b5d8[0]->mTouchEnabled = 1;
        func_0208e020(mUnk_b5d8[0], 1);
        func_ov013_021016b4(0, GetKindText(gMessageTextMgr, 17, 0x00d50002), 0);
    }
    if (mUnk_bda2 != 0 && IsStampUndated(gGameData) != 0 && IsStampStateSet(gGameData) == 0) {
        if (mUnk_b5d8[1] == 0) {
            p = &(new WhitePaletteCursorObj(*mUnk_b5d8[0]))->mCursorObj;
            mUnk_b5d8[1] = p;
            func_0208e140(mUnk_b5d8[1], 0, 0xe0);
            SetCursorObjAnim(mUnk_b5d8[1], 1);
            SetCursorObjPriority(mUnk_b5d8[1], 2, 1);
            SetTouchObjArea(mUnk_b5d8[1], TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
            mUnk_b5d8[1]->mTouchEnabled = 1;
            func_0208e020(mUnk_b5d8[1], 1);
            func_ov013_021016b4(1, GetKindText(gMessageTextMgr, 17, 0x00d5004d), 0);
        }
    } else {
        mUnk_b5d8[1] = 0;
    }
    mUnk_b5d8[2] = 0;
}

void ModeCommu::func_ov013_02102278() {
    CursorObjBase *p;
    if (mUnk_b5d8[0] == 0) {
        p = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
        mUnk_b5d8[0] = p;
        func_0208e074(mUnk_b5d8[0], mUnk_b630, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5d8[0], 0xd2, 13);
        SetCursorObjAnim(mUnk_b5d8[0], 0);
        SetCursorObjPriority(mUnk_b5d8[0], 2, 1);
        SetTouchObjArea(mUnk_b5d8[0], TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
        mUnk_b5d8[0]->mTouchEnabled = 1;
        func_0208e020(mUnk_b5d8[0], 1);
        func_ov013_021016b4(0, GetKindText(gMessageTextMgr, 17, 0x00d50002), 0);
    }
    if (mUnk_b5d8[1] == 0) {
        p = &(new WhitePaletteCursorObj(*mUnk_b5d8[0]))->mCursorObj;
        mUnk_b5d8[1] = p;
        func_0208e140(mUnk_b5d8[1], 0, 0xe0);
        SetCursorObjAnim(mUnk_b5d8[1], 1);
        SetCursorObjPriority(mUnk_b5d8[1], 2, 1);
        SetTouchObjArea(mUnk_b5d8[1], TOUCH_AREA_AT_OBJ, -112, -16, 112, 16);
        mUnk_b5d8[1]->mTouchEnabled = 1;
        func_0208e020(mUnk_b5d8[1], 1);
        func_ov013_021016b4(1, GetKindText(gMessageTextMgr, 17, 0x00d5001b), 0);
    }
    mUnk_b5d8[2] = 0;
}

void ModeCommu::func_ov013_0210214c() {
    s32 i;
    CursorObjBase *p;
    if (mUnk_b5e4[0] == 0) {
        p = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
        mUnk_b5e4[0] = p;
        func_0208e074(mUnk_b5e4[0], mUnk_b634, 0, 0, 3, 1, 0);
        func_0208e140(mUnk_b5e4[0], 0xd2, 13);
        SetCursorObjAnim(mUnk_b5e4[0], 0);
        SetCursorObjPriority(mUnk_b5e4[0], 2, 1);
        SetTouchObjArea(mUnk_b5e4[0], TOUCH_AREA_AT_OBJ, -104, -10, 104, 10);
        mUnk_b5e4[0]->mTouchEnabled = 1;
        func_0208e020(mUnk_b5e4[0], 1);
    }
    for (i = 1; i < 5; i++) {
        if (mUnk_b5e4[i] == 0) {
            p = &(new WhitePaletteCursorObj(*mUnk_b5e4[0]))->mCursorObj;
            mUnk_b5e4[i] = p;
            func_0208e140(mUnk_b5e4[i], 0, 0xe0);
            SetCursorObjAnim(mUnk_b5e4[i], i);
            SetCursorObjPriority(mUnk_b5e4[i], 2, 1);
            SetTouchObjArea(mUnk_b5e4[i], TOUCH_AREA_AT_OBJ, -104, -10, 104, 10);
            mUnk_b5e4[i]->mTouchEnabled = 1;
            func_0208e020(mUnk_b5e4[i], 1);
        }
    }
}

void ModeCommu::func_ov013_02101ff8(u32 b, s32 c, s32 d, u32 e) {
    DataFile u;
    CompressibleFile f;
    CursorObjBase *p;
    if (mUnk_b5c0 == 0) {
        ClearDataFile(&u);
        InitFile(&f);
        OpenCompressibleFile(&f, "mainmenu/icon_rnet_base4.dat");
        mUnk_b5c0 = AllocBlock(GetCommuObjBufferSize(&f, 1));
        ReadFileData(&f, mUnk_b5c0, 0);
        DC_FlushRange(mUnk_b5c0, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_b5c0, GetFileDataSize(&f));
        mUnk_b638 = GetDataFileEntry(&u, 0);
        if (IsCommuFileOpen(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b5f8 == 0) {
        p = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
        mUnk_b5f8 = p;
        func_0208e074(mUnk_b5f8, mUnk_b638, 0, 2, 2, 1, 1);
        func_0208df64(mUnk_b5f8, 2, 2, -1);
        func_0208e140(mUnk_b5f8, c, d);
        SetCursorObjAnim(mUnk_b5f8, 0);
        SetCursorObjPriority(mUnk_b5f8, e, 0);
        SetTouchObjArea(mUnk_b5f8, TOUCH_AREA_AT_OBJ, -40, -10, 40, 10);
        mUnk_b5f8->mTouchEnabled = 1;
        func_0208e020(mUnk_b5f8, 0);
    }
    func_ov013_021013d0(b);
}

void ModeCommu::func_ov013_02101e78() {
    DataFile u;
    CompressibleFile f;
    CursorObjBase *p;
    if (mUnk_b5c4 == 0) {
        ClearDataFile(&u);
        InitFile(&f);
        OpenCompressibleFile(&f, "mainmenu/icon_rnet6.dat");
        mUnk_b5c4 = AllocBlock(GetCommuObjBufferSize(&f, 1));
        ReadFileData(&f, mUnk_b5c4, 0);
        DC_FlushRange(mUnk_b5c4, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_b5c4, GetFileDataSize(&f));
        mUnk_b63c = GetDataFileEntry(&u, 0);
        if (IsCommuFileOpen(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b5fc == 0) {
        p = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
        mUnk_b5fc = p;
        func_0208e074(mUnk_b5fc, mUnk_b63c, 0, 2, 2, 1, 1);
        func_0208df64(mUnk_b5fc, 2, 2, -1);
        func_0208e140(mUnk_b5fc, 0x80, 0x58 - mUnk_bd64);
        SetCursorObjAnim(mUnk_b5fc, 0);
        SetCursorObjPriority(mUnk_b5fc, 1, 0);
        SetTouchObjArea(mUnk_b5fc, TOUCH_AREA_AT_OBJ, -48, -24, 48, 24);
        mUnk_b5fc->mTouchEnabled = 1;
        func_0208e020(mUnk_b5fc, 0);
    }
    func_ov013_02101260();
    if (mUnk_b620 != 0) {
        SetObjParked(mUnk_b620, 0);
        func_02029ee4(mUnk_b620, 1);
        func_0208e448(mUnk_b5fc, mUnk_b620, 31, 7);
    }
}

void ModeCommu::func_ov013_02101d70() {
    DataFile u;
    CompressibleFile f;
    Obj *p;
    if (mUnk_b5d0 == 0) {
        ClearDataFile(&u);
        InitFile(&f);
        OpenCompressibleFile(&f, "mainmenu/icon_rnet5.dat");
        mUnk_b5d0 = AllocBlock(GetCommuObjBufferSize(&f, 1));
        ReadFileData(&f, mUnk_b5d0, 0);
        DC_FlushRange(mUnk_b5d0, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_b5d0, GetFileDataSize(&f));
        mUnk_b640 = GetDataFileEntry(&u, 0);
        if (IsCommuFileOpen(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b624 == 0) {
        p = new Obj(0);
        mUnk_b624 = p;
        SetObjDesc(mUnk_b624, mUnk_b640, 0, 1);
        SetObjPosition(mUnk_b624, 0xa1, 0x84 - mUnk_bd64);
        SetObjAnim(mUnk_b624, 0);
        func_02029ee4(mUnk_b624, 1);
        SetObjParked(mUnk_b624, 0);
    }
    func_ov013_02100f94();
}

void ModeCommu::func_ov013_02101c6c() {
    DataFile u;
    CompressibleFile f;
    Obj *p;
    if (mUnk_b5d4 == 0) {
        ClearDataFile(&u);
        InitFile(&f);
        OpenCompressibleFile(&f, "mainmenu/icon_rnet9_up.dat");
        mUnk_b5d4 = AllocBlock(GetCommuObjBufferSize(&f, 1));
        ReadFileData(&f, mUnk_b5d4, 0);
        DC_FlushRange(mUnk_b5d4, GetFileDataSize(&f));
        LoadDataFileData(&u, mUnk_b5d4, GetFileDataSize(&f));
        mUnk_b644 = GetDataFileEntry(&u, 0);
        if (IsCommuFileOpen(&f) != 0) {
            FS_CloseFile(&f);
        }
    }
    if (mUnk_b628 == 0) {
        p = new Obj(32);
        mUnk_b628 = p;
        SetObjDesc(mUnk_b628, mUnk_b644, 0, 1);
        SetObjPosition(mUnk_b628, 0x80 - mUnk_bd66, 0x7c);
        SetObjAnim(mUnk_b628, 0);
        func_02029ee4(mUnk_b628, 0);
        SetObjParked(mUnk_b628, 0);
    }
}

void ModeCommu::func_ov013_02101c38(s32 b, s32 c) {
    CursorObjBase *p = mUnk_b5f8;
    if (p != 0) {
        c = c - mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        func_0208e140(p, b, c);
    }
}

void ModeCommu::func_ov013_02101c04() {
    CursorObjBase *p = mUnk_b5fc;
    s32 c;
    if (p != 0) {
        c = 0x58 - mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        func_0208e140(p, 0x80, c);
    }
}

void ModeCommu::func_ov013_02101bc8() {
    Obj *p = mUnk_b624;
    s32 c;
    if (p != 0) {
        c = 0x84 - mUnk_bd64;
        if (c < 0) {
            c += 0x200;
        }
        if (c > 0xc0) {
            c = 0xc0;
        }
        SetObjPosition(p, 0xa1, c);
    }
}

void ModeCommu::func_ov013_02101b94() {
    Obj *p = mUnk_b628;
    s32 c;
    if (p != 0) {
        c = 0x80 - mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        SetObjPosition(p, c, 0x7c);
    }
}

void ModeCommu::func_ov013_02101b54() {
    CommuAntennaObj *p = mUnk_b618;
    s32 c;
    if (p != 0 && p->mUnk_4d != 0) {
        c = 0xe4 - mUnk_bd66;
        if (c < 0) {
            c += 0x200;
        }
        SetObjPosition(p, c, 0x14);
    }
}

void ModeCommu::func_ov013_02101b18() {
    s32 i;
    CursorObjBase *p;
    for (i = 0; i < 3; i++) {
        p = mUnk_b5d8[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_b5d8[i] = 0;
        }
    }
}

void ModeCommu::func_ov013_02101adc() {
    s32 i;
    CursorObjBase *p;
    for (i = 0; i < 5; i++) {
        p = mUnk_b5e4[i];
        if (p != 0) {
            if (p != 0) {
                func_0208e19c(p);
                ::operator delete(p);
            }
            mUnk_b5e4[i] = 0;
        }
    }
}

void ModeCommu::func_ov013_02101a98() {
    CursorObjBase *p = mUnk_b5f8;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
        mUnk_b5f8 = 0;
    }
    if (mUnk_b5c0 != 0) {
        FreeBlock(mUnk_b5c0);
        mUnk_b5c0 = 0;
    }
}

void ModeCommu::func_ov013_02101a54() {
    CursorObjBase *p = mUnk_b5fc;
    if (p != 0) {
        if (p != 0) {
            func_0208e19c(p);
            ::operator delete(p);
        }
        mUnk_b5fc = 0;
    }
    if (mUnk_b5c4 != 0) {
        FreeBlock(mUnk_b5c4);
        mUnk_b5c4 = 0;
    }
}

void ModeCommu::func_ov013_02101a1c() {
    if (mUnk_b624 != 0) {
        delete mUnk_b624;
        mUnk_b624 = 0;
    }
    if (mUnk_b5d0 != 0) {
        FreeBlock(mUnk_b5d0);
        mUnk_b5d0 = 0;
    }
}

void ModeCommu::func_ov013_021019e4() {
    if (mUnk_b628 != 0) {
        delete mUnk_b628;
        mUnk_b628 = 0;
    }
    if (mUnk_b5d4 != 0) {
        FreeBlock(mUnk_b5d4);
        mUnk_b5d4 = 0;
    }
}

void ModeCommu::func_ov013_02101878(u32 a) {
    SetTextBuffer(&mUnk_61b8, 8, 2, mUnk_1238 + 0xd00);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 17, a));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      mUnk_b600->mCharsVram->mBlock->mStart + 0x3c0, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_021016b4(u32 a, u16 *b, s32 c) {
    if (c != 0 && a != 0) {
        SetTextBuffer(&mUnk_61b8, 25, 2, mUnk_1238 + 0x10c0 + (a - 1) * 400);
    } else {
        SetTextBuffer(&mUnk_61b8, 25, 4, mUnk_1238 + 0xda0 + a * 800);
    }
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 3, 1);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      a != 2 ? a * 0xe60 + mUnk_b5d8[a]->mCharsVram->mBlock->mStart
                             : mUnk_b5d8[a]->mCharsVram->mBlock->mStart + 0x14a0,
                      mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_0210153c(u32 a, u16 *b) {
    SetTextBuffer(&mUnk_61b8, 19, 2, mUnk_1238 + 0xda0 + a * 0x130);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 4, 1);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      ((a * 0x26 + 0x40) << 5) + mUnk_b5e4[a]->mCharsVram->mBlock->mStart, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_021013d0(u32 a) {
    SetTextBuffer(&mUnk_61b8, 10, 2, mUnk_1238 + 0xda0);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 17, a));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      mUnk_b5f8->mCharsVram->mBlock->mStart + 0x600, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_02101260() {
    SetTextBuffer(&mUnk_61b8, 8, 4, mUnk_1238 + 0xda0);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 17, 0x00d5002b));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      mUnk_b5fc->mCharsVram->mBlock->mStart + 0x900, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_02100f94() {
    SetTextBuffer(&mUnk_61b8, 14, 2, mUnk_1238 + 0xda0);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 17, 0x00d50026));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels, mUnk_b624->mCharsVram->mBlock->mStart,
                      mUnk_61b8.mPixelsSize);
    gMessageTextMgr->mNumber1 = mUnk_bd90;
    SetTextBuffer(&mUnk_61b8, 7, 2, mUnk_1238 + 0xe80);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    if (mUnk_bd90 < 100) {
        SetTextColors(&mUnk_61b8, 11, 14, 0);
    } else {
        SetTextColors(&mUnk_61b8, 12, 13, 0);
    }
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 17, 0x00d50027));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      mUnk_b624->mCharsVram->mBlock->mStart + 0x380, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_02100cc0() {
    SetTextBuffer(&mUnk_61b8, 5, 2, mUnk_1238 + 0xda0);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 17, 0x00d50045));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      mUnk_b540.mUnk_48[func_0208eac8(&mUnk_b540, 0x23)]->mUnk_0c24.mCharsVram->mBlock->mStart + 0x380,
                      mUnk_61b8.mPixelsSize);
    SetTextBuffer(&mUnk_61b8, 5, 2, mUnk_1238 + 0xdf0);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 3, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 17, 0x00d50046));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mUnk_61b8.mPixels,
                      mUnk_b540.mUnk_48[func_0208eac8(&mUnk_b540, 0x24)]->mUnk_0c24.mCharsVram->mBlock->mStart + 0x380,
                      mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_02100b00(u16 *b) {
    vu16 z;
    u16 d[2];
    s32 i;
    if (mUnk_bc34 != 0) {
        SetTextBuffer(&mUnk_61b8, 20, 2, mUnk_1238 + 0xda0);
        SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
        SetTextColors(&mUnk_61b8, 5, 6, 0);
        mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mUnk_61b8, 3, 0);
        ClearTextBuffer(&mUnk_61b8);
        z = 0;
        MIi_CpuClear16(z, d, 4);
        for (i = 0; i < 12; i++) {
            d[0] = b[i];
            if (i < 4) {
                mUnk_61b8.mPenX = i * 11 + 3;
            } else if (i < 8) {
                mUnk_61b8.mPenX = i * 11 + 12;
            } else {
                mUnk_61b8.mPenX = i * 11 + 21;
            }
            PrintText(&mUnk_61b8, &d[0]);
        }
        DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
        QueueCallFourArgs(gCallQueue, 150, (s32) GXS_LoadOBJ, (s32) mUnk_61b8.mPixels,
                          mUnk_bc34->mUnk_1c->mCharsVram->mBlock->mStart + 0x900, mUnk_61b8.mPixelsSize);
    }
}

void ModeCommu::func_ov013_021009ac(u16 *a) {
    u32 *q;
    SetTextBuffer(&mUnk_61b8, 24, 8, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 1, 2, 3);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 2, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, a);
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    q = mUnk_61b8.mPixels;
    LoadBG1Char(q, GetBlockOffset(GetBgCharsBlock(&mUnk_b41c)) + 0xe0, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_02100858(u16 *b) {
    u32 *q;
    SetTextBuffer(&mUnk_61b8, 22, 10, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 1, 2, 3);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 2, 4);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    q = mUnk_61b8.mPixels;
    LoadBG1Char(q, GetBlockOffset(GetBgCharsBlock(&mUnk_b41c)) + 0xc0, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_02100648(s32 b) {
    u32 *q;
    SetTextBuffer(&mUnk_61b8, 28, 6, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 5, 6, 1);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 8, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    gMessageTextMgr->mText1 = mUnk_bc58->mUnk_18;
    gMessageTextMgr->mText2 = BuildPeerIdText(GetReadyPeerId(b));
    PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd5003a));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    q = mUnk_61b8.mPixels;
    LoadBG1Char(q, GetBlockOffset(GetBgCharsBlock(&mUnk_b41c)) + 0x40, mUnk_61b8.mPixelsSize);
    SetTextBuffer(&mUnk_61b8, 24, 2, mUnk_1238);
    SetTextStart(&mUnk_61b8, 0, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    SetTextColors(&mUnk_61b8, 1, 2, 3);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd5003d));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    q = mUnk_61b8.mPixels;
    LoadBG1Char(q, GetBlockOffset(GetBgCharsBlock(&mUnk_b41c)) + 0x15e0, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_021004f0(u16 *b) {
    u32 *q;
    SetTextBuffer(&mUnk_61b8, 12, 2, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 14, 10);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 2, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, b);
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    q = mUnk_61b8.mPixels;
    LoadBG2Char(q, GetBlockOffset(GetBgCharsBlock(&mUnk_b444)) + 0x600, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_02100398(u16 *a) {
    u32 *q;
    SetTextBuffer(&mUnk_61b8, 25, 4, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 2, 3, 1);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 2, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, a);
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    q = mUnk_61b8.mPixels;
    LoadBG2Char(q, GetBlockOffset(GetBgCharsBlock(&mUnk_b444)) + 0x900, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_021000f4(s32 b) {
    s32 n;
    if (b >= 0 && b < DELIVERY_MISSION_COUNT) {
        n = b + DELIVERY_MISSION_FIRST_ID;
        SetTextBuffer(&mUnk_61b8, 23, 2, mUnk_1238);
        SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
        SetTextColors(&mUnk_61b8, 2, 3, 0);
        mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mUnk_61b8, 0, 0);
        SetTextSpacing(&mUnk_61b8, 0, 2);
        ClearTextBuffer(&mUnk_61b8);
        PrintText(&mUnk_61b8, GetDeliveryMissionTitle(gGameData, n));
        DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
        LoadBG0CharSub(mUnk_61b8.mPixels, 32, mUnk_61b8.mPixelsSize);
        SetTextBuffer(&mUnk_61b8, 15, 2, mUnk_1238);
        SetTextColors(&mUnk_61b8, 2, 4, 0);
        ClearTextBuffer(&mUnk_61b8);
        PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 5, GetDeliveryMissionPlaceId(gGameData, n)));
        DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
        LoadBG0CharSub(mUnk_61b8.mPixels, 0x5e0, mUnk_61b8.mPixelsSize);
        SetTextBuffer(&mUnk_61b8, 15, 2, mUnk_1238);
        SetTextColors(&mUnk_61b8, 2, 4, 0);
        ClearTextBuffer(&mUnk_61b8);
        PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd50003));
        mUnk_61b8.mPenX = 40;
        PrintText(&mUnk_61b8, GetDeliveryMissionClient(gGameData, n));
        DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
        LoadBG0CharSub(mUnk_61b8.mPixels, 0x9a0, mUnk_61b8.mPixelsSize);
        SetTextBuffer(&mUnk_61b8, 26, 10, mUnk_1238);
        SetTextColors(&mUnk_61b8, 1, 5, 0);
        ClearTextBuffer(&mUnk_61b8);
        PrintText(&mUnk_61b8, GetDeliveryMissionText(gGameData, n));
        DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
        LoadBG0CharSub(mUnk_61b8.mPixels, 0xd60, mUnk_61b8.mPixelsSize);
    }
}

void ModeCommu::func_ov013_020fff18(s32 b, s32 c) {
    SetTextBuffer(&mUnk_61b8, 26, 3, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 4);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, data_ov013_021075d0[b].mUnk_00));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    LoadBG0CharSub(mUnk_61b8.mPixels, 32, mUnk_61b8.mPixelsSize);
    gMessageTextMgr->mNumber1 = c;
    SetTextBuffer(&mUnk_61b8, 26, 16, mUnk_1238);
    SetTextColors(&mUnk_61b8, 3, 4, 0);
    SetTextStart(&mUnk_61b8, 0, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, data_ov013_021075d0[b].mUnk_04));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    LoadBG0CharSub(mUnk_61b8.mPixels, 0x9e0, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_020ffc40(s32 b) {
    SetTextBuffer(&mUnk_61b8, 26, 3, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 4);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd5003f));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    LoadBG0CharSub(mUnk_61b8.mPixels, 32, mUnk_61b8.mPixelsSize);
    SetTextBuffer(&mUnk_61b8, 28, 6, mUnk_1238);
    SetTextStart(&mUnk_61b8, 0, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    SetTextColors(&mUnk_61b8, 3, 4, 0);
    ClearTextBuffer(&mUnk_61b8);
    gMessageTextMgr->mText1 = mUnk_bc58->mUnk_18;
    gMessageTextMgr->mText2 = BuildPeerIdText(GetReadyPeerId(b));
    PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd50040));
    mUnk_61b8.mPenX = 100;
    PrintText(&mUnk_61b8, mUnk_bc58->mUnk_18);
    PrintTextNewline(&mUnk_61b8);
    PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd5004c));
    mUnk_61b8.mPenX = 100;
    PrintText(&mUnk_61b8, BuildPeerIdText(GetReadyPeerId(b)));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    LoadBG0CharSub(mUnk_61b8.mPixels, 0x9e0, mUnk_61b8.mPixelsSize);
    SetTextBuffer(&mUnk_61b8, 28, 4, mUnk_1238);
    SetTextStart(&mUnk_61b8, 0, 0);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintText(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd50041));
    mUnk_61b8.mPenX = 100;
    PrintText(&mUnk_61b8, (u16 *) &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]] + 1);
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    LoadBG0CharSub(mUnk_61b8.mPixels, 0x1ee0, mUnk_61b8.mPixelsSize);
}

void ModeCommu::func_ov013_020ffaec() {
    SetTextBuffer(&mUnk_61b8, 26, 3, mUnk_1238);
    SetTextFont(&mUnk_61b8, LoadCommuFont()->mFont);
    SetTextColors(&mUnk_61b8, 1, 2, 0);
    mUnk_61b8.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mUnk_61b8, 0, 4);
    SetTextSpacing(&mUnk_61b8, 0, 0);
    ClearTextBuffer(&mUnk_61b8);
    PrintTextCentered(&mUnk_61b8, GetKindText(gMessageTextMgr, 0x11, 0xd5004e));
    DC_FlushRange(mUnk_61b8.mPixels, mUnk_61b8.mPixelsSize);
    LoadBG0CharSub(mUnk_61b8.mPixels, 32, mUnk_61b8.mPixelsSize);
}

s32 ModeCommu::func_ov013_020ffa98(s32 b, s32 c) {
    s32 r = -1;
    s32 i;
    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
        for (i = 0; i < 3; i++) {
            if (mUnk_b5d8[i] != 0 && IsPointInTouchArea(mUnk_b5d8[i], b, c)) {
                r = i;
            }
        }
    }
    return r;
}

s32 ModeCommu::func_ov013_020ffa38(s32 b, s32 c) {
    s32 r = -1;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            if (IsPointInTouchArea(mUnk_b5e4[(mUnk_bd7c + i) % 5], b, c)) {
                r = i;
            }
        }
    }
    return r;
}

BOOL ModeCommu::func_ov013_020ff9e4(s32 a, s32 b) {
    if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
        if (IsPointInTouchArea(mUnk_b600, a, b)) {
            return TRUE;
        }
    }
    if (GetPressedKeys(&gInputMgr->mInput) & 2) {
        return TRUE;
    }
    return FALSE;
}

void ModeCommu::func_ov013_020ff940() {
    switch (mUnk_bd68) {
        case 1:
            mUnk_bd64 -= 10;
            if (mUnk_bd64 < 0) {
                mUnk_bd64 += 0x200;
            }
            if (mUnk_bd64 <= 0x100) {
                mUnk_bd64 = 0x100;
                mUnk_bd68 = 0;
            }
            mUnk_bd64 &= 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x60, 0, mUnk_bd64);
            break;
        case 2:
            mUnk_bd64 -= 10;
            if (mUnk_bd64 <= 0) {
                mUnk_bd64 = 0;
                mUnk_bd68 = 0;
            }
            mUnk_bd64 &= 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x60, 0, mUnk_bd64);
            break;
    }
}

void ModeCommu::func_ov013_020ff89c() {
    switch (mUnk_bd69) {
        case 1:
            mUnk_bd66 = (mUnk_bd66 - 32) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x7f, mUnk_bd66, 0);
            QueueCallTwoArgs(gCallQueue, 0x80, mUnk_bd66, 0);
            if (mUnk_bd66 == 0x100) {
                mUnk_bd69 = 0;
            }
            break;
        case 2:
            mUnk_bd66 = (mUnk_bd66 - 32) & 0x1ff;
            QueueCallTwoArgs(gCallQueue, 0x7f, mUnk_bd66, 0);
            QueueCallTwoArgs(gCallQueue, 0x80, mUnk_bd66, 0);
            if (mUnk_bd66 == 0) {
                mUnk_bd69 = 0;
            }
            break;
    }
    func_ov013_020fa758();
}

void ModeCommu::func_ov013_020ff848() {
    s32 b = mUnk_bd6b;
    s32 c = mUnk_bd6a;
    if (c > b) {
        mUnk_bd6a = c - 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mUnk_bd6a, 16 - mUnk_bd6a);
    } else if (c < b) {
        mUnk_bd6a = c + 1;
        G2x_SetBlendAlpha_(&reg_G2S_DB_BLDCNT, 4, 8, mUnk_bd6a, 16 - mUnk_bd6a);
    }
}

FactoryBase *ModeCommu::func_ov013_020ff10c(s32 b, s32 c) {
    s32 i;
    switch (mUnk_bd6e) {
        case 0:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    gModeMgr->mSleepEnabled = 0;
                    gModeMgr->mResetEnabled = 0;
                    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
                    mUnk_bd6b = 0;
                    if (mUnk_bd90 != 0) {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_02102278();
                        for (i = 0; i < 2; i++) {
                            s32 k = i * 56;
                            func_0208e140(mUnk_b5d8[i], 0x80, (s16) (k - 52));
                            func_0208e468(mUnk_b5d8[i], 0x80, k + 60, z, 8);
                            func_0208e020(mUnk_b5d8[i], y);
                        }
                    } else {
                        s32 z = 0;
                        s32 y = 0;
                        func_ov013_021023dc();
                        for (i = 0; i < 2; i++) {
                            if (mUnk_b5d8[i] != 0) {
                                s32 k = i * 56;
                                func_0208e140(mUnk_b5d8[i], 0x80, (s16) (k - 52));
                                func_0208e468(mUnk_b5d8[i], 0x80, k + 60, z, 8);
                                func_0208e020(mUnk_b5d8[i], y);
                            }
                        }
                    }
                    if (mUnk_bda1 == 0) {
                        func_0208df34(mUnk_b5d8[0], 1);
                    }
                    func_ov013_02101878(0x00d50015);
                    func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50004));
                    mUnk_bd6e = 1;
                }
            }
            break;
        case 1:
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                }
            }
            if (i == 3) {
                mUnk_bd6e = 4;
                mUnk_bd60 = 0;
            }
            break;
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            }
            if (mUnk_bda2 == 0) {
                if (IsStampUndated(gGameData)) {
                    if (IsStampStateSet(gGameData) == 0) {
                        if ((GetHeldKeys(&gInputMgr->mInput) & 0x520) == 0x520) {
                            SetPasswordUnlocked(gGameData, 1);
                            mUnk_bda2 = 1;
                            mUnk_009c.Play(0x86);
                            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50028));
                            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                            func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d50053));
                            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
                            mUnk_bd6e = 5;
                        }
                    }
                }
            }
            mUnk_bd5c = func_ov013_020ffa98(b, c);
            if (mUnk_bd5c != -1) {
                if (mUnk_bd5c == 0 && mUnk_bda1 == 0) {
                    if (mUnk_bd60 == 0) {
                        func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50047));
                        mUnk_008c.Play(0x20);
                        mUnk_bd60 = 90;
                    }
                } else {
                    func_0208df44(mUnk_b5d8[mUnk_bd5c], 0, 2, 2, 0, 0);
                    mUnk_bd6e = 8;
                    mUnk_008c.Play(29);
                    if (mUnk_bd5c == 1) {
                        mUnk_b678.func_ov013_02106840(10);
                        mUnk_bd6b = 16;
                    } else if (mUnk_bd5c == 2) {
                        mUnk_b678.func_ov013_02106840(10);
                        mUnk_bd6b = 16;
                    }
                }
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            }
            break;
        case 8:
            if (mUnk_b5d8[mUnk_bd5c]->mPressTimer == 0) {
                s32 z = 0;
                if (mUnk_bd90 != 0) {
                    for (i = 0; i < 2; i++) {
                        if (mUnk_b5d8[i] != 0) {
                            func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        if (mUnk_b5d8[i] != 0) {
                            func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, z, 8);
                        }
                    }
                }
                mUnk_bd6e = 9;
            }
            break;
        case 9: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18();
                if (mUnk_bd90 != 0) {
                    switch (mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(1);
                            break;
                        case 1:
                            func_ov013_020fafb4(11);
                            break;
                    }
                } else {
                    switch (mUnk_bd5c) {
                        case 0:
                            func_ov013_020fafb4(1);
                            break;
                        case 1:
                            func_ov013_020fafb4(16);
                            break;
                    }
                }
            }
            break;
        }
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                StartMainFadeToBlack(this, 60);
                StartSubFadeToBlack(this, 60);
                StopCurrentSoundSeq(60);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    return gFactoryModeTitle;
                }
            }
            break;
        case 5:
            if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                mUnk_bd6e = 12;
            }
            break;
        case 12:
            gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
            mUnk_627c = SetupMessageWindow(7);
            SetupMessageWindowBg(mUnk_627c, 2);
            StartMessageTextById(mUnk_627c, 0x012e0016);
            mUnk_bd6e = 13;
            mUnk_bd9c = 0;
            mUnk_bda0 = 0;
            break;
        case 13: {
            s32 s;
            if (mUnk_bda0 != 0) {
                s = AdvanceSaveRequests(gSaveFileMgr);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                mUnk_bd98 = (GameData *) ::operator new(0x260c);
                BuildCommonData(gGameData, mUnk_bd98);
                s = WriteSaveFile(gSaveFileMgr, mUnk_bd98, 0x260c, 0, 0);
                mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        }
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case 0:
                    mUnk_627c->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
                    if (IsMessageWindowAdded(gMessageWindowMgr, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    mUnk_bd6e = 15;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 15:
            func_ov013_02102fd0(0x00d50054);
            mUnk_bd6e = 16;
            break;
        case 16:
            if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                mUnk_008c.Play(0x20);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                for (i = 0; i < 2; i++) {
                    if (mUnk_b5d8[i] != 0) {
                        func_0208e468(mUnk_b5d8[i], 0x80, i * 56 + 172, 0, 8);
                    }
                }
                mUnk_bd6e = 17;
            }
            break;
        case 17: {
            s32 t = 1;
            for (i = 0; i < 3; i++) {
                CursorObjBase *p = mUnk_b5d8[i];
                if (p != 0) {
                    if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                        break;
                    }
                    func_0208e020(p, t);
                }
            }
            if (i == 3) {
                func_ov013_02101b18();
                func_ov013_020fafb4(0);
            }
            break;
        }
    }
    UpdateMessageWindows(&mUnk_6210);
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020feab8(s32 b, s32 c) {
    s32 d = 1;
    if (mUnk_b5b0 != 0) {
        func_0208e6f4(mUnk_b5b0);
    }
    switch (mUnk_bd6e) {
        case 0: {
            s32 i;
            s32 e = 0;
            s32 f = -0x56;
            s32 g = 0;
            if (mUnk_b5b0 == 0) {
                mUnk_b5b0 = new UnkStruct_0208e818;
                func_0208e818(mUnk_b5b0, "mainmenu/icon_haishin.dat");
                SetObjPosition(&mUnk_b5b0->mUnk_0e00, 24, -0x20);
                SetObjParked(&mUnk_b5b0->mUnk_0e00, 0);
                func_0208e6e0(mUnk_b5b0, 22, 21);
            }
            func_ov013_02102c84(1);
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50005));
            if (mUnk_bd30 == 0) {
                mUnk_bd30 = (u16 **) AllocBlock(0x1c);
            }
            mUnk_bd78 = 0;
            for (i = 0; i < DELIVERY_MISSION_COUNT; i++) {
                s32 h = i + DELIVERY_MISSION_FIRST_ID;
                if (IsDeliveryMissionUnlocked(gGameData, h)) {
                    mUnk_bd30[mUnk_bd78] = GetDeliveryMissionTitle(gGameData, h);
                    mUnk_bd34[mUnk_bd78] = i;
                    mUnk_bd78 += 1;
                }
            }
            func_ov013_020fabac(mUnk_bd78, mUnk_bd30);
            for (i = 0; i < 5; i++) {
                if (IsDeliveryMissionNew(gGameData, mUnk_bd34[i] + DELIVERY_MISSION_FIRST_ID)) {
                    SetObjParked(mUnk_b604[i], e);
                } else {
                    SetObjParked(mUnk_b604[i], 1);
                }
                func_0208e448(mUnk_b5e4[i], mUnk_b604[i], f, g);
                if (!func_02019824(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]])) {
                    func_0208df34(mUnk_b5e4[i], 1);
                }
            }
            mUnk_bd6e = 1;
            break;
        }
        case 1: {
            s32 i;
            for (i = 0; i < 4; i++) {
                CursorObjBase *p = mUnk_b5e4[i];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = 0;
                }
            }
            if (d == 1) {
                mUnk_bd6e = 4;
            }
            break;
        }
        case 3: {
            UnkStruct_0208e818 *p;
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
                mUnk_bd60 = 0;
                mUnk_b5b0->mUnk_0e4c = 4;
                p = mUnk_b5b0;
                p->mUnk_0e50 = 8;
                p->mUnk_0e52 = 0;
                mUnk_bd69 = 1;
            }
            break;
        }
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            }
            func_ov013_020fa848(b, c, mUnk_bd30);
            if (mUnk_bd5c != -1) {
                if (func_02019824(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]])) {
                    UnkStruct_0208e818 *p;
                    s32 r = (mUnk_bd7c + mUnk_bd5c) % 5;
                    func_0208df44(mUnk_b5e4[r], 0, 2, 2, 0, 0);
                    mUnk_008c.Play(0x23);
                    func_ov013_021000f4(mUnk_bd34[mUnk_bd7c + mUnk_bd5c]);
                    func_ov013_020fa788(mUnk_bd34[mUnk_bd7c + mUnk_bd5c]);
                    mUnk_b5b0->mUnk_0e4c = 3;
                    p = mUnk_b5b0;
                    p->mUnk_0e50 = 8;
                    p->mUnk_0e52 = 0;
                    mUnk_bd69 = 2;
                    mUnk_bd6e = 8;
                } else if (mUnk_bd60 == 0) {
                    func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50048));
                    mUnk_008c.Play(0x20);
                    mUnk_bd60 = 90;
                }
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            }
            break;
        case 8: {
            s32 r = (mUnk_bd7c + mUnk_bd5c) % 5;
            if (mUnk_b5e4[r]->mPressTimer == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000c));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 9;
            }
            break;
        }
        case 9:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    StopCurrentSoundSeq(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                s32 i;
                s32 h = 4;
                s32 z = 0;
                if (mUnk_bd78 < 5) {
                    h = mUnk_bd78;
                }
                for (i = 0; i < h; i++) {
                    s32 v = GetObjX(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], v, i * 28 + 156, z, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 11;
            }
            break;
        case 11: {
            s32 i = 0;
            s32 h = mUnk_bd7c;
            s32 z = 0;
            for (; i < 4; i++) {
                CursorObjBase *p = mUnk_b5e4[(h + i) % 5];
                if (p->mUnk_7c != 0 || p->mUnk_7b != 0) {
                    d = z;
                }
            }
            if (d == 1) {
                for (i = 0; i < 5; i++) {
                    func_0208e448(mUnk_b5e4[i], 0, 0, 0);
                    func_0208e020(mUnk_b5e4[i], 1);
                    SetObjParked(mUnk_b604[i], 1);
                }
                func_ov013_02101adc();
                func_ov013_020fa788(-1);
                if (mUnk_bd30 != 0) {
                    FreeBlock(mUnk_bd30);
                    mUnk_bd30 = 0;
                }
                if (mUnk_b5b0 != 0) {
                    delete mUnk_b5b0;
                    mUnk_b5b0 = 0;
                }
                func_ov013_020fafb4(0);
            }
            break;
        }
        case 21:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    SetupGameForMission(gModeMgr, mUnk_bd34[mUnk_bd7c + mUnk_bd5c] + DELIVERY_MISSION_FIRST_ID);
                    return gFactoryModeField;
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fe7e4(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 1;
            break;
        case 1:
            if (StartBeaconDownload(mUnk_bc48, func_ov013_02106f20, (u32) mUnk_bc44) == 0) {
                func_ov013_020faf98(0);
                StopBeaconDownload();
            } else {
                mUnk_009c.Play(0x85);
                func_ov013_02100398(GetKindText(gMessageTextMgr, 0x11, 0xd50006));
                func_ov013_02101878(0xd50016);
                SetObjPosition(mUnk_b618, 0xf0, 0xb4);
                mUnk_b618->mUnk_4c = COMMU_ANTENNA_BEACON;
                mUnk_b618->func_ov013_02106eb8(1);
                mUnk_b678.func_ov013_02106840(4);
                mUnk_bd6e = 4;
            }
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            } else if (mUnk_bd60 == 0) {
                if (mUnk_bc3c == 2 || mUnk_bc3c == 4) {
                    if (GetBeaconInfoChunk()) {
                        func_ov013_02100398(GetKindText(gMessageTextMgr, 0x11, 0xd50007));
                        mUnk_b678.func_ov013_02106840(5);
                        mUnk_b688.func_ov013_02105e08(0);
                        mUnk_bd60 = 60;
                        mUnk_009c.Play(0x86);
                    }
                } else if (mUnk_bc3c == 5) {
                    func_ov013_020faf98(0);
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.Stop(0);
                    StopBeaconDownload();
                }
            } else if ((s8) mUnk_b678.mUnk_04[0]->mUnk_2e8 == 5 && (s8) mUnk_b678.mUnk_04[1]->mUnk_2e8 == 5) {
                mUnk_bd60--;
                if (mUnk_bd60 == 0) {
                    func_ov013_020fafb4(3);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(GetKindText(gMessageTextMgr, 0x11, 0xd5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    StopCurrentSoundSeq(60);
                    mUnk_009c.Stop(0);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    StopBeaconDownload();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fe45c(s32 b, s32 c) {
    Unk02108400C *p = GetBeaconInfoChunk();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac(p->mUnk_2c);
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(0x00d50018, 0x80, 0x68, 0);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                if (p != 0) {
                    func_ov013_021009ac(p->mUnk_2c);
                }
                func_0208e020(mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                if (IsPointInTouchArea(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_008c.Play(29);
                    mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mPressTimer == 0) {
                func_0208e020(mUnk_b5f8, 1);
                if (IsDeliveryMissionUnlocked(gGameData, func_ov013_020fa55c(p->mUnk_04) + DELIVERY_MISSION_FIRST_ID)) {
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d50013));
                    func_ov013_020fade4(1, 24, 49, 232, 134);
                    mUnk_bd6e = 6;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 1) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    StopCurrentSoundSeq(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    StopBeaconDownload();
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(mUnk_b5f8, 1);
                func_ov013_020fafb4(4);
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(mUnk_b5f8, 1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    StopCurrentSoundSeq(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    StopBeaconDownload();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fe158(s32 b, s32 c) {
    if (mUnk_bc40 != 0) {
        mUnk_bc40 -= 1;
    }
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bc40 = 0x1c20;
            mUnk_bd6e = 4;
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50009));
            mUnk_b688.func_ov013_02105de4(1);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd70 = 0;
            mUnk_bd60 = 15;
            mUnk_009c.Play(0x87);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            } else {
                s32 n = GetReceivedChunkCount() * 7 / GetDownloadChunkCount();
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                } else if (mUnk_bd70 < n) {
                    mUnk_bd70 += 1;
                    mUnk_bd60 = 15;
                    mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                }
                if (mUnk_bd70 == 7 && mUnk_bc3c == 4) {
                    SignedArchive s;
                    mUnk_bc4c = GetDownloadSize();
                    mUnk_b618->func_ov013_02106eb8(0);
                    SetSignedArchive(&s, mUnk_bc48, mUnk_bc4c);
                    if (VerifySignedArchive(&s) && IsDownloadChecksumOk()) {
                        func_ov013_020fa500((Unk020fa500B *) GetArchiveEntryData(&s, 0));
                        StopBeaconDownload();
                        func_ov013_020fafb4(7);
                    } else {
                        mUnk_009c.Stop(0);
                        StopBeaconDownload();
                        func_ov013_020faf98(1);
                    }
                } else if (mUnk_bc3c == 5 || mUnk_bc40 == 0) {
                    func_ov013_020faf98(0);
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.Stop(0);
                    StopBeaconDownload();
                } else if (n < 7 && GetBeaconLinkLevel() <= 1) {
                    func_ov013_020fafb4(8);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    mUnk_009c.Stop(0);
                    StopCurrentSoundSeq(60);
                    mUnk_bd6e = 21;
                    mUnk_b618->func_ov013_02106eb8(0);
                    StopBeaconDownload();
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fdcec(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0: {
            SignedArchive s;
            DataFile t;
            mUnk_bc50 = ReadCartridgeData(mUnk_bc48, 0);
            if (mUnk_bc50 == 0) {
                func_ov013_020faf98(0);
                break;
            }
            SetSignedArchive(&s, mUnk_bc48, mUnk_bc4c);
            if (VerifySignedArchive(&s)) {
                ArchiveEntry *p = (ArchiveEntry *) GetArchiveEntryData(&s, 0);
                u8 *q = GetArchiveEntryData(&s, 0) + p->mDataFileOffset;
                s32 r = p->mDataFileSize;
                u16 *u;
                s32 i;
                ClearDataFile(&t);
                LoadDataFileData(&t, q, r);
                mUnk_bd54 = IsDeliveryMissionUnlocked(
                    gGameData, func_ov013_020fa55c(FindDataFileEntry(&t, "scenariolist")) + DELIVERY_MISSION_FIRST_ID);
                u = GetArchiveText(&s);
                for (i = 0;; i++) {
                    mUnk_bc66[i] = u[i];
                    if (mUnk_bc66[i] == 0) {
                        break;
                    }
                }
            } else {
                func_ov013_020faf98(0);
                break;
            }
            mUnk_b678.func_ov013_02106840(5);
            mUnk_b688.func_ov013_02105e08(0);
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac(mUnk_bc66);
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50008));
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02101ff8(0x00d50018, 0x80, 0x68, 0);
            mUnk_bd6e = 1;
            break;
        }
        case 1:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    gModeMgr->mSleepEnabled = 0;
                    gModeMgr->mResetEnabled = 0;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(mUnk_bc66);
                func_0208e020(mUnk_b5f8, 0);
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                if (IsPointInTouchArea(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_008c.Play(29);
                    mUnk_bd6e = 5;
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mPressTimer == 0) {
                func_0208e020(mUnk_b5f8, 1);
                if (mUnk_bd54 != 0) {
                    func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d50013));
                    func_ov013_020fade4(1, 24, 49, 232, 134);
                    mUnk_bd6e = 6;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 6:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 1) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    StopCurrentSoundSeq(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 9;
                }
            }
            break;
        case 9:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 9;
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
                func_0208e020(mUnk_b5f8, 1);
                if (ReadCartridgeData(mUnk_bc48, 0)) {
                    func_ov013_020fafb4(6);
                } else {
                    func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                func_0208e020(mUnk_b5f8, 1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    StopCurrentSoundSeq(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fdb10(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50009));
            mUnk_b688.func_ov013_02105de4(1);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd70 = 0;
            mUnk_bd60 = 15;
            mUnk_009c.Play(0x87);
            break;
        case 3:
            if (func_0208e8e8(&mUnk_b540) == 0) {
                func_ov013_020faeac();
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c) == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                    if (mUnk_bd60 == 0) {
                        mUnk_bd60 = 15;
                        mUnk_bd70 += 1;
                        mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                    }
                }
                if (mUnk_bc50 == 0) {
                    func_ov013_020faf98(0);
                } else if (mUnk_bd70 == 7) {
                    func_ov013_020fafb4(7);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000e));
                func_ov013_020fade4(1, 24, 49, 232, 134);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            if (func_ov013_020fac8c()) {
                if (mUnk_bd80 == 0) {
                    StartMainFadeToBlack(this, 60);
                    StartSubFadeToBlack(this, 60);
                    StopCurrentSoundSeq(60);
                    mUnk_bd6e = 21;
                } else {
                    mUnk_bd6e = 3;
                }
            }
            break;
        case 21:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return 0;
}

static inline void SetDeliverySaveWindow0Planes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WININ & ~0x3f) | planes;
    if (useEffect) {
        value |= 0x20;
    }
    reg_G2_WININ = value;
}

FactoryBase *ModeCommu::func_ov013_020fd7b0(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_008c.Play(0x88);
            mUnk_b678.func_ov013_02106840(8);
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b688.mUnk_00.func_ov013_02105d88(1, 0);
            func_ov013_02101878(0x00d50017);
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d5000b));
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            SetDeliverySaveWindow0Planes(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_bd60 = 120;
            mUnk_bd6e = 12;
            break;
        case 12:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            } else {
                gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
                mUnk_627c = SetupMessageWindow(7);
                SetupMessageWindowBg(mUnk_627c, 2);
                StartMessageTextById(mUnk_627c, 0x012e0016);
                mUnk_bd6e = 13;
                mUnk_bd9c = 0;
                mUnk_bda0 = 0;
            }
            break;
        case 13: {
            s32 s;
            if (mUnk_bda0 != 0) {
                s = AdvanceSaveRequests(gSaveFileMgr);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                SignedArchive t;
                SetSignedArchive(&t, mUnk_bc48, mUnk_bc4c);
                if (mUnk_bd9c != CountArchiveEntries(&t)) {
                    GameData *g = gGameData;
                    SaveFileMgr *h;
                    RegisterDeliveryMission(g, (DeliveryMissionFile *) GetArchiveEntryData(&t, mUnk_bd9c));
                    h = gSaveFileMgr;
                    s = WriteSaveFileByName(h, GetArchiveEntryData(&t, mUnk_bd9c), GetArchiveEntrySize(&t, mUnk_bd9c),
                                            GetArchiveEntryName(&t, mUnk_bd9c));
                    mUnk_bd9c += 1;
                } else {
                    mUnk_bd98 = (GameData *) ::operator new(0x260c);
                    BuildCommonData(gGameData, mUnk_bd98);
                    s = WriteSaveFile(gSaveFileMgr, mUnk_bd98, 0x260c, 0, 0);
                    mUnk_bd6e = 14;
                }
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        }
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case 0:
                    mUnk_627c->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
                    if (IsMessageWindowAdded(gMessageWindowMgr, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    gMessageTextMgr->mText1 = mUnk_bc66;
                    func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000d));
                    func_ov013_020fade4(0, 24, 49, 232, 134);
                    mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
            mUnk_627c = SetupMessageWindow(7);
            SetupMessageWindowBg(mUnk_627c, 2);
            StartMessageTextById(mUnk_627c, 0x012e001e);
            mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    UpdateMessageWindows(&mUnk_6210);
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fd61c(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd62 = 0x1c20;
            mUnk_bd6e = 4;
            func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
            func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000f));
            func_ov013_020fade4(0, 24, 49, 232, 134);
            SetObjPosition(mUnk_b61c, 200, 104);
            mUnk_b61c->func_ov013_02106eb8(1);
            break;
        case 4:
            if (GetReceivedChunkCount() * 7 / GetDownloadChunkCount() == 7 || GetBeaconLinkLevel() > 1) {
                func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d50010));
                mUnk_bd60 = 60;
                mUnk_bd6e = 10;
            } else {
                mUnk_bd62 -= 1;
                if (mUnk_bd62 == 0) {
                    mUnk_b61c->func_ov013_02106eb8(0);
                    func_ov013_020faeac();
                    mUnk_b618->func_ov013_02106eb8(0);
                    mUnk_009c.Stop(0);
                    StopBeaconDownload();
                    func_ov013_020faf98(0);
                }
            }
            break;
        case 10:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            mUnk_b61c->func_ov013_02106eb8(0);
            func_ov013_020faeac();
            func_ov013_020fafb4(mUnk_bd6d);
            mUnk_bd6e = 4;
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fd4c4(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd6e = 4;
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b678.func_ov013_02106840(9);
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, data_ov013_021071cc[mUnk_bd74]));
            func_ov013_02101878(0x00d50016);
            mUnk_bd60 = 60;
            break;
        case 4:
            if (mUnk_bd60 != 0) {
                mUnk_bd60 -= 1;
                break;
            }
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_008c.Play(0x20);
                mUnk_bd6e = 10;
            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                mUnk_008c.Play(0x20);
                mUnk_bd6e = 10;
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                StartMainFadeToBlack(this, 60);
                StartSubFadeToBlack(this, 60);
                StopCurrentSoundSeq(60);
                mUnk_bd6e = 21;
            }
            break;
        case 21:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    return gFactoryModeTitle;
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fd3dc(s32 b, s32 c) {
    switch (mUnk_bd6e) {
        case 0:
            if (IsMainScreenFadeDone(this)) {
                if (IsSubScreenFadeDone(this)) {
                    if (IsMessageWindowAdded(gMessageWindowMgr, mUnk_627c)) {
                        delete mUnk_627c;
                        mUnk_627c = 0;
                    }
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x0a00;
                    func_ov013_02102ee8("mainmenu/menu_saveblack.dat", 0, 0);
                    func_ov013_02102e28("mainmenu/menu_saveblack.dat");
                    mUnk_bd6e = 1;
                    FadeInMainScreen(this, 1);
                }
            }
            break;
        case 1:
            if (IsMainScreenFadeDone(this)) {
                gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
                mUnk_627c = SetupMessageWindow(6);
                SetupMessageWindowBg(mUnk_627c, 1);
                StartMessageTextById(mUnk_627c, 0x012e0069);
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            break;
    }
    UpdateMessageWindows(&mUnk_6210);
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fd164(s32 b, s32 c) {
    func_ov013_02101bc8();
    switch (mUnk_bd6e) {
        case 0:
            func_ov013_020fa420(0x00461028, 20);
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 30, 16, 16);
            mUnk_bc18.func_ov013_021055fc(1);
            func_ov013_02102ee8("mainmenu/menu_rnet5.dat", 128, 0);
            mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            func_ov013_02101d70();
            func_ov013_02102c84(3);
            mUnk_bd69 = 2;
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50028));
            func_ov013_020fff18(mUnk_bd94, 0);
            mUnk_bd6e = 2;
            break;
        case 2:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_bd6e = 4;
                    switch (mUnk_bd94) {
                        case 0:
                        case 1:
                            mUnk_bc18.func_ov013_021055fc(2);
                            break;
                        case 2:
                        case 3:
                            mUnk_bc18.func_ov013_021055fc(3);
                            break;
                        case 4:
                        case 5:
                            mUnk_bc18.func_ov013_021055fc(4);
                            break;
                        case 6:
                        case 7:
                            mUnk_bc18.func_ov013_021055fc(5);
                            break;
                        case 8:
                            mUnk_bc18.func_ov013_021055fc(6);
                            break;
                    }
                }
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bc18.func_ov013_021055fc(8);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.Play(0x20);
            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                mUnk_bc18.func_ov013_021055fc(8);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 9;
                mUnk_008c.Play(0x1d);
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_020fafb4(12);
            }
            break;
        case 11:
            if (mUnk_b600->mPressTimer == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_020faeec();
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fcb10(s32 b, s32 c) {
    func_ov013_02101c04();
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            func_ov013_02102ee8("mainmenu/menu_rnet6.dat", 0x80, 0);
            mUnk_bd68 = 2;
            func_ov013_02101878(0x00d50016);
            mUnk_bd69 = 2;
            func_ov013_02102964(1);
            func_ov013_020fff18(9, 0);
            if (mUnk_bd6d == 14) {
                func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50030));
                mUnk_bd6e = 1;
            } else {
                func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d5002c));
                func_ov013_02101e78();
                mUnk_bd60 = 30;
                mUnk_bd6e = 4;
            }
            break;
        case 1:
            if (mUnk_bc64 == 0) {
                mUnk_bd60 = 10;
                mUnk_bd6e = 6;
            }
            break;
        case 4:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60 -= 1;
                    break;
                }
                if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                    mUnk_bd6e = 10;
                    mUnk_008c.Play(0x20);
                } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                    if (IsPointInTouchArea(mUnk_b5fc, b, c)) {
                        func_0208df44(mUnk_b5fc, 0, 2, 1, 0, 0);
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 5;
                        mUnk_008c.Play(29);
                    }
                }
            }
            break;
        case 5:
            if (mUnk_b5fc->mPressTimer == 0) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101a54();
                    SetObjParked(mUnk_b620, 1);
                    mUnk_bd60 = 10;
                    mUnk_bd6e = 6;
                }
            }
            break;
        case 6:
            mUnk_bd60 -= 1;
            if (mUnk_bd60 == 0) {
                func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50030));
                func_ov013_02100858(GetKindText(gMessageTextMgr, 17, 0x00d5002f));
                func_ov013_02102964(2);
                func_ov013_020fff18(10, 0);
                mUnk_bd69 = 2;
                mUnk_bd6e = 7;
                mUnk_009c.Play(0x85);
                mUnk_bd60 = 0xe10;
                mUnk_bd6f = 1;
                func_ov013_020fa440();
                StartWirelessParent();
                SetObjPosition(mUnk_b618, 0, 0xe0);
                mUnk_b618->mUnk_4c = COMMU_ANTENNA_PEER;
                mUnk_b618->func_ov013_02106eb8(1);
                mUnk_bc64 = 1;
            }
            break;
        case 7:
            if (func_ov013_020ff9e4(b, c)) {
                if (mUnk_bd69 == 0) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                    mUnk_bd6e = 10;
                    mUnk_008c.Play(0x20);
                    if (mUnk_bc64 != 0) {
                        RequestWirelessEnd();
                    }
                }
            } else {
                switch (mUnk_bd6f) {
                    case 1:
                        if (CountPeers()) {
                            mUnk_bd6f = 2;
                            StartReadyReceive();
                            func_ov013_02100858(GetKindText(gMessageTextMgr, 17, 0x00d50032));
                            func_ov013_020fff18(11, 0);
                            mUnk_008c.Play(0x86);
                            mUnk_bd60 = 0x1c20;
                            mUnk_bd6f = 4;
                        } else {
                            mUnk_bd60 -= 1;
                            if (mUnk_bd60 == 0) {
                                func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50028));
                                func_ov013_02100858(GetKindText(gMessageTextMgr, 17, 0x00d50033));
                                mUnk_bd6f = 6;
                                mUnk_bd60 = 60;
                                mUnk_009c.Stop(0);
                                if (mUnk_bc64 != 0) {
                                    RequestWirelessEnd();
                                }
                            }
                        }
                        break;
                    case 4:
                        mUnk_bd60 -= 1;
                        if (mUnk_bd60 == 0 || HasConnectedPeer() == 0) {
                            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50028));
                            func_ov013_02100858(GetKindText(gMessageTextMgr, 17, 0x00d50034));
                            mUnk_bd6f = 7;
                            mUnk_bd60 = 60;
                            mUnk_009c.Stop(0);
                            if (mUnk_bc64 != 0) {
                                RequestWirelessEnd();
                            }
                        } else if (CountReadyPeers()) {
                            mUnk_008c.Play(0x39);
                            func_ov013_02100858(GetKindText(gMessageTextMgr, 17, 0x00d5004b));
                            mUnk_bd60 = 30;
                            mUnk_bd6f = 5;
                        }
                        break;
                    case 5:
                        if (HasReadyPeer()) {
                            if (mUnk_bd60 != 0) {
                                mUnk_bd60 -= 1;
                            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                                s32 r;
                                mUnk_008c.Play(29);
                                r = CountReadyPeers();
                                if (r == 1) {
                                    mUnk_bc60 = 0;
                                    DisconnectOtherPeers(GetReadyPeerId(0));
                                    mUnk_bd6e = 8;
                                } else {
                                    mUnk_bc60 = r;
                                    mUnk_bd6e = 9;
                                }
                                mUnk_bd68 = 1;
                                mUnk_bd69 = 1;
                            }
                        } else {
                            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50028));
                            func_ov013_02100858(GetKindText(gMessageTextMgr, 17, 0x00d50034));
                            mUnk_bd6f = 7;
                            mUnk_bd60 = 60;
                            mUnk_009c.Stop(0);
                            if (mUnk_bc64 != 0) {
                                RequestWirelessEnd();
                            }
                        }
                        break;
                    case 6:
                    case 7:
                        if (mUnk_bd60 != 0) {
                            mUnk_bd60 -= 1;
                        } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                            mUnk_bd68 = 1;
                            mUnk_bd69 = 1;
                            mUnk_bd6e = 10;
                            mUnk_008c.Play(0x20);
                        }
                        break;
                }
            }
            break;
        case 8: {
            vu16 d = 0;
            MIi_CpuClear16(d, mUnk_bc58, 4);
            StartTransferReceive(mUnk_bc58);
            mUnk_bd6e = 9;
            break;
        }
        case 9:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd69 == 0) {
                    if (mUnk_bc60 != 0) {
                        func_ov013_020fafb4(13);
                    } else {
                        func_ov013_020fafb4(14);
                    }
                }
            }
            break;
        case 10:
            mUnk_009c.Stop(0);
            mUnk_bd6e = 11;
            break;
        case 11:
            if (mUnk_b600->mPressTimer == 0) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101a54();
                    SetObjParked(mUnk_b620, 1);
                    func_ov013_020faeec();
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fc504(s32 b, s32 c) {
    s32 f = 1;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    vu16 z;
    u8 z2;
    u16 *e;
    CursorObjBase *o;
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bd78 = CountReadyPeers();
            if (mUnk_bd78 != 0) {
                func_ov013_021004f0(GetKindText(gMessageTextMgr, 0x11, 0xd50037));
                func_ov013_02100398(GetKindText(gMessageTextMgr, 0x11, 0xd50038));
                func_ov013_02102964(2);
                func_ov013_020fff18(12, mUnk_bd78);
                mUnk_bd69 = 2;
                if (mUnk_bd30 == 0) {
                    mUnk_bd30 = (u16 **) AllocBlock(mUnk_bd78 * 4);
                }
                if (mUnk_bd58 == 0) {
                    mUnk_bd58 = (u32 *) AllocBlock(mUnk_bd78 * 4);
                }
                for (i = 0; i < mUnk_bd78; i++) {
                    mUnk_bd58[i] = GetReadyPeerId(i);
                    e = BuildPeerIdText(mUnk_bd58[i]);
                    for (j = 0;; j++) {
                        mUnk_6280[i][j] = e[j];
                        if (mUnk_6280[i][j] == 0) {
                            break;
                        }
                    }
                    mUnk_bd30[i] = mUnk_6280[i];
                }
                func_ov013_020fabac(mUnk_bd78, mUnk_bd30);
                mUnk_bd60 = 30;
                mUnk_bd6e = 1;
            } else {
                if (mUnk_bc64 != 0) {
                    RequestWirelessEnd();
                }
                func_ov013_02102ee8("mainmenu/menu_rnet6.dat", 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (--mUnk_bd60 == 0) {
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            func_ov013_020fa848(b, c, mUnk_bd30);
            if (mUnk_bd5c != -1) {
                mUnk_bc60 = mUnk_bd7c + mUnk_bd5c;
                DisconnectOtherPeers(mUnk_bd58[mUnk_bc60]);
                func_0208df44(mUnk_b5e4[(mUnk_bd7c + mUnk_bd5c) % 5], 0, 2, 2, 0, 0);
                mUnk_bd6e = 5;
                mUnk_008c.Play(0x23);
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, f, 0, 0);
                mUnk_bd69 = f;
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            }
            break;
        case 5:
            z = 0;
            MIi_CpuClear16(z, mUnk_bc58, 4);
            StartTransferReceive(mUnk_bc58);
            mUnk_bd6e = 8;
            break;
        case 8:
            if (mUnk_b5e4[(mUnk_bd7c + mUnk_bd5c) % 5]->mPressTimer == 0) {
                n = 4;
                if (mUnk_bd78 < 5) {
                    n = mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = GetObjX(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 9;
            }
            break;
        case 9:
            i = 0;
            k = mUnk_bd7c;
            for (; i < 4; i++) {
                o = mUnk_b5e4[(k + i) % 5];
                if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                    f = 0;
                }
            }
            if (f == 1) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101adc();
                    if (mUnk_bd30 != 0) {
                        FreeBlock(mUnk_bd30);
                        mUnk_bd30 = 0;
                    }
                    if (mUnk_bd58 != 0) {
                        FreeBlock(mUnk_bd58);
                        mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(GetKindText(gMessageTextMgr, 0x11, 0xd50000));
                    func_ov013_020fafb4(14);
                }
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0) {
                if (mUnk_bc64 != 0) {
                    RequestWirelessEnd();
                }
                n = 4;
                if (mUnk_bd78 < 5) {
                    n = mUnk_bd78;
                }
                z2 = 0;
                for (i = 0; i < n; i++) {
                    j = GetObjX(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], j, i * 28 + 156, z2, 8);
                }
                func_0208e020(mUnk_b5e4[(mUnk_bd7c + 4) % 5], 1);
                mUnk_b648.func_v1(1);
                mUnk_bd6e = 11;
            }
            break;
        case 11:
            k = 0;
            for (i = 0; i < 4; i++) {
                if (mUnk_b5e4 != 0) {
                    o = mUnk_b5e4[(mUnk_bd7c + i) % 5];
                    if (o != 0) {
                        if (o->mUnk_7c != 0 || o->mUnk_7b != 0) {
                            f = k;
                        }
                    } else {
                        f = 1;
                    }
                }
            }
            if (f == 1) {
                if (mUnk_bd69 == 0) {
                    func_ov013_02101adc();
                    if (mUnk_bd30 != 0) {
                        FreeBlock(mUnk_bd30);
                        mUnk_bd30 = 0;
                    }
                    if (mUnk_bd58 != 0) {
                        FreeBlock(mUnk_bd58);
                        mUnk_bd58 = 0;
                    }
                    func_ov013_021004f0(GetKindText(gMessageTextMgr, 0x11, 0xd50000));
                    func_ov013_020faeec();
                }
            }
            break;
        case 18:
            func_ov013_02100858(GetKindText(gMessageTextMgr, 0x11, 0xd5004a));
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60--;
                } else if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, f, 0, 0);
                    mUnk_008c.Play(0x20);
                    mUnk_bd68 = f;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = f;
                    }
                    mUnk_bd6e = 11;
                } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                    mUnk_008c.Play(0x20);
                    mUnk_bd68 = f;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = f;
                    }
                    mUnk_bd6e = 11;
                }
            }
            break;
    }
    return 0;
}

static inline void SetPeerConfirmWindow1Planes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WININ & 0xffffc0ff) | (planes << 8);
    if (useEffect) {
        value |= 0x2000;
    }
    reg_G2_WININ = value;
}

static inline void SetPeerConfirmOutsidePlanes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WINOUT & ~0x3f) | planes;
    if (useEffect) {
        value |= 0x20;
    }
    reg_G2_WINOUT = value;
}

FactoryBase *ModeCommu::func_ov013_020fbebc(s32 b, s32 c) {
    s32 r;
    func_ov013_02101c38(0x80, 0x6e);
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            if (HasReadyPeer()) {
                if (IsTransferReceiveDone()) {
                    func_ov013_02102ee8("mainmenu/menu_rnet7.dat", 0x80, 0);
                    mUnk_bd68 = 2;
                    func_ov013_02100398(GetKindText(gMessageTextMgr, 0x11, 0xd5003c));
                    func_ov013_02102964(2);
                    func_ov013_020fff18(13, 0);
                    mUnk_bd69 = 2;
                    reg_G2_WIN1H = 0x10f0;
                    reg_G2_WIN1V = 0x50c0;
                    SetPeerConfirmWindow1Planes(0x1d, TRUE);
                    SetPeerConfirmOutsidePlanes(0x1f, TRUE);
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    func_ov013_02101ff8(0xd5003b, 0x80, 0x6e - mUnk_bd64, 3);
                    mUnk_bd60 = 30;
                    mUnk_bd6e = 1;
                }
            } else {
                mUnk_bd6e = 18;
            }
            break;
        case 1:
            if (mUnk_bd60 == 30) {
                func_ov013_02100648(0);
            }
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r = 0;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (--mUnk_bd60 == 0) {
                mUnk_bd6e = 4;
            }
            break;
        case 4:
            if (HasReadyPeer() == 0) {
                mUnk_bd68 = 1;
                mUnk_bd6e = 18;
            } else if (func_ov013_020ff9e4(b, c)) {
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd6e = 10;
                mUnk_008c.Play(0x20);
            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                if (IsPointInTouchArea(mUnk_b5f8, b, c)) {
                    func_0208df44(mUnk_b5f8, 0, 2, 1, 0, 0);
                    mUnk_bd6e = 5;
                    mUnk_008c.Play(0x1d);
                }
            }
            break;
        case 5:
            if (mUnk_b5f8->mPressTimer == 0) {
                mUnk_bd6e = 8;
                func_ov013_02100398(GetKindText(gMessageTextMgr, 0x11, 0xd5003e));
                reg_G2_WIN0H = 0x18e8;
                reg_G2_WIN0V = 0x548f;
                reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
                SetPeerConfirmOutsidePlanes(0x1f, TRUE);
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, -8);
                func_0208ee58(&mUnk_b540, 0x1b, 0x80, 0x7d, 30, 0);
                if (mUnk_b540.mUnk_48[0] != 0) {
                    func_0208f600(mUnk_b540.mUnk_48[0], 90, 0x7d);
                }
                if (mUnk_b540.mUnk_48[1] != 0) {
                    func_0208f600(mUnk_b540.mUnk_48[1], 160, 0x7d);
                }
                func_ov013_02100cc0();
                mUnk_bd80 = -1;
            }
            break;
        case 18:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_02102ee8("mainmenu/menu_rnet6.dat", 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                if (mUnk_bc64 != 0) {
                    RequestWirelessEnd();
                }
                mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(GetKindText(gMessageTextMgr, 0x11, 0xd5004a));
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    mUnk_bd60--;
                } else if (func_ov013_020ff9e4(b, c)) {
                    func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                    mUnk_008c.Play(0x20);
                    mUnk_bd68 = 1;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = 1;
                    }
                    mUnk_bd6e = 21;
                } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                    mUnk_008c.Play(0x20);
                    mUnk_bd68 = 1;
                    if (mUnk_bd66 != 0x100) {
                        mUnk_bd69 = 1;
                    }
                    mUnk_bd6e = 21;
                }
            }
            break;
        case 8:
            if (mUnk_bd80 == -1) {
                if (HasReadyPeer() == 0) {
                    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                    func_0208e938(&mUnk_b540, 0, 6, 6, 2, 10, 5);
                    mUnk_bd68 = 1;
                    mUnk_bd6e = 18;
                } else {
                    func_ov013_020fac8c();
                }
            } else if (func_0208e8e8(&mUnk_b540) == 0) {
                reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x4000;
                G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
                if (mUnk_bd80 == 0) {
                    mUnk_bd6e = 9;
                    mUnk_bd68 = 1;
                    mUnk_bd69 = 1;
                } else {
                    mUnk_bd6e = 10;
                }
            }
            break;
        case 9:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_020fafb4(15);
            }
            break;
        case 10:
            if (mUnk_b600->mPressTimer == 0 && func_0208e8e8(&mUnk_b540) == 0) {
                if (mUnk_bc64 != 0) {
                    RequestWirelessEnd();
                }
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
            }
            break;
        case 11:
        case 21:
            r = 0x50 - mUnk_bd64;
            if (r < 0) {
                r += 0x200;
            }
            if (r > 192) {
                r = 192;
            }
            reg_G2_WIN1H = 0x10f0;
            reg_G2_WIN1V = ((r << 8) & 0xff00) | 0xc0;
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                func_ov013_02101a98();
                func_ov013_020faeec();
            }
            break;
    }
    return 0;
}

static inline void SetPeerSendWindow0Planes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WININ & ~0x3f) | planes;
    if (useEffect) {
        value |= 0x20;
    }
    reg_G2_WININ = value;
}

FactoryBase *ModeCommu::func_ov013_020fb840(s32 b, s32 c) {
    vu16 z;
    s32 i;
    u16 *p;
    PlayerRecord *g;
    GameData *q;
    u32 n;
    func_ov013_02101bc8();
    func_ov013_02101b94();
    func_ov013_02101b54();
    switch (mUnk_bd6e) {
        case 0:
            mUnk_bc18.func_ov013_021055fc(1);
            func_ov013_02102ee8("mainmenu/menu_rnet5.dat", 0x80, 0);
            mUnk_bd68 = 2;
            func_ov013_02100398(GetKindText(gMessageTextMgr, 0x11, 0xd50042));
            func_ov013_02102c84(4);
            func_ov013_020ffc40(0);
            mUnk_bd69 = 2;
            func_ov013_02101c6c();
            func_ov013_02101d70();
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            SetPeerSendWindow0Planes(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_009c.Play(0x85);
                    z = 0;
                    MIi_CpuClear16(z, mUnk_bc5c, 4);
                    n = gGameData->mRandomPlayerId;
                    g = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]];
                    p = &g->mName;
                    for (i = 0; p[i] != 0; i++) {
                        mUnk_bc5c->mUnk_00[i] = p[i];
                    }
                    for (i = 0; i < 8; i++) {
                        mUnk_bc5c->mUnk_18[7 - i] = n % 10 + 48;
                        n = n / 10;
                    }
                    StartTransferSend(mUnk_bc5c, 4, 1);
                    mUnk_bd60 = 0xe10;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (IsTransferSendDone()) {
                mUnk_009c.Stop(0);
                mUnk_bc18.func_ov013_021055fc(7);
                func_ov013_02101878(0xd50015);
                SetStampSent(gGameData);
                mUnk_bd6e = 12;
            } else {
                if (--mUnk_bd60 == 0 || !HasReadyPeer()) {
                    if (mUnk_bc64 != 0) {
                        RequestWirelessEnd();
                    }
                    mUnk_009c.Stop(0);
                    mUnk_bd6e = 18;
                    mUnk_bd68 = 1;
                    mUnk_bc18.func_ov013_021055fc(8);
                }
            }
            break;
        case 12:
            mUnk_bd98 = (GameData *) ::operator new(0x260c);
            BuildCommonData(gGameData, mUnk_bd98);
            i = WriteSaveFile(gSaveFileMgr, mUnk_bd98, 0x260c, 0, 1);
            switch (i) {
                case 3:
                case 4:
                case 5:
                    if (mUnk_bc64 != 0) {
                        RequestWirelessEnd();
                    }
                    func_ov013_020faf54();
                    break;
                default:
                    mUnk_bd6e = 14;
                    break;
            }
            break;
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case 0:
                    StartTransferSend(mUnk_bc5c, 4, 2);
                    mUnk_bd6e = 15;
                    mUnk_bd60 = 0xe10;
                    break;
                case 3:
                case 4:
                case 5:
                    if (mUnk_bc64 != 0) {
                        RequestWirelessEnd();
                    }
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 15:
            if (IsTransferSendDone()) {
                if (mUnk_bc64 != 0) {
                    RequestWirelessEnd();
                }
                i = WriteSaveFileTail(gSaveFileMgr, mUnk_bd98, 0);
                switch (i) {
                    case 3:
                    case 4:
                    case 5:
                        mUnk_009c.Stop(0);
                        func_ov013_020faf54();
                        break;
                    default:
                        if (mUnk_bd98 != 0) {
                            ::operator delete(mUnk_bd98);
                            mUnk_bd98 = 0;
                        }
                        mUnk_bd60 = 30;
                        mUnk_bd6e = 10;
                        break;
                }
            } else {
                if (--mUnk_bd60 == 0) {
                    mUnk_009c.Stop(0);
                    if (mUnk_bc64 != 0) {
                        RequestWirelessEnd();
                    }
                    q = (GameData *) ::operator new(0x56e0);
                    if (ReadSaveFile(gSaveFileMgr, q, 0x260c, 0) == 0) {
                        SetCommonData(gGameData, q);
                    }
                    ::operator delete(q);
                    mUnk_bd6e = 18;
                    mUnk_bd68 = 1;
                }
            }
            break;
        case 18:
            if (mUnk_bd68 == 0) {
                func_ov013_02101a1c();
                func_ov013_02102ee8("mainmenu/menu_rnet6.dat", 0x80, 0);
                mUnk_bd68 = 2;
                mUnk_bd60 = 30;
                mUnk_bd6e = 19;
            }
            break;
        case 19:
            func_ov013_02100858(GetKindText(gMessageTextMgr, 0x11, 0xd50049));
            func_ov013_02100398(data_ov013_02107060);
            mUnk_bd6e = 20;
            break;
        case 20:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    if (--mUnk_bd60 == 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (func_ov013_020ff9e4(b, c)) {
                        mUnk_008c.Play(0x20);
                        func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                        mUnk_bd68 = 1;
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 11;
                    } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                        mUnk_008c.Play(0x20);
                        mUnk_bd68 = 1;
                        mUnk_bd69 = 1;
                        mUnk_bd6e = 11;
                    }
                }
            }
            break;
        case 10:
            if (mUnk_bd68 == 0) {
                if (mUnk_bd60 != 0) {
                    if (mUnk_bd60 == 30) {
                        func_ov013_02100398(GetKindText(gMessageTextMgr, 0x11, 0xd50043));
                    }
                    if (--mUnk_bd60 != 0) {
                        reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffff1fff;
                        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, 0);
                    }
                } else {
                    if (func_ov013_020ff9e4(b, c)) {
                        mUnk_008c.Play(0x20);
                        func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                        StartMainFadeToBlack(this, 60);
                        StartSubFadeToBlack(this, 60);
                        StopCurrentSoundSeq(60);
                        mUnk_bd6e = 21;
                    } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                        mUnk_008c.Play(0x20);
                        StartMainFadeToBlack(this, 60);
                        StartSubFadeToBlack(this, 60);
                        StopCurrentSoundSeq(60);
                        mUnk_bd6e = 21;
                    }
                }
            }
            break;
        case 11:
            if (mUnk_b600->mPressTimer == 0 && mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_02101a1c();
                func_ov013_021019e4();
                func_ov013_020faeec();
            }
            break;
        case 21:
            if (mUnk_b600->mPressTimer == 0) {
                if (IsMainScreenFadeDone(this)) {
                    if (IsSubScreenFadeDone(this)) {
                        return gFactoryModeTitle;
                    }
                }
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020fb490(s32 b, s32 c) {
    BOOL e = FALSE;
    vu16 z;
    vu16 y;
    if (mUnk_bc34 != 0) {
        e = mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 0x3f, 16, 16);
            func_ov013_02102ee8("mainmenu/password.dat", 128, 0);
            mUnk_bd68 = 2;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            func_ov013_02102c84(5);
            mUnk_bd69 = 2;
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            mUnk_bc34 = new UnkStruct_021048b0(12);
            mUnk_bc38 = (u16 *) AllocBlock(26);
            z = 0;
            MIi_CpuClear16(z, mUnk_bc38, 26);
            func_ov013_02100b00(mUnk_bc38);
            break;
        case 1:
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d5004f));
            func_ov013_020ffaec();
            mUnk_bd6e = 2;
            break;
        case 2:
            if (mUnk_bd68 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_bd6e = 4;
                    mUnk_bc34->mUnk_2a = 1;
                }
            }
            break;
        case 4:
            if (func_ov013_020ff9e4(b, c)) {
                mUnk_bc34->mUnk_2a = 0;
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.Play(0x20);
            } else {
                if (e != 0) {
                    mUnk_bc34->mUnk_2a = 0;
                    if (DoesTextMatchDigest(mUnk_bc38, 12)) {
                        func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50050));
                        mUnk_bd6e = 6;
                        mUnk_bd60 = 10;
                    } else {
                        func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50052));
                        mUnk_bd6e = 5;
                    }
                }
                if (mUnk_bc34->mUnk_2b != 0) {
                    func_ov013_02100b00(mUnk_bc38);
                }
            }
            break;
        case 5:
            if (func_ov013_020ff9e4(b, c)) {
                mUnk_bc34->mUnk_2a = 0;
                func_0208df44(mUnk_b600, 0, 2, 1, 0, 0);
                mUnk_bd68 = 1;
                mUnk_bd69 = 1;
                mUnk_bd6e = 11;
                mUnk_008c.Play(0x20);
            } else if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
                y = 0;
                MIi_CpuClear16(y, mUnk_bc38, 26);
                mUnk_bc34->func_ov013_02104df8();
                mUnk_bc34->mUnk_2a = 1;
                func_ov013_02100b00(mUnk_bc38);
                func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d5004f));
                mUnk_bd6e = 4;
            }
            break;
        case 6:
            if (--mUnk_bd60 == 0) {
                mUnk_bd68 = 1;
                mUnk_bd6e = 9;
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                func_ov013_020fafb4(17);
            }
            break;
        case 11:
            if (mUnk_b600->mPressTimer == 0 && mUnk_bd69 == 0) {
                delete mUnk_bc34;
                mUnk_bc34 = 0;
                FreeBlock(mUnk_bc38);
                mUnk_b678.func_ov013_02106840(1);
                reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
                reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
                func_ov013_020fafb4(0);
            }
            break;
    }
    return 0;
}

static inline void SetPasswordAcceptWindow0Planes(s32 planes, BOOL useEffect) {
    u32 value = (reg_G2_WININ & ~0x3f) | planes;
    if (useEffect) {
        value |= 0x20;
    }
    reg_G2_WININ = value;
}

FactoryBase *ModeCommu::func_ov013_020fb2ac(s32 b, s32 c) {
    if (mUnk_bc34 != 0) {
        mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
            G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 0, 0, 16, 16);
            reg_G2_WIN0H = 0xff;
            reg_G2_WIN0V = 0x20;
            SetPasswordAcceptWindow0Planes(0x1f, TRUE);
            reg_G2_WINOUT = (reg_G2_WINOUT & ~0x3f) | 0x1f;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
            G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x10, -8);
            mUnk_b688.func_ov013_02105e08(0);
            mUnk_b678.func_ov013_02106840(7);
            mUnk_bd60 = 30;
            mUnk_bd6e = 1;
            break;
        case 1:
            if (mUnk_b678.mUnk_04[0]->mUnk_2e9 == 0 && mUnk_b678.mUnk_04[1]->mUnk_2e9 == 0) {
                if (--mUnk_bd60 == 0) {
                    mUnk_b688.func_ov013_02105de4(1);
                    func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d50009));
                    mUnk_009c.Play(0x87);
                    mUnk_bd60 = 0;
                    mUnk_bd6e = 4;
                }
            }
            break;
        case 4:
            if (++mUnk_bd60 >= 15) {
                if (++mUnk_bd70 == 8) {
                    mUnk_bd6e = 9;
                } else {
                    mUnk_bd60 = 0;
                    mUnk_b688.mUnk_00.func_ov013_02105d88(0, mUnk_bd70);
                }
            }
            break;
        case 9:
            if (mUnk_bd68 == 0 && mUnk_bd69 == 0) {
                func_ov013_020fafb4(18);
            }
            break;
    }
    return 0;
}

FactoryBase *ModeCommu::func_ov013_020faff0(s32 b, s32 c) {
    s32 s;
    if (mUnk_bc34 != 0) {
        mUnk_bc34->func_ov013_02104b70(mUnk_bc38, mUnk_bd64, mUnk_bd66);
    }
    switch (mUnk_bd6e) {
        case 0:
            mUnk_009c.Stop(0);
            mUnk_008c.Play(0x88);
            mUnk_b678.func_ov013_02106840(8);
            mUnk_b688.func_ov013_02105de4(0);
            mUnk_b688.mUnk_00.func_ov013_02105d88(1, 0);
            func_ov013_02100398(GetKindText(gMessageTextMgr, 17, 0x00d5000b));
            SetStampStateByPassword(gGameData);
            mUnk_bd60 = 120;
            mUnk_bd6e = 12;
            break;
        case 12:
            if (mUnk_bd60 != 0) {
                mUnk_bd60--;
            } else {
                gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
                mUnk_627c = SetupMessageWindow(7);
                SetupMessageWindowBg(mUnk_627c, 2);
                StartMessageTextById(mUnk_627c, 0x012e0016);
                mUnk_bd6e = 13;
                mUnk_bd9c = 0;
                mUnk_bda0 = 0;
            }
            break;
        case 13:
            if (mUnk_bda0 != 0) {
                s = AdvanceSaveRequests(gSaveFileMgr);
                if (s == 0) {
                    mUnk_bda0 = 0;
                }
            }
            if (mUnk_bda0 == 0) {
                mUnk_bd98 = (GameData *) ::operator new(0x260c);
                BuildCommonData(gGameData, mUnk_bd98);
                s = WriteSaveFile(gSaveFileMgr, mUnk_bd98, 0x260c, 0, 0);
                mUnk_bd6e = 14;
            }
            switch (s) {
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 14:
            switch (AdvanceSaveRequests(gSaveFileMgr)) {
                case 0:
                    mUnk_627c->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
                    if (IsMessageWindowAdded(gMessageWindowMgr, mUnk_627c)) {
                        delete mUnk_627c;
                    }
                    if (mUnk_bd98 != 0) {
                        ::operator delete(mUnk_bd98);
                        mUnk_bd98 = 0;
                    }
                    func_ov013_02102ee8(data_ov013_021072a8, 0, 7);
                    gMessageTextMgr->mText1 = data_ov013_021074dc;
                    func_ov013_021009ac(GetKindText(gMessageTextMgr, 17, 0x00d5000d));
                    func_ov013_020fade4(0, 24, 49, 232, 134);
                    mUnk_bd6e = 10;
                    break;
                case 3:
                case 4:
                case 5:
                    func_ov013_020faf54();
                    break;
            }
            break;
        case 10:
            gMessageWindowMgr->mUploadNonBlankOnly = 0x20;
            mUnk_627c = SetupMessageWindow(7);
            SetupMessageWindowBg(mUnk_627c, 2);
            StartMessageTextById(mUnk_627c, 0x012e001e);
            mUnk_bd6e = 21;
            break;
        case 21:
            break;
    }
    UpdateMessageWindows(&mUnk_6210);
    return 0;
}

void ModeCommu::func_ov013_020fafb4(u8 a) {
    mUnk_bd6d = mUnk_bd6c;
    mUnk_bd6c = a;
    mUnk_bd6e = 0;
    mUnk_bd5c = -1;
    mUnk_bd60 = 0;
    mUnk_bd62 = 0;
}

void ModeCommu::func_ov013_020faf98(u8 a) {
    func_ov013_020fafb4(9);
    mUnk_bd74 = a;
}

void ModeCommu::func_ov013_020faf54() {
    if (mUnk_bd98 != 0) {
        ::operator delete(mUnk_bd98);
        mUnk_bd98 = 0;
    }
    StartMainFadeToBlack(this, 60);
    StartSubFadeToBlack(this, 60);
    StopCurrentSoundSeq(60);
    func_ov013_020fafb4(10);
}

void ModeCommu::func_ov013_020faeec() {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    func_ov013_020fafb4(0);
    func_ov013_020fa420(0x001d101a, 20);
    mUnk_b678.func_ov013_02106840(1);
}

void ModeCommu::func_ov013_020faeac() {
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff);
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, 0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1d00;
}

void ModeCommu::func_ov013_020fade4(s32 a, s32 b, s32 c, s32 d, s32 e) {
    reg_G2_WIN0H = ((b << 8) & 0xff00) | (d & 0xff);
    reg_G2_WIN0V = ((c << 8) & 0xff00) | (e & 0xff);
    reg_G2_WININ = (reg_G2_WININ & ~0x3f) | 0x12;
    u32 t = (reg_G2_WINOUT & ~0x3f) | 0x1d;
    t |= 0x20;
    reg_G2_WINOUT = t;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffff1fff) | 0x2000;
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 31, -8);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1f00;
    if (a != 0) {
        func_0208ee58(&mUnk_b540, 26, 128, 104, 30, 0);
        mUnk_bd80 = -1;
    }
}

BOOL ModeCommu::func_ov013_020fac8c() {
    s32 r;
    if (func_0208e8bc(&mUnk_b540) && (mUnk_bd80 == -1)) {
        r = -1;
        if (GetPressedKeys(&gInputMgr->mInput) & 0x4000) {
            r = func_0208ea70(&mUnk_b540, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        } else if (gMenuKeysEnabled == 1 && mUnk_b540.mUnk_6c == 0) {
            if (GetPressedKeys(&gInputMgr->mInput) & 1) {
                if (func_0208eac8(&mUnk_b540, 14) != -1) {
                    r = 14;
                } else {
                    r = 35;
                }
            } else if (GetPressedKeys(&gInputMgr->mInput) & 2) {
                if (func_0208eac8(&mUnk_b540, 15) != -1) {
                    r = 15;
                } else {
                    r = 36;
                }
            }
        }
        switch (r) {
            case 14:
            case 35:
                mUnk_008c.Play(33);
                func_0208e938(&mUnk_b540, (u8) r, 6, 6, 2, 10, 5);
                mUnk_bd80 = 0;
                return TRUE;
            case 15:
            case 36:
                mUnk_008c.Play(32);
                func_0208e938(&mUnk_b540, (u8) r, 6, 6, 2, 10, 5);
                mUnk_bd80 = 1;
                return TRUE;
        }
    }
    return FALSE;
}

void ModeCommu::func_ov013_020fabac(s32 b, u16 **c) {
    s32 i;
    s32 n = 4;
    s32 z;
    s32 y;
    func_ov013_0210214c();
    if ((u32) b < 5) {
        n = b;
        func_0208dc04(&mUnk_b648, 0, 0);
        mUnk_b648.func_v1(1);
    } else {
        func_0208dc04(&mUnk_b648, b - 4, 0);
    }
    z = 0;
    y = 0;
    for (i = 0; i < n; i++) {
        func_ov013_0210153c(i, c[i]);
        func_0208e140(mUnk_b5e4[i], 116, (s16) (i * 28 - 68));
        func_0208e468(mUnk_b5e4[i], 116, i * 28 + 44, z, 8);
        func_0208e020(mUnk_b5e4[i], y);
    }
    for (; i < 5; i++) {
        func_0208e140(mUnk_b5e4[i], 116, -68);
        func_0208e020(mUnk_b5e4[i], 0);
    }
    mUnk_bd7c = 0;
    mUnk_bd7d = 0;
}

void ModeCommu::func_ov013_020fa848(s32 b, s32 c, u16 **d) {
    s32 e = 1;
    s32 i;
    s32 f;
    s32 g;
    s32 h;
    s32 z;
    s32 y;
    func_0208dc20(&mUnk_b648, b, c);
    if (mUnk_bd7d == 1) {
        for (i = 0; i < 5; i++) {
            if (mUnk_b5e4[i]->mUnk_7c != 0 || mUnk_b5e4[i]->mUnk_7b != 0) {
                e = 0;
            }
        }
        if (e == 1) {
            mUnk_bd7d = 0;
        }
    }
    if (mUnk_bd7d != 0) {
        return;
    }
    e = (u8) mUnk_b648.mUnk_15;
    f = mUnk_bd7c;
    if (e != f) {
        h = (f + 4) % 5;
        if (f < (u32) e) {
            if (e - f > 1) {
                mUnk_bd7c = e - 1;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    func_ov013_0210153c((mUnk_bd7c + i) % 5, d[mUnk_bd7c + i]);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], z);
                    g = GetObjX(mUnk_b5e4[0]);
                    func_0208e140(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, i * 28 + 44);
                    g = GetObjX(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44, y, 8);
                }
            } else {
                g = GetObjX(mUnk_b5e4[0]);
                func_0208e140(mUnk_b5e4[h], (s16) g, 156);
                func_ov013_0210153c(h, d[mUnk_bd7c + 4]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    g = GetObjX(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44, z, 8);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], y);
                }
            }
            mUnk_bd7c++;
        } else {
            if (f - e > 1) {
                mUnk_bd7c = e;
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    func_ov013_0210153c((mUnk_bd7c + i) % 5, d[mUnk_bd7c + i]);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], z);
                    g = GetObjX(mUnk_b5e4[0]);
                    func_0208e140(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, (i - 1) * 28 + 44);
                    g = GetObjX(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, i * 28 + 44, y, 8);
                }
            } else {
                g = GetObjX(mUnk_b5e4[0]);
                func_0208e140(mUnk_b5e4[h], (s16) g, 16);
                func_ov013_0210153c(h, d[mUnk_bd7c - 1]);
                z = 0;
                y = 0;
                for (i = 0; i < 5; i++) {
                    g = GetObjX(mUnk_b5e4[i]);
                    func_0208e468(mUnk_b5e4[(mUnk_bd7c + i) % 5], g, ((i + 1) % 5) * 28 + 44, z, 8);
                    func_0208e020(mUnk_b5e4[(mUnk_bd7c + i) % 5], y);
                }
                mUnk_bd7c--;
            }
        }
        mUnk_bd7d = 1;
        if (mUnk_b648.mUnk_18 != 0) {
            mUnk_008c.Play(0x25);
        }
    } else {
        mUnk_bd5c = func_ov013_020ffa38(b, c);
    }
}

void ModeCommu::func_ov013_020fa788(s32 b) {
    if (mUnk_b62c == 0) {
        mUnk_b62c = new SubTextureObj();
    }
    if (mUnk_b62c->mUnk_54 != 0) {
        func_0208ddd4(mUnk_b62c);
    }
    if (b < 0 || b >= 7) {
        SetObjParked(mUnk_b62c, 1);
        return;
    }
    func_0208dea0(mUnk_b62c,
                  (const char *) *OFFSET_PTR(u32, gPlayerData->mCharacterTable,
                                             gGameData->mDeliveryMissions.mEntries[b].mClientCharacterIndex * 20),
                  data_ov013_0210711c, 1);
    RewindObjAnim(mUnk_b62c);
    SetObjParked(mUnk_b62c, 0);
    func_02029ee4(mUnk_b62c, 1);
}

void ModeCommu::func_ov013_020fa758() {
    if (mUnk_b62c != 0) {
        SetObjPosition(mUnk_b62c, (0xcb - mUnk_bd66) & 0x1ff, 0x4f);
    }
}

void ModeCommu::func_ov013_020fa704(s32 a) {
    switch (a) {
        case 0:
            mUnk_bc3c = 1;
            break;
        case 1:
            mUnk_bc3c = 2;
            break;
        case 2:
            mUnk_bc3c = 3;
            break;
        case 3:
            if (mUnk_bc3c == 3) {
                mUnk_bc3c = 4;
            } else {
                mUnk_bc3c = 6;
            }
            break;
        case 4:
            mUnk_bc3c = 5;
            break;
    }
}

inline SubTextureObj::SubTextureObj() : Obj(0x60) {
    mUnk_54 = 0;
    mUnk_58 = 0x6400;
    mUnk_4c = AllocBlock(0x6400);
}

s32 ModeCommu::func_ov013_020fa61c() {
    s32 r = 1;
    u32 b;
    s32 c;
    u32 d;
    s32 e;
    u32 t[4];
    s64 f;
    s64 g;
    GetStampDate(gGameData, &b, &c, &d, &e);
    if (GetDate(t) == 0) {
        f = d;
        g = t[2];
        if (b > t[0]) {
            return 1;
        }
        if (b != t[0]) {
            u32 h = b + 3 >> 2;
            u32 k = t[0] + 3 >> 2;
            f += h * 366 + (b - h) * 365;
            g += k * 366 + (t[0] - k) * 365;
        }
        f += func_ov013_020fa5d0(b, 1, c);
        g += func_ov013_020fa5d0(t[0], 1, t[1]);
        g -= f;
        if (g > 998) {
            r = 999;
        } else if (g > 0) {
            r += g;
        }
    }
    return r;
}

s32 ModeCommu::func_ov013_020fa5d0(s32 a, s32 b, s32 c) {
    s32 r = 0;
    for (; b < c; b++) {
        if (b == 2) {
            if (func_ov013_020fa598(a)) {
                r += 29;
            } else {
                r += 28;
            }
        } else if (b == 4 || b == 6 || b == 9 || b == 11) {
            r += 30;
        } else {
            r += 31;
        }
    }
    return r;
}

BOOL ModeCommu::func_ov013_020fa598(s32 a) {
    if ((a & 3) == 0) {
        if (a % 100 == 0) {
            if (a % 400 == 0) {
                return TRUE;
            }
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

s32 ModeCommu::func_ov013_020fa55c(u8 *a) {
    char b[16];
    s32 r;
    u32 i;
    func_020d59ac(b, func_020d579c((char *) a, 48));
    i = r = 0;
    for (; i < 10; i++) {
        s32 c = b[i];
        if (c < 48 || c > 57) {
            break;
        }
        r = r * 10 + (c - 48);
    }
    return r - 1;
}

void ModeCommu::func_ov013_020fa500(Unk020fa500B *a) {
    DataFile b;
    u8 *c = (u8 *) a + a->mUnk_10;
    u32 d = a->mUnk_14;
    TextFile *e = (TextFile *) ((u8 *) a + a->mUnk_18);
    s32 i;
    u16 *h;
    ClearDataFile(&b);
    LoadDataFileData(&b, c, d);
    h = GetTextFileEntry(gMessageTextMgr, e, *(s32 *) (FindDataFileEntry(&b, "scenariolist") + 0x50));
    for (i = 0;; i++) {
        mUnk_bc66[i] = h[i];
        if (mUnk_bc66[i] == 0) {
            break;
        }
    }
}

void ModeCommu::func_ov013_020fa440() {
    u16 b[10];
    u32 c;
    u32 d;
    s32 i;
    s32 j;
    PlayerRecord *g = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[0]];
    u16 *p = &g->mName;
    __clear(b, 20);
    SplitIntoFourDigitGroups(gGameData->mRandomPlayerId, &c, &d);
    for (i = 3; i >= 0; i--) {
        b[i] = c % 10 + 48;
        c = c / 10;
    }
    b[4] = 44;
    for (j = 3; j >= 0; j--) {
        b[j + 5] = d % 10 + 48;
        d = d / 10;
    }
    Unk0210922c e = data_ov013_0210702c;
    e.mUnk_04 = b;
    e.mUnk_08 = p;
    InitWireless(&e, (u32) mUnk_bc54);
}

void ModeCommu::func_ov013_020fa420(s32 a, s32 b) {
    if (mUnk_bd84 != a) {
        mUnk_bd88 = a;
        mUnk_bd8c = b;
    }
}
