#pragma once

#include "types.h"
#include "Message/message_text_reader.h"

struct ItemTable;

extern ItemTable *gItemTable;

typedef struct ItemFlagEntry {
    /* 00 */ u8 pad_00[0x4];
    /* 04 */ u16 mStartValue;
    /* 06 */ u8 pad_06[0x2];
} ItemFlagEntry;
