#include "main/code_0201950c.h"
#include "main/code_020147d4.h"
#include "main/code_0201800c.h"
#include "main/code_02019218.h"
#include "types.h"
#include "main/code_0201a0ac.h"
#include "main/code_0201a564.h"
#include "main/code_0201a5c8.h"
#include "main/code_0206fd84.h"
#include "main/code_02053f70.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "main/code_02001650.h"
#include "cpu_copy_fill_2.h"
#include "code_020c7d94.h"
#include "code_020cbe2c.h"
#include "main/code_0209b0fc.h"
#include "main/code_0201a654.h"
#include "main/code_02019288.h"
#include "main/code_020b0820.h"
#include "main/code_020af688.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020b44a0.h"

#pragma thumb on

static u8 data_020f18a4;
static u8 data_020f189c;
static u8 data_020f18a0;
static s32 data_020f18a8;
static u8 data_020e50d8 = 1;
static u8 data_020e50dc = 1;
s32 data_020e50e0 = 1;
static char data_020e5138[] = "mission/set_delivery002.dat";
static char data_020e5170[] = "mission/set_delivery004.dat";
static char data_020e518c[] = "mission/set_delivery005.dat";
static char data_020e50e4[] = "mission/set_delivery007.dat";
static char data_020e5100[] = "mission/set_delivery001.dat";
static char data_020e5154[] = "mission/set_delivery003.dat";
static char data_020e51a8[] = "mission/set_delivery006.dat";
static char data_020e511c[] = "mission/set_delivery008.dat";
const Unk020dd264 gDeliveryMissionPaths = {{data_020e5100, data_020e5138, data_020e5154, data_020e5170, data_020e518c,
                                            data_020e51a8, data_020e50e4, data_020e511c}};
static const Unk020dd284 gMissionProgressTable[13] = {
    {13, 0x100e}, {12, 0x100d}, {11, 0x100c}, {10, 0x100b}, {9, 0x100a}, {8, 0x1007}, {7, 0x1006},
    {6, 0x1005},  {5, 0x1004},  {4, 0x1003},  {3, 0x1002},  {1, 0x1001}, {0, 0},
};

