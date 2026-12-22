#pragma once

#include "types.h"

struct Obj;
class TouchShadowObj;

extern char data_020eb1d8[];
extern char data_020eb1f0[];
extern char data_020eb200[];
extern char data_020eb218[];
extern char data_020eb230[];
extern char data_020eb248[];
extern char data_020eb25c[];
extern u32 data_020e88e4[];

struct Unk0207e554D {
    /* 00 */ void *mUnk_00;
    /* 04 */ u8 pad_04[0x64];
    /* 68 */ signed char mUnk_68;
    /* 69 */ u8 pad_69[0x4];
    /* 6d */ u8 mUnk_6d;
    /* 6e */ u8 pad_6e[0x2];
    /* 70 */ Obj *mUnk_70;
    /* 74 */ u8 pad_74[0xb];
    /* 7f */ u8 mUnk_7f;
    /* 80 */ u8 mUnk_80;
    /* 81 */ u8 pad_81[0x3];
    /* 84 */ TouchShadowObj *mUnk_84;
};
