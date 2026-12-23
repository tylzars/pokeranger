#include "main/code_02056854.h"
#include "main/code_0201b854.h"
#include "main/code_020d580c.h"

#pragma thumb on

s32 FindMapRecordIndex(void *object, const char *name) {
    Unk0201b854G *table = *(Unk0201b854G **) ((u8 *) object + 0x350);
    if (table != NULL) {
        MapRecord *record = table->mUnk_14;
        if (record != NULL) {
            u32 i;
            u32 count;
            i = 0;
            count = table->mUnk_18;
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

MapRecord *GetMapRecord(void *object, s32 index) {
    Unk0201b854G *table = *(Unk0201b854G **) ((u8 *) object + 0x350);
    if (table != NULL) {
        MapRecord *records = table->mUnk_14;
        if (records != NULL) {
            return &records[index];
        }
    }
    return 0;
}

// Fixed record index for four map values.
s32 LookupMapRecordIndex(Unk02056854A *object) {
    s32 value = object->mUnk_04;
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
