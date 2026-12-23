#include "main/code_020148d4.h"
#include "main/code_020147d4.h"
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
#include "main/code_020b0820.h"
#include "main/code_020af688.h"
#include "main/code_020a2fb4.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_020b44a0.h"
#include "main/code_0201a444.h"
#include "main/code_0201c21c.h"
#include "main/code_02003260.h"
#include "main/code_020d93b4.h"
#include "main/code_0201a104.h"
#include "main/code_0201b854.h"
#include "main/code_0201e754.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_02007bc4.h"
#include "main/code_0201dba4.h"
#include "main/code_02007818.h"
#include "main/code_0200f410.h"
#include "main/code_02006e80.h"
#include "main/code_02002e6c.h"
#include "main/code_0200405c.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02058918.h"
#include "main/code_02059db8.h"
#include "main/code_0206549c.h"
#include "main/code_02040018.h"
#include "main/code_020935ec.h"
#include "main/code_0202c408.h"
#include "main/code_020077c8.h"
#include "main/code_020b126c.h"
#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "main/code_020b1218.h"
#include "main/code_020b12cc.h"
#include "main/code_020b1478.h"
#include "code_020c1734.h"
#include "fixed_vector_math_4.h"
#include "main/code_020b46d8.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020d579c.h"
#include "main/code_020d59ac.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_02000dd8.h"
#include "main/code_02008c90.h"
#include "main/code_0201a3d8.h"
#include "code_020cf3b4.h"
#include "main/code_020029a8.h"
#include "file_archive_access_7.h"
#include "main/code_02097f4c.h"

static s32 data_020f18a8;

const u32 gExcludedVariableIds[4] = {0x78, 0x7b, 0xd1, 0xd5};

static u8 data_020f18a0;
static u8 data_020f18a4;
static u8 data_020f189c;
GameData *gGameData;
static u8 data_020e50dc = 1;
static u8 data_020e50d8 = 1;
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
            u8 *data = (u8 *) AllocBlock(func_02019ff8_inline2(&f, 1));
            ReadFileData(&f, data, 0);
            DC_FlushRange(data, GetFileDataSize(&f));
            RegisterDeliveryMission(gGameData, (Unk020155c8 *) data);
            FreeBlock(data);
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

u32 func_020194f4(PlayerRecord *a) {
    u32 v = a->mPlayerKind;
    if (v == 0) {
        return 0xc1;
    }
    if (v == 1) {
        return 0xbf;
    }
    return 0;
}

void PlayerRecord::SetItemFlag(u32 b, u32 c) {
    if (b != 0) {
        b &= 0xffff;
        if (b != 0) {
            mUnk_424[b] = c;
        }
    }
}

u32 PlayerRecord::GetItemFlag(u32 b) {
    if (b != 0) {
        b &= 0xffff;
        if (b != 0) {
            return mUnk_424[b];
        }
    }
    return 0;
}

static inline Unk020f4fc8B *func_020193c8_inline(s32 b) {
    Unk020f4fc8 *d = data_020f4fc8;
    return b > 0 && b < d->mUnk_00 ? &d->mUnk_10[b - 1] : 0;
}

void func_0201947c(PlayerRecord *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    a->SetItemFlag(e != 0 ? e->mUnk_14 : 0, 0);
}

void func_02019448(PlayerRecord *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    a->SetItemFlag(e != 0 ? e->mUnk_14 : 0, 1);
}

int func_02019408(PlayerRecord *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    if (a->GetItemFlag(e != 0 ? e->mUnk_14 : 0) == 0) {
        return TRUE;
    }
    return FALSE;
}

int func_020193c8(PlayerRecord *a, s32 b) {
    Unk020f4fc8B *e = func_020193c8_inline(b);
    if (a->GetItemFlag(e != 0 ? e->mUnk_14 : 0) == 1) {
        return TRUE;
    }
    return FALSE;
}

enum Unk0201936cA { Unk0201936cA_0, Unk0201936cA_1 };

static inline Unk0201936cA func_0201936c_inline(Unk020f4fc8 *a, s32 b) {
    Unk0201936cA c = Unk0201936cA_0;
    if (b > 0 && b < a->mUnk_00) {
        c = Unk0201936cA_1;
    }
    return c;
}

static inline Unk020f4fc8B *func_0201936c_inline2(Unk020f4fc8 *a, s32 b) {
    return func_0201936c_inline(a, b) ? &a->mUnk_10[b - 1] : 0;
}

s32 func_0201936c(PlayerRecord *a, s32 b) {
    s32 c = 0;
    for (s32 i = 0; i < 0x7e; i++) {
        Unk020f4fc8B *d = func_0201936c_inline2(data_020f4fc8, i);
        if (d != 0 && d->mUnk_04 == b) {
            if (func_020193c8(a, i) != 0) {
                c++;
            }
        }
    }
    return c;
}

void PlayerRecord::func_0201931c() {
    s32 i;
    for (i = 1; i < 0xd6; i++) {
        s32 f = i == 0x5b ? 1 : i == 0xd5 ? 1 : i == 0x87 ? 1 : 0;
        if (f == 0) {
            if (mUnk_635[i] != 2) {
                return;
            }
        }
    }
    mVariables[0x65] = 1;
}

void func_020192f4(PlayerRecord *a, s32 b) {
    a->mUnk_635[b] = 0;
    SetStatEntry(gPlayStats, 0x31000000, b, 0);
}

void func_020192c0(PlayerRecord *a, s32 b) {
    if (a->mUnk_635[b] < 1) {
        a->mUnk_635[b] = 1;
    }
    SetStatEntry(gPlayStats, 0x31000000, b, 1);
}

void func_02019288(PlayerRecord *a, s32 b) {
    if (a->mUnk_635[b] < 2) {
        a->mUnk_635[b] = 2;
    }
    SetStatEntry(gPlayStats, 0x31000000, b, 1);
    a->func_0201931c();
}

s32 func_02019250(PlayerRecord *a, u32 b) {
    if (a->mUnk_635[b] != 1) {
        return FALSE;
    }
    if (GetStatEntry(gPlayStats, 0x31000000, b) == 1) {
        return TRUE;
    }
    return FALSE;
}

s32 func_02019218(PlayerRecord *a, u32 b) {
    if (a->mUnk_635[b] != 2) {
        return FALSE;
    }
    if (GetStatEntry(gPlayStats, 0x31000000, b) == 1) {
        return TRUE;
    }
    return FALSE;
}

void func_02019214(PlayerRecord *a, s32 b) {}

void func_02019210(PlayerRecord *a, s32 b) {}

s32 func_0201920c(PlayerRecord *a, u32 b) {
    return 1;
}

s32 func_02019208(PlayerRecord *a, u32 b) {
    return 1;
}

u32 func_02019164(PlayerRecord *a) {
    u32 r = 0;
    s32 i;
    if (a->mVariables[0x7a] != 1) {
        return 0;
    }
    if (a->mVariables[0x65] == 1) {
        if (GetStat(gPlayStats, 0x1100001a) == 0) {
            for (i = 1; i < 0xd6; i++) {
                s32 f = i == 0x5b ? 1 : i == 0xd5 ? 1 : i == 0x87 ? 1 : 0;
                if (f == 0) {
                    if (GetStatEntry(gPlayStats, 0x31000000, i) != 1) {
                        return 0;
                    }
                }
            }
            SetStat(gPlayStats, 0x1100001a, 1);
        }
        if (GetStat(gPlayStats, 0x1100001a) == 1) {
            r = 1;
        } else {
            r = 0;
        }
    }
    return r;
}

void func_02019144(PlayerRecord *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] < 1) {
            a->mUnk_73c[b] = 1;
        }
    }
}

void func_02019124(PlayerRecord *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] < 2) {
            a->mUnk_73c[b] = 2;
        }
    }
}

