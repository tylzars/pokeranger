#include "main/code_020b132c.h"
#include "fixed_vector_math.h"
#include "fixed_vector_math_4.h"

#pragma thumb off

void func_020b1468(Vec3 *a, s32 b, s32 c, s32 d) {
    a->x = b;
    a->y = c;
    a->z = d;
}

Vec3 *func_020b144c(Vec3 *a, Vec3 *b) {
    a->x = b->x;
    a->y = b->y;
    a->z = b->z;
    return a;
}

Vec3 *func_020b1434(Vec3 *a, Vec3 *b) {
    VEC_Add(a, b, a);
    return a;
}

Vec3 *func_020b141c(Vec3 *a, Vec3 *b) {
    VEC_Subtract(a, b, a);
    return a;
}

Vec3 *func_020b13b4(Vec3 *a, s32 b) {
    a->x = (s32) (((s64) a->x * b + 0x800) >> 12);
    a->y = (s32) (((s64) a->y * b + 0x800) >> 12);
    a->z = (s32) (((s64) a->z * b + 0x800) >> 12);
}

Vec3 *func_020b1344(Vec3 *a, s32 b) {
    s32 c = FX_DivS32(0x1000000, b);
    a->x = (s32) (((s64) a->x * c + 0x800) >> 12);
    a->y = (s32) (((s64) a->y * c + 0x800) >> 12);
    a->z = (s32) (((s64) a->z * c + 0x800) >> 12);
    return a;
}

Vec3 *func_020b132c(Vec3 *a) {
    VEC_Normalize(a, a);
    return a;
}
