#include "main/code_0203f27c.h"

// Percent rate for a hit type, 0 for none.
u32 UnkStruct_020346f0::GetHitRate(u32 hitType) {
    u32 rate = 0;
    switch (hitType) {
        case 0:
            rate = 100;
            break;
        case 2:
            rate = mRecord->mUnk_38->mUnk_00;
            break;
        case 4:
            rate = mRecord->mUnk_38->mUnk_01;
            break;
        case 7:
            rate = mRecord->mUnk_38->mUnk_02;
            break;
        case 9:
            rate = mRecord->mUnk_38->mUnk_03;
            break;
        case 10:
            rate = mRecord->mUnk_38->mUnk_04;
            break;
        case 12:
            rate = mRecord->mUnk_38->mUnk_06;
            break;
        case 13:
            rate = mRecord->mUnk_38->mUnk_07;
            break;
        case 5:
            rate = mRecord->mUnk_38->mUnk_0b;
            break;
        case 3:
            rate = mRecord->mUnk_38->mUnk_0c;
            break;
        case 6:
            rate = mRecord->mUnk_38->mUnk_0d;
            break;
        case 14:
            rate = mRecord->mUnk_38->mUnk_0f;
            break;
        case 1:
            rate = mRecord->mUnk_38->mUnk_0e;
            break;
        case 11:
            rate = mRecord->mUnk_38->mUnk_05;
            break;
        case 17:
            rate = mRecord->mUnk_38->mUnk_10;
            break;
        case 18:
            rate = mRecord->mUnk_38->mUnk_11;
            break;
    }
    return rate;
}