s32 func_02019100(PlayerRecord *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] == 1) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 func_020190dc(PlayerRecord *a, s32 b) {
    if (b >= 0 && b < 80) {
        if (a->mUnk_73c[b] == 2) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

s32 func_020190bc(PlayerRecord *a) {
    s32 i;
    for (i = 1; i < 37; i++) {
        if (a->mUnk_610[i] == 0) {
            return i;
        }
    }
    return 0;
}

s32 func_020190ac(PlayerRecord *a) {
    return func_020190bc(a) - 1;
}

s32 func_02018fcc(PlayerRecord *a) {
    s32 i;
    if (gMissionState != 0 && GetVariable(gMissionState, 0x1000d1) == 0x1000) {
        return 0x1000;
    }
    for (i = 0; i < 0x41; i++) {
        s32 j = i + 0x1000;
        if ((j > 0x1000 ? (a->mMissionRecords[j - 0x1000].mUnk_00 == 2 ? 1 : 0) : 0) != 0 ||
            (j > 0x1000 ? (a->mMissionRecords[j - 0x1000].mUnk_00 == 4 ? 1 : 0) : 0) != 0) {
            s32 g;
            if (j == 0) {
                g = 0;
            } else if (j <= 20) {
                g = 1;
            } else if (j < 0x1000) {
                g = 0;
            } else {
                s32 k = j - 0x1000;
                if (k < 0) {
                    k = 0;
                }
                Unk0201a654A *t = gMissionData->mUnk_144 + k;
                u8 *u = &t->mUnk_20;
                g = *u != 0 ? 1 : 0;
            }
            if (g != 0) {
                return j;
            }
        }
    }
    return 0x1000;
}

void func_02018864(PlayerRecord *a, s32 b) {
    switch (b) {
        default:
            a->mMissionRecords[14].mUnk_00 = 5;
            a->mMissionRecords[14].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0xd:
        case 0x100e:
            a->mMissionRecords[30].mUnk_00 = 5;
            a->mMissionRecords[30].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x101e:
            a->mMissionRecords[13].mUnk_00 = 5;
            a->mMissionRecords[13].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0xc:
        case 0x100d:
            a->mMissionRecords[29].mUnk_00 = 5;
            a->mMissionRecords[29].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x101d:
            a->mMissionRecords[12].mUnk_00 = 5;
            a->mMissionRecords[12].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0xb:
        case 0x100c:
            a->mMissionRecords[28].mUnk_00 = 5;
            a->mMissionRecords[28].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x101c:
            a->mMissionRecords[11].mUnk_00 = 5;
            a->mMissionRecords[11].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0xa:
        case 0x100b:
            a->mMissionRecords[27].mUnk_00 = 5;
            a->mMissionRecords[27].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x101b:
            a->mMissionRecords[10].mUnk_00 = 5;
            a->mMissionRecords[10].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x9:
        case 0x100a:
        case 0x101a:
            a->mMissionRecords[9].mUnk_00 = 5;
            a->mMissionRecords[9].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1009:
            a->mMissionRecords[8].mUnk_00 = 5;
            a->mMissionRecords[8].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1008:
            a->mMissionRecords[25].mUnk_00 = 5;
            a->mMissionRecords[25].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1019:
            a->mMissionRecords[7].mUnk_00 = 5;
            a->mMissionRecords[7].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x8:
        case 0x1007:
            a->mMissionRecords[24].mUnk_00 = 5;
            a->mMissionRecords[24].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1018:
            a->mMissionRecords[6].mUnk_00 = 5;
            a->mMissionRecords[6].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x7:
        case 0x1006:
            a->mMissionRecords[23].mUnk_00 = 5;
            a->mMissionRecords[23].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1017:
            a->mMissionRecords[5].mUnk_00 = 5;
            a->mMissionRecords[5].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x6:
        case 0x1005:
            a->mMissionRecords[22].mUnk_00 = 5;
            a->mMissionRecords[22].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1016:
            a->mMissionRecords[4].mUnk_00 = 5;
            a->mMissionRecords[4].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x5:
        case 0x1004:
            a->mMissionRecords[21].mUnk_00 = 5;
            a->mMissionRecords[21].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1015:
            a->mMissionRecords[3].mUnk_00 = 5;
            a->mMissionRecords[3].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x4:
        case 0x1003:
            a->mMissionRecords[20].mUnk_00 = 5;
            a->mMissionRecords[20].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1014:
            a->mMissionRecords[2].mUnk_00 = 5;
            a->mMissionRecords[2].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x3:
        case 0x1002:
            a->mMissionRecords[19].mUnk_00 = 5;
            a->mMissionRecords[19].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1013:
            a->mMissionRecords[1].mUnk_00 = 5;
            a->mMissionRecords[1].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1:
        case 0x1001:
            a->mMissionRecords[16].mUnk_00 = 5;
            a->mMissionRecords[16].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
            a->mMissionRecords[17].mUnk_00 = 5;
            a->mMissionRecords[17].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
            a->mMissionRecords[18].mUnk_00 = 5;
            a->mMissionRecords[18].mUnk_01 = 1;
            SetProgressVariable(a);
            SetProgressVariable(a);
        case 0x1010:
        case 0x1011:
        case 0x1012:
        case 0x1040:
            break;
    }
    switch (b) {
        default:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[103] = 1;
            SetStat(gPlayStats, 0x1100001c, 1);
            SetVariable(gMissionState, 0x10006a, 2);
        case 0xd:
        case 0x100e:
        case 0x101e:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[118] = 1;
        case 0xb:
        case 0xc:
        case 0x100c:
        case 0x100d:
        case 0x101d:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[2] = 1;
        case 0xa:
        case 0x100b:
        case 0x101b:
        case 0x101c:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[111] = 1;
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[113] = 1;
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[114] = 1;
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[121] = 1;
        case 0x9:
        case 0x1009:
        case 0x100a:
        case 0x101a:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[1] = 1;
        case 0x1008:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[119] = 1;
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x1005:
        case 0x1006:
        case 0x1007:
        case 0x1017:
        case 0x1018:
        case 0x1019:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[0] = 1;
        case 0x5:
        case 0x1004:
        case 0x1015:
        case 0x1016:
            gGameData->mPlayerRecords[gGameData->mUnk_56e6[0]].mVariables[105] = 1;
        case 0x1:
        case 0x3:
        case 0x4:
        case 0x1001:
        case 0x1002:
        case 0x1003:
        case 0x1010:
        case 0x1011:
        case 0x1012:
        case 0x1013:
        case 0x1014:
        case 0x1040:
            break;
    }
}

void InitParty(Party *party, s32 playerIndex) {
    s32 i;
    party->mPlayerIndex = playerIndex;
    party->mSpacing = 0x3000;
    party->mMemberCount = 0;
    for (i = 0; i < 24; i++) {
        ResetPartyMember((Unk02017fd0 *) &party->mMembers[i]);
    }
    ResetTrail(party);
}

void SetupStartMembers(Party *party, s32 withPartner) {
    u16 zeroes[6];
    party->mMemberCount = 1;
    party->mMembers[0].mKind = PARTY_MEMBER_PLAYER;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = 1;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = 0;
    __clear(zeroes, 12);
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[0] = zeroes[0];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[1] = zeroes[1];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[2] = zeroes[2];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[3] = zeroes[3];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[4] = zeroes[4];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[5] = zeroes[5];
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = party->mPlayerIndex;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = party->mPosition.x;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = party->mPosition.y;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = party->mPosition.z;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = 0;
    party->mMembers[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 =
        GetPlayerType(gGameData->mPlayerRecords + gGameData->mUnk_56e6[party->mPlayerIndex]);
    party->mMembers[0].mUnk_0c = 0;
    party->mMembers[0].mUnk_10 = 0;
    party->mMembers[0].mRecalled = 0;
    if (withPartner != 0) {
        party->mMemberCount = 2;
        party->mMembers[PARTY_MEMBER_POKEMON].mKind = 1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_00 =
            func_020194f4(gGameData->mPlayerRecords + gGameData->mUnk_56e6[party->mPlayerIndex]);
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = 1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = party->mPosition.x;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = party->mPosition.y;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = party->mPosition.z;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = 0;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = -1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = -1;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = party->mPlayerIndex;
        party->mMembers[1].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = 0;
        party->mMembers[1].mUnk_34.mUnk_30 = 0;
        party->mMembers[1].mUnk_0e = 0xff00;
        party->mMembers[1].mUnk_0c = 0;
        party->mMembers[1].mUnk_10 = 0;
        party->mMembers[1].mRecalled = 0;
    }
}

enum Unk020184c8A { Unk020184c8A_0 };

void SaveParty(Party *party, SaveData *save) {
    u32 i;
    save->mUnk_0ec4.mUnk_000 = 1;
    save->mUnk_0ec4.mUnk_002 = party->mMemberCount;
    save->mUnk_0ec4.mUnk_004[0] = party->mPosition.x;
    save->mUnk_0ec4.mUnk_004[1] = party->mPosition.y;
    save->mUnk_0ec4.mUnk_004[2] = party->mPosition.z;
    save->mUnk_0ec4.mUnk_004[3] = party->mUnk_10.x;
    save->mUnk_0ec4.mUnk_004[4] = party->mUnk_10.y;
    save->mUnk_0ec4.mUnk_004[5] = party->mUnk_10.z;
    for (i = 0; i < party->mMemberCount; i++) {
        SaveMemberState(&party->mMembers[i]);
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            save->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 1;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_04 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_00;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_08 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_0c = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_08;
            *(Unk020175a8B *) save->mUnk_0ec4.mUnk_rows[i].mUnk_10 =
                party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24;
            Unk020184c8A x = (Unk020184c8A) party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00;
            u32 y = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2c = x;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_30 = y;
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            save->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 0;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_04w = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_00;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_08 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_04;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_0c = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_10D = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.x = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.y = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_1c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.z = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_20;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_00 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_02 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_00 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_28;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_02 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2a;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_30 = party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2c;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_34 = party->mMembers[i].mUnk_34.mUnk_30;
            save->mUnk_0ec4.mUnk_rows[i].mUnk_35 = party->mMembers[i].mUnk_34.mUnk_31;
        }
        save->mUnk_0ec4.mUnk_rows[i].mUnk_38 = party->mMembers[i].mUnk_0c;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_3a = party->mMembers[i].mUnk_0e;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_3c = party->mMembers[i].mUnk_10;
        save->mUnk_0ec4.mUnk_rows[i].mUnk_01 = party->mMembers[i].mRecalled;
    }
}

enum Unk020182c8A { Unk020182c8A_0 };

enum Unk020182c8B { Unk020182c8B_0 };

void CopyPartyFromSaveData(Party *party, SaveData *save) {
    u32 i;
    Unk0201800cE *view = (Unk0201800cE *) save;
    if (view->mUnk_ec4 == 0) {
        return;
    }
    party->mMemberCount = view->mUnk_ec6;
    party->mPosition.x = view->mUnk_ec8.x;
    party->mPosition.y = view->mUnk_ec8.y;
    party->mPosition.z = view->mUnk_ec8.z;
    party->mUnk_10.x = view->mUnk_ed4.x;
    party->mUnk_10.y = view->mUnk_ed4.y;
    party->mUnk_10.z = view->mUnk_ed4.z;
    for (i = 0; i < party->mMemberCount; i++) {
        if (view->mUnk_ee0[i].mUnk_00 != 0) {
            party->mMembers[i].mKind = PARTY_MEMBER_PLAYER;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = view->mUnk_ee0B[i].mUnk_04;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = view->mUnk_ee0B[i].mUnk_08;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = view->mUnk_ee0B[i].mUnk_0c;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c = view->mUnk_ee0B[i].mUnk_10;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18 = view->mUnk_ee0B[i].mUnk_1c;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = view->mUnk_ee0B[i].mUnk_28;
            Unk020182c8A x = (Unk020182c8A) view->mUnk_ee0B[i].mUnk_2c.mUnk_00;
            Unk020182c8B y = (Unk020182c8B) view->mUnk_ee0B[i].mUnk_2c.mUnk_04;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 = (s32) x;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 = (s32) y;
        } else {
            party->mMembers[i].mKind = PARTY_MEMBER_POKEMON;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_00 = view->mUnk_ee0[i].mUnk_04;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = view->mUnk_ee0[i].mUnk_08;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = view->mUnk_ee0[i].mUnk_0c;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c = view->mUnk_ee0[i].mUnk_10;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = view->mUnk_ee0[i].mUnk_1c;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = view->mUnk_ee0[i].mUnk_20;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = view->mUnk_ee0[i].mUnk_24;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = view->mUnk_ee0[i].mUnk_28;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = view->mUnk_ee0[i].mUnk_2a;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = view->mUnk_ee0[i].mUnk_2c;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2a = view->mUnk_ee0[i].mUnk_2e;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = view->mUnk_ee0[i].mUnk_30;
            party->mMembers[i].mUnk_34.mUnk_30 = view->mUnk_ee0[i].mUnk_34;
            party->mMembers[i].mUnk_34.mUnk_31 = view->mUnk_ee0[i].mUnk_35;
        }
        party->mMembers[i].mUnk_0c = view->mUnk_ee0[i].mUnk_38;
        party->mMembers[i].mUnk_0e = view->mUnk_ee0[i].mUnk_3a;
        party->mMembers[i].mUnk_10 = view->mUnk_ee0[i].mUnk_3c;
        party->mMembers[i].mRecalled = view->mUnk_ee0[i].mUnk_01;
    }
}

void func_02018280(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            if (party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 == 2) {
                RemoveMemberAt(party, i);
                func_02018280(party);
                return;
            }
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = 0;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = -1;
        }
    }
}

void func_02018260(Party *party) {
    AddStat64(gPlayStats, 0x13000000, 1);
    UpdateParty(party);
}

void func_02018188(GameData *a) {
    Unk0201800cD v;
    func_0201947c(a->mPlayerRecords + a->mLocalPlayerIndex, 12);
    InitParty(&a->mParties[0], 0);
    SetupStartMembers(&a->mParties[a->mLocalPlayerIndex], 0);
    gMissionData->mUnk_002 = 0x1010;
    data_020f18c8->mUnk_08.func_0201e754();
    data_020f18c8->mUnk_08.func_0201e590(3);
    data_020f18c8->mUnk_08.func_0201e590(2);
    data_020f18c8->mUnk_08.func_0201e584(6);
    data_020f18c8->mUnk_08.func_0201e578(32);
    v.mUnk_08 = 0;
    v.mUnk_0d = 0;
    v.mUnk_0c = 0;
    a->mUnk_741c = 0x1010;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_08;
    a->mUnk_7428 = v.mUnk_0c;
    a->mUnk_7429 = v.mUnk_0d;
}

void func_020180f0(GameData *a) {
    Unk0201800cD v;
    func_0201947c(a->mPlayerRecords + a->mLocalPlayerIndex, 12);
    InitParty(&a->mParties[0], 0);
    SetupStartMembers(&a->mParties[a->mLocalPlayerIndex], 1);
    gMissionData->mUnk_002 = 0x1011;
    v.mUnk_08 = 0;
    v.mUnk_0d = 0;
    v.mUnk_0c = 0;
    a->mUnk_741c = 0x1011;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_08;
    a->mUnk_7428 = v.mUnk_0c;
    a->mUnk_7429 = v.mUnk_0d;
}

void func_02018058(GameData *a) {
    Unk0201800cD v;
    func_0201947c(a->mPlayerRecords + a->mLocalPlayerIndex, 12);
    InitParty(&a->mParties[0], 0);
    SetupStartMembers(&a->mParties[a->mLocalPlayerIndex], 1);
    gMissionData->mUnk_002 = 0x1012;
    v.mUnk_08 = 0;
    v.mUnk_0d = 0;
    v.mUnk_0c = 0;
    a->mUnk_741c = 0x1012;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_08;
    a->mUnk_7428 = v.mUnk_0c;
    a->mUnk_7429 = v.mUnk_0d;
}

void func_0201802c(u8 *a) {
    Unk0201802cA *p = (Unk0201802cA *) a;
    p->mUnk_00 = 60;
    p->mUnk_04 = 1;
    p->mUnk_08 = 254;
    p->mUnk_0c = 0;
    p->mUnk_10 = 43;
    p->mUnk_14 = 5;
    p->mUnk_18 = 0;
    p->mUnk_1c = 1;
    p->mUnk_20 = 19;
    p->mUnk_24 = 0;
    p->mUnk_28 = 4096;
}

void SetLocalRecordIndex(GameData *game) {
    if (game->mLocalPlayerIndex == 0) {
        game->mUnk_56e6[0] = 0;
    } else {
        game->mUnk_56e6[0] = 1;
    }
}

void ResetPartyMember(Unk02017fd0 *member) {
    member->mUnk_00 = 0;
    SetCharacterHandle(&member->mUnk_04, 0);
    member->mUnk_0c = 0;
    member->mUnk_0e = 0;
    member->mUnk_10 = 0;
    member->mUnk_14 = 0;
    member->mUnk_1c = 0;
    member->mUnk_20 = 0;
    member->mUnk_24 = member->mUnk_28 = member->mUnk_2c = 0;
    member->mUnk_30 = 1;
    member->mUnk_32 = 0;
    member->mUnk_31 = 0;
}

