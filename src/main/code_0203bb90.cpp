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
    } else if (mUnk_00->IsCaptureActive() == 0) {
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
                mActionEffectTimer = 1;
            } else {
                mActionEffectTimer = 2;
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
                            mRepeatsEffect = TRUE;
                            return 8;
                        }
                        break;
                    case 2:
                        if (IsFullyInView(this) != 0 && IsHeadingOutOfView(this) == 0) {
                            mRepeatsEffect = TRUE;
                            return 8;
                        }
                        break;
                    case 3:
                        if (IsFullyInView(this) != 0 && IsHeadingOutOfView(this) == 0) {
                            mRepeatsEffect = TRUE;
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
                        if (*(u16 *) &mActionEffectTimer == 0 && IsFullyInView(this) != 0) {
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
                            s32 heading = mHeading;
                            Vec3 *position = vfunc_08();
                            s32 pointX = position->x;
                            s32 pointY = position->y;
                            s32 pointZ = position->z;
                            s32 reach = GetIdleActionValue() << 9;
                            s32 sine;
                            if (heading >= 0) {
                                sine = gSinCosTable[(((heading << 16) / 0x6488 & 0xffff) >> 4) << 1];
                            } else {
                                sine = -gSinCosTable[(((-heading << 16) / 0x6488 & 0xffff) >> 4) << 1];
                            }
                            pointX += -(reach * sine) >> 12;
                            if (heading < 0) {
                                heading = -heading;
                            }
                            reach *= gSinCosTable[((((heading << 16) / 0x6488 & 0xffff) >> 4) << 1) + 1];
                            pointZ += -reach >> 12;
                            mTarget.x = pointX;
                            mTarget.y = pointY;
                            mTarget.z = pointZ;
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
