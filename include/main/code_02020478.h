#pragma once

#include "types.h"

struct CaptureLine;

void UpdateLineDrawFgm(CaptureLine *line, s32 penX, s32 penY);
void StartLineBreakFgm(CaptureLine *line);
void func_0202052c(CaptureLine *line);
void StopLineDrawFgm(CaptureLine *line);
void StartLineReleaseFgm(CaptureLine *line);
void func_02020788(CaptureLine *line);
