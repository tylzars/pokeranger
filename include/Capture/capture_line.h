#pragma once

#include "types.h"
#include "Capture/capture_line_class.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Capture/capture_line_edges_and_touch.h"

BOOL AddLoopAroundCharacters(CaptureLine *line, LinePoint *points, s32 pointCount);
void DrawLineLoops(CaptureLine *line);
void DrawFlashAndLine(CaptureLine *line);
void DrawLineStrip(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls);
void DrawLineStripIfPoints(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls);
void DrawLineStripWrapper(CaptureLine *line, LinePoint *points, s32 segmentCount, s16 depth, u8 scrolls);
void SetupLineDraw(CaptureLine *line);
void NopCaptureLine();
