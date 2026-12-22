#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020295fc.h"
#include "main/code_020878ac.h"

class Unk020519ccH;

class UnkStruct_021048e0 : public Obj {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    UnkStruct_021048e0(u8 *a);
    virtual ~UnkStruct_021048e0();
};

class UnkStruct_02104a6c : public Billboard {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    UnkStruct_02104a6c(Unk02007048B *a);
    virtual ~UnkStruct_02104a6c();
    void func_ov013_02104918(u8 a, s32 b, s32 c, s32 d, s8 e);
    void func_ov013_021049b0();
    void func_ov013_021049ec(s32 a);

    /* 2b0 */ s16 mUnk_2b0;
    /* 2b2 */ s16 mUnk_2b2;
    /* 2b4 */ s16 mUnk_2b4;
    /* 2b6 */ s8 mUnk_2b6;
    /* 2b7 */ s8 mUnk_2b7;
    /* 2b8 */ u8 mUnk_2b8;
};

extern Unk020519ccH *data_ov013_021083e4;
extern char data_ov013_021080ac[];

void func_ov013_02104878();
void func_ov013_02104890(Obj *a, s8 b, s32 c, s32 d);

#include "main/code_020b7ac8.h"

class UnkStruct_021048e0;
class UnkStruct_02104a6c;

class UnkStruct_021048b0 {
public:
    UnkStruct_021048b0(u8 a);
    ~UnkStruct_021048b0();
    void func_ov013_02104b64();
    s32 func_ov013_02104b70(u16 *a, s32 b, s32 c);
    void func_ov013_02104df8();

    /* 00 */ UnkStruct_020b7ac8 mUnk_00;
    /* 10 */ UnkStruct_02104a6c *mUnk_10;
    /* 14 */ UnkStruct_021048e0 *mUnk_14;
    /* 18 */ UnkStruct_021048e0 *mUnk_18;
    /* 1c */ UnkStruct_021048e0 *mUnk_1c;
    /* 20 */ void *mUnk_20;
    /* 24 */ void *mUnk_24;
    /* 28 */ s8 mUnk_28;
    /* 29 */ s8 mUnk_29;
    /* 2a */ u8 mUnk_2a;
    /* 2b */ s8 mUnk_2b;
    /* 2c */ s8 mUnk_2c;
};

extern char data_ov013_021080c0[];
extern char data_ov013_021080e0[];
extern char data_ov013_02108100[];
extern void *data_ov013_021073c4[];

#include "main/code_0208cca4.h"

class UnkStruct_021073c4;

class CommuScrollBarCtrl : public UnkStruct_020eb828 {
public:
    CommuScrollBarCtrl(s32 a);
    ~CommuScrollBarCtrl();
    virtual void func_v0();
    virtual void func_v1(s32 a);
    virtual void func_v2(s32 a, s32 b);
    virtual void func_v3();
    virtual s32 func_v4(s32 a, s32 b);
    virtual s32 func_v5(u32 a, u32 b);

    /* 1c */ void *mUnk_1c;
    /* 20 */ UnkStruct_021073c4 *mUnk_20[4];
};

struct UnkStruct_02105468B {
    UnkStruct_02105468B() {
        mUnk_00 = data_020eb828;
    }

    /* 00 */ void *mUnk_00;
};
