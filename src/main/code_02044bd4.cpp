#include "main/code_02044bd4.h"

void func_02044c94(Unk02044bd4 *a, Vec3 *b) {
    u32 i;
    for (i = 0; i < 32; i++) {
        a->mUnk_94[i] = *b;
    }
}

void func_02044c54(Unk02044bd4 *a, Vec3 *b) {
    if (a->mUnk_64 < 31) {
        a->mUnk_64++;
    } else {
        a->mUnk_64 = 0;
    }
    a->mUnk_94[a->mUnk_64] = *b;
}

void func_02044c10(Unk02044bd4 *a, Vec3 *b) {
    a->mUnk_94[a->mUnk_64] = *b;
    if (a->mUnk_64 == 0) {
        a->mUnk_64 = 31;
    } else {
        a->mUnk_64--;
    }
}

Vec3 *func_02044bf0(Unk02044bd4 *a, u32 b) {
    s32 r;
    if (a->mUnk_64 < b) {
        b &= 31;
    }
    r = a->mUnk_64 - b;
    if (r < 0) {
        r += 32;
    }
    return &a->mUnk_94[r];
}

Vec3 *func_02044bd4(Unk02044bd4 *a) {
    u32 r;
    if (a->mUnk_64 == 31) {
        r = 0;
    } else {
        r = a->mUnk_64 + 1;
    }
    return &a->mUnk_94[r];
}
