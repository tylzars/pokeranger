#include "Math/vector_normalize_planes.h"

#pragma thumb off

Vec3 *NormalizeVecXY(Vec3 *vec) {
    NormalizePair(&vec->x, &vec->y);
    return vec;
}

Vec3 *NormalizeVecXZ(Vec3 *vec) {
    NormalizePair(&vec->x, &vec->z);
    return vec;
}
