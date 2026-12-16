#pragma once

#include "types.h"
#include "linked_list_ops.h"

// A fader: it fades a value from mOrigin to mTarget over mFrame steps.
typedef struct NNSSndFader {
    /* 00 */ s32 mOrigin;
    /* 04 */ s32 mTarget;
    /* 08 */ s32 mCounter;
    /* 0c */ s32 mFrame;
} NNSSndFader;

// Playback settings of a sequence: bank, volume, priorities and player number.
typedef struct NNSSndSeqParam {
    /* 0 */ u16 mBankNo;
    /* 2 */ u8 mVolume;
    /* 3 */ u8 mChannelPrio;
    /* 4 */ u8 mPlayerPrio;
    /* 5 */ u8 mPlayerNo;
    /* 6 */ u16 mReserved;
} NNSSndSeqParam;

// A sequence archive: mBaseOffset, mCount and the mInfo records.
typedef struct NNSSndSeqArc {
    /* 00 */ u8 mUnk_00[0x18];
    /* 18 */ u32 mBaseOffset;
    /* 1c */ u32 mCount; // number of records
    /* 20 */ u32 mInfo[3];
} NNSSndSeqArc;

// Entry of a sequence archive: where the sequence data starts and its playback settings.
typedef struct NNSSndSeqArcSeqInfo {
    /* 00 */ u32 mOffset;
    /* 04 */ NNSSndSeqParam mParam;
} NNSSndSeqArcSeqInfo;

#define TEX4X4_PALETTE_FOUR_COLOR 0x8000
#define TEXTURE_PALETTE_FEW_COLORS 0x8000

#ifdef __cplusplus
extern "C" {
#endif

NNSSndSeqArcSeqInfo *NNSi_SndSeqArcGetSeqInfo(NNSSndSeqArc *archive, s32 entry);
u32 NNSi_SndFaderIsFinished(NNSSndFader *fade);
void NNSi_SndFaderUpdate(NNSSndFader *fade);

#ifdef __cplusplus
}
#endif