UnkStruct_02007bc4 *SpawnMemberCharacter(PartyMember *member, Unk02040018E *map) {
    UnkStruct_02007bc4 *character = NULL;
    if (member->mKind == 2) {
        MapSpawnMgr *spawns;
        character = (UnkStruct_02007bc4 *) new (func_020038b0(data_020f1884))
            Player((Unk02003260D *) &member->mUnk_34.mUnk_00, (Unk02003260C *) map);
        if (member->mUnk_34.mUnk_00.mUnk_00B.mUnk_04 == 2 && member->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 != -1) {
            spawns = map->mUnk_19e4;
            if (spawns != NULL) {
                Unk02003260A *oldCharacter = func_02058c70(spawns, member->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04);
                if (oldCharacter != NULL) {
                    if (oldCharacter != NULL) {
                        oldCharacter->vfunc_04();
                    }
                }
                func_02058c0c(spawns, (Unk02003260A *) character, member->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04);
            }
        }
    } else if (member->mKind == 1) {
        MapSpawnMgr *spawns;
        character = (UnkStruct_02007bc4 *) new (func_020038b0(data_020f1884))
            Pokemon((Unk02040018S *) &member->mUnk_34.mUnk_00, map);
        if (member->mUnk_34.mUnk_00.mUnk_00.mUnk_24 == map->mUnk_08 && member->mUnk_34.mUnk_00.mUnk_00.mUnk_26 != -1) {
            spawns = map->mUnk_19e4;
            if (spawns != NULL) {
                Unk02003260A *oldCharacter = func_02058c70(spawns, member->mUnk_34.mUnk_00.mUnk_00.mUnk_26);
                if (oldCharacter != NULL) {
                    if (oldCharacter != NULL) {
                        oldCharacter->vfunc_04();
                    }
                }
                func_02058c0c(spawns, (Unk02003260A *) character, member->mUnk_34.mUnk_00.mUnk_00.mUnk_26);
            }
        }
        if (member->mUnk_34.mUnk_30 != 0) {
            character->vfunc_cc();
        }
        if (member->mUnk_34.mUnk_31 != 0) {
            character->mUnk_418 |= 0x01000000;
        }
    }
    SetCharacterHandle((Unk02003260G *) &member->mCharacter, character);
    character->mUnk_46c = member->mUnk_0c;
    character->mUnk_478 = member->mUnk_0e;
    if (member->mRecalled != 0) {
        member->mRecalled = 0;
        RecallMember(member);
    }
    return character;
}

void NopPartyMember(PartyMember *member) {}

// Keeps the live character's position and direction in the member record.
void SaveMemberState(PartyMember *member) {
    if (IsCharacterHandleValid(&member->mCharacter)) {
        UnkStruct_02007bc4 *character;
        if (IsCharacterHandleValid(&member->mCharacter)) {
            character = member->mCharacter.mUnk_00;
        } else {
            character = NULL;
        }
        if (character != NULL) {
            if (member->mKind == 2) {
                Vec3 *position = character->vfunc_130();
                Unk020175a8B copy;
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = position->x;
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = position->y;
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = position->z;
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = character->vfunc_138();
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = character->mUnk_750;
                copy = *(Unk020175a8B *) &character->mUnk_5f4;
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[0] = copy.mUnk_00[0];
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[1] = copy.mUnk_00[1];
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[2] = copy.mUnk_00[2];
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[3] = copy.mUnk_00[3];
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[4] = copy.mUnk_00[4];
                member->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[5] = copy.mUnk_00[5];
            } else if (member->mKind == 1) {
                Vec3 *position = character->vfunc_130();
                member->mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = position->x;
                member->mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = position->y;
                member->mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = position->z;
                member->mUnk_34.mUnk_00.mUnk_00.mUnk_18 = character->vfunc_138();
                member->mUnk_34.mUnk_00.mUnk_00.mUnk_08 = *(s32 *) &character->mUnk_4a8;
                member->mUnk_34.mUnk_31 = (character->mUnk_418 & 0x01000000) != 0 ? 1 : 0;
            }
            member->mUnk_0c = character->mUnk_46c;
            member->mUnk_0e = character->mUnk_478;
        }
    }
}

void ReleaseMemberCharacter(PartyMember *member) {
    SaveMemberState(member);
    if (IsCharacterHandleValid(&member->mCharacter)) {
        UnkStruct_02007bc4 *character;
        if (IsCharacterHandleValid(&member->mCharacter)) {
            character = member->mCharacter.mUnk_00;
        } else {
            character = NULL;
        }
        if (character != NULL) {
            if (character != NULL) {
                character->vfunc_04();
            }
        }
        SetCharacterHandle((Unk02003260G *) &member->mCharacter, NULL);
    }
}

// Withdraws the member's character until it is returned.
void RecallMember(PartyMember *member) {
    if (member->mRecalled == 0) {
        UnkStruct_02007bc4 *character;
        if (IsCharacterHandleValid(&member->mCharacter)) {
            character = member->mCharacter.mUnk_00;
        } else {
            character = NULL;
        }
        if (character != NULL) {
            if (member->mKind == 1) {
                if (member->mKind == 1) {
                    if (member->mUnk_34.mUnk_30 != 0) {
                        goto L1;
                    }
                }
                character->vfunc_cc();
            } else if (member->mKind == 2) {
                func_0200411c((Character *) character, 1);
            }
        }
    L1:
        member->mTrailTarget.mPoint = 0;
        member->mTrailTarget.mHasPosition = 0;
        member->mTrailTarget.mHeadDistance = 0;
        member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z = 0;
        member->mRecalled = 1;
    }
}

void ReturnRecalledMember(PartyMember *member, Vec3 *position) {
    if (member->mRecalled != 0) {
        UnkStruct_02007bc4 *character;
        if (IsCharacterHandleValid(&member->mCharacter)) {
            character = member->mCharacter.mUnk_00;
        } else {
            character = NULL;
        }
        if (character != NULL) {
            if (member->mKind == 1) {
                if (member->mKind == 1) {
                    if (member->mUnk_34.mUnk_30 != 0) {
                        goto L1;
                    }
                }
                {
                    Unk02017450B shifted;
                    character->vfunc_d0();
                    shifted = *(Unk02017450B *) position;
                    shifted.mUnk_00.z -= 0x200;
                    character->vfunc_128(&shifted.mUnk_00);
                }
            } else if (member->mKind == 2) {
                func_0200411c((Character *) character, 0);
                character->vfunc_128(position);
            }
        L1:
            func_02002e6c(data_020f1884, character);
        }
        member->mTrailTarget.mPoint = 0;
        member->mTrailTarget.mHasPosition = 0;
        member->mTrailTarget.mHeadDistance = 0;
        member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z = 0;
        member->mSnapToHead = 1;
        member->mRecalled = 0;
    }
}

// Sets the party position and each member record's position and direction.
void SetPartyPosition(Party *party, Vec3 *position, s32 angle) {
    u32 i;
    party->mPosition = *position;
    party->mUnk_10 = *position;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == 2) {
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = position->x;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = position->y;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = position->z;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = angle;
        } else if (party->mMembers[i].mKind == 1) {
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = position->x;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = position->y;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = position->z;
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = angle;
        }
    }
}

Unk02003260A *SpawnPartyCharacter(Party *party, s32 index, Unk02040018E *map) {
    UnkStruct_02007bc4 *character = SpawnMemberCharacter(&party->mMembers[index], map);
    if (character != NULL) {
        character->vfunc_190(index);
    }
    return character;
}

void ReleasePartyCharacter(Party *party, u32 index) {
    ReleaseMemberCharacter(&party->mMembers[index]);
}

UnkStruct_02007bc4 *GetMemberCharacter(Party *party, u32 index) {
    if (IsCharacterHandleValid((u8 *) &party->mMembers[index] + 4)) {
        return party->mMembers[index].mCharacter.mUnk_00;
    }
    return NULL;
}

UnkStruct_02007bc4 *GetPlayerCharacter(Party *party) {
    u32 i = 0;
    u32 count = party->mMemberCount;
    for (; i < count; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            if (IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4)) {
                return party->mMembers[i].mCharacter.mUnk_00;
            }
            return NULL;
        }
    }
    return NULL;
}

static inline UnkStruct_02007bc4 *func_02017b74_inline(Party *a, u32 b) {
    if (IsCharacterHandleValid((u8 *) &a->mMembers[b] + 4)) {
        return a->mMembers[b].mCharacter.mUnk_00;
    }
    return NULL;
}

s32 FindMemberIndex(Party *party, Unk02003260A *character) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017b74_inline(party, i) == character) {
            return i;
        }
    }
    return -1;
}

void ClampStillFrames(Party *party) {
    if (party->mStillFrames > 40u) {
        party->mStillFrames = 40;
    }
}

void Party::AssignMemberIndices() {
    u32 i;
    s32 changed = 0;
    for (i = 0; i < mMemberCount; i++) {
        UnkStruct_02007bc4 *o = GetMemberCharacter(this, i);
        if (o != 0) {
            if (i != o->vfunc_18c()) {
                o->vfunc_190(i);
                changed = 1;
            }
        }
    }
    if (changed != 0) {
        ClampStillFrames(this);
    }
}

s32 IsPartnerMember(Party *party, u32 index) {
    if (index < party->mMemberCount) {
        s32 isMatch = 0;
        if (party->mMembers[index].mKind == PARTY_MEMBER_POKEMON) {
            if (party->mMembers[index].mUnk_0e == 0xff00) {
                isMatch = 1;
            }
        }
        return isMatch;
    }
    return FALSE;
}

s32 func_02017a30(Party *party, u32 index) {
    if (index < party->mMemberCount) {
        s32 isMatch = 0;
        if (party->mMembers[index].mKind == PARTY_MEMBER_POKEMON) {
            if (party->mMembers[index].mUnk_0e == 0xff02) {
                isMatch = 1;
            }
        }
        return isMatch;
    }
    return FALSE;
}

s32 FindPartnerIndex(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (IsPartnerMember(party, i)) {
            return i;
        }
    }
    return -1;
}

s32 func_020179d8(Party *party) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017a30(party, i)) {
            return i;
        }
    }
    return -1;
}

s32 func_02017984(Party *party) {
    GameData *game = gGameData;
    s32 limit = (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mUnk_9ee;
    if (FindPartnerIndex(party) != -1) {
        limit++;
    }
    if (func_020179d8(party) != -1) {
        limit++;
    }
    return limit;
}

s32 CountPokemonMembers(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            count++;
        }
    }
    return count;
}

s32 func_020178c4(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            u16 tag;
            if (IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4)) {
                tag = func_02017b74_inline(party, i)->mUnk_478;
            } else {
                tag = party->mMembers[i].mUnk_0e;
            }
            if (tag != 0xff00) {
                if (IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4)) {
                    tag = func_02017b74_inline(party, i)->mUnk_478;
                } else {
                    tag = party->mMembers[i].mUnk_0e;
                }
                if (tag != 0xff02) {
                    count++;
                }
            }
        }
    }
    return count;
}

s32 func_020178b8(Unk02003260A *a) {
    return a->mUnk_49c;
}

enum Unk020177fcA { Unk020177fcA_0, Unk020177fcA_1 };

static inline Unk020177fcA func_020177fc_inline(Party *a, u32 b, u32 c) {
    Unk020177fcA r = Unk020177fcA_0;
    if (a->mMembers[b].mKind == PARTY_MEMBER_POKEMON && a->mMembers[b].mUnk_0e == c) {
        r = Unk020177fcA_1;
    }
    return r;
}

