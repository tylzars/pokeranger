#pragma once

#include "types.h"
#include "main/code_02021cc0.h"

BOOL DoesCircleTouchLine(s32 centerX, s32 centerY, s32 radius, Unk02022808B *points, s32 segmentCount);
void SetLineEdgePoints(CaptureLine *captureLine, Unk02022808B *points, s32 index, s32 halfWidth);
