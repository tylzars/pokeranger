#pragma once

#include "types.h"

struct Unk02006dbc;

class UnkStruct_020346f0;
struct Unk02007048;

struct Unk02044bd4D {
    /* 00 */ u8 pad_00[4];
    /* 04 */ s32 mUnk_04;
    /* 08 */ u8 pad_08[4];
};

struct Unk02044bd4E {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02044bd4B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 pad_02[6];
    /* 08 */ Unk02044bd4D *mUnk_08;
    /* 0c */ Unk02044bd4E *mUnk_0c;
};

struct Unk02044bd4C {
    /* 00 */ Unk02007048 *mUnk_00;
    /* 04 */ u8 pad_04[0x24];
};

struct Unk02044bd4 {
    /* 00 */ Unk02044bd4B *mUnk_00;
    /* 04 */ UnkStruct_020346f0 *mUnk_04;
    /* 08 */ struct Unk02006dbc *mUnk_08[22];
    /* 60 */ s32 mUnk_60;
    /* 64 */ u8 mUnk_64;
    /* 65 */ u8 mUnk_65;
    /* 66 */ u8 pad_66[0x1];
    /* 67 */ u8 mUnk_67;
    /* 68 */ s32 mUnk_68;
    /* 6c */ s32 mUnk_6c[10];
    /* 94 */ Vec3 mUnk_94[32];
    /* 214 */ Unk02044bd4C mUnk_214[1];
};

Vec3 *func_02044bd4(Unk02044bd4 *a);
Vec3 *func_02044bf0(Unk02044bd4 *a, u32 b);
void func_02044c10(Unk02044bd4 *a, Vec3 *b);
void func_02044c54(Unk02044bd4 *a, Vec3 *b);
void func_02044c94(Unk02044bd4 *a, Vec3 *b);
