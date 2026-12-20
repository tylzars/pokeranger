#include "main/code_0209abc0.h"
#include "main/code_0209a350.h"
#include "main/code_02098a8c.h"
#include "main/code_02098ad4.h"
#include "main/code_02099c90.h"
#include "main/code_02099cc0.h"
#include "main/code_02099bd8.h"
#include "main/code_02097f4c.h"
#include "main/code_02003260.h"
#include "main/code_020ad118.h"
#include "main/code_020b20e8.h"
#include "main/code_020b5214.h"
#include "main/code_020147d4.h"
#include "main/code_02088c34.h"
#include "main/code_02097ef0.h"
#include "main/code_0209a708.h"
#include "main/code_02085d20.h"

#pragma thumb on

// non-matching: size: the second argument of the call before the return is built as adds r1, r4, #0, cmp r4, #0, beq,
// adds r1, #28 (r4 plus 0x1c, skipped when r4 is 0); here it is one add of 0x1c; 4 bytes smaller
UnkStruct_0209a610 *func_0209accc(u8 a) {
    UnkStruct_020ad118 g;
    UnkStruct_0209a610 *e;
    Unk0209accc *p;
    u8 h;
    u8 i;
    u8 j;
    data_020f4758 = &data_020df1d8[a];
    e = (UnkStruct_0209a610 *) func_02098a8c((Unk02098a8c *) data_020f4754, a);
    if (e == 0) {
        e = new UnkStruct_0209a610(1, data_020f4758->mUnk_00, data_020f4758->mUnk_01, data_020f4758->mUnk_02,
                                   data_020f4758->mUnk_03);
        func_02099c90(e, data_020f4758->mUnk_04, data_020f4758->mUnk_05);
        p = data_020f4758;
        h = p->mUnk_06;
        i = p->mUnk_07;
        e->mUnk_57 = h;
        e->mUnk_58 = i;
        j = p->mUnk_08;
        if (j == 0) {
            e->mUnk_8e = j;
        }
        if (a != 7) {
            func_02099104(e, data_020f18ac->mUnk_0002);
        } else {
            func_02099104(e, p->mUnk_09);
        }
        e->mUnk_4c = a;
    } else {
        func_0209a350((Unk0209a350 *) e);
        e->func_v0();
    }
    func_02097f4c((Unk02097f4c *) data_020f474c, &e->mUnk_1c);
    return e;
}

UnkStruct_0209a610 *func_0209ac60(u8 a, s32 b, s32 c) {
    Unk02003260A *d = func_02003758(data_020f1884, b);
    UnkStruct_0209a610 *e = func_0209accc(a);
    if (d != 0) {
        if (d->vfunc_08() == 3 || d->vfunc_08() == 4) {
            func_02099bd8(e, 2);
        } else if (d->vfunc_24() == 0) {
            func_02099bd8(e, 0);
        } else {
            func_02099bd8(e, 1);
        }
    }
    func_02099e20(e, c);
    return e;
}

UnkStruct_0209a610 *func_0209ac38(u8 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    UnkStruct_0209a610 *g = func_0209accc(a);
    g->mUnk_1c.mUnk_08 = c;
    g->mUnk_1c.mUnk_0a = d;
    g->mUnk_1c.mUnk_10 = e;
    g->mUnk_1c.mUnk_14 = f;
    func_02099e20(g, b);
    return g;
}

s32 func_0209ac08(u8 a) {
    Unk02098a8cB *b = func_02098a8c((Unk02098a8c *) data_020f4754, a);
    if (b != 0) {
        if ((b->mUnk_4d & 8) > 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

void func_0209abe0(u8 a) {
    Unk02098a8cB *b = func_02098a8c((Unk02098a8c *) data_020f4754, a);
    if (b != 0) {
        b->mUnk_4d |= 7;
    }
}

s32 func_0209abc0(u8 a) {
    if (func_02098a8c((Unk02098a8c *) data_020f4754, a) == 0) {
        return 1;
    }
    return 0;
}

#pragma thumb off
