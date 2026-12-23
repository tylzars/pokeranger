#include "main/code_0203fd6c.h"

void Pokemon::SetState(s32 state) {
    mState = state;
    mStep = 0;
    if (mKind == 2) {
        switch (state) {
            case 88:
            case 94:
            case 95:
            case 96:
            case 97:
            case 98:
                mIgnoresHits = 1;
                break;
            default:
                mIgnoresHits = 0;
                break;
        }
        switch (state) {
            case 57:
            case 58:
            case 59:
            case 68:
                mLineHitIgnored = 1;
                break;
            default:
                mLineHitIgnored = 0;
                break;
        }
    }
}
