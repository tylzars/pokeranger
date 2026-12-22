#include "main/code_0201950c.h"
#include "main/code_020147d4.h"
#include "main/code_0201800c.h"
#include "main/code_02019218.h"
#include "main/code_0201a000.h"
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

static inline s32 func_02019ff8_inline(FSFile *f) {
    return (f->mStat & 0x10) != 0 ? 1 : 0;
}

static inline u32 func_02019ff8_inline2(FSFile *f, s32 n) {
    return func_020b4554(f) * n;
}

void func_0201a08c(Unk0201a5c8 *stats) {
    UpdateTotalStats(stats, 0x21000000, 0);
    UpdateTotalStats(stats, 0x13000000, 0);
}

void func_02019ff8() {
    Unk020dd264 paths = gDeliveryMissionPaths;
    s32 i;
    for (i = 0; i < 8; i++) {
        FSFile f;
        func_020cbe2c(&f);
        if (func_020b45b8(&f, paths.mUnk_00[i])) {
            u8 *data = (u8 *) func_020b20e8(func_02019ff8_inline2(&f, 1));
            func_020b44a0(&f, data, 0);
            DC_FlushRange(data, func_020b4554(&f));
            func_020155c8(data_020f18ac, (Unk020155c8 *) data);
            func_020b20b0(data);
        }
        if (func_02019ff8_inline(&f)) {
            FS_CloseFile(&f);
        }
    }
}

void func_02019fcc(Unk020f18ac *game) {
    MI_CpuFill8(game, 0, 0x260c);
    game->mUnk_0000 = 1;
    game->mUnk_0001 = 1;
    game->mUnk_0002 = 1;
    game->mUnk_0003 = 2;
    game->mUnk_0008 = 0;
    game->mUnk_000a = 0;
    game->mUnk_0010 = ComputeRandomFromMacAndTime();
}

