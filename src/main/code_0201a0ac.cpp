#include "main/code_0201a0ac.h"
#include "main/code_0201a564.h"
#include "main/code_0201a2bc.h"

void func_0201a0ac(Unk0201a5c8 *a, u32 b, u32 c) {
    u32 v1;
    u32 v2;
    u32 r;
    s32 i;

    if (b == 0x21000000) {
        v2 = 0;
        v1 = v2;
        i = v2;
        for (i = 0; i < 19; i++) {
            r = func_0201a5c8(a, 0x21000000, i);
            v1 += r;
            if (v2 < r) {
                v2 = r;
            }
        }
        func_0201a564(a, 0x1100000a, v1);
    } else if (b == 0x13000000) {
        a->mUnk_00 = func_0201a2bc((Unk0201a2bc *) a, 0x13000000);
    }
}
