#include "code_020bf3cc.h"

BOOL ArcLoadBank(s32 bankNo, NNSSndHeap *heap) {
    return NNSi_SndArcLoadBank(bankNo, 255, heap, 1, 0) == 0;
}
