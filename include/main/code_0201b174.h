#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_020b4f84.h"
#include "file_command_handlers.h"

struct Unk0201b174B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24;
    /* 28 */ u32 mUnk_28;
    /* 2c */ u32 mUnk_2c[4][3];
};

struct Unk0201b174C {
    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u8 pad_12[0x2];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u8 pad_18[0x4];
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20[4][3];
};

struct Unk0201b174D {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20[4][3];
};

struct Unk0201b174E {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u16 mUnk_0e;
    /* 10 */ s16 mUnk_10;
    /* 12 */ u16 mUnk_12;
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u32 mUnk_1c;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24[4][3];
};

struct Unk0201b174 {
    /* 000 */ s16 mUnk_000;
    /* 002 */ s16 mUnk_002;
    /* 004 */ u32 mUnk_004[32];
    /* 084 */ u32 mUnk_084[32];
    /* 104 */ u8 *mUnk_104;
    /* 108 */ u8 *mUnk_108;
    /* 10c */ u8 *mUnk_10c;
    /* 110 */ u8 *mUnk_110;
    /* 114 */ u8 *mUnk_114;
    /* 118 */ u8 *mUnk_118;
    /* 11c */ u8 *mUnk_11c;
    /* 120 */ u8 *mUnk_120;
    /* 124 */ u8 *mUnk_124;
    /* 128 */ u16 mUnk_128;
    /* 12a */ u16 mUnk_12a;
    /* 12c */ u16 mUnk_12c;
    /* 12e */ u16 mUnk_12e;
    /* 130 */ u16 mUnk_130;
    /* 132 */ u16 mUnk_132;
    /* 134 */ u8 **mUnk_134;
    /* 138 */ u32 *mUnk_138;
    /* 13c */ Unk0201b174B *mUnk_13c;
    /* 140 */ u8 *mUnk_140;
    /* 144 */ u8 *mUnk_144;
    /* 148 */ s32 mUnk_148;
    /* 14c */ u8 *mUnk_14c;
    /* 150 */ u8 *mUnk_150;
    /* 154 */ u8 *mUnk_154;
    /* 158 */ u32 mUnk_158;
    /* 15c */ u32 mUnk_15c;
    /* 160 */ u32 mUnk_160;
    /* 164 */ u8 mUnk_164[1];
    /* 165 */ u8 mUnk_165[0x3f];
    /* 1a4 */ u8 mUnk_1a4[1];
    /* 1a5 */ u8 mUnk_1a5[0x3f];
    /* 1e4 */ u8 mUnk_1e4[1];
};

extern u8 data_020e5250[];
extern u8 data_020e525c[];
extern u8 data_020e5268[];
extern u8 data_020e5274[];
extern u8 data_020e5284[];
extern u8 data_020e528c[];
extern u8 data_020e5298[];
extern u8 data_020e52a4[];
extern u8 data_020e52b4[];
extern u8 data_020e52c4[];
extern u8 data_020e52d4[];
extern u8 data_020e52e4[];
extern u8 data_020e52f0[];
extern u8 data_020e52fc[];
extern u8 data_020e5304[];

s32 func_0201b174(Unk0201b174 *a);
