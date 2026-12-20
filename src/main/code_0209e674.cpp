#include "main/code_0209e674.h"
#include "main/code_020627e0.h"
#include "main/code_02067a20.h"
#include "main/code_02019210.h"
#include "main/code_02019288.h"
#include "main/code_02003260.h"
#include "main/code_02001650.h"
#include "main/code_020147d4.h"
#include "main/code_02019000.h"
#include "main/code_02019208.h"
#include "main/code_02019218.h"
#include "main/code_02062000.h"
#include "main/code_02067000.h"
#include "main/code_02066ef0.h"
#include "main/code_02070000.h"
#include "main/code_02074ad4.h"
#include "main/code_020346f0.h"
#include "main/code_02099b80.h"
#include "main/code_0209a000.h"
#include "main/code_0209b000.h"
#include "main/code_020a5000.h"
#include "main/code_020b20b0.h"
#include "main/code_020b2bd4.h"
#include "main/code_02017b34.h"
#include "main/code_02007bc4.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_0206facc.h"
#include "main/code_02092d04.h"
#include "main/code_0201a654.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_0209af3c.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_02001afc.h"
#include "main/code_02003e88.h"
#include "main/code_02002708.h"
#include "main/code_0209abc0.h"
#include "main/code_020a410c.h"

#pragma thumb on

