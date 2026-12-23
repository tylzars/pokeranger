#include "Yakumono/map_object_records.h"
#include "Player/player_data.h"

MapObjectRecord *gMapObjectRecords;

#pragma thumb on

void ConstructMapObjectRecord(void *mem) {
    MapObjectRecord *record = (MapObjectRecord *) mem;
    record->mMapId = 0;
    record->mSpawnId = -1;
    record->mData.mYakumonoId = 0;
    record->mData.mYakumonoStatus = 0;
    record->mData.mSpawnSlotId = -1;
}

MapObjectRecordTable *ConstructMapObjectRecordTable(MapObjectRecordTable *table) {
    __cxa_vec_ctor(table->mRecords, 128, 16, ConstructMapObjectRecord, NopMapObjectRecord);
    gMapObjectRecords = table->mRecords;
    return table;
}

MapObjectRecordTable *DestructMapObjectRecordTable(MapObjectRecordTable *table) {
    gMapObjectRecords = NULL;
    __cxa_vec_cleanup(table->mRecords, 128, 16, NopMapObjectRecord);
    return table;
}

void NopMapObjectRecord(void *mem) {}

#pragma thumb on

YakumonoObjectData *FindMapObjectData(MapObjectRecord *record, s32 mapId, s32 spawnId) {
    s32 i;
    if (mapId != 0) {
        for (i = 0; i < 128; record++, i++) {
            if (record->mMapId == mapId && record->mSpawnId == spawnId) {
                return &record->mData;
            }
        }
    }
    return NULL;
}

#pragma thumb on

// per map object data, kept by map id and spawn id
YakumonoObjectData *FindOrAddMapObjectData(MapObjectRecord *record, s32 mapId, s32 spawnId) {
    if (mapId == 0) {
        return NULL;
    }
    YakumonoObjectData *data = FindMapObjectData(record, mapId, spawnId);
    if (data != NULL) {
        return data;
    }
    for (s32 i = 0; i < 128; record++, i++) {
        if (record->mMapId == 0) {
            record->mMapId = mapId;
            record->mSpawnId = spawnId;
            record->mData.mYakumonoId = 0;
            record->mData.mYakumonoStatus = 0;
            record->mData.mSpawnSlotId = -1;
            return &record->mData;
        }
    }
    return NULL;
}

void RemoveMapObjectData(MapObjectRecord *record, YakumonoObjectData *data) {
    if (data != NULL) {
        for (s32 i = 0; i < 128; record++, i++) {
            if (&record->mData == data) {
                record->mMapId = 0;
                record->mSpawnId = -1;
                return;
            }
        }
    }
}

void CopyOutMapObjectRecords(MapObjectRecord *records, SaveData *copy) {
    copy->mMapObjectRecords.mHasRecords = TRUE;
    for (s32 i = 0; i < 128; i++) {
        copy->mMapObjectRecords.mRecords[i].mYakumonoStatus = records->mData.mYakumonoStatus;
        copy->mMapObjectRecords.mRecords[i].mYakumonoId = records->mData.mYakumonoId;
        copy->mMapObjectRecords.mRecords[i].mSpawnSlotId = records->mData.mSpawnSlotId;
        copy->mMapObjectRecords.mRecords[i].mMapId = records->mMapId;
        copy->mMapObjectRecords.mRecords[i].mIndex = records->mSpawnId;
        records++;
    }
}

void ResetMapObjectRecords(MapObjectRecord *record) {
    for (s32 i = 0; i < 128; i++) {
        record->mMapId = 0;
        record->mSpawnId = -1;
        record++;
    }
}

void CopyInMapObjectRecords(MapObjectRecord *records, SaveData *copy) {
    if (copy->mMapObjectRecords.mHasRecords != 0) {
        for (s32 i = 0; i < 128; i++) {
            s16 spawnSlotId = copy->mMapObjectRecords.mRecords[i].mSpawnSlotId;
            s32 status = copy->mMapObjectRecords.mRecords[i].mYakumonoStatus;
            s32 yakumonoId = copy->mMapObjectRecords.mRecords[i].mYakumonoId;
            records->mData.mYakumonoId = yakumonoId;
            records->mData.mYakumonoStatus = status;
            records->mData.mSpawnSlotId = spawnSlotId;
            records->mMapId = copy->mMapObjectRecords.mRecords[i].mMapId;
            records->mSpawnId = copy->mMapObjectRecords.mRecords[i].mIndex;
            records++;
        }
    } else {
        ResetMapObjectRecords(records);
    }
}
