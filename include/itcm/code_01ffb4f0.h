#pragma once

#include "types.h"
#include "main/code_02096248.h"
#include "main/code_02058450.h"
#include "matrix_2x2_identity.h"

struct Unk01ffc46cA : Vec3 {
    Unk01ffc46cA() {}
};

extern Unk020c1404 gBg2Matrix;
extern Unk020c1404 gBg3Matrix;

extern "C" {
void AdvanceMapBgScroll(MapBg *mapBg);
void func_01ffb8b4(MapBg *mapBg);
BOOL IsProbeFreeAt(MapColl *probe, Vec3 *position, s32 radius);
Unk01ffc46cA func_01ffc46c(MapColl *a);
s32 func_01ffbab0(MapColl *probe, Vec3 *start, Vec3 *target, Vec3 *result);
s32 func_01ffbe68(MapColl *probe, Vec3 *start, Vec3 *target, Vec3 *result);
}
