#include "main/code_020a5c54.h"
#include "code_020be190.h"

#pragma thumb on

s32 func_020a5c54(Unk020a5c54 *a) {
    s32 i;
    s32 z = 0;
    for (i = 0; i < 2; i++) {
        if (a->mUnk_144[i] == 0) {
            return 1;
        }
        NNS_SndArcSetCurrent((NNSSndArc *) a->mUnk_1c[i]);
        s32 r = (a->mUnk_134[i] != 0) ? 1 : z;
        if (r == 0) {
            return 1;
        }
    }
    return 0;
}
