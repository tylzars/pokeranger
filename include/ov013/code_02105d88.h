#pragma once

#include "types.h"

#include "main/code_02007048.h"

extern char data_ov013_02108130[];
extern char data_ov013_02108148[];
extern char *data_ov013_02107074[];
extern char *data_ov013_0210706c[];

class UnkStruct_0210600c : public Billboard {
public:
    UnkStruct_0210600c(s32 a);
    virtual ~UnkStruct_0210600c();
    void func_ov013_02105d88(s32 a, s32 b);
    void func_ov013_02105ef4(Unk02007048B *a);
    void func_ov013_02105f08(s8 a);
    void func_ov013_02105f34();
    void func_ov013_02105f6c();

    /* 2b0 */ void *mUnk_2b0;
    /* 2b4 */ Unk02007048B *mUnk_2b4[2];
    /* 2bc */ s32 mUnk_2bc;
    /* 2c0 */ s32 mUnk_2c0;
    /* 2c4 */ u8 mUnk_2c4;
    /* 2c5 */ u8 mUnk_2c5;
};

class UnkStruct_02105e88 {
public:
    UnkStruct_02105e88();
    void func_ov013_02105de4(s32 a);
    void func_ov013_02105e08(s32 a);
    void func_ov013_02105e58();
    void func_ov013_02105e70();

    /* 000 */ UnkStruct_0210600c mUnk_00;
    /* 2c8 */ UnkStruct_0210600c mUnk_2c8;
};
