#include "main/code_02045a9c.h"
#include "main/code_02003260.h"
#include "main/code_020346f0.h"
#include "main/code_02045bc0.h"

#pragma thumb off

void UpdateTouch(TPTargetMgr &mgr) {
    TPTarget *object;
    for (object = mgr.mHead; object != NULL; object = object->mNextTPTarget) {
        object->UpdateTouchArea();
    }
    mgr.UpdatePlayerTouch(0);
}

void DrawTouchDrag(TPTargetMgr &mgr) {
    if (IsDragVisible(&mgr, 0) != FALSE) {
        mgr.DrawDrag(0);
    }
}

void SetDragEnabled(TPTargetMgr &mgr, s32 player, BOOL enabled) {
    mgr.mPlayerStates[player].mDragEnabled = enabled;
    mgr.SetDragHidden(player, enabled == 0);
}

BOOL IsDragEnabled(TPTargetMgr *mgr, s32 player) {
    return mgr->mPlayerStates[player].mDragEnabled;
}

void SetDragVisible(TPTargetMgr &mgr, s32 player, BOOL visible) {
    mgr.mPlayerStates[player].mDragVisible = visible;
}

void SetPriorityLimit(TPTargetMgr &mgr, s32 player, s32 limit) {
    mgr.mPlayerStates[player].mPriorityLimit = limit;
}

s32 GetPriorityLimit(TPTargetMgr &mgr, s32 player) {
    return mgr.mPlayerStates[player].mPriorityLimit;
}

BOOL IsDragVisible(TPTargetMgr *mgr, s32 player) {
    return mgr->mPlayerStates[player].mDragVisible;
}

BOOL IsPriorityAllowed(TPTargetMgr &mgr, s32 player, s32 priority) {
    u8 enabled = mgr.mPlayerStates[player].mPriorityEnabled[priority];
    BOOL allowed = FALSE;
    if (enabled == 0) {
    } else {
        if (priority <= mgr.mPlayerStates[player].mPriorityLimit) {
            allowed = TRUE;
        }
    }
    return allowed;
}
