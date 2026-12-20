#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "code_020c7d94.h"
#include "code_020ce480.h"
#include "code_020cbea0.h"
#include "code_020cdee0.h"
#include "overlay_rom_loader.h"
#include "main/code_020b0be8.h"
#include "code_020cbe54.h"

struct Unk020b46fc {
    /* 00 */ u32 mUnk_00;
};

struct Unk020b4734 {
    /* 00 */ u32 mUnk_00;
};

struct Unk020b4780 {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ void (*mUnk_14)(s32 a, s8 *b, ...);
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u32 mUnk_28;
    /* 2c */ u32 mUnk_2c;
    /* 30 */ u64 mUnk_30;
};

extern Unk020b4734 *data_020f4fe8;
extern Unk020b4780 *data_020f4ff0;
extern s32 data_020f4ff4;

extern "C" {
s32 _u32_div_f(s32 a, s32 b);
u32 func_020cddc0(u32 a, s32 *b);
u32 func_020ce440(u32 *a);
void DC_FlushRange(const void *a, u32 b);
s32 _ll_udiv(u64 a, u64 b);
u64 func_020d8bb4(u64 a, u64 b);
}

u32 func_020b46fc(Unk020b46fc *a);
Unk020b4734 *func_020b4734(Unk020b4734 *a, u32 b, ...);
u32 func_020b4760(u32 a, u32 b);
s32 func_020b4780(Unk020b4780 *a);
u32 func_020b47e0(Unk020b4780 *a);
void func_020b4828(Unk020b4780 *a, u8 b, ...);
Unk020b4780 *func_020b4878(Unk020b4780 *a);
void func_020b48f4(s32 a, s8 *b, ...);
