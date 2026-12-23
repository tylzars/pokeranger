#pragma once

#include "types.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d38c.h"

struct BgHandleTable {
    BgHandleTable();
    ~BgHandleTable();

    /* 0x00 */ BgHandleEntry mEntries[BG_HANDLE_ENTRY_COUNT];
};

extern BgHandleEntry *gBgHandleEntries;
