#include "main/code_02006e80.h"
#include "main/code_02006f38.h"
#include "main/code_02007574.h"
#include "main/code_02002274.h"
#include "main/code_020b6494.h"

#pragma thumb off

inline Unk02007048::Unk02007048() {
    func_020b6494((Unk020b6494 *) &mUnk_3c);
    func_02007574((Unk020b6494 *) &mUnk_8c);
    func_02002274(&mUnk_2a0);
    func_02006f38(this);
}

Unk02007048 *func_02006e80(Unk02006e80 *a) {
    s32 i = 0;
    s32 b;
    u32 w;
    Unk02007048 *p;
    while (i < 2) {
        if (a->mUnk_00[i] != -1) {
            break;
        }
        i++;
    }
    b = i * 32;
    w = a->mUnk_00[i];
    while ((w & 1) != 0) {
        w >>= 1;
        b++;
    }
    a->mUnk_00[b >> 5] |= 1 << (b % 32);
    p = new (&a->mUnk_08[b]) Unk02007048;
    return p;
}
