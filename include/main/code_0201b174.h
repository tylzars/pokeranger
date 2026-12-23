#pragma once

#include "types.h"

struct Unk0201b174B {
    /* 00 */ u16 mPlayerId;
    /* 02 */ u16 mPokemonId;
    /* 04 */ u16 mYakumonoId;
    /* 06 */ u16 mItemId;
    /* 08 */ u16 mCharacterId;
    /* 0a */ u16 mMapId;
    /* 0c */ u16 mX;
    /* 0e */ u16 mZ;
    /* 10 */ s16 mDirectionDegrees;
    /* 12 */ u16 mFlags;
    /* 14 */ u32 mTalkMessageId;
    /* 18 */ u32 mAltTalkMessageId;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mTalkScriptId;
    /* 28 */ u32 mScriptId;
    /* 2c */ u32 mConditionWords[4][3];
};

struct CharacterSpawnFormat0 {
    /* 00 */ u32 mPlayerId;
    /* 04 */ u32 mMapId;
    /* 08 */ u32 mX;
    /* 0c */ u32 mZ;
    /* 10 */ s16 mDirectionDegrees;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ u32 mTalkMessageId;
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ u32 mScriptId;
    /* 20 */ u32 mConditionWords[4][3];
};

struct CharacterSpawnFormat1 {
    /* 00 */ u16 mPlayerId;
    /* 02 */ u16 mPokemonId;
    /* 04 */ u16 mYakumonoId;
    /* 06 */ u16 mItemId;
    /* 08 */ u16 mCharacterId;
    /* 0a */ u16 mMapId;
    /* 0c */ u16 mX;
    /* 0e */ u16 mZ;
    /* 10 */ s16 mDirectionDegrees;
    /* 12 */ u16 mFlags;
    /* 14 */ u32 mTalkMessageId;
    /* 18 */ u32 mTalkScriptId;
    /* 1c */ u32 mScriptId;
    /* 20 */ u32 mConditionWords[4][3];
};

struct CharacterSpawnFormat2 {
    /* 00 */ u16 mPlayerId;
    /* 02 */ u16 mPokemonId;
    /* 04 */ u16 mYakumonoId;
    /* 06 */ u16 mItemId;
    /* 08 */ u16 mCharacterId;
    /* 0a */ u16 mMapId;
    /* 0c */ u16 mX;
    /* 0e */ u16 mZ;
    /* 10 */ s16 mDirectionDegrees;
    /* 12 */ u16 mFlags;
    /* 14 */ u32 mTalkMessageId;
    /* 18 */ u32 mAltTalkMessageId;
    /* 1c */ u32 mTalkScriptId;
    /* 20 */ u32 mScriptId;
    /* 24 */ u32 mConditionWords[4][3];
};

struct MissionData {
    /* 000 */ s16 mMissionId;
    /* 002 */ s16 mRequestedId;
    /* 004 */ u32 mVariables[32];
    /* 084 */ u32 mPlayerVariables[32];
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
    /* 134 */ u8 **mLoadedData;
    /* 138 */ u8 *mMissionFile;
    /* 13c */ Unk0201b174B *mConvertedNpcList;
    /* 140 */ u8 *mScenarioFile;
    /* 144 */ u8 *mScenarioList;
    /* 148 */ s32 mMissionMax;
    /* 14c */ u8 *mScriptData;
    /* 150 */ u8 *mParamData;
    /* 154 */ u8 *mMessages;
    /* 158 */ u32 mScriptDataSize;
    /* 15c */ u32 mParamDataSize;
    /* 160 */ u32 mUnk_160;
    /* 164 */ char mFilePath[1];
    /* 165 */ u8 mUnk_165[0x3f];
    /* 1a4 */ char mScriptFilePath[1];
    /* 1a5 */ u8 mUnk_1a5[0x3f];
    /* 1e4 */ char mParamFilePath[1];
};

s32 LoadMissionFile(MissionData *missionData);
