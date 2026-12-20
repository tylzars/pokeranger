#include "main/code_020184c8.h"
#include "main/code_020147d4.h"
#include "main/code_02018000.h"
#include "main/code_02019000.h"
#include "main/code_020194b0.h"
#include "main/code_020d93b4.h"
#include "main/code_02017fd0.h"
#include "main/code_02015cb4.h"
#include "main/code_0201950c.h"
#include "main/code_02017b9c.h"
#include "main/code_02001afc.h"

#pragma thumb on

void func_02018830(Unk02017a30 *a, s32 b) {
    s32 i;
    a->mUnk_00 = b;
    a->mUnk_1c = 0x3000;
    a->mUnk_20 = 0;
    for (i = 0; i < 24; i++) {
        func_02017fd0((Unk02017fd0 *) &a->mUnk_24[i]);
    }
    func_0201665c(a);
}

void func_020186dc(Unk02017a30 *a, s32 b) {
    u16 t[6];
    a->mUnk_20 = 1;
    a->mUnk_24[0].mUnk_00 = 2;
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = 1;
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = 0;
    func_020d93b4(t, 12);
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[0] = t[0];
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[1] = t[1];
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[2] = t[2];
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[3] = t[3];
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[4] = t[4];
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00[5] = t[5];
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = a->mUnk_00;
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.x = a->mUnk_04.x;
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.y = a->mUnk_04.y;
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_18.mUnk_00.z = a->mUnk_04.z;
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = 0;
    a->mUnk_24[0].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 =
        func_02019ce8(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_00]);
    a->mUnk_24[0].mUnk_0c = 0;
    a->mUnk_24[0].mUnk_10 = 0;
    a->mUnk_24[0].mUnk_31 = 0;
    if (b != 0) {
        a->mUnk_20 = 2;
        a->mUnk_24[1].mUnk_00 = 1;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_00 =
            func_020194f4(data_020f18ac->mUnk_56ec + data_020f18ac->mUnk_56e6[a->mUnk_00]);
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = 1;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = 0;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.x = a->mUnk_04.x;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.y = a->mUnk_04.y;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_0c.mUnk_00.z = a->mUnk_04.z;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = 0;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = 0;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = 0;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = -1;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = -1;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = a->mUnk_00;
        a->mUnk_24[1].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = 0;
        a->mUnk_24[1].mUnk_34.mUnk_30 = 0;
        a->mUnk_24[1].mUnk_0e = 0xff00;
        a->mUnk_24[1].mUnk_0c = 0;
        a->mUnk_24[1].mUnk_10 = 0;
        a->mUnk_24[1].mUnk_31 = 0;
    }
}

// non-matching: frame, regs, order: the ==2 and ==1 bodies use a->mUnk_24[i] at r2 (muls r1 into r2) and one row base
// r3 vs the product spilled to [sp,#0] and reloaded; copy-loop counter spilled at [sp,#16] vs kept in r2; sp #36 vs #28
void func_020184c8(Unk02017a30 *a, Unk02014c24 *b) {
    u32 i;
    b->mUnk_0ec4.mUnk_000 = 1;
    b->mUnk_0ec4.mUnk_002 = a->mUnk_20;
    b->mUnk_0ec4.mUnk_004[0] = a->mUnk_04.x;
    b->mUnk_0ec4.mUnk_004[1] = a->mUnk_04.y;
    b->mUnk_0ec4.mUnk_004[2] = a->mUnk_04.z;
    b->mUnk_0ec4.mUnk_004[3] = a->mUnk_10.x;
    b->mUnk_0ec4.mUnk_004[4] = a->mUnk_10.y;
    b->mUnk_0ec4.mUnk_004[5] = a->mUnk_10.z;
    for (i = 0; i < a->mUnk_20; i++) {
        func_02017d88(&a->mUnk_24[i]);
        if (a->mUnk_24[i].mUnk_00 == 2) {
            Unk02017a30B *s = &a->mUnk_24[i];
            u16 *p;
            u16 *q;
            s32 j;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 1;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_04 = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_00;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_08 = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_04;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_0c = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_08;
            p = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_0c.mUnk_00;
            q = b->mUnk_0ec4.mUnk_rows[i].mUnk_10;
            for (j = 6; j != 0; j--) {
                *q++ = *p++;
            }
            b->mUnk_0ec4.mUnk_rows[i].mUnk_1c = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_18;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_28 = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_24;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_2c = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_30 = s->mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04;
        } else if (a->mUnk_24[i].mUnk_00 == 1) {
            b->mUnk_0ec4.mUnk_rows[i].mUnk_00 = 0;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_04w = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_00;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_08 = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_04;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_0c = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_10D = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.x = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.y = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_1c;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_1c.mUnk_00.z = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_20;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_00 = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_28b.mUnk_02 = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_00 = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_28;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_2cb.mUnk_02 = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2a;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_30 = a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2c;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_34 = a->mUnk_24[i].mUnk_34.mUnk_30;
            b->mUnk_0ec4.mUnk_rows[i].mUnk_35 = a->mUnk_24[i].mUnk_34.mUnk_31;
        }
        b->mUnk_0ec4.mUnk_rows[i].mUnk_38 = a->mUnk_24[i].mUnk_0c;
        b->mUnk_0ec4.mUnk_rows[i].mUnk_3a = a->mUnk_24[i].mUnk_0e;
        b->mUnk_0ec4.mUnk_rows[i].mUnk_3c = a->mUnk_24[i].mUnk_10;
        b->mUnk_0ec4.mUnk_rows[i].mUnk_01 = a->mUnk_24[i].mUnk_31;
    }
}
