#include "main/code_020b1218.h"

#pragma thumb off

s32 func_020b1228(Vec3 *a) {
    return ((a->z == 0) & ((a->x == 0) & (a->y == 0))) != 0 ? 1 : 0;
}

s32 func_020b1218(s32 a) {
    return data_020f0094[a];
}
