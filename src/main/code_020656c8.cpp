#include "main/code_0206549c.h"

#pragma thumb off

void LinkHitArea(HitArea *area, HitAreaList *list) {
    if (list->mHead != NULL) {
        list->mHead->mPrev = area;
        area->mNext = list->mHead;
    } else {
        area->mNext = NULL;
    }
    area->mPrev = NULL;
    list->mHead = area;
}

void UnlinkHitArea(HitArea *area, HitAreaList *list) {
    if (area->mNext != NULL) {
        area->mNext->mPrev = area->mPrev;
    }
    if (area->mPrev != NULL) {
        area->mPrev->mNext = area->mNext;
    } else if (list->mHead == area) {
        list->mHead = area->mNext;
    }
}
