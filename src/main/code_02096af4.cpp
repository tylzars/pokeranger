#include "main/code_02096af4.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_0201c968.h"
#include "main/code_0201cf50.h"
#include "main/code_0201cf54.h"
#include "main/code_0206fd84.h"
#include "main/code_02029d60.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_0202a088.h"
#include "main/code_02096248.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b447c.h"
#include "main/code_020b45b8.h"
#include "main/code_020b46d8.h"
#include "cpu_copy_fill_2.h"
#include "code_020c4fd4.h"
#include "code_020cbe2c.h"
#include "file_archive_access_7.h"
#include "main/code_0201ce4c.h"
#include "main/code_02096674.h"
#include "main/code_020b44a0.h"
#include "main/code_02029e68.h"
#include "main/code_0201cff4.h"

UnkStruct_02096d18 *data_020f4744;

static Unk020ebd00 data_020ebd00[] = {
    {0, "font10x11.dat", "ptbl10x11.dat", 10, 14},
};

static inline s32 func_02097160_inline(CompressibleFile *compressibleFile) {
    return (compressibleFile->mStat & 0x10) != 0 ? 1 : 0;
}

KeyWaitObj::KeyWaitObj() : ObjBase(0, 0) {
    LoadDataFile("obj_next_msg.dat");
    mUnk_50 = (s32) FindDesc("standObjDesc");
    func_02097aa8(this, 1);
    Vec3 v;
    SetVec(&v, 0x100, 0x100, 0x800);
    SetObjPositionVec(this, &v);
}

void func_02097aa8(KeyWaitObj *a, s32 b) {
    SetObjParked(a, b);
    if (b == 0) {
        SetObjDesc(a, a->mUnk_50, 1, 1);
    } else {
        FreeObjCharsVram(a);
        FreeObjPaletteVram(a);
    }
}

MsgWindow::MsgWindow()
    : mUnk_004(0), mUnk_008(0), mUnk_00c(0), mUnk_624(0), mUnk_628(), mUnk_64c(0), mUnk_64d(0), mUnk_a50(-1),
      mUnk_a56(0), mUnk_a58(0), mUnk_a5e(0), mUnk_a60(0) {}

MsgWindow::~MsgWindow() {
    if (mUnk_624 != 0) {
        if (mUnk_010 < 4) {
            func_0201c970(gRegionAllocator, &mUnk_624->mNode);
        } else {
            func_0201c968(gRegionAllocator, &mUnk_624->mNode);
        }
    }
}

void func_020978d4(MsgWindow *a) {
    if (a->mUnk_a50 != -1) {
        Unk02001af4 *p = &gInputMgr->mUnk_1c;
        if ((GetHeldKeys(p) & GetTouchOrKeyMask(p)) != 0) {
            if (a->mUnk_a60 < 10) {
                a->mUnk_a60 = a->mUnk_a60 + 1;
            } else {
                a->mUnk_a54 = 0;
            }
        } else {
            a->mUnk_a60 = 0;
        }
        if (a->mUnk_a54 != 0) {
            a->mUnk_a54 = a->mUnk_a54 - 1;
            return;
        }
        if (a->mUnk_628.mScrollRemaining != 0) {
            ScrollRemainingTextRows(&a->mUnk_628);
            a->mUnk_64d = 1;
            return;
        }
        if (a->mUnk_a5e != 0) {
            func_02096d84(data_020f4744, a);
            return;
        }
        while (a->mUnk_a54 == 0 && a->mUnk_a50 != -1 && func_02097738(a) == 0 && a->mUnk_a5e == 0) {
            func_0209762c(a);
        }
    } else {
        a->mUnk_a60 = 0;
    }
}

void func_02097838(MsgWindow *msgWindow) {
    if (msgWindow->mUnk_64d != 0) {
        DC_FlushRange(msgWindow->mUnk_628.mPixels, msgWindow->mUnk_628.mPixelsSize);
        u32 *p = msgWindow->mUnk_628.mPixels;
        msgWindow->mUnk_a68(p, func_02097604(msgWindow), msgWindow->mUnk_628.mPixelsSize);
        msgWindow->mUnk_64d = 0;
    }
    if (msgWindow->mUnk_64c != 0) {
        s32 i;
        DC_FlushRange(msgWindow->mUnk_024, func_02097614(msgWindow));
        for (i = 0; i < msgWindow->mUnk_014; i++) {
            msgWindow->mUnk_a64(&msgWindow->mUnk_024[msgWindow->mUnk_013 * i], i * 64 + func_02097620(msgWindow),
                                msgWindow->mUnk_013 * 2);
        }
        msgWindow->mUnk_64c = 0;
    }
}

