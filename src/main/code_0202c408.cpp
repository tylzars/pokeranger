#include "main/code_0202c408.h"
#include "main/code_02016f20.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"

u32 func_0202c408(Unk020f398c *a, s32 b) {
    Unk020f398cD *d = a->mUnk_00[b].mUnk_00->mUnk_2c;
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
