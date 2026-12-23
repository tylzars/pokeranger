#include "main/code_0203b534.h"
#include "main/code_0203aa08.h"
#include "main/code_02040018.h"
#include "main/code_02041210.h"
#include "main/code_0204124c.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203f704.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_020310fc.h"
#include "main/code_02044ab4.h"
#include "main/code_02044934.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_02047210.h"

#pragma thumb on

void UnkStruct_020346f0::SetKind0IdleState() {
    int state;
    if (mNoActionTimer == 0) {
        state = PickKind0IdleState();
        if (state == 0) {
            state = 3;
        }
    } else {
        state = 3;
    }
    if ((mMoveKind == 32 || mMoveKind == 35) && state == 3) {
        state = 4;
    }
    SetState(state);
}

// Chooses a state from the idle action, a random target or the record; 0 for none.
int UnkStruct_020346f0::PickKind0IdleState() {
    u32 chance = GetIdleActionChance();
    u32 targetChance;
    if (MapRandomBelow(100) < chance) {
        switch (GetIdleAction()) {
            case 26:
                if (mRestOverrideState == 0) {
                    mRestOverrideState = 1;
                    mStateValue = GetIdleActionValue();
                    return (u16) GetRestState();
                }
                mRestOverrideState = 0;
                break;
            case 27:
                mRunning = TRUE;
                break;
            case 14:
                return PickOtherAsTarget();
            case 9:
                if (mUnk_680 == 0) {
                    return 35;
                }
                break;
            case 11:
                return 32;
            case 10: {
                s32 d = GetPlayerDistance();
                if (d < GetFarDistance()) {
                    if ((s32) mUnk_672 > 0) {
                        d = GetHomeDistance();
                        if (d > 0x2000) {
                            if (d < GetFarDistance()) {
                                return 40;
                            }
                        }
                    }
                }
            } break;
            case 18:
                return 34;
            case 12:
                return 37;
            case 13:
                return 38;
            case 4: {
                s32 d = GetHomeDistance();
                if (d > GetNearDistance()) {
                    Vec3 *e = &mHomePosition;
                    mTarget.x = e->x;
                    mTarget.y = e->y;
                    mTarget.z = e->z;
                    mTargetSet = TRUE;
                    mRunning = TRUE;
                    return 3;
                }
            } break;
            case 5:
                return 19;
            case 1:
                return 8;
            case 7:
                return 12;
            case 6:
                return 51;
            case 15:
                if (mUnk_632 == 0) {
                    return 52;
                }
                break;
            case 16:
                return 53;
            case 17:
                return 54;
            case 24:
                return 43;
        }
    }
    targetChance = GetRandomTargetChance();
    if (targetChance != 0 && MapRandomBelow(100) < targetChance) {
        Vec3 *p = GetPlayerPosition();
        Vec3 *q = GetPlayerPosition();
        s32 d = ComputeLength2D(p->x - mHomePosition.x, q->z - mHomePosition.z);
        if (d < GetHomeAreaExtent()) {
            int r = TryPickRandomTarget();
            if (r != 0) {
                return r;
            }
        }
    }
    if (mRecord->mUnk_14 != 0) {
        if (MapRandomBelow(100) < chance) {
            return 41;
        }
    }
    UpdateGroupLeadership();
    return 0;
}

