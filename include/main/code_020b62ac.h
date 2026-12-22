#pragma once

#include "types.h"
#include "main/code_02007558.h"

Unk02007558 *func_020b6480(Unk02007558 *a);

struct Unk020b5214B;
struct Unk020b5504B;

struct Unk020b6494 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ Unk020b5504B *mUnk_04;
    /* 0x08 */ Unk020b5504B *mUnk_08;
};

void func_020b6494(Unk020b6494 *a);
u32 func_020b64b4(Unk020b5504B *a);
u32 func_020b64cc(Unk020b5504B *a);
void func_020b64ec(Unk020b5504B *a, Unk020b5214B *b);

struct Unk020b62ac : Unk020b6494 {};

u32 func_020b62ac(Unk020b62ac *a, u32 b, u32 c);

struct Unk020b63a0 : Unk020b6494 {};

struct Unk020b63a0C : Unk020b63a0 {
    Unk020b63a0C();
    ~Unk020b63a0C();
};

u32 func_020b63a0(Unk020b63a0 *a);
u32 func_020b63b8(Unk020b63a0 *a);

void func_020b63d0(Unk020b6494 *a);

void func_020b641c(Unk020b6494 *a);
