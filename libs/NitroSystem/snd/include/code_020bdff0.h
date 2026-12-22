#pragma once

#include "types.h"
#include "code_020beeb4.h"

#ifdef __cplusplus
extern "C" {
#endif

NNSSndArcWaveArcInfo *ArcGetWaveArcInfo(s32 waveArcNo);
NNSSndArcBankInfo *ArcGetBankInfo(s32 bankNo);
NNSSndArcSeqArcInfo *ArcGetSeqArcInfo(s32 seqArcNo);
NNSSndArcSeqInfo *ArcGetSeqInfo(s32 seqNo);

#ifdef __cplusplus
}
#endif
