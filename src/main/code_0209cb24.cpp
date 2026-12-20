#include "main/code_0209cb24.h"
#include "main/code_0201dba4.h"
#include "main/code_02017b34.h"
#include "main/code_0204fef8.h"
#include "main/code_0204f568.h"
#include "main/code_0209b054.h"
#include "main/code_02002e90.h"
#include "main/code_02003260.h"
#include "main/code_02002e00.h"
#include "main/code_020346f0.h"
#include "main/code_020147d4.h"
#include "main/code_0204efa8.h"
#include "main/code_02092d04.h"
#include "main/code_0209b1a4.h"
#include "main/code_0209af3c.h"
#include "main/code_02007bc4.h"
#include "main/code_0205d2e4.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"

#pragma thumb on

s32 func_0209cb24(UnkStruct_020a2fb4 *a) {
    s32 r5 = a->mUnk_34[a->mUnk_28--];
    s32 v = data_020f18c8->vfunc_87();
    switch (r5) {
        case 0: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_84(x, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 1: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (x != -1) {
                v = x;
            }
            func_0209cf58(a->mUnk_160, v, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 2: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_85(x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 3: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            a->mUnk_170.vfunc_2(x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 4: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            a->mUnk_170.vfunc_4(x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 5: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (x == 0x270f) {
                x = 0x11000;
            }
            data_020f18c8->vfunc_82(x, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 6:
            data_020f18c8->vfunc_82(0xffff0000, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 10: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_82(0xffff0000, x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 7: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_84(x, y);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 8: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            func_0209cf58(a->mUnk_160, x, y);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 9: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            if (x == -1) {
                func_0209cf58(a->mUnk_160, v, y);
            } else {
                data_020f18c8->vfunc_84(x, y);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 11:
            func_0201e6e4(&data_020f18c8->mUnk_08);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 12: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (x > 100) {
                x = 100;
            }
            if (x < 0) {
                x = 0;
            }
            Unk02040018E *q = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8;
            func_020503b4((UnkStruct_020519cc *) q, x != 100 ? x * 40 : 0x1000);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 13: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            Unk02040018E *q = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8;
            if (q->mUnk_1ae0 != 0) {
                q->mUnk_1ae0->func_0205da78(x);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 14: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            Unk02040018E *q = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8;
            s32 y = a->mUnk_34[a->mUnk_28--];
            if (q->mUnk_1ae0 != 0) {
                q->mUnk_1ae0->func_0205da40(x, y);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
    }
    return 3;
}

s32 func_0209ced4(UnkStruct_020a2fb4 *a) {
    s32 r0 = a->mUnk_34[a->mUnk_28--];
    s32 r2 = a->mUnk_34[a->mUnk_28--];
    s32 r6 = a->mUnk_34[a->mUnk_28--];
    s32 r4;
    if (r0 == 4) {
        Vec3 t = func_0209b054(data_020f475c, r2);
        r4 = func_02002e90(data_020f1884, r6, &t);
        UnkStruct_02003b30 *p = data_020f1884;
        func_02002e00(p, func_02003758(p, r4));
    }
    a->mUnk_34[++a->mUnk_28] = r4;
    return 3;
}

void func_0209cf58(s32 a, s32 b, s32 c) {
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e590(&data_020f18c8->mUnk_08, 3);
    func_0201e590(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 6);
    func_0204f5b4((UnkStruct_020519cc *) func_02017b74(&data_020f18ac->mUnk_60dc[a], 0)->mUnk_2f8);
    data_020f18c8->vfunc_83(b, c);
}

#pragma thumb off
