#include "main/code_02004238.h"
#include "main/code_01ff8000.h"
#include "main/code_02003260.h"
#include "main/code_02007010.h"
#include "main/code_020071b0.h"
#include "main/code_020043f4.h"
#include "main/code_02006fc8.h"
#include "main/code_02002398.h"

#pragma thumb on

void UpdateCharacterInView(Character *character) {
    if (character->IsPointInView(character->GetPosition(), character->mViewExtent) != FALSE) {
        character->mCharacterFlags &= ~CHARACTER_FLAG_OUT_OF_VIEW;
    } else {
        character->mCharacterFlags |= CHARACTER_FLAG_OUT_OF_VIEW;
    }
}

void Character::Draw() {
    u16 color;
    Vec3 *positionPtr;
    Billboard::Draw();
    if ((mCharacterFlags & CHARACTER_FLAGS_OUTLINES) != 0) {
        s32 outlinePalette = GetCharacterOutlinePalette(this);
        if (outlinePalette != 0) {
            mPaletteOverride = outlinePalette;
            positionPtr = &mBillboardPos;
            Vec3 position = *positionPtr;
            Vec3 offsetPosition = position;
            color = GetBillboardColor(*this);
            SetBillboardColor(*this, 0x7fff);
            mOutlineOffset = gCharacterMgr->mOutlineOffset;
            offsetPosition.x = offsetPosition.x + mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            offsetPosition.x = position.x;
            offsetPosition.y = position.y;
            offsetPosition.z = position.z;
            offsetPosition.y = offsetPosition.y + mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            offsetPosition.x = position.x;
            offsetPosition.y = position.y;
            offsetPosition.z = position.z;
            offsetPosition.x = offsetPosition.x - mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            offsetPosition.x = position.x;
            offsetPosition.y = position.y;
            offsetPosition.z = position.z;
            offsetPosition.y = offsetPosition.y - mOutlineOffset;
            SetBillboardPosition(*this, offsetPosition);
            Billboard::Draw();
            SetBillboardColor(*this, color);
            mPaletteOverride = 0;
            SetBillboardPosition(*this, position);
        }
    }
}

void RefreshCharacterTouchable(Character *character) {
    if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        character->TPTarget::mTouchFlags &= ~2;
    } else {
        character->TPTarget::mTouchFlags |= 2;
    }
}
