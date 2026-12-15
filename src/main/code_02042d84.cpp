#include "main/code_02042d84.h"

s16 func_02042d84(UnkStruct_020346f0 *a) {
    s32 r = a->mUnk_4a0;
    if (r == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_06;
    } else if (r == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_06;
    }
    return 0;
}

u8 func_02042db4(UnkStruct_020346f0 *a) {
    s32 r = a->mUnk_4a0;
    if (r == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_05;
    } else if (r == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_05;
    }
    return 0;
}

u8 func_02042de0(UnkStruct_020346f0 *a) {
    s32 r = a->mUnk_4a0;
    if (r == 0) {
        return a->mUnk_4b8->mUnk_2c->mUnk_04;
    } else if (r == 2) {
        return a->mUnk_4b8->mUnk_30->mUnk_04;
    }
    return 0;
}

int func_02042e0c(UnkStruct_020346f0 *a) {
    s32 r = a->mUnk_4b8->mUnk_08;
    if (r >= 18) {
        return 1;
    }
    return 0;
}

int func_02042e24(UnkStruct_020346f0 *a) {
    s32 r = a->mUnk_4b8->mUnk_08;
    if (r < 12) {
        return 1;
    }
    return 0;
}

void func_02042e3c(UnkStruct_020346f0 *a, int b) {
    if (a->mUnk_4a0 == 1) {
        a->mUnk_2bf &= ~1;
    } else if (b != 0) {
        a->mUnk_2bf |= 1;
    } else {
        a->mUnk_2bf &= ~1;
    }
}
