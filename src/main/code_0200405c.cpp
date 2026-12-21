#include "main/code_0200405c.h"
#include "main/code_02004238.h"
#include "main/code_02040018.h"
#include "main/code_020567c4.h"
#include "main/code_02096248.h"
#include "main/code_02002398.h"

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

// non-matching: frame, order: the first branch stores q at [sp, #0] and [sp, #4] vs [sp, #16], [sp, #20], [sp, #0] and
// [sp, #4]; the second branch stores the call result at [sp, #16] and copies to [sp, #8] vs the call result at [sp, #8]
// with no copy; 9 words differ (first +0x20)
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
    if ((a->UnkStruct_02046e18::mUnk_0c & 1) > 0) {
        q.mUnk_00 = a->UnkStruct_02046e18::mUnk_18;
        q.mUnk_04 = a->UnkStruct_02046e18::mUnk_1c;
        p = *(Unk02040018F *) &q;
    } else {
        Unk02040018F t = func_020567c4(&a->UnkStruct_020e421c::mUnk_00, a->vfunc_08());
        p = *(Unk02040018F *) &t;
    }
    if (a->UnkStruct_02046e18::mUnk_10 == 0) {
        b = *(s32 *) &a->UnkStruct_02046e18::mUnk_24;
        c = p.mUnk_04 - b;
        d = p.mUnk_04 + b;
        e = p.mUnk_00 - b;
        f = p.mUnk_00 + b;
    } else if (a->UnkStruct_02046e18::mUnk_10 == 1) {
        b = a->UnkStruct_02046e18::mUnk_26;
        c = p.mUnk_04 - b;
        d = p.mUnk_04 + b;
        b = a->UnkStruct_02046e18::mUnk_24;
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
