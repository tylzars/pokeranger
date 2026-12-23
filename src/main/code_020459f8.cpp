#include "main/code_02045bc0.h"

#pragma thumb off

s32 TPTargetMgr::OnTouchDown(s32 player, TPTarget *target) {
    return 1;
}

s32 TPTargetMgr::OnTouchReleased(s32 player, TPTarget *target) {
    return 1;
}

s32 TPTargetMgr::OnTouchPressed(s32 player, Unk020346f0D *point, TPTarget *target) {
    return 1;
}

void TPTargetMgr::SetDragHidden(s32 a, u8 b) {}

void TPTargetMgr::NopAfterPlayerTouch(s32 playerIndex) {}

void TPTargetMgr::DrawDrag(s32 a) {}

void TPTargetMgr::SetDragEndPoint(s32 a, Vec3 *b) {}

void TPTargetMgr::SetDragStartPoint(s32 a, Vec3 *b) {}

void TPTargetMgr::SetDragLocked(s32 a, u8 b) {}

void TPTargetMgr::FinishDrag(s32 a) {}

void TPTargetMgr::StopDrag(s32 a) {}

void TPTargetMgr::SetHoldAfterDrag(s32 playerIndex, u8 holdAfterDrag) {}

void TPTargetMgr::StartDrag(s32 a) {}

Character *TPTarget::func_v3() {
    return 0;
}

void TPTarget::func_v2(Character *a) {}
