#include "Math/vector_resize.h"
#include "Math/vector_arithmetic.h"
#include "fixed_vector_math_4.h"

#pragma thumb off

Vec3 *ResizeVec(Vec3 *vec, s32 length) {
    VEC_Normalize(vec, vec);
    ScaleVec(vec, length);
    return vec;
}
