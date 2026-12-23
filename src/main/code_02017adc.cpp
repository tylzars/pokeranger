#include "main/code_02017adc.h"
#include "main/code_02017a30.h"

void ClampStillFrames(Party *party) {
    if (party->mStillFrames > 40u) {
        party->mStillFrames = 40;
    }
}
