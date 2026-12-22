#include "main/code_020384c8.h"
#include "main/code_020a5c54.h"
#include "main/code_0203041c.h"
#include "main/code_0203ce74.h"
#include "main/code_02042e7c.h"
#include "main/code_020415d8.h"
#include "main/code_02047210.h"
#include "main/code_02042acc.h"
#include "main/code_020426a4.h"
#include "main/code_02041714.h"
#include "main/code_02041584.h"
#include "main/code_02040018.h"
#include "main/code_02041324.h"
#include "main/code_0203fcf4.h"
#include "main/code_0203fd6c.h"
#include "main/code_0203a618.h"
#include "main/code_02042b8c.h"
#include "main/code_02042d84.h"

#pragma thumb on

// State handler for moving: turns to the target, moves, then picks the next state.
void UnkStruct_020346f0::func_020384c8(Vec3 *b) {
    int l;
    int c;
    int d;
    s32 e;
    s32 f;
    s32 g;
    int i;
    Vec3 q;
    Vec3 w;
    UpdateOvershootTargetAndClearCount();
    switch (mStep) {
        case 0:
            mHeading = func_02044844(GetFacing());
            mUnk_654 = FALSE;
            if (mState != 101) {
                if (mKind == 1) {
                    if (data_020f18c8->vfunc_66()) {
                        Unk0204fe90 *m = (Unk0204fe90 *) mUnk_2f8;
                        if (func_0204fe90(m, vfunc_76(), -32, -32)) {
                            SetState(4);
                            return;
                        }
                    }
                }
                if (mUnk_653 == 0 && mKind != 1) {
                    func_02040518(this);
                }
            }
            if (mState == 11) {
                func_020426a4();
                func_02042e7c();
                func_02042acc();
            }
            mUnk_653 = FALSE;
            mStep = func_02042b5c() ? 2 : 10;
            if (mUnk_654 != 0) {
                mStep = 20;
            }
            if (mMoveKind == 9) {
                if (mUnk_625 != 0) {
                    if (mUnk_4d4 != 0) {
                        if (GetAnimation() == 0) {
                            SetAnimation(6);
                            mStep = 1;
                        }
                    }
                    func_02042e3c(0);
                    func_020421ec();
                    func_020a5d28(data_020f4fb8, 0x205c);
                }
            } else if (mUnk_623 != 0) {
                if (mUnk_4f8 != 0 && GetAnimation() != 13) {
                    SetAnimation(15);
                    mStep = 1;
                } else {
                    SetAnimation(13);
                }
            } else {
                if (mUnk_4d4 != 0 && GetAnimation() != 1) {
                    SetAnimation(6);
                    mStep = 1;
                } else {
                    SetAnimation(1);
                }
            }
            ResetMoveState();
            break;
        case 1:
            if (mUnk_625 == 0) {
                TurnTowardTarget();
            }
            if (func_020020d4(mUnk_2a8, mUnk_38)) {
                if (GetAnimation() == 15) {
                    SetAnimation(13);
                } else if (GetAnimation() == 10) {
                    SetAnimation(5);
                } else if (GetAnimation() != 5) {
                    SetAnimation(1);
                }
                if (mUnk_625 != 0) {
                    mUnk_65d = 1;
                    if (func_02042b5c()) {
                        mHeading = GetTargetHeading();
                        FaceHeading();
                    }
                    mStep = 10;
                } else {
                    mStep = func_02042b5c() ? 2 : 10;
                }
                if (mUnk_654 != 0) {
                    mStep = 20;
                }
            }
            break;
        case 2:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            d = func_02044728(mHeading, mTurnHeading, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d < 0x648) {
                mStep = 10;
            }
            break;
        case 10:
            if (mKind == 0 && mUnk_623 == 0) {

                int m;
                int h;
                int k;
                s32 j;
                m = mHeading;
                q = *vfunc_76();
                j = -6434;
                l = 0;
                k = 0;
                for (; k < 5; k++) {
                    h = func_0204487c(m + j);
                    j += 0xc91;
                    if (h >= 0) {
                        e = data_020df688[(((h << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        e = -data_020df688[(((-h << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    f = q.x + (-e << 1);
                    if (h < 0) {
                        h = -h;
                    }
                    g = data_020df688[((((h << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1)];
                    func_020b1468(&w, f, q.y, q.z + (-g << 1));
                    if (IsBlockedPosition(&w)) {
                        l = 1;
                        break;
                    }
                }
                if (l != 0) {
                    mTurnHeading = GetTargetHeading();
                    d = func_02044728(mHeading, mTurnHeading, 0x3243);
                    if (d < 0) {
                        d = -d;
                    }
                    if (d > 0) {
                        TurnTowardHeading(mTurnHeading);
                        break;
                    }
                }
            }
            mStep = 11;
        case 11:
            if (mKind == 1) {
                s32 x = mUnk_694.x;
                s32 y = mUnk_694.y;
                s32 z = mUnk_694.z;
                mTargetX = x;
                mTargetY = y;
                mTargetZ = z;
            }
            if (mState == 101) {
                i = mUnk_6f8;
            } else if (mRunning != 0) {
                i = GetRunSpeed();
            } else {
                i = GetWalkSpeed();
            }
            if (i > 0) {
                c = AdvanceMove(b, i);
                if (c == 0) {
                    break;
                }
                if (mKind == 0 || mKind == 2) {
                    func_0203d5c4(this);
                }
                switch (mState) {
                    case 50:
                        switch (c) {
                            case 4:
                            case 5:
                                c = 2;
                                break;
                        }
                        break;
                    case 11:
                        d = func_02042b8c();
                        if (mUnk_682 < d) {
                            mUnk_682 = d;
                        }
                        break;
                    case 101:
                        c = 2;
                        break;
                }
                if (mUnk_663 != 0) {
                    mUnk_664 = 1;
                }
                SetState(c);
            } else {
                if (mUnk_663 != 0) {
                    mUnk_664 = 1;
                }
                SetState(2);
            }
            break;
        case 20:
            mTurnHeading = GetTargetHeading();
            TurnTowardHeading(mTurnHeading);
            d = func_02044728(mHeading, mTurnHeading, 0x3243);
            if (d < 0) {
                d = -d;
            }
            if (d == 0) {
                SetState((u16) GetRestState());
            }
            break;
    }
    if (mUnk_666 != 0) {
        if ((mUnk_620 & 0x1f) == 0) {
            func_020425e0();
        }
    }
    if (mUnk_623 == 0) {
        if (mMoveKind != 6 && mMoveKind != 7 && mMoveKind != 8) {
            ApplyFall(b);
        }
    }
}
#pragma thumb off
