#pragma once

#include "types.h"
#include "main/code_02021cc0.h"
#include "main/code_020346f0.h"
#include "itcm/code_01ff9ddc.h"

s32 AddLoopAroundCharacters(CaptureLine *line, Unk02022808B *points, s32 pointCount);
void DrawLineLoops(CaptureLine *line);
void DrawFlashAndLine(CaptureLine *line);
void DrawLineStrip(CaptureLine *line, Unk02022808B *points, s32 segmentCount, s16 depth, u8 scrolls);
void DrawLineStripIfPoints(CaptureLine *line, Unk02022808B *points, s32 segmentCount, s16 depth, u8 scrolls);
void DrawLineStripWrapper(CaptureLine *line, Unk02022808B *points, s32 segmentCount, s16 depth, u8 scrolls);
void SetupLineDraw(CaptureLine *line);
void NopCaptureLine();
