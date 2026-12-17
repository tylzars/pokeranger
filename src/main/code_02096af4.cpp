#include "main/code_02096af4.h"
#include "main/code_02074ad4.h"
#include "main/code_02097160.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_0201c968.h"
#include "main/code_0201cf54.h"
#include "main/code_02029d60.h"
#include "main/code_02029e68.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_020b132c.h"

#pragma thumb on

void func_02096ec8(UnkStruct_02096d18 *a) {
    if (a->mUnk_10bc != 0) {
        if (a->mUnk_10c4 < 4) {
            func_0201c970(data_020f18bc, a->mUnk_10bc);
        } else {
            func_0201c968(data_020f18bc, a->mUnk_10bc);
        }
        a->mUnk_10bc = 0;
    }
    if (a->mUnk_1108 != 0) {
        func_0201cf54(data_020f18c0, a->mUnk_1108);
        a->mUnk_1108 = 0;
    }
}

void func_02096e40(UnkStruct_02096d18 *a) {
    UnkStruct_020979b0 *p;
    for (p = a->mUnk_1110; p != 0; p = p->mUnk_008) {
        func_020978d4(p);
    }
    func_02096890(&a->mUnk_1118);
    if (a->mUnk_1114 > 0) {
        if (func_02097724(&a->mUnk_52c) == 0) {
            a->mUnk_1114 = a->mUnk_1114 - 1;
        }
        return;
    }
    if (a->mUnk_528 != 0) {
        Unk02001af4 *q = &data_020f1878->mUnk_1c;
        if ((func_02001af8(q) & func_02001b84(q)) != 0) {
            func_020977d0(&a->mUnk_52c);
            a->mUnk_528 = 0;
        }
    }
}

void func_02096e24(UnkStruct_02096d18 *a) {
    UnkStruct_020979b0 *p;
    for (p = a->mUnk_1110; p != 0; p = p->mUnk_008) {
        func_02097838(p);
    }
}

void func_02096df4(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b) {
    UnkStruct_020979b0 *p = a->mUnk_1110;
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

void func_02096dbc(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b) {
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

void func_02096d84(UnkStruct_02096d18 *a, UnkStruct_020979b0 *b) {
    Unk02001af4 *p = &data_020f1878->mUnk_1c;
    if ((func_02001af4(p) & func_02001b84(p)) != 0) {
        func_02097718(b);
        func_02096d18(a);
    }
}

void func_02096d34(UnkStruct_02096d18 *a, s32 b, s32 c) {
    Vec3 v;
    if (a->mUnk_35e0 == 0) {
        a->mUnk_35e0 = new UnkStruct_020972e8;
    }
    func_020b1468(&v, b, c, 0x800);
    func_02029efc(a->mUnk_35e0, &v);
    func_02097aa8(a->mUnk_35e0, 0);
}

void func_02096d18(UnkStruct_02096d18 *a) {
    if (a->mUnk_35e0 != 0) {
        func_02097aa8(a->mUnk_35e0, 1);
    }
}

UnkStruct_02096c74::UnkStruct_02096c74() : UnkStruct_02029434(0, 0) {
    mUnk_54 = 0;
    mUnk_58.z = 0;
    mUnk_58.y = mUnk_58.z;
    mUnk_58.x = mUnk_58.y;
    mUnk_64.z = 0;
    mUnk_64.y = mUnk_64.z;
    mUnk_64.x = mUnk_64.y;
    mUnk_84 = 0;
    func_02029390(data_020ec05c);
    mUnk_50 = (s32) func_02029380(data_020ec074);
}

UnkStruct_02096c74::~UnkStruct_02096c74() {
    if (mUnk_54 != 0) {
        func_02096ba8(this);
    }
}

void func_02096c60(UnkStruct_02096c74 *a) {
    func_02029f5c(a, 1);
    func_02096ba8(a);
}

u8 func_02096c58(UnkStruct_02096c74 *a) {
    return a->mUnk_54;
}

void UnkStruct_02096c74::vfunc_08() {
    if (mUnk_54 != 0) {
        mUnk_84 = mUnk_84 - 1;
        if (mUnk_84 > 10) {
            func_020b1434(&mUnk_58, &mUnk_64);
            func_02029efc(this, &mUnk_58);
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
            func_02029f3c(this, 1);
        }
    }
}

void UnkStruct_02096c74::vfunc_10() {
    if (func_02029e68(this) == 0) {
        Unk020295fc::vfunc_10();
    }
}

void func_02096ba8(UnkStruct_02096c74 *a) {
    func_02029de4(a);
    func_02029d60(a);
}

// non-matching: regs: in the first seven stores the zero is in r1 and the pool-loaded offset in r0, not r0 and r1; 9
// words differ
UnkStruct_02096674::UnkStruct_02096674()
    : mUnk_2404(-1), mUnk_2408(0), mUnk_240c(0), mUnk_2420(0xff), mUnk_2424(0), mUnk_2428(0), mUnk_2429(0),
      mUnk_2430(0), mUnk_2440() {
    mUnk_0000 = new UnkStruct_020979b0;
}

UnkStruct_02096674::~UnkStruct_02096674() {
    if (mUnk_0000 != 0) {
        func_02096dbc(data_020f4744, mUnk_0000);
        delete mUnk_0000;
    }
}

#pragma thumb off
