#include "main/code_020b0be8.h"
#include "main/code_02000f90.h"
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
#include "main/code_020b6508.h"
#include "main/code_02000dd8.h"
#include "main/code_020b1064.h"
#include "code_020c1ed8.h"
#include "code_020c22f0.h"
#include "code_020c7040.h"
#include "code_020c7530.h"
#include "code_020c76dc.h"
#include "code_020cbec0.h"

Unk020f4fd0 *data_020f4fd0;

#pragma thumb on

#pragma optimization_level 0

void func_020b104c(void *a) {
    void *l = OS_GetArenaLo(ARENA_SLOT_MAIN_RAM);
    void *h = OS_GetArenaHi(ARENA_SLOT_MAIN_RAM);
}

void func_020b1018(void *a, Unk020b0e6cB *b, OSArenaId c, u32 d, ...) {
    b->mUnk_08 = c;
    b->mUnk_00 = OS_AllocFromArenaLo(c, d, 32);
    b->mUnk_04 = OS_CreateHeap(c, b->mUnk_00, (u8 *) b->mUnk_00 + d);
}

static inline Unk020b0e6cB *func_020b0fa4_inline(void) {
    return data_020f1870;
}

void func_020b0fa4(Unk020b0e6cB *a, u32 b, ...) {
    void *r;
    func_020b104c(a);
    OS_SetArenaLo(ARENA_SLOT_MAIN_RAM, r = OS_InitAlloc(ARENA_SLOT_MAIN_RAM, OS_GetArenaLo(ARENA_SLOT_MAIN_RAM),
                                                        OS_GetArenaHi(ARENA_SLOT_MAIN_RAM), b + 2));
    func_020b1018(a, a, ARENA_SLOT_MAIN_RAM, 0x13000);
    func_020b1018(a, a + 1, ARENA_SLOT_MAIN_RAM, 0x28c0);
    OS_SetCurrentHeap(ARENA_SLOT_MAIN_RAM, func_020b0fa4_inline()[1].mUnk_04);
    func_020b104c(a);
}

s32 func_020b0f78(void *a, OSArenaId b, u32 c, ...) {
    void *p = OS_AllocFromArenaLo(b, c, 32);
    s32 r = OS_CreateHeap(b, p, (u8 *) p + c);
    return r;
}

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
    p = OS_AllocFromHeap(c, h, b);
    q = (u32 *) p;
    for (i = 0; i < b / 4; i++) {
        q[i] = 0xffff0000;
    }
    return (u32 *) p;
}

u32 *func_020b0ef0(Unk020b0e6cB *a, u32 b, ...) {
    return func_020b0f08(a, b, ARENA_SLOT_MAIN_RAM);
}

void *func_020b0e98(Unk020b0e6cB *a, s32 b, s32 c, ...) {
    void *h = OS_AllocFromHeap(a[b].mUnk_08, a[b].mUnk_04, c);
    if (h == 0) {
        0;
    }
    s32 x = CheckHeap(a[b].mUnk_08, a[b].mUnk_04);
    if (x >= 0) {
        0;
    } else {
        0;
    }
    return h;
}

void func_020b0e6c(Unk020b0e6cB *a, s32 b, void *c, ...) {
    OS_FreeToHeap(a[b].mUnk_08, a[b].mUnk_04, c);
}

void *func_020b0e4c(s32 a, s32 b, ...) {
    return func_020b0e98(data_020f1870, b, a);
}

void func_020b0e14() {
    InitOs();
    OS_InitTick();
    OS_InitAlarm();
    RTC_Init();
    GX_Init();
    NopFixedPoint();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= 0xfffeffff;
}

void func_020b0dc0() {
    vu32 c;
    vu32 a;
    vu32 b;
    GX_SetBankForLCDC(0x1ff);
    a = 0;
    MIi_CpuClearFast(a, (void *) HW_LCDC_VRAM_A, 0xa4000);
    DisableBankForLCDC();
    c = 0xc0;
    MIi_CpuClearFast(c, (void *) HW_OAM, 0x400);
    b = 0;
    MIi_CpuClearFast(b, (void *) HW_BG_PLTT, 0x400);
}

HSN::Initialize::Initialize(Unk02000b88B *a) {
    data_020f1870 = mUnk_04;
    SetExceptionHandlerPointer((s32) &mUnk_1c);
    data_020f186c = &mUnk_20;
    InitCardBackup(&mUnk_24);
    func_020b0d20();
    if (a->mUnk_04 != -1) {
        SetGxDmaChannel(a->mUnk_04);
    } else {
        SetGxDmaChannel(-1);
    }
    func_020b0fa4(mUnk_04, a->mUnk_00);
}

void HSN::Initialize::func_020b0d20() {
    func_020b0e14();
    func_020b0dc0();
    InitVBlankIntr(&mUnk_20);
    InstallExceptionHandler(&mUnk_1c);
    u32 l = OS_GetLockID();
    mUnk_34 = l;
    SetupCardBackup(&mUnk_24);
}

static inline s32 func_020b0ce0_inline(const Unk02000b88B *a) {
    return a->mUnk_08;
}

HSN::InitializeStd::InitializeStd(Unk02000b88B *a) : Initialize(a) {
    func_020b0c68();
    if (a->mUnk_0c != 0) {
        LoadFileSystemTable((FileSystemTable *) mUnk_40);
    }
    if (a->mUnk_08 != -1) {
        SetDefaultFsDma(func_020b0ce0_inline(a));
    }
}

void HSN::InitializeStd::func_020b0c68() {
    mUnk_3c = new (0) HSN::ControllerStd();
    mUnk_40 = new (0) FileSystem(-1);
    mUnk_44 = new (0) CallQueue();
    mUnk_4c = new (0) Microphone();
    mUnk_38 = 0;
    func_02000fe0();
}

void HSN::InitializeStd::func_02000fe0() {
    if (mUnk_38 != 0) {
        delete mUnk_38;
    }
    mUnk_38 = new (1) TextureVramMgr();
}

inline HSN::Initialize::~Initialize() {
    data_020f186c = 0;
    ClearExceptionHandlerPointer(&mUnk_1c);
    data_020f1870 = 0;
    data_020f1868 = 0;
}

inline HSN::InitializeStd::~InitializeStd() {}

#pragma thumb off
