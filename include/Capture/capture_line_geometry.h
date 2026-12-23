#pragma once

#include "types.h"
#include "Capture/capture_line_class.h"

BOOL DoesCircleTouchLine(s32 centerX, s32 centerY, s32 radius, LinePoint *points, s32 segmentCount);
void SetLineEdgePoints(CaptureLine *captureLine, LinePoint *points, s32 index, s32 halfWidth);
