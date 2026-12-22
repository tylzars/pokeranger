#include "main/code_02056854.h"
#include "main/code_0201b854.h"
#include "main/code_020d580c.h"

#pragma thumb on

s32 func_0205689c(void *a, const char *b) {
    Unk0201b854G *p = *(Unk0201b854G **) ((u8 *) a + 0x350);
    if (p != 0) {
        Unk02056854B *q = (Unk02056854B *) p->mUnk_14;
        if (q != 0) {
            u32 i;
            u32 n;
            i = 0;
            n = p->mUnk_18;
            for (; i < n; i++, q++) {
                if (func_020d580c(q->mUnk_00, b) == 0) {
                    return i;
                }
            }
            return 0;
        }
    }
    return 0;
}

s32 func_0205687c(void *a, s32 b) {
    Unk0201b854G *p = *(Unk0201b854G **) ((u8 *) a + 0x350);
    if (p != 0) {
        u8 *q = p->mUnk_14;
        if (q != 0) {
            return (s32) (q + b * 24);
        }
    }
    return 0;
}

s32 func_02056854(Unk02056854A *a) {
    s32 r = a->mUnk_04;
    if (r == 87) {
        return 11;
    }
    if (r == 177) {
        return 8;
    }
    if (r == 100) {
        return 10;
    }
    if (r == 37) {
        return 7;
    }
    return -1;
}
