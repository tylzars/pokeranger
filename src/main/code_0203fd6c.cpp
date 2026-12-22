#include "main/code_0203fd6c.h"

void UnkStruct_020346f0::SetState(s32 state) {
    mState = state;
    mStep = 0;
    if (mUnk_4a0 == 2) {
        switch (state) {
            case 88:
            case 94:
            case 95:
            case 96:
            case 97:
            case 98:
                mUnk_66a = 1;
                break;
            default:
                mUnk_66a = 0;
                break;
        }
        switch (state) {
            case 57:
            case 58:
            case 59:
            case 68:
                mUnk_668 = 1;
                break;
            default:
                mUnk_668 = 0;
                break;
        }
    }
}
