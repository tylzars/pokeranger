#include "main/code_020a5ce0.h"
#include "code_020be190.h"
#include "code_020bd298.h"

#pragma thumb on

void func_020a5ce0(Unk020a5c54 *a, s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (b == a->mUnk_144[i]) {
            a->mUnk_144[i] = 0;
            NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
            NNS_SndPlayerStopSeq(&a->mUnk_134[i], 0);
            return;
        }
    }
}
