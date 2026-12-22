#include "main/code_0202acd0.h"

#pragma thumb off

void ReadObjMatrix(Unk020f1984C *matrix, s32 *values) {
    values[0] = matrix->mUnk_00[0].mUnk_06 << 4;
    values[1] = matrix->mUnk_00[1].mUnk_06 << 4;
    values[2] = matrix->mUnk_00[2].mUnk_06 << 4;
    values[3] = matrix->mUnk_00[3].mUnk_06 << 4;
}
