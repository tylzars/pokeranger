#include "main/code_0201a3d8.h"
#include "main/code_0201a0ac.h"

void func_0201a3d8(Unk0201a5c8 *a, u32 b, u32 c) {
    u32 d;
    u32 e;
    u32 f;
    u32 g;
    u32 *p;

    d = b & 0xfffff;
    e = b & 0xf00000;
    f = b & 0xf0000000;
    if (f != 0x10000000) {
        return;
    }
    p = &a->mUnk_08[d];
    g = *p;
    c = c + g;
    if (e == 0 || (e == 0x200000 && g < c) || (e == 0x100000 && g > c)) {
        *p = c;
        func_0201a0ac(a, b, 0);
    }
}
