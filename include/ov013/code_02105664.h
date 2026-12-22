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
    void func_ov013_021055fc(s32 b);

    /* 00 */ void *mUnk_00;
    /* 04 */ Unk02007048B *mUnk_04[2];
    /* 0c */ UnkStruct_0210570c *mUnk_0c[2];
    /* 14 */ u8 mUnk_14[2];
    /* 16 */ u8 mUnk_16[2];
};

extern char data_ov013_0210811c[];
extern char *data_ov013_02107064[];

struct Unk0210570cB {
    /* 00 */ u16 mUnk_00;
    /* 02 */ u16 mUnk_02;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
};

extern Unk0210570cB *data_ov013_02107260[];

#include "main/code_02007048.h"
#include "main/code_020b7ac8.h"
#include "main/code_020878ac.h"

struct Unk0210570cB;

class UnkStruct_0210570c : public Billboard {
public:
    UnkStruct_0210570c(u8 a);
    virtual ~UnkStruct_0210570c();
    void func_ov013_02105858();
    void func_ov013_021059c8(s32 a);
    void func_ov013_02105a88(s32 a);
    void func_ov013_02105aac(Unk02007048B *a);
    void func_ov013_02105b1c();
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    void func_ov013_021059fc(s32 a, s32 b);
    void func_ov013_02105a24(s32 a, s32 b, s32 c);
    void func_ov013_02105a68(s32 a, s32 b);
    void func_ov013_02105adc();

    /* 2b0 */ Unk0210570cB *mUnk_2b0;
    /* 2b4 */ void *mUnk_2b4;
    /* 2b8 */ void *mUnk_2b8;
    /* 2bc */ UnkStruct_020b7ac8 mUnk_2bc;
    /* 2cc */ s32 mUnk_2cc;
    /* 2d0 */ s32 mUnk_2d0;
    /* 2d4 */ s32 mUnk_2d4;
    /* 2d8 */ s32 mUnk_2d8;
    /* 2dc */ s32 mUnk_2dc;
    /* 2e0 */ s32 mUnk_2e0;
    /* 2e4 */ s32 mUnk_2e4;
    /* 2e8 */ s32 mUnk_2e8;
    /* 2ec */ s32 mUnk_2ec;
    /* 2f0 */ s32 mUnk_2f0;
    /* 2f4 */ s32 mUnk_2f4;
    /* 2f8 */ s32 mUnk_2f8;
    /* 2fc */ s32 mUnk_2fc;
    /* 300 */ u16 mUnk_300;
    /* 302 */ s16 mUnk_302;
    /* 304 */ u8 mUnk_304;
    /* 305 */ u8 mUnk_305;
};
