#include "Graphics/bg_handle.h"
#include "Graphics/bg_handle_construct.h"
#include "Sprite/obj_base.h"
#include "Graphics/bg_handle_reset.h"
#include "Graphics/bg_handle_set_registered.h"
#include "Graphics/bg_handle_set_and_activate.h"
#include "Memory/new_and_block_alloc.h"
#include "Graphics/bg_handle_table.h"
#include "Graphics/bg_handle_deactivate.h"
#include "Graphics/bg_handle_table_add_remove.h"

// A class of this file whose code is not in the game: only the type records of its bases and its copies of Obj's inline
// functions are left. Its name and its constructor's body are not known.
class UnusedObj : public ObjBase {
public:
    UnusedObj();
};

UnusedObj::UnusedObj() : ObjBase(0, 0) {}

#pragma thumb off

BgHandle::BgHandle() {
    mIsRegistered = FALSE;
    mIsSetUp = FALSE;
    mBg = -1;
    mPriority = 0x1000;
}

void ResetBgHandle(BgHandle *handle) {
    SetBgHandleRegistered(handle, FALSE);
    handle->mBg = -1;
    handle->mPriority = 0x1000;
}

BgHandle::~BgHandle() {
    ResetBgHandle(this);
}

void SetBgHandleBg(BgHandle &handle, s32 bgNumber) {
    SetBgHandleRegistered(&handle, FALSE);
    handle.mBg = bgNumber;
    SetBgHandleRegistered(&handle, TRUE);
}

void ActivateBgHandle(BgHandle &handle) {
    ActivateBgHandleInTable(gBgHandleEntries, &handle);
}

void DeactivateBgHandle(BgHandle &handle) {
    DeactivateBgHandleInTable(gBgHandleEntries, &handle);
}

void SetBgHandleRegistered(BgHandle *handle, BOOL registered) {
    if (registered) {
        if (handle->mIsRegistered == 0) {
            AddBgHandle(gBgHandleEntries, handle);
        }
        handle->mIsRegistered = TRUE;
    } else {
        if (handle->mIsRegistered != 0) {
            if (handle->mIsRegistered != 0 ? handle->mIsSetUp : 0) {
                DeactivateBgHandle(*handle);
            }
            RemoveBgHandle(gBgHandleEntries, handle);
        }
        handle->mIsRegistered = FALSE;
    }
}

BgHandleEntry *gBgHandleEntries;

BgHandleTable::BgHandleTable() {
    s32 i;
    gBgHandleEntries = mEntries;
    for (i = 0; i < BG_HANDLE_ENTRY_COUNT; i++) {
        mEntries[i].mHandle = NULL;
        mEntries[i].mRank = 0;
    }
}

BgHandleTable::~BgHandleTable() {
    gBgHandleEntries = NULL;
}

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

#pragma thumb on
