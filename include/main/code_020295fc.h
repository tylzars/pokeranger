#pragma once

#include "types.h"
#include "main/code_020020d4.h"

struct Unk020295fcD {
    union {
        /* 00 */ s32 mUnk_00;
        struct {
            /* 00 */ u32 mUnk_00_0 : 5;
            /* 00 */ s32 mUnk_00_5 : 8;
        };
    };
};

struct Unk020295fcC {
    /* 00 */ Unk020295fcD *mUnk_00;
    /* 04 */ u8 pad_04;
    /* 05 */ u8 mUnk_05;
};

struct Unk020295fcB {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk020295fcC *mUnk_04;
};

struct Unk020295fcF {
    /* 00 */ void *mUnk_00;
    /* 04 */ u16 mUnk_04;
};

struct Unk020295fcE {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk020295fcF *mUnk_04;
    /* 08 */ Unk020295fcF *mUnk_08;
    /* 0c */ Unk020295fcF *mUnk_0c;
};

struct Unk020295fcG {
    /* 00 */ s32 mUnk_00;
};

struct Unk020295fcJ {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ s16 mUnk_08;
    /* 0a */ s16 mUnk_0a;
};

struct Unk020295fcL {
    /* 00 */ Unk020295fcJ *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
};

struct Unk020295fcM {
    /* 00 */ u32 *mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk020295fcI {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk020295fcL **mUnk_04;
    /* 08 */ Unk020295fcM **mUnk_08;
};

struct Unk020295fcP {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
};

struct Unk020295fcO {
    /* 00 */ Unk020295fcP *mUnk_00;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u8 pad_06[0x2];
};

struct Unk020295fcN {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk020295fcO **mUnk_04;
};

struct Unk020295fcH {
    /* 00 */ Unk020295fcG *mUnk_00;
};

struct Unk020295fc {
    Unk020295fc(u16 a);
    Unk020295fc(Unk020295fc &a);
    ~Unk020295fc();
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0c();
    virtual void vfunc_10();
    /* 0x04 */ s32 mUnk_04;
    /* 0x08 */ s32 mUnk_08;
    /* 0x0c */ u32 mUnk_0c;
    /* 0x10 */ u32 mUnk_10;
    /* 0x14 */ u32 mUnk_14;
    /* 0x18 */ u32 mUnk_18;
    /* 0x1c */ s32 mUnk_1c;
    /* 0x20 */ Unk020295fcH *mUnk_20;
    /* 0x24 */ Unk020295fcB *mUnk_24;
    /* 0x28 */ u16 mUnk_28;
    /* 0x2a */ signed char mUnk_2a;
    /* 0x2b */ signed char mUnk_2b;
    /* 0x2c */ signed char mUnk_2c;
    /* 0x2d */ u8 mUnk_2d;
    /* 0x2e */ u8 mUnk_2e;
    /* 0x2f */ u8 pad_2f;
    /* 0x30 */ s32 mUnk_30;
    /* 0x34 */ Unk020020d4 mUnk_34;
    /* 0x44 */ Unk020295fc *mUnk_44;
    /* 0x48 */ Unk020295fc *mUnk_48;
};

void func_02029eb4(Unk020295fc *a);
void func_020295fc(Unk020295fc *a);
