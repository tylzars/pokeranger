#include "code_020c0d4c.h"

void func_020c0d4c(NNSSndStrmPlayer *a) {
    if (a->mHandle != 0) {
        *a->mHandle = 0;
        a->mHandle = 0;
    }
    a->mActiveFlag = 0;
    a->mStartFlag = 0;
    a->mPlayFlag = 0;
}
