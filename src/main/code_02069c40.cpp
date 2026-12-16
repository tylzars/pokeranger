#include "main/code_02069c40.h"

#pragma thumb off

int func_02069c40(void *a, u32 b, Unk02003260A *c, u8 d, Unk02069c40 *e) {
    Unk0206f9a0 *p = func_0206f4cc(data_020f471c, b - 0x18d, d, e->mUnk_3a, c);
    if (p != 0) {
        e->mUnk_3e |= 0x80;
        e->mUnk_04 = p;
        return 1;
    }
    return 0;
}
