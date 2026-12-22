#pragma once

#include "types.h"
#include "main/code_0206fd84.h"
// Entries of the table of BG handles.
#define BG_HANDLE_ENTRY_COUNT 32

// One slot of the BG handle table; on one BG the handle set up last has rank 0.
struct BgHandleEntry {
    /* 0x00 */ BgHandle *mHandle;
    /* 0x04 */ s32 mRank;
};

void RemoveBgHandle(BgHandleEntry *table, BgHandle *handle);
void AddBgHandle(BgHandleEntry *table, BgHandle *handle);
