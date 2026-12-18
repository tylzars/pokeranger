#include "code_020c0d88.h"
#include "code_020c0f94.h"
#include "code_020c09a4.h"
#include "code_020bd650.h"
#include "code_020c1378.h"

extern NNSSndStrmPlayer data_020f6318[4];
extern const s16 gVolumeDecibelTable[128];

s32 func_020c0f48(NNSSndStrmPlayer **a) {
    NNSSndStrmPlayer *p = *a;
    u64 x;

    if (p == 0) {
        return 0;
    }
    x = p->mUnk_158;
    x *= 1000;
    return x / (u64) p->mUnk_c0;
}

// non-matching: regs: the add at +0xb0 is add r6, r1, r6 (operands swapped)
void func_020c0e30(void) {
    s32 i;
    s32 v;
    s32 w;
    NNSSndStrmPlayer *p = data_020f6318;

    for (i = 0; i < 4; i++, p++) {
        if (!p->mActiveFlag) {
            continue;
        }
        if (p->mFinishCounter == 0) {
            func_020c09a4(p);
            continue;
        }
        if (p->mStartFlag && p->mPrepareFlag != 0) {
            NNS_SndStrmStart(&p->mStream);
            p->mPlayFlag = 1;
            p->mStartFlag = 0;
        }
        if (!p->mPlayFlag) {
            continue;
        }
        NNSi_SndFaderUpdate(&p->mFader);
        v = gVolumeDecibelTable[p->mInitVolume];
        w = gVolumeDecibelTable[NNSi_SndFaderGet(&p->mFader) >> 8];
        v = w + v;
        if (v != p->mVolume) {
            NNS_SndStrmSetVolume(&p->mStream, v);
            p->mVolume = v;
        }
        if (p->mFadeOutFlag && NNSi_SndFaderIsFinished(&p->mFader)) {
            func_020c09a4(p);
        }
    }
}

NNSSndStrmPlayer *func_020c0d88(NNSSndStrmPlayer **a, s32 b, s32 c) {
    NNSSndStrmPlayer *p;

    if (*a != 0) {
        func_020c0f94(a);
    }
    p = &data_020f6318[b];
    if (p->mUnk_128 == 0) {
        return 0;
    }
    if (p->mActiveFlag) {
        if (c < p->mPrio) {
            return 0;
        }
        func_020c09a4(p);
    }
    p->mPrio = c;
    p->mActiveFlag = 1;
    p->mHandle = a;
    *a = p;
    return p;
}
