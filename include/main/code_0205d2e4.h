#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020519cc.h"
#include "main/code_0205e7f4.h"
#include "main/code_0201c184.h"
#include "main/code_0205e7d4.h"

struct Unk0205e2d0A {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ s32 mUnk_0c;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ s32 mUnk_14;
    /* 18 */ Unk0201c184 mUnk_18;
    /* 24 */ Unk0201c184 mUnk_24;
};

Unk0205dbd4E *func_0205ded4(Unk0205dbd4E *a, s32 b);
Unk0205dbd4E *func_0205dc08(Unk0205dbd4E *a);
UnkStruct_0205dbd4 *func_0205e488(Unk02040018E *a, Unk020519ccB *b);
