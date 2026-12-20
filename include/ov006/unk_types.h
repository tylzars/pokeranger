#pragma once

#include "types.h"
#include "main/unk_types.h"
#include "main/code_02096248.h"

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
