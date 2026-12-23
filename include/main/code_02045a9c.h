#pragma once

#include "types.h"
#include "main/code_02045bc0.h"

BOOL IsPriorityAllowed(TPTargetMgr &mgr, s32 player, s32 priority);
BOOL IsDragVisible(TPTargetMgr *mgr, s32 player);
s32 GetPriorityLimit(TPTargetMgr &mgr, s32 player);
void SetPriorityLimit(TPTargetMgr &mgr, s32 player, s32 limit);
void SetDragVisible(TPTargetMgr &mgr, s32 player, BOOL visible);
BOOL IsDragEnabled(TPTargetMgr *mgr, s32 player);
void SetDragEnabled(TPTargetMgr &mgr, s32 player, BOOL enabled);
void DrawTouchDrag(TPTargetMgr &mgr);
void UpdateTouch(TPTargetMgr &mgr);
