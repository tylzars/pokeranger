#include "main/code_020a5d50.h"
#include "code_020be190.h"
#include "code_020bd298.h"
#include "code_020be510.h"
#include "code_020bf3cc.h"
#include "code_020bf474.h"

#pragma thumb on

s32 func_020a5d50(Unk020a5c54 *a, u32 b, s32 c) {
    s32 i = a->mUnk_04;
    a->mUnk_04 = i + 1;
    if (a->mUnk_04 == 2) {
        a->mUnk_04 = 0;
    }
    a->mUnk_00++;
    if (a->mUnk_00 == 0) {
        a->mUnk_00 = 1;
    }
    NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
    NNSSndSeqPlayer **h = &a->mUnk_134[i];
    NNS_SndPlayerStopSeq(h, 0);
    NNS_SndHeapLoadState(a->mUnk_14[i], a->mUnk_13c[i]);
    b &= 0xff;
    func_020bf3cc(a->mUnk_08[b], a->mUnk_14[i]);
    NNS_SndArcPlayerStartSeqArcEx(h, i + 10, -1, -1, 0, b);
    NNS_SndPlayerSetVolume(h, c);
    a->mUnk_144[i] = a->mUnk_00;
    return a->mUnk_00;
}