void func_0209782c(MsgWindow *a, u8 b, u8 c) {
    a->mUnk_011 = b;
    a->mUnk_012 = c;
    func_02097808(a);
}

void func_02097808(MsgWindow *a) {
    func_02097778(a);
    a->func_v2();
    func_02097598(a);
    a->mUnk_64c = 1;
}

void func_020977d0(MsgWindow *a) {
    func_020977b0(a);
    if (a->mUnk_624 != 0) {
        if (a->mUnk_010 < 4) {
            func_0201c970(gRegionAllocator, &a->mUnk_624->mNode);
        } else {
            func_0201c968(gRegionAllocator, &a->mUnk_624->mNode);
        }
        a->mUnk_624 = 0;
    }
}

void func_020977b0(MsgWindow *a) {
    MI_CpuFill8(a->mUnk_024, 0, func_02097614(a));
    a->mUnk_64c = 1;
}

void func_02097794(MsgWindow *a, s32 b) {
    PrintChar(&a->mUnk_628, b);
    a->mUnk_64d = 1;
}

void func_02097778(MsgWindow *a) {
    ClearTextBuffer(&a->mUnk_628);
    a->mUnk_64d = 1;
}

void func_02097768(MsgWindow *a) {
    PrintTextNewline(&a->mUnk_628);
}

void func_0209774c(MsgWindow *a) {
    ScrollRemainingTextRows(&a->mUnk_628);
    a->mUnk_64d = 1;
}

s32 func_02097738(MsgWindow *a) {
    if (a->mUnk_628.mScrollRemaining != 0) {
        return 1;
    }
    return 0;
}

s32 func_02097724(MsgWindow *a) {
    return a->mUnk_a50 != -1;
}

void func_02097718(MsgWindow *a) {
    a->mUnk_a5e = 0;
}

void func_02097708(MsgWindow *a, u8 b, u8 c, u8 d) {
    SetTextColors(&a->mUnk_628, b, c, d);
}

u32 func_020976f4(MsgWindow *a) {
    s32 t = (a->mUnk_011 + a->mUnk_017) * 8;
    return t + a->mUnk_628.mPenX;
}

u32 func_020976e0(MsgWindow *a) {
    s32 t = (a->mUnk_012 + a->mUnk_018) * 8;
    return t + a->mUnk_628.mPenY;
}

void func_0209762c(MsgWindow *a) {
    u16 v = a->mUnk_64e[a->mUnk_a50];
    switch (v) {
        case 0:
            a->mUnk_a50 = -1;
            return;
        case 10:
            func_02097768(a);
            a->mUnk_a54 = a->mUnk_a56;
            a->mUnk_a50 = a->mUnk_a50 + 1;
            return;
        case 12:
            func_02097778(a);
            a->mUnk_a50 = a->mUnk_a50 + 1;
            return;
        case 13:
            a->mUnk_a5e = 1;
            a->mUnk_a50 = a->mUnk_a50 + 1;
            return;
    }
    PrintChar(&a->mUnk_628, v);
    a->mUnk_64d = 1;
    a->mUnk_a54 = a->mUnk_a58;
    a->mUnk_a50 = a->mUnk_a50 + 1;
}

u32 func_02097620(MsgWindow *a) {
    return (a->mUnk_011 + (a->mUnk_012 << 5)) * 2;
}

u32 func_02097614(MsgWindow *a) {
    return a->mUnk_014 * a->mUnk_013 * 2;
}

u32 func_02097604(MsgWindow *a) {
    return GetBlockOffset(a->mUnk_624);
}

u32 func_020975ec(MsgWindow *a) {
    return (GetBlockOffset(a->mUnk_624) << 11) >> 16;
}

void func_02097598(MsgWindow *a) {
    u16 v = (a->mUnk_a5a << 12) + func_020975ec(a);
    s32 i;
    s32 j;
    for (i = 0; i < a->mUnk_016; i++) {
        for (j = 0; j < a->mUnk_015; j++) {
            a->mUnk_024[a->mUnk_017 + (j + a->mUnk_013 * (i + a->mUnk_018))] = v;
            v = v + 1;
        }
    }
}

