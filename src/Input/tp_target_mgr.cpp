#include "Input/tp_target.h"
#include "Input/tp_target_and_mgr_classes.h"
#include "Input/tp_target_list.h"
#include "Player/player_states_and_movement.h"
#include "Player/player.h"
#include "Input/tp_target_drag_and_priority.h"
#include "Save/game_data.h"
#include "Character/control_remove.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_mgr.h"
#include "Math/vector_arithmetic.h"
#include "Character/character_handle_set.h"
#include "types.h"
#include "Input/input_key_getters.h"
#include "Input/input_mgr_and_random_player_id.h"

#pragma thumb off

TPTarget::TPTarget()
    : mNextTPTarget(NULL), mPrevTPTarget(0), mTouchFlags(TOUCH_TARGET_FLAG_KEY_AHEAD), mTouchShape(TOUCH_SHAPE_ROUND),
      mTouchPriority(6), mScreenX(-1), mScreenY(-1), mTouchDepth(0) {
    mTouchExtent = 0;
    mTouchExtentX = 0;
    mTouchExtentY = 0;
}

static TPTargetMgr *gTPTargetList;

TPTarget::~TPTarget() {
    SetTouchListed(*this, FALSE);
}

void SetTouchListed(TPTarget &object, BOOL listed) {
    if ((object.mTouchFlags & TOUCH_TARGET_FLAG_LISTED) > 0) {
        if (listed == 0) {
            UnlinkTPTarget(gTPTargetList, &object);
        }
    } else if (listed != 0) {
        LinkTPTarget(gTPTargetList, &object);
    }
    if (listed != 0) {
        object.mTouchFlags |= TOUCH_TARGET_FLAG_LISTED;
    } else {
        object.mTouchFlags &= ~TOUCH_TARGET_FLAG_LISTED;
    }
}

static const Vec4 gTouchStateOrthoBounds = {-0x1000, 0x1000, 0x1000, -0x1000};

static const s32 gAheadDistances[5] = {0x2000, 0x3000, 0x4000, 0x5000, 0x6000};

inline PlayerTouchState::~PlayerTouchState() {}

TPTargetMgr::TPTargetMgr() : mHead(NULL) {
    s32 i;
    gTPTargetList = this;
    mPlayerStates[0].mKeyTouchLatch = FALSE;
    mPlayerStates[0].mDragStarted = TRUE;
    mPlayerStates[0].mDragVisible = TRUE;
    mPlayerStates[0].mDragEnabled = FALSE;
    mPlayerStates[0].mTouchBlockLatch = FALSE;
    mPlayerStates[0].mUnk_03 = 0;
    mPlayerStates[0].mPriorityLimit = 6;
    for (i = 0; i < 7; i++) {
        mPlayerStates[0].mPriorityEnabled[i] = TRUE;
    }
    SetDragHidden(0, mPlayerStates[0].mDragEnabled == 0);
}

PlayerTouchState::PlayerTouchState() : mUnk_14(0), mUnk_15(0), mUnk_16(0) {
    Vec3 zeroVec = {0, 0, 0};
    mUnk_68 = zeroVec;
    Vec3 *source = &mUnk_68;
    mUnk_5c = *source;
    Vec4 bounds = gTouchStateOrthoBounds;
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = bounds.x;
    mCamera.mBottom = bounds.y;
    mCamera.mFovSinOrLeft = bounds.z;
    mCamera.mFovCosOrRight = bounds.wComponent;
    mPressedHandle.mCharacter = 0;
}

TPTargetMgr::~TPTargetMgr() {
    gTPTargetList = NULL;
}

static inline s32 FindInputPartyIndex(GameData *gameData, s32 player) {
    s32 i;
    for (i = 0; i < gameData->mPlayerCount; i++) {
        if (player == gameData->mPlayerInputIndices[i]) {
            return i;
        }
    }
    return 1;
}

