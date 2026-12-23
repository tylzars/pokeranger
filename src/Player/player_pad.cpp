#include "Weather/map_weather_and_scroll_paths.h"
#include "Player/player_pad.h"
#include "Player/player.h"
#include "Memory/new_and_delete.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Character/character_mgr.h"
#include "Character/character.h"
#include "Menu/menu_screens.h"
#include "Math/vector_resize.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Mode/mode_mgr_classes.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

PlayerData::~PlayerData() {
    FreeBlock(mPlayerFile);
    FreeBlock(mMyCharFile);
    gPlayerData = NULL;
}

// Always false, so the faster walk on a held key never runs.
BOOL IsFastWalkEnabled() {
    return FALSE;
}

static inline InputState *GetPlayerKeyState(PlayerPad *pad) {
    return &gInputMgr->mPlayerPadInputs[gGameData->mPlayerInputIndices[pad->mPlayerIndex]];
}

// Turns the pad keys or the stylus position into this call's move.
void PlayerPad::UpdateControl(Character *owner) {
    Character *character = owner;
    ScreenPoint screenPosCopy;
    ScreenPoint screenPos;
    Vec3 direction;
    s32 pressed;
    s32 held;
    s32 screenY;
    s32 screenX;
    s32 unused1;
    s32 unused2;
    s32 length;
    s32 i;
    InputState *keys;
    BOOL isKeyActive;
    Map *map;
    ScreenPoint *screenPosPtr;
    u16 touchY;
    SetVec(&direction, 0, 0, 0);
    pressed = GetPressedKeys(GetPlayerKeyState(this)) & KEY_TOUCH;
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetPressedKeys(keys) & GetUpKeyMask(keys)) != 0;
    pressed |= (isKeyActive) ? (KEY_UP) : (0);
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetPressedKeys(keys) & GetDownKeyMask(keys)) != 0;
    pressed |= (isKeyActive) ? (KEY_DOWN) : (0);
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetPressedKeys(keys) & GetLeftKeyMask(keys)) != 0;
    pressed |= (isKeyActive) ? (KEY_LEFT) : (0);
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetPressedKeys(keys) & GetRightKeyMask(keys)) != 0;
    pressed |= (isKeyActive) ? (KEY_RIGHT) : (0);
    held = GetHeldKeys(GetPlayerKeyState(this)) & KEY_TOUCH;
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetHeldKeys(keys) & GetUpKeyMask(keys)) != 0;
    held |= (isKeyActive) ? (KEY_UP) : (0);
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetHeldKeys(keys) & GetDownKeyMask(keys)) != 0;
    held |= (isKeyActive) ? (KEY_DOWN) : (0);
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetHeldKeys(keys) & GetLeftKeyMask(keys)) != 0;
    held |= (isKeyActive) ? (KEY_LEFT) : (0);
    keys = GetPlayerKeyState(this);
    isKeyActive = (GetHeldKeys(keys) & GetRightKeyMask(keys)) != 0;
    held |= (isKeyActive) ? (KEY_RIGHT) : (0);
    mSteeredByTouch = FALSE;
    if (held != 0 && (mIgnoresHeldDirections != 0 || (held & (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN)) == 0)) {
        if (mPrevHeldKeys == 0 && (pressed & held) == 0) {
            if (mKeepHeldInput != 0) {
                mKeepHeldInput = FALSE;
                mHeldInputIgnored = FALSE;
            } else {
                mHeldInputIgnored = TRUE;
            }
        }
    } else {
        mKeepHeldInput = FALSE;
        mHeldInputIgnored = FALSE;
        mIgnoresHeldDirections = FALSE;
    }
    if (mHeldInputIgnored != 0) {
        held = 0;
    }
    if ((held & KEY_TOUCH) != 0) {
        map = character->mAccessMap;
        if (map != NULL) {
            Vec3 *position = character->GetPosition();
            screenY = position->z - map->mLookAtInMap.z - map->mOrigin.z >> 9;
            screenX = position->y - map->mLookAtInMap.y - map->mOrigin.y >> 9;
            screenY = screenY - screenX;
            screenX = (position->x - map->mLookAtInMap.x - map->mOrigin.x >> 9) + 0x80;
            screenPos.mX = screenX;
            screenPosPtr = (ScreenPoint *) (&screenPos);
            screenY = screenY + 0x60;
            screenPosPtr->mY = screenY;
            screenPosCopy.mX = screenX;
            ((ScreenPoint *) (&screenPosCopy))->mY = screenY;
            touchY = gInputMgr->mInput.mTouchY;
            direction.x = gInputMgr->mInput.mTouchX - screenX << 12;
            direction.y = -(touchY - screenY) << 12;
            mSteeredByTouch = TRUE;
        }
    } else {
        if ((held & KEY_UP) != 0) {
            direction.y = 0x1000;
        } else if ((held & KEY_DOWN) != 0) {
            direction.y = -0x1000;
        }
        if ((held & KEY_RIGHT) != 0) {
            direction.x = 0x1000;
        } else if ((held & KEY_LEFT) != 0) {
            direction.x = -0x1000;
        }
    }
    if (direction.x == 0 && direction.y == 0) {
        mMoveX = 0;
        mMoveY = 0;
    } else {
        length = 0x1020;
        if (IsFastWalkEnabled() != FALSE && (held & KEY_R) != 0) {
            length = length << 3;
        }
        NormalizeVecXY(&direction);
        ScaleVec(&direction, length);
        mMoveX = direction.x;
        mMoveY = direction.y;
    }
    if (mKeyChangeTimer != 0) {
        mKeyChangeTimer = mKeyChangeTimer - 1;
        if (mKeyChangeTimer == 0) {
            mKeyChangeCount = 0;
            mUnk_1c = FALSE;
        }
    }
    if (held != 0 && (held ^ mCountedKeys) != 0) {
        if (mKeyChangeCount == 2) {
            mUnk_1c = TRUE;
        } else {
            mKeyChangeCount = mKeyChangeCount + 1;
        }
        mCountedKeys = held;
        mKeyChangeTimer = 20;
    }
    gModeMgr->SetHpGaugeEnabled(held == 0);
    mPrevHeldKeys = held;
}

