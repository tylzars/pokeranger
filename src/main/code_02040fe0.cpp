#include "main/code_02040fe0.h"

void func_02040fe0(UnkStruct_020346f0 *a, s32 b) {
    s32 s = a->mUnk_4a0;
    if (s == 0 || s == 1 || s == 3) {
        if (b != 0) {
            a->mUnk_350 |= 2;
        } else {
            a->mUnk_350 &= ~2;
        }
    } else {
        a->mUnk_350 &= ~2;
    }
}
