#pragma once

#include "types.h"
#include "ov001/code_020fa3a0_ov001.h"
#include "main/code_020b7ac8.h"

class UnkStruct_020fb6ccC;

extern u8 data_ov001_020feafc[];
extern u8 data_ov001_020feb40[];
extern u8 data_ov001_020fef6c[];
extern u8 data_ov001_020fef90[];
extern char data_ov001_020ff364[];
extern char data_ov001_020ff37c[];
extern char data_ov001_020ff394[];
extern char data_ov001_020ff3a8[];
extern char data_ov001_020ff3bc[];
extern char data_ov001_020ff3d0[];
extern char data_ov001_020ff3e4[];
extern char data_ov001_020ff3f8[];
extern char data_ov001_020ff40c[];
extern char data_ov001_020ff420[];
extern char data_ov001_020ff434[];
extern char data_ov001_020ff448[];
extern char data_ov001_020ff45c[];
extern char data_ov001_020ff474[];
extern char data_ov001_020ff48c[];
extern char data_ov001_020ff4a4[];
extern char data_ov001_020ff4bc[];
extern char data_ov001_020ff4dc[];
extern char data_ov001_020ff4fc[];
extern char data_ov001_020ff51c[];
extern char data_ov001_020ff53c[];
extern char data_ov001_020ff560[];
extern char data_ov001_020ff584[];
extern char data_ov001_020ff5a4[];
extern char data_ov001_020ff5c4[];
extern char data_ov001_020ff5d8[];
extern char data_ov001_020ff5ec[];
extern char data_ov001_020ff604[];

class UnkStruct_020fb59c {
public:
    UnkStruct_020fb59c();
    virtual void func_v0(u32 a);
    void func_ov001_020fdd6c(s32 b);

    /* 04 */ Unk020fb59cC mUnk_04;
    /* 18 */ Unk020fb59cC mUnk_18;
    /* 2c */ Unk020fb59cC mUnk_2c;
    /* 40 */ Unk020fb59cC mUnk_40;
    /* 54 */ Unk020fb59cC mUnk_54;
    /* 68 */ Unk020fb59cC mUnk_68;
};

class UnkStruct_020fb6ccC : public UnkStruct_020fb59c {
public:
    UnkStruct_020fb6ccC();
    virtual void func_v0(u32 b);
    void func_ov001_020fd744(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void func_ov001_020fd84c(s32 b, s16 c, s16 d);

    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
    /* f4 */ Unk020fb59cC mUnk_f4;
};

class UnkStruct_020fef84 : public UnkStruct_020fb59c {
public:
    virtual void func_v0(u32 b);
    void func_ov001_020fcf98(s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
    void func_ov001_020fd128(s32 b, s32 c, s32 d, s32 e);

    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
};

class UnkStruct_020fef60 : public UnkStruct_020fb59c {
public:
    virtual void func_v0(u32 b);
    void func_ov001_020fb964(s16 b, s16 c, s32 d, s16 e, s32 f, u8 g);
    void func_ov001_020fba8c(s16 b, s16 c, s32 d, s32 e);

    /* 7c */ Unk020fb59cC mUnk_7c;
    /* 90 */ Unk020fb59cC mUnk_90;
    /* a4 */ Unk020fb59cC mUnk_a4;
    /* b8 */ Unk020fb59cC mUnk_b8;
    /* cc */ Unk020fb59cC mUnk_cc;
    /* e0 */ Unk020fb59cC mUnk_e0;
    /* f4 */ Unk020fb59cC mUnk_f4;
    /* 108 */ Unk020fb59cC mUnk_108;
    /* 11c */ Unk020fb59cC mUnk_11c;
    /* 130 */ Unk020fb59cC mUnk_130;
    /* 144 */ Unk020fb59cC mUnk_144;
    /* 158 */ Unk020fb59cC mUnk_158;
    /* 16c */ Unk020fb59cC mUnk_16c;
    /* 180 */ Unk020fb59cC mUnk_180;
    /* 194 */ Unk020fb59cC mUnk_194;
};

class UnkStruct_020fb6cc {
public:
    UnkStruct_020fb6cc();
    ~UnkStruct_020fb6cc();
    void func_ov001_020fac00();

    /* 00 */ Unk020fb6ccB *mUnk_00;
    /* 04 */ UnkStruct_020fb59c *mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u16 mUnk_0c;
    /* 0e */ u8 mUnk_0e;
    /* 0f */ u8 mUnk_0f;
    /* 10 */ u8 mUnk_10[0x4];
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 20 */ UnkStruct_020b7ac8 mUnk_20;
};
