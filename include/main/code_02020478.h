#pragma once

#include "types.h"

struct CaptureLine;

void UpdateLineDrawFgm(CaptureLine *line, s32 penX, s32 penY);
void StartLineBreakFgm(CaptureLine *line);
void StopLineFgmHandle2(CaptureLine *line);
void StopLineDrawFgm(CaptureLine *line);
void StartLineReleaseFgm(CaptureLine *line);
void StartLinePressOrEmptyLoopFgm(CaptureLine *line);
