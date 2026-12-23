#pragma once

#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_02003260.h"
#include "main/code_0203f27c.h"

int ComputeLength2D(int sideX, int sideZ);
int ComputeTurnStep(int fromAngle, int toAngle, int maxStep);
Vec3 GetAngleVector(s32 angle);

extern s32 data_020e6958[];

s32 func_02044844(s32 a);
int func_02044854(int a);

s32 RemapKind(s32 kind);

BOOL IsPointNearView(Vec3 *point, s32 margin);
