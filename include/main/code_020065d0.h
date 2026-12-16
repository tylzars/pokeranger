#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02003260.h"
#include "main/code_02007bc4.h"

struct Unk020065d0C {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
};

struct Unk020065d0B {
    /* 00 */ u8 mUnk_00;
    /* 01 */ u8 mUnk_01;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 mUnk_03;
    /* 04 */ u8 mUnk_04;
};

struct Unk020065d0A {
    /* 00 */ Unk020065d0C *mUnk_00;
    /* 04 */ Unk020065d0B *mUnk_04;
};

void func_02006c08(UnkStruct_0200568c *a);