void MsgWindow::func_v2() {
    if (mUnk_020 != 0) {
        u16 e = mUnk_a5c + (mUnk_a5a << 12);
        s32 w = mUnk_013 - 1;
        s32 h = (mUnk_014 - 1) * mUnk_013;
        mUnk_024[0] = e;
        mUnk_024[w] = e + 2;
        mUnk_024[h] = e + 6;
        mUnk_024[h + w] = e + 8;
        u16 f = e + 7;
        s32 i;
        for (i = 1; i < w; i++) {
            mUnk_024[i] = e + 1;
            mUnk_024[h + i] = f;
        }
        s32 j = 1;
        s32 g = e + 3;
        s32 k = e + 5;
        for (; j < mUnk_014 - 1; j++) {
            mUnk_024[j * mUnk_013] = (u16) g;
            mUnk_024[w + j * mUnk_013] = (u16) k;
        }
    }
}

FontData *func_02097440(FontData **a, s32 b) {
    if (a[b] == 0) {
        CompressibleFile f;
        Unk020ebd00 *e = data_020ebd00;
        s32 i;
        FontData *r;
        for (i = 0; i < 1; i++) {
            Unk020ebd00 *h = &data_020ebd00[i];
            if (b == h->mUnk_00) {
                e = h;
                break;
            }
        }
        r = new FontData;
        if (r != 0) {
            u8 d = e->mUnk_0d;
            const char *s = e->mUnk_08;
            const char *u = e->mUnk_04;
            u32 n;
            r->mCellWidth = e->mUnk_0c;
            r->mGlyphHeight = d;
            InitAndOpenFile(&f, u);
            n = GetFileDataSize(&f);
            r->mGlyphs = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mGlyphs, 0);
            DC_FlushRange(r->mGlyphs, n);
            OpenCompressibleFile(&f, s);
            n = GetFileDataSize(&f);
            r->mWidths = (u8 *) AllocBlock(n);
            ReadFileData(&f, r->mWidths, 0);
            DC_FlushRange(r->mWidths, n);
            if (func_02097160_inline(&f) != 0) {
                FS_CloseFile(&f);
            }
        }
        a[b] = r;
    }
    return a[b];
}

UnkStruct_02096d18::UnkStruct_02096d18()
    : mUnk_000(0x400), mUnk_524(), mUnk_528(0), mUnk_52c(), mUnk_f98(0), mUnk_10bc(0), mUnk_1108(0), mUnk_1110(0),
      mUnk_1114(0), mUnk_1118(), mUnk_35e0(0) {
    data_020f4744 = this;
    mUnk_35e0 = new KeyWaitObj;
    func_02096d18(this);
}

UnkStruct_02096d18::~UnkStruct_02096d18() {
    while (mUnk_1110 != 0) {
        func_02096dbc(this, mUnk_1110);
    }
    func_02096ec8(this);
    if (mUnk_35e0 != 0) {
        delete mUnk_35e0;
    }
    data_020f4744 = 0;
}

void func_020972dc(UnkStruct_02096d18 *a) {
    func_02097160(a, 1);
}

