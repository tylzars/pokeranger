#pragma once

#include "types.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d38c.h"

struct Unk0201d4f8A {
    Unk0201d4f8A();
    ~Unk0201d4f8A();

    /* 0x00 */ BgHandleEntry mEntries[BG_HANDLE_ENTRY_COUNT];
};

extern BgHandleEntry *gBgHandleEntries;
