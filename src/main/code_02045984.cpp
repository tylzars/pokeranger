#include "main/code_02045984.h"
#include "main/code_020459f0.h"
#include "main/code_0202cb30.h"

#pragma thumb on

const SegmentChainData *GetSegmentChainData(int kind) {
    if (kind == SPECIES_HAGANEIL) {
        return GetHaganeilChainData();
    }
    return NULL;
}
