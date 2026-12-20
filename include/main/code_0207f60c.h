#pragma once

#include "types.h"
#include "main/code_020834ec.h"

class UnkStruct_02081964;

struct Unk0207fe9cA {
    /* 00 */ s16 mUnk_00[7];
};

s32 func_020807f4(UnkStruct_02081964 *a, s32 b, s32 c);

// Declared here until the code that defines them is added.
s32 func_0207efd0(UnkStruct_020837b4 *a, u16 b, u16 c);

extern u8 data_020eb158[];
extern u8 data_020eb170[];
extern u8 data_020eb2a0[];
extern u8 data_020eb2b8[];
extern u8 data_020eb2c8[];
extern u8 data_020eb2d8[];
extern u8 data_020eb2f0[];
extern u8 data_020eb300[];

class UnkStruct_0207fbd0 : public UnkStruct_020837b4 {
public:
    UnkStruct_0207fbd0(const Unk020737c8D &a);
    virtual ~UnkStruct_0207fbd0();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Unk020295fc *mUnk_5fc4[12];
};

class UnkStruct_020806b0 : public UnkStruct_020837b4 {
public:
    UnkStruct_020806b0(const Unk020737c8D &a);
    virtual ~UnkStruct_020806b0();
    virtual s32 func_v6(s32 a, s32 b, s32 c);
    virtual s32 func_v26();
    virtual void func_v27();
    virtual void func_v28();
    virtual void func_v29();
    virtual void func_v30();
    virtual void func_v31();
    virtual void func_v32();

    /* 5fbe */ u8 pad_5fbe[0x2];
    /* 5fc0 */ void *mUnk_5fc0;
    /* 5fc4 */ Unk020295fc *mUnk_5fc4[3];
};
