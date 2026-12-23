#include "Sprite/obj_matrix_read.h"

#pragma thumb off

void ReadObjMatrix(ObjMatrix *matrix, s32 *values) {
    values[0] = matrix->mEntries[0].mMatrixElement << 4;
    values[1] = matrix->mEntries[1].mMatrixElement << 4;
    values[2] = matrix->mEntries[2].mMatrixElement << 4;
    values[3] = matrix->mEntries[3].mMatrixElement << 4;
}
