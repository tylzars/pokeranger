#pragma once

#include "types.h"
#include "decompression_context_and_init.h"
#include "sound_archive_load.h"

struct Unk020b4554 {
    /* 00 */ u32 mUnk_00[0x11];
};

extern "C" {
void DC_FlushRange(const void *a, u32 b);
s32 MI_ReadUncompLZ8(MIUncompContextLZ *a, void *b, s32 c);
}

s32 func_020b44a0(FSFile *a, void *b, s32 c, ...);
u32 func_020b4554(FSFile *a);

extern s32 data_020f4fec;