void func_02097160(UnkStruct_02096d18 *a, s32 b) {
    CompressibleFile f1;
    CompressibleFile f2;
    CompressibleFile f3;
    if (b != 0 && b != a->mUnk_f98) {
        a->mUnk_f98 = b;
        if (b >= 16) {
            b = 1;
        }
        const char *p[16] = {
            "",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin1_cg.dat",
            "window/msgwin2_cg.dat",
            "window/msgwin3_cg.dat",
            "window/msgwin4_cg.dat",
            "window/msgwin5_cg.dat",
            "window/msgwin6_cg.dat",
            "window/msgwin7_cg.dat",
            "window/msgwin8_cg.dat",
            "window/msgwin9_cg.dat",
            "window/msgwin10_cg.dat",
        };
        InitAndOpenFile(&f1, p[b]);
        ReadFileData(&f1, a->mUnk_f9c, 0x120);
        if (func_02097160_inline(&f1) != 0) {
            FS_CloseFile(&f1);
        }
        const char *q[16] = {
            "",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin1_cl.dat",
            "window/msgwin2_cl.dat",
            "window/msgwin3_cl.dat",
            "window/msgwin4_cl.dat",
            "window/msgwin5_cl.dat",
            "window/msgwin6_cl.dat",
            "window/msgwin7_cl.dat",
            "window/msgwin8_cl.dat",
            "window/msgwin9_cl.dat",
            "window/msgwin10_cl.dat",
        };
        s32 r[16] = {
            0, 0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        };
        InitAndOpenFile(&f2, q[b]);
        SeekFileFromStart(&f2, r[b] << 5);
        ReadFileData(&f2, a->mUnk_10c8, 0x20);
        OpenCompressibleFile(&f2, "window/msgmoji_cl.dat");
        ReadFileData(&f2, a->mUnk_10c8, 0);
        if (func_02097160_inline(&f2) != 0) {
            FS_CloseFile(&f2);
        }
        const char *s[16] = {
            "",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin1_b_cl.dat",
            "window/msgwin2_b_cl.dat",
            "window/msgwin3_b_cl.dat",
            "window/msgwin4_b_cl.dat",
            "window/msgwin5_b_cl.dat",
            "window/msgwin6_b_cl.dat",
            "window/msgwin7_b_cl.dat",
            "window/msgwin8_b_cl.dat",
            "window/msgwin9_b_cl.dat",
            "window/msgwin10_b_cl.dat",
        };
        s32 t[16] = {
            0, 0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        };
        InitAndOpenFile(&f3, s[b]);
        SeekFileFromStart(&f3, t[b] << 5);
        ReadFileData(&f3, a->mUnk_10e8, 0x20);
        OpenCompressibleFile(&f3, "window/msgmoji_b_cl.dat");
        ReadFileData(&f3, a->mUnk_10e8, 0);
        if (func_02097160_inline(&f3) != 0) {
            FS_CloseFile(&f3);
        }
    }
}

#pragma thumb off

void QueueSubBg3ScreenUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 108, source, offset, size);
}

void QueueSubBg2ScreenUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 107, source, offset, size);
}

void QueueSubBg1ScreenUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 106, source, offset, size);
}

void QueueSubBg0ScreenUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 105, source, offset, size);
}

void QueueBg1ScreenUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 57, source, offset, size);
}

void QueueBg0ScreenUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 56, source, offset, size);
}

void QueueSubBg3CharsUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 114, source, offset, size);
}

void QueueSubBg2CharsUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 113, source, offset, size);
}

void QueueSubBg1CharsUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 112, source, offset, size);
}

void QueueSubBg0CharsUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 111, source, offset, size);
}

void QueueBg1CharsUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 63, source, offset, size);
}

void QueueBg0CharsUpload(s32 source, s32 offset, s32 size) {
    QueueCallThreeArgs(gCallQueue, 62, source, offset, size);
}

#pragma thumb on

void func_02096ec8(UnkStruct_02096d18 *a) {
    if (a->mUnk_10bc != 0) {
        if (a->mUnk_10c4 < 4) {
            func_0201c970(gRegionAllocator, a->mUnk_10bc);
        } else {
            func_0201c968(gRegionAllocator, a->mUnk_10bc);
        }
        a->mUnk_10bc = 0;
    }
    if (a->mUnk_1108 != 0) {
        FreeRangeBlock(gRangeAllocator, a->mUnk_1108);
        a->mUnk_1108 = 0;
    }
}

void func_02096e40(UnkStruct_02096d18 *a) {
    MsgWindow *p;
    for (p = a->mUnk_1110; p != 0; p = p->mUnk_008) {
        func_020978d4(p);
    }
    UpdateMessageScript(&a->mUnk_1118);
    if (a->mUnk_1114 > 0) {
        if (func_02097724(&a->mUnk_52c) == 0) {
            a->mUnk_1114 = a->mUnk_1114 - 1;
        }
        return;
    }
    if (a->mUnk_528 != 0) {
        Unk02001af4 *q = &gInputMgr->mUnk_1c;
        if ((GetHeldKeys(q) & GetTouchOrKeyMask(q)) != 0) {
            func_020977d0(&a->mUnk_52c);
            a->mUnk_528 = 0;
        }
    }
}

void func_02096e24(UnkStruct_02096d18 *a) {
    MsgWindow *p;
    for (p = a->mUnk_1110; p != 0; p = p->mUnk_008) {
        func_02097838(p);
    }
}

