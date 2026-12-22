#include "main/code_0206e688.h"
#include "main/code_02003260.h"
#include "main/code_0206e6c0.h"

#pragma thumb off

int IsPointInCurrentView(Vec3 *point) {
    if (data_020f44bc == NULL) {
        return TRUE;
    }
    return IsPointInMapView((Unk0204fe90 *) data_020f44bc->mUnk_6f2c, point);
}
