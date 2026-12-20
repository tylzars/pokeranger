#include "main/code_0209f880.h"
#include "main/code_02002e00.h"
#include "main/code_02002e6c.h"
#include "main/code_020029a8.h"
#include "main/code_02003260.h"
#include "main/code_02007bc4.h"
#include "main/code_02017000.h"
#include "main/code_02017b34.h"
#include "main/code_02091280.h"
#include "main/code_0209b054.h"
#include "main/code_020346f0.h"
#include "main/code_020b132c.h"
#include "main/code_02040018.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_020147d4.h"
#include "main/code_0209af3c.h"
#include "code_020c1750.h"
#include "main/code_02001afc.h"
#include "main/code_02002708.h"

#pragma thumb on

// non-matching: size, frame: 20 bytes smaller; the four ands of mUnk_418 with 0xfffffff7, 0xffffffdf, 0xffffffbf and
// 0xfffffffe are movs and bics here, ldr from a pool word and ands in the other; the jumps at +0x42 and +0x48 are b.n
// here, bl in the other
s32 func_0209f880(UnkStruct_020a2fb4 *a) {
    s32 y;
    Unk02017450A s;
    Vec3 v1;
    Vec3 v2;
    Vec3 v3;
    Vec3 v4;
    Vec3 v5;
    s32 x = a->mUnk_34[a->mUnk_28--];
    y = a->mUnk_34[a->mUnk_28--];
    Unk02003260A *o = func_02003758(data_020f1884, y);
    if (o == 0) {
        a->mUnk_34[++a->mUnk_28] = 0;
        return 3;
    }
    switch (x) {
        case 1:
            if (a->mUnk_34[a->mUnk_28--] != 0) {
                o->mUnk_418 |= 0x08000000;
            } else {
                o->mUnk_418 &= 0xfffffff7;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 2:
            a->mUnk_34[++a->mUnk_28] = (o->mUnk_418 & 0x08000000) == 0 ? 1 : 0;
            break;
        case 3:
            if (o != 0) {
                a->mUnk_34[++a->mUnk_28] = 1;
                break;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 4:
            func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->vfunc_bc(1);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 5:
            func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0)->vfunc_bc(0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 6:
            o->vfunc_bc(1);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 7:
            o->vfunc_bc(0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 8:
            func_02003d4c(o, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 9:
            func_02003d4c(o, 1);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 10:
            o->mUnk_418 |= 0x80000000;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 11:
            if (o->vfunc_08() == 3) {
                UnkStruct_02007bc4 *p = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], 0);
                s.mUnk_00 = o->vfunc_10();
                s.mUnk_08 = 0;
                s.mUnk_0c.mUnk_00 = *o->vfunc_130();
                s.mUnk_24 = o->vfunc_2c();
                s.mUnk_26 = o->vfunc_28();
                s.mUnk_2c = 0;
                s.mUnk_04 = 1;
                s.mUnk_28 = a->mUnk_160;
                s.mUnk_2a = 0;
                u16 w = o->mUnk_478;
                if (o != 0) {
                    o->vfunc_04();
                }
                o = func_02017bac(&data_020f18ac->mUnk_60dc[a->mUnk_160],
                                  func_02017450(&data_020f18ac->mUnk_60dc[a->mUnk_160], &s, w, -1), p->mUnk_2f8);
                func_02002e00(data_020f1884, o);
                a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) o);
                break;
            }
            func_02017364(&data_020f18ac->mUnk_60dc[a->mUnk_160], o, -1);
            a->mUnk_34[++a->mUnk_28] = func_02003810(data_020f1884, (s32) o);
            break;
        case 12:
            a->mUnk_34[++a->mUnk_28] = o->vfunc_24();
            break;
        case 13:
            o->mUnk_418 |= 0x01000000;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 14:
            o->mUnk_418 &= 0xfffffffe;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 15:
            func_02017708(&data_020f18ac->mUnk_60dc[a->mUnk_160], o, 1);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 16:
            func_02017708(&data_020f18ac->mUnk_60dc[a->mUnk_160], o, 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 17: {
            Unk02003260A *q = func_02003758(data_020f1884, a->mUnk_34[a->mUnk_28--]);
            if (o != 0 && q != 0) {
                v1 = *o->vfunc_130();
                v2 = *q->vfunc_130();
                s32 d = VEC_Distance(&v1, &v2) >> 9;
                a->mUnk_34[++a->mUnk_28] = d;
                break;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        }
        case 18:
            if (a->mUnk_34[a->mUnk_28--] != 0) {
                o->mUnk_418 &= 0xffffffdf;
            } else {
                o->mUnk_418 |= 0x20000000;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 19:
            a->mUnk_34[++a->mUnk_28] = func_02003e48(o);
            break;
        case 20:
            if (a->mUnk_34[a->mUnk_28--] != 0) {
                o->mUnk_418 |= 0x40000000;
            } else {
                o->mUnk_418 &= 0xffffffbf;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 21:
            a->mUnk_34[++a->mUnk_28] = (o->mUnk_418 & 0x40000000) != 0 ? 1 : 0;
            break;
        case 22:
            func_02091a84((Unk02092d04 *) o, 0, -1);
            func_02002e6c(data_020f1884, o);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 28:
            func_02091a84((Unk02092d04 *) o, a->mUnk_34[a->mUnk_28--], -1);
            func_02002e6c(data_020f1884, o);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 23:
            v3 = *o->vfunc_130();
            v3.y = a->mUnk_34[a->mUnk_28--] << 9;
            o->vfunc_128(&v3);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 24:
            func_02002e6c(data_020f1884, o);
            if (o->vfunc_d4() != 0) {
                o->vfunc_d0();
            }
            o->vfunc_70();
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 25:
            func_02002e6c(data_020f1884, o);
            if (o->vfunc_d4() != 0) {
                o->vfunc_d0();
            }
            o->vfunc_74();
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 26:
            if (o->vfunc_78() == 0) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 1;
            break;
        case 27: {
            s32 n = 0;
            s32 i = data_020f18ac->mUnk_60dc[a->mUnk_160].mUnk_20 - 1;
            for (; i > 0; i--) {
                UnkStruct_02007bc4 *p = func_02017b74(&data_020f18ac->mUnk_60dc[a->mUnk_160], i);
                if (p != 0 && p->vfunc_08() == 4) {
                    s32 v6 = p->vfunc_10();
                    if (v6 != 0xbf && v6 != 0xc1 && v6 == y) {
                        func_02017244(&data_020f18ac->mUnk_60dc[a->mUnk_160], p);
                        n++;
                        if (p != 0) {
                            p->vfunc_04();
                        }
                    }
                }
            }
            a->mUnk_34[++a->mUnk_28] = n;
            break;
        }
        case 29:
            if (o->vfunc_e8() == 1) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 30:
            func_020914e4((Unk02092d04 *) o, a->mUnk_34[a->mUnk_28--]);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 31:
            if (func_0209149c((Unk02092d04 *) o) == 1) {
                return 1;
            }
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 32:
            v5 = func_0209b054(data_020f475c, a->mUnk_34[a->mUnk_28--]);
            v4 = v5;
            func_020b144c(&v3, &v4);
            func_02002a50(data_020f1884, o, &v3, a->mUnk_34[a->mUnk_28--] << 16);
            o->mUnk_418 |= 2;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 33:
            data_020f18c8->vfunc_102(a->mUnk_34[a->mUnk_28--] != 0 ? 1 : 0);
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
        case 34:
            o->mUnk_4f4 = a->mUnk_34[a->mUnk_28--] != 0 ? 1 : 0;
            a->mUnk_34[++a->mUnk_28] = 0;
            break;
    }
    return 3;
}

#pragma thumb off
