#include "main/code_0209cb24.h"
#include "main/code_0201dba4.h"
#include "main/code_02017b34.h"
#include "main/code_0209b054.h"
#include "main/code_02002e90.h"
#include "main/code_02003260.h"
#include "main/code_02002e00.h"
#include "main/code_020346f0.h"
#include "main/code_020147d4.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"

#pragma thumb on

void func_0209cf58(s32 a, s32 b, s32 c) {
    data_020f18c8->mUnk_08.func_0201e754();
    data_020f18c8->mUnk_08.func_0201e590(3);
    data_020f18c8->mUnk_08.func_0201e590(2);
    data_020f18c8->mUnk_08.func_0201e584(6);
    func_0204f5b4((Map *) func_02017b74(&data_020f18ac->mUnk_60dc[a], 0)->mUnk_2f8);
    data_020f18c8->vfunc_83(b, c);
}

s32 ScriptThread::func_0209ced4(s32) {
    s32 r0 = mUnk_34[mStackTop--];
    s32 r2 = mUnk_34[mStackTop--];
    s32 r6 = mUnk_34[mStackTop--];
    s32 r4;
    if (r0 == 4) {
        Vec3 t = GetMapPointPosition(data_020f475c, r2);
        r4 = func_02002e90(data_020f1884, r6, &t);
        CharacterMgr *p = data_020f1884;
        func_02002e00(p, func_02003758(p, r4));
    }
    mUnk_34[++mStackTop] = r4;
    return 3;
}

s32 ScriptThread::func_0209cb24(s32) {
    s32 r5 = mUnk_34[mStackTop--];
    s32 v = data_020f18c8->vfunc_87();
    switch (r5) {
        case 0: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_84(x, 0);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 1: {
            s32 x = mUnk_34[mStackTop--];
            if (x != -1) {
                v = x;
            }
            func_0209cf58(mPartyIndex, v, 0);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 2: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_85(x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 3: {
            s32 x = mUnk_34[mStackTop--];
            mMapFgm.func_v2(x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 4: {
            s32 x = mUnk_34[mStackTop--];
            mMapFgm.func_v4(x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 5: {
            s32 x = mUnk_34[mStackTop--];
            if (x == 0x270f) {
                x = 0x11000;
            }
            data_020f18c8->vfunc_82(x, 0);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 6:
            data_020f18c8->vfunc_82(0xffff0000, 0);
            mUnk_34[++mStackTop] = 0;
            break;
        case 10: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_82(0xffff0000, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 7: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_84(x, y);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 8: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            func_0209cf58(mPartyIndex, x, y);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 9: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            if (x == -1) {
                func_0209cf58(mPartyIndex, v, y);
            } else {
                data_020f18c8->vfunc_84(x, y);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 11:
            data_020f18c8->mUnk_08.func_0201e6e4();
            mUnk_34[++mStackTop] = 0;
            break;
        case 12: {
            s32 x = mUnk_34[mStackTop--];
            if (x > 100) {
                x = 100;
            }
            if (x < 0) {
                x = 0;
            }
            Unk02040018E *q = func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8;
            func_020503b4((Map *) q, x != 100 ? x * 40 : 0x1000);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 13: {
            s32 x = mUnk_34[mStackTop--];
            Unk02040018E *q = func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8;
            if (q->mUnk_1ae0 != 0) {
                q->mUnk_1ae0->func_0205da78(x);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 14: {
            s32 x = mUnk_34[mStackTop--];
            Unk02040018E *q = func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8;
            s32 y = mUnk_34[mStackTop--];
            if (q->mUnk_1ae0 != 0) {
                q->mUnk_1ae0->func_0205da40(x, y);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
    }
    return 3;
}

#pragma thumb off
