#pragma once

#include "types.h"
#include "main/code_0201c184.h"

struct Unk02003260A;
struct SaveData;
struct StoredPlayStats;
struct PlayStats;
struct MissionData;
struct Yakumono;
struct Unk020f18b4B;
class Character;

struct ScenarioListEntry {
    /* 0x00 */ u8 mUnk_00[32];
    /* 0x20 */ u8 mUnk_20;
    /* 0x21 */ u8 mUnk_21;
    /* 0x22 */ u16 mUnk_22;
    /* 0x24 */ u32 mUnk_24;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ u16 mUnk_2a;
    /* 0x2c */ char mUnk_2c[32];
    /* 0x4c */ u16 mUnk_4c;
    /* 0x4e */ u16 mUnk_4e;
    /* 0x50 */ u32 mUnk_50;
    /* 0x54 */ u32 mUnk_54;
    /* 0x58 */ u32 mUnk_58;
    /* 0x5c */ u16 mUnk_5c;
    /* 0x5e */ u16 mUnk_5e;
    /* 0x60 */ u32 mUnk_60;
};

struct YakuMessageEntry {
    /* 0x00 */ u16 mYakumonoId;
    /* 0x02 */ u16 mPokemonId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mMessageId;
    /* 0x08 */ u16 mScriptId;
    /* 0x0a */ u16 mQueuedScriptId;
    /* 0x0c */ u16 mHelpDoneScriptId;
    /* 0x0e */ u16 mCharacterId;
    /* 0x10 */ Condition mFirstCondition;
    /* 0x1c */ Condition mSecondCondition;
    /* 0x28 */ Condition mThirdCondition;
    /* 0x34 */ Condition mFourthCondition;
};

struct MapEventEntry {
    /* 0x00 */ u16 mUnk_00;
    /* 0x02 */ u16 mUnk_02;
    /* 0x04 */ s16 mUnk_04;
    /* 0x06 */ s16 mUnk_06;
    /* 0x08 */ u16 mUnk_08;
    /* 0x0a */ u8 pad_0a[0x2];
    /* 0x0c */ Condition mFirstCondition;
    /* 0x18 */ Condition mSecondCondition;
    /* 0x24 */ Condition mThirdCondition;
    /* 0x30 */ Condition mFourthCondition;
};

void LoadPlayStats(PlayStats *stats, SaveData *save);
void SavePlayStats(PlayStats *stats, SaveData *save);
void ClearStoredPlayStats(StoredPlayStats *stored);
s32 func_0201a764(s64 value);
s32 func_0201a788(s64 value);
s32 func_0201a7b0(s64 value);

typedef struct Unk020f18b4 {
    s32 GetMapMissionId(s32 b);
    s32 IsMissionNonFreeBySecondFlag();
    s32 IsMissionNonFreeByIdOrFirstFlag();
    /* 000 */ s16 mMissionId;
    /* 002 */ s16 mUnk_002;
    /* 004 */ u32 mUnk_004[1];
    /* 008 */ u8 pad_008[0x7c];
    /* 084 */ u32 mUnk_084[1][32];
    /* 104 */ u8 pad_104[0x30];
    /* 134 */ Unk020f18b4B *mLoadedData;
    /* 138 */ u8 pad_138[0xc];
    /* 144 */ ScenarioListEntry *mScenarioList;
    /* 148 */ u8 pad_148[0x4];
    /* 14c */ void *mUnk_14c;
    /* 150 */ void *mUnk_150;
    /* 154 */ void *mUnk_154;
    /* 158 */ u32 mUnk_158;
    /* 15c */ u32 mUnk_15c;
} Unk020f18b4;

void CopyDeliveriesToScenarioList(Unk020f18b4 *data);
BOOL func_0201a8a8(Unk020f18b4 *data, s32 b, s32 c, s32 d);
s32 func_0201a904(Unk020f18b4 *data, s32 b, s32 c, char *path, char *scriptPath, char *paramPath);
s32 FindYakuHelpDoneScriptId(Unk020f18b4 *data, Yakumono *yakumono);
s32 FindYakuQueuedScriptId(Unk020f18b4 *data, Character *character);
s32 FindYakuMessageId(Unk020f18b4 *data, Character *character);
s32 FindYakuScriptId(Unk020f18b4 *data, Unk02003260A *character);
BOOL func_0201ae9c(Unk020f18b4 *data, s32 b, s32 c, u32 *d, u8 *e);
BOOL func_0201af48(Unk020f18b4 *data, s32 b, s32 c, u32 *d);
void func_0201afe4(MissionData *data, s32 b, s32 c);
s32 func_0201b088(MissionData *data);
