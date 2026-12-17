#pragma once

#include "types.h"
#include "main/code_02058450.h"

class Unk02040018E;

struct Unk0204fc00B {
    /* 00 */ Unk0204fc00B *mUnk_00;
    /* 04 */ Unk0204fc00B *mUnk_04;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ Unk02058450D *mUnk_0c;
    /* 10 */ u16 mUnk_10;
    /* 12 */ u8 pad_12[2];
};

Unk0204fc00B *func_0204fc00(Unk02040018E *a, int b);