static inline s32 func_02019ff8_inline(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02019ff8_inline2(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

void RefreshAllTotalStats(PlayStats *stats) {
    UpdateTotalStats(stats, 0x21000000, 0);
    UpdateTotalStats(stats, 0x13000000, 0);
}

void LoadDeliveryMissions() {
    Unk020dd264 paths = gDeliveryMissionPaths;
    s32 i;
    for (i = 0; i < 8; i++) {
        CompressibleFile f;
        InitFile(&f);
        if (OpenCompressibleFile(&f, paths.mUnk_00[i])) {
            u8 *data = (u8 *) func_020b20e8(func_02019ff8_inline2(&f, 1));
            ReadFileData(&f, data, 0);
            DC_FlushRange(data, GetFileDataSize(&f));
            RegisterDeliveryMission(gGameData, (Unk020155c8 *) data);
            func_020b20b0(data);
        }
        if (func_02019ff8_inline(&f)) {
            FS_CloseFile(&f);
        }
    }
}

void InitCommonData(GameData *game) {
    MI_CpuFill8(game, 0, 0x260c);
    game->mUnk_0000 = 1;
    game->mUnk_0001 = 1;
    game->mUnk_0002 = 1;
    game->mUnk_0003 = 2;
    game->mUnk_0008 = 0;
    game->mDeliveryFlags = 0;
    game->mUnk_0010 = ComputeRandomFromMacAndTime();
}

void InitSaveData(SaveData *save) {
    s32 i;
    s32 j;
    s32 k;
    MI_CpuFill8(save, 0, 0x30d4);
    save->mUnk_0001 = 0;
    save->mUnk_0003 = 0;
    save->mUnk_000e.mUnk_00[0] = 0;
    save->mUnk_000c = data_020f18a8;
    for (i = 0; i < 0x100; i++) {
        save->mUnk_0030.mUnk_00[i] = 0;
    }
    for (i = 0; i < 0x7b; i++) {
        Unk020f4fc8 *d = data_020f4fc8;
        save->mUnk_0430.mUnk_00[i] = i != 0 ? d->mUnk_0c[i & 0xffff].mUnk_04 : 0;
    }
    for (i = 0; i < 0x25; i++) {
        save->mUnk_061c.mUnk_00[i] = 0;
    }
    save->mUnk_0030.mUnk_00[0x69] = 1;
    save->mUnk_0030.mUnk_00[0xcd] = 0xdac;
    save->mUnk_0030.mUnk_00[0xcf] = 0x1388;
    save->mUnk_0030.mUnk_00[0x7e] = 0xc350;
    for (j = 0; j < 0xd6; j++) {
        save->mUnk_0654.mUnk_00[j] = 0;
    }
    for (i = 0; i < 0x90; i++) {
        if (i > 18) {
            save->mUnk_072a.mUnk_00[i] = 0;
        } else {
            save->mUnk_072a.mUnk_00[i] = 1;
        }
    }
    func_0201a74c(&save->mUnk_07bc);
    save->mUnk_0641 = data_020e50d8;
    save->mUnk_0642 = data_020e50dc;
    save->mUnk_0644 = 999;
    save->mUnk_0646 = 999;
    save->mUnk_0648 = 0;
    save->mUnk_0649 = 0;
    save->mUnk_064a = 0;
    save->mUnk_064b = 0;
    save->mUnk_064c = 0;
    s32 tick = OS_GetTick();
    save->mUnk_0cb8 = tick | 1;
    for (i = 0; i < 0x41; i++) {
        save->mUnk_0cbc.mUnk_000[i].mUnk_00 = 0;
        save->mUnk_0cbc.mUnk_000[i].mUnk_01 = 0;
        save->mUnk_0cbc.mUnk_000[i].mUnk_04 = 0x14996ff;
    }
    save->mUnk_0ec4.mUnk_000 = 0;
    save->mUnk_14e0.mUnk_00 = 0;
    save->mUnk_151c.mUnk_00 = 0;
    save->mUnk_1644.mUnk_000 = 0;
    save->mUnk_1e48.mUnk_0000 = 0;
}

void GameData::SetupNewGame() {
    SaveData *t = (SaveData *) ::operator new(0x30d4);
    InitSaveData(t);
    ApplySaveData(this, t);
    ::operator delete(t);
}

void ApplySaveData(GameData *game, SaveData *save) {
    func_0201a654(gPlayStats, save);
    MI_CpuCopy8(save, &game->mUnk_260c, 0x30d4);
    game->mLocalPlayerIndex = 0;
    SetLocalRecordIndex(game);
    game->mUnk_56e8 = 0;
    game->mPlayerCount = 1;
    LoadPlayerRecord(game->mPlayerRecords, save);
    if (save->mUnk_151c.mUnk_00 != 0) {
        gMissionData->mUnk_002 = save->mUnk_151c.mUnk_04;
        game->mUnk_741c = save->mUnk_151c.mUnk_04;
        game->mUnk_7420 = save->mUnk_151c.mUnk_08;
        game->mUnk_7424 = save->mUnk_151c.mUnk_0c;
        game->mUnk_7428 = save->mUnk_151c.mUnk_10;
        game->mUnk_7429 = save->mUnk_151c.mUnk_11;
    }
    gGameData->AddPendingCountToStat();
}

SaveData *GetSaveData(GameData *game) {
    return (SaveData *) &game->mUnk_260c;
}

void ResetSaveData(GameData *game) {
    InitSaveData((SaveData *) &game->mUnk_260c);
}

u32 GetPlayerType(PlayerRecord *record) {
    if (record->mPlayerKind == 0) {
        return 1;
    }
    return 2;
}

void LoadPlayerRecord(PlayerRecord *record, SaveData *save) {
    u16 *name = save->mUnk_000e.mUnk_00;
    s32 i;
    for (i = 0; i < 16; i++) {
        (&record->mName)[i] = *name++;
    }
    record->mUnk_004[14] = 0;
    record->mPlayerKind = save->mUnk_000c;
    for (i = 0; i < 0x100; i++) {
        record->mVariables[i] = save->mUnk_0030.mUnk_00[i];
    }
    for (i = 0; i < 0x7b; i++) {
        record->mUnk_424[i] = save->mUnk_0430.mUnk_00[i];
    }
    for (i = 0; i < 0xd6; i++) {
        if (save->mUnk_0654.mUnk_00[i] == 1) {
            record->mUnk_635[i] = 1;
        } else if (save->mUnk_0654.mUnk_00[i] == 2) {
            record->mUnk_635[i] = 2;
        } else {
            record->mUnk_635[i] = 0;
        }
    }
    for (i = 0; i < 0x90; i++) {
        record->mUnk_73c[i] = save->mUnk_072a.mUnk_00[i];
    }
    for (i = 0; i < 0x41; i++) {
        record->mMissionRecords[i].mUnk_00 = save->mUnk_0cbc.mUnk_000[i].mUnk_00;
        record->mMissionRecords[i].mUnk_01 = save->mUnk_0cbc.mUnk_000[i].mUnk_01;
        record->mMissionRecords[i].mUnk_04 = save->mUnk_0cbc.mUnk_000[i].mUnk_04;
    }
    record->mRank = save->mUnk_0641;
    record->mLevel = save->mUnk_0642;
    record->mExperience = save->mUnk_0650;
    record->mUnk_9e2 = save->mUnk_0644;
    record->mHp = save->mUnk_0646;
    record->mPartnerGauge = save->mUnk_0648;
    record->mPartnerGaugeFraction = save->mUnk_0649;
    record->mUnk_9de = save->mUnk_064a;
    record->mUnk_9df = save->mUnk_064b;
    record->mUnk_9e0 = save->mUnk_064c;
    RefreshLevelStats(record);
    SyncStatusVariables(record);
    SetProgressVariable(record);
    if (gGameData->func_020148d4() != 0) {
        record->mVariables[0xd7] = 1;
    } else {
        record->mVariables[0xd7] = 0;
    }
    if (record->mMissionRecords[0x3a].mUnk_00 == 5) {
        UnlockDeliveryMission(gGameData, 0x103b);
    }
    if (record->mMissionRecords[0x3b].mUnk_00 == 5) {
        UnlockDeliveryMission(gGameData, 0x103c);
    }
}

void SavePlayerRecord(PlayerRecord *record, SaveData *save) {
    u16 *name = &record->mName;
    s32 i;
    for (i = 0; i < 16; i++) {
        save->mUnk_000e.mUnk_00[i] = name[i];
    }
    save->mUnk_000c = record->mPlayerKind;
    for (i = 0; i < 0x100; i++) {
        save->mUnk_0030.mUnk_00[i] = record->mVariables[i];
    }
    for (i = 0; i < 0x7b; i++) {
        save->mUnk_0430.mUnk_00[i] = record->mUnk_424[i];
    }
    for (i = 0; i < 0xd6; i++) {
        if (func_02019250(record, i) != 0) {
            save->mUnk_0654.mUnk_00[i] = 1;
        } else if (func_02019218(record, i) != 0) {
            save->mUnk_0654.mUnk_00[i] = 2;
        } else {
            save->mUnk_0654.mUnk_00[i] = 0;
        }
    }
    for (i = 0; i < 0x90; i++) {
        save->mUnk_072a.mUnk_00[i] = record->mUnk_73c[i];
    }
    for (i = 0; i < 0x41; i++) {
        save->mUnk_0cbc.mUnk_000[i].mUnk_00 = record->mMissionRecords[i].mUnk_00;
        save->mUnk_0cbc.mUnk_000[i].mUnk_01 = record->mMissionRecords[i].mUnk_01;
        save->mUnk_0cbc.mUnk_000[i].mUnk_04 = record->mMissionRecords[i].mUnk_04;
    }
    save->mUnk_0641 = record->mRank;
    save->mUnk_0642 = record->mLevel;
    save->mUnk_0650 = record->mExperience;
    save->mUnk_0644 = record->mUnk_9e2;
    save->mUnk_0646 = record->mHp;
    save->mUnk_0648 = record->mPartnerGauge;
    save->mUnk_0649 = record->mPartnerGaugeFraction;
    save->mUnk_064a = record->mUnk_9de;
    save->mUnk_064b = record->mUnk_9df;
    save->mUnk_064c = record->mUnk_9e0;
}

void func_02019940(PlayerRecord *record, s32 value) {
    if (value < 0) {
        value = 0;
    } else if (value > record->mUnk_9ea) {
        value = record->mUnk_9ea;
    }
    record->mUnk_9e2 = value;
}

void SetHp(PlayerRecord *record, s32 value) {
    if (value < 0) {
        value = 0;
    } else if (value > record->mHpMax) {
        value = record->mHpMax;
    }
    record->mHp = value;
}

void SetPartnerGauge(PlayerRecord *record, s32 value) {
    if (value <= 0) {
        record->mPartnerGauge = 0;
        return;
    }
    record->mPartnerGauge = value;
    if (record->mPartnerGauge >= record->mPartnerGaugeMax) {
        record->mPartnerGauge = record->mPartnerGaugeMax;
        record->mPartnerGaugeFraction = 0;
    }
}

void SetPartnerGaugeFraction(PlayerRecord *record, s32 hundredths) {
    if (hundredths >= 100) {
        s32 q = hundredths / 100;
        record->mPartnerGauge += q;
        hundredths -= q * 100;
    }
    if (record->mPartnerGauge >= record->mPartnerGaugeMax) {
        record->mPartnerGauge = record->mPartnerGaugeMax;
        hundredths = 0;
    }
    record->mPartnerGaugeFraction = hundredths;
}

static inline s32 func_0201984c_inline2(PlayerRecord *a, s32 i, const Unk020dd284 *const p) {
    return (p[i].mUnk_04 > 0x1000) ? (a->mMissionRecords[p[i].mUnk_04 - 0x1000].mUnk_01 != 0) : 0;
}

u32 GetMissionProgress(PlayerRecord *record) {
    u32 progress = 0;
    s32 i;
    for (i = 0; i < 13; i++) {
        if (func_0201984c_inline2(record, i, gMissionProgressTable) != 0) {
            progress = gMissionProgressTable[i].mUnk_00;
            break;
        }
    }
    return progress;
}

u32 func_02019824(PlayerRecord *record) {
    u32 value = record->mVariables[0x67];
    if (value != GetStat(gPlayStats, 0x1100001c)) {
        value = 0;
    }
    return value;
}

u8 GetLevelCap(PlayerRecord *record) {
    GameData *game = gGameData;
    s32 rank = record->mRank;
    if (rank < 1) {
        rank = 1;
    } else if (rank > game->mRankMax) {
        rank = game->mRankMax;
    }
    return (game->mRankTable + rank * 12 - 12)[5];
}

u32 GetNextLevelExperience(PlayerRecord *record) {
    s32 level = record->mLevel;
    if (level <= 0) {
        return 0;
    }
    GameData *const game = gGameData;
    if (level < game->mLevelMax) {
        s32 nextLevel = level + 1;
        if (nextLevel < 1) {
            nextLevel = 1;
        } else if (nextLevel > game->mLevelMax) {
            nextLevel = game->mLevelMax;
        }
        return (game->mLevelTable + nextLevel)[-1].mExperience;
    }
    return 0;
}

u32 GetLevelExperience(PlayerRecord *record) {
    s32 level = record->mLevel;
    GameData *game;
    if (level <= 0) {
        return 0;
    }
    game = gGameData;
    if (level < game->mLevelMax) {
        if (level < 1) {
            level = 1;
        } else if (level > game->mLevelMax) {
            level = game->mLevelMax;
        }
        return (game->mLevelTable + level)[-1].mExperience;
    }
    return 0;
}

void AddExperience(PlayerRecord *record, u32 points) {
    u64 total = (u64) ((u32) record->mExperience) + points;
    s32 cap;
    GameData *game;
    if (total > 0x7fffffff) {
        record->mExperience = 0x7fffffff;
    } else {
        record->mExperience = total;
    }
    cap = GetLevelCap(record);
    game = gGameData;
    if (cap < game->mLevelMax) {
        s32 e = cap + 1;
        u32 limit;
        if (e < 1) {
            e = 1;
        } else {
            game = gGameData;
            if (e > game->mLevelMax) {
                e = game->mLevelMax;
            }
        }
        limit = (game->mLevelTable + e)[-1].mExperience;
        if (record->mExperience >= limit) {
            record->mExperience = limit - 1;
        }
    }
}

LevelRow *GetLevelRowForExperience(PlayerRecord *record) {
    GameData *game = gGameData;
    s32 e = 1;
    LevelRow *row;
    s32 cap;
    u32 experience;
    s32 level;
    if (e < 1) {
        e = 1;
    } else if (e > game->mLevelMax) {
        e = game->mLevelMax;
    }
    row = game->mLevelTable + e - 1;
    cap = GetLevelCap(record);
    experience = record->mExperience;
    level = 0;
    while (level <= cap) {
        if (experience < row->mExperience) {
            break;
        }
        level++;
        row++;
    }
    if (level > cap) {
        level = cap;
    }
    game = gGameData;
    if (level < 1) {
        level = 1;
    } else if (level > game->mLevelMax) {
        level = game->mLevelMax;
    }
    return game->mLevelTable + level - 1;
}

void RefreshLevelStats(PlayerRecord *record) {
    u8 *rankRow;
    LevelRow *levelRow;
    s32 level;
    s32 rank;
    GameData *game = gGameData;
    rank = record->mRank;
    if (rank < 1) {
        rank = 1;
    } else if (rank > game->mRankMax) {
        rank = game->mRankMax;
    }
    rankRow = game->mRankTable + rank * 12 - 12;
    level = record->mLevel;
    if (level < 1) {
        level = 1;
    } else if (level > game->mLevelMax) {
        level = game->mLevelMax;
    }
    levelRow = game->mLevelTable + level - 1;
    record->mUnk_9ea = data_020f18a4 + (rankRow[2] + record->mUnk_9de);
    record->mUnk_9ee = data_020f18a0 + (rankRow[3] + record->mUnk_9e0);
    record->mPartnerGaugeMax = rankRow[4];
    record->mHpMax = data_020f189c + (levelRow->mHpMax + record->mUnk_9df);
    record->mUnk_9e8 = func_02014908(levelRow);
    record->mUnk_9e6 = levelRow->mUnk_08;
    func_02019940(record, record->mUnk_9e2);
    SetHp(record, record->mHp);
    SetPartnerGaugeFraction(record, record->mPartnerGaugeFraction);
}

void SyncStatusVariables(PlayerRecord *record) {
    record->mVariables[4] = record->mRank;
    record->mVariables[0x68] = record->mLevel;
    record->mVariables[0xc8] = record->mPlayerKind == 0 ? 1 : 0;
}

void SetProgressVariable(PlayerRecord *record) {
    record->mVariables[0xc9] = GetMissionProgress(record);
}
