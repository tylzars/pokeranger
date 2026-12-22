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

class UnkStruct_02106cf0;

void func_ov013_02106b24(UnkStruct_02106cf0 *a, s32 b, s32 c, s32 d);

#include "main/code_02007048.h"
#include "main/code_020878ac.h"

extern char data_ov013_02108168[];
extern char data_ov013_02108180[];
extern char *data_ov013_02107460[];

class UnkStruct_02106cf0 : public Billboard {
public:
    UnkStruct_02106cf0(s32 a);
    virtual ~UnkStruct_02106cf0();
    void func_ov013_02106b00(s32 a);
    void func_ov013_02106bc0(s8 a);
    static void *operator new(unsigned long a) {
        return ::operator new(a);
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
