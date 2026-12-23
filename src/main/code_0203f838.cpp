#include "main/code_0203f838.h"
#include "main/code_0202c42c.h"
#include "main/code_0202cb30.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_02040018.h"
#include "main/code_02042acc.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0204307c.h"
#include "main/code_0203e94c.h"
#include "main/code_0203f354.h"
#include "main/code_0203fd6c.h"
#include "main/code_0205683c.h"
#include "main/code_0206bcc0.h"
#include "main/code_020148d4.h"
#include "main/code_020935ec.h"
#include "main/code_02092d04.h"
#include "main/code_02047210.h"

#pragma thumb on

int UnkStruct_020346f0::GetUnreactingRestState() {
    switch (mMoveKind) {
        case 15:
        case 17:
        case 18:
        case 19:
        case 20:
        case 23:
        case 24:
        case 0x25:
            return 7;
        case 2:
        case 16:
        case 21:
        case 22:
            if (vfunc_76()->y > 0) {
                return 7;
            }
            break;
    }
    return 6;
}

int UnkStruct_020346f0::func_0203fc18() {
    if (mState == 8) {
        return 0;
    }
    if (mState == 9) {
        return 0;
    }
    switch (mMoveKind) {
        case 0x1b:
        case 0x1c:
            if (mHidden != 0) {
                return 0;
            }
    }
    if (vfunc_7() == 0xcb && vfunc_76()->y > 0) {
        return 0;
    }
    return 8;
}

void UnkStruct_020346f0::func_0203fbd8() {
    mUnk_636 = 1;
    SetCollisionEnabled(0);
    StopRecordEffect();
    StopEffects();
    StopFollowEffectsByOwner(&mUnk_2f8->mUnk_19b0, this);
    SetState(0x5c);
}

void UnkStruct_020346f0::func_0203fb9c() {
    mUnk_62c = mRecord->mUnk_24->mUnk_09;
    mUnk_2b6 = 1;
    if (TryStartActionState() == 0) {
        StopEffects();
        SetState(0x59);
    }
}

int UnkStruct_020346f0::StartRunToViewEdge() {
    Vec3 seenPos;
    s32 angle;
    s32 distance;
    s32 side;
    if (mKind == 2) {
        if (func_02040868(this, &seenPos, &angle, &distance) != 0) {
            side = GetPokemonHeadingQuadrant(angle);
            switch (side) {
                case 0:
                    side = MapRandomBelow(2) == 0 ? 2 : 1;
                    break;
                case 1:
                    side = MapRandomBelow(2) == 0 ? 3 : 1;
                    break;
                case 2:
                    side = MapRandomBelow(2) == 0 ? 3 : 0;
                    break;
                case 3:
                    side = MapRandomBelow(2) == 0 ? 2 : 0;
                    break;
            }
        } else {
            side = MapRandomBelow(4);
        }
    } else {
        side = MapRandomBelow(4);
    }
    Vec3 target = GetMapOrigin(&mUnk_2f8);
    s32 margin = 16 - mStateValue;
    s32 width = 0x100 - margin;
    s32 height = 0xc0 - margin;
    switch (side) {
        case 0:
            target.x += margin << 9;
            target.z += MapRandomBelow(height) << 9;
            break;
        case 1:
            target.x += width << 9;
            target.z += MapRandomBelow(height) << 9;
            break;
        case 2:
            target.x += MapRandomBelow(width) << 9;
            target.z += margin << 9;
            break;
        default:
            target.x += MapRandomBelow(width) << 9;
            target.z += height << 9;
            break;
    }
    if (mUnk_623 != 0) {
        target.z += GetRandomHeight();
    }
    mTarget.x = target.x;
    mTarget.y = target.y;
    mTarget.z = target.z;
    mTargetSet = TRUE;
    mRunning = TRUE;
    if ((s32) mNoActionTimer < 60) {
        mNoActionTimer = 60;
    }
    SetState(0x53);
    return 1;
}

int UnkStruct_020346f0::PickFollowerTargetState() {
    if (mState != 0x4b) {
        UnkStruct_020346f0 *follower = FindNearestFollower();
        if (follower != NULL) {
            SetCharacterHandle((Unk02003260G *) &mOtherObject, (Unk02003260A *) follower);
            return 0x4b;
        }
    }
    return 0;
}

UnkStruct_020346f0 *UnkStruct_020346f0::FindNearestFollower() {
    UnkStruct_020346f0 *nearest = NULL;
    s32 bestDistance = 0x7fffffff;
    UnkStruct_020346f0 *other = mList->mFirst;
    while (other != NULL) {
        if (other != this && (other->mUnk_418 & 0x10) != 0 && other->mKind == 1) {
            void *table = gPokemonDataTable;
            if (IsExcludedSpecies(table, other->vfunc_4()) == 0) {
                Vec3 *v1 = vfunc_76();
                Vec3 *v2 = other->vfunc_76();
                Vec3 *v3 = vfunc_76();
                Vec3 *v4 = other->vfunc_76();
                s32 distance = ComputeLength2D(v1->x - v2->x, v3->z - v4->z);
                if (distance < bestDistance) {
                    nearest = other;
                    bestDistance = distance;
                }
            }
        }
        other = other->mNext;
    }
    if (bestDistance > GetFarDistance()) {
        nearest = NULL;
    }
    return nearest;
}

void UnkStruct_020346f0::func_0203f858(UnkStruct_020346f0 *b) {
    mUnk_632 = 1;
    SetCharacterHandle((Unk02003260G *) &mOtherObject, (Unk02003260A *) b);
    if (vfunc_7() == 0x83) {
        mUnk_630 = 0x1770;
    } else {
        mUnk_630 = 0x21c;
    }
    mHidden = 1;
    SetCollisionEnabled(0);
    mUnk_8c |= 1;
    mUnk_520.mHidden = 1;
    if ((b->mUnk_418 & 0x20000) != 0) {
        mUnk_418 |= 0x20000;
    } else {
        mUnk_418 &= 0xfffdffff;
    }
    SetState(0x34);
    mStep = 10;
}

s32 Yakumono::func_02002394() {
    Unk02092d04I *p = mUnk_494;
    int r;
    if (p != NULL) {
        r = p->mUnk_15;
    } else {
        r = 0;
    }
    if (r != 0) {
        return 1;
    }
    return 0;
}
