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
    if (mUnk_601 == 0) {
        return;
    }
    if (mUnk_615 != 0) {
        return;
    }
    if (mUnk_617 != 0) {
        return;
    }
    if (mUnk_61a != 0) {
        return;
    }
    HitAreaList *hitAreas = &gMapMgr->mUnk_6f2c->mUnk_0798.mActiveList;
    if (hitAreas == NULL) {
        return;
    }
    if (mUnk_48c == 1) {
        HitArea *area;
        for (area = hitAreas->mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & 1) != 0) {
                Unk02003260A *owner = IsCharacterHandleValid(&area->mOwner) ? area->mOwner.mCharacter : NULL;
                if (owner != this) {
                    if ((area->mTargetMask & 0x10) != 0) {
                        RefreshCollisionShape((CollCommon *) &mUnk_2b8);
                        if (DoShapesOverlap(area, mUnk_2c0) != 0) {
                            CallOwnerOnHit(area, this);
                            vfunc_14c(area);
                        }
                    }
                }
            }
        }
    } else if (mUnk_48c == 2) {
        HitArea *area;
        for (area = hitAreas->mHead; area != NULL; area = GetNextHitArea(area)) {
            if ((area->mFlags & 1) != 0) {
                Unk02003260A *owner = IsCharacterHandleValid(&area->mOwner) ? area->mOwner.mCharacter : NULL;
                if (owner != this) {
                    if ((area->mTargetMask & 0x20) != 0) {
                        RefreshCollisionShape((CollCommon *) &mUnk_2b8);
                        if (DoShapesOverlap(area, mUnk_2c0) != 0) {
                            CallOwnerOnHit(area, this);
                            vfunc_14c(area);
                        }
                    }
                }
            }
        }
    }
}

s32 UnkStruct_02007bc4::func_02008ac0() {
    mUnk_65c = 0;
    ClearVelocity();
    EnterState11();
    return 1;
}

s32 ModeBase::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    return 0;
}

s32 ModeMgr::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    if (mUnk_00064 == NULL) {
        return 0;
    }
    return mUnk_00064->RequestMapChangeWithArrival(playerIndex, mapId, recordName, arrivalKind);
}

s32 ModeBase::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, u8 recordIndex, u8 usesRecord) {
    return 0;
}

s32 ModeMgr::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, u8 recordIndex, u8 usesRecord) {
    if (mUnk_00064 == NULL) {
        return 0;
    }
    return mUnk_00064->RequestIndexedMapChange(playerIndex, mapIndex, recordIndex, usesRecord);
}

s32 UnkStruct_02007bc4::func_02008968(s32 spawnId) {
    Map *map = mUnk_2f8;
    s32 requested = 0;
    if (spawnId != -1) {
        MapChangeSpawnView *spawn = (MapChangeSpawnView *) GetObjectSpawn(map->mUnk_19e4, spawnId);
        if (spawn != NULL) {
            MapChangeOption *option = spawn->mOption;
            if (option != NULL && option->mMapId != 0 && option->mRecordName != 0) {
                requested = data_020f18c8->vfunc_17(mUnk_558, option->mMapId, option->mRecordName, 1);
            }
        }
    }
    if (requested == 0) {
        requested = data_020f18c8->vfunc_16(mUnk_558, map->mUnk_04, 1, 0);
    }
    if (requested != 0) {
        StartMainFadeToBlack(data_020f18c8, 10);
    }
    return requested;
}

// Stops and holds in state 12 until a later call ends the hold.
s32 UnkStruct_02007bc4::HoldInState12() {
    mUnk_65c = 0;
    ClearVelocity();
    EnterState12();
    mUnk_703 = TRUE;
    return 1;
}

s32 UnkStruct_02007bc4::func_02008918() {
    mUnk_65c = 0;
    ClearVelocity();
    EnterState13();
    mUnk_703 = TRUE;
    return 1;
}

s32 UnkStruct_02007bc4::func_020088f4() {
    mUnk_65c = 0;
    ClearVelocity();
    EnterState14();
    return 1;
}

s32 UnkStruct_02007bc4::func_020088c0(Unk02003260A *character) {
    EnterRestState();
    character->mUnk_418 |= 4;
    mUnk_703 = FALSE;
    return 1;
}

s32 Player::func_020024cc(Character *a) {
    mUnk_703 = FALSE;
    return 1;
}

// TRUE once the hold of state 12 or 13 has ended.
BOOL UnkStruct_02007bc4::IsStateHoldOver() {
    return mUnk_703 == 0 ? TRUE : FALSE;
}
