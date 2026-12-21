#include "main/code_02021cc0.h"
#include "itcm/code_01ff9ddc.h"
#include "main/code_02023760.h"
#include "main/code_02021460.h"
#include "main/code_02026570.h"
#include "main/code_02025bbc.h"
#include "main/code_02020ea8.h"
#include "main/code_020207ac.h"
#include "main/code_020222a8.h"
#include "main/code_02022f98.h"
#include "main/code_02023168.h"
#include "main/code_02020000.h"
#include "main/code_02070000.h"
#include "fixed_vector_math.h"
#include "code_020c1504.h"
#include "registers.h"
#include "main/code_02024a4c.h"
#include "main/code_0204efa8.h"
#include "main/code_0206facc.h"
#include "main/code_0207018c.h"
#include "main/code_02047c6c.h"
#include "main/code_020147d4.h"

#pragma thumb off

void func_02022078(Unk02022808 *a) {
    s32 r;
    s32 t;
    a->mUnk_1004 = a->mUnk_1000;
    a->mUnk_4dbc = 0;
    a->mUnk_4c83 = 0;
    if (a->mUnk_4c9c != 0) {
        a->mUnk_4c9c--;
    }
    func_02025a54(a);
    func_02025858(a);
    a->mUnk_e2b0 = 0;
    func_02021f0c(a, a->mUnk_4c84, a->mUnk_4c86, 0x4000);
    if (a->mUnk_4c80 != 0) {
        if (a->mUnk_1004 != a->mUnk_1000 && a->mUnk_1000 >= 0) {
            func_02022808(a);
            func_020225a0(a);
        }
    }
    if (a->mUnk_4c82 != 0) {
        func_020222a8(a);
        a->mUnk_dd54 = -100;
        a->mUnk_dd50 = a->mUnk_dd54;
    }
    a->mUnk_4c94 = 0;
    r = func_020209b0(a);
    t = func_020207ac(a);
    if (r != 0 || t != 0) {
        func_020261d0(a);
    }
    func_02020f68(a);
    func_020254e8(a);
    func_02025140(a);
    func_02024edc(a);
    func_02024a4c(a);
    func_020247a8(a);
    func_020242a0(a);
    func_02024698(a);
    func_02024278(a);
    func_02024244(a);
    func_02024550(a);
    func_0202421c(a);
    func_02024114(a);
    func_02023fc8(a);
    func_02023760(a);
    func_02023760(a);
    func_0202360c(a);
    func_02023168(a);
    func_02022ffc(a);
    func_02026ca8(a->mUnk_4dc0, 0x80);
    func_02022f98(a);
    func_0206fa94((Unk0206fa94 *) &a->mUnk_01f8);
    if (func_0206fab8((Unk0206fa94 *) &a->mUnk_01f8) != 0) {
        func_02070808(data_020f4724, 5);
    }
    Unk020f4724B *p = data_020f4724->mUnk_09c;
    s32 e = a->mUnk_e200;
    if (p != 0) {
        p->vfunc_16(e);
    }
    a->mUnk_e2b8++;
}

void func_02021f0c(Unk02022808 *a, s32 b, s32 c, s32 d) {
    s32 r5 = 0;
    s32 r4 = a->mUnk_1000;
    if (a->mUnk_4c80 != 0) {
        if (a->mUnk_4c81 != 0) {
            a->mUnk_1000 = r5;
        } else if (r4 >= 0) {
            s32 x = (s16) a->mUnk_0400[r4].mUnk_00;
            s32 y = (s16) a->mUnk_0400[r4].mUnk_02;
            s32 v2 = b - x;
            s32 v1 = c - y;
            r5 = FX_Sqrt(v2 * v2 + v1 * v1 << 12);
            if (r5 >= d) {
                if (a->mUnk_1000 < 127) {
                    a->mUnk_1000++;
                }
            }
        }
        if (r4 != a->mUnk_1000) {
            a->mUnk_0400[a->mUnk_1000].mUnk_00 = b;
            a->mUnk_0400[a->mUnk_1000].mUnk_02 = c;
            a->mUnk_0400[a->mUnk_1000].mUnk_14 = r5;
            a->mUnk_1008 += r5;
            a->mUnk_4db4 += r5;
            func_01ff9f88(a, a->mUnk_0400, a->mUnk_1000, 0x4000);
        }
    }
    if (a->mUnk_4c82 != 0) {
        if (a->mUnk_1000 >= 0) {
            a->mUnk_4c83 = 1;
            a->mUnk_1000 = -1;
        }
        a->mUnk_1008 = 0;
    }
    a->mUnk_e2b0 += r5;
}

void func_02021e14(Unk02022808 *a) {
    if (a->mUnk_4c98 != 0) {
        a->mUnk_4c98 = a->mUnk_4c98 - 1;
        if ((a->mUnk_4c98 & 3) != 0) {
            reg_G3_COLOR = 0x7fff;
        } else {
            reg_G3_COLOR = 31;
        }
        reg_G3_TEXIMAGE_PARAM = 0x20000000;
        reg_G3_POLYGON_ATTR = 0x1f00c0;
        reg_G3_BEGIN_VTXS = 1;
        reg_G3_VTX_16 = 0xf000f000;
        reg_G3_VTX_16 = 0x9000;
        reg_G3_VTX_XY = 0xf0001000;
        reg_G3_VTX_XY = 0x10001000;
        reg_G3_VTX_XY = 0x1000f000;
        reg_G3_END_VTXS = 0;
    } else {
        func_02020114(data_020f18c8, a->mUnk_e3cc);
    }
}

void func_02021cc0(Unk02022808 *a) {
    func_02021c6c();
    if (a->mUnk_0004.func_v0() == 0) {
        return;
    }
    reg_G3_DIF_AMB = 0x7fffffff;
    reg_G3_SPE_EMI = 0x7fff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 8;
    func_02028228(&a->mUnk_5b48);
    s32 t = func_020669bc(&a->mUnk_55cc);
    if (t != 0) {
        reg_G3_POLYGON_ATTR = (func_020669c4(&a->mUnk_55cc) << 24) | 0xc0 | ((t & 0xff) << 16);
        a->mUnk_55cc.vfunc_0c();
    }
    s32 u = func_020669bc(&a->mUnk_5888);
    if (u != 0) {
        reg_G3_POLYGON_ATTR = (func_020669c4(&a->mUnk_5888) << 24) | 0xc0 | ((u & 0xff) << 16);
        a->mUnk_5888.vfunc_0c();
    }
    func_02021830(a);
    func_02026864(a->mUnk_4dc0, 0x80, a->mUnk_e2b8);
    a->mUnk_0004.func_v1();
}
