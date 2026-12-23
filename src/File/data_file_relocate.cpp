#include "File/data_file_entry_get.h"
#include "File/data_file_relocate.h"

#pragma thumb on

#pragma optimization_level 0
void ClearDataFile(DataFile *dataFile) {
    dataFile->mHeader = NULL;
    dataFile->mData = NULL;
    dataFile->mNames = NULL;
    dataFile->mUnk_2c = 0;
    dataFile->mRelocOffsets = NULL;
    dataFile->mEntries = NULL;
    dataFile->mClearedChains = NULL;
}

// Turns stored offsets into pointers and zeroes every link of the listed chains.
void RelocateDataFile(DataFile *dataFile) {
    u32 index;
    u8 *slot;
    u32 word;
    u8 *source;
    u8 *dest;
    s32 byteIndex;
    s32 storeIndex;
    u32 chain;
    u32 next;
    u32 linkWord;
    u8 *linkSource;
    u8 *linkDest;
    s32 linkByte;
    u8 *link;
    s32 zeroByte;
    for (index = 0; index < dataFile->mRelocCount; index++) {
        slot = dataFile->mData + dataFile->mRelocOffsets[index];
        if (((u32) slot & 3) != 0) {
            source = slot;
            dest = (u8 *) &word;
            for (byteIndex = 0; byteIndex < 4; byteIndex++) {
                dest[byteIndex] = source[byteIndex];
            }
            word = word + (u32) dataFile->mData;
            for (storeIndex = 0; storeIndex < 4; storeIndex++) {
                source[storeIndex] = dest[storeIndex];
            }
        } else {
            *(u32 *) slot += (u32) dataFile->mData;
        }
    }
    for (chain = 0; chain < dataFile->mClearedChainCount; chain++) {
        link = dataFile->mData + dataFile->mClearedChains[chain].mOffset;
        while (1) {
            if (((u32) link & 3) != 0) {
                linkSource = link;
                linkDest = (u8 *) &linkWord;
                for (linkByte = 0; linkByte < 4; linkByte++) {
                    linkDest[linkByte] = linkSource[linkByte];
                }
                next = linkWord;
                for (zeroByte = 0; zeroByte < 4; zeroByte++) {
                    linkSource[zeroByte] = 0;
                }
                if (next == -1) {
                    break;
                }
                link = dataFile->mData + next;
            } else {
                next = *(u32 *) link;
                *(u32 *) link = NULL;
                if (next == -1) {
                    break;
                }
                link = dataFile->mData + next;
            }
        }
    }
}

#pragma thumb off
