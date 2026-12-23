#include "main/code_0201d0dc.h"

#pragma thumb off

void ActivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle) {
    s32 rank;
    s32 i;
    s32 j;
    s32 k;
    s32 index;

    if ((handle->mIsRegistered != 0 ? handle->mIsSetUp : 0) != 0) {
        return;
    }
    rank = -1;
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle == handle) {
            rank = table[i].mRank;
            break;
        }
    }
    for (j = 0; j < BG_HANDLE_ENTRY_COUNT; j++) {
        if (table[j].mHandle != NULL && handle->mBg == table[j].mHandle->mBg && table[j].mHandle->mIsSetUp != 0) {
            table[j].mHandle->ReleaseBg();
            table[j].mHandle->mIsSetUp = FALSE;
            break;
        }
    }
    for (k = 0; k < BG_HANDLE_ENTRY_COUNT; k++) {
        if (table[k].mHandle != NULL && handle->mBg == table[k].mHandle->mBg) {
            if (table[k].mRank < rank) {
                table[k].mRank++;
            }
        }
    }
    for (index = 0; index < BG_HANDLE_ENTRY_COUNT; index++) {
        if (table[index].mHandle == handle) {
            table[index].mHandle->SetupHandleBg();
            table[index].mHandle->mIsSetUp = TRUE;
            table[index].mRank = 0;
            break;
        }
    }
}

// Takes a BG away from the handle and gives it to the best other handle waiting for the same one.
void DeactivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle) {
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    u32 rank;

    if (handle->mIsRegistered == 0) {
        return;
    }
    if ((handle->mIsRegistered != 0 ? handle->mIsSetUp : 0) == 0) {
        return;
    }
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle == handle) {
            table[i].mHandle->ReleaseBg();
            table[i].mHandle->mIsSetUp = FALSE;
            break;
        }
    }
    // The highest priority wins; between equals, the one with the lowest rank.
    best = -1;
    for (j = 0; j < BG_HANDLE_ENTRY_COUNT; j++) {
        BgHandle *other = table[j].mHandle;
        if (other != handle && other != NULL && handle->mBg == other->mBg) {
            if (best == -1 || other->mPriority > table[best].mHandle->mPriority ||
                (other->mPriority == table[best].mHandle->mPriority && table[j].mRank < table[best].mRank)) {
                best = j;
            }
        }
    }
    if (best == -1) {
        return;
    }
    rank = table[best].mRank;
    table[best].mHandle->SetupHandleBg();
    table[best].mHandle->mIsSetUp = TRUE;
    table[best].mRank = 0;
    for (k = 0; k < BG_HANDLE_ENTRY_COUNT; k++) {
        if (k != best && table[k].mHandle != NULL) {
            if (table[k].mRank < rank) {
                table[k].mRank++;
            }
        }
    }
}

void BgHandle::ReleaseBg() {}

void BgHandle::SetupHandleBg() {}
