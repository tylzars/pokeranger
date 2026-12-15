#include "main/code_0201a564.h"
#include "main/code_0201a0ac.h"

void func_0201a564(Unk0201a5c8 *a, u32 b, u32 c) {
    u32 r5 = b & 0xfffff;
    u32 r4 = b & 0xf00000;
    u32 r3 = b & 0xf0000000;
    if (r3 == 0x10000000) {
        if (r4 != 0) {
            if (r4 != 0x200000 || a->mUnk_08[r5] >= c) {
                if (r4 != 0x100000 || a->mUnk_08[r5] <= c) {
                    return;
                }
            }
        }
        a->mUnk_08[r5] = c;
        func_0201a0ac(a, b, 0);
    }
}
