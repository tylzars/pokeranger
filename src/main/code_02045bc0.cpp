#include "main/code_02045bc0.h"
#include "main/code_02045a44.h"
#include "main/code_02007bc4.h"
#include "main/code_0200f410.h"
#include "main/code_02045a9c.h"
#include "main/code_020148d4.h"
#include "main/code_02002e6c.h"
#include "main/code_020346f0.h"
#include "main/code_02040018.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"
#include "main/code_02003260.h"
#include "main/code_020b132c.h"
#include "main/code_02007818.h"
#include "types.h"
#include "main/code_02001af4.h"
#include "main/code_02001650.h"

#pragma thumb off

static TPTargetMgr *gTPTargetList;

TPTarget::~TPTarget() {
    SetTouchListed(this, 0);
}

void SetTouchListed(TPTarget *object, int listed) {
    if ((object->mTouchFlags & 1) > 0) {
        if (listed == 0) {
            UnlinkTPTarget(gTPTargetList, object);
        }
    } else if (listed != 0) {
        LinkTPTarget(gTPTargetList, object);
    }
    if (listed != 0) {
        object->mTouchFlags |= 1;
    } else {
        object->mTouchFlags &= ~1;
    }
}

static const Vec4 data_020dd95c = {-0x1000, 0x1000, 0x1000, -0x1000};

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
    Vec3 v = {0, 0, 0};
    mUnk_68 = v;
    Vec3 *t = &mUnk_68;
    mUnk_5c = *t;
    Vec4 w = data_020dd95c;
    mUnk_18.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mUnk_18.mAspectOrTop = w.x;
    mUnk_18.mBottom = w.y;
    mUnk_18.mFovSinOrLeft = w.z;
    mUnk_18.mFovCosOrRight = w.wComponent;
    mUnk_78.mCharacter = 0;
}

TPTargetMgr::~TPTargetMgr() {
    gTPTargetList = NULL;
}

