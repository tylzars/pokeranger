#pragma once

#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_02003260.h"
#include "main/code_0203f27c.h"

s32 ComputeLength2D(int sideX, int sideZ);
s32 ComputeTurnStep(int fromAngle, int toAngle, int maxStep);
Vec3 GetAngleVector(s32 angle);

extern s32 gFacingHeadings[];

s32 GetFacingHeading(s32 facing);
s32 GetPokemonHeadingQuadrant(int heading);

s32 RemapKind(s32 kind);

BOOL IsPointNearView(Vec3 *point, s32 margin);
