#include "main/code_0200405c.h"
#include "main/code_02004238.h"
#include "main/code_02040018.h"
#include "main/code_020567c4.h"
#include "main/code_02096248.h"
#include "main/code_02002398.h"
#include "main/code_02045bc0.h"

#pragma thumb on

void SetCharacterScriptHidden(Character *character, s32 hidden) {
    s32 wasHidden;
    if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
        wasHidden = 1;
    } else {
        wasHidden = 0;
    }
    if (hidden != 0) {
        character->mCharacterFlags |= CHARACTER_FLAG_SCRIPT_HIDDEN;
    } else {
        character->mCharacterFlags &= ~CHARACTER_FLAG_SCRIPT_HIDDEN;
    }
    if (character->GetCharacterKind() == 3 || character->GetCharacterKind() == 4) {
        s32 isHidden;
        if ((character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0) {
            isHidden = 1;
        } else {
            isHidden = 0;
        }
        if (wasHidden != isHidden) {
            if (hidden != 0) {
                if (character->IsHiddenOutOfPlay() == FALSE) {
                    character->EnterOutOfPlayState();
                }
            } else {
                if (character->IsHiddenOutOfPlay() != FALSE) {
                    character->LeaveOutOfPlayState();
                }
            }
        }
    }
    RefreshCharacterTouchable(character);
}

void SetCharacterHidden(Character *character, s32 hidden) {
    if (hidden != 0) {
        character->mCharacterFlags |= CHARACTER_FLAG_HIDDEN;
    } else {
        character->mCharacterFlags &= ~CHARACTER_FLAG_HIDDEN;
    }
    RefreshCharacterTouchable(character);
}

static inline ScreenPoint GetTPTargetScreenPosition(Character *character) {
    ScreenPoint position;
    position.mX = character->TPTarget::mScreenX;
    position.mY = character->TPTarget::mScreenY;
    return position;
}

BOOL IsCharacterOnScreen(Character *character) {
    ScreenPoint position;
    s32 extent;
    s32 top;
    s32 bottom;
    s32 left;
    s32 right;
    if ((character->mCharacterFlags & CHARACTER_FLAG_ALWAYS_ON_SCREEN) != 0) {
        return TRUE;
    }
    if ((character->TPTarget::mTouchFlags & 1) > 0) {
        position = GetTPTargetScreenPosition(character);
    } else {
        position = GetMapScreenPosition(&character->MapAccess::mAccessMap, character->GetPosition());
    }
    if (character->TPTarget::mTouchShape == TOUCH_SHAPE_ROUND) {
        extent = character->TPTarget::mTouchExtent;
        top = position.mY - extent;
        bottom = position.mY + extent;
        left = position.mX - extent;
        right = position.mX + extent;
    } else if (character->TPTarget::mTouchShape == TOUCH_SHAPE_RECT) {
        extent = character->TPTarget::mTouchExtentY;
        top = position.mY - extent;
        bottom = position.mY + extent;
        extent = character->TPTarget::mTouchExtentX;
        left = position.mX - extent;
        right = position.mX + extent;
    } else {
        return FALSE;
    }
    if (bottom > 24 && top < 176 && right > 8 && left < 248) {
        return TRUE;
    }
    return FALSE;
}
