#pragma once

#include "types.h"
#include "main/code_0201f150.h"
#include "main/code_02096248.h"

class ModeCopyright : public Mode {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    ModeCopyright();
    virtual ~ModeCopyright();
    virtual UnkStruct_0201e8d0B *func_v118();
    virtual void func_v119();

    /* 34 */ u32 mUnk_34;
};
