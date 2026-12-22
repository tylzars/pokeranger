#include "main/code_020b4f84.h"

#pragma thumb on

#pragma optimization_level 0
void func_020b5124(Unk020b4f84 *dataFile) {
    dataFile->mUnk_20 = NULL;
    dataFile->mUnk_24 = NULL;
    dataFile->mUnk_28 = NULL;
    dataFile->mUnk_2c = 0;
    dataFile->mUnk_30 = NULL;
    dataFile->mUnk_34 = NULL;
    dataFile->mUnk_38 = NULL;
}

// Turns stored offsets into pointers and zeroes every link of the listed chains.
void RelocateDataFile(Unk020b4f84 *dataFile) {
    u32 index;
    u32 slot;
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
    for (index = 0; index < dataFile->mUnk_08; index++) {
        slot = (u32) (dataFile->mUnk_24 + dataFile->mUnk_30[index]);
        if ((slot & 3) != 0) {
            source = (u8 *) slot;
            dest = (u8 *) &word;
            for (byteIndex = 0; byteIndex < 4; byteIndex++) {
                dest[byteIndex] = source[byteIndex];
            }
            word = word + (u32) dataFile->mUnk_24;
            for (storeIndex = 0; storeIndex < 4; storeIndex++) {
                source[storeIndex] = dest[storeIndex];
            }
        } else {
            *(u32 *) slot += (u32) dataFile->mUnk_24;
        }
    }
    for (chain = 0; chain < dataFile->mUnk_10; chain++) {
        link = dataFile->mUnk_24 + dataFile->mUnk_38[chain].mOffset;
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
                if (next == (u32) -1) {
                    break;
                }
                link = dataFile->mUnk_24 + next;
            } else {
                next = *(u32 *) link;
                *(u32 *) link = 0;
                if (next == (u32) -1) {
                    break;
                }
                link = dataFile->mUnk_24 + next;
            }
        }
    }
}

#pragma thumb off
