#pragma once

#include "types.h"
#include "code_020beeb4.h"

#ifdef __cplusplus
extern "C" {
#endif

SNDWaveArc *LoadWaveArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
SNDBankData *LoadBank(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndSeqArc *LoadSeqArc(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);
NNSSndSeqData *LoadSeq(u32 fileId, NNSSndHeap *heap, BOOL bSetAddr);

#ifdef __cplusplus
}
#endif
