#include "main/code_02000b88.h"
#include "main/code_02000f90.h"
#include "main/code_02001afc.h"
#include "main/code_02001184.h"
#include "main/code_0200140c.h"
#include "main/code_020b20e8.h"
#include "main/code_020b20b0.h"
#include "main/code_020b2760.h"
#include "main/code_020b2624.h"
#include "registers.h"
#include "main/code_020b0be8.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020b2690.h"
#include "main/code_02000d88.h"
#include "main/code_02000dd8.h"
#include "main/code_02000e10.h"
#include "main/code_020a2fb4.h"

#pragma thumb on

inline UnkStruct_02000dc8::UnkStruct_02000dc8() {}

inline UnkStruct_0200103c::UnkStruct_0200103c() {
    mUnk_04 = 0;
    mUnk_08 = 0;
    mUnk_0c = 0;
}

inline UnkStruct_02000d88::UnkStruct_02000d88() {
    mUnk_14 = 0;
    mUnk_18 = 0;
    mUnk_1c = 0;
}

inline UnkStruct_02000e10B::UnkStruct_02000e10B() {
    data_020f1864 = (Unk020b2690B *) this;
    mUnk_00 = 0;
}

inline UnkStruct_02000e10::UnkStruct_02000e10() {}

inline UnkStruct_02000ef0::UnkStruct_02000ef0(u32 *a, s32 b) : UnkStruct_02000d88(a, b) {}

inline UnkStruct_02000dd8::UnkStruct_02000dd8(u32 *a, s32 b) : UnkStruct_02000ef0(a, b) {
    mUnk_20 = 4;
    mUnk_21 = 0;
    mUnk_22 = 1;
    mUnk_23 = 0;
    func_020b2624(&mUnk_24, a, b);
    mUnk_2c = (s32) a;
    mUnk_30 = b;
}

inline UnkStruct_02001184::UnkStruct_02001184() {
    data_020f1860 = (s32) this;
}

inline UnkStruct_020011a4::UnkStruct_020011a4() {
    VBlankIntrWait();
}

// non-matching: frame, regs, order: sp adjustment is 24 instead of 32; the locals at [sp,#0] to [sp,#8] and the 16-byte
// struct at [sp,#12] are laid out 8 bytes lower; the mask at +0x3e uses r2 and r1 instead of r1 and r2; the vtable
// stores at +0xb8 use r1 and r0 instead of r0 and r1
void main() {
    u32 c;
    u32 b;
    u32 d2;
    Unk02000b88B a;
    a.mUnk_00 = 2;
    a.mUnk_04 = 3;
    a.mUnk_08 = -1;
    a.mUnk_0c = 1;
    static UnkStruct_02000e64 d(&a);
    reg_GX_POWCNT &= 0x7fff;
    u32 *e = func_020b0ef0(data_020f1870, 0);
    static UnkStruct_02000e10 f;
    static UnkStruct_02000dd8 g(e, func_020c7510(0, e));
    b = (u32) &g;
    c = func_0200140c((u32 *) data_020f1864, &b);
    static Unk020f187c h;
    static UnkStruct_020011a4 *i = new UnkStruct_020011a4;
    i->func_v2();
    d2 = c;
    func_0200140c((u32 *) data_020f1864, &d2);
}

#pragma thumb off
