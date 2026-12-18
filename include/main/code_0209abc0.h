#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk0209accc {
    /* 0x00 */ u8 mUnk_00;
    /* 0x01 */ u8 mUnk_01;
    /* 0x02 */ u8 mUnk_02;
    /* 0x03 */ u8 mUnk_03;
    /* 0x04 */ u8 mUnk_04;
    /* 0x05 */ u8 mUnk_05;
    /* 0x06 */ u8 mUnk_06;
    /* 0x07 */ u8 mUnk_07;
    /* 0x08 */ u8 mUnk_08;
    /* 0x09 */ u8 mUnk_09;
};

extern Unk0209accc data_020df1d8[];
extern Unk0209accc *data_020f4758;

UnkStruct_0209a610 *func_0209accc(u8 a);
UnkStruct_0209a610 *func_0209ac60(u8 a, s32 b, s32 c);
UnkStruct_0209a610 *func_0209ac38(u8 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_0209ac08(u8 a);
void func_0209abe0(u8 a);
s32 func_0209abc0(u8 a);
