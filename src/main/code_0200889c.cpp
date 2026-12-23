#include "main/code_02058828.h"
#include "main/code_0200889c.h"
#include "main/code_0200f410.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f8d4.h"
#include "main/code_0200db4c.h"
#include "main/code_02047210.h"
#include "main/code_0201dba4.h"
#include "main/code_02059db8.h"
#include "main/code_020651f8.h"
#include "main/code_0200568c.h"
#include "itcm/code_01ffe930.h"

#pragma thumb off

// Reports each overlap with an enabled hit area of another owner that targets this character.
void Player::CollideWithHitAreas() {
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
            if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
                Character *owner = area->mOwner.GetCharacter();
                if (owner != this) {
                    if ((area->mTargetMask & HIT_AREA_TARGET_PLAYER) != 0) {
                        RefreshCollisionShape(*this);
                        if (DoShapesOverlap(area, &mShape) != FALSE) {
                            CallOwnerOnHit(area, this);
                            ApplyHitArea(area);
                        }
                    }
                }
            }
        }
    } else if (mKind == 2) {
        HitArea *area;
        for (area = hitAreas->mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & HIT_AREA_FLAG_ENABLED) != 0) {
                Character *owner = area->mOwner.GetCharacter();
                if (owner != this) {
                    if ((area->mTargetMask & HIT_AREA_TARGET_NPC) != 0) {
                        RefreshCollisionShape(*this);
                        if (DoShapesOverlap(area, &mShape) != FALSE) {
                            CallOwnerOnHit(area, this);
                            ApplyHitArea(area);
                        }
                    }
                }
            }
        }
    }
}

s32 Player::StopAndEnterState11() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterState11();
    return 1;
}

BOOL ModeBase::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    return FALSE;
}

BOOL ModeMgr::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->RequestMapChangeWithArrival(playerIndex, mapId, recordName, arrivalKind);
}

BOOL ModeBase::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord) {
    return FALSE;
}

BOOL ModeMgr::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord) {
    if (mCurrentMode == NULL) {
        return FALSE;
    }
    return mCurrentMode->RequestIndexedMapChange(playerIndex, mapIndex, recordIndex, usesRecord);
}

s32 Player::RequestSpawnMapChange(s32 spawnId) {
    Map *map = mAccessMap;
    s32 requested = 0;
    if (spawnId != -1) {
        MapChangeSpawnView *spawn = (MapChangeSpawnView *) GetObjectSpawn(map->mSpawnMgr, spawnId);
        if (spawn != NULL) {
            MapChangeOption *option = spawn->mOption;
            if (option != NULL && option->mMapId != 0 && option->mRecordName != NULL) {
                requested = gModeMgr->RequestMapChangeWithArrival(mPartyIndex, option->mMapId, option->mRecordName, 1);
            }
        }
    }
    if (requested == 0) {
        requested = gModeMgr->RequestIndexedMapChange(mPartyIndex, map->mMapId, 1, 0);
    }
    if (requested != 0) {
        gModeMgr->StartMainFadeToBlack(10);
    }
    return requested;
}

// Stops and holds until a later call ends the hold.
s32 Player::HoldInStandState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterStandHoldState();
    mStateHeld = TRUE;
    return 1;
}

s32 Player::HoldInCatchState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterCatchHoldState();
    mStateHeld = TRUE;
    return 1;
}

s32 Player::StopAndEnterDropWaitState() {
    mVerticalVelocity = 0;
    ClearVelocity();
    EnterDropWaitState();
    return 1;
}

s32 Player::EndStateHoldAndRemove(Character *character) {
    EnterRestState();
    character->mCharacterFlags |= CHARACTER_FLAG_DELETE_REQUESTED;
    mStateHeld = FALSE;
    return 1;
}

s32 Player::EndStateHold(Character *character) {
    mStateHeld = FALSE;
    return 1;
}

// TRUE once a hold has ended.
BOOL Player::IsStateHoldOver() {
    return mStateHeld == 0 ? TRUE : FALSE;
}
