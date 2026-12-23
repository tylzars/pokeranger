#include "main/code_02065300.h"

#pragma thumb off

BOOL RequestHitAreaRemovalBySerial(HitAreaList *list, s32 areaId) {
    HitArea *area = FindHitArea(list, areaId);
    if (area) {
        area->mFlags = 4;
        return TRUE;
    }
    return FALSE;
}
