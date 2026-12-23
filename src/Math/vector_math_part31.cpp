#include "Math/arc_cosine.h"

#pragma thumb off

BOOL IsZeroVec(Vec3 *vec) {
    return ((vec->z == 0) & ((vec->x == 0) & (vec->y == 0))) != 0 ? TRUE : FALSE;
}
