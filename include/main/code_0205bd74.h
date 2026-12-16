#pragma once

#include "types.h"
#include "main/unk_types.h"

struct Unk0205b6a0A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u8 mUnk_02;
    /* 03 */ u8 pad_03;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
    /* 0a */ u16 mUnk_0a;
};

struct Unk0205c1fcB {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 pad_0d[0x3];
};

struct Unk0205c1fcC {
    /* 00 */ s32 mUnk_00;
    /* 04 */ u8 pad_04[0xc];
};

struct Unk0205ceb0A {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
};

struct Unk0205d34cC {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ u16 mUnk_04;
    /* 06 */ u16 mUnk_06;
    /* 08 */ u16 mUnk_08;
};

extern Vec3 data_020ddb40;
extern Unk0205c1fcB data_020ddb4c[];
extern Unk0205c1fcC data_020ddb54[];
extern Unk0205b6a0A data_020ddb5c[];
extern Unk0205d34cC data_020ddb98[];
extern Unk0205ceb0A data_020ddb28[];
extern Unk0205ceb0A data_020ddb30[];
extern Unk0205ceb0A data_020ddb38[];

UnkStruct_020346f0 *func_0205bea8(Unk02040018E *a, Vec3 *b);
UnkStruct_020346f0 *func_0205bfa4(Unk02040018E *a, Vec3 *b);
s32 func_0205d0d4(Vec3 *a, Unk0205d0d4A *b, s32 c, Vec3 *d);
