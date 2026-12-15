#include "main/code_0203fd6c.h"

void func_0203fd6c(UnkStruct_020346f0 *a, s32 b) {
    a->mUnk_618 = b;
    a->mUnk_61a = 0;
    if (a->mUnk_4a0 == 2) {
        switch (b) {
            case 88:
            case 94:
            case 95:
            case 96:
            case 97:
            case 98:
                a->mUnk_66a = 1;
                break;
            default:
                a->mUnk_66a = 0;
                break;
        }
        switch (b) {
            case 57:
            case 58:
            case 59:
            case 68:
                a->mUnk_668 = 1;
                break;
            default:
                a->mUnk_668 = 0;
                break;
        }
    }
}
