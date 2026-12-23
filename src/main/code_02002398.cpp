#include "main/code_02002398.h"
#include "main/code_02003e88.h"
#include "main/code_02004768.h"
#include "main/code_020075cc.h"
#include "main/code_020b132c.h"
#include "main/code_01ff8000.h"
#include "main/code_02001afc.h"
#include "main/code_020b62ac.h"
#include "main/code_020b5bec.h"
#include "main/code_0206549c.h"

#pragma thumb on

void SetAllCharacterGreenOutlines(CharacterMgr *mgr, s32 marked) {
    Character *character = mgr->mUsedHead;
    while (character != NULL) {
        if (marked != 0) {
            character->mCharacterFlags &= ~CHARACTER_FLAGS_OUTLINES;
            character->mCharacterFlags |= CHARACTER_FLAG_GREEN_OUTLINE;
        } else {
            character->mCharacterFlags &= ~CHARACTER_FLAG_GREEN_OUTLINE;
        }
        character = character->mMgrNext;
    }
}

void ClearAllCharacterOutlines(CharacterMgr *mgr) {
    Character *character = mgr->mUsedHead;
    while (character != NULL) {
        character->mCharacterFlags &= ~CHARACTER_FLAG_KIND_OUTLINE;
        character->mCharacterFlags &= ~CHARACTER_FLAG_CYAN_OUTLINE;
        character->mCharacterFlags &= ~CHARACTER_FLAG_ORANGE_OUTLINE;
        character->mCharacterFlags &= ~CHARACTER_FLAG_GREEN_OUTLINE;
        character = character->mMgrNext;
    }
}

