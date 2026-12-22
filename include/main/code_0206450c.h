#pragma once

#include "types.h"
#include "main/code_020646a0.h"
#include "main/code_020b4f84.h"
#include "main/code_020b20b0.h"
#define DATA_FILE_KEEP_BITS 3
#define DATA_FILE_DELETE_ON_RELEASE 4
#include "main/code_02064648.h"

struct Unk0206450c {
    /* 0x00 */ Unk0206450c *mUnk_00;
    /* 0x04 */ Unk0206450c *mUnk_04;
    /* 0x08 */ Unk020b4f84 mUnk_08;
    /* 0x44 */ void *mUnk_44;
    /* 0x48 */ const char *mUnk_48;
    /* 0x4c */ u32 mUnk_4c;
    /* 0x50 */ u16 mUnk_50;
    /* 0x52 */ u16 mUnk_52;
};

struct Unk0206450cB {
    Unk0206450cB() {
        mUnk_00 = NULL;
    }
    /* 0x00 */ Unk0206450c *mUnk_00;
};

void ReleaseCachedDataFile(UnkStruct_02064648 *cache, Unk0206450c *node);
