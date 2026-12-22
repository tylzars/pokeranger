#include "main/code_0209d900.h"
#include "main/code_0204f568.h"
#include "main/code_02003260.h"
#include "main/code_020201f0.h"
#include "main/code_02020294.h"
#include "main/code_02007bc4.h"
#include "main/code_02017b34.h"
#include "main/code_02020000.h"
#include "main/code_0204f000.h"
#include "main/code_02050000.h"
#include "main/code_020a5000.h"
#include "main/code_0204e000.h"
#include "main/code_020346f0.h"
#include "main/code_020519cc.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_0205b6a0.h"
#include "main/code_0205a898.h"
#include "main/code_02001afc.h"
#include "main/code_020a410c.h"
#include "main/code_020a5584.h"

#pragma thumb on

s32 func_0209d900(UnkStruct_020a2fb4 *a) {
    s32 v = a->mUnk_34[a->mUnk_28--];
    Unk02040018E *r = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8;
    switch (v) {
        case 0:
            func_0204f90c((Map *) r, a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 1:
            func_0204f8cc(r, a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 2: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->func_v18(x);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 3: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->func_v16(x) : 0;
            if (y < 0) {
                y = -y;
            }
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->func_v18(y);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 4: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->func_v16(x) : 0;
            if (y < 0) {
                y = -y;
            }
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->func_v18(y);
            }
            s32 z = -(r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->func_v16(x) : 0);
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->func_v17(x, z);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 5: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 z = -(r->mUnk_1ae0 != 0 ? r->mUnk_1ae0->func_v16(x) : 0);
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->func_v17(x, z);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 24: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->func_v17(y, (x << 9) / 60);
            }
            break;
        }
        case 6: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            r->mUnk_1a1c = 2;
            r->mUnk_1a20 = x;
            func_0202017c(data_020f18c8, a->mUnk_160, x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 7: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            r->mUnk_1a1c = 1;
            r->mUnk_1a20 = x;
            func_02020150(data_020f18c8, a->mUnk_160, x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 8:
            r->mUnk_1a1c = 1;
            r->mUnk_1a20 = 30;
            func_02020130(data_020f18c8, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 9: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = x != 0 ? 1 : 0;
            if (r->mUnk_1ae0 != 0) {
                r->mUnk_1ae0->func_v6(y);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 10: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 j = a->mUnk_28--;
            s32 f = x != 0 ? 1 : 0;
            func_02050318(r, a->mUnk_34[j], f);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 11:
            a->mUnk_34[++a->mUnk_28] = func_020502bc(r, a->mUnk_34[a->mUnk_28--]);
            break;
        case 12: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_18(a->mUnk_160, a->mUnk_34[a->mUnk_28--], x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 13:
            if (data_020f18c8->vfunc_63(a->mUnk_160) != 0) {
                a->mUnk_34[++a->mUnk_28] = 0;
                return 3;
            }
            return 1;
        case 14:
            a->mUnk_34[++a->mUnk_28] = data_020f18c8->vfunc_63(a->mUnk_160);
            break;
        case 15: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            func_0204fb34((Map *) r, x != 0 ? 1 : 0, 0, 0xffff);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 16: {
            u8 x = r->mUnk_1a2d;
            a->mUnk_34[++a->mUnk_28] = x;
            break;
        }
        case 17:
            a->mUnk_34[++a->mUnk_28] = func_0204f810(r, a->mUnk_34[a->mUnk_28--]);
            break;
        case 18: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            s32 k = a->mUnk_28--;
            s32 f = x != 0 ? 1 : 0;
            data_020f18c8->vfunc_16(a->mUnk_160, a->mUnk_34[k], y, f);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 19: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            func_020a54ec(a->mUnk_160, a->mUnk_34[a->mUnk_28--], x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 20: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            Unk02003260A *o = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0) {
                data_020f18c8->vfunc_15(a->mUnk_160, y, o, x != 0 ? 1 : 0, 0);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 21: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            switch (a->mUnk_34[a->mUnk_28--]) {
                case 0:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->func_v29(x);
                    }
                    break;
                case 1:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->func_v31(x);
                    }
                    break;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 22: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            switch (a->mUnk_34[a->mUnk_28--]) {
                case 0:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->func_v30(x);
                    }
                    break;
                case 1:
                    if (r->mUnk_1ae0 != 0) {
                        r->mUnk_1ae0->func_v32(x);
                    }
                    break;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 23: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_13(a->mUnk_160, a->mUnk_34[a->mUnk_28--], x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 25: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            if (y == 1) {
                func_0204f930(r, 1, x);
                r->mUnk_1a1c = 2;
                r->mUnk_1a20 = x;
                func_020201f0(data_020f18c8, x);
            } else {
                func_0204f930(r, 0, x);
                r->mUnk_1a1c = 1;
                r->mUnk_1a20 = x;
                func_02020294(data_020f18c8, x);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
    }
    return 3;
}

#pragma thumb off
