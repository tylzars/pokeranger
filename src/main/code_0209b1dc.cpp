#include "main/code_0209b1dc.h"
#include "main/code_0209b2f0.h"

#pragma thumb on

s32 func_0209b1e4(Unk0209b1a4 *a, s32 b) {
    Unk0209b244B *p = (Unk0209b244B *) a->mUnk_00;
    s32 i;
    for (i = 0; i < a->mUnk_08; i++) {
        if (p->mUnk_15c == b && func_0209b758(p) != 0) {
            return 1;
        }
        p = p->mUnk_04;
    }
    p = (Unk0209b244B *) a->mUnk_0c.mUnk_00;
    for (i = 0; i < a->mUnk_0c.mUnk_08; i++) {
        if (p->mUnk_15c == b && func_0209b758(p) != 0) {
            return 1;
        }
        p = p->mUnk_04;
    }
    return 0;
}

s32 func_0209b1dc(Unk0209b1a4 *a, s32 b) {
    return a->mUnk_24[b];
}

#pragma thumb off
