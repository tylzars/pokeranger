#include "main/code_02098a3c.h"
#include "main/code_0201c9c4.h"
#include "main/code_0209aaf8.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029d60.h"
#include "main/code_0202a088.h"
#include "main/code_020346f0.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"
#include "main/code_020b51f8.h"
#include "main/code_02097e70.h"
#include "main/code_02097e5c.h"
#include "main/code_02003260.h"
#include "main/code_0201c21c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b46d8.h"
#include "cpu_copy_fill_2.h"
#include "main/code_0201cf54.h"
#include "main/code_0201cff4.h"
#include "main/code_020ad118.h"
#include "main/code_0201cf50.h"
#include "main/code_020b447c.h"
#include "types.h"
#include "main/code_02096af4.h"
#include "main/code_02053f70.h"
#include "main/code_02097c4c.h"
#include "main/code_02018fcc.h"
#include "main/code_02001af4.h"
#include "main/code_0201a3d8.h"
#include "main/code_02019218.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"
#include "main/code_020a604c.h"
#include "main/code_020194b0.h"
#include "main/code_02097f4c.h"
#include "main/code_02047210.h"

#pragma thumb on

static const Unk0209a610B data_020df148 = {2, 5, 15};
static const Unk0209a610B data_020df184 = {1, 5, 15};
static const Unk0209a610B data_020df19c = {1, 5, 15};
static const Unk0209a610B data_020df178 = {3, 5, 15};
static const Unk0209a610B data_020df190 = {4, 5, 15};
static const Unk0209a610B data_020df160 = {2, 5, 15};
static char data_020ed624[] = "font10x11.dat";
static char data_020ed634[] = "ptbl10x11.dat";
static const Unk0209a610B data_020df16c = {3, 5, 15};
Unk020f4754 *data_020f4754;
static char data_020ed81c[] = "window/msgwin8_cg.dat";
static char data_020ed72c[] = "window/msgwin3_cg.dat";
static char data_020ed6b4[] = "window/msgwin0_cl.dat";
static char data_020ed6e4[] = "window/msgwin1_cl.dat";
static char data_020ed6fc[] = "window/msgwin2_cg.dat";
static char data_020ed8f4[] = "window/msgwin0_b_cl.dat";
static char data_020ed714[] = "window/msgwin2_cl.dat";
static char data_020ed744[] = "window/msgwin3_cl.dat";
static char data_020ed75c[] = "window/msgwin4_cg.dat";
#pragma explicit_zero_data on
static char data_020ed60c[] = "";
#pragma explicit_zero_data reset
static char data_020ed924[] = "window/msgwin2_b_cl.dat";
static char data_020ed834[] = "window/msgwin8_cl.dat";
static char data_020ed7a4[] = "window/msgwin5_cl.dat";
static char data_020ed954[] = "window/msgwin4_b_cl.dat";
static char data_020ed7bc[] = "window/msgwin6_cg.dat";
static char data_020ed96c[] = "window/msgwin5_b_cl.dat";
static Unk0209a3a8B data_020ed664[1] = {
    {0, data_020ed624, data_020ed634, 0xa, 0xe},
};
static char data_020ed7d4[] = "window/msgwin6_cl.dat";
static char data_020ed984[] = "window/msgwin6_b_cl.dat";
static char data_020ed7ec[] = "window/msgwin7_cg.dat";
static char data_020ed804[] = "window/msgwin7_cl.dat";
static const Unk0209a610B data_020df154 = {3, 5, 15};
static char data_020ed8ac[] = "window/msgwin11_cg.dat";
static char data_020ed864[] = "window/msgwin9_cg.dat";
static MessageWindow *data_020f4750;
static char data_020ed99c[] = "window/msgwin7_b_cl.dat";
static char data_020ed9b4[] = "window/msgwin8_b_cl.dat";
static char data_020ed684[] = "window/msgwin9_cl.dat";
static char data_020ed8dc[] = "window/msgwin9_b_cl.dat";
static char data_020ed69c[] = "window/msgwin0_cg.dat";
static char data_020ed6cc[] = "window/msgwin1_cg.dat";
static Unk020eda40 data_020eda40[8][2] = {
    func_02097040, func_02096f20, func_02097070, func_02096f50, func_020546e4, func_02055050,
    func_020546b4, func_02055020, func_020970a0, func_02096f80, func_020970d0, func_02096fb0,
    func_02097100, func_02096fe0, func_02097130, func_02097010,
};
static char data_020ed90c[] = "window/msgwin1_b_cl.dat";
static char data_020ed774[] = "window/msgwin4_cl.dat";
static char data_020ed78c[] = "window/msgwin5_cg.dat";
static char data_020ed93c[] = "window/msgwin3_b_cl.dat";
static char data_020ed87c[] = "window/msgwin10_cg.dat";
static char data_020ed9cc[] = "window/msgwin10_b_cl.dat";
static char data_020ed9e8[] = "window/msgwin11_b_cl.dat";
static char data_020ed894[] = "window/msgwin10_cl.dat";
static char data_020ed8c4[] = "window/msgwin11_cl.dat";
static Unk020eda80 data_020eda80[17] = {
    {data_020ed60c, data_020ed60c, data_020ed60c, 0}, {data_020ed69c, data_020ed6b4, data_020ed8f4, 0},
    {data_020ed69c, data_020ed6b4, data_020ed8f4, 1}, {data_020ed69c, data_020ed6b4, data_020ed8f4, 2},
    {data_020ed69c, data_020ed6b4, data_020ed8f4, 3}, {data_020ed69c, data_020ed6b4, data_020ed8f4, 4},
    {data_020ed6cc, data_020ed6e4, data_020ed90c, 0}, {data_020ed6fc, data_020ed714, data_020ed924, 0},
    {data_020ed72c, data_020ed744, data_020ed93c, 0}, {data_020ed75c, data_020ed774, data_020ed954, 0},
    {data_020ed78c, data_020ed7a4, data_020ed96c, 0}, {data_020ed7bc, data_020ed7d4, data_020ed984, 0},
    {data_020ed7ec, data_020ed804, data_020ed99c, 0}, {data_020ed81c, data_020ed834, data_020ed9b4, 0},
    {data_020ed864, data_020ed684, data_020ed8dc, 0}, {data_020ed87c, data_020ed894, data_020ed9cc, 0},
    {data_020ed8ac, data_020ed8c4, data_020ed9e8, 0},
};