void UpdateOutlinePalettes(CharacterMgr *mgr) {
    s32 i;
    u16 *dest;
    s32 j;
    u16 oldColor;
    u16 newColor;
    mgr->mOutlineOffset = 0x600;
    for (i = 0; i < 5; i++) {
        if (mgr->mOutlineFades[i].mFadeTimer == 0) {
            if (gOutlinePulseColors[i].mFirstColor == mgr->mOutlineFades[i].mEndColor) {
                StartColorFade(&mgr->mOutlineFades[i], gOutlinePulseColors[i].mSecondColor, 30,
                               gOutlinePulseColors[i].mFadeFrameCount);
            } else {
                StartColorFade(&mgr->mOutlineFades[i], gOutlinePulseColors[i].mFirstColor, 30,
                               gOutlinePulseColors[i].mFadeFrameCount);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        oldColor = mgr->mOutlineFades[i].mColor;
        AdvanceColorFade(&mgr->mOutlineFades[i]);
        newColor = mgr->mOutlineFades[i].mColor;
        if (GetVramPaletteOffset(&mgr->mOutlinePaletteVram[i]) == 0) {
            AllocTextureVram(&mgr->mOutlinePaletteVram[i], 0, 128);
        }
        if (GetVramPaletteOffset(&mgr->mOutlinePaletteVram[i]) != 0 && oldColor != newColor) {
            dest = mgr->mOutlinePaletteColors[i];
            for (j = 0; j < 64; j++) {
                *dest++ = newColor;
            }
            DC_FlushRange(mgr->mOutlinePaletteColors[i], 128);
            UploadVramPalette(&mgr->mOutlinePaletteVram[i], mgr->mOutlinePaletteColors[i], 128);
        }
    }
}

void Character::func_v2(CollCommon *other) {}

Vec3 *Character::GetShapePosition() {
    return &mCollisionPos;
}

Vec3 *Character::GetShapeVelocity() {
    return &mCharacterVelocity;
}

s32 Character::GetShapeExtent() {
    return MUL_FIXED12_ROUNDED_S64(mBodyRadius, mBodyRadiusScale);
}

Vec3 *Character::GetPosition() {
    return &mPos;
}

s32 CollCommon::GetShapeScale() {
    return 0x1000;
}

BOOL CollCommon::CanCollideWithPlayer() {
    return TRUE;
}

void TPTarget::UpdateTouchArea() {}

s32 TPTarget::func_v4(s32 touchX, s32 touchY) {
    return 0;
}

Character *TPTargetCharacter::func_v3() {
    return mTouchOwner;
}

void TPTargetCharacter::func_v2(Character *owner) {
    mTouchOwner = owner;
}

BOOL Character::IsBusy() {
    return FALSE;
}

Vec3 Character::GetCellRectCorner(s32 index) {
    Vec3 zero;
    SetVec(&zero, 0, 0, 0);
    return zero;
}

void Character::SetMemberIndex(s32 memberIndex) {
    mMemberIndex = memberIndex;
}

s32 Character::GetMemberIndex() {
    return mMemberIndex;
}

void Character::StopCaptureReaction(s32 captureResult) {}

void Character::StartCaptureReaction() {}

void Character::NopCharacter(s32 a) {}

s32 Character::func_020024dc() {
    return 1;
}

s32 Character::StartLaunchToward(Vec3 *goal) {
    return 0;
}

s32 Character::StopAndEnterFallHideState() {
    return 0;
}

BOOL Character::TryStartPlayerLaunch(Character *target) {
    return FALSE;
}

s32 Character::EndStateHold(Character *character) {
    return 0;
}

s32 Character::EndStateHoldAndRemove(Character *character) {
    return 0;
}

s32 Character::StopAndEnterDropWaitState() {
    return 0;
}

s32 Character::HoldInCatchState() {
    return 0;
}

s32 Character::RequestSpawnMapChange(s32 spawnId) {
    return 0;
}

s32 Character::StopAndEnterState11() {
    return 0;
}

BOOL Character::StartRiseAwayState(Character *target) {
    return FALSE;
}

void Character::RunTowardHitSource(HitArea *area, Character *source) {}

void Character::ApplyHitArea(HitArea *area) {}

s32 Character::GetHeading() {
    return mCharacterHeading;
}

void Character::SetHeading(s32 heading) {
    mCharacterHeading = heading;
}

void Character::SetPosition(Vec3 *position) {
    mPos.x = position->x;
    mPos.y = position->y;
    mPos.z = position->z;
}

void Character::SetPositionCoords(s32 posX, s32 posY, s32 posZ) {
    mPos.x = posX;
    mPos.y = posY;
    mPos.z = posZ;
}

Vec3 Character::GetEffectOffset() {
    Vec3 offset;
    SetVec(&offset, 0, 0x4000, 0);
    return offset;
}

void Character::UpdateMoveInput() {}

void Character::SetDeliverState(Character *object, Vec3 *position) {}

void Character::SetCarryAwayState(Character *object) {}

void Character::SetState107() {}

void Character::SetState106() {}

void Character::SetRecordEffectState() {}

BOOL Character::IsMovingToPoint() {
    return FALSE;
}

void Character::StartMoveToPointState(Vec3 *position, s32 callCount) {}

BOOL Character::IsHidden() {
    return FALSE;
}

BOOL Character::HasMapIcon() {
    return FALSE;
}

BOOL Character::IsHiddenOutOfPlay() {
    return FALSE;
}

void Character::LeaveOutOfPlayState() {}

void Character::EnterOutOfPlayState() {}

ObjDescEntry **Character::GetObjDescs() {
    return NULL;
}

s32 Character::GetHelpDoneScriptId() {
    return 0;
}

void Character::SetHelpDoneScriptId(s32 scriptId) {}

void Character::SetAnimUpdatesEnabled(s32 isSet) {
    if (isSet != 0) {
        mCharacterFlags |= CHARACTER_FLAG_ANIM_UPDATES;
    } else {
        mCharacterFlags &= ~CHARACTER_FLAG_ANIM_UPDATES;
    }
}

s32 Character::ReturnCharacterOne() {
    return 1;
}

s32 Character::ReturnCharacterZero() {
    return 0;
}

void Character::UpdateCurrentState() {
    UpdateCharacterTintAndEffects(this);
}

Vec3 Character::GetTargetPoint() {
    return *GetPosition();
}
