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
    Unk02003260A *character = mgr->mUsedHead;
    while (character != NULL) {
        if (marked != 0) {
            character->mCharacterFlags &= 0xfffffc1f;
            character->mCharacterFlags |= 0x100;
        } else {
            character->mCharacterFlags &= 0xfffffeff;
        }
        character = character->mUnk_37c;
    }
}

void ClearAllCharacterOutlines(CharacterMgr *mgr) {
    Unk02003260A *character = mgr->mUsedHead;
    while (character != NULL) {
        character->mCharacterFlags &= ~0x20;
        character->mCharacterFlags &= ~0x40;
        character->mCharacterFlags &= ~0x80;
        character->mCharacterFlags &= 0xfffffeff;
        character = character->mUnk_37c;
    }
}

void UpdateOutlinePalettes(CharacterMgr *mgr) {
    s32 i;
    u16 *dest;
    s32 j;
    u16 oldColor;
    u16 newColor;
    mgr->mUnk_2c = 0x600;
    for (i = 0; i < 5; i++) {
        if (mgr->mOutlineFades[i].mFadeTimer == 0) {
            if (data_020dc6ac[i].mFirstColor == mgr->mOutlineFades[i].mEndColor) {
                StartColorFade(&mgr->mOutlineFades[i], data_020dc6ac[i].mSecondColor, 30,
                               data_020dc6ac[i].mFadeFrameCount);
            } else {
                StartColorFade(&mgr->mOutlineFades[i], data_020dc6ac[i].mFirstColor, 30,
                               data_020dc6ac[i].mFadeFrameCount);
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

void Character::func_v2(CollCommon *a) {}

Vec3 *Character::GetShapePosition() {
    return &mCollisionPos;
}

Vec3 *Character::GetShapeVelocity() {
    return &mCharacterVelocity;
}

s32 Character::GetShapeExtent() {
    return (s32) (((s64) mBodyRadius * (s64) mBodyRadiusScale + 0x800) >> 12);
}

Vec3 *Character::vfunc_08() {
    return &mPos;
}

s32 GetDefaultCollisionScale() {
    return 0x1000;
}

s32 GetDefaultCollisionFlag() {
    return 1;
}

void TPTarget::UpdateTouchArea() {}

s32 TPTarget::func_v4(s32 a, s32 b) {
    return 0;
}

s32 TPTargetCharacter::func_v3() {
    return mTouchOwner;
}

void TPTargetCharacter::func_v2(s32 a) {
    mTouchOwner = a;
}

s32 Character::IsBusy() {
    return 0;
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

void Character::StopCaptureReaction(s32 a) {}

void Character::StartCaptureReaction() {}

void Character::func_020024e0(s32 a) {}

s32 Character::func_020024dc() {
    return 1;
}

s32 Character::StartLaunchToward(Vec3 *a) {
    return 0;
}

s32 Character::StopAndEnterState17() {
    return 0;
}

s32 Character::func_020024d0(s32 a) {
    return 0;
}

s32 Character::EndStateHold(Character *a) {
    return 0;
}

s32 Character::EndStateHoldAndRemove(Character *a) {
    return 0;
}

s32 Character::StopAndEnterState14() {
    return 0;
}

s32 Character::HoldInState13() {
    return 0;
}

s32 Character::RequestSpawnMapChange(s32 a) {
    return 0;
}

s32 Character::StopAndEnterState11(s32 a, s32 b) {
    return 0;
}

s32 Character::func_020024b4(s32 a) {
    return 0;
}

void Character::func_020024b0() {}

void Character::ApplyHitArea(HitArea *a) {}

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

Vec3 Character::func_02002434() {
    Vec3 offset;
    SetVec(&offset, 0, 0x4000, 0);
    return offset;
}

void Character::UpdateMoveInput() {}

void Character::func_0200242c() {}

void Character::func_02002428() {}

void Character::func_02002424() {}

void Character::func_02002420(s32 a, s32 b, s32 c) {}

void Character::func_0200241c(s32 a, s32 b) {}

s32 Character::func_02002418(s32 a, s32 b, s32 c) {
    return 0;
}

void Character::func_02002414(s32 a, s32 b, s32 c) {}

s32 Character::func_02002410() {
    return 0;
}

s32 Character::HasMapIcon() {
    return 0;
}

s32 Character::HasEnteredState115() {
    return 0;
}

void Character::func_02002404() {}

void Character::func_02002400() {}

ObjDescEntry **Character::GetObjDescs() {
    return NULL;
}

s32 Character::GetHelpDoneScriptId(s32 a, s32 b, s32 c) {
    return 0;
}

void Character::SetHelpDoneScriptId(s32 a) {}

void Character::SetAnimUpdatesEnabled(s32 isSet) {
    if (isSet != 0) {
        mCharacterFlags |= 0x800;
    } else {
        mCharacterFlags &= ~0x800;
    }
}

s32 Character::func_020023c4() {
    return 1;
}

s32 Character::func_020023c0() {
    return 0;
}

void Character::func_020023b8() {
    UpdateCharacterTintAndEffects((UnkStruct_02007bc4 *) this);
}

Vec3 Character::GetTargetPoint() {
    return *vfunc_08();
}
