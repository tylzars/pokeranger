#include "main/code_0209a708.h"
#include "main/code_0209a3a8.h"
#include "main/code_02098950.h"
#include "main/code_02098ad4.h"
#include "main/code_0209aaf8.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029d60.h"
#include "main/code_0202a088.h"
#include "main/code_020346f0.h"
#include "main/code_020b6714.h"
#include "main/code_02074ad4.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020878ac.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"

#pragma thumb on

void func_0209aaa0(s32 a, void *b, u32 c, s32 d) {
    switch (a) {
        case 0:
        case 1:
        case 2:
        case 3:
            func_020b6674(data_020f5008, 0x36, (s32) b, c, d);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            func_020b6674(data_020f5008, 0x67, (s32) b, c, d);
            break;
        case 8:
        case 9:
            break;
    }
}

static inline s32 func_0209a910_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_0209a910_inline2(FSFile *f, s32 n) {
    return (((func_020b4554(f) >> 2) + 1) << 2) * n;
}

UnkStruct_0209a850::UnkStruct_0209a850(s32 b, s32 c, s32 d, u8 *e) : Unk020295fc(0) {
    Unk020b4f84 g;
    FSFile f;
    func_020cbe2c(&f);
    func_020b5124(&g);
    mUnk_54 = 0;
    mUnk_59 = 1;
    switch (b) {
        case 1:
            mUnk_58 = 1;
            func_020b45b8(&f, data_020edbe0);
            mUnk_54 = func_020b20e8(func_0209a910_inline2(&f, 1));
            func_020b44a0(&f, mUnk_54, 0);
            DC_FlushRange(mUnk_54, func_020b4554(&f));
            func_020b5148(&g, mUnk_54, func_020b4554(&f));
            mUnk_5c = func_020b4f84(&g, 0);
            func_0209a830(this, c, d);
            func_02029f5c(this, 0);
            func_0202a088(this, (s32) mUnk_5c, mUnk_58, 1);
            break;
        case 2:
            mUnk_58 = 1;
            func_020b45b8(&f, data_020edbf4);
            mUnk_54 = func_020b20e8(func_0209a910_inline2(&f, 1));
            func_020b44a0(&f, mUnk_54, 0);
            DC_FlushRange(mUnk_54, func_020b4554(&f));
            func_020b5148(&g, mUnk_54, func_020b4554(&f));
            mUnk_5c = func_020b4f84(&g, 0);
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

UnkStruct_0209a850::UnkStruct_0209a850(Unk020295fc &a, s32 b, s32 c, s32 d) : Unk020295fc(a) {
    mUnk_59 = 0;
    mUnk_54 = 0;
    func_0209a830(this, c - 10, d - 11);
    func_02029f5c(this, 0);
    func_0202a148(this, b - 3);
    mUnk_50 = b;
}

UnkStruct_0209a850::~UnkStruct_0209a850() {
    if (mUnk_54 != 0) {
        func_020b20b0(mUnk_54);
    }
    mUnk_54 = 0;
    if (mUnk_59 != 0) {
        func_02029de4(this);
        func_02029d60(this);
    }
}

void func_0209a830(Unk020295fc *a, s32 b, s32 c) {
    Vec3 v;
    func_020b1468(&v, b, c, 0x800);
    func_02029efc(a, &v);
}

UnkStruct_0209a850 *func_0209a818(UnkStruct_0209a850 *a, s32 b) {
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

// non-matching: order: the call on this plus 0x1c comes first (adds r0, #28; bl), before the call on this, the vtable
// store and the call on this plus 0xf8; here it comes after the call on this, the vtable store and the call on this
// plus 0xf8; same size
UnkStruct_0209a610::UnkStruct_0209a610(Unk0209a3a8 *b) {
    func_02098950(&mUnk_1c);
    data_020f4750 = (s32) this;
    func_0209a3a8(this, b);
}

// non-matching: order: the call on this plus 0x1c comes first (adds r0, #28; bl), before the call on this, the vtable
// store and the call on this plus 0xf8; here it comes after the call on this, the vtable store and the call on this
// plus 0xf8; same size
UnkStruct_0209a610::UnkStruct_0209a610(s32 b, s32 c, s32 d, s32 e, s32 f) {
    Unk0209a3a8 s;
    func_02098950(&mUnk_1c);
    data_020f4750 = (s32) this;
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
    s.mUnk_30 = data_020f18ac->mUnk_0002;
    func_0209a3a8(this, &s);
}

#pragma thumb off
