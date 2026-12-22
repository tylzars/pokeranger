#include "main/code_020b12fc.h"
#include "main/code_020b132c.h"
#include "fixed_vector_math_4.h"

#pragma thumb off

Vec3 *func_020b12fc(Vec3 *vec, s32 length) {
    VEC_Normalize(vec, vec);
    func_020b13b4(vec, length);
    return vec;
}
