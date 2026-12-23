#pragma once

#include "types.h"
#include "Character/character_mgr.h"

class MessageWindow;

// SaveMessageTask::mState
#define SAVE_MESSAGE_STATE_START 0
#define SAVE_MESSAGE_STATE_WAIT_SAVE 1
#define SAVE_MESSAGE_STATE_WAIT_WINDOW 2
#define SAVE_MESSAGE_STATE_DONE 3
class SaveMessageTask {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    static void operator delete(void *block) {
        ::operator delete(block);
    }
    SaveMessageTask(s32 saveKind);
    ~SaveMessageTask();

    /* 00 */ s32 mState;
    /* 04 */ MessageWindow *mMessageWindow;
    /* 08 */ s32 mSaveKind;
};

BOOL UpdateSaveMessageTask(SaveMessageTask *task);
