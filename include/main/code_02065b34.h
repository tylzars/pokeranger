#pragma once

#include "types.h"

#define LINE_SCROLL_STATE_IDLE 0
#define LINE_SCROLL_STATE_STARTING 1
#define LINE_SCROLL_STATE_RUNNING 2
#define LINE_SCROLL_STATE_DONE 3
#define LINE_SCROLL_STATE_ENDING 4
struct LineScrollMgr;

BOOL CanStartLineScroll(LineScrollMgr *mgr, s32 layer, u32 priority);
void StopLineScrollsOfKind(LineScrollMgr *mgr, u32 layerMask, s32 type);
void StopLineScrollWaves(LineScrollMgr *mgr, u32 layerMask);
void ResetLineScrollBgOffset(s32 layer);
