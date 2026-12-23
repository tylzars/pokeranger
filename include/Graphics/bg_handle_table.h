#pragma once

#include "types.h"
#include "Graphics/bg_handle.h"
#include "Graphics/bg_handle_table_add_remove.h"

struct BgHandleTable {
    BgHandleTable();
    ~BgHandleTable();

    /* 0x00 */ BgHandleEntry mEntries[BG_HANDLE_ENTRY_COUNT];
};

extern BgHandleEntry *gBgHandleEntries;
