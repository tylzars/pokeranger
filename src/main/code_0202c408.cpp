#include "main/code_0202c408.h"

u32 func_0202c408(Unk0202c408 *a, s32 b) {
    Unk0202c408D *d = a->mUnk_00[b].mUnk_00->mUnk_2c;
    u32 r = d->mUnk_09;
    if (d->mUnk_08 == 7) {
        if (r < 6) {
            return 1;
        }
        if (r < 16) {
            return 2;
        }
        return 3;
    }
    return r;
}
