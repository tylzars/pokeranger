#include "main/code_020a5cac.h"
#include "code_020be190.h"
#include "code_020bd298.h"

#pragma thumb on

void func_020a5cac(Unk020a5c54 *a, s32 b) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
        NNS_SndPlayerStopSeq(&a->mUnk_134[i], b);
    }
}
