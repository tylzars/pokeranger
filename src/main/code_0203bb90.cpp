#include "main/code_0203bb90.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0203f704.h"
#include "main/code_0203fcf4.h"
#include "main/code_02047210.h"

#pragma thumb on

u16 Pokemon::PickKind2IdleState() {
    u32 chance = GetIdleActionChance();
    u32 noActionTimer = mNoActionTimer;
    if (mState == 0) {
        chance = 100;
        noActionTimer = 0;
    } else if (mUnk_00->vfunc_42() == 0) {
        chance = 0;
    }
    switch (GetIdleAction()) {
        case 26:
            if (IsFullyInView(this) != 0) {
                if (MapRandomBelow(100) < chance) {
                    if (mRestOverrideState == 0) {
                        mRestOverrideState = 1;
                        mStateValue = GetIdleActionValue();
                        return GetRestState();
                    }
                    mRestOverrideState = 0;
                }
            }
            break;
        case 27:
            if (IsFullyInView(this) != 0) {
                if (MapRandomBelow(100) < chance) {
                    mRunning = TRUE;
                }
            }
            break;
    }
    if (noActionTimer == 0) {
        if (GetIdleAction() == 8) {
            if (IsFullyInView(this) != 0 && MapRandomBelow(100) < chance) {
                mUnk_680 = 1;
            } else {
                mUnk_680 = 2;
            }
        }
        if (chance > MapRandomBelow(100)) {
            if (GetIdleAction() == 22) {
                return 11;
            }
            if (func_020043d8() != 0) {
                switch (GetIdleAction()) {
                    case 1:
                        if (IsFullyInView(this) != 0) {
                            mRepeatsEffect = 1;
                            return 8;
                        }
                        break;
                    case 2:
                        if (IsFullyInView(this) != 0 && IsHeadingOutOfView(this) == 0) {
                            mRepeatsEffect = 1;
                            return 8;
                        }
                        break;
                    case 3:
                        if (IsFullyInView(this) != 0 && IsHeadingOutOfView(this) == 0) {
                            mRepeatsEffect = 1;
                            return 8;
                        }
                        return 10;
                    case 7:
                        if (IsFullyInView(this) != 0) {
                            return 12;
                        }
                        break;
                    case 23:
                        if (IsFullyInView(this) != 0) {
                            return 13;
                        }
                        break;
                    case 11:
                        if (IsFullyInView(this) != 0) {
                            return 32;
                        }
                        break;
                    case 6:
                        return 51;
                    case 15:
                        if (mHiddenInObject == 0 && IsFullyInView(this) != 0) {
                            return 52;
                        }
                        break;
                    case 16:
                        if (IsFullyInView(this) != 0) {
                            return 53;
                        }
                        break;
                    case 17:
                        if (IsFullyInView(this) != 0) {
                            return 54;
                        }
                        break;
                    case 14:
                        return PickOtherAsTarget();
                    case 18:
                        if (IsFullyInView(this) != 0) {
                            return 34;
                        }
                        break;
                    case 12:
                        if (IsFullyInView(this) != 0) {
                            return 37;
                        }
                        break;
                    case 13:
                        if (IsFullyInView(this) != 0) {
                            return 38;
                        }
                        break;
                    case 5:
                        if (IsFullyInView(this) != 0) {
                            return 19;
                        }
                        break;
                    case 21:
                        if (IsFullyInView(this) != 0) {
                            return 87;
                        }
                        break;
                    case 9:
                        if (*(u16 *) &mUnk_680 == 0 && IsFullyInView(this) != 0) {
                            return 35;
                        }
                        break;
                    case 20:
                        if (IsFullyInView(this) != 0) {
                            return 39;
                        }
                        break;
                    case 24:
                        if (IsFullyInView(this) != 0) {
                            return 43;
                        }
                        break;
                    case 25:
                        if (IsFullyInView(this) != 0) {
                            s32 d = mHeading;
                            Vec3 *e = vfunc_08();
                            s32 h = e->x;
                            s32 i = e->y;
                            s32 j = e->z;
                            s32 f = GetIdleActionValue() << 9;
                            s32 g;
                            if (d >= 0) {
                                g = gSinCosTable[(((d << 16) / 0x6488 & 0xffff) >> 4) << 1];
                            } else {
                                g = -gSinCosTable[(((-d << 16) / 0x6488 & 0xffff) >> 4) << 1];
                            }
                            h += -(f * g) >> 12;
                            if (d < 0) {
                                d = -d;
                            }
                            f *= gSinCosTable[((((d << 16) / 0x6488 & 0xffff) >> 4) << 1) + 1];
                            j += -f >> 12;
                            mTarget.x = h;
                            mTarget.y = i;
                            mTarget.z = j;
                            return 14;
                        }
                        break;
                    case 28:
                        if (IsFullyInView(this) != 0) {
                            return 105;
                        }
                        break;
                    case 29:
                        if (mFlying == 0 && IsFullyInView(this) != 0) {
                            return 88;
                        }
                        break;
                }
            }
        }
    }
    return 0;
}
