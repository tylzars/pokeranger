#include "main/code_0201a444.h"
#include "main/code_0201a0ac.h"

// non-matching: size: param c is copied to r5 and param d to r4 (the disassembly has d in r5 and c in r2); 8 bytes
// larger
void func_0201a444(Unk0201a5c8 *a, u32 b, u32 c, u32 d) {
    u32 e;
    u32 f;
    u32 g;

    e = b & 0xfffff;
    f = b & 0xf0000000;
    g = b & 0xf00000;
    if (f == 0x20000000) {
        if (g == 0 || (g == 0x200000 && (&a->mUnk_ac[c])[e] < d) || (g == 0x100000 && (&a->mUnk_ac[c])[e] > d)) {
            (&a->mUnk_ac[c])[e] = d;
            func_0201a0ac(a, b, 0);
        }
    } else if (f == 0x30000000) {
        if (g == 0 || (g == 0x200000 && (&a->mUnk_f8[c])[e] < d) || (g == 0x100000 && (&a->mUnk_f8[c])[e] > d)) {
            (&a->mUnk_f8[c])[e] = d;
            func_0201a0ac(a, b, 0);
        }
    } else if (f == 0x40000000) {
        if (g == 0 || (g == 0x200000 && (&a->mUnk_450[c])[e] < d) || (g == 0x100000 && (&a->mUnk_450[c])[e] > d)) {
            (&a->mUnk_450[c])[e] = d;
            func_0201a0ac(a, b, 0);
        }
    }
}
