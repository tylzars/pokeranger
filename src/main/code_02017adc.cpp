#include "main/code_02017adc.h"
#include "main/code_02017a30.h"

void ClampStillFrames(Unk02017a30 *party) {
    if (party->mUnk_9e8 > 40u) {
        party->mUnk_9e8 = 40;
    }
}