// Finds the target that takes a touch, trying those it lands on by priority and depth; one mode skips that test.
TPTarget *FindTouchedObject(TPTargetMgr *mgr, ScreenPoint *point, s32 mode, s32 player, BOOL ignorePoint,
                            u8 aheadSearch) {
    TPTarget *candidates[16];
    TPTarget *candidate;
    s32 i;
    s32 count;
    TPTarget *object;
    s32 remaining;
    s32 j;
    s32 best;
    s32 priority;
    s32 bestPriority;
    i = FindInputPartyIndex(gGameData, player);
    for (object = mgr->mHead, count = 0; object != NULL; object = object->mNextTPTarget) {
        if ((object->mTouchFlags & TOUCH_TARGET_FLAG_TOUCHABLE) > 0) {
            if (IsPriorityAllowed(*mgr, player, object->mTouchPriority)) {
                if (ignorePoint != 0) {
                    if ((object->mTouchFlags & TOUCH_TARGET_FLAG_MENU_KEY) <= 0) {
                        continue;
                    }
                } else {
                    if (aheadSearch != 0 && (object->mTouchFlags & TOUCH_TARGET_FLAG_KEY_AHEAD) <= 0) {
                        continue;
                    }
                    if (object->mTouchShape == TOUCH_SHAPE_ROUND) {
                        if ((object->mScreenX - point->mX) * (object->mScreenX - point->mX) +
                                (object->mScreenY - point->mY) * (object->mScreenY - point->mY) >
                            object->mTouchExtent * object->mTouchExtent) {
                            continue;
                        }
                    } else if (object->mTouchShape == TOUCH_SHAPE_RECT) {
                        s32 offsetX = object->mScreenX - point->mX;
                        s32 offsetY = object->mScreenY - point->mY;
                        if (offsetX < 0) {
                            offsetX = -offsetX;
                        }
                        if (offsetX > object->mTouchExtentX) {
                            continue;
                        }
                        if (offsetY < 0) {
                            offsetY = -offsetY;
                        }
                        if (offsetY > object->mTouchExtentY) {
                            continue;
                        }
                    } else if (object->mTouchShape == TOUCH_SHAPE_CUSTOM) {
                        if (object->ContainsPoint(point->mX, point->mY) == FALSE) {
                            continue;
                        }
                    } else {
                        continue;
                    }
                }
                candidates[count++] = object;
                if (count == 16) {
                    break;
                }
            }
        }
    }
    if (count > 0) {
        for (remaining = count; remaining > 0;) {
            best = -1;
            for (j = 0; j < count; j++) {
                candidate = candidates[j];
                if (candidate != NULL) {
                    if (best == -1 ||
                        (bestPriority = candidates[best]->mTouchPriority) > (priority = candidate->mTouchPriority) ||
                        (bestPriority == priority && candidates[best]->mTouchDepth < candidate->mTouchDepth)) {
                        best = j;
                    }
                }
            }
            if (best == -1) {
                break;
            }
            candidate = candidates[best];
            if (candidate->TryTouch(i, mode)) {
                return candidate;
            }
            candidates[best] = NULL;
            remaining--;
        }
    }
    return NULL;
}

static inline ScreenPoint MakeScreenPoint(s32 x, EnumInt y) {
    ScreenPoint point;
    point.mX = x;
    point.mY = y;
    return point;
}

// The screen point some way in front of the party leader, for touching without the stylus.
BOOL GetScreenPointAhead(s32 partyIndex, ScreenPoint *outPoint, s32 distance) {
    s32 heading;
    s32 snapped;
    Player *character = GetMemberCharacter(&gGameData->mParties[partyIndex], 0);
    Map *map;
    s32 sine;
    if (character == NULL) {
        return FALSE;
    }
    if (character->GetCharacterKind() != 1) {
        return FALSE;
    }
    if (character->mControl != NULL) {
        return FALSE;
    }
    map = character->mAccessMap;
    if (map == NULL) {
        return FALSE;
    }
    // The heading is snapped to the nearest of eight directions.
    heading = character->GetHeading();
    if (heading < 0) {
        heading += RADIANS_FULL_TURN;
    }
    if (heading < 0x648) {
        snapped = 0;
    } else if (heading < 0x12d9) {
        snapped = RADIANS_EIGHTH_TURN;
    } else if (heading < 0x1f6a) {
        snapped = RADIANS_QUARTER_TURN;
    } else if (heading < 0x2bfb) {
        snapped = 0x25b3;
    } else if (heading < 0x388c) {
        snapped = RADIANS_HALF_TURN;
    } else if (heading < 0x451d) {
        snapped = 0x3ed5;
    } else if (heading < 0x51ae) {
        snapped = 0x4b66;
    } else if (heading < 0x5e3f) {
        snapped = 0x57f7;
    } else {
        snapped = 0;
    }
    Vec3 aheadPos = *character->GetPosition();
    sine = -LookupSin(snapped);
    aheadPos.x += distance * sine >> 12;
    aheadPos.z += distance * -LookupCos(snapped) >> 12;
    ScreenPoint screenPoint =
        MakeScreenPoint((aheadPos.x - map->mLookAtInMap.x - map->mOrigin.x >> 9) + 128,
                        (EnumInt) ((aheadPos.z - map->mLookAtInMap.z - map->mOrigin.z >> 9) -
                                   (aheadPos.y - map->mLookAtInMap.y - map->mOrigin.y >> 9) + 96));
    *outPoint = screenPoint;
    outPoint->mY -= 12;
    return TRUE;
}

