#pragma once

#include "types.h"

struct Unk0202ad04C {
    /* 00 */ u16 mUnk_00_0 : 14;
    /* 00 */ u16 mUnk_00_14 : 2;
};

struct Unk0202ad04D {
    /* 00 */ s16 mUnk_00_0 : 14;
    /* 00 */ s16 mUnk_00_14 : 2;
};

union Unk0202ad04B {
    /* 00 */ u16 mUnk_00;
    /* 00 */ Unk0202ad04C mUnk_00C;
    /* 00 */ s16 mUnk_00S;
};

void func_0202ad04();
void func_0202ad08();

typedef struct Unk020f3988B {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
} Unk020f3988B;

void func_0202b380(u32 a, Unk020f3988B *b);
void func_0202b400(u32 a, Unk020f3988B *b);
void func_0202b47c(u32 a, Unk020f3988B *b);
void func_0202b4f8(u32 a, Unk020f3988B *b);

class UnkStruct_0202b5b0 {
public:
    UnkStruct_0202b5b0();
    virtual ~UnkStruct_0202b5b0();

    /* 04 */ s32 mUnk_04;
};

struct Unk0202b57cC {
    /* 00 */ u32 mUnk_00_0 : 3;
    /* 00 */ u32 mUnk_00_3 : 29;
};

union Unk0202b57cD {
    /* 00 */ u32 mUnk_00;
    /* 00 */ Unk0202b57cC mUnk_00C;
};

class UnkStruct_0202b57c : public UnkStruct_0202b5b0 {
public:
    UnkStruct_0202b57c();
    virtual ~UnkStruct_0202b57c();
    void func_0202ad0c();
    void func_0202aedc();
    void func_0202af4c();
    void func_0202afc4();
    void func_0202b000();
    void func_0202b040();
    void func_0202b07c();
    void func_0202b0bc();
    void func_0202b12c();
    void func_0202b19c();
    void func_0202b214();
    void func_0202b250();
    void func_0202b290();
    void func_0202b2cc();
    void func_0202b30c();

    /* 08 */ Unk020f3988B mUnk_08[8];
    /* 48 */ Unk0202b57cD mUnk_48;
    /* 4c */ Unk0202b57cD mUnk_4c;
};

extern UnkStruct_0202b57c *data_020f3988;