// Sets the move of a party member that walks to its follow position.
void SteerToFollowPosition(PlayerPad *control, Player *follower, s32 partyIndex, s32 order) {
    BOOL needsFallback;
    s32 memberIndex;
    s32 distance;
    s32 spacing;
    s32 turn;
    s32 heading;
    spacing = order << 13;
    if (spacing < 0) {
        spacing = 0;
    }
    Vec3 followerPos = *follower->GetPosition();
    Vec3 toTarget;
    memberIndex = follower->GetMemberIndex();
    if (gGameData->mParties[partyIndex].IsMemberTrailClear(memberIndex) == FALSE) {
        needsFallback = TRUE;
    } else {
        needsFallback = FALSE;
    }
    gGameData->mParties[partyIndex].GetFlyingTrailPosition(memberIndex, &control->mFollowPoint);
    if (needsFallback != 0 || IsProbePointFree(*follower, &control->mFollowPoint) == FALSE) {
        gGameData->mParties[follower->GetCharacterPartyIndex()].GetFlyingTrailPosition(memberIndex,
                                                                                       &control->mFollowPoint);
    }
    control->mFollowDistanceOffset = spacing;
    control->mUnk_2c = FALSE;
    control->mUnk_2d = FALSE;
    control->mFollowPoint.y = 0;
    toTarget.x = control->mFollowPoint.x;
    toTarget.y = control->mFollowPoint.y;
    toTarget.z = control->mFollowPoint.z;
    SubtractVec(&toTarget, &followerPos);
    distance = VEC_Mag(&toTarget);
    if (control->mFollowMoving != 0) {
        if (distance < 0x800) {
            control->mFollowMoving = FALSE;
        }
    } else if (distance > 0xc00) {
        control->mFollowMoving = TRUE;
        control->mUnk_2b = TRUE;
    }
    heading = FX_Atan2(-toTarget.x, -toTarget.z);
    turn = heading - follower->GetHeading();
    if (turn > RADIANS_HALF_TURN) {
        turn = turn - RADIANS_FULL_TURN;
    } else if (turn < -RADIANS_HALF_TURN) {
        turn = turn + RADIANS_FULL_TURN;
    }
    if (control->mFollowMoving == 0) {
        control->mMoveX = 0;
        control->mMoveY = 0;
    } else {
        if (turn < 0) {
            turn = -turn;
        }
        if (turn > RADIANS_QUARTER_TURN) {
            ResizeVec(&toTarget, 0x2aa);
            control->mMoveX = toTarget.x;
            control->mMoveY = -toTarget.z;
        } else {
            if (control->mUnk_2d == 0) {
                distance = control->mFollowDistanceOffset + distance - spacing;
            }
            if (distance > 0x6000) {
                ResizeVec(&toTarget, 0x1400);
            } else if (distance > 0xc00) {
                ResizeVec(&toTarget, 0x1020);
            } else {
                ResizeVec(&toTarget, 0x955);
            }
            control->mMoveX = toTarget.x;
            control->mMoveY = -toTarget.z;
        }
    }
}

BOOL PlayerPad::IsDone() {
    return FALSE;
}

inline PlayerPad::~PlayerPad() {}
