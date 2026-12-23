#pragma once

#include "types.h"

struct TrialCommand;
struct Unk020f4fbc;

extern Unk020f4fbc *gTrialData;

Unk020f4fbc *ReleaseTrialData(Unk020f4fbc *data);
Unk020f4fbc *LoadTrialData(Unk020f4fbc *data);

typedef struct TrialTableEntry {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ TrialCommand *mCommands;
    /* 08 */ u8 pad_08[0x2];
    /* 0a */ u16 mUnk_0a;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 pad_10;
    /* 11 */ u8 mUseFixedSeed;
    /* 12 */ u8 mKeepsStats;
    /* 13 */ u8 pad_13[0x2];
    /* 15 */ u8 mKeepsBestResults;
    /* 16 */ u8 mUseEndEffect;
    /* 17 */ u8 mKeepsDataFiles;
    /* 18 */ s32 mUnk_18;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
} TrialTableEntry;

typedef struct TrialSummary {
    /* 0 */ u16 mUnk_00;
    /* 2 */ u16 mUnk_02;
    /* 4 */ u16 mUnk_04;
    /* 6 */ u16 mUnk_06;
} TrialSummary;
