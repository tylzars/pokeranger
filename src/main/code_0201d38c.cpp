#include "main/code_0201d38c.h"

#pragma thumb off

void AddBgHandle(BgHandleEntry *table, BgHandle *handle) {
    s32 maxRank;
    s32 i;

    maxRank = -1;
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle != NULL && handle->mUnk_06 == table[i].mHandle->mUnk_06) {
            if (table[i].mRank > maxRank) {
                maxRank = table[i].mRank;
            }
        }
    }
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle == NULL) {
            table[i].mHandle = handle;
            table[i].mRank = maxRank + 1;
            handle->mUnk_04 = TRUE;
            return;
        }
    }
}

void RemoveBgHandle(BgHandleEntry *table, BgHandle *handle) {
    s32 rank;
    s32 i;

    if ((handle->mUnk_04 != 0 ? handle->mUnk_05 : 0) != 0) {
        func_0201d5a8(*handle);
    }
    rank = -1;
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle == handle) {
            rank = table[i].mRank;
            table[i].mHandle = NULL;
            table[i].mRank = 0;
            handle->mUnk_04 = FALSE;
            break;
        }
    }
    if (rank == -1) {
        return;
    }
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle != NULL && handle->mUnk_06 == table[i].mHandle->mUnk_06) {
            if (table[i].mRank > rank) {
                table[i].mRank--;
            }
        }
    }
}
