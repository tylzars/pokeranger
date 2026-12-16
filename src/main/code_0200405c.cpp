#include "main/code_0200405c.h"
#include "main/code_02004238.h"
#include "main/code_02040018.h"
#include "main/code_020567c4.h"

#pragma thumb on

void func_02004150(UnkStruct_0200568c *a, s32 b) {
    s32 c;
    if ((a->mUnk_418 & 0xe000) != 0) {
        c = 1;
    } else {
        c = 0;
    }
    if (b != 0) {
        a->mUnk_418 |= 0x4000;
    } else {
        a->mUnk_418 &= 0xffffbfff;
    }
    if (a->func_02002290() == 3 || a->func_02002290() == 4) {
        s32 d;
        if ((a->mUnk_418 & 0xe000) != 0) {
            d = 1;
        } else {
            d = 0;
        }
        if (c != d) {
            if (b != 0) {
                if (a->func_02002408() == 0) {
                    a->func_02002400();
                }
            } else {
                if (a->func_02002408() != 0) {
                    a->func_02002404();
                }
            }
        }
    }
    func_02004238(a);
}

void func_0200411c(UnkStruct_0200568c *a, s32 b) {
    if (b != 0) {
        a->mUnk_418 |= 0x8000;
    } else {
        a->mUnk_418 &= 0xffff7fff;
    }
    func_02004238(a);
}

// non-matching: size, frame: the first branch lacks the stores of the two loaded values to [sp, #16], [sp, #20], [sp,
// #0] and [sp, #4] and the frame is 16 bytes smaller (sub sp, #8 instead of #24); the second branch reads its call
// result from [sp, #8] and [sp, #12] where this one reads [sp, #0] and [sp, #4]; 8 bytes smaller
s32 func_0200405c(UnkStruct_0200568c *a) {
    Unk02040018F p;
    Unk02040018F q;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    if ((a->mUnk_418 & 0x800000) != 0) {
        return 1;
    }
    if ((a->mUnk_350 & 1) > 0) {
        q.mUnk_00 = a->mUnk_35c;
        q.mUnk_04 = a->mUnk_360;
        p = q;
    } else {
        p = func_020567c4(&a->mUnk_2f8, a->func_02002544());
    }
    if (a->mUnk_354 == 0) {
        b = a->mUnk_368;
        c = p.mUnk_04 - b;
        d = p.mUnk_04 + b;
        e = p.mUnk_00 - b;
        f = p.mUnk_00 + b;
    } else if (a->mUnk_354 == 1) {
        b = ((s16 *) &a->mUnk_368)[1];
        c = p.mUnk_04 - b;
        d = p.mUnk_04 + b;
        b = *(s16 *) &a->mUnk_368;
        e = p.mUnk_00 - b;
        f = p.mUnk_00 + b;
    } else {
        return 0;
    }
    if (d > 24 && c < 176 && f > 8 && e < 248) {
        return 1;
    }
    return 0;
}
