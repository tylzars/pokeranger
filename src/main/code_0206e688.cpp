#include "main/code_0206e688.h"
#include "main/code_02003260.h"
#include "main/code_0206e6c0.h"

#pragma thumb off

BOOL IsPointInCurrentView(Vec3 *point) {
    if (gMapMgr == NULL) {
        return TRUE;
    }
    return IsPointInMapView(gMapMgr->mCurrentMap, point);
}
