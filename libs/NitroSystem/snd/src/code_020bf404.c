#include "code_020bf404.h"

BOOL func_020bf404(s32 a, NNSSndHeap *b) {
    return NNSi_SndArcLoadSeqArc(a, 0xff, b, 1, 0) == NNS_SND_ARC_LOAD_SUCESS;
}

BOOL func_020bf43c(s32 a, NNSSndHeap *b) {
    return NNSi_SndArcLoadSeq(a, 0xff, b, 1, 0) == NNS_SND_ARC_LOAD_SUCESS;
}
