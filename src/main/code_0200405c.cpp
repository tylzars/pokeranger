#include "main/code_0200405c.h"
#include "main/code_02004238.h"
#include "main/code_02040018.h"
#include "main/code_020567c4.h"
#include "main/code_02096248.h"
#include "main/code_02002398.h"

#pragma thumb on

void SetCharacterScriptHidden(Character *character, s32 hidden) {
    s32 wasHidden;
    if ((character->mCharacterFlags & 0xe000) != 0) {
        wasHidden = 1;
    } else {
        wasHidden = 0;
    }
    if (hidden != 0) {
        character->mCharacterFlags |= 0x4000;
    } else {
        character->mCharacterFlags &= 0xffffbfff;
    }
    if (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4) {
        s32 isHidden;
        if ((character->mCharacterFlags & 0xe000) != 0) {
            isHidden = 1;
        } else {
            isHidden = 0;
        }
        if (wasHidden != isHidden) {
            if (hidden != 0) {
                if (character->HasEnteredState115() == 0) {
                    character->func_02002400();
                }
            } else {
                if (character->HasEnteredState115() != 0) {
                    character->func_02002404();
                }
            }
        }
    }
    RefreshCharacterTouchable(character);
}

void SetCharacterHidden(Character *character, s32 hidden) {
    if (hidden != 0) {
        character->mCharacterFlags |= 0x8000;
    } else {
        character->mCharacterFlags &= 0xffff7fff;
    }
    RefreshCharacterTouchable(character);
}

static inline Unk02040018F GetTPTargetScreenPosition(Character *character) {
    Unk02040018F position;
    position.mUnk_00 = character->TPTarget::mScreenX;
    position.mUnk_04 = character->TPTarget::mScreenY;
    return position;
}

BOOL IsCharacterOnScreen(Character *character) {
    Unk02040018F position;
    s32 extent;
    s32 top;
    s32 bottom;
    s32 left;
    s32 right;
    if ((character->mCharacterFlags & 0x800000) != 0) {
        return TRUE;
    }
    if ((character->TPTarget::mTouchFlags & 1) > 0) {
        position = GetTPTargetScreenPosition(character);
    } else {
        position = GetMapScreenPosition(&character->MapAccess::mUnk_00, character->vfunc_08());
    }
    if (character->TPTarget::mTouchShape == 0) {
        extent = *(s32 *) &character->TPTarget::mTouchExtentX;
        top = position.mUnk_04 - extent;
        bottom = position.mUnk_04 + extent;
        left = position.mUnk_00 - extent;
        right = position.mUnk_00 + extent;
    } else if (character->TPTarget::mTouchShape == 1) {
        extent = character->TPTarget::mTouchExtentY;
        top = position.mUnk_04 - extent;
        bottom = position.mUnk_04 + extent;
        extent = character->TPTarget::mTouchExtentX;
        left = position.mUnk_00 - extent;
        right = position.mUnk_00 + extent;
    } else {
        return FALSE;
    }
    if (bottom > 24 && top < 176 && right > 8 && left < 248) {
        return TRUE;
    }
    return FALSE;
}
