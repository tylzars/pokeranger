#include "main/code_0201a104.h"
#include "main/code_0201a0ac.h"

#pragma thumb on

void func_0201a234(Unk0201a5c8 *a, u32 b, u64 c) {
    u32 t = b & 0xfffff;
    u32 k = b & 0xf00000;
    if ((b & 0xf0000000) == 0x10000000) {
        if (k == 0 || (k == 0x200000 && a->mUnk_7c[t] < c) || (k == 0x100000 && c < a->mUnk_7c[t])) {
            a->mUnk_7c[t] = c;
            func_0201a0ac(a, b, 0);
        }
    }
}

void func_0201a1b4(Unk0201a5c8 *a, u32 b, s32 c) {
    u32 t = b & 0xfffff;
    u32 k = b & 0xf00000;
    if ((b & 0xf0000000) == 0x10000000) {
        u64 s = (s64) c + a->mUnk_7c[t];
        if (k == 0 || (k == 0x200000 && a->mUnk_7c[t] < s) || (k == 0x100000 && s < a->mUnk_7c[t])) {
            a->mUnk_7c[t] = s;
            func_0201a0ac(a, b, 0);
        }
    }
}

s64 func_0201a180(Unk0201a5c8 *a, u32 b) {
    u32 t = b & 0xfffff;
    if ((b & 0xf0000000) == 0x10000000) {
        return a->mUnk_8c[t];
    }
    return 0;
}

void func_0201a104(Unk0201a5c8 *a, u32 b, s64 c) {
    u32 t = b & 0xfffff;
    u32 k = b & 0xf00000;
    if ((b & 0xf0000000) == 0x10000000) {
        s64 s = c + a->mUnk_8c[t];
        if (k == 0 || (k == 0x200000 && a->mUnk_8c[t] < s) || (k == 0x100000 && s < a->mUnk_8c[t])) {
            a->mUnk_8c[t] = s;
            func_0201a0ac(a, b, 0);
        }
    }
}