BOOL IsPlayerMenuOpenAllowed(TPTargetMgr *mgr, s32 player) {
    GameData *gameData = gGameData;
    Player *character;
    s32 i;
    i = FindInputPartyIndex(gameData, player);
    character = GetPlayerCharacter(&gameData->mParties[i]);
    if (character != NULL) {
        if (IsMenuOpenAllowed(character) != FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL IsPlayerTouchAllowed(TPTargetMgr *mgr, s32 player) {
    GameData *gameData;
    Player *character;
    s32 i;
    if (mgr->mPlayerStates[player].mTouchBlockLatch != 0) {
        return FALSE;
    }
    gameData = gGameData;
    i = FindInputPartyIndex(gameData, player);
    character = GetPlayerCharacter(&gameData->mParties[i]);
    if (character != NULL) {
        if (IsTouchAllowed(character) != FALSE) {
            return TRUE;
        }
    }
    return FALSE;
}
struct TempScreenPoint : ScreenPoint {
    TempScreenPoint() {}
    ~TempScreenPoint() {}
};

BOOL DispatchTouch(TPTargetMgr *mgr, s32 player, ScreenPoint *point, u32 pressed, u32 down, u32 released,
                   u8 ignorePoint, u8 aheadSearch) {
    BOOL handled = FALSE;
    TempScreenPoint originCopy;
    TempScreenPoint pointCopy;
    TempScreenPoint originPoint;
    TempScreenPoint objectPoint;
    GameData *gameData = gGameData;
    s32 i = 0;
    s32 playerCount = gameData->mPlayerCount;
    for (; i < playerCount; i++) {
        if (player == gameData->mPlayerInputIndices[i]) {
            break;
        }
    }
    if (pressed != 0) {
        TPTarget *pressedHit = FindTouchedObject(mgr, point, 0, player, ignorePoint, aheadSearch);
        s32 result = mgr->OnTouchPressed(player, point, pressedHit);
        handled = (result & 2) != 0;
        if ((result & 1) != 0 && IsDragEnabled(mgr, player) != FALSE) {
            Vec3 pressPos;
            mgr->mPlayerStates[player].mPressedObject = pressedHit;
            if (pressedHit != NULL) {
                SetCharacterHandle(&mgr->mPlayerStates[player].mPressedHandle, pressedHit->GetTouchOwner());
                objectPoint.mX = pressedHit->mScreenX;
                objectPoint.mY = pressedHit->mScreenY;
                pointCopy = objectPoint;
                point->mX = pointCopy.mX;
                point->mY = pointCopy.mY;
            }
            SetVec(&pressPos, point->mX << 12, point->mY << 12, 0);
            mgr->SetDragLocked(player, FALSE);
            mgr->SetDragStartPoint(player, &pressPos);
            mgr->SetDragEndPoint(player, &pressPos);
            mgr->mPlayerStates[player].mDragStarted = FALSE;
        }
    } else if (down != 0) {
        TPTarget *downHit = FindTouchedObject(mgr, point, 2, player, ignorePoint, aheadSearch);
        BOOL accepted;
        Vec3 dragPos;
        handled = downHit != NULL;
        SetVec(&dragPos, point->mX << 12, point->mY << 12, 0);
        mgr->SetDragEndPoint(player, &dragPos);
        accepted = mgr->OnTouchDown(player, downHit);
        if (IsDragEnabled(mgr, player) != FALSE) {
            if (accepted != FALSE && downHit != mgr->mPlayerStates[player].mPressedObject) {
                u8 *startedFlag = &mgr->mPlayerStates[player].mDragStarted;
                if (*startedFlag == 0) {
                    mgr->StartDrag(player);
                    *startedFlag = TRUE;
                }
            }
            CharacterHandle *handle = &mgr->mPlayerStates[player].mPressedHandle;
            if (IsCharacterHandleValid(handle) != FALSE) {
                Character *pressedObject = handle->GetCharacter();
                Vec3 objectPos;
                originPoint.mX = pressedObject->mScreenX;
                originPoint.mY = pressedObject->mScreenY;
                originCopy = originPoint;
                SetVec(&objectPos, originCopy.mX << 12, originCopy.mY << 12, 0);
                mgr->SetDragStartPoint(player, &objectPos);
            }
        }
        if (accepted == FALSE) {
            u8 *startedFlag = &mgr->mPlayerStates[player].mDragStarted;
            if (*startedFlag != 0) {
                *startedFlag = FALSE;
                mgr->StopDrag(player);
            }
        }
    } else if (released != 0) {
        TPTarget *releasedHit = FindTouchedObject(mgr, point, 1, player, ignorePoint, aheadSearch);
        handled = releasedHit != NULL;
        if (mgr->OnTouchReleased(player, releasedHit) != FALSE) {
            if (IsDragEnabled(mgr, player) != FALSE && mgr->mPlayerStates[player].mDragStarted != 0) {
                mgr->FinishDrag(player);
            }
        } else {
            if (IsDragEnabled(mgr, player) != FALSE && mgr->mPlayerStates[player].mDragStarted != 0) {
                mgr->StopDrag(player);
            }
        }
        SetCharacterHandle(&mgr->mPlayerStates[player].mPressedHandle, 0);
    }
    return handled;
}
static inline s32 FindTouchPartyIndex(s32 player) {
    s32 i;
    for (i = 0; i < (*(GameData **) &gGameData)->mPlayerCount; i++) {
        if (player == (*(GameData **) &gGameData)->mPlayerInputIndices[i]) {
            return i;
        }
    }
    return 1;
}

// Reads a player's touch, or the key standing in for it, and passes it to the touch targets.
void TPTargetMgr::UpdatePlayerTouch(s32 player) {
    u32 pressed;
    u32 released;
    u32 down;
    s32 i;
    i = FindTouchPartyIndex(player);
    if (i < 1) {
        pressed = GetPressedKeys(&gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]]) & KEY_TOUCH;
        released =
            GetReleasedKeys(&gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]]) & KEY_TOUCH;
        down = GetHeldKeys(&gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]]) & KEY_TOUCH;
        ScreenPoint touchPos = gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]].mTouchPos;
        ScreenPoint aheadPos;
        u32 blocked = IsPlayerTouchAllowed(this, player) == FALSE;
        s32 recordOffset = player * 0x8c;
        // Once touch is blocked, only a release of the held touch passes until the stylus is lifted.
        if (mPlayerStates[player].mTouchBlockLatch == 0) {
            if (blocked) {
                mPlayerStates[player].mTouchBlockLatch = TRUE;
                mPlayerStates[player].mBlockedHeldKeys = down;
            }
        } else if (mPlayerStates[player].mBlockedHeldKeys != 0) {
            mPlayerStates[player].mBlockedHeldKeys = 0;
        } else if (pressed == 0 && down == 0 && released == 0) {
            mPlayerStates[player].mTouchBlockLatch = FALSE;
        }
        if (mPlayerStates[player].mTouchBlockLatch != 0) {
            pressed = 0;
            down = pressed;
            released = mPlayerStates[player].mBlockedHeldKeys;
        } else if (blocked) {
            pressed = 0;
            released = pressed;
            down = pressed;
        }
        if (mPlayerStates[player].mKeyTouchLatch != 0) {
            InputState *input = &gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]];
            u32 downKeys = GetHeldKeys(input);
            if (downKeys & GetTouchSubstituteKeyMask(input)) {
                down |= KEY_TOUCH;
            } else {
                InputState *releaseInput = &gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]];
                if (GetReleasedKeys(releaseInput) & GetTouchSubstituteKeyMask(releaseInput)) {
                    mPlayerStates[player].mKeyTouchLatch = FALSE;
                    released |= KEY_TOUCH;
                }
            }
            touchPos.mX = mPlayerStates[player].mKeyTouchX;
            touchPos.mY = mPlayerStates[player].mKeyTouchY;
            DispatchTouch(this, player, &touchPos, pressed, down, released, FALSE, FALSE);
        } else if (IsPriorityAllowed(*this, player, 4)) {
            if ((pressed | released | down) & KEY_TOUCH) {
                DispatchTouch(this, player, &touchPos, pressed, down, released, FALSE, FALSE);
            } else if (IsBit3KeyPressed(&gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]])) {
                if (IsItemObtained(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[i], 12)) {
                    if (IsPlayerMenuOpenAllowed(this, i)) {
                        DispatchTouch(this, player, &touchPos, pressed | KEY_TOUCH, down, released, TRUE, FALSE);
                    }
                }
            } else {
                InputState *pressInput = &gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]];
                u32 pressedKeys = GetPressedKeys(pressInput);
                // The substitute key tries points farther and farther ahead until one takes it.
                if ((pressedKeys & GetTouchSubstituteKeyMask(pressInput)) && blocked == 0) {
                    u32 attempt;
                    for (attempt = 0; attempt < 5; attempt++) {
                        if (GetScreenPointAhead(i, &aheadPos, gAheadDistances[attempt])) {
                            pressed |= KEY_TOUCH;
                            if (DispatchTouch(this, player, &aheadPos, pressed, down, released, FALSE, TRUE)) {
                                mPlayerStates[player].mKeyTouchLatch = TRUE;
                                mPlayerStates[player].mKeyTouchX = aheadPos.mX;
                                mPlayerStates[player].mKeyTouchY = aheadPos.mY;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            DispatchTouch(this, player, &touchPos, 0, 0,
                          GetReleasedKeys(&gInputMgr->mPlayerTouchInputs[gGameData->mPlayerInputIndices[i]]) &
                              KEY_TOUCH,
                          FALSE, FALSE);
        }
    }
    NopAfterPlayerTouch(player);
}

void UpdateTouch(TPTargetMgr &mgr) {
    TPTarget *object;
    for (object = mgr.mHead; object != NULL; object = object->mNextTPTarget) {
        object->UpdateTouchArea();
    }
    mgr.UpdatePlayerTouch(0);
}

void DrawTouchDrag(TPTargetMgr &mgr) {
    if (IsDragVisible(&mgr, 0) != FALSE) {
        mgr.DrawDrag(0);
    }
}

void SetDragEnabled(TPTargetMgr &mgr, s32 player, BOOL enabled) {
    mgr.mPlayerStates[player].mDragEnabled = enabled;
    mgr.SetDragHidden(player, enabled == 0);
}

BOOL IsDragEnabled(TPTargetMgr *mgr, s32 player) {
    return mgr->mPlayerStates[player].mDragEnabled;
}

void SetDragVisible(TPTargetMgr &mgr, s32 player, BOOL visible) {
    mgr.mPlayerStates[player].mDragVisible = visible;
}

void SetPriorityLimit(TPTargetMgr &mgr, s32 player, s32 limit) {
    mgr.mPlayerStates[player].mPriorityLimit = limit;
}

s32 GetPriorityLimit(TPTargetMgr &mgr, s32 player) {
    return mgr.mPlayerStates[player].mPriorityLimit;
}

BOOL IsDragVisible(TPTargetMgr *mgr, s32 player) {
    return mgr->mPlayerStates[player].mDragVisible;
}

BOOL IsPriorityAllowed(TPTargetMgr &mgr, s32 player, s32 priority) {
    u8 enabled = mgr.mPlayerStates[player].mPriorityEnabled[priority];
    BOOL allowed = FALSE;
    if (enabled == 0) {
    } else {
        if (priority <= mgr.mPlayerStates[player].mPriorityLimit) {
            allowed = TRUE;
        }
    }
    return allowed;
}

void LinkTPTarget(TPTargetMgr *list, TPTarget *node) {
    node->mNextTPTarget = list->mHead;
    if (node->mNextTPTarget != NULL) {
        node->mNextTPTarget->mPrevTPTarget = node;
    }
    node->mPrevTPTarget = NULL;
    list->mHead = node;
}

void UnlinkTPTarget(TPTargetMgr *list, TPTarget *node) {
    if (node->mNextTPTarget != NULL) {
        node->mNextTPTarget->mPrevTPTarget = node->mPrevTPTarget;
    }
    if (node->mPrevTPTarget != NULL) {
        node->mPrevTPTarget->mNextTPTarget = node->mNextTPTarget;
    }
    if (list->mHead == node) {
        list->mHead = node->mNextTPTarget;
    }
}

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

#pragma thumb on
