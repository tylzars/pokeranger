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
    /* 02 */ s16 mIndex;
    /* 04 */ YakumonoObjectData mData;
} MapObjectRecord;

YakumonoObjectData *FindMapObjectData(MapObjectRecord *record, s32 mapId, s32 index);

struct MapObjectRecordView {
    MapObjectRecordView();
    ~MapObjectRecordView();

    /* 00 */ s16 mMapId;
    /* 02 */ s16 mIndex;
    /* 04 */ s32 mYakumonoId;
    /* 08 */ s32 mYakumonoStatus;
    /* 0c */ s16 mSpawnId;
    /* 0e */ u8 pad_0e[2];
};

struct CopiedMapObjectRecord {
    /* 00 */ s32 mYakumonoStatus;
    /* 04 */ s32 mYakumonoId;
    /* 08 */ s16 mMapId;
    /* 0a */ s16 mIndex;
    /* 0c */ s16 mSpawnId;
    /* 0e */ u8 pad_0e[2];
};

void CopyInMapObjectRecords(MapObjectRecordView *records, SaveData *copy);
void ResetMapObjectRecords(MapObjectRecordView *record);
void CopyOutMapObjectRecords(MapObjectRecordView *records, SaveData *copy);
void RemoveMapObjectData(MapObjectRecord *record, YakumonoObjectData *data);
YakumonoObjectData *FindOrAddMapObjectData(MapObjectRecord *record, s32 mapId, s32 index);

void NopMapObjectRecord(void *mem);
MapObjectRecordView *ReleaseMapObjectRecords(MapObjectRecordView *table);
MapObjectRecordView *InitMapObjectRecords(MapObjectRecordView *table);
void InitMapObjectRecord(void *mem);

inline MapObjectRecordView::MapObjectRecordView() {
    InitMapObjectRecords(this);
}

inline MapObjectRecordView::~MapObjectRecordView() {
    ReleaseMapObjectRecords(this);
}