TPTarget *FindTouchedObject(TPTargetMgr *mgr, Unk020346f0D *point, s32 mode, s32 player, u8 ignorePoint,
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
    for (i = 0; i < gGameData->mPlayerCount; i++) {
        if (player == (gGameData->mPlayerRecordIndices + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    for (object = mgr->mHead, count = 0; object != NULL; object = object->mNextTPTarget) {
        if ((object->mTouchFlags & 2) > 0) {
            if (IsPriorityAllowed(*mgr, player, object->mTouchPriority)) {
                if (ignorePoint != 0) {
                    if ((object->mTouchFlags & 4) <= 0) {
                        continue;
                    }
                    goto add;
                }
                if (aheadSearch != 0 && (object->mTouchFlags & 8) <= 0) {
                    continue;
                }
                if (object->mTouchShape == 0) {
                    if ((object->mScreenX - point->mUnk_00) * (object->mScreenX - point->mUnk_00) +
                            (object->mScreenY - point->mUnk_04) * (object->mScreenY - point->mUnk_04) >
                        object->mUnk_24_w * object->mUnk_24_w) {
                        continue;
                    }
                    goto add;
                } else if (object->mTouchShape == 1) {
                    s32 offsetX = object->mScreenX - point->mUnk_00;
                    s32 offsetY = object->mScreenY - point->mUnk_04;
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
                    goto add;
                } else if (object->mTouchShape == 2) {
                    if (object->func_v4(point->mUnk_00, point->mUnk_04)) {
                        goto add;
                    }
                }
                continue;
            add:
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

static inline s32 LookupSin(s32 angle) {
    if (angle >= 0) {
        return gSinCosTable[((((angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    return -gSinCosTable[((((-angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
}

enum Unk02046638A { Unk02046638A_0, Unk02046638A_1, Unk02046638A_2 };

static inline Unk020346f0D MakeScreenPoint(s32 x, Unk02046638A y) {
    Unk020346f0D point;
    point.mUnk_00 = x;
    point.mUnk_04 = y;
    return point;
}

BOOL GetScreenPointAhead(s32 partyIndex, Unk020346f0D *outPoint, s32 distance) {
    s32 heading;
    s32 snapped;
    UnkStruct_02007bc4 *character = GetMemberCharacter(&gGameData->mParties[partyIndex], 0);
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
    map = character->mMap;
    if (map == NULL) {
        return FALSE;
    }
    heading = character->vfunc_138();
    if (heading < 0) {
        heading += 0x6488;
    }
    if (heading < 0x648) {
        snapped = 0;
    } else if (heading < 0x12d9) {
        snapped = 0xc91;
    } else if (heading < 0x1f6a) {
        snapped = 0x1922;
    } else if (heading < 0x2bfb) {
        snapped = 0x25b3;
    } else if (heading < 0x388c) {
        snapped = 0x3244;
    } else if (heading < 0x451d) {
        snapped = 0x3ed5;
    } else if (heading < 0x51ae) {
        snapped = 0x4b66;
    } else if (heading < 0x5e3f) {
        snapped = 0x57f7;
    } else {
        snapped = 0;
    }
    Vec3 aheadPos = *character->vfunc_130();
    sine = -LookupSin(snapped);
    aheadPos.x += distance * sine >> 12;
    if (snapped < 0) {
        snapped = -snapped;
    }
    aheadPos.z += distance * -gSinCosTable[(((snapped << 16) / 0x6488 & 0xffff) >> 4 << 1) + 1] >> 12;
    Unk020346f0D screenPoint =
        MakeScreenPoint((aheadPos.x - map->mLookAtInMap.x - map->mOrigin.x >> 9) + 128,
                        (Unk02046638A) ((aheadPos.z - map->mLookAtInMap.z - map->mOrigin.z >> 9) -
                                        (aheadPos.y - map->mLookAtInMap.y - map->mOrigin.y >> 9) + 96));
    *outPoint = screenPoint;
    outPoint->mUnk_04 -= 12;
    return TRUE;
}

BOOL func_020465b4(TPTargetMgr *mgr, s32 player) {
    GameData *gameData = gGameData;
    UnkStruct_02007bc4 *character;
    s32 i;
    for (i = 0; i < gameData->mPlayerCount; i++) {
        if (player == (gameData->mPlayerRecordIndices + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    character = GetPlayerCharacter(&gameData->mParties[i]);
    if (character != NULL) {
        if (func_02014038(character) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL func_02046518(TPTargetMgr *mgr, s32 player) {
    GameData *gameData;
    UnkStruct_02007bc4 *character;
    s32 i;
    if (mgr->mPlayerStates[player].mTouchBlockLatch != 0) {
        return FALSE;
    }
    gameData = gGameData;
    for (i = 0; i < gameData->mPlayerCount; i++) {
        if (player == (gameData->mPlayerRecordIndices + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    character = GetPlayerCharacter(&gameData->mParties[i]);
    if (character != NULL) {
        if (func_02013fdc(character) != 0) {
            return TRUE;
        }
    }
    return FALSE;
}
struct Unk020460e4W : Unk020346f0D {
    Unk020460e4W() {}
    ~Unk020460e4W() {}
};

int DispatchTouch(TPTargetMgr *mgr, s32 player, Unk020346f0D *point, u32 pressed, u32 down, u32 released,
                  u8 ignorePoint, u8 aheadSearch) {
    s32 handled = 0;
    Unk020460e4W originCopy;
    Unk020460e4W pointCopy;
    Unk020460e4W originPoint;
    Unk020460e4W objectPoint;
    GameData *gameData = gGameData;
    s32 i = 0;
    s32 n = gameData->mPlayerCount;
    for (; i < n; i++) {
        if (player == (gameData->mPlayerRecordIndices + 1)[i]) {
            break;
        }
    }
    if (pressed != 0) {
        TPTarget *pressedHit = FindTouchedObject(mgr, point, 0, player, ignorePoint, aheadSearch);
        s32 result = mgr->OnTouchPressed(player, point, pressedHit);
        handled = (result & 2) != 0;
        if ((result & 1) != 0 && IsDragEnabled(mgr, player) != 0) {
            Vec3 pressPos;
            mgr->mPlayerStates[player].mUnk_74 = pressedHit;
            if (pressedHit != NULL) {
                SetCharacterHandle(&mgr->mPlayerStates[player].mUnk_78, (Unk02003260A *) pressedHit->func_v3());
                objectPoint.mUnk_00 = pressedHit->mScreenX;
                objectPoint.mUnk_04 = pressedHit->mScreenY;
                pointCopy = objectPoint;
                point->mUnk_00 = pointCopy.mUnk_00;
                point->mUnk_04 = pointCopy.mUnk_04;
            }
            SetVec(&pressPos, point->mUnk_00 << 12, point->mUnk_04 << 12, 0);
            mgr->SetDragLocked(player, FALSE);
            mgr->SetDragStartPoint(player, &pressPos);
            mgr->SetDragEndPoint(player, &pressPos);
            mgr->mPlayerStates[player].mDragStarted = FALSE;
        }
    } else if (down != 0) {
        TPTarget *downHit = FindTouchedObject(mgr, point, 2, player, ignorePoint, aheadSearch);
        s32 accepted;
        Vec3 dragPos;
        handled = downHit != 0;
        SetVec(&dragPos, point->mUnk_00 << 12, point->mUnk_04 << 12, 0);
        mgr->SetDragEndPoint(player, &dragPos);
        accepted = mgr->OnTouchDown(player, downHit);
        if (IsDragEnabled(mgr, player) != 0) {
            if (accepted != 0 && downHit != mgr->mPlayerStates[player].mUnk_74) {
                u8 *startedFlag = &mgr->mPlayerStates[player].mDragStarted;
                if (*startedFlag == 0) {
                    mgr->StartDrag(player);
                    *startedFlag = TRUE;
                }
            }
            CharacterHandle *handle = &mgr->mPlayerStates[player].mUnk_78;
            if (IsCharacterHandleValid(handle) != 0) {
                Unk02003260A *pressedObject = IsCharacterHandleValid(handle) != 0 ? handle->mCharacter : NULL;
                Vec3 objectPos;
                originPoint.mUnk_00 = pressedObject->mUnk_35c;
                originPoint.mUnk_04 = pressedObject->mUnk_360;
                originCopy = originPoint;
                SetVec(&objectPos, originCopy.mUnk_00 << 12, originCopy.mUnk_04 << 12, 0);
                mgr->SetDragStartPoint(player, &objectPos);
            }
        }
        if (accepted == 0) {
            u8 *startedFlag = &mgr->mPlayerStates[player].mDragStarted;
            if (*startedFlag != 0) {
                *startedFlag = FALSE;
                mgr->StopDrag(player);
            }
        }
    } else if (released != 0) {
        TPTarget *releasedHit = FindTouchedObject(mgr, point, 1, player, ignorePoint, aheadSearch);
        handled = releasedHit != 0;
        if (mgr->OnTouchReleased(player, releasedHit) != 0) {
            if (IsDragEnabled(mgr, player) != 0 && mgr->mPlayerStates[player].mDragStarted != 0) {
                mgr->FinishDrag(player);
            }
        } else {
            if (IsDragEnabled(mgr, player) != 0 && mgr->mPlayerStates[player].mDragStarted != 0) {
                mgr->StopDrag(player);
            }
        }
        SetCharacterHandle(&mgr->mPlayerStates[player].mUnk_78, 0);
    }
    return handled;
}
void TPTargetMgr::UpdatePlayerTouch(s32 player) {
    u32 pressed;
    u32 released;
    u32 down;
    s32 i;
    for (i = 0; i < (*(GameData **) &gGameData)->mPlayerCount; i++) {
        if (player == ((*(GameData **) &gGameData)->mPlayerRecordIndices + 1)[i]) {
            goto found;
        }
    }
    i = 1;
found:
    if (i < 1) {
        pressed = GetPressedKeys(&gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]]) & 0x4000;
        released = GetReleasedKeys(&gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]]) & 0x4000;
        down = GetHeldKeys(&gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]]) & 0x4000;
        Unk020346f0D touchPos = gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]].mTouchPos;
        Unk020346f0D aheadPos;
        u32 blocked = func_02046518(this, player) == 0;
        s32 recordOffset = player * 0x8c;
        if (mPlayerStates[player].mTouchBlockLatch == 0) {
            if (blocked) {
                mPlayerStates[player].mTouchBlockLatch = TRUE;
                mPlayerStates[player].mUnk_88 = down;
            }
        } else if (mPlayerStates[player].mUnk_88 != 0) {
            mPlayerStates[player].mUnk_88 = 0;
        } else if (pressed == 0 && down == 0 && released == 0) {
            mPlayerStates[player].mTouchBlockLatch = FALSE;
        }
        if (mPlayerStates[player].mTouchBlockLatch != 0) {
            pressed = 0;
            down = pressed;
            released = mPlayerStates[player].mUnk_88;
        } else if (blocked) {
            pressed = 0;
            released = pressed;
            down = pressed;
        }
        if (mPlayerStates[player].mKeyTouchLatch != 0) {
            Unk02001af4 *input = &gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]];
            u32 downKeys = GetHeldKeys(input);
            if (downKeys & GetTouchSubstituteKeyMask(input)) {
                down |= 0x4000;
            } else {
                Unk02001af4 *releaseInput = &gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]];
                if (GetReleasedKeys(releaseInput) & GetTouchSubstituteKeyMask(releaseInput)) {
                    mPlayerStates[player].mKeyTouchLatch = FALSE;
                    released |= 0x4000;
                }
            }
            touchPos.mUnk_00 = mPlayerStates[player].mUnk_80;
            touchPos.mUnk_04 = mPlayerStates[player].mUnk_84;
            DispatchTouch(this, player, &touchPos, pressed, down, released, FALSE, FALSE);
        } else if (IsPriorityAllowed(*this, player, 4)) {
            if ((pressed | released | down) & 0x4000) {
                DispatchTouch(this, player, &touchPos, pressed, down, released, FALSE, FALSE);
            } else if (IsBit3KeyPressed(&gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]])) {
                if (IsItemObtained(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[i], 12)) {
                    if (func_020465b4(this, i)) {
                        DispatchTouch(this, player, &touchPos, pressed | 0x4000, down, released, TRUE, FALSE);
                    }
                }
            } else {
                Unk02001af4 *pressInput = &gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]];
                u32 pressedKeys = GetPressedKeys(pressInput);
                if ((pressedKeys & GetTouchSubstituteKeyMask(pressInput)) && blocked == 0) {
                    u32 attempt;
                    for (attempt = 0; attempt < 5; attempt++) {
                        if (GetScreenPointAhead(i, &aheadPos, gAheadDistances[attempt])) {
                            pressed |= 0x4000;
                            if (DispatchTouch(this, player, &aheadPos, pressed, down, released, FALSE, TRUE)) {
                                mPlayerStates[player].mKeyTouchLatch = TRUE;
                                mPlayerStates[player].mUnk_80 = aheadPos.mUnk_00;
                                mPlayerStates[player].mUnk_84 = aheadPos.mUnk_04;
                                break;
                            }
                        }
                    }
                }
            }
        } else {
            DispatchTouch(this, player, &touchPos, 0, 0,
                          GetReleasedKeys(&gInputMgr->mUnk_70[(gGameData->mPlayerRecordIndices + 1)[i]]) & 0x4000,
                          FALSE, FALSE);
        }
    }
    NopAfterPlayerTouch(player);
}
