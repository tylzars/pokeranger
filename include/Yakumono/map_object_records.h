#pragma once

#include "types.h"

// mYakumonoStatus: the object was taken away and is not spawned again.
#define YAKUMONO_STATUS_REMOVED 5
#define YAKUMONO_STATUS_REPLACED 6
struct SaveData;

struct YakumonoObjectData {
    /* 00 */ s32 mYakumonoId;
    /* 04 */ s32 mYakumonoStatus;
    /* 08 */ s16 mSpawnSlotId;
};

typedef struct MapObjectRecord {
    /* 00 */ s16 mMapId;
    /* 02 */ s16 mSpawnId;
    /* 04 */ YakumonoObjectData mData;
} MapObjectRecord;

YakumonoObjectData *FindMapObjectData(MapObjectRecord *record, s32 mapId, s32 spawnId);

struct MapObjectRecordTable {
    MapObjectRecordTable();
    ~MapObjectRecordTable();

    /* 000 */ MapObjectRecord mRecords[128];
};

struct CopiedMapObjectRecord {
    /* 00 */ s32 mYakumonoStatus;
    /* 04 */ s32 mYakumonoId;
    /* 08 */ s16 mMapId;
    /* 0a */ s16 mIndex;
    /* 0c */ s16 mSpawnSlotId;
    /* 0e */ u8 pad_0e[2];
};

void CopyInMapObjectRecords(MapObjectRecord *records, SaveData *copy);
void ResetMapObjectRecords(MapObjectRecord *record);
void CopyOutMapObjectRecords(MapObjectRecord *records, SaveData *copy);
void RemoveMapObjectData(MapObjectRecord *record, YakumonoObjectData *data);
YakumonoObjectData *FindOrAddMapObjectData(MapObjectRecord *record, s32 mapId, s32 spawnId);

void NopMapObjectRecord(void *mem);
MapObjectRecordTable *DestructMapObjectRecordTable(MapObjectRecordTable *table);
MapObjectRecordTable *ConstructMapObjectRecordTable(MapObjectRecordTable *table);
void ConstructMapObjectRecord(void *mem);

inline MapObjectRecordTable::MapObjectRecordTable() {
    ConstructMapObjectRecordTable(this);
}

inline MapObjectRecordTable::~MapObjectRecordTable() {
    DestructMapObjectRecordTable(this);
}
