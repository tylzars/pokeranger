#include "main/code_0201800c.h"
#include "main/code_020184c8.h"
#include "main/code_02019288.h"
#include "main/code_0201a104.h"
#include "main/code_02019218.h"
#include "main/code_020147d4.h"
#include "main/code_02016f20.h"
#include "main/code_02003260.h"
#include "main/code_0201b854.h"
#include "main/code_0201e754.h"
#include "main/code_020346f0.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_0201a654.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_02003e88.h"
#include "main/code_0201dba4.h"

#pragma thumb on

void func_0201800c(Unk020f18ac *a) {
    if (a->mUnk_56e4 == 0) {
        a->mUnk_56e6[0] = 0;
    } else {
        a->mUnk_56e6[0] = 1;
    }
}

void func_0201802c(u8 *a) {
    Unk0201802cA *p = (Unk0201802cA *) a;
    p->mUnk_00 = 60;
    p->mUnk_04 = 1;
    p->mUnk_08 = 254;
    p->mUnk_0c = 0;
    p->mUnk_10 = 43;
    p->mUnk_14 = 5;
    p->mUnk_18 = 0;
    p->mUnk_1c = 1;
    p->mUnk_20 = 19;
    p->mUnk_24 = 0;
    p->mUnk_28 = 4096;
}

// non-matching: size: 16 bytes smaller; no 16 byte stack frame, the stores of 0 to [sp+8], [sp+13] and [sp+12] and
// their reloads are folded into constants
void func_02018058(Unk020f18ac *a) {
    Unk0201800cD v;
    func_0201947c(a->mUnk_56ec + a->mUnk_56e4, 12);
    func_02018830(&a->mUnk_60dc[0], 0);
    func_020186dc(&a->mUnk_60dc[a->mUnk_56e4], 1);
    data_020f18b4->mUnk_002 = 0x1012;
    v.mUnk_00 = 0;
    v.mUnk_05 = 0;
    v.mUnk_04 = 0;
    a->mUnk_741c = 0x1012;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_00;
    a->mUnk_7428 = v.mUnk_04;
    a->mUnk_7429 = v.mUnk_05;
}

// non-matching: size: 16 bytes smaller; no 16 byte stack frame, the stores of 0 to [sp+8], [sp+13] and [sp+12] and
// their reloads are folded into constants
void func_020180f0(Unk020f18ac *a) {
    Unk0201800cD v;
    func_0201947c(a->mUnk_56ec + a->mUnk_56e4, 12);
    func_02018830(&a->mUnk_60dc[0], 0);
    func_020186dc(&a->mUnk_60dc[a->mUnk_56e4], 1);
    data_020f18b4->mUnk_002 = 0x1011;
    v.mUnk_00 = 0;
    v.mUnk_05 = 0;
    v.mUnk_04 = 0;
    a->mUnk_741c = 0x1011;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_00;
    a->mUnk_7428 = v.mUnk_04;
    a->mUnk_7429 = v.mUnk_05;
}

// non-matching: size: 16 bytes smaller; no 16 byte stack frame, the stores of 0 to [sp+8], [sp+13] and [sp+12] and
// their reloads are folded into constants
void func_02018188(Unk020f18ac *a) {
    Unk0201800cD v;
    func_0201947c(a->mUnk_56ec + a->mUnk_56e4, 12);
    func_02018830(&a->mUnk_60dc[0], 0);
    func_020186dc(&a->mUnk_60dc[a->mUnk_56e4], 0);
    data_020f18b4->mUnk_002 = 0x1010;
    func_0201e754(&data_020f18c8->mUnk_08);
    func_0201e590(&data_020f18c8->mUnk_08, 3);
    func_0201e590(&data_020f18c8->mUnk_08, 2);
    func_0201e584(&data_020f18c8->mUnk_08, 6);
    func_0201e578(&data_020f18c8->mUnk_08, 32);
    v.mUnk_00 = 0;
    v.mUnk_05 = 0;
    v.mUnk_04 = 0;
    a->mUnk_741c = 0x1010;
    a->mUnk_7420 = 0;
    a->mUnk_7424 = v.mUnk_00;
    a->mUnk_7428 = v.mUnk_04;
    a->mUnk_7429 = v.mUnk_05;
}

