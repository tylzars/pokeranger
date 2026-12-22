#pragma once

#include "types.h"
#include "main/code_020b60f8.h"

struct Unk02007048B;

struct Unk02006fb8 {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ Unk02007048B *mData;
    /* 0x34 */ u8 pad_34[0x8];
    /* 0x3c */ Unk020b60f8 mTexture;
};

Unk020b60f8 *func_02006fb8(Unk02006fb8 *billboard);
