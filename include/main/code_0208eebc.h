#pragma once

#include "types.h"

struct UnkStruct_0208802cD;

struct Unk0208e938C {
    /* 00 */ u32 mUnk_00;
};

struct Unk0208e938D {
    /* 00 */ Unk0208e938C *mUnk_00;
};

struct Unk0208e938B {
    /* 00 */ u8 pad_00[4];
    /* 04 */ Unk0208e938D *mUnk_04;
};

class UnkStruct_0208eebc {
public:
    UnkStruct_0208eebc(u16 a, s32 b);
    ~UnkStruct_0208eebc();

    /* 00 */ u16 mUnk_00[0x10];
    /* 20 */ u16 mUnk_20[0x10];
    /* 40 */ Unk0208e938B *mUnk_40;
    /* 44 */ Unk0208e938B *mUnk_44;
    /* 48 */ UnkStruct_0208802cD *mUnk_48[9];
    /* 6c */ s32 mUnk_6c;
};
