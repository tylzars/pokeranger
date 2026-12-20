#pragma once

#include "types.h"
#include "main/code_02007048.h"
#include "main/code_020295fc.h"
#include "main/code_020878ac.h"

class Unk020519ccH;

class UnkStruct_021048e0 : public Unk020295fc {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_021048e0(u8 *a);
    virtual ~UnkStruct_021048e0();
};

class UnkStruct_02104a6c : public Unk02007048 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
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
extern u8 data_ov013_021080ac[];

void func_ov013_02104878();
void func_ov013_02104890(Unk020295fc *a, s8 b, s32 c, s32 d);
