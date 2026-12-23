#include "main/code_020043f4.h"
#include "main/code_02040018.h"
#include "main/code_01ff8000.h"
#include "main/code_02003260.h"
#include "main/code_02005214.h"
#include "main/code_02006fc8.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_02047210.h"
#include "main/code_02040018.h"
#include "main/code_02002398.h"
#include "main/code_02007bc4.h"
#include "main/code_02005fe8.h"

#pragma thumb on

void Character::UpdateCollisionPosition() {
    mCollisionPos.x = mPos.x + mBodyOffsetX;
    mCollisionPos.y = mPos.y + mBodyOffsetY;
    mCollisionPos.z = mPos.z + mBodyOffsetZ;
}

void Character::UpdateMovement() {
    mPrevPos.x = mPos.x;
    mPrevPos.y = mPos.y;
    mPrevPos.z = mPos.z;
    mCharacterVelocity.x += mAddedVelocityX;
    mCharacterVelocity.y += mAddedVelocityY;
    mCharacterVelocity.z += mAddedVelocityZ;
    mAddedVelocityZ = 0;
    mAddedVelocityY = mAddedVelocityZ;
    mAddedVelocityX = mAddedVelocityY;
    mPos.x += mCharacterVelocity.x;
    mPos.y += mCharacterVelocity.y;
    mPos.z += mCharacterVelocity.z;
}

void Character::UpdateAnim() {
    Billboard *billboard;
    s32 animIndex;
    u32 prevAnimIndex;
    if ((mCharacterFlags & CHARACTER_FLAG_ANIM_ADVANCES) != 0) {
        if (GetCharacterKind() != 3 && GetCharacterKind() != 4 && mAnimWritten == 0) {
            prevAnimIndex = mFacing;
            animIndex = GetDirectionAnimIndex(prevAnimIndex, GetHeading(), mFacingMode);
            if (animIndex != mFacing) {
                SetCharacterAnim(this, animIndex, FALSE);
            }
        }
        billboard = &(Billboard &) *this;
        AdvanceBillboardAnim(billboard);
        AdvancePaletteAnim(this);
    }
}

void Character::UpdateBillboardPosition() {
    SetBillboardPosition(*this, mPos);
}

void Character::DrawCharacter() {
    if ((mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
        SetZSortPolygonAttr(*this, 0, 0, 3, 0, mAlpha, 0);
        SetBillboardColor(*this, 0x7fff);
        DrawOrAddZSort(*this, GetPosition()->z, 3);
    }
}

s32 GetCharacterOutlinePalette(Character *character) {
    u32 flags = character->mCharacterFlags;
    s32 kind;
    if ((flags & CHARACTER_FLAG_ORANGE_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[2]);
    }
    if ((flags & CHARACTER_FLAG_GREEN_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
    }
    if ((flags & CHARACTER_FLAG_KIND_OUTLINE) != 0) {
        kind = character->GetShownKind();
        if (kind == 4 || kind == 0) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[1]);
        }
        if (kind == 5) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        if (kind == 6) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        if (kind == 2) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        if ((character->mCharacterFlags & 0x80000) != 0) {
            return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
        }
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[0]);
    }
    if ((flags & CHARACTER_FLAG_CYAN_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[1]);
    }
    if ((flags & CHARACTER_FLAG_PURPLE_OUTLINE) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[4]);
    }
    return 0;
}

BOOL Character::IsPointInView(Vec3 *position, s32 radius) {
    if (MapAccess::mAccessMap != 0) {
        Vec3 center = *position;
        Vec3 maxCorner;
        Vec3 minCorner;
        if (radius > 0) {
            maxCorner.x = center.x + radius;
            maxCorner.y = center.y;
            maxCorner.z = center.z + radius;
            minCorner.x = center.x - radius;
            minCorner.y = center.y;
            minCorner.z = center.z - radius;
        } else {
            maxCorner.x = center.x + 0x3000;
            maxCorner.y = center.y;
            maxCorner.z = center.z + 0x3000;
            minCorner.x = center.x - 0x3000;
            minCorner.y = center.y;
            minCorner.z = center.z - 0x3000;
        }
        if (IsSpanInMapView(MapAccess::mAccessMap, &maxCorner, &minCorner) == FALSE) {
            return FALSE;
        }
    }
    return TRUE;
}
