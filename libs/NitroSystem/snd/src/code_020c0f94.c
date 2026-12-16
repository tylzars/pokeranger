#include "code_020c0f94.h"
#include "code_020c1378.h"

void func_020c0fb8(NNSSndStrmPlayer **a, s32 b, s32 c) {
    NNSSndStrmPlayer *p = *a;

    if (p == 0) {
        return;
    }
    if (p->mFadeOutFlag) {
        return;
    }
    NNSi_SndFaderSet(&p->mFader, b << 8, c);
}

void func_020c0fac(NNSSndStrmPlayer **a) {
    *a = 0;
}

void func_020c0f94(NNSSndStrmPlayer **a) {
    if (*a != 0) {
        (*a)->mHandle = 0;
        *a = 0;
    }
}
