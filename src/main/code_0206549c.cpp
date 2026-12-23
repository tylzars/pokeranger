#include "main/code_0206549c.h"

#pragma thumb off

HitArea *FindHitArea(HitAreaList *list, s32 areaId) {
    HitArea *area = list->mHead;
    while (area != NULL) {
        if (area->mSerial == areaId) {
            return area;
        }
        area = area->mNext;
    }
    return NULL;
}
