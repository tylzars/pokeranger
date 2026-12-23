#include "main/code_0206e688.h"
#include "main/code_0206e6c0.h"
#include "main/code_02003260.h"

#pragma thumb off

// TRUE while a small box around the point is on screen, or without a map.
BOOL IsPointInMapView(Map *map, Vec3 *point) {
    Vec3 highCorner;
    Vec3 lowCorner;
    if (map != NULL) {
        highCorner.x = point->x + 0x2000;
        highCorner.y = point->y;
        highCorner.z = point->z + 0x2000;
        lowCorner.x = point->x - 0x2000;
        lowCorner.y = point->y;
        lowCorner.z = point->z - 0x2000;
        if (IsSpanInMapView(map, &highCorner, &lowCorner) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}

BOOL IsPointInCurrentView(Vec3 *point) {
    if (gMapMgr == NULL) {
        return TRUE;
    }
    return IsPointInMapView(gMapMgr->mCurrentMap, point);
}

#pragma thumb on
