#include "main/code_020b5148.h"
#include "code_020c80ec.h"

#pragma thumb on
#pragma optimization_level 0

void func_020b5148(Unk020b4f84 *dataFile, const void *data, u32 size) {
    u32 offset = 0;
    dataFile->mUnk_20 = (DataFileHeader *) data;
    *(DataFileHeader *) dataFile = *dataFile->mUnk_20;
    if (dataFile->mUnk_00 != size) {
        func_020c80ec();
    }
    offset += sizeof(DataFileHeader);
    if (dataFile->mUnk_04 != 0) {
        dataFile->mUnk_24 = (u8 *) data + offset;
        offset += dataFile->mUnk_04;
    }
    if (dataFile->mUnk_08 != 0) {
        dataFile->mUnk_30 = (u32 *) ((u8 *) data + offset);
        offset += dataFile->mUnk_08 << 2;
    }
    if (dataFile->mUnk_0c != 0) {
        dataFile->mUnk_34 = (DataFileEntry *) ((u8 *) data + offset);
        offset += dataFile->mUnk_0c << 3;
    }
    if (dataFile->mUnk_10 != 0) {
        dataFile->mUnk_38 = (DataFileEntry *) ((u8 *) data + offset);
        offset += dataFile->mUnk_10 << 3;
    }
    if (offset < dataFile->mUnk_00) {
        dataFile->mUnk_28 = (u8 *) data + offset;
    }
    RelocateDataFile(dataFile);
}
