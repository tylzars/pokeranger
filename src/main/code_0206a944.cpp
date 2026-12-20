#include "main/code_0206a944.h"
#include "main/code_020697bc.h"
#include "main/code_02064000.h"
#include "main/code_0200710c.h"
#include "main/code_02007048.h"
#include "main/code_02007010.h"
#include "main/code_02006fb8.h"
#include "main/code_020021e8.h"
#include "main/code_020b11c4.h"
#include "main/code_0206d444.h"
#include "main/code_0206e29c.h"
#include "main/code_0206f9cc.h"
#include "main/code_020669d0.h"
#include "main/code_0206e25c.h"
#include "main/code_0206e3f8.h"
#include "main/code_0206e430.h"
#include "main/code_0206c508.h"
#include "main/code_0206c440.h"
#include "main/code_0206c2fc.h"
#include "main/code_0206f0d0.h"
#include "main/code_02003260.h"
#include "main/code_0206b158.h"
#include "main/code_020519cc.h"

#pragma thumb off

// non-matching: size, frame: 20 bytes smaller; 4 bytes of stack instead of 12 (the 8-byte local loaded from +0x50 is
// not kept); the byte stored to the 3-bit field at +0x33a lacks the and #255 before the and #7; the pool words are
// ordered differently
Unk020655e0B *func_0206a944(Unk0206a944 *a, Unk0206a318B *b) {
    Unk0206a944B *p;
    Unk02007048B *h;
    Unk0206a944C *q;
    Unk020655e0B *o;
    Unk02003260G g;
    u8 t;
    u32 u;

    o = a->mUnk_08;
    if (o != 0) {
        p = (Unk0206a944B *) func_020697e4(data_020f46b4, b->mUnk_00);
        h = func_020648bc(a->mUnk_28, func_020697f8((Unk020697bc_X *) data_020f46b4, (u8 *) p)->mUnk_00);
        if (h != 0) {
            q = (Unk0206a944C *) func_020697ec(data_020f46b4, b->mUnk_00);
            func_020b11e8(q->mUnk_0c_11 << 12, 100);
            if (b->mUnk_00 == 0x12a || b->mUnk_00 == 300) {
                *(u32 *) func_02006fb8((Unk02006fb8 *) o) |= 0x20;
            }
            func_0200710c((Unk02007048 *) o, h);
            func_02007048((Unk02007048 *) o);
            o->mUnk_84 &= ~1;
            func_0200702c((Unk02007010 *) o, &b->mUnk_04);
            o->mUnk_332 = 0x7fff;
            o->mUnk_80 = 0;
            o->mUnk_2b6 = b->mUnk_00;
            u = b->mUnk_2a;
            if (u != 0xffff) {
                o->mUnk_2b8 = u;
                o->mUnk_2ba = u >> 1;
            } else {
                u = q->mUnk_00_11;
                o->mUnk_2b8 = u;
                o->mUnk_2ba = u >> 1;
            }
            o->mUnk_2bc = 0;
            o->mUnk_2ee = q->mUnk_10;
            o->mUnk_2c0 = b->mUnk_1c.x;
            o->mUnk_2c4 = b->mUnk_1c.y;
            o->mUnk_2c8 = b->mUnk_1c.z;
            o->mUnk_2d8.x = b->mUnk_10.x;
            o->mUnk_2d8.y = b->mUnk_10.y;
            o->mUnk_2d8.z = b->mUnk_10.z;
            o->mUnk_30c = func_020b11c4();
            func_020b11e8(q->mUnk_0c_21 << 12, 100);
            o->mUnk_2f0_0 = q->mUnk_04_0;
            o->mUnk_2f2_0 = q->mUnk_06_0;
            o->mUnk_2f0_5 = q->mUnk_04_5;
            o->mUnk_2f2_5 = q->mUnk_06_5;
            o->mUnk_2f4_0 = b->mUnk_3e_0;
            if (o->mUnk_2f0_0 > o->mUnk_2f4_0) {
                func_020669d0((UnkStruct_02066b4c *) o, o->mUnk_2f4_0);
            } else {
                func_020669d0((UnkStruct_02066b4c *) o, o->mUnk_2f0_0);
            }
            o->mUnk_2f6_0 = 0;
            func_020021e8(&o->mUnk_2a0, o->mUnk_30, o->mUnk_2f6_0);
            o->mUnk_310 = func_020b11c4();
            func_020b11e8(q->mUnk_08_7 << 16, 100);
            o->mUnk_2f6_4 = q->mUnk_00_23;
            o->mUnk_338_4 = q->mUnk_0c_31;
            if (o->mUnk_2f6_4 == 0) {
                o->mUnk_358 = 0;
            } else {
                o->mUnk_358 = func_0206f0d0(data_020f4718, q->mUnk_00_23 - 1);
            }
            o->mUnk_2f6_10 = p->mUnk_2d;
            o->mUnk_2f8 = p->mUnk_04;
            o->mUnk_2fc = p->mUnk_34;
            o->mUnk_2fe = p->mUnk_36;
            o->mUnk_300 = p->mUnk_38_0;
            o->mUnk_314 = func_020b11c4();
            func_020b11e8(q->mUnk_08_19 << 16, 100);
            o->mUnk_2f4_5 = q->mUnk_0c_0;
            o->mUnk_2e8 = b->mUnk_34;
            o->mUnk_2ea = b->mUnk_36;
            o->mUnk_2ec = b->mUnk_38;
            o->mUnk_2d4 = o->mUnk_314;
            o->mUnk_2d0 = o->mUnk_2d4;
            o->mUnk_2cc = o->mUnk_2d0;
            func_0206d444(o);
            func_0206e25c(o);
            o->mUnk_328 = b->mUnk_42;
            o->mUnk_32a = 0;
            o->mUnk_32c = b->mUnk_48;
            b->mUnk_48 = 0;
            o->mUnk_330 = b->mUnk_44;
            b->mUnk_44 = 0xffff;
            o->mUnk_334 = 0;
            o->mUnk_336 = q->mUnk_08_0;
            o->mUnk_337_0 = p->mUnk_00_11;
            o->mUnk_337_4 = p->mUnk_00_15;
            o->mUnk_338_0 = p->mUnk_2f;
            o->mUnk_308 = p->mUnk_08 << 9;
            o->mUnk_30a = -(p->mUnk_0a << 9);
            o->mUnk_339_0 = 1;
            o->mUnk_339_3 = 0;
            o->mUnk_33a_0 = q->mUnk_12_0;
            o->mUnk_2e4 = func_020b11c4();
            t = b->mUnk_3d_4;
            if (t != 6) {
                o->mUnk_33a_3 = t;
            } else {
                t = q->mUnk_12_4;
                o->mUnk_33a_3 = t;
            }
            o->mUnk_33b_0 = q->mUnk_13_0;
            o->mUnk_33c = q->mUnk_13_4;
            if ((q->mUnk_00_28 & 1) != 0) {
                o->mUnk_33a_7 = 1;
            } else {
                o->mUnk_33a_7 = 0;
            }
            if ((q->mUnk_00_28 & 2) != 0) {
                o->mUnk_33a_6 = 1;
            } else {
                o->mUnk_33a_6 = 0;
            }
            if ((q->mUnk_00_28 & 8) != 0) {
                o->mUnk_33b_7 = 1;
            } else {
                o->mUnk_33b_7 = 0;
            }
            if ((q->mUnk_00_28 & 4) != 0) {
                o->mUnk_33b_4 = 1;
            } else {
                o->mUnk_33b_4 = 0;
            }
            o->mUnk_33b_3 = b->mUnk_3e_6;
            o->mUnk_33b_5 = 0;
            if (b->mUnk_3e_7 != 0 || q->mUnk_08_31 != 0) {
                o->mUnk_33b_6 = 1;
            } else {
                o->mUnk_33b_6 = 0;
            }
            o->mUnk_33f_0 = b->mUnk_41_0;
            o->mUnk_33f_7 = b->mUnk_41_7;
            o->mUnk_33e = b->mUnk_40;
            func_0206e3f8(o, &a->mUnk_08);
            func_0206e430(o, &a->mUnk_0c);
            a->mUnk_1e--;
            o->mUnk_364 = (Unk020655e0D *) a;
            g = b->mUnk_50;
            o->mUnk_34c = (s32) g.mUnk_00;
            o->mUnk_350 = g.mUnk_04;
            if (b != 0) {
                o->mUnk_354 = b->mUnk_4c;
            } else {
                o->mUnk_354 = 0;
            }
            func_0206c508(o);
            func_0206b158(a, b, o);
            if (b->mUnk_3d_7 != 0) {
                func_0206c440(o, b->mUnk_30);
            } else if (func_02007818(&b->mUnk_50) != 0) {
                Unk02003260A *x = func_02007818(&b->mUnk_50) != 0 ? b->mUnk_50.mUnk_00 : 0;
                func_0206c2fc(o, x->mUnk_2a8[1], x->mUnk_404);
            }
            if (b->mUnk_3e_5 != 0) {
                o->mUnk_84 |= 1;
            }
            return o;
        }
    }
    if (b->mUnk_48 != 0) {
        func_0206f9cc(data_020f4720, b->mUnk_48, 0);
        b->mUnk_48 = 0;
    }
    return 0;
}
