#include "main/code_02001418.h"
#include "main/code_0201dba4.h"
#include "main/code_02000f90.h"
#include "main/hsn.h"
#include "main/code_02001650.h"
#include "main/code_02001afc.h"
#include "main/code_020346f0.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "touch_panel_sampling.h"
#include "main/code_02001184.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_020b27dc.h"
#include "main/code_02007bc4.h"
#include "main/code_020a2fb4.h"
#include "main/code_0201f8d4.h"
#include "main/code_020b7ce0.h"

HSN::ControllerStd *data_020f1874;

#pragma thumb on

Unk020011fc::~Unk020011fc() {
    Unk020f500c *b = mUnk_00;
    if (b != 0) {
        ReleaseSound(b);
        ::operator delete(b);
    }
    func_020b20b0(mUnk_146e0);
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
    UpdateDemoPen(data_020f1878);
    UpdateInputStates(data_020f1878, 30, a, &a[3]);
    func_0201e8d0(data_020f18c8);
    return 0;
}

void Mode::func_v119() {}

void func_02001494(Unk020011fc *a) {
    if (a->mUnk_cc.mUnk_00064 != 0) {
        a->mUnk_cc.mUnk_00064->func_v119();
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

s32 HSN::ObjLinkM<HSN::HeapBase>::func_v2() {
    if (mUnk_08 != 0 || mUnk_0c != 0 || mUnk_04->mUnk_08 == this) {
        return 1;
    }
    return 0;
}

#pragma thumb off