s32 func_020177fc(Party *party, u32 index) {
    PartyMember *member = &party->mMembers[index];
    s32 kind = member->mKind;
    if (kind == PARTY_MEMBER_POKEMON) {
        s32 isPartner;
        s32 isCandidate;
        UnkStruct_02007bc4 *character;
        PokemonDataTable *p;
        Unk02017a30D saved;
        isPartner = func_020177fc_inline(party, index, 0xff00);
        if (isPartner) {
            isCandidate = 0;
        } else if (kind == PARTY_MEMBER_POKEMON && party->mMembers[index].mUnk_0e == 0xff02) {
            isCandidate = 0;
        } else if (kind == PARTY_MEMBER_POKEMON && party->mMembers[index].mUnk_34.mUnk_31 == 0) {
            isCandidate = 1;
        } else {
            isCandidate = 0;
        }
        if (!isCandidate) {
            return FALSE;
        }
        character = GetMemberCharacter(party, index);
        if (character) {
            p = gPokemonDataTable;
            if (IsAllowedSpecies(p, character->vfunc_10())) {
                return TRUE;
            }
        } else {
            saved = member->mUnk_34.mUnk_00;
            if (gPokemonDataTable != 0) {
                if (IsAllowedSpecies(gPokemonDataTable, saved.mUnk_00.mUnk_00)) {
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

s32 func_02017794(Party *party, Unk02003260A *character) {
    s32 i = FindMemberIndex(party, character);
    if (i != -1) {
        return func_020177fc(party, i);
    }
    if (character->vfunc_08() == 4) {
        PokemonDataTable *p;
        if (character->mUnk_418 & 0x01000000) {
            return FALSE;
        }
        p = gPokemonDataTable;
        if (p != 0) {
            IsAllowedSpecies(p, character->vfunc_10());
            return TRUE;
        }
    }
    return TRUE;
}

void func_0201772c(Party *a, s32 b, s32 c) {
    if (a->mMembers[b].mKind == PARTY_MEMBER_POKEMON) {
        s32 f;
        UnkStruct_02007bc4 *o;
        UnkStruct_02007bc4 **p;
        if (c == 0) {
            f = 1;
        } else {
            f = 0;
        }
        a->mMembers[b].mUnk_34.mUnk_31 = f;
        p = &a->mMembers[b].mCharacter.mUnk_00;
        o = IsCharacterHandleValid(p) ? *p : 0;
        if (o != 0) {
            if (f) {
                o->mUnk_418 |= 0x01000000;
            } else {
                o->mUnk_418 &= 0xfeffffff;
            }
        }
    }
}

void func_02017708(Party *party, Unk02003260A *character, s32 enabled) {
    s32 index = FindMemberIndex(party, character);
    if (index != -1) {
        func_0201772c(party, index, enabled);
    }
}

s32 func_020176e4(Party *party) {
    s32 count = 0;
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_020177fc(party, i)) {
            count++;
        }
    }
    return count;
}

enum Unk020175a8E { Unk020175a8E_0 };

s32 Party::InsertPlayerMember(Unk020175a8A *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = mMemberCount;
    }
    if (mMemberCount == 24) {
        mMemberCount = 23;
    }
    for (i = mMemberCount; i >= index; i--) {
        mMembers[i + 1] = mMembers[i];
    }
    ResetPartyMember((Unk02017fd0 *) &mMembers[index]);
    mMembers[index].mKind = PARTY_MEMBER_PLAYER;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = source->mUnk_00;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = source->mUnk_04;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = source->mUnk_08;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c = source->mUnk_0c;
    mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_18 = source->mUnk_18;
    {
        Unk020175a8E e;
        s32 y;
        mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = source->mUnk_24;
        e = (Unk020175a8E) source->mUnk_28.mUnk_00;
        y = source->mUnk_28.mUnk_04;
        mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 = e;
        mMembers[index].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 = y;
    }
    mMembers[index].mUnk_0e = tag;
    mMemberCount++;
    AssignMemberIndices();
    return index;
}

s32 InsertPokemonMember(Party *party, Unk02017450A *source, u16 tag, s32 index) {
    s32 i;
    if (index == -1) {
        index = party->mMemberCount;
    }
    if (party->mMemberCount == 24) {
        party->mMemberCount = 23;
    }
    for (i = party->mMemberCount; i >= index; i--) {
        party->mMembers[i + 1] = party->mMembers[i];
    }
    ResetPartyMember((Unk02017fd0 *) &party->mMembers[index]);
    party->mMembers[index].mKind = PARTY_MEMBER_POKEMON;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_00 = source->mUnk_00;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = source->mUnk_04;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = source->mUnk_08;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_0c = source->mUnk_0c;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = source->mUnk_18;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = source->mUnk_1c;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = source->mUnk_20;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = source->mUnk_24;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = source->mUnk_26;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = source->mUnk_28;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_2a = source->mUnk_2a;
    party->mMembers[index].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = source->mUnk_2c;
    party->mMembers[index].mUnk_34.mUnk_30 = 0;
    party->mMembers[index].mUnk_34.mUnk_31 = 0;
    party->mMembers[index].mUnk_0e = tag;
    party->mMemberCount++;
    party->AssignMemberIndices();
    return index;
}

s32 AddPlayerCharacter(Party *party, Unk02003260A *character, s32 index) {
    Unk020175a8A entry;
    u16 zeroes[6];
    s32 i;
    s32 x;
    s32 typeId;
    MapSpawnMgr *r;
    s32 kind = character->vfunc_08();
    if (kind != 1 && kind == 2) {
        r = character->mUnk_2f8->mUnk_19e4;
        entry.mUnk_04 = 2;
        entry.mUnk_08 = 0;
        __clear(zeroes, 12);
        entry.mUnk_0c.mUnk_00[0] = zeroes[0];
        entry.mUnk_0c.mUnk_00[1] = zeroes[1];
        entry.mUnk_0c.mUnk_00[2] = zeroes[2];
        entry.mUnk_0c.mUnk_00[3] = zeroes[3];
        entry.mUnk_0c.mUnk_00[4] = zeroes[4];
        entry.mUnk_0c.mUnk_00[5] = zeroes[5];
        entry.mUnk_00 = party->mPlayerIndex;
        entry.mUnk_28.mUnk_00s[0] = character->vfunc_10();
        typeId = character->vfunc_10();
        x = -1;
        if (typeId == x && character->mUnk_48c == 2) {
            x = character->mUnk_55c;
        }
        entry.mUnk_28.mUnk_00s[1] = x;
        entry.mUnk_28.mUnk_04 = func_02058cf0(r, character);
        entry.mUnk_18.mUnk_00.x = 0;
        entry.mUnk_18.mUnk_00.y = 0;
        entry.mUnk_18.mUnk_00.z = 0;
        entry.mUnk_24 = 0;
        i = party->InsertPlayerMember(&entry, character->mUnk_478, index);
        SetCharacterHandle((Unk02003260G *) &party->mMembers[i].mCharacter, character);
        ((UnkStruct_02007bc4 *) character)->vfunc_190(i);
        character->vfunc_38(party->mPlayerIndex);
        return i;
    }
    return 0;
}

void RemoveMemberAt(Party *party, u32 index) {
    for (; index < party->mMemberCount - 1; index++) {
        party->mMembers[index] = party->mMembers[index + 1];
    }
    ResetPartyMember((Unk02017fd0 *) &party->mMembers[party->mMemberCount - 1]);
    party->mMemberCount--;
    party->AssignMemberIndices();
}

void RemoveMemberCharacter(Party *party, Unk02003260A *character) {
    u32 i;
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017b74_inline(party, i) == character) {
            RemoveMemberAt(party, i);
            if (character->vfunc_08() == 2) {
                character->vfunc_38(-1);
                ((UnkStruct_02007bc4 *) character)->vfunc_190(0xff);
            }
            return;
        }
    }
}

void MoveMemberToIndex(Party *party, Unk02003260A *character, s32 targetIndex) {
    u32 i;
    PartyMember swapped;
    if (targetIndex < 0 && (u32) targetIndex >= party->mMemberCount) {
        return;
    }
    for (i = 0; i < party->mMemberCount; i++) {
        if (func_02017b74_inline(party, i) == character) {
            s32 current;
            swapped.mCharacter.mUnk_00 = 0;
            swapped.mTrailTarget.mPoint = 0;
            swapped.mTrailTarget.mHasPosition = 0;
            swapped.mTrailTarget.mHeadDistance = 0;
            swapped.mTrailTarget.mPosition.x = swapped.mTrailTarget.mPosition.y = swapped.mTrailTarget.mPosition.z = 0;
            ResetPartyMember((Unk02017fd0 *) &swapped);
            current = i;
            while (targetIndex != current) {
                if (targetIndex < current) {
                    swapped = party->mMembers[current - 1];
                    party->mMembers[current - 1] = party->mMembers[current];
                    party->mMembers[current] = swapped;
                    current--;
                } else {
                    swapped = party->mMembers[current + 1];
                    party->mMembers[current + 1] = party->mMembers[current];
                    party->mMembers[current] = swapped;
                    current++;
                }
            }
            party->AssignMemberIndices();
            return;
        }
    }
}

void func_02016efc(Party *party, s32 value) {
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = value;
        }
    }
}

s32 func_02016ed4(Party *party) {
    u32 i = 0;
    u32 count = party->mMemberCount;
    for (; i < count; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            return party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
        }
    }
    return 0;
}

void func_02016ea4(Party *party) {
    s32 z = 0;
    s32 y = 0;
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == PARTY_MEMBER_PLAYER) {
            party->mMembers[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = y;
        } else if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
            party->mMembers[i].mUnk_34.mUnk_30 = z;
        }
    }
}

static inline TrailPoint *func_02016b30_inline(Party *a, s32 x) {
    return &a->mTrail[x];
}

void Party::CutTrailLoops() {
    Vec3 *v1;
    s32 n = GetTrailLength(this);
    s32 i = 0;
    s32 p0 = 0;
    s32 p1 = 0;
    s32 p2 = 0;
    s32 v5;
    s32 d;
    u32 v3;
    u32 v4;
    for (; i < n; i++) {
        if (i < 3) {
            continue;
        }
        s32 r7 = mTrailHeadIndex - i;
        if (r7 < 0) {
            r7 += 64;
        }
        s32 v = mTrailLinks[r7];
        if (v == ~p2) {
            continue;
        }
        v3 = mTrail[v].mSerial;
        v4 = mTrail[r7].mSerial;
        v5 = mMemberCount;
        s32 j = p0;
        for (; j < v5; j++) {
            s32 t = p1;
            u32 v6;
            TrailPoint *v7 = mMembers[j].mTrailTarget.mPoint;
            if (v7 != 0) {
                v6 = mMembers[j].mTrailTarget.mSerial;
                if (v6 == v7->mSerial) {
                    t = 1;
                }
            }
            if (t != 0) {
                v6 = mMembers[j].mTrailTarget.mSerial;
                if (v3 >= v6 - 1) {
                    if (v6 + 1 >= v4) {
                        break;
                    }
                }
            }
        }
        if (j != v5) {
            continue;
        }
        d = v - r7 - 2;
        if (d < 0) {
            d += 64;
        }
        s32 r4 = v - 1;
        if (r4 < 0) {
            r4 += 64;
        }
        Vec3 v8;
        u8 v10[24];
        Vec3 t1;
        Vec3 t2;
        u32 v11[24];
        v8.z = 0;
        v8.y = 0;
        v8.x = 0;
        TrailPoint *g1 = &mTrail[r7];
        v1 = &g1->mPosition;
        t1 = *v1;
        AddToVec(&v8, &t1);
        TrailPoint *g2 = &mTrail[v];
        v1 = &g2->mPosition;
        t2 = *v1;
        AddToVec(&v8, &t2);
        v8.x >>= 1;
        v8.y >>= 1;
        v8.z >>= 1;
        mTrail[r4].mPosition.x = v8.x;
        mTrail[r4].mPosition.y = v8.y;
        mTrail[r4].mPosition.z = v8.z;
        mTrail[r4].mFlags = 0;
        mTrail[r4].mFlags |= 0x10;
        s32 m1 = ~0;
        mTrailLinks[r7] = m1;
        mTrailLinks[r4] = m1;
        for (; i < n; i++) {
            s32 x;
            u32 v9;
            s32 w;
            x = mTrailHeadIndex - i;
            if (x < 0) {
                x += 64;
            }
            w = mTrailLinks[x];
            if (w == ~0) {
                continue;
            }
            v9 = mTrail[w].mSerial;
            if (v3 > v9) {
                if (v9 > v4) {
                    mTrailLinks[x] = m1;
                    continue;
                }
            }
            if (v9 <= v4) {
                s32 y = d + w;
                if (y < 0) {
                    y += 64;
                } else if (y >= 64) {
                    y -= 64;
                }
                mTrailLinks[x] = y;
            }
        }
        s32 t;
        s32 k;
        for (k = 0; k < v5; k++) {
            t = 0;
            TrailPoint *v7 = mMembers[k].mTrailTarget.mPoint;
            if (v7 != 0) {
                u32 v12 = mMembers[k].mTrailTarget.mSerial;
                if (v12 == v7->mSerial) {
                    t = 1;
                }
            }
            v10[k] = t;
            v11[k] = mMembers[k].mTrailTarget.mSerial;
        }
        s32 h = mTrailHeadIndex - n;
        if (h < 0) {
            h += 64;
        }
        r4--;
        if (r4 < 0) {
            r4 += 64;
        }
        while (r7 != h) {
            mTrail[r4].mSerial = mTrail[r7].mSerial;
            mTrail[r4].mPosition = mTrail[r7].mPosition;
            mTrail[r4].mStepLength = mTrail[r7].mStepLength;
            mTrail[r4].mHeadDistance = mTrail[r7].mHeadDistance;
            mTrail[r4].mPosition = mTrail[r7].mPosition;
            mTrail[r4].mFlags = mTrail[r7].mFlags;
            mTrailLinks[r4] = mTrailLinks[r7];
            r4--;
            if (r4 < 0) {
                r4 += 64;
            }
            r7--;
            if (r7 < 0) {
                r7 += 64;
            }
        }
        for (k = 0; k < v5; k++) {
            if (v10[k] != 0) {
                if (v11[k] <= v4) {
                    for (s32 l = 0; l < n - d; l++) {
                        s32 x = mTrailHeadIndex - l;
                        if (x < 0) {
                            x += 64;
                        }
                        if (v11[k] == mTrail[x].mSerial) {
                            mMembers[k].mTrailTarget.mPoint = func_02016b30_inline(this, x);
                            if (func_02016b30_inline(this, x) != 0) {
                                mMembers[k].mTrailTarget.mSerial = mTrail[x].mSerial;
                                mMembers[k].mTrailTarget.mHeadDistance = mTrail[x].mHeadDistance;
                                v1 = &func_02016b30_inline(this, x)->mPosition;
                                mMembers[k].mTrailTarget.mPosition = *v1;
                                mMembers[k].mTrailTarget.mHasPosition = 1;
                            }
                            break;
                        }
                    }
                }
            }
        }
        mTrailTailIndex += d;
        if (mTrailTailIndex >= 64) {
            mTrailTailIndex -= 64;
        }
        break;
    }
}

