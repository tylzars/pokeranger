#include "main/code_02095a88.h"

#pragma thumb on

u8 *func_02095a88(Unk02095a88 *p, s32 q, s32 r) {
    s32 i;
    if (q != 0) {
        for (i = 0; i < 128; p++, i++) {
            if (p->mUnk_00 == q && p->mUnk_02 == r) {
                return p->mUnk_04;
            }
        }
    }
    return 0;
}