int UnkStruct_020346f0::TryReact(int turnToPlayer) {
    BOOL result = FALSE;
    switch (mKind) {
        case 1:
            if ((mUnk_4b4 & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryKind1Follow(turnToPlayer);
            break;
        case 2:
            if ((mUnk_4b4 & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryKind2Reaction(turnToPlayer);
            break;
        case 0:
            if ((mUnk_4b4 & 3) != (mUpdateFrames & 3)) {
                return result;
            }
            result = TryKind0Reaction(turnToPlayer);
            break;
    }
    return result;
}

// Keeps a kind 1 object beside the player at its follow point.
int UnkStruct_020346f0::TryKind1Follow(int e) {
    s32 followXOrDistance;
    s32 followZ;
    Vec3 *p;
    Vec3 *q;
    if (gGameData->mUnk_7468 != 0 || mUnk_464 != 0 || mUnk_474 != 0 || mUnk_468 != 0) {
        if (mUnk_623 != 0 || vfunc_76()->y <= 0) {
            if (mState != 1) {
                ResetActionFields();
                SetState(1);
            }
            return TRUE;
        }
    }
    followXOrDistance = mFollowPoint.x;
    followZ = mFollowPoint.z;
    p = vfunc_76();
    q = vfunc_76();
    followXOrDistance = ComputeLength2D(p->x - followXOrDistance, q->z - followZ);
    if (mFollowSettled != 0 && mUnk_662 != 0) {
        if (followXOrDistance <= GetPlayerDistance()) {
            mFollowSettled = FALSE;
        }
    }
    if (mFollowSettled == 0 && followXOrDistance > 0x1800) {
        if (followXOrDistance > GetFarDistance()) {
            mUnk_2b6 = 2;
            mRunning = TRUE;
        }
        if (mState != 3) {
            SetState(3);
            return TRUE;
        }
    } else {
        if (mFollowSettled == 0 && mUnk_662 == 0) {
            mFollowSettled = TRUE;
        }
        mUnk_2b6 = 1;
        mRunning = FALSE;
    }
    return FALSE;
}

int UnkStruct_020346f0::TryKind2Reaction(int b) {
    Vec3 targetPos;
    s32 angle;
    s32 distance;
    if (mUnk_2f8->vfunc_42() == 0) {
        return FALSE;
    }
    if (func_02040258(this) == 0) {
        return FALSE;
    }
    if (vfunc_4() == 0x8e && mUnk_632 == 0) {
        if (TryGroupReaction() != 0) {
            return TRUE;
        }
    }
    if (mNoActionTimer == 0) {
        if (TryReactToOtherInSight() != 0) {
            return TRUE;
        }
    }
    if (func_02040868(this, &targetPos, &angle, &distance) != 0) {
        if (TryTimedReaction(&targetPos) != 0) {
            return TRUE;
        }
        if (TryCloseReaction(distance) != 0) {
            return TRUE;
        }
        if (distance < GetFarDistance()) {
            if (IsHeadingInView(angle) != 0) {
                if (TryUrgentTargetSightAction(&targetPos) != 0) {
                    return TRUE;
                }
                if (mNoActionTimer == 0) {
                    if (TryTargetSightAction(distance, &targetPos, angle) != 0) {
                        return TRUE;
                    }
                }
            }
        }
    }
    return FALSE;
}

// Sends the group to state 10 once the others are all in view; alone, enters state 52.
int UnkStruct_020346f0::TryGroupReaction() {
    int groupCount;
    int notState52Count;
    int inViewCount;
    UnkStruct_020346f0 *other;
    if (func_02040288(this) != 0) {
        groupCount = 0;
        notState52Count = 0;
        inViewCount = 0;
        for (other = mList->mFirst; other != NULL; other = other->mNext) {
            if (other != this && (other->mUnk_418 & 0x10) != 0 && other->mKind == 2 && other->mUnk_632 != 0) {
                int group = vfunc_7();
                if (group == other->vfunc_7()) {
                    groupCount++;
                    if (other->mState != 0x34) {
                        notState52Count++;
                        if (func_02040288(other) != 0) {
                            inViewCount++;
                        }
                    }
                }
            }
        }
        if (mUnk_684 == 0 && notState52Count >= 1 && groupCount == inViewCount) {
            for (other = mList->mFirst; other != NULL; other = other->mNext) {
                if (other != this && (other->mUnk_418 & 0x10) != 0 && other->mKind == 2 && other->mUnk_632 != 0) {
                    int ownGroup = vfunc_7();
                    if (ownGroup == other->vfunc_7()) {
                        if (other->mState != 0x34) {
                            other->StartTurnToFocusState();
                        }
                    }
                }
            }
            StartTurnToFocusState();
            return TRUE;
        }
        if (groupCount == 0 && mState != 0x34) {
            SetState(0x34);
            return TRUE;
        }
    }
    return FALSE;
}
