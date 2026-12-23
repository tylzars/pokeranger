#include "main/code_02045bc0.h"

#pragma thumb off

BOOL TPTargetMgr::OnTouchDown(s32 player, TPTarget *target) {
    return TRUE;
}

BOOL TPTargetMgr::OnTouchReleased(s32 player, TPTarget *target) {
    return TRUE;
}

s32 TPTargetMgr::OnTouchPressed(s32 player, ScreenPoint *point, TPTarget *target) {
    return 1;
}

void TPTargetMgr::SetDragHidden(s32 playerIndex, BOOL isHidden) {}

void TPTargetMgr::NopAfterPlayerTouch(s32 playerIndex) {}

void TPTargetMgr::DrawDrag(s32 playerIndex) {}

void TPTargetMgr::SetDragEndPoint(s32 playerIndex, Vec3 *point) {}

void TPTargetMgr::SetDragStartPoint(s32 playerIndex, Vec3 *point) {}

void TPTargetMgr::SetDragLocked(s32 playerIndex, BOOL isLocked) {}

void TPTargetMgr::FinishDrag(s32 playerIndex) {}

void TPTargetMgr::StopDrag(s32 playerIndex) {}

void TPTargetMgr::SetHoldAfterDrag(s32 playerIndex, u8 holdAfterDrag) {}

void TPTargetMgr::StartDrag(s32 index) {}

Character *TPTarget::GetTouchOwner() {
    return NULL;
}

void TPTarget::SetTouchOwner(Character *owner) {}
