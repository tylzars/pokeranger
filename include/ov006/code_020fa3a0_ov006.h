#pragma once

#include "types.h"
#include "main/code_0201f150.h"
#include "main/code_02096248.h"

struct Unk020ebd00;

extern Unk020ebd00 data_ov006_020faca4[];
extern u16 data_ov006_020fac60[];
extern u8 data_ov006_020fae9c[];
extern u8 data_ov006_020faeb4[];

void func_ov006_020fa3a0();

class UnkStruct_020fa734 : public UnkStruct_0201f360 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020fa734();
    virtual ~UnkStruct_020fa734();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();

    /* 34 */ s32 mUnk_34;
    /* 38 */ u32 mUnk_38;
    /* 3c */ s32 mUnk_3c;
    /* 40 */ u8 *mUnk_40;
};

extern UnkStruct_020fa734 *data_ov006_020faee0;
extern s32 data_ov006_020faee4;
