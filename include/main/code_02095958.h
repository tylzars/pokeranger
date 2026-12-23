#pragma once

#include "types.h"

struct Unk02014c24;

struct Unk02092d04K {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s16 mUnk_08;
};

typedef struct MapObjectRecord {
    /* 00 */ s16 mMapId;
    /* 02 */ s16 mIndex;
    /* 04 */ Unk02092d04K mData;
} MapObjectRecord;

Unk02092d04K *FindMapObjectData(MapObjectRecord *record, s32 mapId, s32 index);

struct MapObjectRecordView {
    /* 00 */ s16 mMapId;
    /* 02 */ s16 mIndex;
    /* 04 */ s32 mYakumonoId;
    /* 08 */ s32 mYakumonoStatus;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[2];
};

struct CopiedMapObjectRecord {
    /* 00 */ s32 mYakumonoStatus;
    /* 04 */ s32 mYakumonoId;
    /* 08 */ s16 mMapId;
    /* 0a */ s16 mIndex;
    /* 0c */ s16 mUnk_0c;
    /* 0e */ u8 pad_0e[2];
};

void CopyInMapObjectRecords(MapObjectRecordView *records, Unk02014c24 *copy);
void ResetMapObjectRecords(MapObjectRecordView *record);
void CopyOutMapObjectRecords(MapObjectRecordView *records, Unk02014c24 *copy);
void RemoveMapObjectData(MapObjectRecord *record, Unk02092d04K *data);
Unk02092d04K *FindOrAddMapObjectData(MapObjectRecord *record, s32 mapId, s32 index);

void NopMapObjectRecord(void *mem);
u8 *ReleaseMapObjectRecords(u8 *table);
u8 *InitMapObjectRecords(u8 *table);
void InitMapObjectRecord(void *mem);
