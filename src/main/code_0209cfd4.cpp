#include "main/code_0209cfd4.h"
#include "main/code_020140c8.h"
#include "main/code_02006e80.h"
#include "main/code_0201950c.h"
#include "main/code_02007bc4.h"
#include "main/code_02003260.h"
#include "main/code_02012ef4.h"
#include "main/code_02017a30.h"
#include "main/code_02017b34.h"
#include "main/code_02019000.h"
#include "main/code_0209b054.h"
#include "main/code_020346f0.h"
#include "main/code_020d93b4.h"
#include "main/code_02070000.h"
#include "main/code_020194b0.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020147d4.h"
#include "main/code_0207018c.h"
#include "main/code_0209af3c.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"
#include "main/code_02002e00.h"
#include "main/code_02070808.h"

#pragma thumb on

// non-matching: frame, order: the add of the source base at +0x58c: sp #12 and offsets #52 to #58 vs sp #60 and offsets
// #4 to #10; the base of the four halfword loads of the copy of d.mUnk_30 vs the address of d.mUnk_30
s32 func_0209cfd4(UnkStruct_020a2fb4 *a, s32 b) {
    Vec3 v;
    Unk02003260D d;
    switch (a->mUnk_34[a->mUnk_28--]) {
        case 0: {
            Unk02003260A *o = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0) {
                if (o->vfunc_08() == 1 || o->vfunc_08() == 2) {
                    ((UnkStruct_02007bc4 *) o)->func_02008308(0);
                }
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 1: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            UnkStruct_02007bc4 *q = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0);
            v = func_0209b054(data_020f475c, x);
            q->vfunc_128(&v);
            a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) q);
            break;
        }
        case 2: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            u32 y = a->mUnk_34[a->mUnk_28--];
            CharacterMgr *g = data_020f1884;
            Unk02003260A *o = func_02003758(g, func_02003568(g, y));
            if (o == 0) {
                v = func_0209b054(data_020f475c, x);
                o = func_02003758(data_020f1884, func_02003674(data_020f1884, y, &v));
                func_02002e00(data_020f1884, o);
            }
            v = func_0209b054(data_020f475c, x);
            o->vfunc_128(&v);
            a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) o);
            break;
        }
        case 3: {
            s32 t = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60c4);
            a->mUnk_34[++a->mUnk_28] = t;
            break;
        }
        case 4: {
            s32 v = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60c4);
            s32 x = a->mUnk_34[a->mUnk_28--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160];
            r->mUnk_9d8 = x;
            func_02019550(r);
            func_02019520(r);
            func_02070878(data_020f4724,
                          *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60d8));
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 5: {
            s32 v = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60c4);
            s32 n = v + a->mUnk_34[a->mUnk_28--];
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160];
            r->mUnk_9d8 = n;
            func_02019550(r);
            func_02019520(r);
            func_02070878(data_020f4724,
                          *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60d8));
            a->mUnk_34[++a->mUnk_28] = n;
            break;
        }
        case 6:
            func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->vfunc_3c(46);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 7:
            func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->vfunc_3c(49);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 8:
            func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->vfunc_3c(48);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 9:
            func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->vfunc_3c(50);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 10: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (b == 0) {
                data_020f18c8->vfunc_60(a->mUnk_160, x != 0 ? 1 : 0);
                return 1;
            }
            if (data_020f18c8->vfunc_63(a->mUnk_160) == 0) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 11: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            v = *func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->vfunc_130();
            s32 y = a->mUnk_34[a->mUnk_28--];
            Unk0209cfd4B *s = (Unk0209cfd4B *) data_020f18b8;
            s->mUnk_2c = x;
            s->mUnk_34.x = v.x;
            s->mUnk_34.y = v.y;
            s->mUnk_34.z = v.z;
            s->mUnk_30 = y;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 12:
            ((Unk0209cfd4B *) data_020f18b8)->mUnk_2c = 0;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 13: {
            Unk02003260A *o = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0) {
                func_02016f20(&data_020f18ac->mUnk_60dc[a->mUnk_160], o, a->mUnk_34[a->mUnk_28--]);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 14: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            data_020f18c8->vfunc_62(a->mUnk_160, x);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 15: {
            v = func_0209b054(data_020f475c, a->mUnk_34[a->mUnk_28--]);
            d.mUnk_04 = 2;
            d.mUnk_08 = 2;
            func_020d93b4(&d.mUnk_30, 12);
            d.mUnk_0c = d.mUnk_30;
            d.mUnk_00 = -1;
            d.mUnk_28 = a->mUnk_34[a->mUnk_28--];
            d.mUnk_2a = -1;
            d.mUnk_2c = -1;
            d.mUnk_18 = v;
            d.mUnk_24 = 0;
            Unk02003260A *o = (Unk02003260A *) new (func_020038b0(data_020f1884)) UnkStruct_02012c6c(
                &d, (Unk02003260C *) func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->mUnk_2f8);
            a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) o);
            break;
        }
        case 16: {
            Unk02003260A *o = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008364(o->vfunc_130(), 0, 0);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 17: {
            Unk02003260A *o = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008618(func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]));
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 18: {
            s32 t = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60c6);
            a->mUnk_34[++a->mUnk_28] = t;
            break;
        }
        case 19: {
            s32 x = a->mUnk_28--;
            Unk020194b0 *r = data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160];
            r->mUnk_9da = a->mUnk_34[x];
            func_02019550(r);
            func_02019520(r);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 20: {
            s32 t = *(s32 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60c0);
            a->mUnk_34[++a->mUnk_28] = t;
            break;
        }
        case 21:
            a->mUnk_34[++a->mUnk_28] = func_0201979c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160]);
            break;
        case 22: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (x != -1) {
                UnkStruct_020a2fb4B *o = (UnkStruct_020a2fb4B *) func_02003758(data_020f1884, x);
                if (o != 0) {
                    if (a->mUnk_34[a->mUnk_28--] != 0) {
                        o->mUnk_2bf = o->mUnk_2bf | 0x20;
                    } else {
                        o->mUnk_2bf = o->mUnk_2bf & ~0x20;
                    }
                }
            } else {
                func_020a5320(a->mUnk_160, a->mUnk_34[a->mUnk_28--]);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 23: {
            Unk02003260A *o = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0) {
                ((UnkStruct_02007bc4 *) o)->func_02008298(a->mUnk_34[a->mUnk_28--] != 0 ? 1 : 0);
            } else {
                a->mUnk_28 = a->mUnk_28 - 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 24: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = a->mUnk_34[a->mUnk_28--];
            if (y == -1) {
                y = *(u16 *) ((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60d8);
            }
            data_020f18c8->vfunc_108(a->mUnk_160, y, x != 0 ? 1 : 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 25:
            if (data_020f18c8->vfunc_109(a->mUnk_160) == 0) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
