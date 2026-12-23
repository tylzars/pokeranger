#pragma once

#include "types.h"
#include "main/code_02022808.h"

void UpdateCaptureLine(CaptureLine *line);
void UpdateLinePoints(CaptureLine *line, s32 touchX, s32 touchY, s32 minDistance);
void DrawScreenFlash(CaptureLine *line);
