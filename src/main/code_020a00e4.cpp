#include "main/code_020a00e4.h"
#include "types.h"
#include "main/code_0209b0fc.h"
#include "main/code_0209cb24.h"
#include "main/code_0209cfd4.h"
#include "main/code_02003260.h"
#include "main/code_02002e90.h"
#include "main/code_02002e00.h"
#include "main/code_020194b0.h"
#include "main/code_0201950c.h"
#include "main/code_02015cb4.h"
#include "main/code_02017b34.h"
#include "main/code_0206fd84.h"
#include "main/code_020b2bd4.h"
#include "main/code_020346f0.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_02007bc4.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"

#pragma thumb on

s32 ScriptThread::func_020a0a58(s32) {
    s32 x = mUnk_34[mStackTop--];
    mUnk_34[++mStackTop] = GetScriptParam(mScriptMgr, x);
    return 3;
}

s32 ScriptThread::func_020a0a30(s32) {
    ((ModeMgr *) data_020f18c8)->func_0201e834(0);
    data_020f18c8->vfunc_49(1);
    return 3;
}

s32 ScriptThread::func_020a09ec(s32) {
    data_020f18c8->vfunc_49(0);
    ((ModeMgr *) data_020f18c8)->func_0201e834(1);
    data_020f18c8->vfunc_105(0);
    func_020a5320(mPartyIndex, 1);
    return 3;
}

s32 ScriptThread::func_020a096c(s32) {
    s32 r4 = mUnk_34[mStackTop--];
    s32 r6 = mUnk_34[mStackTop--];
    mUnk_34[++mStackTop] =
        func_0209b00c(data_020f475c, r6, r4,
                      func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8->mUnk_08, mUnk_34[74]);
    return 3;
}

s32 ScriptThread::func_020a08c4(s32) {
    s32 r4 = mUnk_34[mStackTop--];
    s32 r6 = mUnk_34[mStackTop--];
    Vec3 v = GetMapPointPosition(data_020f475c, mUnk_34[mStackTop--]);
    mUnk_34[++mStackTop] =
        func_0209af74(data_020f475c, v, r6, r4,
                      func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8->mUnk_08, mUnk_34[74]);
    return 3;
}

s32 ScriptThread::func_020a0808(s32) {
    s32 r4 = mUnk_34[mStackTop--];
    s32 r7 = mUnk_34[mStackTop--];
    Unk02003260A *p = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
    if (p != 0) {
        Vec3 v = *p->vfunc_130();
        if (p->mUnk_2f8 != 0) {
            mUnk_34[++mStackTop] = func_0209af74(data_020f475c, v, r7, r4, p->mUnk_2f8->mUnk_08, mUnk_34[74]);
        } else {
            mUnk_34[++mStackTop] = 0;
        }
    } else {
        mUnk_34[++mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::func_020a077c(s32) {
    Vec3 t = GetMapPointPosition(data_020f475c, mUnk_34[mStackTop--]);
    Vec3 u = func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8->mUnk_19ec;
    mUnk_34[++mStackTop] = (t.x - u.x) >> 9;
    return 3;
}

s32 ScriptThread::func_020a06f0(s32) {
    Vec3 t = GetMapPointPosition(data_020f475c, mUnk_34[mStackTop--]);
    Vec3 u = func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8->mUnk_19ec;
    mUnk_34[++mStackTop] = (t.y - u.y) >> 9;
    return 3;
}

s32 ScriptThread::func_020a06c0(s32) {
    func_0201665c(&data_020f18ac->mUnk_60dc[mPartyIndex]);
    return 3;
}

s32 ScriptThread::func_020a0594(s32) {
    s32 x = mUnk_34[mStackTop--];
    s32 v = 0;
    switch (x) {
        case 0:
            break;
        case 1:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex])->mUnk_9e4;
            break;
        case 2:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex])->mUnk_9ec;
            break;
        case 3: {
            Unk020194b0 *e = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            v = e->mUnk_9ec - e->mUnk_9e4;
            break;
        }
        case 4:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex])->mUnk_9e2;
            break;
        case 5:
            v = (data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex])->mUnk_9ea;
            break;
        case 6: {
            Unk020194b0 *e = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            v = e->mUnk_9ea - e->mUnk_9e2;
            break;
        }
    }
    mUnk_34[++mStackTop] = v;
    return 3;
}

