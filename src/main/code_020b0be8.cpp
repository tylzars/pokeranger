#include "main/code_020b0be8.h"
#include "main/code_020b2c1c.h"
#include "main/code_020b46fc.h"
#include "main/code_02006e80.h"
#include "main/code_020b27dc.h"
#include "main/code_020b494c.h"
#include "main/code_020b5a14.h"
#include "main/code_020b5a58.h"
#include "registers.h"
#include "vram_bank_display_setup.h"
#include "code_020c20d8.h"
#include "code_020c273c.h"
#include "cpu_copy_fill.h"
#include "arena_cache_init_2.h"
#include "code_020c7350.h"
#include "code_020c7d94.h"
#include "main/code_02000b88.h"
#include "main/code_020b6714.h"
#include "main/code_02000e10.h"
#include "main/code_020b1064.h"
#include "code_020c1ed8.h"
#include "code_020c22f0.h"
#include "code_020c7040.h"
#include "code_020c7530.h"
#include "code_020c76dc.h"
#include "code_020cbec0.h"

#pragma thumb on

#pragma optimization_level 0
void func_020b104c(void *a) {
    void *l = OS_GetArenaLo(ARENA_SLOT_MAIN_RAM);
    void *h = OS_GetArenaHi(ARENA_SLOT_MAIN_RAM);
}

#pragma optimization_level 0
void func_020b1018(void *a, Unk020b0e6cB *b, OSArenaId c, u32 d, ...) {
    b->mUnk_08 = c;
    b->mUnk_00 = OS_AllocFromArenaLo(c, d, 32);
    b->mUnk_04 = func_020c76dc(c, b->mUnk_00, (u8 *) b->mUnk_00 + d);
}

#pragma optimization_level 0
static inline Unk020b0e6cB *func_020b0fa4_inline(void) {
    return data_020f1870;
}

void func_020b0fa4(Unk020b0e6cB *a, u32 b, ...) {
    void *r;
    func_020b104c(a);
    OS_SetArenaLo(ARENA_SLOT_MAIN_RAM, r = func_020c777c(ARENA_SLOT_MAIN_RAM, OS_GetArenaLo(ARENA_SLOT_MAIN_RAM),
                                                         OS_GetArenaHi(ARENA_SLOT_MAIN_RAM), b + 2));
    func_020b1018(a, a, ARENA_SLOT_MAIN_RAM, 0x13000);
    func_020b1018(a, a + 1, ARENA_SLOT_MAIN_RAM, 0x28c0);
    func_020c7838(ARENA_SLOT_MAIN_RAM, func_020b0fa4_inline()[1].mUnk_04);
    func_020b104c(a);
}

#pragma optimization_level 0
s32 func_020b0f78(void *a, OSArenaId b, u32 c, ...) {
    void *p = OS_AllocFromArenaLo(b, c, 32);
    s32 r = func_020c76dc(b, p, (u8 *) p + c);
    return r;
}

#pragma optimization_level 0
u32 *func_020b0f08(Unk020b0e6cB *a, u32 b, OSArenaId c, ...) {
    void *p;
    u32 t;
    s32 h;
    u32 *q;
    u32 i;
    if (b == 0) {
        t = (u32) OS_GetArenaHi(c) - (u32) OS_GetArenaLo(c);
        b = t - 0x4c;
    } else {
        t = b + 0x4c;
    }
    h = func_020b0f78(a, c, t);
    p = func_020c78e8(c, h, b);
    q = (u32 *) p;
    for (i = 0; i < b / 4; i++) {
        q[i] = 0xffff0000;
    }
    return (u32 *) p;
}

#pragma optimization_level 0
u32 *func_020b0ef0(Unk020b0e6cB *a, u32 b, ...) {
    return func_020b0f08(a, b, ARENA_SLOT_MAIN_RAM);
}

#pragma optimization_level 0
// non-matching: size: the two conditional branches after the calls (cmp r0, #0 with bne.n to the next instruction; cmp
// r0, #0 with blt.n then b.n, both to the next instruction) are missing; 14 words smaller
void *func_020b0e98(Unk020b0e6cB *a, s32 b, s32 c, ...) {
    void *h = func_020c78e8(a[b].mUnk_08, a[b].mUnk_04, c);
    if (h == 0) {
    }
    s32 x = func_020c7530(a[b].mUnk_08, a[b].mUnk_04);
    if (x >= 0) {
    } else {
    }
    return h;
}

#pragma optimization_level 0
void func_020b0e6c(Unk020b0e6cB *a, s32 b, void *c, ...) {
    func_020c7874(a[b].mUnk_08, a[b].mUnk_04, c);
}

