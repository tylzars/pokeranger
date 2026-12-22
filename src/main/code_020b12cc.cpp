#include "main/code_020b12cc.h"

#pragma thumb off

Vec3 *func_020b12e4(Vec3 *vec) {
    NormalizePair(&vec->x, &vec->y);
    return vec;
}

Vec3 *func_020b12cc(Vec3 *vec) {
    NormalizePair(&vec->x, &vec->z);
    return vec;
}
