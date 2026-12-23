#include "code_020c677c.h"
#include "code_020c615c.h"
#include "code_020c6258.h"

s32 FindFreeThreadId(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gThreadSystem.mThreadTable[i] == 0) {
            return i;
        }
    }
    return -1;
}

void InsertThreadToList(OSThread *thread) {
    OSThread *entry;
    OSThread *prev = 0;
    OSThread *head = gThreadSystem.mList;
    entry = head;
    while (entry != 0 && entry->mPriority < thread->mPriority) {
        prev = entry;
        entry = entry->mNext;
    }

    if (prev == 0) {
        thread->mNext = head;
        gThreadSystem.mList = thread;
    } else {
        thread->mNext = prev->mNext;
        prev->mNext = thread;
    }
}

void RemoveThreadFromList(OSThread *thread) {
    OSThread *entry = gThreadSystem.mList;
    OSThread *prev = 0;

    while (entry != 0 && entry != thread) {
        prev = entry;
        entry = entry->mNext;
    }
    if (prev == 0) {
        gThreadSystem.mList = thread->mNext;
    } else {
        prev->mNext = thread->mNext;
    }
}
