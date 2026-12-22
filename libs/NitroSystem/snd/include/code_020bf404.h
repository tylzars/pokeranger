#pragma once

#include "types.h"
#include "code_020beeb4.h"

#ifdef __cplusplus
extern "C" {
#endif

BOOL ArcLoadSeqArc(s32 seqArcNo, NNSSndHeap *heap);
BOOL ArcLoadSeq(s32 seqNo, NNSSndHeap *heap);

#ifdef __cplusplus
}
#endif