#pragma optimization_level 0
void *func_020b0e4c(s32 a, s32 b, ...) {
    return func_020b0e98(data_020f1870, b, a);
}

void func_020b0e14() {
    func_020c7040();
    OS_InitTick();
    OS_InitAlarm();
    RTC_Init();
    GX_Init();
    func_020c1ed8();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= 0xfffeffff;
}

#pragma optimization_level 0
void func_020b0dc0() {
    vu32 c;
    vu32 a;
    vu32 b;
    GX_SetBankForLCDC(0x1ff);
    a = 0;
    MIi_CpuClearFast(a, (void *) HW_LCDC_VRAM_A, 0xa4000);
    func_020c2388();
    c = 0xc0;
    MIi_CpuClearFast(c, (void *) HW_OAM, 0x400);
    b = 0;
    MIi_CpuClearFast(b, (void *) HW_BG_PLTT, 0x400);
}

#pragma optimization_level 0
// non-matching: regs: the store of this to data_020f1868 comes after the vtable store, not before it
UnkStruct_02000f90::UnkStruct_02000f90(Unk02000b88B *a) {
    data_020f1868 = this;
    data_020f1870 = mUnk_04;
    func_020b4988((s32) &mUnk_1c);
    data_020f186c = &mUnk_20;
    func_020b2e34(&mUnk_24);
    func_020b0d20();
    if (a->mUnk_04 != -1) {
        func_020c1edc(a->mUnk_04);
    } else {
        func_020c1edc(-1);
    }
    func_020b0fa4(mUnk_04, a->mUnk_00);
}

#pragma optimization_level 0
void UnkStruct_02000f90::func_020b0d20() {
    func_020b0e14();
    func_020b0dc0();
    func_020b10c0(&mUnk_20);
    func_020b494c(&mUnk_1c);
    u32 l = OS_GetLockID();
    mUnk_34 = l;
    func_020b2e10(&mUnk_24);
}

#pragma optimization_level 0
// non-matching: regs: this is kept in r5 and the parameter in r4, not r4 and r5; every use of the two is swapped
UnkStruct_02000e64::UnkStruct_02000e64(Unk02000b88B *a) : UnkStruct_02000f90(a) {
    func_020b0c68();
    if (a->mUnk_0c != 0) {
        func_020b46fc((Unk020b46fc *) mUnk_40);
    }
    if (a->mUnk_08 != -1) {
        func_020cbec0(a->mUnk_08);
    }
}

#pragma optimization_level 4
// non-matching: size: one movs r1, #0 is shared by the four stores where the other side repeats movs r1, #0 before
// each; the pool load of the size comes at +0x2c, not before the call; 4 bytes smaller
void UnkStruct_02000e64::func_020b0c68() {
    void *r;
    r = func_020b0e4c(0x48, 0);
    if (r != 0) {
        r = ::new (r) UnkStruct_020b28d8();
    }
    mUnk_3c = r;
    r = func_020b0e4c(4, 0);
    if (r != 0) {
        r = func_020b4734((Unk020b4734 *) r, -1);
    }
    mUnk_40 = r;
    Unk020b6714 *m = (Unk020b6714 *) func_020b0e4c(0x300c, 0);
    if (m != 0) {
        m->mUnk_00 = 0;
        m->mUnk_01 = 0;
        m->mUnk_04 = 0;
        m->mUnk_08 = 0;
        data_020f5008 = m;
    }
    mUnk_44 = m;
    r = func_020b0e4c(0x38, 0);
    if (r != 0) {
        r = func_020b4878((Unk020b4780 *) r);
    }
    mUnk_4c = r;
    mUnk_38 = 0;
    func_02000fe0();
}

#pragma optimization_level 0
// non-matching: size, frame: the local at [sp, #0] and the value read through add r0, sp, #0 differ; push list has r4
// only and sub sp, #8 where this has r4, r5 and sub sp, #4; the second null test is on the member value before the
// store to the local
void UnkStruct_02000e64::func_020b0c2c() {
    if (mUnk_38 != 0) {
        void *p = mUnk_38;
        if (p != 0) {
            func_020b5a14((Unk020b5504 *) p);
            func_020b20cc(p);
        }
    }
    Unk020b5504 *r = (Unk020b5504 *) func_020b0e4c(0x2844, 1);
    if (r != 0) {
        r = func_020b5a58(r);
    }
    mUnk_38 = r;
}

inline UnkStruct_02000f90::~UnkStruct_02000f90() {
    data_020f186c = 0;
    func_020b4974(&mUnk_1c);
    data_020f1870 = 0;
    data_020f1868 = 0;
}

UnkStruct_02000e64::~UnkStruct_02000e64() {}

#pragma thumb off
