#include "main/code_0204fe90.h"

#pragma thumb off

int func_0204fe90(Unk0204fe90 *a, Vec3 *b, int c, int d) {
    s32 x = b->x - a->mUnk_1a04;
    s32 y = (b->z + b->y) - (a->mUnk_1a0c + a->mUnk_1a08);
    if (x < 0) {
        x = -x;
    }
    if (x - (c << 9) < 0x10000) {
        if (y < 0) {
            y = -y;
        }
        if (y - (d << 9) < 0xc000) {
            return 1;
        }
    }
    return 0;
}
