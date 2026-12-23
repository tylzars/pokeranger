#include "main/code_02045984.h"
#include "main/code_020459f0.h"

#pragma thumb on

const SegmentChainData *GetSegmentChainData(int kind) {
    if (kind == 0x77) {
        return GetKind119ChainData();
    }
    return NULL;
}
