#include "main/code_02095958.h"
#include "main/code_020147d4.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"

#pragma thumb on

void InitMapObjectRecord(void *mem) {
    Unk02095958A *record = (Unk02095958A *) mem;
    record->mUnk_00 = 0;
    record->mUnk_02 = -1;
    record->mUnk_04 = 0;
    record->mUnk_08 = 0;
    record->mUnk_0c = -1;
}

u8 *func_02095ad8(u8 *table) {
    __cxa_vec_ctor(table, 128, 16, InitMapObjectRecord, NopMapObjectRecord);
    data_020f4738 = (Unk02095a88 *) table;
    return table;
}

u8 *func_02095ab8(u8 *table) {
    data_020f4738 = NULL;
    __cxa_vec_cleanup(table, 128, 16, NopMapObjectRecord);
    return table;
}

void NopMapObjectRecord(void *mem) {}

#pragma thumb on

Unk02092d04K *func_02095a88(Unk02095a88 *record, s32 mapId, s32 index) {
    s32 i;
    if (mapId != 0) {
        for (i = 0; i < 128; record++, i++) {
            if (record->mUnk_00 == mapId && record->mUnk_02 == index) {
                return &record->mUnk_04;
            }
        }
    }
    return NULL;
}

#pragma thumb on

// per map object data, kept by map id and object index
Unk02092d04K *func_02095a44(Unk02095a88 *record, s32 mapId, s32 index) {
    if (mapId == 0) {
        return NULL;
    }
    Unk02092d04K *data = func_02095a88(record, mapId, index);
    if (data != NULL) {
        return data;
    }
    for (s32 i = 0; i < 128; record++, i++) {
        if (record->mUnk_00 == 0) {
            record->mUnk_00 = mapId;
            record->mUnk_02 = index;
            record->mUnk_04.mUnk_00 = 0;
            record->mUnk_04.mUnk_04 = 0;
            record->mUnk_04.mUnk_08 = -1;
            return &record->mUnk_04;
        }
    }
    return NULL;
}

void func_02095a20(Unk02095a88 *record, Unk02092d04K *data) {
    if (data != NULL) {
        for (s32 i = 0; i < 128; record++, i++) {
            if (&record->mUnk_04 == data) {
                record->mUnk_00 = 0;
                record->mUnk_02 = -1;
                return;
            }
        }
    }
}

void func_020959c8(Unk02095958A *records, Unk02014c24 *copy) {
    copy->mUnk_1644.mUnk_000 = TRUE;
    for (s32 i = 0; i < 128; i++) {
        copy->mUnk_1644.mUnk_004[i].mYakumonoStatus = records->mUnk_08;
        copy->mUnk_1644.mUnk_004[i].mYakumonoId = records->mUnk_04;
        copy->mUnk_1644.mUnk_004[i].mUnk_0c = records->mUnk_0c;
        copy->mUnk_1644.mUnk_004[i].mMapId = records->mUnk_00;
        copy->mUnk_1644.mUnk_004[i].mIndex = records->mUnk_02;
        records++;
    }
}

void ResetMapObjectRecords(Unk02095958A *record) {
    for (s32 i = 0; i < 128; i++) {
        record->mUnk_00 = 0;
        record->mUnk_02 = -1;
        record++;
    }
}

void func_02095958(Unk02095958A *records, Unk02014c24 *copy) {
    if (copy->mUnk_1644.mUnk_000 != 0) {
        for (s32 i = 0; i < 128; i++) {
            s16 spawnIndex = copy->mUnk_1644.mUnk_004[i].mUnk_0c;
            s32 status = copy->mUnk_1644.mUnk_004[i].mYakumonoStatus;
            s32 yakumonoId = copy->mUnk_1644.mUnk_004[i].mYakumonoId;
            records->mUnk_04 = yakumonoId;
            records->mUnk_08 = status;
            records->mUnk_0c = spawnIndex;
            records->mUnk_00 = copy->mUnk_1644.mUnk_004[i].mMapId;
            records->mUnk_02 = copy->mUnk_1644.mUnk_004[i].mIndex;
            records++;
        }
    } else {
        ResetMapObjectRecords(records);
    }
}
