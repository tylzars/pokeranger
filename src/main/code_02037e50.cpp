#include "main/code_02037e50.h"
#include "main/code_020020d4.h"
#include "main/code_02038ecc.h"
#include "main/code_02039f10.h"
#include "main/code_0203a91c.h"
#include "main/code_0203a99c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fe8c.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_02041584.h"
#include "main/code_02041714.h"
#include "main/code_02041724.h"
#include "main/code_02042b68.h"
#include "main/code_02042c94.h"
#include "main/code_02042d84.h"
#include "main/code_020446f0.h"
#include "main/code_02044aa0.h"
#include "main/code_02044ab4.h"
#include "main/code_0204487c.h"
#include "main/code_020a5c54.h"
#include "main/code_020043d8.h"
#include "code_020c1b28.h"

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

void UnkStruct_020346f0::func_02038394() {
    s32 b;
    s32 c;
    Vec3 d;
    s32 f;
    s32 g;

    if (mUnk_4a0 == 2 && func_02042d58() == 48) {
        if (func_02040868(this, &d, &b, &c)) {
            f = vfunc_76()->x - d.x;
            g = vfunc_76()->z - d.z;
            f = func_0204487c(func_020c1b28(f, g));
            Vec3 h = d;
            func_0203a91c_inline(&h, 0xa000, f);
            mTargetX = h.x;
            mTargetY = h.y;
            mTargetZ = h.z;
            func_02041458();
        }
    }
    if (mMoveKind == 36 && mUnk_4a0 == 2 && mState == 11) {
        mUnk_63a = 0;
    }
}

void UnkStruct_020346f0::func_02038134(Vec3 *b) {
    s32 c;
    s32 d;

    switch (mStep) {
        case 0:
            func_0203fe8c();
            if (func_02038028()) {
                return;
            }
            if (func_020380f4()) {
                d = 30;
                if (mUnk_682 < d) {
                    mUnk_682 = d;
                }
                SetState(2);
                return;
            }
            c = mMoveKind;
            if (c == 9 && mUnk_625 == 0) {
                SetAnimation(0);
                mStep = 2;
                break;
            }
            if (c == 26) {
                SetAnimation(5);
                mStep = 2;
                break;
            }
            if (c == 8) {
                ResetMoveState();
                SetAnimation(1);
                mStep = 2;
                break;
            }
            if (mUnk_4f4) {
                if (GetAnimation() == 13 || GetAnimation() == 12) {
                    SetAnimation(14);
                    mStep = 1;
                    break;
                }
            }
            if (mUnk_4e0) {
                if (GetAnimation() == 3) {
                    SetAnimation(9);
                    mStep = 1;
                    break;
                }
            }
            if (mUnk_4d8) {
                if (GetAnimation() == 1) {
                    SetAnimation(7);
                    if (mUnk_625) {
                        func_020421ec();
                        mUnk_65d = 0;
                        func_020a5d28(data_020f4fb8, 0x205c);
                    }
                    mStep = 1;
                    break;
                }
            }
            SetAnimation(0);
            if (mUnk_625) {
                func_02042e3c(1);
            }
            mStep = 2;
            break;
        case 1:
            if (func_020020d4(&mUnk_2a8, mUnk_38)) {
                SetAnimation(0);
                if (mUnk_625) {
                    func_02042e3c(1);
                }
                mStep = 2;
            }
            break;
        case 2:
            if (mState == 85) {
                mUnk_61c = 1;
            } else if (mUnk_678 == 1) {
                mUnk_678 = 2;
                mUnk_61c = mUnk_710;
            } else {
                mUnk_61c = func_020412c0();
            }
            mStep = 3;
        case 3:
            if (mUnk_61c == 0) {
                if (mUnk_671 == 0) {
                    SetState(2);
                }
            } else if (mUnk_4a0 == 2) {
                if (func_020401ec(this)) {
                    SetState(2);
                }
            }
            break;
    }
    if (mMoveKind == 8) {
        AdvanceJumpMove(b, 0);
    } else {
        ApplyFall(b);
    }
    if (mUnk_4a0 == 1) {
        func_02041490();
    }
}

int UnkStruct_020346f0::func_020380f4() {
    if (mUnk_4a0 == 0) {
        if (func_02040e50((Vec3 *) vfunc_76())) {
            return 1;
        }
    } else if (mUnk_4a0 == 2) {
        if (func_020043d8() == 0) {
            return 1;
        }
    }
    return 0;
}

int UnkStruct_020346f0::func_02038028() {
    u32 b;

    if (mUnk_4a0 == 2 && func_02042de0() == 30 && mUnk_67c == 0) {
        b = func_02044ab4(100);
        if (b < func_02042db4()) {
            func_02042e3c(0);
            if (mUnk_65d) {
                mUnk_67c = func_02042d84();
                SetState(45);
            } else {
                SetState(44);
            }
            return 1;
        }
    }
    if (mUnk_4a0 == 0 || mUnk_4a0 == 2) {
        if (mMoveKind == 30) {
            SetState(46);
            return 1;
        }
        if (mUnk_682 == 0 && func_02042de0() == 19) {
            b = func_02044ab4(100);
            if (b < func_02042db4()) {
                SetState(46);
                return 1;
            }
        }
    }
    return 0;
}

void UnkStruct_020346f0::func_02037e50(Vec3 *b) {
    s32 c;
    s32 d;

    switch (mStep) {
        case 0:
            func_0203fe8c();
            if (func_020380f4()) {
                d = 30;
                if (mUnk_682 < d) {
                    mUnk_682 = d;
                }
                SetState(2);
                break;
            }
            if (mMoveKind == 22) {
                SetAnimation(13);
            } else {
                SetAnimation(12);
            }
            if (mState == 86) {
                mUnk_61c = 1;
            } else if (mUnk_678 == 1) {
                mUnk_678 = 2;
                mUnk_61c = mUnk_710;
            } else {
                mUnk_61c = func_020412c0();
            }
            mUnk_61e = 0;
            mUnk_6c0 = mHeading;
            mTargetHeight = GetRandomHeight();
            mStep = 1;
            break;
        case 1:
            b->y = NextBobOffset(GetWalkSpeed());
            if (b->y < 0) {
                if (b->y + vfunc_76()->y <= 0) {
                    b->y = 0;
                }
            }
            if (b->y > 0) {
                if (b->y + vfunc_76()->y > mTargetHeight) {
                    b->y = 0;
                }
            }
            if (mUnk_4a0 == 1) {
                func_02041490();
                break;
            }
            if (mUnk_61c == 0 && mUnk_671 == 0) {
                SetState(2);
            }
            if (mUnk_655 == 0) {
                if (mMoveKind != 2 && mMoveKind != 18 && mMoveKind != 19) {
                    d = 45;
                    if (mUnk_61c > d) {
                        mUnk_61e = mUnk_61e + 1;
                        if (mUnk_61e > 20) {
                            if (func_02044ab4(20) == 0) {
                                mUnk_61e = 0;
                                mUnk_6c0 = func_02044aa0(0x3244);
                            }
                        }
                    }
                    c = mHeading;
                    if (mUnk_6c0 != c) {
                        mHeading = func_0204487c(c + func_02044728(c, mUnk_6c0, GetTurnSpeed()));
                        FaceHeading();
                    }
                }
            }
            break;
    }
}