static inline TrailPoint *func_02015d6c_inline(Party *a, s32 i) {
    if (i < 0) {
        i = 0;
    }
    if (i >= GetTrailLength(a)) {
        i = GetTrailLength(a) - 1;
    }
    s32 x = a->mTrailHeadIndex - i;
    if (x < 0) {
        x += 64;
    }
    return &a->mTrail[x];
}

static inline Vec3 *func_0201676c_inline(TrailPoint *n1) {
    return &n1->mPosition;
}

void AddTrailPoint(Party *party, Vec3 *position, s32 c, s32 d, u8 e) {
    Vec3 v1;
    Vec3 v3;
    Vec3 v5;
    Vec3 v2;
    Vec3 v4;
    Vec3 v6;
    Vec3 *v7;
    s32 addPoint = 0;
    s32 length = GetTrailLength(party);
    s32 moved;
    s32 f;
    s32 h;
    TrailPoint *i;
    s32 j;
    if (length == 0) {
        moved = addPoint;
        party->mTrailTailIndex = moved;
        party->mTrailHeadIndex = party->mTrailTailIndex;
    } else {
        TrailPoint *n7 = func_02015d6c_inline(party, 0);
        Vec3 *q7 = &n7->mPosition;
        v1 = *q7;
        v2 = *position;
        SubtractFromVec(&v1, &v2);
        moved = VEC_Mag(&v1);
        if (moved < 0x200) {
            return;
        }
        if (n7->mFlags & 2 && c) {
            return;
        }
        if (length == 1) {
            addPoint = 1;
        } else {
            TrailPoint *n1 = func_02015d6c_inline(party, 1);
            u8 f1 = n1->mFlags;
            u8 f7 = n7->mFlags;
            if ((f7 & 2) != 0 != ((f1 & 2) != 0) || (f7 & 4) != 0 != ((f1 & 4) != 0) ||
                (f7 & 8) != 0 != ((f1 & 8) != 0) || n7->mStepLength >= 0x2000) {
                addPoint = 1;
            } else {
                v3 = *func_0201676c_inline(n1);
                v4 = *position;
                SubtractFromVec(&v3, &v4);
                moved = VEC_Mag(&v3);
                addPoint = 0;
            }
        }
    }
    if (addPoint != 0) {
        party->mTrailHeadIndex++;
        if (party->mTrailHeadIndex == 64) {
            party->mTrailHeadIndex = 0;
        }
        if (party->mTrailTailIndex == party->mTrailHeadIndex) {
            party->mTrailTailIndex++;
            if (party->mTrailTailIndex == 64) {
                party->mTrailTailIndex = 0;
            }
        }
        party->mTrailSerial++;
    }
    TrailPoint *g = &party->mTrail[party->mTrailHeadIndex];
    g->mSerial = party->mTrailSerial;
    g->mStepLength = 0;
    g->mHeadDistance = 0;
    g->mPosition = *position;
    g->mFlags = 1;
    if (c) {
        g->mFlags |= 2;
    }
    if (d) {
        g->mFlags |= 4;
    }
    if (e) {
        g->mFlags |= 8;
    }
    g->mStepLength = moved;
    s32 m1 = ~0;
    party->mTrailLinks[party->mTrailHeadIndex] = m1;
    party->CutTrailLoops();
    s32 v9 = 0;
    s32 v10 = -1;
    s32 v11 = 0x2000;
    s32 v12 = GetTrailLength(party);
    s32 z = 0;
    for (s32 k = 0; k < v12; k++) {
        s32 r7 = party->mTrailHeadIndex - k;
        if (r7 < 0) {
            r7 += 64;
        }
        party->mTrail[r7].mHeadDistance = v9;
        v9 += party->mTrail[r7].mStepLength;
        if (k > 3) {
            if (party->mTrailLinks[r7] == ~z) {
                u8 v14 = g->mFlags;
                u8 v13 = party->mTrail[r7].mFlags;
                j = (v14 & 2) ? (1) : (z);
                if (((v13 & 2) ? (1) : (z)) == j) {
                    h = (v14 & 4) ? (1) : (z);
                    if (((v13 & 4) ? (1) : (z)) == h) {
                        f = (v14 & 8) ? (1) : (z);
                        if (((v13 & 8) ? (1) : (z)) == f) {
                            i = &party->mTrail[r7];
                            v7 = &i->mPosition;
                            v5 = *v7;
                            v6 = *position;
                            SubtractFromVec(&v5, &v6);
                            s32 m = GetVecLengthXZ(&v5);
                            if (v11 > m) {
                                v11 = m;
                                v10 = r7;
                            }
                        }
                    }
                }
            }
        }
    }

    party->mTrailLinks[v10] = party->mTrailHeadIndex;
}

s32 GetTrailLength(Party *party) {
    s32 head = party->mTrailHeadIndex;
    if (head == -1) {
        return 0;
    }
    if (head < party->mTrailTailIndex) {
        return head - party->mTrailTailIndex + 65;
    }
    return head - party->mTrailTailIndex + 1;
}

void ResetTrail(Party *party) {
    s32 i = 0;
    party->mUnk_9ec = party->mUnk_9f0 = party->mUnk_9f4 = 0;
    party->mUnk_9e4 = 0;
    party->mStillFrames = 0;
    party->mTrailHeadIndex = -1;
    party->mTrailTailIndex = 0;
    party->mTrailSerial = 0;
    TrailPoint *lastPoint = &party->mTrail[63];
    s32 z = 0;
    for (; i < 64; i++) {
        TrailPoint *n = &party->mTrail[i];
        if (n) {
            n->mOlder = i > 0 ? &party->mTrail[i - 1] : lastPoint;
            n->mNewer = i < 63 ? &party->mTrail[i + 1] : &party->mTrail[0];
            n->mSerial = z;
            n->mStepLength = z;
            n->mHeadDistance = z;
            n->mFlags = z;
        }
        party->mTrailLinks[i] = ~0;
    }
    s32 v2 = party->mMemberCount;
    s32 zero;
    s32 j = zero = 0;
    for (; j < v2; j++) {
        party->mMembers[j].mTrailTarget.mPoint = 0;
        party->mMembers[j].mTrailTarget.mHasPosition = zero;
        party->mMembers[j].mTrailTarget.mHeadDistance = zero;
        party->mMembers[j].mTrailTarget.mPosition.x = party->mMembers[j].mTrailTarget.mPosition.y =
            party->mMembers[j].mTrailTarget.mPosition.z = zero;
    }
}

static inline void func_020162ac_inline(Vec3 *a, const Vec3 &b) {
    Vec3 c;
    c = b;
    SubtractFromVec(a, &c);
}

static inline void func_020162ac_inline2(Vec3 *a, const Vec3 &b) {
    Vec3 c;
    c = b;
    AddToVec(a, &c);
}

static inline Vec3 *func_020162ac_inline3(Party *a) {
    return &a->mPosition;
}

static inline Vec3 *func_020162ac_inline4(TrailTarget *a) {
    return &a->mPosition;
}

