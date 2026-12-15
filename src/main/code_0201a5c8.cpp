#include "main/code_0201a5c8.h"

u32 func_0201a62c(Unk0201a5c8 *a, u32 b) {
    u32 t = b & 0xfffff;
    if ((b & 0xf0000000) == 0x10000000) {
        return a->mUnk_08[t];
    }
    return 0;
}

u32 func_0201a5c8(Unk0201a5c8 *a, u32 b, u32 c) {
    u32 t = b & 0xfffff;
    u32 m = b & 0xf0000000;
    if (m == 0x20000000) {
        return (&a->mUnk_ac[c])[t];
    }
    if (m == 0x30000000) {
        return (&a->mUnk_f8[c])[t];
    }
    if (m == 0x40000000) {
        return (&a->mUnk_450[c])[t];
    }
    return 0;
}
