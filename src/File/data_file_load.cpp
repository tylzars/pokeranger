#include "File/data_file_load.h"
#include "File/data_file_relocate.h"
#include "terminate_by_endless_halt.h"

#pragma thumb on
#pragma optimization_level 0

void LoadDataFileData(DataFile *dataFile, const void *data, u32 size) {
    u32 offset = 0;
    dataFile->mHeader = (DataFileHeader *) data;
    dataFile->DataFileHeader::operator=(*dataFile->mHeader);
    if (dataFile->mFileSize != size) {
        OS_Terminate();
    }
    offset += sizeof(DataFileHeader);
    if (dataFile->mDataSize != 0) {
        dataFile->mData = (u8 *) data + offset;
        offset += dataFile->mDataSize;
    }
    if (dataFile->mRelocCount != 0) {
        dataFile->mRelocOffsets = (u32 *) ((u8 *) data + offset);
        offset += dataFile->mRelocCount << 2;
    }
    if (dataFile->mEntryCount != 0) {
        dataFile->mEntries = (DataFileEntry *) ((u8 *) data + offset);
        offset += dataFile->mEntryCount << 3;
    }
    if (dataFile->mClearedChainCount != 0) {
        dataFile->mClearedChains = (DataFileEntry *) ((u8 *) data + offset);
        offset += dataFile->mClearedChainCount << 3;
    }
    if (offset < dataFile->mFileSize) {
        dataFile->mNames = (const char *) data + offset;
    }
    RelocateDataFile(dataFile);
}
