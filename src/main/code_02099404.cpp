#include "main/code_02099404.h"
#include "main/code_02018fcc.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_02097e5c.h"
#include "main/code_02099e88.h"
#include "main/code_0201a3d8.h"
#include "main/code_0201c21c.h"
#include "main/code_02003260.h"
#include "main/code_02019218.h"
#include "main/code_02099bd8.h"
#include "main/code_020147d4.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_02098ad4.h"
#include "main/code_02099cc0.h"
#include "main/code_02099ea4.h"
#include "main/code_020a56a0.h"
#include "main/code_020a604c.h"

#pragma thumb on

struct Unk02099404A {
    /* 00 */ u32 mUnk_00[3];
};

static inline s32 func_02099404_inline(UnkStruct_020f1878 *p) {
    Unk02001af4 *q = &p->mUnk_38;
    return func_02001af4(q) & func_02001b84(q);
}

void func_02099404(MessageWindow *a) {
    Unk02099404A h1;
    Unk02099404A h2;
    s32 e = 0;
    s32 d = 0;
    s32 t;
    s32 c;
    s32 b;
    s32 h;
    Unk02001af4 *p;
    if (a->mUnk_8e == (u16) (3 - data_020f18ac->mUnk_0000) &&
        (p = &data_020f1878->mUnk_38, (func_02001af8(p) & func_02001b84(p)) != 0)) {
        if (a->mUnk_5b != 0 && a->mUnk_5a < 250) {
            a->mUnk_5a++;
            if (a->mUnk_5a == 1) {
                func_0201a3d8(data_020f18b0, 0x11000010, 1);
            }
        }
    } else {
        a->mUnk_5a = 0;
        a->mUnk_5b = 1;
    }
    Unk0209a610B f = data_020df154;
    Unk0209a610B g = data_020df148;
    while (a->mUnk_8c == 0) {
        c = *a->mUnk_88;
        switch (c) {
            case 0:
                t = func_02099404_inline(data_020f1878) ? 1 : 0;
                if (e != 0) {
                    t = 0;
                }
                if (t != 0) {
                    a->mUnk_88 = 0;
                    if (a->mUnk_f6 != 0) {
                        UnkStruct_020b7ac8 *h = &a->mUnk_f8;
                        h->func_v2(a->mUnk_f6);
                    }
                    c = a->mUnk_4c;
                    if (c == 3 || c == 5 || c == 6) {
                        a->mUnk_4d = a->mUnk_4d | 8;
                    } else {
                        a->mUnk_4d = a->mUnk_4d | 2;
                    }
                } else {
                    d = 1;
                }
                a->mUnk_8c = 1;
                break;
            case 10:
                func_02099cc0(a);
                if (a->mUnk_5a < 1 && a->mUnk_8e != 0) {
                    a->mUnk_8c = a->mUnk_90;
                }
                break;
            case 12:
                a->func_v0();
                break;
            case 13:
                b = a->mUnk_13;
                h = a->mUnk_14;
                b += a->mUnk_51 * 8 + 8;
                h += a->mUnk_52 * 8 + 9;
                func_02099ea4(a, 1, b, h, 1);
                t = func_02099404_inline(data_020f1878) ? 1 : 0;
                if (t != 0) {
                    func_02099e88(a, (UnkStruct_02099e88 *) a->mUnk_e8);
                    a->mUnk_e8 = 0;
                    a->mUnk_ec = 0;
                    if (a->mUnk_f4 != 0) {
                        UnkStruct_020b7ac8 *h = &a->mUnk_f8;
                        h->func_v2(a->mUnk_f4);
                    }
                    a->mUnk_5b = 0;
                } else {
                    d = 1;
                }
                a->mUnk_8c = 1;
                break;
            case 24:
                d = 1;
                a->mUnk_8c = 1;
                a->mUnk_4d = a->mUnk_4d | 8;
                break;
            case 4:
                if (a->mUnk_92 == 0) {
                    a->mUnk_92 = a->mUnk_8e;
                }
                a->mUnk_8e = 0;
                func_02097e5c(a, a->mUnk_a0);
                break;
            case 5:
                a->mUnk_8e = a->mUnk_92;
                a->mUnk_92 = 0;
                func_02097e5c(a, a->mUnk_94);
                break;
            case 6:
                a->mUnk_88 = a->mUnk_88 + 1;
                a->mUnk_8c = *a->mUnk_88 << 4;
                break;
            case 7:
                a->mUnk_88 = a->mUnk_88 + 1;
                a->mUnk_8e = *a->mUnk_88;
                a->mUnk_8c = 1;
                break;
            case 0xff0b:
                a->mUnk_8e = 3 - data_020f18ac->mUnk_0000;
                break;
            case 0xff0c:
                a->mUnk_88 = a->mUnk_88 + 1;
                b = a->mUnk_13;
                h = a->mUnk_14;
                b += a->mUnk_51 * 8 + 8;
                h += a->mUnk_52 * 8 + 9;
                func_02099ea4(a, *a->mUnk_88, b, h, 0);
                a->mUnk_13 = a->mUnk_13 + 16;
                if (a->mUnk_5a < 1) {
                    a->mUnk_8c = a->mUnk_8e;
                }
                break;
            case 0xff0d:
                a->mUnk_88 = a->mUnk_88 + 1;
                func_020a60ec((u8 *) a + 0x108, *a->mUnk_88, 0);
                break;
            case 11:
            case 0xff08:
                a->mUnk_88 = a->mUnk_88 + 1;
                func_020a5b90(*a->mUnk_88);
                break;
            case 8:
            case 0xff09:
                a->mUnk_88 = a->mUnk_88 + 1;
                break;
            case 9:
            case 0xff0a:
                a->mUnk_88 = a->mUnk_88 + 1;
                break;
            case 0xff01:
                func_02097e5c(a, data_020df1a8);
                break;
            case 0xff02:
                func_02097e5c(a, data_020df1b4);
                break;
            case 0xff03:
                func_02097e5c(a, data_020df1c0);
                break;
            case 0xff04:
                func_02097e5c(a, data_020df1cc);
                break;
            case 0xff05:
                func_02097e5c(a, a->mUnk_94);
                break;
            case 0xff06:
                h1 = *(Unk02099404A *) &f;
                a->mUnk_a0 = *(Unk0209a610B *) &h1;
                break;
            case 0xff07:
                h2 = *(Unk02099404A *) &g;
                a->mUnk_a0 = *(Unk0209a610B *) &h2;
                break;
            case 0xff10:
                a->mUnk_88 = a->mUnk_88 + 1;
                func_02099104(a, *a->mUnk_88);
                break;
            case 0xfff0: {
                u16 **h = &a->mUnk_88;
                a->mUnk_88 = a->mUnk_88 + 1;
                func_02099390(a, h);
                a->mUnk_8c = 1;
                break;
            }
            case 0xfff1: {
                u8 *q;
                a->mUnk_88 = a->mUnk_88 + 1;
                h = a->mUnk_14;
                b = a->mUnk_13;
                a->mUnk_f0[*a->mUnk_88 * 2] = b;
                q = &a->mUnk_f0[*a->mUnk_88 * 2];
                q[1] = h;
                break;
            }
            case 0xfff2:
                a->mUnk_88 = a->mUnk_88 + 1;
                {
                    u8 *q = (u8 *) a + *a->mUnk_88 * 2;
                    h = q[0xf1];
                    b = q[0xf0];
                    a->mUnk_13 = b;
                    a->mUnk_14 = h;
                }
                break;
            case 0xfff4:
                a->mUnk_88 = a->mUnk_88 + 1;
                func_02019144(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[0], *a->mUnk_88);
                break;
            case 0xfff5: {
                u32 h;
                a->mUnk_88 = a->mUnk_88 + 1;
                h = *a->mUnk_88 | 0x100000;
                a->mUnk_88 = a->mUnk_88 + 1;
                func_0201c324(data_020f18b8, h, *a->mUnk_88);
                break;
            }
            case 2:
            case 3:
                break;
            default:
                func_02099d5c(a, c, 0);
                e = e + 1;
                if (a->mUnk_5a < 1) {
                    a->mUnk_8c = a->mUnk_8e;
                } else if (a->mUnk_8e != 0) {
                    a->mUnk_8c = 1;
                }
                break;
        }
        if (d == 0 && a->mUnk_88 != 0) {
            a->mUnk_88 = a->mUnk_88 + 1;
        }
    }
    a->mUnk_8c--;
    if (e != 0) {
        func_020991c4(a);
        a->mUnk_4d = a->mUnk_4d | 1;
    }
}

#pragma thumb off
