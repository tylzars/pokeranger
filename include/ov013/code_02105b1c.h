#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020b7ac8.h"
#include "main/code_020878ac.h"

struct Unk0210570cB;

class UnkStruct_0210570c : public Unk02007048 {
public:
    UnkStruct_0210570c(u8 a);
    virtual ~UnkStruct_0210570c();
    void func_ov013_02105858();
    void func_ov013_021059c8(s32 a);
    void func_ov013_02105a88(s32 a);
    void func_ov013_02105aac(Unk02007048B *a);
    void func_ov013_02105b1c();
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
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
