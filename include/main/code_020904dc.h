#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02048acc.h"
#include "main/code_02090a0c.h"
#include "main/code_020b60f8.h"
#include "main/code_020b63a0.h"

struct Unk02090798E {
    /* 0x00 */ u8 pad_00[2];
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u8 pad_04[2];
    /* 0x06 */ u16 mUnk_06;
    /* 0x08 */ s16 mUnk_08;
    /* 0x0a */ s16 mUnk_0a;
};

struct Unk02090798D {
    /* 0x00 */ Unk02090798E *mUnk_00;
};

struct Unk02090798C {
    /* 0x00 */ Unk02090798D *mUnk_00;
};

struct Unk02090798F {
    /* 0x00 */ Unk020b60f8B *mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk02090798G {
    /* 0x00 */ s32 mUnk_00;
    /* 0x04 */ u16 mUnk_04;
};

struct Unk02090798 {
    /* 0x00 */ u8 pad_00[4];
    /* 0x04 */ Unk02090798C *mUnk_04;
    /* 0x08 */ Unk02090798F *mUnk_08;
    /* 0x0c */ Unk02090798G *mUnk_0c;
};

void func_020904dc(Unk020f4730 *a);
void func_0209053c(Unk020f4730 *a);
void func_02090798(Unk020f4730 *a, Unk02090798 *b, s32 c);
void func_020908d0(Unk020f4730 *a);
Unk02090a0c *func_020909fc(Unk02090a0c *a);

extern u8 data_020eb87c[];
extern u8 data_020eb88c[];
extern u8 data_020eb89c[];
extern u8 data_020eb8ac[];
