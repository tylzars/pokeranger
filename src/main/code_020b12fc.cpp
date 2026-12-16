#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "fixed_vector_math_4.h"

#pragma thumb off

Vec3 *func_020b12fc(Vec3 *a, s32 b) {
    VEC_Normalize(a, a);
    func_020b13b4(a, b);
    return a;
}
