#include "main/code_02001418.h"
#include "main/code_02000f90.h"
#include "main/code_02001650.h"
#include "main/code_02001afc.h"
#include "main/code_020346f0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "touch_panel_sampling.h"
#include "main/code_02001184.h"
#include "main/code_0204efa8.h"
#include "main/code_020519cc.h"
#include "main/code_02092d04.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020b27dc.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

Unk020011fc *func_02001568(Unk020011fc *a) {
    Unk020f500c *b = a->mUnk_00;
    if (b != 0) {
        func_020b7ec8(b);
        func_020b20cc(b);
    }
    func_020b20b0(a->mUnk_146e0);
    func_0201eb84(&a->mUnk_cc);
    a->mUnk_0c.~UnkStruct_020f1878();
    return a;
}

s32 func_020014c0(Unk020011fc *c) {
    u16 a[6];
    u16 *b;
    data_020f1874->func_v0();
    a[2] = data_020f1874->mUnk_16;
    a[0] = func_020b2948(&data_020f1874->mUnk_18);
    a[1] = func_020b2940(&data_020f1874->mUnk_18);
    if (func_020b2950(&data_020f1874->mUnk_18) != 0) {
        a[2] |= 0x4000;
    } else {
        a[2] &= ~0x4000;
    }
    b = &a[3];
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    a[3] = a[0];
    a[4] = a[1];
    a[5] = a[2];
    func_0200182c(data_020f1878);
    func_02001724(data_020f1878, 30, a, &a[3]);
    func_0201e8d0(data_020f18c8);
    return 0;
}

void func_020014bc() {}

void func_02001494(Unk020011fc *a) {
    if (a->mUnk_cc.mUnk_00064 != 0) {
        ((UnkStruct_020011fcB *) a->mUnk_cc.mUnk_00064)->vfunc_119();
    }
    func_0201f8d4(&a->mUnk_cc);
}

s32 func_02001464(Unk020011fc *a) {
    if (data_020f187c != 0) {
        if (func_02001d0c(data_020f187c) == 6) {
            return 0;
        }
    }
    if (a->mUnk_cc.mUnk_14604 == 0) {
        return 0;
    }
    return 1;
}

s32 func_02001434(Unk020011fc *a) {
    if (data_020f187c != 0) {
        if (func_02001d0c(data_020f187c) == 6) {
            return 0;
        }
    }
    if (a->mUnk_cc.mUnk_14605 == 0) {
        return 0;
    }
    return 1;
}

s32 UnkStruct_0200103c::func_v2() {
    if (mUnk_08 != 0 || mUnk_0c != 0 || mUnk_04->mUnk_08 == this) {
        return 1;
    }
    return 0;
}

#pragma thumb off
