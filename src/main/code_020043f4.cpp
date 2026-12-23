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

void Character::func_0200465c() {
    mUnk_390.x = mPos.x;
    mUnk_390.y = mPos.y;
    mUnk_390.z = mPos.z;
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
    if ((mCharacterFlags & 0x400) != 0) {
        if (GetCharacterKind() != 3 && GetCharacterKind() != 4 && mAnimWritten == 0) {
            prevAnimIndex = mFacing;
            animIndex = GetDirectionAnimIndex(prevAnimIndex, GetHeading(), mFacingMode);
            if (animIndex != mFacing) {
                func_02003d04((Unk02003260A *) this, animIndex, 0);
            }
        }
        billboard = (Billboard *) ((u8 *) this + 8);
        AdvanceBillboardAnim(billboard);
        AdvancePaletteAnim(this);
    }
}

void Character::UpdateBillboardPosition() {
    SetBillboardPosition((u8 *) this + 8, &mPos);
}

void Character::DrawCharacter() {
    if ((mCharacterFlags & 0xe000) == 0) {
        SetZSortPolygonAttr((ZSort *) ((u8 *) this + 8), 0, 0, 3, 0, mAlpha, 0);
        SetBillboardColor((u8 *) this + 8, 0x7fff);
        DrawOrAddZSort((u8 *) this + 8, vfunc_08()->z, 3);
    }
}

s32 GetCharacterOutlinePalette(Character *character) {
    u32 flags = character->mCharacterFlags;
    s32 kind;
    if ((flags & 0x80) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[2]);
    }
    if ((flags & 0x100) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[3]);
    }
    if ((flags & 0x20) != 0) {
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
    if ((flags & 0x40) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[1]);
    }
    if ((flags & 0x200) != 0) {
        return GetVramPaletteOffset(&gCharacterMgr->mOutlinePaletteVram[4]);
    }
    return 0;
}

s32 Character::IsPointInView(Vec3 *position, s32 radius) {
    if (MapAccess::mUnk_00 != 0) {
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
        if (IsSpanInMapView(MapAccess::mUnk_00, &maxCorner, &minCorner) == 0) {
            return 0;
        }
    }
    return 1;
}
