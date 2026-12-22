#include "main/code_02041584.h"
#include "main/code_020319dc.h"
#include "main/code_0203041c.h"
#include "main/code_0203fd6c.h"
#include "main/code_020414fc.h"
#include "main/code_02041724.h"
#include "main/code_02043d44.h"
#include "main/code_02044934.h"
#include "main/code_020446f0.h"
#include "main/code_02040018.h"
#include "main/code_0203a618.h"

#pragma thumb on

void UnkStruct_020346f0::func_020319dc(Vec3 *b) {
    s32 c;
    s32 e;
    Vec3 d;
    Vec3 f;
    Vec3 g;
    Vec3 h;
    int i = 0;
    int m;
    int n;
    int p;
    Vec3 *q;
    switch (mStep) {
        case 0:
            func_02042794();
            if (mUnk_4a0 == 0) {

                s16 *t = data_020df688;
                for (; i < 4; i++) {
                    switch (i) {
                        case 0:
                            m = func_02041540();
                            c = func_0204487c(m + 0x3244 + func_02044aa0(0xc91));
                            break;
                        case 1:
                            c = func_0204487c(func_02041540() + 0x4b66);
                            break;
                        case 2:
                            c = func_0204487c(func_02041540() + 0x1922);
                            break;
                        case 3:
                            m = func_02041540();
                            c = func_0204487c(m + 0x3244 + func_02044aa0(0x1922));
                            break;
                    }
                    f = *func_02044934();
                    n = (func_02043d84() >> 9) * 2;
                    if (c >= 0) {
                        p = t[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        p = -t[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    f.x = f.x - ((n * p) >> 3);
                    m = c;
                    if (m < 0) {
                        m = -m;
                    }
                    f.z = f.z - ((n * t[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1]) >> 3);
                    mTargetX = f.x;
                    mTargetY = f.y;
                    mTargetZ = f.z;
                    if (func_02040e78(&f) != 0) {
                        continue;
                    }
                    if (mUnk_66b != 0) {
                        break;
                    }
                    g = f;
                    if (func_02041110(&g) != 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    SetState(26);
                    return;
                }
            } else {
                if (func_02040868(this, &d, &c, &e) != 0) {
                    mTargetX = d.x;
                    mTargetY = d.y;
                    mTargetZ = d.z;
                    m = func_020414fc();
                    c = func_0204487c(m + 0x3244 + func_02044aa0(0xc91));
                    q = (Vec3 *) &mTargetX;
                    f = *q;
                    n = (func_02043d44() >> 9) * 2 / 8;
                    if (c >= 0) {
                        p = data_020df688[(((c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    } else {
                        p = -data_020df688[(((-c << 16) / 0x6488 & 0xffff) >> 4) * 2];
                    }
                    f.x = f.x - n * p;
                    m = c;
                    if (m < 0) {
                        m = -m;
                    }
                    f.z = f.z - n * data_020df688[(((m << 16) / 0x6488 & 0xffff) >> 4) * 2 + 1];
                    mTargetX = f.x;
                    mTargetY = f.y;
                    mTargetZ = f.z;
                } else {
                    SetState(2);
                    return;
                }
            }
            func_02041584();
            mUnk_6c0 = func_020414fc();
            mUnk_2b6 = 2;
            mRunning = 1;
            ResetMoveState();
            if (mMoveKind == 4) {
                mStep = 10;
            } else {
                mUnk_2b6 = 2;
                mStep = 1;
            }
            break;
        case 1:
            if (mUnk_674 != 0) {
                func_02041424(mUnk_6c0);
            } else {
                mHeading = mUnk_6c0;
                FaceHeading();
            }
            m = func_02044728(mHeading, mUnk_6c0, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                mUnk_61c = 60;
                mStep = 2;
            }
            break;
        case 2:
            if (mUnk_4a0 == 0 && mUnk_66b == 0) {
                h = *vfunc_76();
                if (func_02041110(&h) == 0) {
                    i = 1;
                }
            }
            if (AdvanceMove(b, GetRunSpeed()) != 0 || i != 0) {
                mUnk_6c0 = func_0204487c(mUnk_6c0 + 0x3244);
                mStep = 3;
            } else if (mUnk_61c == 0) {
                if (mUnk_623 != 0 || vfunc_76()->y == 0) {
                    mUnk_6c0 = func_0204487c(mUnk_6c0 + 0x3244);
                    mStep = 3;
                }
            }
            break;
        case 3:
            if (mUnk_674 != 0) {
                func_02041424(mUnk_6c0);
            } else {
                mHeading = mUnk_6c0;
                FaceHeading();
            }
            m = func_02044728(mHeading, mUnk_6c0, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                mUnk_674 = 60;
                SetState(2);
            }
            break;
        case 10:
            c = func_0204487c(mUnk_6c0 + 0x3244);
            func_02041424(c);
            m = func_02044728(mHeading, c, 0x3243);
            if (m < 0) {
                m = -m;
            }
            if (m < 0x648) {
                mHeading = func_020414fc();
                SetAnimation(5);
                mStep = 11;
            }
            break;
        case 11:
            AdvanceMove(b, GetRunSpeed());
            if (func_020020d4(mUnk_2a8, mUnk_38) != 0) {
                c = func_0204487c(mHeading + 0x3244);
                mHeading = c;
                SetState(2);
            }
            break;
    }
    if (mUnk_666 != 0 && (mUnk_620 & 0x1f) == 0 && mUnk_65d == 0) {
        func_020425e0();
    }
}
