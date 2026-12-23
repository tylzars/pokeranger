#include "main/code_020073a0.h"
#include "main/code_02007354.h"
#include "main/code_020071b0.h"

#pragma thumb off

s32 gZSortMinX;
s32 gZSortMaxX;
ZSort *gZSortHead;

void AddZSort(ZSort *entry) {
    ZSort *prev;
    ZSort *next;
    ZSort *head;
    s32 posX;

    RemoveZSort(entry);
    prev = NULL;
    next = gZSortHead;
    while (next != NULL) {
        if (entry->mSortKey < next->mSortKey) {
            break;
        }
        prev = next;
        next = next->mNext;
    }
    posX = entry->vfunc_08()->x;
    head = gZSortHead;
    if (head == NULL) {
        gZSortMaxX = posX;
        gZSortMinX = posX;
    } else {
        if (gZSortMinX > posX) {
            gZSortMinX = posX;
        }
        if (gZSortMaxX < posX) {
            gZSortMaxX = posX;
        }
    }
    if (prev == NULL) {
        entry->mNext = head;
        entry->mPrev = NULL;
        gZSortHead = entry;
    } else {
        entry->mNext = prev->mNext;
        entry->mPrev = prev;
        prev->mNext = entry;
        if (entry->mNext != NULL) {
            entry->mNext->mPrev = entry;
        }
    }
}
