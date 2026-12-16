#pragma once

#include "types.h"
#include "main/code_02003260.h"
#include "main/code_020519cc.h"
#include "main/code_02049e1c.h"

struct Unk020479acA {
    /* 000 */ s32 mUnk_000;
    /* 004 */ u8 pad_004[0x4];
    /* 008 */ s32 mUnk_008;
    /* 00c */ u8 mUnk_00c;
    /* 00d */ u8 mUnk_00d;
    /* 00e */ u8 pad_00e;
    /* 00f */ u8 mUnk_00f;
    /* 010 */ u8 pad_010[0x4];
    /* 014 */ s16 mUnk_014;
    /* 016 */ u8 pad_016[0x2];
    /* 018 */ s32 mUnk_018;
    /* 01c */ s32 mUnk_01c;
    /* 020 */ u8 mUnk_020;
    /* 021 */ u8 mUnk_021;
    /* 022 */ u8 mUnk_022;
    /* 023 */ u8 mUnk_023;
    /* 024 */ u8 mUnk_024;
    /* 025 */ u8 mUnk_025;
    /* 026 */ u8 mUnk_026;
    /* 027 */ u8 mUnk_027;
    /* 028 */ u8 mUnk_028;
    /* 029 */ u8 mUnk_029;
    /* 02a */ u8 mUnk_02a;
    /* 02b */ u8 mUnk_02b;
    /* 02c */ u8 mUnk_02c;
    /* 02d */ u8 mUnk_02d;
    /* 02e */ s16 mUnk_02e;
    /* 030 */ s16 mUnk_030;
    /* 032 */ u8 pad_032[0x202];
};

Unk020479acA func_020479ac(s16 a, UnkStruct_020519cc *b, Vec3 *c);
void func_02047960(Unk02003260F *a);
s32 func_0204790c(Unk02003260F *a, s32 b, s32 c);
void func_02047900(Unk02003260F *a, u8 *b);
Unk02003260C *func_02047814(Unk02003260F *a, Unk0204efa8A *b, Unk020519ccB *c);
Unk02003260C *func_0204774c(Unk02003260F *a, Unk0204efa8A *b);
void func_020476d4(Unk02003260F *a, Unk02003260C *b);
s32 func_0204769c(Unk02003260F *a, s32 b, UnkStruct_020519cc *c);
