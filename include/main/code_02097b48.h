#pragma once

#include "types.h"
#include "main/code_02003260.h"

class MessageWindow;

class SaveMessageTask {
public:
    static void *operator new(unsigned long a) {
        return ::operator new(a);
    }
    static void operator delete(void *a) {
        ::operator delete(a);
    }
    SaveMessageTask(s32 a);
    ~SaveMessageTask();

    /* 00 */ s32 mState;
    /* 04 */ MessageWindow *mMessageWindow;
    /* 08 */ s32 mSaveKind;
};

BOOL UpdateSaveMessageTask(SaveMessageTask *task);