s32 ScriptThread::func_020a0454(s32) {
    s32 r0 = mUnk_34[mStackTop--];
    s32 r1 = mUnk_34[mStackTop--];
    switch (r0) {
        case 0:
        case 2:
        case 3:
        case 5:
            break;
        case 1: {
            if (r1 == -1) {
                Unk020f18ac *g = data_020f18ac;
                Unk020194b0 *e = g->mUnk_56ec + g->mUnk_56e6[mPartyIndex];
                func_02019920(e, e->mUnk_9ec);
            } else {
                Unk020f18ac *g = data_020f18ac;
                func_02019920(g->mUnk_56ec + g->mUnk_56e6[mPartyIndex], r1);
            }
            Unk020f18ac *g = data_020f18ac;
            func_02070884(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[mPartyIndex])->mUnk_9e4);
            g = data_020f18ac;
            func_02070878(data_020f4724, (g->mUnk_56ec + g->mUnk_56e6[mPartyIndex])->mUnk_9ec);
            break;
        }
        case 4: {
            if (r1 == -1) {
                Unk020f18ac *g = data_020f18ac;
                Unk020194b0 *e = g->mUnk_56ec + g->mUnk_56e6[mPartyIndex];
                func_02019940(e, e->mUnk_9ea);
            } else {
                Unk020f18ac *g = data_020f18ac;
                func_02019940(g->mUnk_56ec + g->mUnk_56e6[mPartyIndex], r1);
            }
            break;
        }
    }
    return 3;
}

s32 ScriptThread::func_020a03dc(s32) {
    s32 r4 = mUnk_34[mStackTop--];
    Unk02003260A *p = func_02003758(data_020f1884, r4);
    if (p != 0) {
        if (r4 < 0x5000) {
            s32 v = p->mUnk_478;
            mUnk_34[++mStackTop] = v;
        } else {
            mUnk_34[++mStackTop] = func_02003810(data_020f1884, p);
        }
    } else {
        mUnk_34[++mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::func_020a03a4(s32) {
    s32 r4 = mUnk_34[mStackTop--];
    Unk02003260A *p = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
    if (p != 0) {
        p->mUnk_478 = r4;
    }
    return 3;
}

s32 ScriptThread::func_020a0374(s32) {
    s32 x = mUnk_34[mStackTop--];
    mUnk_34[++mStackTop] = func_020b2bd4(&data_020f44bc->mUnk_04, x);
    return 3;
}

s32 ScriptThread::func_020a02e8(s32) {
    s64 r6 = mUnk_34[mStackTop--];
    s32 r2 = mUnk_34[mStackTop--];
    s32 c = mUnk_34[mStackTop--];
    Vec3 t = GetMapPointPosition(data_020f475c, r2);
    s32 r4 = func_0200305c(data_020f1884, c, &t);
    Unk02003260A *p = func_02003758(data_020f1884, r4);
    if (p != 0) {
        p->mUnk_478 = r6;
        func_02002e00(data_020f1884, p);
    }
    mUnk_34[++mStackTop] = r4;
    return 3;
}

s32 ScriptThread::func_020a02a0(s32) {
    Unk020f18ac *g = data_020f18ac;
    mUnk_34[++mStackTop] = func_020194f4(g->mUnk_56ec + g->mUnk_56e6[mPartyIndex]);
    return 3;
}

s32 ScriptThread::func_020a0238(s32) {
    Unk02003260A *v = IsCharacterHandleValid(&mOwner) ? mOwner.mUnk_00 : 0;
    if (v != 0) {
        Unk02003260A *w = IsCharacterHandleValid(&mOwner) ? mOwner.mUnk_00 : 0;
        mUnk_34[++mStackTop] = func_02003810(data_020f1884, w);
    } else {
        mUnk_34[++mStackTop] = -1;
    }
    return 3;
}

s32 ScriptThread::func_020a01d8(s32) {
    s32 x = mUnk_34[mStackTop--];
    Unk02003260A *p = x < 0x5000 ? 0 : func_02003758(data_020f1884, x);
    if (p != 0) {
        mUnk_34[++mStackTop] = func_02003810(data_020f1884, p);
    } else {
        mUnk_34[++mStackTop] = -1;
    }
    return 3;
}

s32 ScriptThread::func_020a00e4(s32) {
    s32 r4 = mUnk_34[mStackTop--];
    s32 r2 = mUnk_34[mStackTop--];
    s32 v1 = mUnk_34[mStackTop--];
    s32 x;
    s32 y;
    s32 z;
    switch (v1) {
        case 1: {
            Unk02003260A *p = func_02003758(data_020f1884, r2);
            if (p != 0) {
                Vec3 *v = p->vfunc_130();
                x = v->x;
                y = v->y;
                z = v->z;
            } else {
                mUnk_34[++mStackTop] = 0;
                return 3;
            }
            break;
        }
        case 3: {
            Vec3 t;
            t = GetMapPointPosition(data_020f475c, r2);
            x = t.x;
            y = t.y;
            z = t.z;
            break;
        }
        default:
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            return 3;
    }
    if (r4 == 100) {
        mUnk_34[++mStackTop] = x >> 9;
    } else if (r4 == 101) {
        mUnk_34[++mStackTop] = z >> 9;
    } else if (r4 == 102) {
        mUnk_34[++mStackTop] = y >> 9;
    } else {
        mUnk_34[++mStackTop] = 0;
    }
    return 3;
}

#pragma thumb off
