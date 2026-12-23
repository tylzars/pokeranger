#include "main/code_0203aa08.h"
#include "main/code_0203f27c.h"
#include "main/code_02040018.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_02041210.h"
#include "main/code_020414fc.h"
#include "main/code_020413cc.h"
#include "main/code_020043d8.h"
#include "main/code_02041624.h"
#include "main/code_020319dc.h"
#include "main/code_020426a4.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_02044934.h"
#include "main/code_020448bc.h"

#pragma thumb on

static inline void ReactionAddHeadingStep(Vec3 *move, int length, int angle) {
    s32 trig;
    s32 index;

    if (angle >= 0) {
        trig = gSinCosTable[((((angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
    } else {
        trig = -gSinCosTable[((((-angle << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    move->x = move->x + (-(length * trig) >> 12);
    if (angle < 0) {
        angle = -angle;
    }
    index = (((angle << 16) / 0x6488) & 0xffff) >> 4;
    trig = gSinCosTable[(index << 1) + 1];
    move->z = move->z + (-(length * trig) >> 12);
}

// Sight action 62: aims at another object in sight and enters the state for it.
int UnkStruct_020346f0::TryReactToOtherInSight() {
    int state;

    if (GetSightAction() == 62 && mState != 55) {
        state = PickOtherInSightState();
        if (state != 0) {
            SetState(state);
            return TRUE;
        }
    }
    return FALSE;
}

int UnkStruct_020346f0::TryTimedReaction(Vec3 *targetPos) {
    switch (func_02042d08()) {
        case 51:
            if (mState != 17) {
                if (mUnk_63a > func_02042ce8()) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mUnk_63a = 0;
                    SetState(17);
                    return TRUE;
                }
            }
            break;
        case 65:
            if (mState != 56) {
                if (mUnk_63a > func_02042ce8()) {
                    mUnk_63a = 0;
                    SetState(56);
                    return TRUE;
                }
            }
            break;
        case 66:
            if (mState != 49) {
                if (mUnk_63a > func_02042ce8()) {
                    mUnk_63a = 0;
                    SetState(49);
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

// When its counter is non-zero, clears it and passes this position to the other active objects.
void UnkStruct_020346f0::func_0203b3d4() {
    UnkStruct_020346f0 *other;
    Vec3 position;
    Vec3 *p;

    if (mUnk_63a != 0) {
        mUnk_63a = 0;
        for (other = mList->mFirst; other != NULL; other = other->mNext) {
            if (other != this && (other->mUnk_418 & 0x10) != 0) {
                p = vfunc_76();
                position.x = p->x;
                position.y = p->y;
                position.z = p->z;
                other->StartState22(&position);
            }
        }
    }
}

int UnkStruct_020346f0::TryCloseReaction(int distance) {
    if (GetSightAction() == 34 && distance < (mRecord->mBodyRadius << 9)) {
        SetState(20);
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::TryUrgentTargetSightAction(Vec3 *targetPos) {
    int state;

    switch (GetSightAction()) {
        case 44:
            if (mState != 25) {
                mUnk_666 = 1;
                SetState(25);
                return TRUE;
            }
            break;
        case 45:
            if (mState != 25) {
                mUnk_666 = 0;
                SetState(25);
                return TRUE;
            }
            break;
        case 51:
            if (mState != 17) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(17);
                return TRUE;
            }
            break;
        case 40:
            state = TryPickRandomTarget();
            if (state != 0) {
                SetState(state);
                return TRUE;
            }
            break;
        case 55:
            if (mState != 27) {
                SetState(27);
                return TRUE;
            }
            break;
        case 59:
            if (mState != 54) {
                SetState(54);
                return TRUE;
            }
            break;
        case 60:
            if (mState != 43) {
                SetState(43);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

int UnkStruct_020346f0::TryTargetSightAction(int distance, Vec3 *targetPos, int angle) {
    Vec3 point;
    Vec3 *p;
    s32 state;
    s32 reach;

    switch (GetSightAction()) {
        case 32:
            state = func_0203fc18();
            if (state != 0) {
                if (func_02040288(this) != 0) {
                    mRepeatsEffect = 1;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(state);
                    return TRUE;
                }
            }
            break;
        case 36:
            if (mState != 12) {
                if (func_02040288(this) != 0) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(12);
                    return TRUE;
                }
            }
            break;
        case 54:
            if (mState != 13) {
                if (func_02040288(this) != 0) {
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    SetState(13);
                    return TRUE;
                }
            }
            break;
        case 46:
            if (mState != 22) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                mUnk_669 = 0;
                mStateValue = 0;
                SetState(22);
                return TRUE;
            }
            break;
        case 47:
            if (mState != 22) {
                if (mUnk_626 == 0 || mHidden == 0) {
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    mUnk_669 = 1;
                    mStateValue = GetSightActionTime();
                    SetState(22);
                    return TRUE;
                }
            }
            break;
        case 49:
            if (mState != 24) {
                if (mUnk_626 == 0 || mHidden == 0) {
                    mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    func_020426a4();
                    mTarget.x = targetPos->x;
                    mTarget.y = targetPos->y;
                    mTarget.z = targetPos->z;
                    SetState(24);
                    return TRUE;
                }
            }
            break;
        case 41:
            if (mState != 23) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(23);
                return TRUE;
            }
            break;
        case 35:
            if (mState != 51) {
                mTarget.x = targetPos->x;
                mTarget.y = targetPos->y;
                mTarget.z = targetPos->z;
                SetState(51);
                return TRUE;
            }
            break;
        case 42:
            mUnk_666 = 1;
            mUnk_667 = 1;
            mStateValue = GetSightActionTime();
            SetState(84);
            return TRUE;
        case 43:
            mUnk_666 = 0;
            mUnk_667 = 1;
            mStateValue = GetSightActionTime();
            SetState(84);
            return TRUE;
        case 56:
            if (mUnk_632 == 0) {
                if (mState != 52) {
                    if (func_02040288(this) != 0) {
                        SetState(52);
                        return TRUE;
                    }
                }
            }
            break;
        case 63:
            if (mState != 14) {
                if (func_02040288(this) != 0) {
                    mHeading = angle;
                    SetFacing(GetPokemonHeadingQuadrant(angle));
                    reach = GetIdleActionValue() << 9;
                    if (distance > reach) {
                        reach = distance;
                    }
                    p = vfunc_76();
                    point.x = p->x;
                    point.y = p->y;
                    point.z = p->z;
                    ReactionAddHeadingStep(&point, reach, angle);
                    mTarget.x = point.x;
                    mTarget.y = point.y;
                    mTarget.z = point.z;
                    SetState(14);
                    return TRUE;
                }
            }
            break;
        case 57:
            if (mState != 32) {
                if (func_02040288(this) != 0) {
                    SetState(32);
                    return TRUE;
                }
            }
            break;
    }
    return FALSE;
}

// Reacts to the player inside the sight range and angle; returns TRUE after a state change.
int UnkStruct_020346f0::TryKind0Reaction(int turnToPlayer) {
    s32 c;
    s32 d;
    s32 e;
    Vec3 position;
    Vec3 playerPos;
    Vec3 *p;

    mHoldRest = FALSE;
    c = func_02040258(this);
    if (c != 0 && TryReactToFollower()) {
        return TRUE;
    }
    if (c != 0 && IsHeadingInView(GetPlayerHeading()) != 0) {
        c = GetPlayerDistance();
        d = 1;
        if (mIgnoresHomeArea == 0) {
            p = vfunc_76();
            position.x = p->x;
            position.y = p->y;
            position.z = p->z;
            if (IsInHomeArea(&position) == 0) {
                d = 0;
            }
            p = GetPlayerPosition();
            playerPos.x = p->x;
            playerPos.y = p->y;
            playerPos.z = p->z;
            if (IsInHomeArea(&playerPos) == 0) {
                d = 0;
            }
        }
        if (d != 0 && c < GetFarDistance()) {
            if (turnToPlayer != 0) {
                TurnTowardPlayer();
            }
            if (GetIdleAction() == 8 && mUnk_680 == 1) {
                e = 1;
            } else {
                e = 0;
            }
            if (mHidden == 0 && mNoticedPlayer == 0 && e == 0) {
                mNoticedPlayer = TRUE;
                SpawnNoticeEffect();
            }
            d = GetNearDistance();
            if (c < d) {
                if (TryUrgentSightAction()) {
                    return TRUE;
                }
            }
            if (mNoActionTimer == 0) {
                if (TryAnyRangeSightAction()) {
                    return TRUE;
                }
                if (c < d) {
                    if (TryNearSightAction()) {
                        return TRUE;
                    }
                }
                if (TryHoldOrEnterRest()) {
                    return TRUE;
                }
            }
        } else {
            mNoticedPlayer = FALSE;
        }
    } else {
        mNoticedPlayer = FALSE;
    }
    return FALSE;
}

int UnkStruct_020346f0::TryReactToFollower() {
    int state;

    if (GetSightAction() == 37 && mNoActionTimer == 0) {
        state = PickFollowerTargetState();
        if (state != 0) {
            SetState(state);
            return TRUE;
        }
    }
    return FALSE;
}

int UnkStruct_020346f0::TryUrgentSightAction() {
    Vec3 *b;

    switch (GetSightAction()) {
        case 44:
            if (mState != 25) {
                mUnk_666 = 1;
                SetState(25);
                return TRUE;
            }
            break;
        case 45:
            if (mState != 25) {
                mUnk_666 = 0;
                SetState(25);
                return TRUE;
            }
            break;
        case 33:
            if (vfunc_76()->y == 0) {
                if (mState != 25 && mState != 29) {
                    if (mNoActionTimer == 0) {
                        SetState(29);
                    } else {
                        SetState(25);
                    }
                    return TRUE;
                }
            }
            break;
        case 51:
            if (mState != 17) {
                b = GetPlayerPosition();
                mTarget.x = b->x;
                mTarget.y = b->y;
                mTarget.z = b->z;
                SetState(17);
                return TRUE;
            }
            break;
        case 55:
            if (mState != 27) {
                SetState(27);
                return TRUE;
            }
            break;
        case 59:
            if (mState != 54) {
                SetState(54);
                return TRUE;
            }
            break;
        case 60:
            if (mState != 43) {
                SetState(43);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

int UnkStruct_020346f0::TryAnyRangeSightAction() {
    if (GetSightAction() == 50 && mState != 28) {
        SetState(28);
        return TRUE;
    }
    return FALSE;
}

int UnkStruct_020346f0::TryNearSightAction() {
    switch (GetSightAction()) {
        case 46:
            if (mState != 22) {
                mUnk_669 = 0;
                mStateValue = 0;
                SetState(22);
                return TRUE;
            }
            break;
        case 47:
            if (mState != 22) {
                mUnk_669 = 1;
                mStateValue = 0;
                SetState(22);
                return TRUE;
            }
            break;
        case 41:
            if (mState != 23) {
                SetState(23);
                return TRUE;
            }
            break;
        case 49:
            if (mState != 24) {
                SetState(24);
                return TRUE;
            }
            break;
        case 32:
            if (mState != 8) {
                SetState(8);
                return TRUE;
            }
            break;
        case 36:
            if (mState != 12) {
                SetState(12);
                return TRUE;
            }
            break;
        case 35:
            if (mState != 51) {
                SetState(51);
                return TRUE;
            }
            break;
        case 39:
            if (mState != 76) {
                SetState(76);
                return TRUE;
            }
            break;
        case 38:
            if (mState != 77) {
                SetState(77);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

// Some sight actions only set the rest hold; the others enter the rest state when they can.
int UnkStruct_020346f0::TryHoldOrEnterRest() {
    s32 state;

    switch (GetSightAction()) {
        case 32:
        case 33:
        case 36:
        case 39:
        case 41:
        case 44:
        case 45:
        case 46:
        case 47:
        case 49:
            if (func_02044920() > 300) {
                break;
            }
            if (mState == 0) {
                break;
            }
        case 4:
        case 5:
            mHoldRest = TRUE;
            break;
        default:
            state = GetRestState();
            if (state == 5 || vfunc_76()->y == 0) {
                SetState((u16) state);
                return TRUE;
            }
            break;
    }
    return FALSE;
}
