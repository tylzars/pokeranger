#include "main/code_0201c424.h"
#include "main/code_0209cfd4.h"
#include "main/code_0200f410.h"
#include "main/code_02006e80.h"
#include "main/code_0201950c.h"
#include "main/code_02007bc4.h"
#include "main/code_02003260.h"
#include "main/code_02017a30.h"
#include "main/code_02017b34.h"
#include "main/code_0209b054.h"
#include "main/code_020346f0.h"
#include "main/code_020d93b4.h"
#include "main/code_0206fd84.h"
#include "main/code_020194b0.h"
#include "main/code_02040018.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"
#include "main/code_02002e00.h"

#pragma thumb on

s32 ScriptThread::func_0209cfd4(s32 b) {
    Vec3 v;
    Unk0209cfd4C d;
    Unk02003260E e;
    switch (mUnk_34[mStackTop--]) {
        case 0: {
            Unk02003260A *o = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
            if (o != 0) {
                if (o->vfunc_08() == 1 || o->vfunc_08() == 2) {
                    ((UnkStruct_02007bc4 *) o)->func_02008308(0);
                }
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 1: {
            s32 x = mUnk_34[mStackTop--];
            UnkStruct_02007bc4 *q = func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0);
            v = GetMapPointPosition(data_020f475c, x);
            q->vfunc_128(&v);
            mUnk_34[++mStackTop] = func_02003810(data_020f1884, q);
            break;
        }
        case 2: {
            s32 x = mUnk_34[mStackTop--];
            u32 y = mUnk_34[mStackTop--];
            CharacterMgr *g = data_020f1884;
            Unk02003260A *o = func_02003758(g, func_02003568(g, y));
            if (o == 0) {
                v = GetMapPointPosition(data_020f475c, x);
                o = func_02003758(data_020f1884, func_02003674(data_020f1884, y, &v));
                func_02002e00(data_020f1884, o);
            }
            v = GetMapPointPosition(data_020f475c, x);
            o->vfunc_128(&v);
            mUnk_34[++mStackTop] = func_02003810(data_020f1884, o);
            break;
        }
        case 3: {
            s32 t = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9d8;
            mUnk_34[++mStackTop] = t;
            break;
        }
        case 4: {
            s32 v = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9d8;
            s32 x = mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            r->mUnk_9d8 = x;
            func_02019550(r);
            func_02019520(r);
            func_02070878(data_020f4724, data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9ec);
            mUnk_34[++mStackTop] = v;
            break;
        }
        case 5: {
            s32 v = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9d8;
            s32 n = v + mUnk_34[mStackTop--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            r->mUnk_9d8 = n;
            func_02019550(r);
            func_02019520(r);
            func_02070878(data_020f4724, data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9ec);
            mUnk_34[++mStackTop] = n;
            break;
        }
        case 6:
            func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->vfunc_3c(46);
            mUnk_34[++mStackTop] = 0;
            break;
        case 7:
            func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->vfunc_3c(49);
            mUnk_34[++mStackTop] = 0;
            break;
        case 8:
            func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->vfunc_3c(48);
            mUnk_34[++mStackTop] = 0;
            break;
        case 9:
            func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->vfunc_3c(50);
            mUnk_34[++mStackTop] = 0;
            break;
        case 10: {
            s32 x = mUnk_34[mStackTop--];
            if (b == 0) {
                data_020f18c8->vfunc_60(mPartyIndex, x != 0 ? 1 : 0);
                return 1;
            }
            if (data_020f18c8->vfunc_63(mPartyIndex) == 0) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 11: {
            s32 x = mUnk_34[mStackTop--];
            v = *func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->vfunc_130();
            s32 y = mUnk_34[mStackTop--];
            Unk0201c78c *s = data_020f18b8;
            s->mUnk_2c = x;
            s->mUnk_34.x = v.x;
            s->mUnk_34.y = v.y;
            s->mUnk_34.z = v.z;
            s->mUnk_30 = y;
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 12:
            data_020f18b8->mUnk_2c = 0;
            mUnk_34[++mStackTop] = 0;
            break;
        case 13: {
            Unk02003260A *o = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
            if (o != 0) {
                MoveMemberToIndex(&data_020f18ac->mUnk_60dc[mPartyIndex], o, mUnk_34[mStackTop--]);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 14: {
            s32 x = mUnk_34[mStackTop--];
            data_020f18c8->vfunc_62(mPartyIndex, x);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 15: {
            v = GetMapPointPosition(data_020f475c, mUnk_34[mStackTop--]);
            d.mUnk_04 = 2;
            d.mUnk_08 = 2;
            __clear(&e, 12);
            d.mUnk_0c = e;
            d.mUnk_00 = -1;
            d.mUnk_28 = mUnk_34[mStackTop--];
            d.mUnk_2a = -1;
            d.mUnk_2c = -1;
            d.mUnk_18 = v;
            d.mUnk_24 = 0;
            Unk02003260A *o = (Unk02003260A *) new (func_020038b0(data_020f1884))
                Player((Unk02003260D *) &d,
                       (Unk02003260C *) func_02017b74(&data_020f18ac->mUnk_60dc[mPartyIndex], 0)->mUnk_2f8);
            mUnk_34[++mStackTop] = func_02003810(data_020f1884, o);
            break;
        }
        case 16: {
            Unk02003260A *o = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008364(o->vfunc_130(), 0, 0);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 17: {
            Unk02003260A *o = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008618(func_02003758(data_020f1884, mUnk_34[mStackTop--]));
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 18: {
            s32 t = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9da;
            mUnk_34[++mStackTop] = t;
            break;
        }
        case 19: {
            s32 x = mStackTop--;
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex];
            r->mUnk_9da = mUnk_34[x];
            func_02019550(r);
            func_02019520(r);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 20: {
            s32 t = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9d4;
            mUnk_34[++mStackTop] = t;
            break;
        }
        case 21:
            mUnk_34[++mStackTop] = func_0201979c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[mPartyIndex]);
            break;
        case 22: {
            s32 x = mUnk_34[mStackTop--];
            if (x != -1) {
                Unk02003260A *o = func_02003758(data_020f1884, x);
                if (o != 0) {
                    if (mUnk_34[mStackTop--] != 0) {
                        o->mUnk_2bf = o->mUnk_2bf | 0x20;
                    } else {
                        o->mUnk_2bf = o->mUnk_2bf & ~0x20;
                    }
                }
            } else {
                func_020a5320(mPartyIndex, mUnk_34[mStackTop--]);
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 23: {
            Unk02003260A *o = func_02003758(data_020f1884, mUnk_34[mStackTop--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008298(mUnk_34[mStackTop--] != 0 ? 1 : 0);
            } else {
                mStackTop = mStackTop - 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 24: {
            s32 x = mUnk_34[mStackTop--];
            s32 y = mUnk_34[mStackTop--];
            if (y == -1) {
                y = data_020f18ac->mUnk_56ec[data_020f18ac->mUnk_56e6[mPartyIndex]].mUnk_9ec;
            }
            data_020f18c8->vfunc_108(mPartyIndex, y, x != 0 ? 1 : 0);
            mUnk_34[++mStackTop] = 0;
            break;
        }
        case 25:
            if (data_020f18c8->vfunc_109(mPartyIndex) == 0) {
                return 1;
            }
            mUnk_34[++mStackTop] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
