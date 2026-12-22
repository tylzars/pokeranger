#pragma once

#include "types.h"
#include "main/code_020020d4.h"

struct AnimCommand {
    /* 0x00 */ s16 mCode;
    /* 0x02 */ s16 mValue;
};

struct AnimList {
    /* 0x00 */ AnimCommand ***mLists;
    /* 0x04 */ u16 mCount;
};

struct Unk020021e8 {
    /* 0x00 */ AnimList *mUnk_00;
};

s32 func_020021e8(void *player, u32 source, s32 animIndex);
