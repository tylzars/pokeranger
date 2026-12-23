#include "main/code_02066e28.h"
#include "main/code_020a5c54.h"
#include "main/code_020676ec.h"
#include "main/code_02067a20.h"
#include "main/code_0203041c.h"
#include "main/code_020375f0.h"
#include "main/code_02041584.h"
#include "main/code_0203ffe0.h"
#include "main/code_02040018.h"
#include "main/code_0203a618.h"
#include "main/code_0203e81c.h"
#include "main/code_02042e7c.h"
#include "main/code_02007818.h"
#include "main/code_0203f27c.h"
#include "main/code_020148d4.h"
#include "main/code_0202c42c.h"
#include "main/code_020935ec.h"
#include "main/code_02041078.h"
#include "main/code_02041d88.h"
#include "main/code_02042b8c.h"
#include "main/code_02042d84.h"
#include "main/code_0204307c.h"
#include "main/code_02067cc0.h"
#include "main/code_020b132c.h"

UnkStruct_020346f0 *UnkStruct_020346f0::StateFindNearestFollower() {
    UnkStruct_020346f0 *object;
    UnkStruct_020346f0 *nearest = NULL;
    int nearestDist = 0x7fffffff;
    for (object = mUnk_48c->mFirst; object != NULL; object = object->mUnk_490) {
        if (object != this && (object->mUnk_418 & 0x10) && object->mKind == 1) {
            void *speciesTable = gPokemonDataTable;
            if (IsExcludedSpecies(speciesTable, object->vfunc_4()) == 0) {
                Vec3 *pos = vfunc_76();
                Vec3 *otherPos = object->vfunc_76();
                Vec3 *pos2 = vfunc_76();
                Vec3 *otherPos2 = object->vfunc_76();
                int dist = ComputeLength2D(pos->x - otherPos->x, pos2->z - otherPos2->z);
                if (dist < nearestDist) {
                    nearest = object;
                    nearestDist = dist;
                }
            }
        }
    }
    if (nearestDist > GetFarDistance()) {
        nearest = NULL;
    }
    return nearest;
}

void UnkStruct_020346f0::UpdateState32(Vec3 *step) {
    ApplyFall(step);
    switch (mStep) {
        case 0:
            mFallAccel = mBaseFallAccel;
            mUnk_4a8 |= 0x10;
            SpawnFacingRecordEffect();
            if (mUnk_4e4) {
                SetAnimation(10);
                mStep = 1;
            } else {
                SetAnimation(5);
                mStep = 2;
            }
            break;
        case 1:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                SetAnimation(5);
                mStep = 2;
            }
            break;
        case 2:
            mStateTimer = MapRandomBelow(120) + 180;
            mStep = 3;
            break;
        case 3:
            if (mStateTimer == 0) {
                if (mUnk_4e8) {
                    SetAnimation(11);
                    mStep = 4;
                } else {
                    mStep = 10;
                }
            }
            break;
        case 4:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                mStep = 10;
            }
            break;
        case 10:
            func_0203fe78();
            if ((s32) mNoActionTimer < 240) {
                mNoActionTimer = 240;
            }
            SetState(2);
            break;
    }
}

void UnkStruct_020346f0::UpdateGrowState(Vec3 *step) {
    u8 amount = mUnk_63d;
    if (amount == 0) {
        SetState(2);
        return;
    }
    Vec3 *size = &mUnk_78;
    s32 x = mUnk_78.x;
    s32 y = size->y;
    s32 z = size->z;
    switch (mStep) {
        case 0:
            if (amount == 0) {
                SetState(2);
                return;
            }
            mGrown = 1;
            SetAnimation(3);
            mStateValue = GetNextGrowSize(x);
            mStep = 1;
            break;
        case 1:
            if (mUnk_66c) {
                if (mUpdateFrames & 2) {
                    x += 0x8000;
                } else {
                    y += 0x8000;
                }
            } else {
                x += 0x1000;
                y += 0x1000;
            }
            if (x >= mStateValue) {
                x = mStateValue;
                y = mStateValue;
                SetState(2);
            }
            mUnk_78.x = x;
            mUnk_78.y = y;
            mUnk_78.z = z;
            break;
    }
}

int UnkStruct_020346f0::GetGrowStepSize(int step) {
    if (mUnk_66c) {
        return 0x30000;
    }
    return (step << 14) + 0x10000;
}

int UnkStruct_020346f0::GetNextGrowSize(int size) {
    int i;
    int stepSize;
    if (mUnk_66c) {
        return GetGrowStepSize(0);
    }
    for (i = 1; i <= 8; i++) {
        stepSize = GetGrowStepSize(i);
        if (stepSize > size) {
            i++;
            if (i > 8) {
                i = 8;
            }
            return GetGrowStepSize(i);
        }
    }
    return stepSize;
}

