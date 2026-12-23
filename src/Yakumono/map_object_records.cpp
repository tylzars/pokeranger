#include "Yakumono/map_object_records.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "Map/map_special.h"
#include "Map/spawn_slot_setup_and_spawns.h"

MapObjectRecord *gMapObjectRecords;

#pragma thumb on

void InitMapObjectRecord(void *mem) {
    MapObjectRecordView *record = (MapObjectRecordView *) mem;
    record->mMapId = 0;
    record->mIndex = -1;
    record->mYakumonoId = 0;
    record->mYakumonoStatus = 0;
    record->mSpawnId = -1;
}

MapObjectRecordView *InitMapObjectRecords(MapObjectRecordView *table) {
    __cxa_vec_ctor(table, 128, 16, InitMapObjectRecord, NopMapObjectRecord);
    gMapObjectRecords = (MapObjectRecord *) table;
    return table;
}

MapObjectRecordView *ReleaseMapObjectRecords(MapObjectRecordView *table) {
    gMapObjectRecords = NULL;
    __cxa_vec_cleanup(table, 128, 16, NopMapObjectRecord);
    return table;
}

void NopMapObjectRecord(void *mem) {}

#pragma thumb on

YakumonoObjectData *FindMapObjectData(MapObjectRecord *record, s32 mapId, s32 index) {
    s32 i;
    if (mapId != 0) {
        for (i = 0; i < 128; record++, i++) {
            if (record->mMapId == mapId && record->mIndex == index) {
                return &record->mData;
            }
        }
    }
    return NULL;
}

#pragma thumb on

// per map object data, kept by map id and object index
YakumonoObjectData *FindOrAddMapObjectData(MapObjectRecord *record, s32 mapId, s32 index) {
    if (mapId == 0) {
        return NULL;
    }
    YakumonoObjectData *data = FindMapObjectData(record, mapId, index);
    if (data != NULL) {
        return data;
    }
    for (s32 i = 0; i < 128; record++, i++) {
        if (record->mMapId == 0) {
            record->mMapId = mapId;
            record->mIndex = index;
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
                record->mIndex = -1;
                return;
            }
        }
    }
}

void CopyOutMapObjectRecords(MapObjectRecordView *records, SaveData *copy) {
    copy->mMapObjectRecords.mHasRecords = TRUE;
    for (s32 i = 0; i < 128; i++) {
        copy->mMapObjectRecords.mRecords[i].mYakumonoStatus = records->mYakumonoStatus;
        copy->mMapObjectRecords.mRecords[i].mYakumonoId = records->mYakumonoId;
        copy->mMapObjectRecords.mRecords[i].mSpawnId = records->mSpawnId;
        copy->mMapObjectRecords.mRecords[i].mMapId = records->mMapId;
        copy->mMapObjectRecords.mRecords[i].mIndex = records->mIndex;
        records++;
    }
}

void ResetMapObjectRecords(MapObjectRecordView *record) {
    for (s32 i = 0; i < 128; i++) {
        record->mMapId = 0;
        record->mIndex = -1;
        record++;
    }
}

void CopyInMapObjectRecords(MapObjectRecordView *records, SaveData *copy) {
    if (copy->mMapObjectRecords.mHasRecords != 0) {
        for (s32 i = 0; i < 128; i++) {
            s16 spawnIndex = copy->mMapObjectRecords.mRecords[i].mSpawnId;
            s32 status = copy->mMapObjectRecords.mRecords[i].mYakumonoStatus;
            s32 yakumonoId = copy->mMapObjectRecords.mRecords[i].mYakumonoId;
            records->mYakumonoId = yakumonoId;
            records->mYakumonoStatus = status;
            records->mSpawnId = spawnIndex;
            records->mMapId = copy->mMapObjectRecords.mRecords[i].mMapId;
            records->mIndex = copy->mMapObjectRecords.mRecords[i].mIndex;
            records++;
        }
    } else {
        ResetMapObjectRecords(records);
    }
}
