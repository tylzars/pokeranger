#pragma once

#include "types.h"
#include "Input/tp_target_and_mgr_classes.h"

BOOL IsPriorityAllowed(TPTargetMgr &mgr, s32 player, s32 priority);
BOOL IsDragVisible(TPTargetMgr *mgr, s32 player);
s32 GetPriorityLimit(TPTargetMgr &mgr, s32 player);
void SetPriorityLimit(TPTargetMgr &mgr, s32 player, s32 limit);
void SetDragVisible(TPTargetMgr &mgr, s32 player, BOOL visible);
BOOL IsDragEnabled(TPTargetMgr *mgr, s32 player);
void SetDragEnabled(TPTargetMgr &mgr, s32 player, BOOL enabled);
void DrawTouchDrag(TPTargetMgr &mgr);
void UpdateTouch(TPTargetMgr &mgr);
