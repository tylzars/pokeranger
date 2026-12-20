#pragma once

#include "types.h"
#include "main/code_0201f150.h"
#include "main/code_02096248.h"

class UnkStruct_020fa4ac : public UnkStruct_0201f360 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    UnkStruct_020fa4ac();
    virtual ~UnkStruct_020fa4ac();
    virtual UnkStruct_0201e8d0B * func_v118();
    virtual void func_v119();

    /* 34 */ u32 mUnk_34;
};