// non-matching: size, call: 4 bytes smaller; the address of mUnk_28 is formed by one add into r0, not a copy
// into r2 then an add, so later registers differ; in the case calling func_020628b8 the data_020f4724 load is
// before the ldrb, not after it; 2 call words differ
s32 func_0209e674(UnkStruct_020a2fb4 *a, s32 b) {
    switch (a->mUnk_34[a->mUnk_28--]) {
        case 0: {
            s32 v = data_020f18ac->mUnk_60dc[a->mUnk_160].mUnk_20;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 30: {
            u32 x = a->mUnk_34[a->mUnk_28--];
            Unk02017a30 *p = &data_020f18ac->mUnk_60dc[a->mUnk_160];
            if (x > p->mUnk_20) {
                a->mUnk_34[++a->mUnk_28] = -1;
                break;
            }
            a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) func_02017b74(p, x));
            break;
        }
        case 1: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            s32 y = func_020a5570(x);
            func_020192c0(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], y);
            func_020709e4(data_020f4724, 6, x, y, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 38: {
            s32 v = func_020a5570(a->mUnk_34[a->mUnk_28--]);
            func_020192c0(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 2: {
            s32 v = func_020a5570(a->mUnk_34[a->mUnk_28--]);
            func_02019288(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 36: {
            s32 v = func_020a5570(a->mUnk_34[a->mUnk_28--]);
            func_020192f4(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 3: {
            s32 v = func_020a555c(a->mUnk_34[a->mUnk_28--]);
            func_02019214(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 4: {
            s32 v = func_020a555c(a->mUnk_34[a->mUnk_28--]);
            func_02019210(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 5: {
            s32 v = 24 - data_020f18ac->mUnk_60dc[a->mUnk_160].mUnk_20;
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 6: {
            s32 v = data_020f18b4->mUnk_000;
            if (v >= 0x1000) {
                s32 t = v - 0x1000;
                if (t < 0) {
                    t = 0;
                }
                v = *(u16 *) (data_020f18b4->mUnk_144 + t * 100 + 0x2a);
            }
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 7: {
            s32 v = func_020a5570(a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] =
                func_02019250(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            break;
        }
        case 8: {
            s32 v = func_020a5570(a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] =
                func_02019218(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            break;
        }
        case 9: {
            s32 v = func_020a555c(a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] =
                func_0201920c(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            break;
        }
        case 10: {
            s32 v = func_020a555c(a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] =
                func_02019208(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], v);
            break;
        }
        case 11:
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 12:
            if (data_020f475c->mUnk_02c == 0) {
                data_020f475c->mUnk_02c = func_020b2bd4(&data_020f44bc->mUnk_04, 0x01000000);
            }
            {
                s32 v = data_020f475c->mUnk_02c;
                a->mUnk_34[++a->mUnk_28] = v;
            }
            break;
        case 13:
            a->mUnk_34[++a->mUnk_28] = 19;
            break;
        case 14: {
            s32 n = 0;
            s32 i = 0;
            for (; i < 214; i++) {
                if (func_02019218(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], i) != 0) {
                    n++;
                }
            }
            a->mUnk_34[++a->mUnk_28] = n;
            break;
        }
        case 15: {
            s32 n = 0;
            s32 i = 0;
            for (; i < 214; i++) {
                if (func_02019208(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_160], i) != 0) {
                    n++;
                }
            }
            a->mUnk_34[++a->mUnk_28] = n;
            break;
        }
        case 16:
            a->mUnk_34[++a->mUnk_28] = func_020a53b0(a->mUnk_34[a->mUnk_28--]);
            break;
        case 17:
            a->mUnk_164 = a->mUnk_34[a->mUnk_28--];
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 18: {
            s32 v = func_0209b1dc(a->mUnk_08, a->mUnk_164 + a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] = v;
            break;
        }
        case 19:
            data_020f18c8->vfunc_74(a->mUnk_160, a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 20:
            data_020f18c8->vfunc_96(0, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
        case 21:
            if (data_020f18c8->vfunc_97() == 0) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 42:
            data_020f18c8->vfunc_96(0, a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 22: {
            Unk02003260A *o = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0) {
                Unk02067cf4 r;
                func_0206763c(&r, data_020f46b0, o, a->mUnk_34[a->mUnk_28--]);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 23:
            func_020a546c(a->mUnk_34[a->mUnk_28--], a->mUnk_160);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 24:
            data_020f18c8->vfunc_100(a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 25: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (b == 0) {
                func_0200188c(data_020f1878, 1);
                func_02001870(data_020f1878, x);
                return 1;
            }
            if (func_02001850(data_020f1878) == 0) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 26:
            func_0200188c(data_020f1878, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 27:
            data_020f18c8->vfunc_101(a->mUnk_34[a->mUnk_28--] != 0 ? 1 : 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 28:
            data_020f18c8->vfunc_105(a->mUnk_34[a->mUnk_28--] != 0 ? 1 : 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 29: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            a->mUnk_34[++a->mUnk_28] = 0;
            if (b == 0) {
                UnkStruct_0209a610 *p = a->mUnk_190;
                if (p != 0) {
                    if (p != 0) {
                        p->~UnkStruct_0209a610();
                        func_020b20cc(p);
                    }
                }
                a->mUnk_190 = func_0209ac60(2, 0, x);
                s32 c = a->mUnk_19c;
                s32 d = a->mUnk_198;
                if ((d | c) != 0) {
                    func_02099b80(a->mUnk_190, c, d);
                    a->mUnk_198 = 0;
                    a->mUnk_19c = 0;
                }
                data_020f18c8->vfunc_96(0, 0);
                return 1;
            }
            if (data_020f18c8->vfunc_97() == 0) {
                break;
            }
            return 1;
        }
        case 31:
            data_020f18c8->vfunc_106(a->mUnk_34[a->mUnk_28--] != 0 ? 1 : 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 32: {
            Unk02003260A *o = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0);
            Unk020f4724 *t = data_020f4724;
            func_02070c4c(t, o->vfunc_2c());
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 33:
            func_02070950(data_020f4724);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 34:
            data_020f18c8->vfunc_36(a->mUnk_160, a->mUnk_34[a->mUnk_28--] != 0 ? 1 : 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 35: {
            if (b == 0) {
                func_02070aac(data_020f4724, 17, 128, 96, 0);
                return 1;
            }
            s32 v = data_020f4724->mUnk_09c != 0 ? data_020f4724->mUnk_09c->vfunc_19() : -1;
            if (v == -1) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = v;
            return 3;
        }
        case 37: {
            func_02015834(&data_020f18ac->mUnk_60dc[a->mUnk_160]);
            s32 v = *((u8 *) data_020f18ac + data_020f18ac->mUnk_56e6[a->mUnk_160] * 0x9f0 + 0x60cd) - 1;
            Unk020f4724 *t = data_020f4724;
            if (v >= 0) {
                func_020628b8(OFFSET_PTR(Unk02063384, t, 0xb4), v);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 39: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (x == 1) {
                func_02070aac(data_020f4724, 2, 128, 96, 0);
            } else {
                func_02070950(data_020f4724);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 40: {
            s32 x = a->mUnk_34[a->mUnk_28--];
            if (x == 0) {
                func_020152d4(data_020f18ac);
            } else if (x == 1) {
                func_0201529c(data_020f18ac);
            } else if (x == 2) {
                func_02015294(data_020f18ac);
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 41:
            if (func_02015280(data_020f18ac) != 0) {
                a->mUnk_34[++a->mUnk_28] = 0;
                break;
            }
            if (func_02015270(data_020f18ac) != 0) {
                a->mUnk_34[++a->mUnk_28] = 1;
                break;
            }
            if (func_02015260(data_020f18ac) != 0) {
                a->mUnk_34[++a->mUnk_28] = 2;
                break;
            }
            a->mUnk_34[++a->mUnk_28] = -1;
            break;
        default:
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
