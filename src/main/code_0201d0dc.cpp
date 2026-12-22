#include "main/code_0201d0dc.h"

#pragma thumb off

void ActivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle) {
    s32 rank;
    s32 i;
    s32 j;
    s32 k;
    s32 index;

    if ((handle->mUnk_04 != 0 ? handle->mUnk_05 : 0) != 0) {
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
        if (table[j].mHandle != NULL && handle->mUnk_06 == table[j].mHandle->mUnk_06 &&
            table[j].mHandle->mUnk_05 != 0) {
            table[j].mHandle->vfunc_3();
            table[j].mHandle->mUnk_05 = FALSE;
            break;
        }
    }
    for (k = 0; k < BG_HANDLE_ENTRY_COUNT; k++) {
        if (table[k].mHandle != NULL && handle->mUnk_06 == table[k].mHandle->mUnk_06) {
            if (table[k].mRank < rank) {
                table[k].mRank++;
            }
        }
    }
    for (index = 0; index < BG_HANDLE_ENTRY_COUNT; index++) {
        if (table[index].mHandle == handle) {
            table[index].mHandle->vfunc_2();
            table[index].mHandle->mUnk_05 = TRUE;
            table[index].mRank = 0;
            break;
        }
    }
}

void DeactivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle) {
    s32 best;
    s32 i;
    s32 j;
    s32 k;
    u32 rank;

    if (handle->mUnk_04 == 0) {
        return;
    }
    if ((handle->mUnk_04 != 0 ? handle->mUnk_05 : 0) == 0) {
        return;
    }
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        if (table[i].mHandle == handle) {
            table[i].mHandle->vfunc_3();
            table[i].mHandle->mUnk_05 = FALSE;
            break;
        }
    }
    best = -1;
    for (j = 0; j < BG_HANDLE_ENTRY_COUNT; j++) {
        BgHandle *other = table[j].mHandle;
        if (other != handle && other != NULL && handle->mUnk_06 == other->mUnk_06) {
            if (best == -1 || other->mUnk_08 > table[best].mHandle->mUnk_08 ||
                (other->mUnk_08 == table[best].mHandle->mUnk_08 && table[j].mRank < table[best].mRank)) {
                best = j;
            }
        }
    }
    if (best == -1) {
        return;
    }
    rank = table[best].mRank;
    table[best].mHandle->vfunc_2();
    table[best].mHandle->mUnk_05 = TRUE;
    table[best].mRank = 0;
    for (k = 0; k < BG_HANDLE_ENTRY_COUNT; k++) {
        if (k != best && table[k].mHandle != NULL) {
            if (table[k].mRank < rank) {
                table[k].mRank++;
            }
        }
    }
}

void BgHandle::vfunc_3() {}

void BgHandle::vfunc_2() {}
