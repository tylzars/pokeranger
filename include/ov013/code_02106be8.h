#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020878ac.h"

extern u8 data_ov013_02108168[];
extern u8 data_ov013_02108180[];
extern u8 *data_ov013_02107460[];

class UnkStruct_02106cf0 : public Unk02007048 {
public:
    UnkStruct_02106cf0(s32 a);
    virtual ~UnkStruct_02106cf0();
    void func_ov013_02106b00(s32 a);
    void func_ov013_02106bc0(s8 a);
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    void func_ov013_02106be8();
    void func_ov013_02106c2c();
    s32 func_ov013_02106a84(s32 a, s32 b);

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ Unk02007048B *mUnk_2b4[9];
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ u8 mUnk_2e8;
    /* 2e9 */ u8 mUnk_2e9;
    /* 2ea */ u8 mUnk_2ea;
};
