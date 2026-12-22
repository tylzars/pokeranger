#pragma once

#include "types.h"
#include "main/code_0205f778.h"
#include "main/code_0205f2c4.h"

struct Unk0205f738 {
    /* 000 */ u8 pad_000[0x42];
    /* 042 */ u8 mKiri3On;
    /* 043 */ u8 mKiriWhiteOn;
    /* 044 */ u8 mKiriBlackOn;
    /* 045 */ u8 mUnk_45;
    /* 046 */ u8 pad_046[0x2];
    /* 048 */ u8 mUnk_48;
    /* 049 */ u8 pad_049[0x7];
    /* 050 */ Unk0205f2c4B mKomorebi;
    /* 07c */ Unk0205f2c4C mKiri3;
    /* 0a8 */ Unk0205f2c4E mKiriWhite;
    /* 0e0 */ Unk0205f2c4D mKiriBlack;
    /* 118 */ PulseKiriView mPulseKiri;
};

void func_0205f738(Unk0205f738 *view, int shown, int frames);
void func_0205f7b0(Unk0205f738 *view, s32 level);
void func_0205f7bc(Unk0205f738 *view, s32 shown);
void func_0205f7d8(Unk0205f738 *view, s32 level);
void func_0205f7e0(Unk0205f738 *view, s32 shown);
void func_0205f7fc(Unk0205f738 *view, s32 offsetX, s32 offsetY);
void func_0205f804(Unk0205f738 *view, s32 level);
