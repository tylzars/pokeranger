#pragma once

#include "types.h"

struct Unk0201b174B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24;
    /* 28 */ u32 mUnk_28;
    /* 2c */ u32 mUnk_2c[4][3];
};

struct Unk0201b174C {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20[4][3];
};

struct Unk0201b174D {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20[4][3];
};

struct Unk0201b174E {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24[4][3];
};

struct MissionData {
    /* 000 */ s16 mMissionId;
    /* 002 */ s16 mUnk_002;
    /* 004 */ u32 mVariables[32];
    /* 084 */ u32 mUnk_084[32];
    /* 104 */ u8 *mMissionInfo;
    /* 108 */ u8 *mMapEvents;
    /* 10c */ u8 *mYakuMessages;
    /* 110 */ u8 *mMissionTricks;
    /* 114 */ u8 *mMissionScores;
    /* 118 */ u8 *mPointList;
    /* 11c */ u8 *mEventList;
    /* 120 */ u8 *mNpcList;
    /* 124 */ u8 *mNpcParams;
    /* 128 */ u16 mMissionTrickCount;
    /* 12a */ u16 mMissionScoreCount;
    /* 12c */ u16 mEventCount;
    /* 12e */ u16 mMapEventCount;
    /* 130 */ u16 mYakuMessageCount;
    /* 132 */ u16 mNpcCount;
    /* 134 */ u8 **mUnk_134;
    /* 138 */ u8 *mMissionFile;
    /* 13c */ Unk0201b174B *mConvertedNpcList;
    /* 140 */ u8 *mScenarioFile;
    /* 144 */ u8 *mScenarioList;
    /* 148 */ s32 mMissionMax;
    /* 14c */ u8 *mUnk_14c;
    /* 150 */ u8 *mUnk_150;
    /* 154 */ u8 *mUnk_154;
    /* 158 */ u32 mUnk_158;
    /* 15c */ u32 mUnk_15c;
    /* 160 */ u32 mUnk_160;
    /* 164 */ char mUnk_164[1];
    /* 165 */ u8 mUnk_165[0x3f];
    /* 1a4 */ char mUnk_1a4[1];
    /* 1a5 */ u8 mUnk_1a5[0x3f];
    /* 1e4 */ char mUnk_1e4[1];
};

s32 LoadMissionFile(MissionData *missionData);
