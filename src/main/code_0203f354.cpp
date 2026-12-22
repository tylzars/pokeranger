#include "main/code_0203f354.h"
#include "main/code_0203f838.h"
#include "main/code_0202cb30.h"
#include "main/code_02040018.h"
#include "main/code_02042d84.h"
#include "main/code_02044ab4.h"
#include "main/code_0203e94c.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203fcf4.h"

#pragma thumb on

int UnkStruct_020346f0::TryPickRandomTarget() {
    Vec3 targetPos;
    if (mState != 0x32) {
        PickOffViewPoint(&targetPos, this);
        mTargetX = targetPos.x;
        mTargetY = targetPos.y;
        mTargetZ = targetPos.z;
        mUnk_653 = TRUE;
        mRunning = TRUE;
        return 0x32;
    }
    return 0;
}

// Enters a state picked by group number and record action; TRUE when handled.
int UnkStruct_020346f0::func_0203f354() {
    s32 r5 = 0;
    u32 r6 = func_02042d08();
    switch (vfunc_4()) {
        case 8:
            if (mUnk_63d != 0 || mState == 0x5c) {
                func_0202cd68(this, 6);
                r5 = 0x5f;
            }
            break;
        case 0xdb:
            if (mUnk_623 == 0) {
                mUnk_623 = 1;
                r5 = 0x58;
            }
            break;
        case 0x88:
            mUnk_6f3 = r5;
            mUnk_6f0 = func_02044ab4(0xb4) + 0xe10;
            mUnk_704 = (mUnk_706 = r5);
            func_0202cd68(this, 0x89);
            r5 = 0x60;
            break;
        case 0x89:
            if (mUnk_63d != 0 || mState == 0x5c) {
                mUnk_6f3 = 0;
                mUnk_6f0 = func_02044ab4(300) + 0x2d0;
                mUnk_704 = (mUnk_706 = 0);
                func_0202cd68(this, 0x88);
            }
            break;
        case 0xe4:
            if (mState != 0x5c) {
                return 1;
            }
            break;
    }
    if (r5 == 0) {
        switch (r6) {
            case 0x40:
                mRestOverrideState = 1;
                mUnk_710 = func_02042ce8();
                r5 = (u16) GetRestState();
                break;
            case 0x28:
                r5 = TryPickRandomTarget();
                break;
            case 0x20:
                mRepeatsEffect = 1;
                r5 = func_0203fc18();
                break;
            case 0x24:
                r5 = func_0203fc18();
                if (r5 == 8) {
                    r5 = 12;
                }
                break;
            case 0x38:
                if (mUnk_632 == 0 && mState != 0x34) {
                    r5 = 0x34;
                }
                break;
            case 0x2a:
                mUnk_666 = 1;
                mUnk_667 = 0;
                mUnk_710 = func_02042ce8();
                r5 = 0x54;
                break;
            case 0x2b:
                mUnk_666 = 0;
                mUnk_667 = 0;
                mUnk_710 = func_02042ce8();
                r5 = 0x54;
                break;
            case 0x39:
                r5 = 0x20;
                break;
            case 0x3a:
                r5 = 0x57;
                break;
            case 0x3b:
                r5 = 0x36;
                break;
            case 0x3c:
                r5 = 0x2b;
                break;
            case 0x3d:
                if (mState != 0x25) {
                    r5 = 0x25;
                }
                break;
            case 0x3f:
                if (mState != 0xe) {
                    r5 = mHeading;
                    Vec3 *p = vfunc_76();
                    s32 x = p->x;
                    s32 y = p->y;
                    s32 z = p->z;
                    s32 m = GetIdleActionValue() << 9;
                    s32 t;
                    s32 u;
                    if (r5 >= 0) {
                        t = ((r5 << 16) / 0x6488) & 0xffff;
                        u = data_020df688[(t >> 4) * 2];
                    } else {
                        t = ((-r5 << 16) / 0x6488) & 0xffff;
                        u = -data_020df688[(t >> 4) * 2];
                    }
                    x += -(m * u) >> 12;
                    if (r5 < 0) {
                        r5 = -r5;
                    }
                    t = ((r5 << 16) / 0x6488) & 0xffff;
                    m *= data_020df688[(t >> 4) * 2 + 1];
                    z += -m >> 12;
                    mTargetX = x;
                    mTargetY = y;
                    mTargetZ = z;
                    r5 = 0xe;
                }
                break;
        }
    }
    if (r5 == 0 && vfunc_4() == 0xce && mUnk_2f8->mUnk_374.mUnk_45 == 0) {
        func_0202cd68(this, 0xcf);
        mUnk_6f0 = 0x30c;
        r5 = 0x2f;
    }
    if (r5 != 0) {
        mUnk_640 = 0;
        func_0203e94c();
        mUnk_2b6 = 1;
        if (r5 != 0x32) {
            mUnk_653 = FALSE;
        }
        SetState(r5);
        return 1;
    }
    return 0;
}
