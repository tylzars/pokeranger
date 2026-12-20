#pragma once

#include "types.h"

struct Unk02007048B;
class UnkStruct_0210570c;

class UnkStruct_02105784 {
public:
    UnkStruct_02105784();
    ~UnkStruct_02105784();
    void func_ov013_02105618(s32 a);
    void func_ov013_021054e4(s32 a);
    void func_ov013_02105500(s32 a, s32 b);
    void func_ov013_02105664();
    void func_ov013_02105680();

    /* 00 */ void *mUnk_00;
    /* 04 */ Unk02007048B *mUnk_04[2];
    /* 0c */ UnkStruct_0210570c *mUnk_0c[2];
    /* 14 */ u8 mUnk_14[2];
    /* 16 */ u8 mUnk_16[2];
};
