#include "main/code_02065300.h"

#pragma thumb off

BOOL RequestHitAreaRemovalBySerial(HitAreaList *list, s32 areaId) {
    HitArea *area = FindHitArea(list, areaId);
    if (area) {
        area->mFlags = HIT_AREA_FLAG_REMOVAL_REQUESTED;
        return TRUE;
    }
    return FALSE;
}
