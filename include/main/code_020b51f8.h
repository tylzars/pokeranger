#pragma once

#include "types.h"

struct Unk020b51f8B {
    /* 0x00 */ u8 pad_00[0xc];
    /* 0x0c */ Unk020b51f8B *mUnk_0c;
};

struct Unk020b51f8 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ Unk020b51f8B *mUnk_08;
};

void func_020b51f8(Unk020b51f8 *a);

struct Unk020b5214;

struct Unk020b5214B {
    Unk020b5214B() {}
    static void *operator new(unsigned long a, void *b) {
        return b;
    }
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ Unk020b5214B *mUnk_08;
    /* 0x0c */ Unk020b5214B *mUnk_0c;
    /* 0x10 */ Unk020b5214 *mUnk_10;
};

struct Unk020b5214 {
    /* 0x00 */ u32 mUnk_00;
    /* 0x04 */ u32 mUnk_04;
    /* 0x08 */ Unk020b5214B *mUnk_08;
    /* 0x0c */ Unk020b5214B *mUnk_0c;
};

Unk020b5214B *func_020b5214(Unk020b5214 *a, Unk020b5214B *b, u32 c, u32 d);
Unk020b5214B *func_020b5354(Unk020b5214 *a, Unk020b5214B *b, u32 c, u32 d);

Unk020b5214B *func_020b54bc(Unk020b5214B *a);
