#include "main/code_0206e6c0.h"

#pragma thumb off

// TRUE while a small box around the point is on screen, or without a map.
int IsPointInMapView(Unk0204fe90 *map, Vec3 *point) {
    Vec3 highCorner;
    Vec3 lowCorner;
    if (map != NULL) {
        highCorner.x = point->x + 0x2000;
        highCorner.y = point->y;
        highCorner.z = point->z + 0x2000;
        lowCorner.x = point->x - 0x2000;
        lowCorner.y = point->y;
        lowCorner.z = point->z - 0x2000;
        if (func_0204fe18(map, &highCorner, &lowCorner) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}
