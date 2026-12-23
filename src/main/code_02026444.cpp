#include "main/code_02026444.h"
#include "main/code_020346f0.h"
#include "main/code_02027124.h"

#pragma thumb off

// Counts down what is left of the mode, then starts the next queued mode or mode 0
void AdvanceCaptureLineType(CaptureLine *captureLine) {
    s32 i;
    if (captureLine->mUnk_e1f8 == 0) {
        return;
    }
    if (captureLine->mUnk_e200 != 0) {
        if (captureLine->mUnk_e2ac != 0) {
            (*(s32 *) &captureLine->mUnk_e200)--;
        }
    }
    if (captureLine->mUnk_e200 != 0) {
        return;
    }
    captureLine->mUnk_0178[1].func_v2(13);
    if (captureLine->mUnk_e2a8 > 0) {
        func_020273bc(captureLine, captureLine->mUnk_e208[0].mUnk_00, captureLine->mUnk_e208[0].mUnk_04, 0);
        captureLine->mUnk_e2a8--;
        for (i = 0; i < captureLine->mUnk_e2a8; i++) {
            captureLine->mUnk_e208[i].mUnk_00 = captureLine->mUnk_e208[i + 1].mUnk_00;
            captureLine->mUnk_e208[i].mUnk_04 = captureLine->mUnk_e208[i + 1].mUnk_04;
            captureLine->mUnk_e208[i].mUnk_08 = captureLine->mUnk_e208[i + 1].mUnk_08;
            captureLine->mUnk_e208[i].mUnk_0c = captureLine->mUnk_e208[i + 1].mUnk_0c;
        }
    } else {
        data_020f18c8->vfunc_79(0);
        func_020273bc(captureLine, 0, 0, 0);
    }
}
