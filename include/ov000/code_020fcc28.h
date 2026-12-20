#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "ov000/unk_types.h"

struct Unk020fcc28C {
    /* 00 */ void *mUnk_00;
    /* 04 */ Unk02101820B mUnk_04[21];
};

class UnkStruct_020fcc28D {
public:
    virtual ~UnkStruct_020fcc28D();
    virtual void func_v2(s32 a);
};

struct Unk020fcc28 {
    /* 00 */ Unk020fdb7cB *mUnk_00;
    /* 04 */ Unk020fcc28C *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ u32 mUnk_14;
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 1d */ u8 pad_1d[0x3];
    /* 20 */ UnkStruct_020fcc28D mUnk_20;
};

void func_ov000_020fcc28(Unk020fcc28 *a);
