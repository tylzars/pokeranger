#pragma once

#include "types.h"
#include "main/code_020b51f8.h"
#include "main/code_020b20b0.h"

struct Unk020b5504B {
    /* 00 */ u32 mUnk_00;
    /* 04 */ Unk020b5214B *mUnk_04;
    /* 08 */ Unk020b5504B *mUnk_08;
    /* 0c */ Unk020b5504B *mUnk_0c;
    /* 10 */ s32 mUnk_10;
};

class Unk020b5504 {
public:
    Unk020b5504();
    ~Unk020b5504();
    static void operator delete(void *a) {
        ::operator delete(a);
    }

    /* 0000 */ u32 mUnk_0000;
    /* 0004 */ u32 mUnk_0004;
    /* 0008 */ Unk020b5504B *mUnk_0008;
    /* 000c */ Unk020b5504B *mUnk_000c;
    /* 0010 */ Unk020b5504B *mUnk_0010;
    /* 0014 */ u8 pad_0014[0x2800];
    /* 2814 */ Unk020b5214 mUnk_2814;
    /* 2824 */ Unk020b51f8 mUnk_2824;
    /* 2830 */ u32 mUnk_2830;
    /* 2834 */ Unk020b51f8 mUnk_2834;
    /* 2840 */ u32 mUnk_2840;
};

void func_020b5504(Unk020b5504 *a);
void func_020b5530(Unk020b5504 *a);
void func_020b55d0(Unk020b5504 *a);
void func_020b5600(Unk020b5504 *a, u32 b, u32 c);

struct Unk020b5504B;

struct Unk020b567c {
    /* 0x0000 */ Unk020b5504B *mUnk_0000;
    /* 0x0004 */ Unk020b5504B *mUnk_0004;
    /* 0x0008 */ Unk020b5504B *mUnk_0008;
    /* 0x000c */ Unk020b5504B *mUnk_000c;
    /* 0x0010 */ u8 pad_0010[0x2804];
    /* 0x2814 */ Unk020b5214 mUnk_2814;
    /* 0x2824 */ Unk020b5214 mUnk_2824;
    /* 0x2834 */ Unk020b5214 mUnk_2834;
};

void func_020b567c(Unk020b567c *a, Unk020b5504B *b);

struct Unk020b5504B;

Unk020b5504B *func_020b56d0(Unk020b567c *a, u32 b);
Unk020b5504B *func_020b578c(Unk020b567c *a, u32 b);

struct Unk020b567c;
struct Unk020b5504B;

void func_020b5848(Unk020b567c *a, Unk020b5504B *b);

Unk020b5504B *func_020b589c(Unk020b567c *a, u32 b);
Unk020b5504B *func_020b5958(Unk020b567c *a, u32 b);
