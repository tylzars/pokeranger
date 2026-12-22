#include "main/code_0203f27c.h"

// Percent rate for a hit type, 0 for none.
u32 UnkStruct_020346f0::func_0203f27c(u32 b) {
    u32 r = 0;
    switch (b) {
        case 0:
            r = 100;
            break;
        case 2:
            r = mUnk_4b8->mUnk_38->mUnk_00;
            break;
        case 4:
            r = mUnk_4b8->mUnk_38->mUnk_01;
            break;
        case 7:
            r = mUnk_4b8->mUnk_38->mUnk_02;
            break;
        case 9:
            r = mUnk_4b8->mUnk_38->mUnk_03;
            break;
        case 10:
            r = mUnk_4b8->mUnk_38->mUnk_04;
            break;
        case 12:
            r = mUnk_4b8->mUnk_38->mUnk_06;
            break;
        case 13:
            r = mUnk_4b8->mUnk_38->mUnk_07;
            break;
        case 5:
            r = mUnk_4b8->mUnk_38->mUnk_0b;
            break;
        case 3:
            r = mUnk_4b8->mUnk_38->mUnk_0c;
            break;
        case 6:
            r = mUnk_4b8->mUnk_38->mUnk_0d;
            break;
        case 14:
            r = mUnk_4b8->mUnk_38->mUnk_0f;
            break;
        case 1:
            r = mUnk_4b8->mUnk_38->mUnk_0e;
            break;
        case 11:
            r = mUnk_4b8->mUnk_38->mUnk_05;
            break;
        case 17:
            r = mUnk_4b8->mUnk_38->mUnk_10;
            break;
        case 18:
            r = mUnk_4b8->mUnk_38->mUnk_11;
            break;
    }
    return r;
}
