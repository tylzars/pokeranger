#include "main/code_02013eb4.h"
#include "main/code_020585a8.h"
#include "main/code_02040018.h"
#include "main/code_0205f51c.h"
#include "main/code_02002e6c.h"

#pragma thumb off

void func_02013eb4(UnkStruct_02007bc4 *a) {
    s32 b = a->mUnk_550->mUnk_0f[1] << 9;
    a->mUnk_300 = b;
    a->mUnk_304 = func_02058668((s32) &a->mUnk_2fc, b);
}

void func_02013edc(UnkStruct_02007bc4 *a) {
    a->mUnk_3e8 = a->mUnk_550->mUnk_0f[0] << 9;
}

s32 func_02013ef0(UnkStruct_02007bc4 *a) {
    s32 b;
    if (a->mUnk_464 != 0) {
        return 0;
    }
    if (a->mUnk_684 != 0) {
        return 0;
    }
    b = func_02013f54(a, a->mUnk_67c);
    if (b == 0) {
        return 0;
    }
    if (b == a->mUnk_67c) {
        return 0;
    }
    return ((s32 *) &a->mUnk_574)[b] != 0;
}

s32 func_02013f54(UnkStruct_02007bc4 *a, s32 b) {
    return data_020dc880[b].mUnk_00;
}

s32 func_02013f6c(UnkStruct_02007bc4 *a) {
    return (a->mUnk_604 & 0x80) != 0;
}

// non-matching: regs: the load of the word at +0x5f0, the multiply by 20 and the ldrb use r1, r2, r2; they use r2, r1,
// r1
s32 func_02013f80(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if ((p != 0 ? p->mUnk_10 != 0 : 0) != 0) {
            return 0;
        }
    }
    return data_020dcd67[a->mUnk_5f0].mUnk_00;
}

// non-matching: regs: the load of the word at +0x5f0, the multiply by 20 and the ldrb use r1, r2, r2; they use r2, r1,
// r1
s32 func_02013fdc(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    s32 b;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if (p != 0) {
            b = p->mUnk_10 != 0;
        } else {
            b = 0;
        }
        if (b != 0) {
            return 0;
        }
    }
    return data_020dcd59[a->mUnk_5f0].mUnk_00;
}

// non-matching: regs: the load of the word at +0x5f0, the multiply by 20 and the ldrb use r1, r2, r2; they use r2, r1,
// r1
s32 func_02014038(UnkStruct_02007bc4 *a) {
    Unk0205f51cC *p;
    s32 b;
    if (a->mUnk_2f8 != 0) {
        p = a->mUnk_2f8->mUnk_1a68;
        if (p != 0) {
            b = p->mUnk_10 != 0;
        } else {
            b = 0;
        }
        if (b != 0) {
            return 0;
        }
    }
    return data_020dcd58[a->mUnk_5f0].mUnk_00;
}

void func_02014094(UnkStruct_02007bc4 *a, s32 b) {
    if (a->mUnk_418 & 0x800) {
        a->mUnk_6b8.mUnk_1c = b;
        a->mUnk_6b8.mUnk_08 = 0;
    }
}
