#include "main/code_02017adc.h"

void ClampStillFrames(Unk02017adc *party) {
    if (party->mUnk_9e8 > 40) {
        party->mUnk_9e8 = 40;
    }
}
