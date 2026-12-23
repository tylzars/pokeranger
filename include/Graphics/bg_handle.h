#pragma once

#include "types.h"
#include "Menu/menu_screens.h"

// Entries of the table of BG handles.
#define BG_HANDLE_ENTRY_COUNT 32

// One slot of the BG handle table; on one BG the handle set up last has rank 0.
struct BgHandleEntry {
    /* 0x00 */ BgHandle *mHandle;
    /* 0x04 */ s32 mRank;
};

void RemoveBgHandle(BgHandleEntry *table, BgHandle *handle);
void AddBgHandle(BgHandleEntry *table, BgHandle *handle);

// On release the handle of the same BG with the highest priority, then lowest rank, takes over.
void DeactivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle);
void ActivateBgHandleInTable(BgHandleEntry *table, BgHandle *handle);

struct BgHandleTable {
    BgHandleTable();
    ~BgHandleTable();

    /* 0x00 */ BgHandleEntry mEntries[BG_HANDLE_ENTRY_COUNT];
};

extern BgHandleEntry *gBgHandleEntries;

class BgHandle;

void SetBgHandleRegistered(BgHandle *handle, BOOL registered);

void ActivateBgHandle(BgHandle &handle);
void SetBgHandleBg(BgHandle &handle, s32 bgNumber);

void ResetBgHandle(BgHandle *handle);

void DeactivateBgHandle(BgHandle &handle);
