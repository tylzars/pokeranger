#include "main/code_0201a2f0.h"
#include "main/code_0201a0ac.h"

void func_0201a2f0(Unk0201a5c8 *a, u32 b, u32 c, u32 d) {
    u32 e;
    u32 f;
    u32 g;
    u32 *p;
    u32 h;

    e = b & 0xfffff;
    f = b & 0xf0000000;
    g = b & 0xf00000;
    if (f == 0x20000000) {
        p = &(&a->mUnk_ac[c])[e];
        h = *p;
        d = d + h;
        if (g == 0 || (g == 0x200000 && h < d) || (g == 0x100000 && h > d)) {
            *p = d;
            func_0201a0ac(a, b, c);
        }
    } else if (f == 0x30000000) {
        p = &(&a->mUnk_f8[c])[e];
        h = *p;
        d = d + h;
        if (g == 0 || (g == 0x200000 && h < d) || (g == 0x100000 && h > d)) {
            *p = d;
            func_0201a0ac(a, b, c);
        }
    } else if (f == 0x40000000) {
        p = &(&a->mUnk_450[c])[e];
        h = *p;
        d = d + h;
        if (g == 0 || (g == 0x200000 && h < d) || (g == 0x100000 && h > d)) {
            *p = d;
            func_0201a0ac(a, b, c);
        }
    }
}
