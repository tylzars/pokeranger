#pragma once

#include "types.h"
#include "Save/save_file_mgr_and_key_masks.h"

#pragma push
#pragma thumb off

struct InitializeParams {
    /* 00 */ s32 mExtraHeapCount;
    /* 04 */ s32 mGxDmaNo;
    /* 08 */ s32 mFsDmaNo;
    /* 0c */ u8 mLoadsFileTable;
};

extern "C" s32 GetAllocSize(s32 arenaId, u32 *ptr);

void main();

s32 GetCommonDataWord();

#pragma pop
