#include "main/code_02058828.h"
#include "main/code_0200889c.h"
#include "main/code_0200f410.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "main/code_0200db4c.h"
#include "main/code_02047210.h"
#include "main/code_02059db8.h"
#include "main/code_020651f8.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

// Reports each overlap with an enabled hit area of another owner that targets this character.
void UnkStruct_02007bc4::CollideWithHitAreas() {
    if (mHitAreaEnabled == 0) {
        return;
    }
    if (mInvincible != 0) {
        return;
    }
    if (mHitDisabled != 0) {
        return;
    }
    if (mNoHitTimer != 0) {
        return;
    }
    HitAreaList *hitAreas = &gMapMgr->mCurrentMap->mHitAreas.mActiveList;
    if (hitAreas == NULL) {
        return;
    }
    if (mKind == 1) {
        HitArea *area;
        for (area = hitAreas->mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & 1) != 0) {
                Unk02003260A *owner = IsCharacterHandleValid(&area->mOwner) ? area->mOwner.mCharacter : NULL;
                if (owner != this) {
                    if ((area->mTargetMask & 0x10) != 0) {
                        RefreshCollisionShape((CollCommon *) &mCollCommon);
                        if (DoShapesOverlap(area, mShape) != 0) {
                            CallOwnerOnHit(area, this);
                            vfunc_14c(area);
                        }
                    }
                }
            }
        }
    } else if (mKind == 2) {
        HitArea *area;
        for (area = hitAreas->mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & 1) != 0) {
                Unk02003260A *owner = IsCharacterHandleValid(&area->mOwner) ? area->mOwner.mCharacter : NULL;
                if (owner != this) {
                    if ((area->mTargetMask & 0x20) != 0) {
                        RefreshCollisionShape((CollCommon *) &mCollCommon);
                        if (DoShapesOverlap(area, mShape) != 0) {
                            CallOwnerOnHit(area, this);
                            vfunc_14c(area);
                        }
                    }
                }
            }
        }
    }
}

s32 UnkStruct_02007bc4::StopAndEnterState11() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterState11();
    return 1;
}

s32 ModeBase::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    return 0;
}

s32 ModeMgr::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    if (mCurrentMode == NULL) {
        return 0;
    }
    return mCurrentMode->RequestMapChangeWithArrival(playerIndex, mapId, recordName, arrivalKind);
}

s32 ModeBase::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, u8 recordIndex, u8 usesRecord) {
    return 0;
}

s32 ModeMgr::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, u8 recordIndex, u8 usesRecord) {
    if (mCurrentMode == NULL) {
        return 0;
    }
    return mCurrentMode->RequestIndexedMapChange(playerIndex, mapIndex, recordIndex, usesRecord);
}

s32 UnkStruct_02007bc4::RequestSpawnMapChange(s32 spawnId) {
    Map *map = mMap;
    s32 requested = 0;
    if (spawnId != -1) {
        MapChangeSpawnView *spawn = (MapChangeSpawnView *) GetObjectSpawn(map->mSpawnMgr, spawnId);
        if (spawn != NULL) {
            MapChangeOption *option = spawn->mOption;
            if (option != NULL && option->mMapId != 0 && option->mRecordName != 0) {
                requested = gModeMgr->vfunc_17(mPartyIndex, option->mMapId, option->mRecordName, 1);
            }
        }
    }
    if (requested == 0) {
        requested = gModeMgr->vfunc_16(mPartyIndex, map->mMapId, 1, 0);
    }
    if (requested != 0) {
        StartMainFadeToBlack(gModeMgr, 10);
    }
    return requested;
}

// Stops and holds in state 12 until a later call ends the hold.
s32 UnkStruct_02007bc4::HoldInState12() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterState12();
    mStateHeld = TRUE;
    return 1;
}

s32 UnkStruct_02007bc4::HoldInState13() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterState13();
    mStateHeld = TRUE;
    return 1;
}

s32 UnkStruct_02007bc4::StopAndEnterState14() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterState14();
    return 1;
}

s32 UnkStruct_02007bc4::EndStateHoldAndRemove(Unk02003260A *character) {
    EnterRestState();
    character->mCharacterFlags |= 4;
    mStateHeld = FALSE;
    return 1;
}

s32 Player::EndStateHold(Character *a) {
    mStateHeld = FALSE;
    return 1;
}

// TRUE once the hold of state 12 or 13 has ended.
BOOL UnkStruct_02007bc4::IsStateHoldOver() {
    return mStateHeld == 0 ? TRUE : FALSE;
}
