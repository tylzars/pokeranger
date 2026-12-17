#pragma once

#include "types.h"
#include "main/code_02063384.h"

struct Unk02063534C {
    /* 00 */ u8 pad_00[4];
    /* 04 */ u16 mUnk_04;
};

struct Unk02063534B {
    /* 00 */ u8 pad_00[0xc];
    /* 0c */ Unk02063534C *mUnk_0c;
};

extern u8 data_020e7dc8[];
extern u8 data_020e7dd8[];
extern u8 data_020e7de8[];
extern u8 data_020e7df8[];
extern u8 data_020e3fa8[];
extern u8 data_020e401c[];
extern u8 data_020e7e2c[];

void func_02063534(Unk02063384 *a);
Unk02063384 *func_020636ac(Unk02063384 *a);
Unk02063384 *func_0206371c(Unk02063384 *a);
Unk02063384 *func_020638e0(Unk02063384 *a);
