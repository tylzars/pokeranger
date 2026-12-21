#pragma once

#include "types.h"
#include "main/code_02096248.h"
#include "main/code_02058450.h"
#include "matrix_2x2_identity.h"

struct Unk01ffc46cA : Vec3 {
    Unk01ffc46cA() {}
};

extern Unk020c1404 data_01ffb4d0;
extern Unk020c1404 data_01ffb4e0;

extern "C" {
void func_01ffb4f0(MapBg *a);
void func_01ffb8b4(MapBg *a);
s32 func_01ffc280(Unk02058450E *a, Vec3 *b, s32 c);
Unk01ffc46cA func_01ffc46c(void *a);
s32 func_01ffbab0(void *a, Vec3 *b, Vec3 *c, Vec3 *d);
s32 func_01ffbe68(void *a, Vec3 *b, Vec3 *c, Vec3 *d);
}