s32 GetFollowPosition(Party *party, s32 member, Vec3 *output, u8 d, u8 e, u8 f) {
    s32 t = party->mSpacing;
    s32 r7 = member * t;
    if (member == 255) {
        r7 = party->mMemberCount * t;
        s32 n = GetTrailLength(party);
        if (n < 2) {
            *output = *func_020162ac_inline3(party);
        } else {
            s32 i = 1;
            for (; i < n; i++) {
                TrailPoint *p = func_02015d6c_inline(party, i - 1);
                TrailPoint *q = func_02015d6c_inline(party, i);
                if (q->mHeadDistance > r7) {
                    s32 r = DivideFixed(r7 - p->mHeadDistance, q->mHeadDistance - p->mHeadDistance);
                    if (r <= 0) {
                        *output = *func_0201676c_inline(p);
                    } else if (r >= 0x1000) {
                        *output = *func_0201676c_inline(q);
                    } else {
                        Vec3 w;
                        w = *func_0201676c_inline(q);
                        func_020162ac_inline(&w, *func_0201676c_inline(p));
                        ResizeVec(&w, r);
                        func_020162ac_inline2(&w, *func_0201676c_inline(p));
                        *output = w;
                    }
                    break;
                }
            }
            if (i == n) {
                *output = *func_0201676c_inline(func_02015d6c_inline(party, n - 1));
            }
        }
        return 1;
    }
    party->mMembers[member].mUnk_30 = e;
    TrailTarget *s = &party->mMembers[member].mTrailTarget;
    t = 0;
    TrailPoint *n = s->mPoint;
    if (n != 0) {
        if (s->mSerial == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        TrailPoint *m = n->mNewer;
        s32 l = n->mHeadDistance;
        if (l > 0 && (e == 0 || (!(n->mFlags & 2) && !(m->mFlags & 4))) && m->mHeadDistance < r7 && r7 <= l) {
            r7 = DivideFixed(r7 - m->mHeadDistance, l - m->mHeadDistance);
            if (r7 <= 0) {
                *output = *func_0201676c_inline(m);
            } else if (r7 >= 0x1000) {
                *output = *func_0201676c_inline(n);
            } else {
                Vec3 w;
                w = *func_0201676c_inline(n);
                func_020162ac_inline(&w, *func_0201676c_inline(m));
                ResizeVec(&w, r7);
                func_020162ac_inline2(&w, *func_0201676c_inline(m));
                *output = w;
            }
            if (f != 0 && member > 0) {
                Vec3 u;
                u = *func_0201676c_inline(m);
                func_020162ac_inline(&u, *func_0201676c_inline(n));
                if (GetVecLengthXZ(&u) > 0) {
                    NormalizeVecXZ(&u);
                    u.x = MUL_FIXED12_ROUNDED(u.x, 0x1000);
                    u.z = MUL_FIXED12_ROUNDED(u.z, 0x1000);
                    member &= 1;
                    if (member != 0) {
                        output->x -= u.z;
                        output->z += u.x;
                    } else {
                        output->x += u.z;
                        output->z -= u.x;
                    }
                }
            }
        } else {
            *output = *func_0201676c_inline(n);
        }
    } else if (s->mHasPosition != 0) {
        *output = *func_020162ac_inline4(s);
    } else {
        void *h = &party->mMembers[member].mCharacter;
        if (IsCharacterHandleValid(h)) {
            *output = *GetCharacterHandlePosition((Unk02003260G *) h);
        } else {
            *output = *func_020162ac_inline3(party);
        }
    }
    return 1;
}

s32 func_02016298(Party *a, s32 b, Vec3 *c) {
    return GetFollowPosition(a, b, c, 0, 1, 1);
}

s32 func_02016284(Party *a, s32 b, Vec3 *c) {
    return GetFollowPosition(a, b, c, 0, 0, 1);
}

s32 Party::func_02016270(s32 b, Vec3 *c) {
    return GetFollowPosition(this, b, c, 0, 1, 0);
}

s32 Party::func_0201625c(s32 b, Vec3 *c) {
    return GetFollowPosition(this, b, c, 0, 0, 0);
}

s32 Party::func_020161f4(s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    TrailPoint *n = mMembers[b].mTrailTarget.mPoint;
    if (n != 0) {
        u32 v1 = mMembers[b].mTrailTarget.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        while (n->mHeadDistance > 0) {
            u8 f = n->mFlags;
            if (f & 2) {
                return 0;
            }
            if (f & 4) {
                return 0;
            }
            if (f & 8) {
                return 0;
            }
            n = n->mNewer;
        }
    }
    return 1;
}

s32 Party::func_02016144(s32 b) {
    if (b == 255) {
        return 0;
    }
    s32 t = 0;
    TrailPoint *n = mMembers[b].mTrailTarget.mPoint;
    if (n != 0) {
        u32 v1 = mMembers[b].mTrailTarget.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        if ((n->mFlags & 2) != 0 || (n->mNewer->mFlags & 4) != 0) {
            s32 r = 0;
            for (; n->mHeadDistance > 0;) {
                n = n->mNewer;
                u8 f = n->mFlags;
                if ((f & 2) == 0 && (f & 4) == 0) {
                    r = 1;
                    Unk02003260A **h = (Unk02003260A **) &mMembers[b].mCharacter;
                    Unk02003260A *o = IsCharacterHandleValid(h) ? *h : 0;
                    if (o != 0) {
                        if (o->vfunc_94(&n->mPosition, o->mUnk_3ec)) {
                            r = 0;
                        }
                    }
                    break;
                }
            }
            return r;
        }
        return 0;
    }
    return 0;
}

Vec3 Party::func_020160c0(s32 b) {
    if (b == 255) {
        return mPosition;
    }
    if (func_02016144(b)) {
        TrailPoint *m = mMembers[b].mTrailTarget.mPoint->mNewer;
        u8 f;
        while (((f = m->mFlags) & 2) || (f & 4)) {
            if (m->mHeadDistance == 0) {
                return m->mPosition;
            }
            m = m->mNewer;
        }
        return m->mPosition;
    }
    Vec3 v;
    func_02016270(b, &v);
    return v;
}

void Party::func_02016048(s32 b) {
    if (b == 255) {
        return;
    }
    s32 t = 0;
    TrailPoint *n = mMembers[b].mTrailTarget.mPoint;
    if (n != 0) {
        u32 v1 = mMembers[b].mTrailTarget.mSerial;
        if (v1 == n->mSerial) {
            t = 1;
        }
    }
    if (t != 0) {
        TrailPoint *m = n->mNewer;
        while ((m->mFlags & 2) || (m->mFlags & 4)) {
            if (m->mHeadDistance == 0) {
                break;
            }
            m = m->mNewer;
        }
        mMembers[b].mTrailTarget.mPoint = m;
        if (m != 0) {
            mMembers[b].mTrailTarget.mSerial = m->mSerial;
            mMembers[b].mTrailTarget.mHeadDistance = m->mHeadDistance;
            Vec3 *p = &m->mPosition;
            mMembers[b].mTrailTarget.mPosition = *p;
            mMembers[b].mTrailTarget.mHasPosition = 1;
        }
    }
}

void UpdateTrailTargets(Party *party) {
    Vec3 v1, v2, v3, v4;
    s32 length = GetTrailLength(party);
    u32 i;
    s32 wanted;
    s32 d1;
    u8 *v6;
    if (length < 2) {
        return;
    }
    s32 v7 = 1;
    enum Unk02015d6cA { Unk02015d6cA_0 };
    Unk02015d6cA t5 = (Unk02015d6cA) func_02015d6c_inline(party, length - 1);
    TrailPoint *v5 = (TrailPoint *) t5;
    for (i = 1; i < party->mMemberCount; i++) {
        PartyMember *e = &party->mMembers[i];
        if (IsCharacterHandleValid(&e->mCharacter)) {
            wanted = i * party->mSpacing;
            s32 v8 = 0;
            TrailPoint *v9 = e->mTrailTarget.mPoint;
            if (v9 != 0) {
                u32 v10 = e->mTrailTarget.mSerial;
                if (v10 == v9->mSerial) {
                    v8 = v7;
                }
            }
            if (v8 != 0) {
                TrailPoint *m = v9->mNewer;
                if (v9->mHeadDistance != 0) {
                    Vec3 *p = GetCharacterHandlePosition((Unk02003260G *) &e->mCharacter);
                    Vec3 *q = &v9->mPosition;
                    v1 = *q;
                    v2 = *p;
                    SubtractFromVec(&v1, &v2);
                    d1 = GetVecLengthXZ(&v1);
                    q = &m->mPosition;
                    v3 = *q;
                    CopyVec(&v1, &v3);
                    v4 = *p;
                    SubtractFromVec(&v1, &v4);
                    s32 d2 = GetVecLengthXZ(&v1);
                    s32 r2 = e->mKind == PARTY_MEMBER_POKEMON ? v7 : 0;
                    v6 = &v9->mFlags;
                    s32 v11 = *v6 & 2;
                    if (v11 != 0 && d1 > d2) {
                        e->mTrailTarget.mPoint = m;
                        if (m != 0) {
                            e->mTrailTarget.mSerial = m->mSerial;
                            e->mTrailTarget.mHeadDistance = m->mHeadDistance;
                            q = &m->mPosition;
                            e->mTrailTarget.mPosition = *q;
                            e->mTrailTarget.mHasPosition = v7;
                        }
                    } else if (m->mHeadDistance >= wanted) {
                        if (e->mUnk_30 == 0 || (v11 == 0 && (m->mFlags & 4) == 0)) {
                            if (r2 != 0 || d1 < 0x2000) {
                                e->mTrailTarget.mPoint = m;
                                if (m != 0) {
                                    e->mTrailTarget.mSerial = m->mSerial;
                                    e->mTrailTarget.mHeadDistance = m->mHeadDistance;
                                    q = &m->mPosition;
                                    e->mTrailTarget.mPosition = *q;
                                    e->mTrailTarget.mHasPosition = v7;
                                }
                            }
                        }
                    }
                }
            } else if (e->mSnapToHead != 0) {
                TrailPoint *h = func_02015d6c_inline(party, 0);
                e->mTrailTarget.mPoint = h;
                if (h != 0) {
                    e->mTrailTarget.mSerial = h->mSerial;
                    e->mTrailTarget.mHeadDistance = h->mHeadDistance;
                    Vec3 *q = &h->mPosition;
                    e->mTrailTarget.mPosition = *q;
                    e->mTrailTarget.mHasPosition = v7;
                }
                e->mSnapToHead = 0;
            } else {
                if (e->mTrailTarget.mHasPosition != 0) {
                    wanted = e->mTrailTarget.mHeadDistance;
                }
                e->mTrailTarget.mPoint = v5;
                if (v5 != 0) {
                    e->mTrailTarget.mSerial = v5->mSerial;
                    e->mTrailTarget.mHeadDistance = v5->mHeadDistance;
                    Vec3 *q = &v5->mPosition;
                    e->mTrailTarget.mPosition = *q;
                    e->mTrailTarget.mHasPosition = v7;
                }
                for (s32 j = v7; j < length; j++) {
                    TrailPoint *h = func_02015d6c_inline(party, j);
                    if (h->mHeadDistance > wanted) {
                        e->mTrailTarget.mPoint = h;
                        if (h != 0) {
                            e->mTrailTarget.mSerial = h->mSerial;
                            e->mTrailTarget.mHeadDistance = h->mHeadDistance;
                            Vec3 *q = &h->mPosition;
                            e->mTrailTarget.mPosition = *q;
                            e->mTrailTarget.mHasPosition = v7;
                        }
                        break;
                    }
                }
            }
        } else {
            e->mTrailTarget.mPoint = 0;
            e->mTrailTarget.mHasPosition = 0;
            e->mTrailTarget.mHeadDistance = 0;
            e->mTrailTarget.mPosition.x = e->mTrailTarget.mPosition.y = e->mTrailTarget.mPosition.z = 0;
        }
    }
}

void UpdateFollowSpacing(Party *party) {
    if (party->mStillFrames < 40) {
        party->mSpacing = 0x3000;
        return;
    }
    s32 offscreenIndex = 0;
    s32 offscreenRadius = 0;
    Unk02003260A *z = 0;
    for (u32 i = 0; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mKind == 1) {
            Unk02003260A *o =
                IsCharacterHandleValid((u8 *) &party->mMembers[i] + 4) ? party->mMembers[i].mCharacter.mUnk_00 : z;
            if (o) {
                Unk02040018E *p = o->mUnk_2f8;
                if (p) {
                    s32 q = o->mUnk_3ec + 8;
                    s32 w = -q;
                    if (func_0204fe90((Unk0204fe90 *) p, o->vfunc_130(), w, w) == 0) {
                        offscreenIndex = i;
                        offscreenRadius = q;
                    }
                }
            }
        }
    }
    if (offscreenIndex != 0) {
        party->mSpacing = (0xc000 - offscreenRadius) / offscreenIndex;
        if (party->mSpacing > 0x3000) {
            party->mSpacing = 0x3000;
        }
    }
}

static inline u32 func_020147d4_inline(CompressibleFile *f, s32 n) {
    return GetFileDataSize(f) * n;
}

