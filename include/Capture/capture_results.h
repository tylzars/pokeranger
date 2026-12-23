#pragma once

#include "types.h"
#include "Character/character_handle_struct.h"

struct TrialResult {
    /* 00 */ u8 mCleared;
    /* 01 */ u8 mEndRequested;
    /* 02 */ u8 mKeepsBestResults;
    /* 03 */ u8 mUnk_03;
    /* 04 */ s32 mScore;
    /* 08 */ s32 mCaptureCount;
    /* 0c */ u32 mPlayFrames;
};

struct CompeResult {
    /* 00 */ u8 mCompeTimeUp;
    /* 01 */ u8 mCompeCancelled;
    /* 02 */ u8 mCompeKnockedOut;
    /* 03 */ u8 pad_03;
    /* 04 */ s32 mCompeScore;
    /* 08 */ s32 mCompeCaptureCount;
};

struct CaptureResult {
    CaptureResult() {
        mCharacterHandle.mCharacter = 0;
    }

    /* 00 */ s32 mPokemonId;
    /* 04 */ u8 mCaptured;
    /* 05 */ u8 pad_05[0x3];
    /* 08 */ CharacterHandle mCharacterHandle;
};

struct TrialParams;

// CaptureResults::mEndKind values
#define CAPTURE_END_ALL_CAPTURED 0
#define CAPTURE_END_TIME_UP 1
#define CAPTURE_END_NO_HP 2
#define CAPTURE_END_REQUESTED 3
#define CAPTURE_END_ONLY_KIND3 4
#define CAPTURE_END_NOT_ALL_CAPTURED 5
struct CaptureResults {
    /* 0x00 */ u32 mEndKind;
    /* 0x04 */ s16 mResultPlayerIndex;
    /* 0x06 */ s16 mResultPokemonCount;
    /* 0x08 */ s16 mTimeLimit;
    /* 0x0a */ s16 mTimeRemaining;
    /* 0x0c */ s16 mMaxCapturedAtOnce;
    /* 0x0e */ u8 pad_0e[0x2];
    /* 0x10 */ CaptureResult mResults[8];
};
