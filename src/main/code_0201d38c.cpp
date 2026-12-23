#include "main/code_0201d38c.h"

#pragma thumb off

void AddBgHandle(BgHandleEntry *table, BgHandle *handle) {
    s32 maxRank;
    s32 i;

    maxRank = -1;
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle != NULL && handle->mBg == table[i].mHandle->mBg) {
            if (table[i].mRank > maxRank) {
                maxRank = table[i].mRank;
            }
        }
    }
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle == NULL) {
            table[i].mHandle = handle;
            table[i].mRank = maxRank + 1;
            handle->mIsRegistered = TRUE;
            return;
        }
    }
}

void RemoveBgHandle(BgHandleEntry *table, BgHandle *handle) {
    s32 rank;
    s32 i;

    if ((handle->mIsRegistered != 0 ? handle->mIsSetUp : 0) != 0) {
        DeactivateBgHandle(*handle);
    }
    rank = -1;
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle == handle) {
            rank = table[i].mRank;
            table[i].mHandle = NULL;
            table[i].mRank = 0;
            handle->mIsRegistered = FALSE;
            break;
        }
    }
    if (rank == -1) {
        return;
    }
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle != NULL && handle->mBg == table[i].mHandle->mBg) {
            if (table[i].mRank > rank) {
                table[i].mRank--;
            }
        }
    }
}
