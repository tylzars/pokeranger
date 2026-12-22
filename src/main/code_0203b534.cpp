#include "main/code_0203b534.h"
#include "main/code_0203aa08.h"
#include "main/code_02040018.h"
#include "main/code_02041210.h"
#include "main/code_0204124c.h"
#include "main/code_02042d84.h"
#include "main/code_02043d44.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203f704.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_020310fc.h"
#include "main/code_02044ab4.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_020147d4.h"
#include "main/code_02001afc.h"

#pragma thumb on

void UnkStruct_020346f0::func_0203bb00() {
    int b;
    if (mUnk_682 == 0) {
        b = func_0203b908();
        if (b == 0) {
            b = 3;
        }
    } else {
        b = 3;
    }
    if ((mMoveKind == 32 || mMoveKind == 35) && b == 3) {
        b = 4;
    }
    SetState(b);
}

int UnkStruct_020346f0::func_0203b908() {
    u32 b = GetIdleActionChance();
    u32 c;
    if (func_02044ab4(100) < b) {
        switch (GetIdleAction()) {
            case 26:
                if (mRestOverrideState == 0) {
                    mRestOverrideState = 1;
                    mUnk_710 = GetIdleActionValue();
                    return (u16) GetRestState();
                }
                mRestOverrideState = 0;
                break;
            case 27:
                mRunning = 1;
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
                s32 d = func_02041210();
                if (d < func_02043d44()) {
                    if ((s32) mUnk_672 > 0) {
                        d = GetHomeDistance();
                        if (d > 0x2000) {
                            if (d < func_02043d44()) {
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
                if (d > func_02043d84()) {
                    Vec3 *e = &mHomePosition;
                    mTargetX = e->x;
                    mTargetY = e->y;
                    mTargetZ = e->z;
                    mUnk_653 = 1;
                    mRunning = 1;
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
    c = func_02042bb8();
    if (c != 0 && func_02044ab4(100) < c) {
        Vec3 *p = func_02044934();
        Vec3 *q = func_02044934();
        s32 d = func_020446f0(p->x - mHomePosition.x, q->z - mHomePosition.z);
        if (d < GetHomeAreaExtent()) {
            int r = TryPickRandomTarget();
            if (r != 0) {
                return r;
            }
        }
    }
    if (mUnk_4b8->mUnk_14 != 0) {
        if (func_02044ab4(100) < b) {
            return 41;
        }
    }
    func_020312d8();
    return 0;
}

int UnkStruct_020346f0::func_0203b884(int b) {
    int r = 0;
    switch (mKind) {
        case 1:
            if ((mUnk_4b4 & 3) != (mUnk_620 & 3)) {
                return r;
            }
            r = func_0203b740(b);
            break;
        case 2:
            if ((mUnk_4b4 & 3) != (mUnk_620 & 3)) {
                return r;
            }
            r = func_0203b658(b);
            break;
        case 0:
            if ((mUnk_4b4 & 3) != (mUnk_620 & 3)) {
                return r;
            }
            r = func_0203ad64(b);
            break;
    }
    return r;
}

int UnkStruct_020346f0::func_0203b740(int e) {
    s32 b;
    s32 c;
    Vec3 *p;
    Vec3 *q;
    if (data_020f18ac->mUnk_7468 != 0 || mUnk_464 != 0 || mUnk_474 != 0 || mUnk_468 != 0) {
        if (mUnk_623 != 0 || vfunc_76()->y <= 0) {
            if (mState != 1) {
                func_0203fe8c();
                SetState(1);
            }
            return 1;
        }
    }
    b = mUnk_694.x;
    c = mUnk_694.z;
    p = vfunc_76();
    q = vfunc_76();
    b = func_020446f0(p->x - b, q->z - c);
    if (mUnk_661 != 0 && mUnk_662 != 0) {
        if (b <= func_02041210()) {
            mUnk_661 = 0;
        }
    }
    if (mUnk_661 == 0 && b > 0x1800) {
        if (b > func_02043d44()) {
            mUnk_2b6 = 2;
            mRunning = 1;
        }
        if (mState != 3) {
            SetState(3);
            return 1;
        }
    } else {
        if (mUnk_661 == 0 && mUnk_662 == 0) {
            mUnk_661 = 1;
        }
        mUnk_2b6 = 1;
        mRunning = 0;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203b658(int b) {
    Vec3 v;
    s32 c;
    s32 d;
    if (mUnk_2f8->vfunc_42() == 0) {
        return 0;
    }
    if (func_02040258(this) == 0) {
        return 0;
    }
    if (vfunc_4() == 0x8e && mUnk_632 == 0) {
        if (func_0203b534() != 0) {
            return 1;
        }
    }
    if (mUnk_682 == 0) {
        if (func_0203b500() != 0) {
            return 1;
        }
    }
    if (func_02040868(this, &v, &c, &d) != 0) {
        if (func_0203b440(&v) != 0) {
            return 1;
        }
        if (func_0203b3a0(d) != 0) {
            return 1;
        }
        if (d < func_02043d44()) {
            if (IsHeadingInView(c) != 0) {
                if (func_0203b294(&v) != 0) {
                    return 1;
                }
                if (mUnk_682 == 0) {
                    if (func_0203aec8(d, &v, c) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

int UnkStruct_020346f0::func_0203b534() {
    int c;
    int d;
    int e;
    UnkStruct_020346f0 *p;
    if (func_02040288(this) != 0) {
        c = 0;
        d = 0;
        e = 0;
        for (p = mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
            if (p != this && (p->mUnk_418 & 0x10) != 0 && p->mKind == 2 && p->mUnk_632 != 0) {
                int f = vfunc_7();
                if (f == p->vfunc_7()) {
                    c++;
                    if (p->mState != 0x34) {
                        d++;
                        if (func_02040288(p) != 0) {
                            e++;
                        }
                    }
                }
            }
        }
        if (mUnk_684 == 0 && d >= 1 && c == e) {
            for (p = mUnk_48c->mUnk_00; p != 0; p = p->mUnk_490) {
                if (p != this && (p->mUnk_418 & 0x10) != 0 && p->mKind == 2 && p->mUnk_632 != 0) {
                    int g = vfunc_7();
                    if (g == p->vfunc_7()) {
                        if (p->mState != 0x34) {
                            p->func_02043af4();
                        }
                    }
                }
            }
            func_02043af4();
            return 1;
        }
        if (c == 0 && mState != 0x34) {
            SetState(0x34);
            return 1;
        }
    }
    return 0;
}
