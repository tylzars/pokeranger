#pragma once

#include "types.h"
#include "main/code_02003260.h"

class UnkStruct_0209a610;

class UnkStruct_02097b48 {
public:
    static void *operator new(unsigned long a) {
        return func_020b2118(a);
    }
    static void operator delete(void *a) {
        func_020b20cc(a);
    }
    UnkStruct_02097b48(s32 a);
    ~UnkStruct_02097b48();

    /* 00 */ s32 mUnk_00;
    /* 04 */ UnkStruct_0209a610 *mUnk_04;
    /* 08 */ s32 mUnk_08;
};

s32 func_02097b48(UnkStruct_02097b48 *a);
