#pragma once

#include "types.h"

struct Unk020b2bfc;
class UnkStruct_02106cf0;

class UnkStruct_02106a30 {
public:
    UnkStruct_02106a30();
    ~UnkStruct_02106a30();
    void func_ov013_02106840(s32 a);
    s32 func_ov013_02106228(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
    void func_ov013_02106340(s32 a, s32 b);
    void func_ov013_0210685c();
    void func_ov013_02106878(s32 a, s32 b);

    /* 00 */ Unk020b2bfc *mUnk_00;
    /* 04 */ UnkStruct_02106cf0 *mUnk_04[2];
    /* 0c */ u8 mUnk_0c[2];
    /* 0e */ u8 mUnk_0e[2];
};
