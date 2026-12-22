#pragma once

#include "types.h"
#include "main/code_020b62ac.h"
#define TEXTURE_FORMAT_TWO_PART 5

struct Unk020b60f8B {
    /* 00 */ const void *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
};

struct Unk020b5504B;

struct Unk020b60f8 : Unk020b6494 {};

extern u32 GXi_DmaId;

void func_020b60f8(Unk020b6494 *handle, Unk020b5504B *ref, s32 format, const void *texels, u32 size,
                   Unk020b60f8B *pieces, s32 indexSize);
