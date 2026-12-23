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
#include "main/code_02016f20.h"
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
            void *speciesTable = data_020f398c;
            if (func_0202c42c(speciesTable, object->vfunc_4()) == 0) {
                Vec3 *pos = vfunc_76();
                Vec3 *otherPos = object->vfunc_76();
                Vec3 *pos2 = vfunc_76();
                Vec3 *otherPos2 = object->vfunc_76();
                int dist = func_020446f0(pos->x - otherPos->x, pos2->z - otherPos2->z);
                if (dist < nearestDist) {
                    nearest = object;
                    nearestDist = dist;
                }
            }
        }
    }
    if (nearestDist > func_02043d44()) {
        nearest = NULL;
    }
    return nearest;
}

void UnkStruct_020346f0::UpdateState32(Vec3 *step) {
    ApplyFall(step);
    switch (mStep) {
        case 0:
            mFallAccel = mUnk_604;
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
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                SetAnimation(5);
                mStep = 2;
            }
            break;
        case 2:
            mUnk_61c = func_02044ab4(120) + 180;
            mStep = 3;
            break;
        case 3:
            if (mUnk_61c == 0) {
                if (mUnk_4e8) {
                    SetAnimation(11);
                    mStep = 4;
                } else {
                    mStep = 10;
                }
            }
            break;
        case 4:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                mStep = 10;
            }
            break;
        case 10:
            func_0203fe78();
            if ((s32) mUnk_682 < 240) {
                mUnk_682 = 240;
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
            mUnk_710 = GetNextGrowSize(x);
            mStep = 1;
            break;
        case 1:
            if (mUnk_66c) {
                if (mUnk_620 & 2) {
                    x += 0x8000;
                } else {
                    y += 0x8000;
                }
            } else {
                x += 0x1000;
                y += 0x1000;
            }
            if (x >= mUnk_710) {
                x = mUnk_710;
                y = mUnk_710;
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
                    if (mUnk_620 & 2) {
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
                b = func_020447c0(mHeading);
                Vec3 c = GetFacingPointOffset(GetFacing());
                c.z = 0;
                c.x = 0;
                func_0203ffe0(&e, this, r, &a, &b, &c, 0xffff);
            }
            if (mKind == 0) {
                Vec3 n;
                Vec3 *v = vfunc_76();
                s32 v1 = v->x - func_02044934()->x;
                Vec3 *w = vfunc_76();
                s32 v2 = w->z - func_02044934()->z;
                func_020b1468(&n, -v1, 0, -v2);
                func_020b132c(&n);
                mUnk_6a4.x = n.x;
                mUnk_6a4.y = n.y;
                mUnk_6a4.z = n.z;
                mUnk_6a0 = 0x1000;
            } else if (mKind == 2) {
                mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
            }
            mUnk_2be = 2;
            mStep = 1;
            break;
        }
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                if ((s32) mUnk_682 < 240) {
                    mUnk_682 = 240;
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
    func_020b1468(&z, 0, 0, 0);
    Vec3 *p = vfunc_80();
    v.x = p->x;
    v.y = p->y;
    v.z = p->z;
    func_0203fffc(&e, this, r, &v, &z, 0xffff);
    SetState(2);
}

void UnkStruct_020346f0::UpdateRunAheadState(Vec3 *step) {
    switch (mStep) {
        case 0:
            SetAnimation(3);
            func_02042e7c();
            func_020426a4();
            mUnk_61c = 180;
            mStep = 1;
            break;
        case 1: {
            Vec3 t;
            t = func_020447c0(mHeading);
            s32 a = t.x;
            s32 b = t.z;
            Vec3 w = *vfunc_76();
            w.x += a << 3;
            w.z += b << 3;
            mTargetX = w.x;
            mTargetY = w.y;
            mTargetZ = w.z;
            if ((mUnk_620 & 0x3f) == 0) {
                Unk0206a318C z;
                z.mUnk_00 = 0;
                z.mUnk_04 = 0;
                SpawnRecordEffect(&z, GetFacing(), 0, 0);
            }
            AdvanceMove(step, GetRunSpeed());
            if (mUnk_61c == 0) {
                int r = func_02042b8c();
                if (mUnk_682 < r) {
                    mUnk_682 = r;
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
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                if ((s32) mUnk_682 < 60) {
                    mUnk_682 = 60;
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
            w = func_020447c0(mHeading);
            Vec3 u = GetFacingPointPosition(GetFacing());
            func_0203fffc(&e, this, GetIdleActionValue(), &u, &w, 0xffff);
            mStep = 1;
            break;
        }
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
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
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                SetAnimation(3);
                mStep = 2;
            }
            break;
        case 2: {
            Unk02067cf4 o;
            func_02042e7c();
            func_020426a4();
            Vec3 v = GetFacingPointPosition(GetFacing());
            Vec3 w = *(Vec3 *) &mTargetX;
            Unk020f46b0 *g = data_020f46b0;
            func_020676ec(&o, g, &v, &w, this, 16, func_02040098(this), 0, 10);
            mUnk_610.mUnk_00 = o.mUnk_00;
            mUnk_610.mUnk_04 = o.mUnk_04;
            mStep = 3;
            break;
        }
        case 3: {
            PolygonEffect *step = mUnk_610.mUnk_00;
            if (!(step != NULL && mUnk_610.mUnk_04 == step->mUnk_30 && step->mUnk_34 != 0)) {
                step = NULL;
            }
            if (step != NULL) {
                if (func_02067c70(&mUnk_610) == 0) {
                    break;
                }
            }
            if (mKind != 1) {
                PolygonEffect *q = mUnk_610.mUnk_00;
                if (!(q != NULL && mUnk_610.mUnk_04 == q->mUnk_30 && q->mUnk_34 != 0)) {
                    q = NULL;
                }
                if (q != NULL) {
                    func_02067cc0(&mUnk_610);
                }
            }
            if (mAttack1StandDesc) {
                SetAnimation(9);
                mStep = 4;
            } else {
                int r = func_02042b8c();
                if (mUnk_682 < r) {
                    mUnk_682 = r;
                }
                SetAnimation(0);
                SetState(2);
            }
            break;
        }
        case 4:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                int r = func_02042b8c();
                if (mUnk_682 < r) {
                    mUnk_682 = r;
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
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                Unk0203071cA z = Unk0203071cA_0;
                if (z) {
                    if (mUnk_672 != 0) {
                        mUnk_672 = mUnk_672 - 1;
                    }
                    Vec3 v = mHomePosition;
                    UnkStruct_020346f0 *r = func_02040140(this, 0, &v, mUnk_5f4);
                    r->func_0204371c(mUnk_5f4);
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
                TurnTowardHeading(func_02044844(0));
                func_02041584();
            }
            break;
        case 1:
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                u16 v = mUnk_4b8->mUnk_14;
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
    if (func_020020d4(mUnk_2a8, mUnk_38)) {
        if ((s32) mUnk_682 < 240) {
            mUnk_682 = 240;
        }
        SetAnimation(0);
        SetState(2);
    }
}

void UnkStruct_020346f0::UpdateFollowerTargetState(Vec3 *step) {
    if (mUnk_66f) {
        if (IsCharacterHandleValid(&mUnk_608)) {
            (IsCharacterHandleValid(&mUnk_608) ? mUnk_608 : NULL)->func_02043ba8();
        }
        SetCharacterHandle((Unk02003260G *) &mUnk_608, 0);
    }
    if (IsCharacterHandleValid(&mUnk_608) == 0) {
        SetCharacterHandle((Unk02003260G *) &mUnk_608, 0);
        if ((s32) mUnk_682 < 240) {
            mUnk_682 = 240;
        }
        SetState(2);
        return;
    }
    switch (mStep) {
        case 0:
            func_02041584();
            ResetMoveState();
            mStep = 1;
            break;
        case 1: {
            UnkStruct_020346f0 *q = IsCharacterHandleValid(&mUnk_608) ? mUnk_608 : NULL;
            if (q->mUnk_65c) {
                SetCharacterHandle((Unk02003260G *) &mUnk_608, 0);
                return;
            }
            Vec3 *v = GetCharacterHandlePosition((Unk02003260G *) &mUnk_608);
            mTargetX = v->x;
            mTargetY = v->y;
            mTargetZ = v->z;
            if (GetTargetDistance() < (mUnk_4b8->mBodyRadius << 9) + 0x1000) {
                (IsCharacterHandleValid(&mUnk_608) ? mUnk_608 : NULL)->func_02043c00((Unk02003260A *) this);
                SetAnimation(3);
                func_02042e7c();
                mUnk_61c = 300;
                mStep = 2;
            } else {
                AdvanceMove(step, GetRunSpeed());
            }
            break;
        }
        case 2:
            if (mUnk_61c == 0) {
                mStep = 3;
            }
            break;
        case 3:
            if (IsCharacterHandleValid(&mUnk_608)) {
                Vec3 *v = GetCharacterHandlePosition((Unk02003260G *) &mUnk_608);
                s32 y = v->y;
                s32 z = v->z;
                s32 x = v->x;
                mTargetX = x;
                mTargetY = y;
                mTargetZ = z + 0x1000;
                if (AdvanceMove(step, GetRunSpeed())) {
                    UnkStruct_020346f0 *q = IsCharacterHandleValid(&mUnk_608) ? mUnk_608 : NULL;
                    UnkStruct_020f18c8 *o = data_020f18c8;
                    o->vfunc_31(vfunc_13(), this, q);
                    func_020a5d28(data_020f4fb8, 0x2056);
                    (IsCharacterHandleValid(&mUnk_608) ? mUnk_608 : NULL)->func_02043bcc(0);
                    SetCharacterHandle((Unk02003260G *) &mUnk_608, 0);
                    func_02043a2c();
                }
            }
            break;
    }
}
