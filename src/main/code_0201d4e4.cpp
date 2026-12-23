#include "main/code_0201d4e4.h"

#pragma thumb off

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
