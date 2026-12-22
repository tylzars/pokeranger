#pragma once

#include "types.h"
#include "file_archive_access_7.h"

struct Unk020b45b8 {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ u32 mUnk_44_0 : 1;
};

extern char data_020f1134[];
extern char data_020f113c[];
extern char data_020f1144[];

u32 func_020b45b8(FSFile *a, const char *b, ...);