void func_02018260(Unk02017a30 *a) {
    func_0201a1b4(data_020f18b0, 0x13000000, 1);
    func_0201592c(a);
}

void func_02018280(Unk02017a30 *a) {
    u32 i;
    for (i = 0; i < a->mUnk_20; i++) {
        if (a->mUnk_24[i].mUnk_00 == 2) {
            if (a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 == 2) {
                func_020172b4(a, i);
                func_02018280(a);
                return;
            }
        } else if (a->mUnk_24[i].mUnk_00 == 1) {
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = 0;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = -1;
        }
    }
}

enum Unk020182c8A { Unk020182c8A_0 };
enum Unk020182c8B { Unk020182c8B_0 };

void func_020182c8(Unk02017a30 *a, Unk02014c24 *c) {
    u32 i;
    Unk0201800cE *b = (Unk0201800cE *) c;
    if (b->mUnk_ec4 == 0) {
        return;
    }
    a->mUnk_20 = b->mUnk_ec6;
    a->mUnk_04.x = b->mUnk_ec8.x;
    a->mUnk_04.y = b->mUnk_ec8.y;
    a->mUnk_04.z = b->mUnk_ec8.z;
    a->mUnk_10.x = b->mUnk_ed4.x;
    a->mUnk_10.y = b->mUnk_ed4.y;
    a->mUnk_10.z = b->mUnk_ed4.z;
    for (i = 0; i < a->mUnk_20; i++) {
        if (b->mUnk_ee0[i].mUnk_00 != 0) {
            a->mUnk_24[i].mUnk_00 = 2;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_00 = b->mUnk_ee0B[i].mUnk_04;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_04 = b->mUnk_ee0B[i].mUnk_08;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_08 = b->mUnk_ee0B[i].mUnk_0c;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_0c = b->mUnk_ee0B[i].mUnk_10;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_18 = b->mUnk_ee0B[i].mUnk_1c;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_24 = b->mUnk_ee0B[i].mUnk_28;
            Unk020182c8A x = (Unk020182c8A) b->mUnk_ee0B[i].mUnk_2c.mUnk_00;
            Unk020182c8B y = (Unk020182c8B) b->mUnk_ee0B[i].mUnk_2c.mUnk_04;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_00 = (s32) x;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00B.mUnk_28.mUnk_04 = (s32) y;
        } else {
            a->mUnk_24[i].mUnk_00 = 1;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_00 = b->mUnk_ee0[i].mUnk_04;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_04 = b->mUnk_ee0[i].mUnk_08;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_08 = b->mUnk_ee0[i].mUnk_0c;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_0c = b->mUnk_ee0[i].mUnk_10;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_18 = b->mUnk_ee0[i].mUnk_1c;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_1c = b->mUnk_ee0[i].mUnk_20;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_20 = b->mUnk_ee0[i].mUnk_24;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_24 = b->mUnk_ee0[i].mUnk_28;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_26 = b->mUnk_ee0[i].mUnk_2a;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_28 = b->mUnk_ee0[i].mUnk_2c;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2a = b->mUnk_ee0[i].mUnk_2e;
            a->mUnk_24[i].mUnk_34.mUnk_00.mUnk_00.mUnk_2c = b->mUnk_ee0[i].mUnk_30;
            a->mUnk_24[i].mUnk_34.mUnk_30 = b->mUnk_ee0[i].mUnk_34;
            a->mUnk_24[i].mUnk_34.mUnk_31 = b->mUnk_ee0[i].mUnk_35;
        }
        a->mUnk_24[i].mUnk_0c = b->mUnk_ee0[i].mUnk_38;
        a->mUnk_24[i].mUnk_0e = b->mUnk_ee0[i].mUnk_3a;
        a->mUnk_24[i].mUnk_10 = b->mUnk_ee0[i].mUnk_3c;
        a->mUnk_24[i].mUnk_31 = b->mUnk_ee0[i].mUnk_01;
    }
}
