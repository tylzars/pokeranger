#pragma once

#include "types.h"
#include "main/code_02003260.h"

class MessageWindow;

class UnkStruct_02097b48 {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    UnkStruct_02097b48(s32 a);
    ~UnkStruct_02097b48();

    /* 00 */ s32 mState;
    /* 04 */ MessageWindow *mMessageWindow;
    /* 08 */ s32 mUnk_08;
};

BOOL func_02097b48(UnkStruct_02097b48 *task);
