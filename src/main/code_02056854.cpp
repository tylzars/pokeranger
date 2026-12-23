#include "main/code_02056854.h"
#include "main/code_0201b854.h"
#include "main/code_02058450.h"
#include "main/code_02047210.h"
#include "main/code_020d580c.h"

#pragma thumb on

s32 MapData::FindMapRecordIndex(const char *name) {
    MapCollHeader *table = mCollHeader;
    if (table != NULL) {
        MapRecord *record = table->mRecords;
        if (record != NULL) {
            u32 i;
            u32 count;
            i = 0;
            count = table->mRecordCount;
            for (; i < count; i++, record++) {
                if (func_020d580c(record->mName, name) == 0) {
                    return i;
                }
            }
            return 0;
        }
    }
    return 0;
}

MapRecord *MapData::GetMapRecord(s32 index) {
    MapCollHeader *table = mCollHeader;
    if (table != NULL) {
        MapRecord *records = table->mRecords;
        if (records != NULL) {
            return &records[index];
        }
    }
    return 0;
}

// Fixed record index for four map values.
s32 MapData::LookupMapRecordIndex() {
    s32 value = mMapId;
    if (value == 87) {
        return 11;
    }
    if (value == 177) {
        return 8;
    }
    if (value == 100) {
        return 10;
    }
    if (value == 37) {
        return 7;
    }
    return -1;
}