void func_02019e10(Unk02014c24 *save) {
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

void Unk020f18ac::func_02019de8() {
    Unk02014c24 *t = (Unk02014c24 *) ::operator new(0x30d4);
    func_02019e10(t);
    func_02019d14(this, t);
    ::operator delete(t);
}

void func_02019d14(Unk020f18ac *game, Unk02014c24 *save) {
    func_0201a654(data_020f18b0, save);
    MI_CpuCopy8(save, game->pad_260c, 0x30d4);
    game->mUnk_56e4 = 0;
    SetLocalRecordIndex(game);
    game->mUnk_56e8 = 0;
    game->mUnk_56e2 = 1;
    LoadPlayerRecord(game->mUnk_56ec, save);
    if (save->mUnk_151c.mUnk_00 != 0) {
        data_020f18b4->mUnk_002 = save->mUnk_151c.mUnk_04;
        game->mUnk_741c = save->mUnk_151c.mUnk_04;
        game->mUnk_7420 = save->mUnk_151c.mUnk_08;
        game->mUnk_7424 = save->mUnk_151c.mUnk_0c;
        game->mUnk_7428 = save->mUnk_151c.mUnk_10;
        game->mUnk_7429 = save->mUnk_151c.mUnk_11;
    }
    data_020f18ac->func_02014be4();
}

Unk02014c24 *func_02019d08(Unk020f18ac *game) {
    return (Unk02014c24 *) game->pad_260c;
}

void func_02019cf8(Unk020f18ac *game) {
    func_02019e10((Unk02014c24 *) game->pad_260c);
}

u32 GetPlayerType(Unk020194b0 *record) {
    if (record->mUnk_000 == 0) {
        return 1;
    }
    return 2;
}

void LoadPlayerRecord(Unk020194b0 *record, Unk02014c24 *save) {
    u16 *name = save->mUnk_000e.mUnk_00;
    s32 i;
    for (i = 0; i < 16; i++) {
        (&record->mUnk_002)[i] = *name++;
    }
    record->mUnk_004[14] = 0;
    record->mUnk_000 = save->mUnk_000c;
    for (i = 0; i < 0x100; i++) {
        record->mUnk_024[i] = save->mUnk_0030.mUnk_00[i];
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
        record->mUnk_7cc[i].mUnk_00 = save->mUnk_0cbc.mUnk_000[i].mUnk_00;
        record->mUnk_7cc[i].mUnk_01 = save->mUnk_0cbc.mUnk_000[i].mUnk_01;
        record->mUnk_7cc[i].mUnk_04 = save->mUnk_0cbc.mUnk_000[i].mUnk_04;
    }
    record->mUnk_9d8 = save->mUnk_0641;
    record->mUnk_9da = save->mUnk_0642;
    record->mUnk_9d4 = save->mUnk_0650;
    record->mUnk_9e2 = save->mUnk_0644;
    record->mUnk_9e4 = save->mUnk_0646;
    record->mUnk_9dc = save->mUnk_0648;
    record->mUnk_9dd = save->mUnk_0649;
    record->mUnk_9de = save->mUnk_064a;
    record->mUnk_9df = save->mUnk_064b;
    record->mUnk_9e0 = save->mUnk_064c;
    func_02019550(record);
    func_02019520(record);
    func_0201950c(record);
    if (data_020f18ac->func_020148d4() != 0) {
        record->mUnk_024[0xd7] = 1;
    } else {
        record->mUnk_024[0xd7] = 0;
    }
    if (record->mUnk_7cc[0x3a].mUnk_00 == 5) {
        func_0201544c(data_020f18ac, 0x103b);
    }
    if (record->mUnk_7cc[0x3b].mUnk_00 == 5) {
        func_0201544c(data_020f18ac, 0x103c);
    }
}

void func_02019960(Unk020194b0 *record, Unk02014c24 *save) {
    u16 *name = &record->mUnk_002;
    s32 i;
    for (i = 0; i < 16; i++) {
        save->mUnk_000e.mUnk_00[i] = name[i];
    }
    save->mUnk_000c = record->mUnk_000;
    for (i = 0; i < 0x100; i++) {
        save->mUnk_0030.mUnk_00[i] = record->mUnk_024[i];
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
        save->mUnk_0cbc.mUnk_000[i].mUnk_00 = record->mUnk_7cc[i].mUnk_00;
        save->mUnk_0cbc.mUnk_000[i].mUnk_01 = record->mUnk_7cc[i].mUnk_01;
        save->mUnk_0cbc.mUnk_000[i].mUnk_04 = record->mUnk_7cc[i].mUnk_04;
    }
    save->mUnk_0641 = record->mUnk_9d8;
    save->mUnk_0642 = record->mUnk_9da;
    save->mUnk_0650 = record->mUnk_9d4;
    save->mUnk_0644 = record->mUnk_9e2;
    save->mUnk_0646 = record->mUnk_9e4;
    save->mUnk_0648 = record->mUnk_9dc;
    save->mUnk_0649 = record->mUnk_9dd;
    save->mUnk_064a = record->mUnk_9de;
    save->mUnk_064b = record->mUnk_9df;
    save->mUnk_064c = record->mUnk_9e0;
}

void func_02019940(Unk020194b0 *record, s32 value) {
    if (value < 0) {
        value = 0;
    } else if (value > record->mUnk_9ea) {
        value = record->mUnk_9ea;
    }
    record->mUnk_9e2 = value;
}

void func_02019920(Unk020194b0 *record, s32 value) {
    if (value < 0) {
        value = 0;
    } else if (value > record->mUnk_9ec) {
        value = record->mUnk_9ec;
    }
    record->mUnk_9e4 = value;
}

void func_020198ec(Unk020194b0 *record, s32 value) {
    if (value <= 0) {
        record->mUnk_9dc = 0;
        return;
    }
    record->mUnk_9dc = value;
    if (record->mUnk_9dc >= record->mUnk_9e1) {
        record->mUnk_9dc = record->mUnk_9e1;
        record->mUnk_9dd = 0;
    }
}

void func_020198a0(Unk020194b0 *record, s32 hundredths) {
    if (hundredths >= 100) {
        s32 q = hundredths / 100;
        record->mUnk_9dc += q;
        hundredths -= q * 100;
    }
    if (record->mUnk_9dc >= record->mUnk_9e1) {
        record->mUnk_9dc = record->mUnk_9e1;
        hundredths = 0;
    }
    record->mUnk_9dd = hundredths;
}

static inline s32 func_0201984c_inline2(Unk020194b0 *a, s32 i, const Unk020dd284 *const p) {
    return (p[i].mUnk_04 > 0x1000) ? (a->mUnk_7cc[p[i].mUnk_04 - 0x1000].mUnk_01 != 0) : 0;
}

u32 func_0201984c(Unk020194b0 *record) {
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

u32 func_02019824(Unk020194b0 *record) {
    u32 value = record->mUnk_024[0x67];
    if (value != func_0201a62c(data_020f18b0, 0x1100001c)) {
        value = 0;
    }
    return value;
}

u8 func_020197e8(Unk020194b0 *record) {
    Unk020f18ac *game = data_020f18ac;
    s32 rank = record->mUnk_9d8;
    if (rank < 1) {
        rank = 1;
    } else if (rank > game->mUnk_7434) {
        rank = game->mUnk_7434;
    }
    return (game->mUnk_7430 + rank * 12 - 12)[5];
}

u32 func_0201979c(Unk020194b0 *record) {
    s32 level = record->mUnk_9da;
    if (level <= 0) {
        return 0;
    }
    Unk020f18ac *const game = data_020f18ac;
    if (level < game->mUnk_743c) {
        s32 nextLevel = level + 1;
        if (nextLevel < 1) {
            nextLevel = 1;
        } else if (nextLevel > game->mUnk_743c) {
            nextLevel = game->mUnk_743c;
        }
        return (game->mUnk_7438 + nextLevel)[-1].mUnk_0c;
    }
    return 0;
}

u32 func_02019754(Unk020194b0 *record) {
    s32 level = record->mUnk_9da;
    Unk020f18ac *game;
    if (level <= 0) {
        return 0;
    }
    game = data_020f18ac;
    if (level < game->mUnk_743c) {
        if (level < 1) {
            level = 1;
        } else if (level > game->mUnk_743c) {
            level = game->mUnk_743c;
        }
        return (game->mUnk_7438 + level)[-1].mUnk_0c;
    }
    return 0;
}

void func_020196dc(Unk020194b0 *record, u32 points) {
    u64 total = (u64) ((u32) record->mUnk_9d4) + points;
    s32 cap;
    Unk020f18ac *game;
    if (total > 0x7fffffff) {
        record->mUnk_9d4 = 0x7fffffff;
    } else {
        record->mUnk_9d4 = total;
    }
    cap = func_020197e8(record);
    game = data_020f18ac;
    if (cap < game->mUnk_743c) {
        s32 e = cap + 1;
        u32 limit;
        if (e < 1) {
            e = 1;
        } else {
            game = data_020f18ac;
            if (e > game->mUnk_743c) {
                e = game->mUnk_743c;
            }
        }
        limit = (game->mUnk_7438 + e)[-1].mUnk_0c;
        if (record->mUnk_9d4 >= limit) {
            record->mUnk_9d4 = limit - 1;
        }
    }
}

Unk020f18acB *func_02019664(Unk020194b0 *record) {
    Unk020f18ac *game = data_020f18ac;
    s32 e = 1;
    Unk020f18acB *row;
    s32 cap;
    u32 experience;
    s32 level;
    if (e < 1) {
        e = 1;
    } else if (e > game->mUnk_743c) {
        e = game->mUnk_743c;
    }
    row = game->mUnk_7438 + e - 1;
    cap = func_020197e8(record);
    experience = record->mUnk_9d4;
    level = 0;
    while (level <= cap) {
        if (experience < row->mUnk_0c) {
            break;
        }
        level++;
        row++;
    }
    if (level > cap) {
        level = cap;
    }
    game = data_020f18ac;
    if (level < 1) {
        level = 1;
    } else if (level > game->mUnk_743c) {
        level = game->mUnk_743c;
    }
    return game->mUnk_7438 + level - 1;
}

void func_02019550(Unk020194b0 *record) {
    u8 *rankRow;
    Unk020f18acB *levelRow;
    s32 level;
    s32 rank;
    Unk020f18ac *game = data_020f18ac;
    rank = record->mUnk_9d8;
    if (rank < 1) {
        rank = 1;
    } else if (rank > game->mUnk_7434) {
        rank = game->mUnk_7434;
    }
    rankRow = game->mUnk_7430 + rank * 12 - 12;
    level = record->mUnk_9da;
    if (level < 1) {
        level = 1;
    } else if (level > game->mUnk_743c) {
        level = game->mUnk_743c;
    }
    levelRow = game->mUnk_7438 + level - 1;
    record->mUnk_9ea = data_020f18a4 + (rankRow[2] + record->mUnk_9de);
    record->mUnk_9ee = data_020f18a0 + (rankRow[3] + record->mUnk_9e0);
    record->mUnk_9e1 = rankRow[4];
    record->mUnk_9ec = data_020f189c + (levelRow->mUnk_02 + record->mUnk_9df);
    record->mUnk_9e8 = func_02014908(levelRow);
    record->mUnk_9e6 = levelRow->mUnk_08;
    func_02019940(record, record->mUnk_9e2);
    func_02019920(record, record->mUnk_9e4);
    func_020198a0(record, record->mUnk_9dd);
}

void func_02019520(Unk020194b0 *record) {
    record->mUnk_024[4] = record->mUnk_9d8;
    record->mUnk_024[0x68] = record->mUnk_9da;
    record->mUnk_024[0xc8] = record->mUnk_000 == 0 ? 1 : 0;
}

void func_0201950c(Unk020194b0 *record) {
    record->mUnk_024[0xc9] = func_0201984c(record);
}
