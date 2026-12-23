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

void InsertThreadToList(OSThread *a) {
    OSThread *entry;
    OSThread *prev = 0;
    OSThread *head = gThreadSystem.mList;
    entry = head;
    while (entry != 0 && entry->mPriority < a->mPriority) {
        prev = entry;
        entry = entry->mNext;
    }

    if (prev == 0) {
        a->mNext = head;
        gThreadSystem.mList = a;
    } else {
        a->mNext = prev->mNext;
        prev->mNext = a;
    }
}

void RemoveThreadFromList(OSThread *a) {
    OSThread *entry = gThreadSystem.mList;
    OSThread *prev = 0;

    while (entry != 0 && entry != a) {
        prev = entry;
        entry = entry->mNext;
    }
    if (prev == 0) {
        gThreadSystem.mList = a->mNext;
    } else {
        prev->mNext = a->mNext;
    }
}
