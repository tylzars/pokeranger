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
#include "main/code_02043d44.h"
#include "main/code_02044844.h"
#include "main/code_02044934.h"
#include "main/code_020448bc.h"

#pragma thumb on

static inline void func_0203a91c_inline(Vec3 *b, int c, int d) {
    s32 e;
    s32 f;

    if (d >= 0) {
        e = data_020df688[((((d << 16) / 0x6488) & 0xffff) >> 4) << 1];
    } else {
        e = -data_020df688[((((-d << 16) / 0x6488) & 0xffff) >> 4) << 1];
    }
    b->x = b->x + (-(c * e) >> 12);
    if (d < 0) {
        d = -d;
    }
    f = (((d << 16) / 0x6488) & 0xffff) >> 4;
    e = data_020df688[(f << 1) + 1];
    b->z = b->z + (-(c * e) >> 12);
}

int UnkStruct_020346f0::func_0203b500() {
    int b;

    if (func_02042d58() == 62 && mState != 55) {
        b = func_0203e81c();
        if (b != 0) {
            SetState(b);
            return 1;
        }
    }
    return 0;
}

int UnkStruct_020346f0::func_0203b440(Vec3 *b) {
    switch (func_02042d08()) {
        case 51:
            if (mState != 17) {
                if (mUnk_63a > func_02042ce8()) {
                    mTargetX = b->x;
                    mTargetY = b->y;
                    mTargetZ = b->z;
                    mUnk_63a = 0;
                    SetState(17);
                    return 1;
                }
            }
            break;
        case 65:
            if (mState != 56) {
                if (mUnk_63a > func_02042ce8()) {
                    mUnk_63a = 0;
                    SetState(56);
                    return 1;
                }
            }
            break;
        case 66:
            if (mState != 49) {
                if (mUnk_63a > func_02042ce8()) {
                    mUnk_63a = 0;
                    SetState(49);
                    return 1;
                }
            }
            break;
    }
    return 0;
}

void UnkStruct_020346f0::func_0203b3d4() {
    UnkStruct_020346f0 *b;
    Vec3 c;
    Vec3 *p;

    if (mUnk_63a != 0) {
        mUnk_63a = 0;
        for (b = mUnk_48c->mUnk_00; b != 0; b = b->mUnk_490) {
            if (b != this && (b->mUnk_418 & 0x10) != 0) {
                p = vfunc_76();
                c.x = p->x;
                c.y = p->y;
                c.z = p->z;
                b->func_02043a78(&c);
            }
        }
    }
}

