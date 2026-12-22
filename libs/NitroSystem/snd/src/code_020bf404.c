#include "code_020bf404.h"

BOOL ArcLoadSeq(s32 seqNo, NNSSndHeap *heap) {
    return NNSi_SndArcLoadSeq(seqNo, 0xff, heap, TRUE, NULL) == NNS_SND_ARC_LOAD_SUCESS;
}

BOOL ArcLoadSeqArc(s32 seqArcNo, NNSSndHeap *heap) {
    return NNSi_SndArcLoadSeqArc(seqArcNo, 0xff, heap, TRUE, NULL) == NNS_SND_ARC_LOAD_SUCESS;
}
