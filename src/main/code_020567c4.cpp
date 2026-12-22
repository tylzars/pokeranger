#include "main/code_020567c4.h"

// World position to screen pixels; height moves a point up the screen.
Unk02040018F func_020567c4(Unk02040018E **a, Vec3 *b) {
    Unk02040018E *e = *a;
    Unk02040018F r;
    s32 v1 = (b->z - e->mUnk_1a10.z - e->mUnk_19ec.z) >> 9;
    s32 v2 = (b->y - e->mUnk_1a10.y - e->mUnk_19ec.y) >> 9;
    s32 v3 = (b->x - e->mUnk_1a10.x - e->mUnk_19ec.x) >> 9;
    v1 = v1 - v2;
    r.mUnk_00 = v3 + 128;
    r.mUnk_04 = v1 + 96;
    return r;
}