void UnkStruct_020346f0::UpdateShrinkBack() {
    if (mGrown) {
        if (mState != 33) {
            Vec3 *size = &mUnk_78;
            s32 x = mUnk_78.x;
            s32 y = size->y;
            s32 z = size->z;
            if (x > 0x10000) {
                if (mUnk_66c) {
                    if (mUpdateFrames & 2) {
                        x -= 0x2000;
                    } else {
                        y -= 0x2000;
                    }
                } else {
                    x -= 0x100;
                    y -= 0x100;
                }
                if (x <= 0x10000) {
                    ResetGrowth();
                } else {
                    mUnk_78.x = x;
                    mUnk_78.y = y;
                    mUnk_78.z = z;
                }
            } else {
                ResetGrowth();
            }
        }
    }
}

void UnkStruct_020346f0::UpdateState34(Vec3 *step) {
    switch (mStep) {
        case 0: {
            Unk0206a318C e;
            Vec3 a;
            Vec3 b;
            int r;
            SetAnimation(3);
            func_02042e7c();
            func_020426a4();
            r = GetIdleActionValue();
            if (r) {
                a = GetFacingPointPosition(GetFacing());
                b = GetAngleVector(mHeading);
                Vec3 c = GetFacingPointOffset(GetFacing());
                c.z = 0;
                c.x = 0;
                SpawnKindFlagOffsetEffect(&e, this, r, &a, &b, &c, 0xffff);
            }
            if (mKind == 0) {
                Vec3 n;
                Vec3 *v = vfunc_76();
                s32 v1 = v->x - GetPlayerPosition()->x;
                Vec3 *w = vfunc_76();
                s32 v2 = w->z - GetPlayerPosition()->z;
                SetVec(&n, -v1, 0, -v2);
                NormalizeVec(&n);
                mUnk_6a4.x = n.x;
                mUnk_6a4.y = n.y;
                mUnk_6a4.z = n.z;
                mUnk_6a0 = 0x1000;
            } else if (mKind == 2) {
                mUnk_6a0 = mRecord->mUnk_28->mUnk_07;
            }
            mUnk_2be = 2;
            mStep = 1;
            break;
        }
        case 1:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                if ((s32) mNoActionTimer < 240) {
                    mNoActionTimer = 240;
                }
                mUnk_2be = 0;
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateActionEffectState(Vec3 *step) {
    Unk0206a318C e;
    Vec3 z;
    Vec3 v;
    func_02042e7c();
    mUnk_680 = 300;
    int r = GetIdleActionValue();
    SetVec(&z, 0, 0, 0);
    Vec3 *p = vfunc_80();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    SpawnKindFlagEffect(&e, this, r, &v, &z, 0xffff);
    SetState(2);
}

void UnkStruct_020346f0::UpdateRunAheadState(Vec3 *step) {
    switch (mStep) {
        case 0:
            SetAnimation(3);
            func_02042e7c();
            func_020426a4();
            mStateTimer = 180;
            mStep = 1;
            break;
        case 1: {
            Vec3 t;
            t = GetAngleVector(mHeading);
            s32 a = t.x;
            s32 b = t.z;
            Vec3 w = *vfunc_76();
            w.x += a << 3;
            w.z += b << 3;
            mTargetX = w.x;
            mTargetY = w.y;
            mTargetZ = w.z;
            if ((mUpdateFrames & 0x3f) == 0) {
                Unk0206a318C z;
                z.mUnk_00 = 0;
                z.mUnk_04 = 0;
                SpawnRecordEffect(&z, GetFacing(), 0, 0);
            }
            AdvanceMove(step, GetRunSpeed());
            if (mStateTimer == 0) {
                int r = GetNoActionTime();
                if (mNoActionTimer < r) {
                    mNoActionTimer = r;
                }
                SetState(2);
            }
            break;
        }
    }
}

void UnkStruct_020346f0::UpdateState37(Vec3 *step) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            func_02042e7c();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                if ((s32) mNoActionTimer < 60) {
                    mNoActionTimer = 60;
                }
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateState39(Vec3 *step) {
    switch (mStep) {
        case 0: {
            Vec3 w;
            Unk0206a318C e;
            SetAnimation(5);
            func_02042e7c();
            func_020426a4();
            w = GetAngleVector(mHeading);
            Vec3 u = GetFacingPointPosition(GetFacing());
            SpawnKindFlagEffect(&e, this, GetIdleActionValue(), &u, &w, 0xffff);
            mStep = 1;
            break;
        }
        case 1:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                SetState(2);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdatePolygonEffectState(Vec3 *step) {
    switch (mStep) {
        case 0:
            if (mStandAttack1Desc) {
                SetAnimation(8);
                mStep = 1;
            } else {
                SetAnimation(3);
                mStep = 2;
            }
            break;
        case 1:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                SetAnimation(3);
                mStep = 2;
            }
            break;
        case 2: {
            PolygonEffectRef o;
            func_02042e7c();
            func_020426a4();
            Vec3 v = GetFacingPointPosition(GetFacing());
            Vec3 w = *(Vec3 *) &mTargetX;
            Unk020f46b0 *g = data_020f46b0;
            func_020676ec(&o, g, &v, &w, this, 16, func_02040098(this), 0, 10);
            mUnk_610.mEffect = o.mEffect;
            mUnk_610.mId = o.mId;
            mStep = 3;
            break;
        }
        case 3: {
            PolygonEffect *step = mUnk_610.mEffect;
            if (!(step != NULL && mUnk_610.mId == step->mId && step->mPresent != 0)) {
                step = NULL;
            }
            if (step != NULL) {
                if (func_02067c70(&mUnk_610) == 0) {
                    break;
                }
            }
            if (mKind != 1) {
                PolygonEffect *q = mUnk_610.mEffect;
                if (!(q != NULL && mUnk_610.mId == q->mId && q->mPresent != 0)) {
                    q = NULL;
                }
                if (q != NULL) {
                    RemovePolygonEffectByRef(&mUnk_610);
                }
            }
            if (mAttack1StandDesc) {
                SetAnimation(9);
                mStep = 4;
            } else {
                int r = GetNoActionTime();
                if (mNoActionTimer < r) {
                    mNoActionTimer = r;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
        }
        case 4:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                int r = GetNoActionTime();
                if (mNoActionTimer < r) {
                    mNoActionTimer = r;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
    }
}

enum Unk0203071cA { Unk0203071cA_0, Unk0203071cA_1 };

void UnkStruct_020346f0::UpdateState40(Vec3 *step) {
    switch (mStep) {
        case 0:
            SetAnimation(5);
            func_02042e7c();
            mStep = 1;
            break;
        case 1:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                Unk0203071cA z = Unk0203071cA_0;
                if (z) {
                    if (mUnk_672 != 0) {
                        mUnk_672 = mUnk_672 - 1;
                    }
                    Vec3 v = mHomePosition;
                    UnkStruct_020346f0 *r = func_02040140(this, 0, &v, mUnk_5f4);
                    r->StartState18WithAngle(mUnk_5f4);
                }
                SetState(6);
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateState41(Vec3 *step) {
    switch (mStep) {
        case 0:
            if (GetFacing() == 0) {
                SetAnimation(10);
                func_02042e7c();
                mStep = 1;
            } else {
                TurnTowardHeading(GetFacingHeading(0));
                SetMoveAnimation();
            }
            break;
        case 1:
            if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
                u16 v = mRecord->mUnk_14;
                if (v != 0) {
                    func_020400c8(this, v, vfunc_76());
                    func_0203e924();
                } else {
                    SetState(6);
                }
            }
            break;
    }
}

void UnkStruct_020346f0::UpdateState42(Vec3 *step) {
    if (IsAnimEnding(mUnk_2a8, mUnk_38)) {
        if ((s32) mNoActionTimer < 240) {
            mNoActionTimer = 240;
        }
        SetAnimation(0);
        SetState(2);
    }
}

void UnkStruct_020346f0::UpdateFollowerTargetState(Vec3 *step) {
    if (mUnk_66f) {
        if (IsCharacterHandleValid(&mOtherObject)) {
            (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL)->ClearFollowerTarget();
        }
        SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
    }
    if (IsCharacterHandleValid(&mOtherObject) == 0) {
        SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
        if ((s32) mNoActionTimer < 240) {
            mNoActionTimer = 240;
        }
        SetState(2);
        return;
    }
    switch (mStep) {
        case 0:
            SetMoveAnimation();
            ResetMoveState();
            mStep = 1;
            break;
        case 1: {
            UnkStruct_020346f0 *q = IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL;
            if (q->mClaimed) {
                SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
                return;
            }
            Vec3 *v = GetCharacterHandlePosition((Unk02003260G *) &mOtherObject);
            mTargetX = v->x;
            mTargetY = v->y;
            mTargetZ = v->z;
            if (GetTargetDistance() < (mRecord->mBodyRadius << 9) + 0x1000) {
                (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL)
                    ->StartFollowerJumpSpin((Unk02003260A *) this);
                SetAnimation(3);
                func_02042e7c();
                mStateTimer = 300;
                mStep = 2;
            } else {
                AdvanceMove(step, GetRunSpeed());
            }
            break;
        }
        case 2:
            if (mStateTimer == 0) {
                mStep = 3;
            }
            break;
        case 3:
            if (IsCharacterHandleValid(&mOtherObject)) {
                Vec3 *v = GetCharacterHandlePosition((Unk02003260G *) &mOtherObject);
                s32 y = v->y;
                s32 z = v->z;
                s32 x = v->x;
                mTargetX = x;
                mTargetY = y;
                mTargetZ = z + 0x1000;
                if (AdvanceMove(step, GetRunSpeed())) {
                    UnkStruct_020346f0 *q = IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL;
                    UnkStruct_020f18c8 *o = data_020f18c8;
                    o->vfunc_31(vfunc_13(), this, q);
                    PlayWazaSound(gWazaSound, 0x2056);
                    (IsCharacterHandleValid(&mOtherObject) ? mOtherObject : NULL)->DismissFollower(0);
                    SetCharacterHandle((Unk02003260G *) &mOtherObject, 0);
                    StartFadeOut();
                }
            }
            break;
    }
}
