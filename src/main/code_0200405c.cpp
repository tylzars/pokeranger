#include "main/code_0200405c.h"
#include "main/code_02004238.h"
#include "main/code_02040018.h"
#include "main/code_020567c4.h"
#include "main/code_02096248.h"
#include "main/code_02002398.h"

#pragma thumb on

void func_02004150(Character *a, s32 b) {
    s32 c;
    if ((a->mCharacterFlags & 0xe000) != 0) {
        c = 1;
    } else {
        c = 0;
    }
    if (b != 0) {
        a->mCharacterFlags |= 0x4000;
    } else {
        a->mCharacterFlags &= 0xffffbfff;
    }
    if (a->func_02002290() == 3 || a->func_02002290() == 4) {
        s32 d;
        if ((a->mCharacterFlags & 0xe000) != 0) {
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

void func_0200411c(Character *a, s32 b) {
    if (b != 0) {
        a->mCharacterFlags |= 0x8000;
    } else {
        a->mCharacterFlags &= 0xffff7fff;
    }
    func_02004238(a);
}

static inline Unk02040018F func_0200405c_inline(Character *a) {
    Unk02040018F b;
    b.mUnk_00 = a->TPTarget::mUnk_18;
    b.mUnk_04 = a->TPTarget::mUnk_1c;
    return b;
}

s32 func_0200405c(Character *a) {
    Unk02040018F p;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    if ((a->mCharacterFlags & 0x800000) != 0) {
        return 1;
    }
    if ((a->TPTarget::mUnk_0c & 1) > 0) {
        p = func_0200405c_inline(a);
    } else {
        p = GetMapScreenPosition(&a->MapAccess::mUnk_00, a->vfunc_08());
    }
    if (a->TPTarget::mUnk_10 == 0) {
        b = *(s32 *) &a->TPTarget::mUnk_24;
        c = p.mUnk_04 - b;
        d = p.mUnk_04 + b;
        e = p.mUnk_00 - b;
        f = p.mUnk_00 + b;
    } else if (a->TPTarget::mUnk_10 == 1) {
        b = a->TPTarget::mUnk_26;
        c = p.mUnk_04 - b;
        d = p.mUnk_04 + b;
        b = a->TPTarget::mUnk_24;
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
