#include "main/code_0209f1a8.h"
#include "main/code_02003260.h"
#include "main/code_02002708.h"
#include "main/code_02002770.h"
#include "main/code_02098a3c.h"
#include "types.h"
#include "main/code_020346f0.h"
#include "main/code_02002e6c.h"
#include "main/code_02047210.h"
#include "main/code_02007bc4.h"
#include "main/code_02097e70.h"
#include "main/code_0209abc0.h"

#pragma thumb on

s32 ScriptThread::func_0209f828(s32) {
    s32 r5 = mUnk_34[mStackTop--];
    Unk02003260A *p = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
    Unk02003260A *q = func_02003758(data_020f1884, r5);
    if (p != 0 && q != 0) {
        p->vfunc_4c((s32) q, 0);
        p->vfunc_58();
    }
    return 3;
}

s32 ScriptThread::func_0209f708(s32 b) {
    s32 r7 = mUnk_34[mStackTop--];
    s32 y = mUnk_34[mStackTop--];
    s32 z = mUnk_34[mStackTop--];
    s32 r6 = mUnk_34[mStackTop--];
    if (b == 0) {
        Unk02003260A *p = func_02003758(data_020f1884, r6);
        if (p != 0) {
            p->mUnk_418 &= 0xfffffc1f;
            p->mUnk_418 |= 0x100;
            MessageWindow *r4 = mMessageWindow;
            if (r4 != 0) {
                delete r4;
            }
            if (r7 != 0) {
                mMessageWindow = ShowCharacterMessage(1, r6, z);
            } else {
                mMessageWindow = ShowCharacterMessage(1, r6, y);
            }
            if ((mUnk_198 | mUnk_19c) != 0) {
                mMessageWindow->func_02099b80(mUnk_19c, mUnk_198);
                mUnk_198 = 0;
                mUnk_19c = 0;
            }
            if (mUnk_194 == 0) {
                MessageWindow *t = mMessageWindow;
                t->mUnk_51 = 2;
                t->mUnk_52 = 1;
            }
        }
        return 1;
    }
    u8 v = mMessageWindow->mUnk_4d;
    if ((v & 2) <= 0 && (v & 8) <= 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::func_0209f5d4(s32) {
    s32 t = mUnk_34[mStackTop--];
    switch (t) {
        case 0: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            s32 v = x != 0;
            data_020f18c8->vfunc_70(mPartyIndex, mUnk_34[mStackTop--], y, v);
            mUnk_34[++mStackTop] = 0;
            break;
        }

        case 1: {
            s32 v = data_020f18c8->vfunc_71(mPartyIndex) != 0 ? 1 : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }

        case 2: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_72(mPartyIndex, y, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }

        case 3: {
            s32 v = data_020f18c8->vfunc_73(mPartyIndex) != 0 ? 1 : 0;
            mUnk_34[++mStackTop] = v;
            break;
        }
    }

    return 3;
}

s32 ScriptThread::func_0209f4f0(s32) {
    s32 r5 = mUnk_34[mStackTop--];
    Unk020346f0H *p = data_020f18c8->vfunc_54(0);
    s32 r0 = 0;
    switch (r5) {
        case 0:
            r0 = p->mUnk_06;
            break;
        case 1:
            r0 = p->mUnk_08;
            break;
        case 2:
            r0 = p->mUnk_0a;
            break;
        case 3: {
            s32 x = mUnk_34[mStackTop--];
            s32 i = 0;
            s32 n = p->mUnk_06;
            for (; i < n; i++) {
                if (x == p->mUnk_10[i].mUnk_00) {
                    r0++;
                }
            }
            break;
        }
        case 4: {
            s32 n;
            s32 i = 0;
            n = p->mUnk_06;
            for (; i < n; i++) {
                if (p->mUnk_10[i].mUnk_04 != 0) {
                    r0++;
                }
            }
            break;
        }
        case 5: {
            s32 n;
            s32 x = mUnk_34[mStackTop--];
            s32 i = 0;
            n = p->mUnk_06;
            for (; i < n; i++) {
                if (p->mUnk_10[i].mUnk_04 != 0) {
                    if (x == p->mUnk_10[i].mUnk_00) {
                        r0++;
                    }
                }
            }
            break;
        }
        case 6:
            r0 = p->mUnk_0c;
            break;
    }
    mUnk_34[++mStackTop] = r0;
    return 3;
}

s32 ScriptThread::func_0209f2c4(s32) {
    s32 t = mUnk_34[mStackTop--];
    switch (t) {
        case 0: {
            s32 v = func_0209ba74(data_020f475c, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 1: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            func_0209b7a8(data_020f475c, mPartyIndex, y, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 2:
            data_020f475c->mUnk_454 |= mUnk_34[mStackTop--];
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        case 3: {
            s32 v = func_0209ba30(data_020f475c, mUnk_34[mStackTop--]);
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 4: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_458 = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
        case 5: {
            Unk02003260A *p = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
            if (p != 0) {
                data_020f475c->mUnk_460 = p->vfunc_30();
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 6: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_464 = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
        case 7: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_468 = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
        case 8: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_75(mPartyIndex, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 9: {
            s32 x = mUnk_34[mStackTop--];
            data_020f475c->mUnk_45c = x;
            ++mStackTop;
            mUnk_34[mStackTop] = 0;
            break;
        }
    }
    return 3;
}

s32 ScriptThread::func_0209f2ac(s32) {
    mUnk_194 = mUnk_34[mStackTop--];
    return 3;
}

s32 ScriptThread::func_0209f1a8(s32) {
    s32 r2 = mUnk_34[mStackTop--];
    s32 r4 = mUnk_34[mStackTop--];
    s32 r1 = mUnk_34[mStackTop--];
    switch (r2) {
        case 0: {
            s32 x = func_0200345c(data_020f1884, r1);
            if (x != -1) {
                Unk02003260A *p = func_02003758(data_020f1884, x);
                if (p != 0) {
                    p->vfunc_c0(r4);
                }
            }
            break;
        }
        case 1: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                if (p->vfunc_08() == 5) {
                    p->vfunc_c0(r4);
                }
            }
            break;
        }
        case 2: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                p->mUnk_46c = r4;
            }
            break;
        }
        case 3: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                RemoveCharacterScript(data_020f1884, p);
            }
            break;
        }
        case 4: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                SetCharacterScript(data_020f1884, p, CHARACTER_SCRIPT_WAIT);
            }
            break;
        }
        case 5: {
            Unk02003260A *p = func_02003758(data_020f1884, r1);
            if (p != 0) {
                SetCharacterScript(data_020f1884, p, r4);
            }
            break;
        }
    }
    return 3;
}

#pragma thumb off