static inline s32 func_020147d4_inline2(CompressibleFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

s32 func_02015c08(Party *party) {
    enum Unk02015c08A { Unk02015c08A_0 };
    Vec3 origin = party->mPosition;
    s32 count = party->mMemberCount;
    s32 i = 1;
    Unk02015c08A v1 = (Unk02015c08A) origin.x;
    Unk02015c08A v2 = (Unk02015c08A) origin.y;
    Unk02015c08A v3 = (Unk02015c08A) origin.z;
    for (; i < count; i++) {
        if (party->mMembers[i].mRecalled == 0) {
            UnkStruct_02007bc4 *o = GetMemberCharacter(party, i);
            if (o != 0) {
                Vec3 w;
                Vec3 q;
                Vec3 *p;
                w.x = (s32) v1;
                w.y = (s32) v2;
                w.z = (s32) v3;
                p = o->vfunc_130();
                q.x = p->x;
                q.y = p->y;
                q.z = p->z;
                SubtractFromVec(&w, &q);
                if (GetVecLengthXZ(&w) >= 0x1000) {
                    if (o->mUnk_464 == 0) {
                        return TRUE;
                    }
                    if (o->vfunc_b0() == 0) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return TRUE;
}

void RecallFollowers(Party *party, s32 plainOnly) {
    u32 i;
    if (plainOnly != 0) {
        for (i = 1; i < party->mMemberCount; i++) {
            s32 r = 0;
            u32 k = i * 0x68;
            u8 *e = (u8 *) party + k;
            s32 s = *(s32 *) (e + 0x24);
            if (s == 1 && *(u16 *) (e + 0x32) == 0xff00) {
                r = 1;
            }
            if (r != 0) {
                s = 0;
            } else if (s == 1 && *(u16 *) (e + 0x32) == 0xff02) {
                s = 0;
            } else if (s == 1 && *(e + 0x89) == 0) {
                s = 1;
            } else {
                s = 0;
            }
            if (s != 0) {
                RecallMember((PartyMember *) ((u8 *) party + 0x24 + k));
            }
        }
    } else {
        for (i = 1; i < party->mMemberCount; i++) {
            RecallMember(&party->mMembers[i]);
        }
    }
}

void StartFollowerRunsToPosition(Party *party, s32 paceByDistance) {
    Vec3 target = party->mPosition;
    u32 i;
    if (paceByDistance != 0) {
        for (i = 1; i < party->mMemberCount; i++) {
            if (party->mMembers[i].mRecalled == 0) {
                UnkStruct_02007bc4 *o = GetMemberCharacter(party, i);
                if (o != 0) {
                    Vec3 w;
                    Vec3 q;
                    Vec3 *p;
                    s32 t;
                    w.x = target.x;
                    w.y = target.y;
                    w.z = target.z;
                    p = o->vfunc_130();
                    q.x = p->x;
                    q.y = p->y;
                    q.z = p->z;
                    SubtractFromVec(&w, &q);
                    w.y = 0;
                    if (GetVecLengthXZ(&w) < 0x2000) {
                        t = 0;
                    } else {
                        t = GetVecLengthXZ(&w) / 30;
                    }
                    func_02002a50(data_020f1884, o, &target, t);
                }
            }
        }
    } else {
        for (i = 1; i < party->mMemberCount; i++) {
            if (party->mMembers[i].mRecalled == 0) {
                UnkStruct_02007bc4 *o = GetMemberCharacter(party, i);
                if (o != 0) {
                    func_02002af4(data_020f1884, o, &target);
                }
            }
        }
    }
}

void ReturnRecalledFollowers(Party *party) {
    s32 anyReturned = 0;
    Vec3 leaderPos;
    u32 i;
    UnkStruct_02007bc4 *leader = GetMemberCharacter(party, 0);
    Vec3 *p;
    if (leader != 0) {
        p = leader->vfunc_130();
        leaderPos.x = p->x;
        leaderPos.y = p->y;
        leaderPos.z = p->z;
    } else {
        p = &party->mPosition;
        leaderPos.x = p->x;
        leaderPos.y = p->y;
        leaderPos.z = p->z;
    }
    for (i = 1; i < party->mMemberCount; i++) {
        if (party->mMembers[i].mRecalled != 0) {
            ReturnRecalledMember(&party->mMembers[i], &leaderPos);
            anyReturned = 1;
        }
    }
    if (anyReturned != 0) {
        ResetTrail(party);
        party->mStillFrames = 600;
    }
}

void UpdateParty(Party *party) {
    s32 count = party->mMemberCount;
    if (count > 0) {
        s32 i;
        s32 x;
        s32 y;
        s32 z;
        s32 cellX;
        s32 cellY;
        s32 cellZ;
        Vec3 *p;
        TrailPoint *e;
        UpdateFollowSpacing(party);
        for (i = 0; i < count; i++) {
            NopPartyMember(&party->mMembers[i]);
        }
        if (GetTrailLength(party) < 1) {
            p = &party->mPosition;
            x = p->x;
            y = p->y;
            z = p->z;
        } else {
            s32 k;
            i = 0;
            if (GetTrailLength(party) <= 0) {
                i = GetTrailLength(party) - 1;
            }
            k = party->mTrailHeadIndex - i;
            if (k < 0) {
                k += 64;
            }
            e = &party->mTrail[k];
            p = &e->mPosition;
            x = p->x;
            y = p->y;
            z = p->z;
        }
        cellX = x >> 9;
        cellY = y >> 9;
        cellZ = z >> 9;
        if (cellX != party->mUnk_9ec || cellY != party->mUnk_9f0 || cellZ != party->mUnk_9f4) {
            party->mUnk_9ec = cellX;
            party->mUnk_9f0 = cellY;
            party->mUnk_9f4 = cellZ;
            party->mStillFrames = 0;
        } else {
            party->mStillFrames++;
        }
        party->mUnk_9e4++;
        UpdateTrailTargets(party);
    }
}

void SetMenuStatus(Party *party) {
    GameData *game = gGameData;
    func_02070884(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mHp);
    game = gGameData;
    func_02070878(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mHpMax);
    if (FindPartnerIndex(party) != -1) {
        game = gGameData;
        func_0207082c(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mPartnerGauge);
        game = gGameData;
        func_02070820(data_020f4724,
                      (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mPartnerGaugeFraction);
        game = gGameData;
        func_02070814(data_020f4724, (game->mPlayerRecords + game->mUnk_56e6[party->mPlayerIndex])->mPartnerGaugeMax);
    } else {
        func_0207082c(data_020f4724, 0);
        func_02070820(data_020f4724, 0);
        func_02070814(data_020f4724, 0);
    }
}

void ModeBase::func_v98(SaveData *b) {}

void ModeMgr::func_v98(SaveData *b) {
    if (mUnk_00064 != 0) {
        mUnk_00064->func_v98(b);
    }
}

void BuildSaveData(GameData *game, SaveData *save) {
    MI_CpuFill8(save, 0, 0x30d4);
    InitSaveData(save);
    data_020f18c8->vfunc_98(save);
    SaveParty(game->mParties, save);
    SavePlayerRecord(game->mPlayerRecords, save);
    func_0201a6cc(gPlayStats, save);
}

void func_0201579c(GameData *game, GameData *destination) {
    MI_CpuCopy8(game, destination, 0x260c);
    destination->mUnk_0004 = func_02000ec0();
}

void SetCommonData(GameData *game, GameData *source) {
    game->mUnk_0000 = source->mUnk_0000;
    game->mUnk_0001 = source->mUnk_0001;
    game->mUnk_0002 = source->mUnk_0002;
    game->mUnk_0003 = source->mUnk_0003;
    game->mUnk_0004 = source->mUnk_0004;
    game->mUnk_0008 = source->mUnk_0008;
    game->mUnk_0009 = source->mUnk_0009;
    game->mDeliveryFlags = source->mDeliveryFlags;
    game->mUnk_000c = source->mUnk_000c;
    game->mUnk_000d = source->mUnk_000d;
    game->mUnk_000e = source->mUnk_000e;
    game->mUnk_000f = source->mUnk_000f;
    game->mUnk_0010 = source->mUnk_0010;
    game->mUnk_0014 = source->mUnk_0014;
    game->mDeliveryMissions = source->mDeliveryMissions;
    LoadDeliveryMissions();
    func_0201a7d8(gMissionData);
}

s32 RegisterDeliveryMission(GameData *game, Unk020155c8 *file) {
    u8 *p = (u8 *) file + file->mUnk_10;
    u32 n = file->mUnk_14;
    TextFile *q = (TextFile *) ((u8 *) file + file->mUnk_18);
    DataFile d;
    DeliveryMission *v1;
    DeliveryMission *entry;
    char v2[12];
    u16 *r;
    u16 *s;
    s32 number;
    u32 i;
    s32 wasUsed;
    ClearDataFile(&d);
    LoadDataFileData(&d, p, n);
    v1 = (DeliveryMission *) FindDataFileEntry(&d, "scenariolist");
    func_020d59ac(v2, func_020d579c((char *) v1, 0x30));
    number = 0;
    for (i = 0; i < 10; i++) {
        s32 c = (s8) v2[i];
        if (c < 48 || c > 57) {
            break;
        }
        number = number * 10 + (c - 48);
    }
    if (number - 1 >= 0 && number - 1 < 7) {
        entry = &game->mDeliveryMissions.mUnk_00[number - 1];
        if (entry->mUnk_000 != 0) {
            wasUsed = 1;
        } else {
            wasUsed = 0;
        }
        MI_CpuCopy8(v1, entry, 100);
        r = entry->mUnk_06c;
        if (v1->mUnk_050 != 0) {
            entry->mUnk_064 = r - entry->mUnk_06c;
            s = GetTextFileEntry(gMessageTextMgr, q, v1->mUnk_050);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            entry->mUnk_064 = 0;
        }
        if (v1->mUnk_054 != 0) {
            entry->mUnk_066 = r - entry->mUnk_06c;
            s = GetTextFileEntry(gMessageTextMgr, q, v1->mUnk_054);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            entry->mUnk_066 = 0;
        }
        if (v1->mUnk_060 != 0) {
            entry->mUnk_068 = r - entry->mUnk_06c;
            s = GetTextFileEntry(gMessageTextMgr, q, v1->mUnk_060);
            while (1) {
                *r = *s;
                if (*r == 0) {
                    break;
                }
                r++;
                s++;
            }
            r++;
        } else {
            entry->mUnk_068 = 0;
        }
        if (wasUsed == 0) {
            SetDeliveryMissionNew(game, number + 0x1038, 1);
        }
    }
    return number - 1;
}

void GameData::ClearDeliveryMission(s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            MI_CpuFill8(&mDeliveryMissions.mUnk_00[slot], 0, 0x56c);
        }
    }
}

s32 IsDeliveryMissionUnlocked(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        if (missionId == DELIVERY_MISSION_FIRST_ID) {
            return func_02015244(game);
        }
        return HasDeliveryUnlockBit(game, missionId);
    }
    return FALSE;
}

s32 IsDeliveryMissionNew(GameData *game, s32 missionId) {
    if (IsDeliveryMissionUnlocked(game, missionId) == 0) {
        return FALSE;
    }
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if ((game->mDeliveryFlags & (1 << slot)) > 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

void SetDeliveryMissionNew(GameData *game, s32 missionId, s32 isNew) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if (isNew != 0) {
                game->mDeliveryFlags |= 1 << slot;
            } else {
                game->mDeliveryFlags &= ~(1 << slot);
            }
        }
    }
}

s32 HasDeliveryUnlockBit(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            if ((game->mDeliveryFlags & (1 << (slot + 8))) > 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

void UnlockDeliveryMission(GameData *game, s32 missionId) {
    s32 isDelivery = 0;
    if (missionId < DELIVERY_MISSION_FIRST_ID) {
    } else if (missionId <= DELIVERY_MISSION_LAST_ID) {
        isDelivery = 1;
    }
    if (isDelivery != 0) {
        s32 slot = missionId - DELIVERY_MISSION_FIRST_ID;
        if (slot < 7) {
            game->mDeliveryFlags |= 1 << (slot + 8);
        }
    }
}

u16 *func_02015408(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return NULL;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return NULL;
    }
    return &a->mDeliveryMissions.mUnk_00[d].mUnk_06c[a->mDeliveryMissions.mUnk_00[d].mUnk_064];
}

u16 *func_020153c4(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return NULL;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return NULL;
    }
    return &a->mDeliveryMissions.mUnk_00[d].mUnk_06c[a->mDeliveryMissions.mUnk_00[d].mUnk_066];
}

u16 *func_02015380(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return NULL;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return NULL;
    }
    return &a->mDeliveryMissions.mUnk_00[d].mUnk_06c[a->mDeliveryMissions.mUnk_00[d].mUnk_068];
}

u32 func_02015348(GameData *a, s32 b) {
    s32 d;
    if (IsDeliveryMissionUnlocked(a, b) == 0) {
        return 0;
    }
    d = b - DELIVERY_MISSION_FIRST_ID;
    if (d < 0 || d >= 7) {
        return 0;
    }
    return a->mDeliveryMissions.mUnk_00[d].mUnk_058;
}

s32 func_02015338(GameData *a) {
    return (a->mUnk_0009 & 1) > 0 ? TRUE : FALSE;
}

void func_02015320(GameData *a, s32 b) {
    if (b != 0) {
        a->mUnk_0009 |= 1;
    } else {
        a->mUnk_0009 &= ~1;
    }
}

s32 func_0201530c(GameData *a) {
    if ((a->mUnk_0009 & 2) > 0) {
        return TRUE;
    }
    return FALSE;
}

void func_020152f4(GameData *a, s32 b) {
    if (b != 0) {
        a->mUnk_0009 |= 2;
    } else {
        a->mUnk_0009 &= ~2;
    }
}

void func_020152dc(GameData *a, u32 *b, s32 *c, u32 *d, s32 *e) {
    *b = a->mUnk_000c;
    *c = a->mUnk_000d;
    *d = a->mUnk_000e;
    *e = a->mUnk_000f;
}

void func_020152d4(GameData *a) {
    a->mUnk_0008 = 0;
}

void func_0201529c(GameData *a) {
    s32 v[4];
    a->mUnk_0008 = 1;
    if (GetDate(v) == 0) {
        a->mUnk_000c = v[0];
        a->mUnk_000d = v[1];
        a->mUnk_000e = v[2];
        a->mUnk_000f = v[3];
    } else {
        a->mUnk_000c = 0;
        a->mUnk_000d = 1;
        a->mUnk_000e = 1;
        a->mUnk_000f = 0;
    }
}

void func_02015294(GameData *a) {
    a->mUnk_0008 = 2;
}

s32 func_02015280(GameData *a) {
    s32 r = 1;
    u8 s = a->mUnk_0008;
    if (s != 0 && s != 3) {
        r = 0;
    }
    return r;
}

s32 func_02015270(GameData *a) {
    if (a->mUnk_0008 == 1) {
        return TRUE;
    }
    return FALSE;
}

s32 func_02015260(GameData *a) {
    if (a->mUnk_0008 == 2) {
        return TRUE;
    }
    return FALSE;
}

void func_02015254(GameData *a) {
    if (a->mUnk_0008 == 0) {
        a->mUnk_0008 = 3;
    }
}

s32 func_02015244(GameData *a) {
    if (a->mUnk_0008 != 0) {
        return TRUE;
    }
    return FALSE;
}

void GameData::SetupForMission(s32 missionId) {
    Unk02014de0A blank;
    SaveData *save = new SaveData;
    SaveData *current = GetSaveData(gGameData);
    s32 i;
    s32 j;
    save->mUnk_0000 = current->mUnk_0000;
    save->mUnk_0001 = current->mUnk_0001;
    save->mUnk_0002 = current->mUnk_0002;
    save->mUnk_0003 = current->mUnk_0003;
    save->mUnk_0004 = current->mUnk_0004;
    save->mUnk_0008 = current->mUnk_0008;
    save->mUnk_000c = current->mUnk_000c;
    save->mUnk_000e = current->mUnk_000e;
    save->mUnk_0030 = current->mUnk_0030;
    save->mUnk_0430 = current->mUnk_0430;
    save->mUnk_061c = current->mUnk_061c;
    save->mUnk_0641 = current->mUnk_0641;
    save->mUnk_0642 = current->mUnk_0642;
    save->mUnk_0644 = current->mUnk_0644;
    save->mUnk_0646 = current->mUnk_0646;
    save->mUnk_0648 = current->mUnk_0648;
    save->mUnk_0649 = current->mUnk_0649;
    save->mUnk_064a = current->mUnk_064a;
    save->mUnk_064b = current->mUnk_064b;
    save->mUnk_064c = current->mUnk_064c;
    save->mUnk_0650 = current->mUnk_0650;
    save->mUnk_0654 = current->mUnk_0654;
    save->mUnk_072a = current->mUnk_072a;
    save->mUnk_07bc = current->mUnk_07bc;
    save->mUnk_0cb8 = current->mUnk_0cb8;
    save->mUnk_0cbc = current->mUnk_0cbc;
    save->mUnk_0ec4 = current->mUnk_0ec4;
    save->mUnk_14e0 = current->mUnk_14e0;
    save->mUnk_150c = current->mUnk_150c;
    save->mUnk_151c = current->mUnk_151c;
    save->mUnk_1644 = current->mUnk_1644;
    save->mUnk_1e48 = current->mUnk_1e48;
    save->mUnk_14e0.mUnk_00 = 0;
    save->mUnk_150c.mUnk_00 = 0;
    save->mUnk_1644.mUnk_000 = 0;
    save->mUnk_1e48.mUnk_0000 = 0;
    save->mUnk_0646 = 999;
    save->mUnk_0648 = 0;
    save->mUnk_0649 = 0;
    __clear(&blank, 12);
    save->mUnk_0ec4.mUnk_000 = 1;
    save->mUnk_0ec4.mUnk_002 = 1;
    save->mUnk_0ec4.mUnk_01c = 1;
    save->mUnk_0ec4.mUnk_01d = 0;
    save->mUnk_0ec4.mUnk_054 = 0;
    save->mUnk_0ec4.mUnk_056 = 0;
    save->mUnk_0ec4.mUnk_058 = 0;
    save->mUnk_0ec4.mUnk_024 = 1;
    save->mUnk_0ec4.mUnk_028 = 0;
    __clear(blank.mUnk_0c, 12);
    save->mUnk_0ec4.mUnk_02c = blank.mUnk_0c[0];
    save->mUnk_0ec4.mUnk_02e = blank.mUnk_0c[1];
    save->mUnk_0ec4.mUnk_030 = blank.mUnk_0c[2];
    save->mUnk_0ec4.mUnk_032 = blank.mUnk_0c[3];
    save->mUnk_0ec4.mUnk_034 = blank.mUnk_0c[4];
    save->mUnk_0ec4.mUnk_036 = blank.mUnk_0c[5];
    save->mUnk_0ec4.mUnk_020 = 0;
    save->mUnk_0ec4.mUnk_038 = blank.mUnk_00;
    save->mUnk_0ec4.mUnk_03c = blank.mUnk_04;
    save->mUnk_0ec4.mUnk_040 = blank.mUnk_08;
    save->mUnk_0ec4.mUnk_044 = 0;
    save->mUnk_0ec4.mUnk_048 = save->mUnk_000c == 0 ? 1 : 2;
    save->mUnk_0ec4.mUnk_002++;
    save->mUnk_0ec4.mUnk_05c = 0;
    save->mUnk_0ec4.mUnk_05d = 0;
    save->mUnk_0ec4.mUnk_094 = 0;
    save->mUnk_0ec4.mUnk_096 = 0xff00;
    save->mUnk_0ec4.mUnk_098 = 0;
    save->mUnk_0ec4.mUnk_090 = 0;
    save->mUnk_0ec4.mUnk_091 = 0;
    {
        s32 v = 0;
        if (save->mUnk_000c == 0) {
            v = 0xc1;
        } else if (save->mUnk_000c == 1) {
            v = 0xbf;
        }
        save->mUnk_0ec4.mUnk_060 = v;
    }
    save->mUnk_0ec4.mUnk_064 = 1;
    save->mUnk_0ec4.mUnk_068 = 0;
    save->mUnk_0ec4.mUnk_06c = blank.mUnk_00;
    save->mUnk_0ec4.mUnk_070 = blank.mUnk_04;
    save->mUnk_0ec4.mUnk_074 = blank.mUnk_08;
    save->mUnk_0ec4.mUnk_078 = 0;
    save->mUnk_0ec4.mUnk_07c = 0;
    save->mUnk_0ec4.mUnk_080 = 0;
    save->mUnk_0ec4.mUnk_084 = -1;
    save->mUnk_0ec4.mUnk_086 = -1;
    save->mUnk_0ec4.mUnk_088 = 0;
    save->mUnk_0ec4.mUnk_08c = 0;
    save->mUnk_151c.mUnk_00 = 1;
    save->mUnk_151c.mUnk_04 = missionId;
    save->mUnk_151c.mUnk_08 = 0;
    save->mUnk_151c.mUnk_10 = 0;
    save->mUnk_151c.mUnk_11 = 0;
    save->mUnk_151c.mUnk_0c = 0;
    save->mUnk_151c.mUnk_14 = 0;
    save->mUnk_151c.mUnk_18 = 0;
    save->mUnk_151c.mUnk_1c = 0;
    save->mUnk_151c.mUnk_20 = 0;
    save->mUnk_151c.mUnk_24 = 0;
    j = 0;
    for (i = 0; i < 32; i++) {
        save->mUnk_151c.mUnk_28[i] = j;
    }
    for (j = 0; j < 32; j++) {
        save->mUnk_151c.mUnk_a8[j] = 0;
    }
    ApplySaveData(this, save);
    ::operator delete(save);
}

s32 IsExcludedVariable(u32 variableId) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (variableId == gExcludedVariableIds[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

void CopyProgressToSaveData(GameData *game, SaveData *save) {
    SaveData *built = new SaveData;
    s32 i;
    s32 j;
    BuildSaveData(game, built);
    for (i = 0; i < 0x100; i++) {
        if (IsExcludedVariable(i) == 0) {
            save->mUnk_0030.mUnk_00[i] = built->mUnk_0030.mUnk_00[i];
        }
    }
    for (i = 0; i < 0x7b; i++) {
        save->mUnk_0430.mUnk_00[i] = built->mUnk_0430.mUnk_00[i];
    }
    for (j = 0; j < 0x25; j++) {
        save->mUnk_061c.mUnk_00[j] = built->mUnk_061c.mUnk_00[j];
    }
    save->mUnk_0641 = built->mUnk_0641;
    save->mUnk_0642 = built->mUnk_0642;
    save->mUnk_0644 = built->mUnk_0644;
    save->mUnk_064a = built->mUnk_064a;
    save->mUnk_064b = built->mUnk_064b;
    save->mUnk_064c = built->mUnk_064c;
    save->mUnk_0650 = built->mUnk_0650;
    for (j = 0; j < 0xd6; j++) {
        save->mUnk_0654.mUnk_00[j] = built->mUnk_0654.mUnk_00[j];
    }
    for (j = 0; j < 0x90; j++) {
        save->mUnk_072a.mUnk_00[j] = built->mUnk_072a.mUnk_00[j];
    }
    save->mUnk_07bc.mUnk_000 = built->mUnk_07bc.mUnk_000;
    save->mUnk_07bc.mUnk_004 = built->mUnk_07bc.mUnk_004;
    save->mUnk_07bc.mUnk_0b0 = built->mUnk_07bc.mUnk_0b0;
    save->mUnk_07bc.mUnk_0fc = built->mUnk_07bc.mUnk_0fc;
    save->mUnk_07bc.mUnk_454 = built->mUnk_07bc.mUnk_454;
    save->mUnk_07bc.mUnk_4c8 = built->mUnk_07bc.mUnk_4c8;
    for (i = 0; i < 65; i++) {
        save->mUnk_0cbc.mUnk_000[i].mUnk_00 = built->mUnk_0cbc.mUnk_000[i].mUnk_00;
        save->mUnk_0cbc.mUnk_000[i].mUnk_01 = built->mUnk_0cbc.mUnk_000[i].mUnk_01;
        save->mUnk_0cbc.mUnk_000[i].mUnk_04 = built->mUnk_0cbc.mUnk_000[i].mUnk_04;
    }
    ::operator delete(built);
}

void ResetPendingCount(GameData *a) {
    a->mPendingCount = 0;
}

void GameData::AddPendingCountToStat() {
    if (GetStat(gPlayStats, 0x11000013) != 0) {
        AddStat(gPlayStats, 0x11000007, mPendingCount);
    }
}

void IncrementPendingCount(GameData *a) {
    a->mPendingCount++;
}

void NopTrailPointConstructor(void *a) {}

Party *ConstructParty(Party *party) {
    PartyMember *member = party->mMembers;
    do {
        member->mCharacter.mUnk_00 = 0;
        member->mTrailTarget.mPoint = 0;
        member->mTrailTarget.mHasPosition = 0;
        member->mTrailTarget.mHeadDistance = 0;
        member->mTrailTarget.mPosition.z = 0;
        member->mTrailTarget.mPosition.y = member->mTrailTarget.mPosition.z;
        member->mTrailTarget.mPosition.x = member->mTrailTarget.mPosition.y;
        ResetPartyMember((Unk02017fd0 *) member);
        member++;
    } while (member != &party->mMembers[24]);
    __cxa_vec_ctor((u8 *) party->mTrail, 0x40, 0x24, NopTrailPointConstructor, NopTrailPointDestructor);
    return party;
}

GameData *GameData::Init() {
    CompressibleFile f;
    DataFile d;
    PlayerRecord *p;
    Party *q;
    s32 i;
    s32 j;
    s32 k;
    u32 s;
    void *t;
    mUnk_56e0 = 0;
    p = mPlayerRecords;
    p->mPlayerKind = 0;
    p->mExperience = 0;
    p->mRank = 1;
    p->mLevel = 1;
    p->mUnk_9e2 = 1;
    p->mHp = 1;
    p->mUnk_9e6 = 100;
    p->mUnk_9e8 = 100;
    p->mUnk_9ea = 1;
    p->mHpMax = 1;
    p->mUnk_9ee = 2;
    p->mName = 0;
    for (i = 0; i < 0x100; i++) {
        p->mVariables[i] = 0;
    }
    for (j = 0; j < 0x7b; j++) {
        p->mUnk_424[j] = 0;
    }
    for (k = 0; k < 0x25; k++) {
        p->mUnk_610[k] = 0;
    }
    for (j = 0; j < 0xd6; j++) {
        p->mUnk_635[j] = 0;
    }
    for (k = 0; k < 0x31; k++) {
        p->mUnk_70b[k] = 0;
    }
    q = mParties;
    __cxa_vec_ctor((u8 *) q, 1, 0x1340, (void (*)(void *)) ConstructParty, (void (*)(void *)) DestructParty);
    InitParty(q, 0);
    func_0201802c(mUnk_7450);
    gGameData = this;
    mUnk_7440 = 0;
    mUnk_56e1 = 2;
    InitAndOpenFile(&f, "player/global_csv.dat");
    mGlobalFile = AllocBlock(func_020147d4_inline(&f, 1));
    ReadFileData(&f, mGlobalFile, 0);
    DC_FlushRange(mGlobalFile, GetFileDataSize(&f));
    s = GetFileDataSize(&f);
    t = mGlobalFile;
    ClearDataFile(&d);
    LoadDataFileData(&d, t, s);
    mRankTable = FindDataFileEntry(&d, "rankdata");
    mRankMax = *(u16 *) FindDataFileEntry(&d, "rankdatamax");
    mLevelTable = (LevelRow *) FindDataFileEntry(&d, "leveldata");
    mLevelMax = *(u16 *) FindDataFileEntry(&d, "leveldatamax");
    if (func_020147d4_inline2(&f)) {
        FS_CloseFile(&f);
    }
    ResetPendingCount(this);
    InitCommonData(this);
    SetupNewGame();
    return this;
}

GameData *GameData::Release() {
    gGameData = NULL;
    ::operator delete(mGlobalFile);
    __cxa_vec_cleanup((u8 *) mParties, 1, 0x1340, (void (*)(void *)) DestructParty);
    return this;
}

void NopTrailPointDestructor(void *a) {}

Party *DestructParty(Party *party) {
    __cxa_vec_cleanup((u8 *) party->mTrail, 0x40, 0x24, NopTrailPointDestructor);
    return party;
}

s32 func_02014908(LevelRow *a) {
    return a->mUnk_06 * 43 / 100;
}

s32 GameData::func_020148d4() {
    if (mUnk_7440 == 0) {
        return FALSE;
    }
    if (GetStat(gPlayStats, 0x11000013) == 0) {
        return TRUE;
    }
    return FALSE;
}
