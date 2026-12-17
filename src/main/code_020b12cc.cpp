#include "main/code_020b12cc.h"

#pragma thumb off

Vec3 *func_020b12e4(Vec3 *a) {
    func_020b176c(&a->x, &a->y);
    return a;
}

Vec3 *func_020b12cc(Vec3 *a) {
    func_020b176c(&a->x, &a->z);
    return a;
}