int UnkStruct_020346f0::func_0203b3a0(int b) {
    if (func_02042d58() == 34 && b < (mUnk_4b8->mBodyRadius << 9)) {
        SetState(20);
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203b294(Vec3 *b) {
    int c;

    switch (func_02042d58()) {
        case 44:
            if (mState != 25) {
                mUnk_666 = 1;
                SetState(25);
                return 1;
            }
            break;
        case 45:
            if (mState != 25) {
                mUnk_666 = 0;
                SetState(25);
                return 1;
            }
            break;
        case 51:
            if (mState != 17) {
                mTargetX = b->x;
                mTargetY = b->y;
                mTargetZ = b->z;
                SetState(17);
                return 1;
            }
            break;
        case 40:
            c = TryPickRandomTarget();
            if (c != 0) {
                SetState(c);
                return 1;
            }
            break;
        case 55:
            if (mState != 27) {
                SetState(27);
                return 1;
            }
            break;
        case 59:
            if (mState != 54) {
                SetState(54);
                return 1;
            }
            break;
        case 60:
            if (mState != 43) {
                SetState(43);
                return 1;
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203aec8(int b, Vec3 *c, int d) {
    Vec3 f;
    Vec3 *p;
    s32 e;
    s32 g;

    switch (func_02042d58()) {
        case 32:
            e = func_0203fc18();
            if (e != 0) {
                if (func_02040288(this) != 0) {
                    mRepeatsEffect = 1;
                    mHeading = d;
                    SetFacing(func_02044854(d));
                    SetState(e);
                    return 1;
                }
            }
            break;
        case 36:
            if (mState != 12) {
                if (func_02040288(this) != 0) {
                    SetFacing(func_02044854(d));
                    SetState(12);
                    return 1;
                }
            }
            break;
        case 54:
            if (mState != 13) {
                if (func_02040288(this) != 0) {
                    SetFacing(func_02044854(d));
                    SetState(13);
                    return 1;
                }
            }
            break;
        case 46:
            if (mState != 22) {
                mTargetX = c->x;
                mTargetY = c->y;
                mTargetZ = c->z;
                mUnk_669 = 0;
                mUnk_710 = 0;
                SetState(22);
                return 1;
            }
            break;
        case 47:
            if (mState != 22) {
                if (mUnk_626 == 0 || mUnk_65d == 0) {
                    mTargetX = c->x;
                    mTargetY = c->y;
                    mTargetZ = c->z;
                    mUnk_669 = 1;
                    mUnk_710 = func_02042d28();
                    SetState(22);
                    return 1;
                }
            }
            break;
        case 49:
            if (mState != 24) {
                if (mUnk_626 == 0 || mUnk_65d == 0) {
                    mUnk_6a0 = mUnk_4b8->mUnk_28->mUnk_07;
                    mHeading = d;
                    SetFacing(func_02044854(d));
                    func_020426a4();
                    mTargetX = c->x;
                    mTargetY = c->y;
                    mTargetZ = c->z;
                    SetState(24);
                    return 1;
                }
            }
            break;
        case 41:
            if (mState != 23) {
                mTargetX = c->x;
                mTargetY = c->y;
                mTargetZ = c->z;
                SetState(23);
                return 1;
            }
            break;
        case 35:
            if (mState != 51) {
                mTargetX = c->x;
                mTargetY = c->y;
                mTargetZ = c->z;
                SetState(51);
                return 1;
            }
            break;
        case 42:
            mUnk_666 = 1;
            mUnk_667 = 1;
            mUnk_710 = func_02042d28();
            SetState(84);
            return 1;
        case 43:
            mUnk_666 = 0;
            mUnk_667 = 1;
            mUnk_710 = func_02042d28();
            SetState(84);
            return 1;
        case 56:
            if (mUnk_632 == 0) {
                if (mState != 52) {
                    if (func_02040288(this) != 0) {
                        SetState(52);
                        return 1;
                    }
                }
            }
            break;
        case 63:
            if (mState != 14) {
                if (func_02040288(this) != 0) {
                    mHeading = d;
                    SetFacing(func_02044854(d));
                    g = GetIdleActionValue() << 9;
                    if (b > g) {
                        g = b;
                    }
                    p = vfunc_76();
                    f.x = p->x;
                    f.y = p->y;
                    f.z = p->z;
                    func_0203a91c_inline(&f, g, d);
                    mTargetX = f.x;
                    mTargetY = f.y;
                    mTargetZ = f.z;
                    SetState(14);
                    return 1;
                }
            }
            break;
        case 57:
            if (mState != 32) {
                if (func_02040288(this) != 0) {
                    SetState(32);
                    return 1;
                }
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203ad64(int b) {
    s32 c;
    s32 d;
    s32 e;
    Vec3 f;
    Vec3 g;
    Vec3 *p;

    mUnk_671 = 0;
    c = func_02040258(this);
    if (c != 0 && func_0203ad30()) {
        return 1;
    }
    if (c != 0 && IsHeadingInView(GetPlayerHeading()) != 0) {
        c = func_02041210();
        d = 1;
        if (mIgnoresHomeArea == 0) {
            p = vfunc_76();
            f.x = p->x;
            f.y = p->y;
            f.z = p->z;
            if (IsInHomeArea(&f) == 0) {
                d = 0;
            }
            p = func_02044934();
            g.x = p->x;
            g.y = p->y;
            g.z = p->z;
            if (IsInHomeArea(&g) == 0) {
                d = 0;
            }
        }
        if (d != 0 && c < func_02043d44()) {
            if (b != 0) {
                TurnTowardPlayer();
            }
            if (GetIdleAction() == 8 && mUnk_680 == 1) {
                e = 1;
            } else {
                e = 0;
            }
            if (mUnk_65d == 0 && mUnk_655 == 0 && e == 0) {
                mUnk_655 = 1;
                func_02042794();
            }
            d = func_02043d84();
            if (c < d) {
                if (func_0203abfc()) {
                    return 1;
                }
            }
            if (mUnk_682 == 0) {
                if (func_0203abd4()) {
                    return 1;
                }
                if (c < d) {
                    if (func_0203aabc()) {
                        return 1;
                    }
                }
                if (func_0203aa08()) {
                    return 1;
                }
            }
        } else {
            mUnk_655 = 0;
        }
    } else {
        mUnk_655 = 0;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203ad30() {
    int b;

    if (func_02042d58() == 37 && mUnk_682 == 0) {
        b = func_0203f9d0();
        if (b != 0) {
            SetState(b);
            return 1;
        }
    }
    return 0;
}

int UnkStruct_020346f0::func_0203abfc() {
    Vec3 *b;

    switch (func_02042d58()) {
        case 44:
            if (mState != 25) {
                mUnk_666 = 1;
                SetState(25);
                return 1;
            }
            break;
        case 45:
            if (mState != 25) {
                mUnk_666 = 0;
                SetState(25);
                return 1;
            }
            break;
        case 33:
            if (vfunc_76()->y == 0) {
                if (mState != 25 && mState != 29) {
                    if (mUnk_682 == 0) {
                        SetState(29);
                    } else {
                        SetState(25);
                    }
                    return 1;
                }
            }
            break;
        case 51:
            if (mState != 17) {
                b = func_02044934();
                mTargetX = b->x;
                mTargetY = b->y;
                mTargetZ = b->z;
                SetState(17);
                return 1;
            }
            break;
        case 55:
            if (mState != 27) {
                SetState(27);
                return 1;
            }
            break;
        case 59:
            if (mState != 54) {
                SetState(54);
                return 1;
            }
            break;
        case 60:
            if (mState != 43) {
                SetState(43);
                return 1;
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203abd4() {
    if (func_02042d58() == 50 && mState != 28) {
        SetState(28);
        return 1;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203aabc() {
    switch (func_02042d58()) {
        case 46:
            if (mState != 22) {
                mUnk_669 = 0;
                mUnk_710 = 0;
                SetState(22);
                return 1;
            }
            break;
        case 47:
            if (mState != 22) {
                mUnk_669 = 1;
                mUnk_710 = 0;
                SetState(22);
                return 1;
            }
            break;
        case 41:
            if (mState != 23) {
                SetState(23);
                return 1;
            }
            break;
        case 49:
            if (mState != 24) {
                SetState(24);
                return 1;
            }
            break;
        case 32:
            if (mState != 8) {
                SetState(8);
                return 1;
            }
            break;
        case 36:
            if (mState != 12) {
                SetState(12);
                return 1;
            }
            break;
        case 35:
            if (mState != 51) {
                SetState(51);
                return 1;
            }
            break;
        case 39:
            if (mState != 76) {
                SetState(76);
                return 1;
            }
            break;
        case 38:
            if (mState != 77) {
                SetState(77);
                return 1;
            }
            break;
    }
    return 0;
}

int UnkStruct_020346f0::func_0203aa08() {
    s32 b;

    switch (func_02042d58()) {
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
            mUnk_671 = 1;
            break;
        default:
            b = GetRestState();
            if (b == 5 || vfunc_76()->y == 0) {
                SetState((u16) b);
                return 1;
            }
            break;
    }
    return 0;
}