void func_0209aaa0(s32 a, void *b, u32 c, s32 d) {
    switch (a) {
        case 0:
        case 1:
        case 2:
        case 3:
            QueueCallThreeArgs(gCallQueue, 0x36, (s32) b, c, d);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            QueueCallThreeArgs(gCallQueue, 0x67, (s32) b, c, d);
            break;
        case 8:
        case 9:
            break;
    }
}

static inline s32 func_0209a910_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0209a910_inline2(CompressibleFile *f, s32 n) {
    return (((GetFileDataSize(f) >> 2) + 1) << 2) * n;
}

MessageWindowObject::MessageWindowObject(s32 b, s32 c, s32 d, u8 *e) : Obj(0) {
    DataFile g;
    CompressibleFile f;
    InitFile(&f);
    ClearDataFile(&g);
    mUnk_54 = 0;
    mUnk_59 = 1;
    switch (b) {
        case 1:
            mUnk_58 = 1;
            OpenCompressibleFile(&f, "obj_next_msg.dat");
            mUnk_54 = func_020b20e8(func_0209a910_inline2(&f, 1));
            ReadFileData(&f, mUnk_54, 0);
            DC_FlushRange(mUnk_54, GetFileDataSize(&f));
            LoadDataFileData(&g, mUnk_54, GetFileDataSize(&f));
            mUnk_5c = GetDataFileEntry(&g, 0);
            func_0209a830(this, c, d);
            func_02029f5c(this, 0);
            func_0202a088(this, (s32) mUnk_5c, mUnk_58, 1);
            break;
        case 2:
            mUnk_58 = 1;
            OpenCompressibleFile(&f, "obj_msg_icon.dat");
            mUnk_54 = func_020b20e8(func_0209a910_inline2(&f, 1));
            ReadFileData(&f, mUnk_54, 0);
            DC_FlushRange(mUnk_54, GetFileDataSize(&f));
            LoadDataFileData(&g, mUnk_54, GetFileDataSize(&f));
            mUnk_5c = GetDataFileEntry(&g, 0);
            func_0209a830(this, c - 10, d - 11);
            func_02029f5c(this, 0);
            func_0202a088(this, (s32) mUnk_5c, mUnk_58, 1);
            break;
        default:
            mUnk_58 = 4;
            func_0202a088(this, (s32) e, mUnk_58, 1);
            mUnk_5c = e;
            func_0202a148(this, b - 3);
            func_0209a830(this, c - 10, d - 11);
            break;
    }
    mUnk_50 = b;
    if (func_0209a910_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

MessageWindowObject::MessageWindowObject(Obj &a, s32 b, s32 c, s32 d) : Obj(a) {
    mUnk_59 = 0;
    mUnk_54 = 0;
    func_0209a830(this, c - 10, d - 11);
    func_02029f5c(this, 0);
    func_0202a148(this, b - 3);
    mUnk_50 = b;
}

MessageWindowObject::~MessageWindowObject() {
    if (mUnk_54 != 0) {
        func_020b20b0(mUnk_54);
    }
    mUnk_54 = 0;
    if (mUnk_59 != 0) {
        func_02029de4(this);
        func_02029d60(this);
    }
}

void func_0209a830(Obj *a, s32 b, s32 c) {
    Vec3 v;
    func_020b1468(&v, b, c, 0x800);
    func_02029efc(a, &v);
}

MessageWindowObject *func_0209a818(MessageWindowObject *a, s32 b) {
    if (a == 0) {
        return 0;
    }
    while (a != 0) {
        if (b == a->mUnk_50) {
            return a;
        }
        a = a->mUnk_4c;
    }
    return 0;
}

MessageWindow::MessageWindow(Unk0209a3a8 *b) {
    data_020f4750 = this;
    func_0209a3a8(b);
}

MessageWindow::MessageWindow(s32 b, s32 c, s32 d, s32 e, s32 f) {
    Unk0209a3a8 s;
    data_020f4750 = this;
    s.mUnk_00 = b;
    s.mUnk_04 = c;
    s.mUnk_08 = d;
    s.mUnk_0c = e;
    s.mUnk_10 = f;
    Unk0209a610B t = data_020df184;
    s.mUnk_14 = t;
    Unk0209a610B u = data_020df16c;
    s.mUnk_20 = u;
    s.mUnk_2c = 0;
    s.mUnk_30 = gGameData->mUnk_0002;
    func_0209a3a8(&s);
}

MessageWindow::~MessageWindow() {
    func_0209a2b0(1);
    func_020b20b0(mUnk_48);
    func_020b20b0(mUnk_6c);
    if (mUnk_74 != 0) {
        func_020b20b0(mUnk_74);
    }
    if (mUnk_78 != 0) {
        func_020b20b0(mUnk_78);
    }
    if (mUnk_7c != 0) {
        func_020b20b0(mUnk_7c);
    }
    if (mUnk_5c != 0) {
        func_020b20b0(mUnk_5c);
    }
    func_02099e88(mUnk_e8);
    mUnk_ec = 0;
    func_02098ab4(data_020f4754, this);
}
void MessageWindow::func_0209a3a8(Unk0209a3a8 *b) {
    CompressibleFile f;
    MissionState *c;
    s32 i;
    Unk020f4fd0 *g;
    s32 h;
    Unk0209a3a8B *e;
    FontData *r;
    s32 n;
    const char *u;
    const char *s;

    mUnk_4e = b->mUnk_00;
    func_02098e70(data_020f4754, this, 0);
    c = gMissionState;
    if (c != 0) {
        SetVariable(c, 0x001000d4, func_020b2bd4(&data_020f44bc->mUnk_04, 12));
    }
    mUnk_51 = b->mUnk_04;
    mUnk_52 = b->mUnk_08;
    mUnk_53 = b->mUnk_0c;
    mUnk_55 = mUnk_53;
    mUnk_54 = b->mUnk_10;
    mUnk_56 = mUnk_54;
    mUnk_4f = 0;
    mUnk_50 = 0;
    mUnk_57 = 0;
    mUnk_58 = 0;
    mUnk_5a = 0;
    mUnk_5b = 0;
    mUnk_5c = 0;
    mUnk_60 = 0;
    mUnk_ec = 0;
    mUnk_e8 = 0;
    mUnk_88 = 0;
    mUnk_8c = 0;
    mUnk_8e = 3 - gGameData->mUnk_0000;
    mUnk_90 = 7;
    mUnk_92 = 0;
    mUnk_94.mUnk_00 = b->mUnk_14.mUnk_00;
    mUnk_94.mUnk_04 = b->mUnk_14.mUnk_04;
    mUnk_94.mUnk_08 = b->mUnk_14.mUnk_08;
    mUnk_a0.mUnk_00 = b->mUnk_20.mUnk_00;
    mUnk_a0.mUnk_04 = b->mUnk_20.mUnk_04;
    mUnk_a0.mUnk_08 = b->mUnk_20.mUnk_08;
    mUnk_48 = (u16 *) func_020b20e8(0x1000);
    mUnk_6c = func_020b20e8(0x20);
    for (i = 0; i < 32; i++) {
        ((u8 *) mUnk_6c)[i] = 0;
    }
    InitMessageBitmap(this, b->mUnk_0c, b->mUnk_10, 0);
    g = data_020f4fd0;
    h = b->mUnk_2c;
    if (g[h].mUnk_00 == 0) {
        e = data_020ed664;
        for (i = 0; i < 1; i++) {
            if (h == data_020ed664[i].mUnk_00) {
                e = &data_020ed664[i];
                break;
            }
        }
        r = new FontData;
        if (r != 0) {
            u8 d = e->mUnk_0d;
            s = e->mUnk_08;
            u = e->mUnk_04;
            r->mCellWidth = e->mUnk_0c;
            r->mGlyphHeight = d;
            InitAndOpenFile(&f, u);
            n = GetFileDataSize(&f);
            r->mGlyphs = (u8 *) func_020b20e8(n);
            ReadFileData(&f, r->mGlyphs, 0);
            DC_FlushRange(r->mGlyphs, n);
            OpenCompressibleFile(&f, s);
            n = GetFileDataSize(&f);
            r->mWidths = (u8 *) func_020b20e8(n);
            ReadFileData(&f, r->mWidths, 0);
            DC_FlushRange(r->mWidths, n);
            if (func_0209a910_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        g[h].mUnk_00 = r;
    }
    mFont = g[h].mUnk_00;
    SetMessageColors(this, b->mUnk_14);
    Reset();
    func_0209a350();
    func_0209a2b0(0);
    MI_CpuFill8(&mUnk_70, 0, 24);
    mUnk_70 = b->mUnk_30;
    mUnk_59 = 1;
    mUnk_dd = 0;
    mUnk_f8.func_v2(31);
    mUnk_f4 = 0x22;
    mUnk_f6 = 0x20;
}

void MessageWindow::func_0209a350() {
    mUnk_4d = 0;
    mUnk_4d = mUnk_4d | 1;
    mUnk_1c.mPokemonId1 = data_020f4754->mPokemonId1;
    mUnk_1c.mPokemonId2 = data_020f4754->mPokemonId2;
    mUnk_1c.mPokemonId3 = data_020f4754->mPokemonId3;
    mUnk_1c.mYakumonoId1 = data_020f4754->mYakumonoId1;
    mUnk_1c.mYakumonoId2 = data_020f4754->mYakumonoId2;
    mUnk_1c.mNumber1 = data_020f4754->mNumber1;
    mUnk_1c.mNumber2 = data_020f4754->mNumber2;
    mUnk_1c.mText1 = data_020f4754->mText1;
    mUnk_1c.mText2 = data_020f4754->mText2;
}

s32 MessageWindow::GetPixelsSize() {
    return (mUnk_53 * mUnk_54) << 5;
}

void MessageWindow::func_0209a314(s32 b, s32 c) {
    mUnk_68 = AllocBgCharsBlock(mUnk_4e, 0x20);
    mUnk_64 = AllocBgCharsBlock(mUnk_4e, (b * c) << 5);
    func_020991c4(this);
}

void MessageWindow::func_0209a2b0(s32 b) {
    if (b != 0) {
        if (mUnk_68 != 0) {
            FreeBgCharsBlock(mUnk_4e, &mUnk_68->mNode);
        }
        if (mUnk_64 != 0) {
            FreeBgCharsBlock(mUnk_4e, &mUnk_64->mNode);
        }
        if (mUnk_80 != 0) {
            FreeBgCharsBlock(mUnk_4e, &mUnk_80->mNode);
        }
        if (mUnk_84 != 0) {
            FreeRangeBlock(gRangeAllocator, mUnk_84);
        }
    }
    mUnk_68 = 0;
    mUnk_64 = 0;
    mUnk_80 = 0;
    mUnk_84 = 0;
}
void MessageWindow::func_0209a0ac() {
    UnkStruct_020ad118 g;
    CompressibleFile f;
    s32 c;
    u32 r;

    InitFile(&f);
    if (mUnk_70 == 0) {
        if (func_0209a910_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
        return;
    }
    if (OpenCompressibleFile(&f, data_020eda80[mUnk_70].mUnk_00)) {
        if (mUnk_74 != 0) {
            func_020b20b0(mUnk_74);
        }
        r = GetFileDataSize(&f);
        mUnk_74 = func_020b20e8(r);
        ReadFileData(&f, mUnk_74, 0);
        DC_FlushRange(mUnk_74, r);
        if (mUnk_80 == 0) {
            mUnk_80 = AllocBgCharsBlock(mUnk_4e, r);
        }
        c = mUnk_4e;
        data_020eda40[c][1]((s32) mUnk_74, GetBlockOffset(mUnk_80), r);
    }
    if (OpenCompressibleFile(&f, data_020eda80[mUnk_70].mUnk_04)) {
        if (mUnk_78 != 0) {
            func_020b20b0(mUnk_78);
        }
        mUnk_78 = func_020b20e8(0x20);
        SeekFileFromStart(&f, data_020eda80[mUnk_70].mUnk_0c << 5);
        ReadFileData(&f, mUnk_78, 0x20);
        if (mUnk_84 == 0) {
            RangeAllocator *h = gRangeAllocator;
            mUnk_84 = AllocInRange(h, 0x20, IsMainScreenBg(mUnk_4e));
        }
    }
    if (OpenCompressibleFile(&f, data_020eda80[mUnk_70].mUnk_08)) {
        if (mUnk_7c != 0) {
            func_020b20b0(mUnk_7c);
        }
        mUnk_7c = func_020b20e8(0x20);
        SeekFileFromStart(&f, data_020eda80[mUnk_70].mUnk_0c << 5);
        ReadFileData(&f, mUnk_7c, 0x20);
        if (mUnk_84 == 0) {
            RangeAllocator *h = gRangeAllocator;
            mUnk_84 = AllocInRange(h, 0x20, IsMainScreenBg(mUnk_4e));
        }
    }
    func_0209a054(this, 1);
    if (func_0209a910_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
}

void func_0209a054(MessageWindow *a, s32 b) {
    if (b != 0) {
        DC_FlushRange(a->mUnk_78, 32);
        func_0209aaa0(a->mUnk_4e, a->mUnk_78, (*a->mUnk_84)->mStart, 32);
    } else {
        DC_FlushRange(a->mUnk_7c, 32);
        func_0209aaa0(a->mUnk_4e, a->mUnk_7c, (*a->mUnk_84)->mStart, 32);
    }
    a->mUnk_59 = b;
}

void MessageWindow::func_02099f88(s32 b) {
    DataFile c;
    CompressibleFile f;
    InitFile(&f);
    ClearDataFile(&c);
    switch (b) {
        case 1:
        case 2:
            if (func_0209a910_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
            break;
        default:
            if (mUnk_5c != 0) {
                if (func_0209a910_inline(&f) != 0) {
                    FS_CloseFile(&f);
                }
            } else {
                OpenCompressibleFile(&f, "menu/icon_zukanwaza.dat");
                mUnk_5c = func_020b20e8(func_0209a910_inline2(&f, 1));
                ReadFileData(&f, mUnk_5c, 0);
                DC_FlushRange(mUnk_5c, GetFileDataSize(&f));
                LoadDataFileData(&c, mUnk_5c, GetFileDataSize(&f));
                mUnk_60 = GetDataFileEntry(&c, 0);
                if (func_0209a910_inline(&f) != 0) {
                    FS_CloseFile(&f);
                }
            }
            break;
    }
}

MessageWindowObject *MessageWindow::func_02099f18(s32 b, s32 c, s32 d) {
    MessageWindowObject *e;
    if ((u32) (b - 1) <= 1) {
        e = new MessageWindowObject(b, c, d, mUnk_60);
    } else if (mUnk_ec != 0) {
        e = new MessageWindowObject(*mUnk_ec, b, c, d);
    } else {
        e = new MessageWindowObject(b, c, d, mUnk_60);
        mUnk_ec = e;
    }
    return e;
}

void MessageWindow::func_02099ea4(s32 b, s32 c, s32 d, s32 e) {
    MessageWindowObject *f;
    if (e == 1) {
        f = func_0209a818(mUnk_e8, b);
        if (f != 0) {
            func_0209a830(f, c, d);
            return;
        }
    }
    func_02099f88(b);
    if (mUnk_e8 == 0) {
        mUnk_e8 = func_02099f18(b, c, d);
        mUnk_e8->mUnk_4c = 0;
    } else {
        MessageWindowObject *g = func_02099f18(b, c, d);
        g->mUnk_4c = mUnk_e8;
        mUnk_e8 = g;
    }
}

void MessageWindow::func_02099e88(MessageWindowObject *b) {
    if (b != 0) {
        func_02099e88(b->mUnk_4c);
        delete b;
    }
}

void MessageWindow::func_02099e68(u16 *b) {
    SetMessageColors(this, mUnk_94);
    mUnk_88 = b;
    mUnk_8c = 0;
}

void func_02099e3c(MessageWindow *a, u16 *b) {
    if (a->mUnk_dd == 1) {
        func_02099388(a);
    }
    a->mUnk_4d = 0;
    a->func_02099e68(b);
}

void func_02099e20(MessageWindow *a, s32 b) {
    if (b != 0) {
        LoadMessageText(&a->mUnk_1c, b, a->mUnk_48);
        a->func_02099e68(a->mUnk_48);
    }
}

void MessageWindow::func_02099df4(s32 b) {
    if (mUnk_dd == 1) {
        func_02099388(this);
    }
    mUnk_4d = 0;
    func_02099e20(this, b);
}

static inline s32 func_02099d5c_inline(MessageWindow *a, s32 g) {
    s32 h;
    if ((a->mFlags & MESSAGE_BITMAP_PROPORTIONAL) != 0) {
        FontData *p = a->mFont;
        if (g < 32) {
            h = 0;
        } else {
            h = *(p->mWidths + g - 32);
            if (h == 0) {
                h = 3;
            }
        }
    } else {
        h = a->mFont->mCellWidth;
    }
    return h;
}

void MessageWindow::func_02099d5c(s32 b, s32 c) {
    s32 d = mPenX;
    s32 e = mPenY;
    s32 f = mTileWidth << 3;
    s32 g = mTileHeight << 3;
    s32 h;
    FontData *p;
    if ((mFlags & MESSAGE_BITMAP_PROPORTIONAL) != 0) {
        p = mFont;
        if (b < 32) {
            h = 0;
        } else {
            h = *(p->mWidths + b - 32);
            if (h == 0) {
                h = 3;
            }
        }
    } else {
        p = mFont;
        h = p->mCellWidth;
    }
    if (d + h <= f && e + p->mGlyphHeight <= g) {
        DrawMessageGlyph(this, b);
        if (c == 0) {
            s32 i = func_02099d5c_inline(this, b);
            mPenX = mPenX + (s8) (mUnk_57 + i);
        }
    }
}

void MessageWindow::Reset() {
    MessageBitmap::Reset();
    u8 b = mUnk_50;
    mPenX = mUnk_4f;
    mPenY = b;
    func_02099e88(mUnk_e8);
    mUnk_e8 = 0;
    mUnk_ec = 0;
    func_02099388(this);
    mUnk_4d |= 1;
}

void MessageWindow::func_02099cc0() {
    u8 b = mPenY;
    s32 c = mTileHeight << 3;
    s32 d = mFont->mGlyphHeight;
    s32 e = b + d;
    s32 f = c - e;
    if (f < d) {
        s32 g = mUnk_50;
        s32 h = mUnk_58 + (g + d);
        s32 i = c - h;
        ScrollMessageRows(this, g, h, i, c - i);
        mPenX = mUnk_4f;
        mPenY = b;
    } else {
        s32 g = mUnk_58 + e;
        mPenX = mUnk_4f;
        mPenY = g;
    }
}

void func_02099c90(MessageWindow *a, u8 b, u8 c) {
    a->mUnk_4f = b;
    a->mUnk_50 = c;
    s32 d = a->mPenX;
    s32 e = a->mPenY;
    if (d < a->mUnk_4f) {
        d = a->mUnk_4f;
    }
    if (e < a->mUnk_50) {
        e = a->mUnk_50;
    }
    a->mPenX = d;
    a->mPenY = e;
}

void MessageWindow::func_02099bd8(s32 b) {
    switch (b) {
        case 0: {
            Unk0209a610B c = data_020df178;
            mUnk_a0.mUnk_00 = c.mUnk_00;
            mUnk_a0.mUnk_04 = c.mUnk_04;
            mUnk_a0.mUnk_08 = c.mUnk_08;
            break;
        }
        case 1: {
            Unk0209a610B c = data_020df160;
            mUnk_a0.mUnk_00 = c.mUnk_00;
            mUnk_a0.mUnk_04 = c.mUnk_04;
            mUnk_a0.mUnk_08 = c.mUnk_08;
            break;
        }
        case 2: {
            Unk0209a610B c = data_020df190;
            mUnk_a0.mUnk_00 = c.mUnk_00;
            mUnk_a0.mUnk_04 = c.mUnk_04;
            mUnk_a0.mUnk_08 = c.mUnk_08;
            break;
        }
        default: {
            Unk0209a610B c = data_020df19c;
            mUnk_a0.mUnk_00 = c.mUnk_00;
            mUnk_a0.mUnk_04 = c.mUnk_04;
            mUnk_a0.mUnk_08 = c.mUnk_08;
            break;
        }
    }
}

#pragma thumb off

#pragma thumb on

void MessageWindow::func_02099b80(s32 b, s32 c) {
    if (c != 0 && c < mUnk_55) {
        mUnk_53 = c;
    }
    s32 d = b * 2;
    if (d != 0 && d < mUnk_56) {
        mUnk_54 = d;
    }
    if (mUnk_52 != 0) {
        mUnk_52 = 25 - (mUnk_54 + 2);
    }
    mUnk_4d |= 1;
}
#pragma thumb off

#pragma thumb on

void func_02099b40(MessageWindow *a, u32 b) {
    a->func_0209a2b0(1);
    a->mUnk_4e = b;
    func_02098e70(data_020f4754, a, 1);
    a->func_0209a314(a->mUnk_53, a->mUnk_54);
    a->func_0209a0ac();
}

#pragma thumb off

#pragma thumb on

struct Unk02099404A {
    /* 00 */ u32 mUnk_00[3];
};

static inline s32 func_02099404_inline(UnkStruct_020f1878 *p) {
    Unk02001af4 *q = &p->mUnk_38;
    return func_02001af4(q) & func_02001b84(q);
}

void MessageWindow::func_02099404() {
    Unk02099404A h1;
    Unk02099404A h2;
    s32 e = 0;
    s32 d = 0;
    s32 t;
    s32 c;
    s32 b;
    s32 h;
    Unk02001af4 *p;
    if (mUnk_8e == (u16) (3 - gGameData->mUnk_0000) &&
        (p = &data_020f1878->mUnk_38, (func_02001af8(p) & func_02001b84(p)) != 0)) {
        if (mUnk_5b != 0 && mUnk_5a < 250) {
            mUnk_5a++;
            if (mUnk_5a == 1) {
                AddStat(gPlayStats, 0x11000010, 1);
            }
        }
    } else {
        mUnk_5a = 0;
        mUnk_5b = 1;
    }
    Unk0209a610B f = data_020df154;
    Unk0209a610B g = data_020df148;
    while (mUnk_8c == 0) {
        c = *mUnk_88;
        switch (c) {
            case 0:
                t = func_02099404_inline(data_020f1878) ? 1 : 0;
                if (e != 0) {
                    t = 0;
                }
                if (t != 0) {
                    mUnk_88 = 0;
                    if (mUnk_f6 != 0) {
                        UnkStruct_020b7ac8 *h = &mUnk_f8;
                        h->func_v2(mUnk_f6);
                    }
                    c = mUnk_4c;
                    if (c == 3 || c == 5 || c == 6) {
                        mUnk_4d = mUnk_4d | 8;
                    } else {
                        mUnk_4d = mUnk_4d | 2;
                    }
                } else {
                    d = 1;
                }
                mUnk_8c = 1;
                break;
            case 10:
                func_02099cc0();
                if (mUnk_5a < 1 && mUnk_8e != 0) {
                    mUnk_8c = mUnk_90;
                }
                break;
            case 12:
                Reset();
                break;
            case 13:
                b = mPenX;
                h = mPenY;
                b += mUnk_51 * 8 + 8;
                h += mUnk_52 * 8 + 9;
                func_02099ea4(1, b, h, 1);
                t = func_02099404_inline(data_020f1878) ? 1 : 0;
                if (t != 0) {
                    func_02099e88(mUnk_e8);
                    mUnk_e8 = 0;
                    mUnk_ec = 0;
                    if (mUnk_f4 != 0) {
                        UnkStruct_020b7ac8 *h = &mUnk_f8;
                        h->func_v2(mUnk_f4);
                    }
                    mUnk_5b = 0;
                } else {
                    d = 1;
                }
                mUnk_8c = 1;
                break;
            case 24:
                d = 1;
                mUnk_8c = 1;
                mUnk_4d = mUnk_4d | 8;
                break;
            case 4:
                if (mUnk_92 == 0) {
                    mUnk_92 = mUnk_8e;
                }
                mUnk_8e = 0;
                SetMessageColors(this, mUnk_a0);
                break;
            case 5:
                mUnk_8e = mUnk_92;
                mUnk_92 = 0;
                SetMessageColors(this, mUnk_94);
                break;
            case 6:
                mUnk_88 = mUnk_88 + 1;
                mUnk_8c = *mUnk_88 << 4;
                break;
            case 7:
                mUnk_88 = mUnk_88 + 1;
                mUnk_8e = *mUnk_88;
                mUnk_8c = 1;
                break;
            case 0xff0b:
                mUnk_8e = 3 - gGameData->mUnk_0000;
                break;
            case 0xff0c:
                mUnk_88 = mUnk_88 + 1;
                b = mPenX;
                h = mPenY;
                b += mUnk_51 * 8 + 8;
                h += mUnk_52 * 8 + 9;
                func_02099ea4(*mUnk_88, b, h, 0);
                mPenX = mPenX + 16;
                if (mUnk_5a < 1) {
                    mUnk_8c = mUnk_8e;
                }
                break;
            case 0xff0d:
                mUnk_88 = mUnk_88 + 1;
                PlaySharedStream((u8 *) this + 0x108, *mUnk_88, 0);
                break;
            case 11:
            case 0xff08:
                mUnk_88 = mUnk_88 + 1;
                func_020a5b90(*mUnk_88);
                break;
            case 8:
            case 0xff09:
                mUnk_88 = mUnk_88 + 1;
                break;
            case 9:
            case 0xff0a:
                mUnk_88 = mUnk_88 + 1;
                break;
            case 0xff01:
                SetMessageColors(this, *(Unk0209a610B *) &data_020df1a8);
                break;
            case 0xff02:
                SetMessageColors(this, *(Unk0209a610B *) &data_020df1b4);
                break;
            case 0xff03:
                SetMessageColors(this, *(Unk0209a610B *) &data_020df1c0);
                break;
            case 0xff04:
                SetMessageColors(this, *(Unk0209a610B *) &data_020df1cc);
                break;
            case 0xff05:
                SetMessageColors(this, mUnk_94);
                break;
            case 0xff06:
                h1 = *(Unk02099404A *) &f;
                mUnk_a0 = *(Unk0209a610B *) &h1;
                break;
            case 0xff07:
                h2 = *(Unk02099404A *) &g;
                mUnk_a0 = *(Unk0209a610B *) &h2;
                break;
            case 0xff10:
                mUnk_88 = mUnk_88 + 1;
                func_02099104(this, *mUnk_88);
                break;
            case 0xfff0: {
                u16 **h = &mUnk_88;
                mUnk_88 = mUnk_88 + 1;
                func_02099390(this, h);
                mUnk_8c = 1;
                break;
            }
            case 0xfff1: {
                u8 *q;
                mUnk_88 = mUnk_88 + 1;
                h = mPenY;
                b = mPenX;
                mUnk_f0[*mUnk_88 * 2] = b;
                q = &mUnk_f0[*mUnk_88 * 2];
                q[1] = h;
                break;
            }
            case 0xfff2:
                mUnk_88 = mUnk_88 + 1;
                {
                    u8 *q = (u8 *) this + *mUnk_88 * 2;
                    h = q[0xf1];
                    b = q[0xf0];
                    mPenX = b;
                    mPenY = h;
                }
                break;
            case 0xfff4:
                mUnk_88 = mUnk_88 + 1;
                func_02019144(gGameData->mPlayerRecords + gGameData->mUnk_56e6[0], *mUnk_88);
                break;
            case 0xfff5: {
                u32 h;
                mUnk_88 = mUnk_88 + 1;
                h = *mUnk_88 | 0x100000;
                mUnk_88 = mUnk_88 + 1;
                SetVariable(gMissionState, h, *mUnk_88);
                break;
            }
            case 2:
            case 3:
                break;
            default:
                func_02099d5c(c, 0);
                e = e + 1;
                if (mUnk_5a < 1) {
                    mUnk_8c = mUnk_8e;
                } else if (mUnk_8e != 0) {
                    mUnk_8c = 1;
                }
                break;
        }
        if (d == 0 && mUnk_88 != 0) {
            mUnk_88 = mUnk_88 + 1;
        }
    }
    mUnk_8c--;
    if (e != 0) {
        func_020991c4(this);
        mUnk_4d = mUnk_4d | 1;
    }
}

const Unk0209a610B data_020df1c0 = {3, 5, 15};
const Unk0209a610B data_020df1a8 = {2, 5, 15};
const Unk0209a610B data_020df1b4 = {4, 5, 15};
const Unk0209a610B data_020df1cc = {6, 7, 15};

#pragma thumb off

#pragma thumb on

void func_02099390(MessageWindow *a, u16 **b) {
    a->mUnk_db = **b;
    *b = *b + 1;
    a->mUnk_da = 0;
    a->mUnk_dc = 0;
    a->mUnk_e0 = a->mPenX;
    a->mUnk_e4 = a->mPenY;
    a->mUnk_d8 = 0;
    while (**b != 0xfff3) {
        a->mUnk_ac[a->mUnk_d8++] = **b;
        *b = *b + 1;
    }
    a->mUnk_dd = 1;
}

void func_02099388(MessageWindow *a) {
    a->mUnk_dd = 0;
}

static inline s32 func_02099278_inline(MessageWindow *a, s32 g) {
    s32 h;
    if ((a->mFlags & MESSAGE_BITMAP_PROPORTIONAL) != 0) {
        FontData *p = a->mFont;
        if (g < 32) {
            h = 0;
        } else {
            h = *(p->mWidths + g - 32);
            if (h == 0) {
                h = 3;
            }
        }
    } else {
        h = a->mFont->mCellWidth;
    }
    return h;
}

void func_02099278(MessageWindow *a) {
    u8 b;
    u8 c;
    s32 d;
    s32 e;
    s32 f;
    if (a->mUnk_da == 0) {
        b = a->mPenX;
        c = a->mPenY;
        e = a->mUnk_e4;
        d = a->mUnk_e0;
        a->mPenX = d;
        a->mPenY = e;
        a->mUnk_dc ^= 1;
        if (a->mUnk_dc != 0) {
            for (f = 0; f < a->mUnk_d8; f++) {
                a->func_02099d5c(a->mUnk_ac[f], 0);
            }
        } else {
            for (f = 0; f < a->mUnk_d8; f++) {
                EraseMessageGlyph(a, a->mUnk_ac[f]);
                a->mPenX = a->mPenX + (s8) (a->mUnk_57 + func_02099278_inline(a, a->mUnk_ac[f]));
            }
        }
        a->mUnk_da = a->mUnk_db;
        func_020991c4(a);
        a->mUnk_4d |= 1;
        if (b != a->mUnk_e0 || c != a->mUnk_e4) {
            a->mPenX = b;
            a->mPenY = c;
        }
    }
    a->mUnk_da = a->mUnk_da - 1;
}

void func_02099220(MessageWindow *a) {
    if (a->mUnk_88 != 0 && (a->mUnk_4d & 8) <= 0) {
        if ((a->mUnk_4d & 0x10) == 0) {
            a->mUnk_4d |= 0x10;
            func_02099b40(a, a->mUnk_4e);
        }
        a->func_02099404();
        if (a->mUnk_dd == 1) {
            func_02099278(a);
        }
    }
}

void func_020991c4(MessageWindow *a) {
    void *b = a->mPixels;
    u32 c = a->GetPixelsSize();
    u8 d;
    DC_FlushRange(a->mUnk_6c, 32);
    d = a->mUnk_4e;
    data_020eda40[d][1]((s32) a->mUnk_6c, GetBlockOffset(a->mUnk_68), 32);
    DC_FlushRange(b, c);
    d = a->mUnk_4e;
    data_020eda40[d][1]((s32) b, GetBlockOffset(a->mUnk_64), c);
}

void func_02099128(MessageWindow *a, u16 *b) {
    if ((a->mUnk_4d & 2) <= 0 || (a->mUnk_4d & 0x40) > 0) {
        u8 c = a->mUnk_4e;
        s32 g;
        s32 f;
        Unk020f4754 *d = data_020f4754;
        u32 h = (GetBlockOffset(a->mUnk_64) << 11) >> 16;
        u16 e = h + (func_02098ad4(d, c, a->mUnk_59) << 12);
        for (f = a->mUnk_52; f < a->mUnk_52 + a->mUnk_54; f++) {
            for (g = a->mUnk_51; g < a->mUnk_51 + a->mUnk_53; g++) {
                b[g + f * 32] = e++;
            }
        }
    }
}

void func_02099104(MessageWindow *a, u32 b) {
    if (a->mUnk_70 != b) {
        a->mUnk_70 = b;
        if ((a->mUnk_4d & 0x10) != 0) {
            a->func_0209a0ac();
        }
    }
}

void func_02098ffc(MessageWindow *a, u16 *b) {
    u32 c;
    u32 l;
    u16 d;
    s32 k;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    s32 m;
    if (a->mUnk_70 != 0 && ((a->mUnk_4d & 2) <= 0 || (a->mUnk_4d & 0x40) > 0)) {
        c = (*a->mUnk_84)->mStart >> 5;
        l = (GetBlockOffset(a->mUnk_80) << 11) >> 16;
        d = l + (c << 12);
        e = a->mUnk_51 - 1;
        f = a->mUnk_52 - 1;
        g = a->mUnk_53 + 1;
        h = a->mUnk_54 + 1;
        b[e + f * 32] = d;
        b[g + (e + f * 32)] = d + 2;
        b[e + (f + h) * 32] = d + 6;
        b[g + (e + (f + h) * 32)] = d + 8;
        for (k = a->mUnk_52; k < a->mUnk_52 + a->mUnk_54; k++) {
            b[e + k * 32] = d + 3;
            b[g + (e + k * 32)] = d + 5;
        }
        for (m = a->mUnk_51; m < a->mUnk_51 + a->mUnk_53; m++) {
            b[m + f * 32] = d + 1;
            b[m + (f + h) * 32] = d + 7;
        }
    }
}

Unk020f4754 *func_02098fac(Unk020f4754 *a) {
    s32 i;
    ResetMessageArgs(a);
    data_020f4754 = a;
    for (i = 0; i < 8; i++) {
        a->mUnk_34[i] = 0;
    }
    a->mUnk_54 = 0;
    a->mUnk_5c = 0;
    a->mUnk_58 = 0;
    a->mUnk_60 = 0;
    a->mUnk_2c = (u16 *) func_020b20e8(0x800);
    a->mUnk_30 = 0;
    a->mUnk_64 = 0;
    func_02098da8(a, 1);
    a->mUnk_68 = 0;
    func_02098da8(a, 0);
    return a;
}

Unk020f4754 *func_02098f18(Unk020f4754 *a) {
    s32 i;
    for (i = 0; i < 8; i++) {
        MessageWindow *b = a->mUnk_34[i];
        if (b != 0) {
            delete b;
        }
        a->mUnk_34[i] = 0;
    }
    func_020b20b0(a->mUnk_2c);
    if (a->mUnk_54 != 0) {
        FreeRangeBlock(gRangeAllocator, a->mUnk_54);
    }
    if (a->mUnk_5c != 0) {
        FreeRangeBlock(gRangeAllocator, a->mUnk_5c);
    }
    if (a->mUnk_58 != 0) {
        FreeRangeBlock(gRangeAllocator, a->mUnk_58);
    }
    if (a->mUnk_60 != 0) {
        FreeRangeBlock(gRangeAllocator, a->mUnk_60);
    }
    if (a->mUnk_64 != 0) {
        func_020b20b0(a->mUnk_64);
    }
    if (a->mUnk_68 != 0) {
        func_020b20b0(a->mUnk_68);
    }
    data_020f4754 = 0;
    return a;
}

void func_02098e70(Unk020f4754 *a, MessageWindow *b, s32 c) {
    s32 i;
    if (IsMainScreenBg(b->mUnk_4e) != 0) {
        if (a->mUnk_54 == 0) {
            a->mUnk_54 = AllocInRange(gRangeAllocator, 32, 1);
            QueueCallThreeArgs(gCallQueue, 54, (s32) func_02098da8(a, 1), (*a->mUnk_54)->mStart, 32);
        }
    } else if (a->mUnk_5c == 0) {
        a->mUnk_5c = AllocInRange(gRangeAllocator, 32, 0);
        QueueCallThreeArgs(gCallQueue, 103, (s32) func_02098da8(a, 1), (*a->mUnk_5c)->mStart, 32);
    }
    if (c == 0) {
        for (i = 0; i < 8; i++) {
            if (a->mUnk_34[i] == 0) {
                a->mUnk_34[i] = b;
                break;
            }
        }
    }
}

static inline s32 func_02098da8_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

void *func_02098da8(Unk020f4754 *a, s32 b) {
    CompressibleFile f;
    void *c;
    InitFile(&f);
    if (b != 0) {
        if (a->mUnk_64 == 0) {
            OpenCompressibleFile(&f, "window/msgwin_font_n.dat");
            a->mUnk_64 = func_020b20e8(GetFileDataSize(&f) / 2 * 2);
            ReadFileData(&f, a->mUnk_64, 0);
            DC_FlushRange(a->mUnk_64, GetFileDataSize(&f));
        }
        c = a->mUnk_64;
        if (func_02098da8_inline(&f) != 0) {
            FS_CloseFile(&f);
        }
        return c;
    }
    if (a->mUnk_68 == 0) {
        OpenCompressibleFile(&f, "window/msgwin_font_b.dat");
        a->mUnk_68 = func_020b20e8(GetFileDataSize(&f) / 2 * 2);
        ReadFileData(&f, a->mUnk_68, 0);
        DC_FlushRange(a->mUnk_68, GetFileDataSize(&f));
    }
    c = a->mUnk_68;
    if (func_02098da8_inline(&f) != 0) {
        FS_CloseFile(&f);
    }
    return c;
}

HeapBlock **func_02098d78(Unk020f4754 *a, u32 b) {
    if (IsMainScreenBg(b) != 0) {
        return AllocInRange(gRangeAllocator, 32, 1);
    }
    return AllocInRange(gRangeAllocator, 32, 0);
}

void func_02098d1c(Unk020f4754 *a, s32 b, u32 c) {
    s32 e;
    s32 f;
    u16 *d;
    s32 g;
    s32 h;
    Unk020eda40 *i;
    d = a->mUnk_2c;
    e = 0;
    f = e;
    i = &data_020eda40[b][0];
    for (; f < 0x400; f++) {
        if (e == 0) {
            if (c != d[f]) {
                e = 1;
                h = 1;
                g = f;
            }
        } else if (c == d[f]) {
            (*i)((s32) (d + g), g * 2, h * 2);
            e = 0;
        } else {
            h++;
        }
    }
}

void func_02098b48(Unk020f4754 *a) {
    s32 b;
    s32 c;
    u32 k;
    u16 r[2];
    s32 d = -1;
    s32 e;
    s32 f;
    for (b = 0; b < 8; b++) {
        if (a->mUnk_34[b] != 0) {
            func_02099220(a->mUnk_34[b]);
        }
    }
    for (e = 0; e < 8; e++) {
        MessageWindow *g = a->mUnk_34[e];
        if (g != 0 && (g->mUnk_4d & 1) != 0 && g->mUnk_64 != 0) {
            d = g->mUnk_4e;
            c = e;
            break;
        }
    }
    if (d != -1) {
        MessageWindow **h = &a->mUnk_34[c];
        *(u16 *) r = GetBlockOffset((*h)->mUnk_68) >> 5;
        MIi_CpuClear16(r[0], a->mUnk_2c, 0x800);
        for (f = 0; f < 8; f++) {
            MessageWindow *g = a->mUnk_34[f];
            if (g != 0 && g->mUnk_64 != 0 && d == g->mUnk_4e) {
                func_02099128(g, a->mUnk_2c);
                func_02098ffc(a->mUnk_34[f], a->mUnk_2c);
                a->mUnk_34[f]->mUnk_4d &= ~1;
                a->mUnk_34[f]->mUnk_4d &= ~0x40;
            }
        }
        DC_FlushRange(a->mUnk_2c, 0x800);
        if (a->mUnk_30 == 0) {
            data_020eda40[d][0]((s32) a->mUnk_2c, 0, 0x800);
        } else {
            k = (GetBlockOffset((*h)->mUnk_68) << 11) >> 16;
            func_02098d1c(a, d, k);
        }
        if (a->mUnk_54 != 0) {
            QueueCallThreeArgs(gCallQueue, 54, (s32) func_02098da8(a, 1), d = (*a->mUnk_54)->mStart, 32);
        }
        if (a->mUnk_58 != 0) {
            QueueCallThreeArgs(gCallQueue, 54, (s32) func_02098da8(a, 0), d = (*a->mUnk_58)->mStart, 32);
        }
        if (a->mUnk_5c != 0) {
            QueueCallThreeArgs(gCallQueue, 103, (s32) func_02098da8(a, 1), d = (*a->mUnk_5c)->mStart, 32);
        }
        if (a->mUnk_60 != 0) {
            QueueCallThreeArgs(gCallQueue, 103, (s32) func_02098da8(a, 0), d = (*a->mUnk_60)->mStart, 32);
        }
    }
    for (f = 0; f < 8; f++) {
        MessageWindow *g = a->mUnk_34[f];
        if (g != 0 && (g->mUnk_4d & 4) > 0) {
            delete g;
            a->mUnk_34[f] = 0;
        }
    }
}

u32 func_02098ad4(Unk020f4754 *a, u32 b, s32 c) {
    if (IsMainScreenBg(b) != 0) {
        if (c != 0) {
            return (*a->mUnk_54)->mStart >> 5;
        }
        if (a->mUnk_58 == 0) {
            func_02098da8(a, c);
            a->mUnk_58 = func_02098d78(a, b);
        }
        return (*a->mUnk_58)->mStart >> 5;
    }
    if (c != 0) {
        return (*a->mUnk_5c)->mStart >> 5;
    }
    if (a->mUnk_60 == 0) {
        func_02098da8(a, c);
        a->mUnk_60 = func_02098d78(a, b);
    }
    return (*a->mUnk_60)->mStart >> 5;
}

#pragma thumb off

#pragma thumb on

void func_02098ab4(Unk020f4754 *a, MessageWindow *b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_34[i] == b) {
            a->mUnk_34[i] = 0;
        }
    }
}

MessageWindow *func_02098a8c(Unk020f4754 *a, u8 b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        MessageWindow *p = a->mUnk_34[i];
        if (p != 0 && b == p->mUnk_4c) {
            return p;
        }
    }
    return 0;
}

#pragma thumb off

#pragma thumb on

void func_02098a58(Unk020f4754 *a, s32 b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        MessageWindow *c = a->mUnk_34[i];
        if (c != 0 && b == c->mUnk_4e) {
            c->mUnk_4d |= 0x40;
        }
    }
}

s32 func_02098a3c(Unk020f4754 *a, MessageWindow *b) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (a->mUnk_34[i] == b) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb off