void func_02096df4(UnkStruct_02096d18 *a, MsgWindow *b) {
    MsgWindow *p = a->mUnk_1110;
    if (p == 0) {
        a->mUnk_1110 = b;
        b->mUnk_008 = 0;
        b->mUnk_004 = b->mUnk_008;
    } else {
        while (p->mUnk_008 != 0) {
            p = p->mUnk_008;
        }
        b->mUnk_004 = p;
        p->mUnk_008 = b;
        b->mUnk_008 = 0;
    }
    b->mUnk_00c = 1;
}

void func_02096dbc(UnkStruct_02096d18 *a, MsgWindow *b) {
    if (b->mUnk_00c != 0) {
        if (b->mUnk_008 != 0) {
            b->mUnk_008->mUnk_004 = b->mUnk_004;
        }
        if (b->mUnk_004 != 0) {
            b->mUnk_004->mUnk_008 = b->mUnk_008;
        }
        if (b == a->mUnk_1110) {
            a->mUnk_1110 = b->mUnk_008;
        }
        b->mUnk_008 = 0;
        b->mUnk_004 = b->mUnk_008;
        b->mUnk_00c = 0;
    }
}

void func_02096d84(UnkStruct_02096d18 *a, MsgWindow *b) {
    Unk02001af4 *p = &gInputMgr->mUnk_1c;
    if ((GetPressedKeys(p) & GetTouchOrKeyMask(p)) != 0) {
        func_02097718(b);
        func_02096d18(a);
    }
}

void func_02096d34(UnkStruct_02096d18 *a, s32 b, s32 c) {
    Vec3 v;
    if (a->mUnk_35e0 == 0) {
        a->mUnk_35e0 = new KeyWaitObj;
    }
    SetVec(&v, b, c, 0x800);
    SetObjPositionVec(a->mUnk_35e0, &v);
    func_02097aa8(a->mUnk_35e0, 0);
}

void func_02096d18(UnkStruct_02096d18 *a) {
    if (a->mUnk_35e0 != 0) {
        func_02097aa8(a->mUnk_35e0, 1);
    }
}

ObjOpenWin::ObjOpenWin() : ObjBase(0, 0) {
    mUnk_54 = 0;
    mUnk_58.z = 0;
    mUnk_58.y = mUnk_58.z;
    mUnk_58.x = mUnk_58.y;
    mUnk_64.z = 0;
    mUnk_64.y = mUnk_64.z;
    mUnk_64.x = mUnk_64.y;
    mUnk_84 = 0;
    LoadDataFile("window/msg_anime.dat");
    mUnk_50 = (s32) FindDesc("standObjDesc");
}

ObjOpenWin::~ObjOpenWin() {
    if (mUnk_54 != 0) {
        func_02096ba8(this);
    }
}

void func_02096c60(ObjOpenWin *a) {
    SetObjParked(a, 1);
    func_02096ba8(a);
}

u8 func_02096c58(ObjOpenWin *a) {
    return a->mUnk_54;
}

void ObjOpenWin::vfunc_08() {
    if (mUnk_54 != 0) {
        mUnk_84 = mUnk_84 - 1;
        if (mUnk_84 > 10) {
            AddToVec(&mUnk_58, &mUnk_64);
            SetObjPositionVec(this, &mUnk_58);
            mUnk_70 = mUnk_80;
            mUnk_74 = 0;
            mUnk_78 = 0;
            mUnk_7c = mUnk_80;
            if (mUnk_80 > 0x1000) {
                mUnk_80 = mUnk_80 - 0x400;
            } else {
                mUnk_80 = 0x1000;
            }
        } else if (mUnk_84 <= 0) {
            mUnk_54 = 0;
            SetObjAnimPaused(this, 1);
        }
    }
}

void ObjOpenWin::DrawObj() {
    if (IsObjParked(this) == 0) {
        Obj::DrawObj();
    }
}

void func_02096ba8(ObjOpenWin *a) {
    FreeObjCharsVram(a);
    FreeObjPaletteVram(a);
}

UnkStruct_02096674::UnkStruct_02096674()
    : mUnk_2404(-1), mUnk_2408(0), mUnk_240c(0), mUnk_2420(0xff), mUnk_2424(0), mUnk_2428(0), mUnk_2429(0), mUnk_2430(),
      mUnk_2440() {
    mUnk_0000 = new MsgWindow;
}

UnkStruct_02096674::~UnkStruct_02096674() {
    if (mUnk_0000 != 0) {
        func_02096dbc(data_020f4744, mUnk_0000);
        delete mUnk_0000;
    }
}
