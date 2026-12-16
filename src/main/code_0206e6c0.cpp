#include "main/code_0206e6c0.h"

#pragma thumb off

int func_0206e6c0(Unk0204fe90 *a, Vec3 *b) {
    Vec3 v;
    Vec3 w;
    if (a != 0) {
        v.x = b->x + 0x2000;
        v.y = b->y;
        v.z = b->z + 0x2000;
        w.x = b->x - 0x2000;
        w.y = b->y;
        w.z = b->z - 0x2000;
        if (func_0204fe18(a, &v, &w) == 0) {
            return 0;
        }
    }
    return 1;
}
