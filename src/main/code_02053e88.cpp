#include "main/code_02053e88.h"
#include "fixed_vector_math_4.h"

Vec3 func_02053e88(u8 *a) {
    Vec3 r;
    VEC_Add((Vec3 *) (a + 0x64), (Vec3 *) (a + 0x7c), &r);
    return r;
}
