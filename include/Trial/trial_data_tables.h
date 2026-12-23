#pragma once

#include "types.h"

struct TrialCommand;
struct TrialData;

extern TrialData *gTrialData;

typedef struct TrialTableEntry {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ TrialCommand *mCommands;
    /* 08 */ u8 pad_08[0x2];
    /* 0a */ u16 mEncountKind;
    /* 0c */ s32 mEncountTextId;
    /* 10 */ u8 pad_10;
    /* 11 */ u8 mUseFixedSeed;
    /* 12 */ u8 mKeepsStats;
    /* 13 */ u8 pad_13[0x2];
    /* 15 */ u8 mKeepsBestResults;
    /* 16 */ u8 mUseEndEffect;
    /* 17 */ u8 mKeepsDataFiles;
    /* 18 */ s32 mNameTextId;
    /* 1c */ s32 mRankNameTextId;
    /* 20 */ s32 mTypeNameTextId;
    /* 24 */ s32 mTextId;
} TrialTableEntry;

typedef struct TrialSummary {
    /* 0 */ u16 mCommandsSize;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} TrialSummary;
