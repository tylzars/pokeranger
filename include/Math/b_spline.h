#pragma once

#include "types.h"
#include "Map/scroll_path.h"

void EvaluateBSplineBeforeLast(Vec3 *out, ScrollPathPoint *points, s32 time);
void EvaluateBSplineLast(Vec3 *out, ScrollPathPoint *points, s32 time);
void EvaluateBSpline(Vec3 *out, ScrollPathPoint *points, s32 time);
