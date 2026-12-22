#pragma once

#include "types.h"
#include "main/code_02007558.h"

Unk02007558 *func_020b6480(Unk02007558 *handle);

struct Unk020b5214B;
struct Unk020b5504B;

// Texture and palette VRAM held by one user.
struct Unk020b6494 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk020b5504B *mUnk_04;
    /* 0x08 */ Unk020b5504B *mUnk_08;
};

void func_020b6494(Unk020b6494 *handle);
u32 RemoveVramRefUse(Unk020b5504B *ref);
u32 func_020b64cc(Unk020b5504B *ref);
void InitVramRef(Unk020b5504B *ref, Unk020b5214B *block);

struct Unk020b62ac : Unk020b6494 {};

u32 func_020b62ac(Unk020b62ac *handle, u32 textureSize, u32 paletteSize);

struct Unk020b63a0 : Unk020b6494 {};

struct Unk020b63a0C : Unk020b63a0 {
    Unk020b63a0C();
    ~Unk020b63a0C();
};

u32 func_020b63a0(Unk020b63a0 *handle);
u32 func_020b63b8(Unk020b63a0 *handle);

void func_020b63d0(Unk020b6494 *handle);

void func_020b641c(Unk020b6494 *handle);
