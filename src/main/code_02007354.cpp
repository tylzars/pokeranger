#include "main/code_02007354.h"
#include "main/code_020071b0.h"

#pragma thumb off

void RemoveZSort(ZSort *entry) {
    if (entry->mNext != NULL) {
        entry->mNext->mPrev = entry->mPrev;
    }
    if (entry->mPrev != NULL) {
        entry->mPrev->mNext = entry->mNext;
    }
    if (gZSortHead == entry) {
        gZSortHead = entry->mNext;
    }
    entry->mNext = entry->mPrev = NULL;
}
