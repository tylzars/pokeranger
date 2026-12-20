#include "main/code_02001184.h"
#include "main/code_02000f90.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02001418.h"
#include "main/code_02074ad4.h"
#include "main/code_02001fb0.h"
#include "code_020c39b8.h"
#include "power_management_commands.h"
#include "registers.h"
#include "arena_cache_init_2.h"
#include "main/code_0209b118.h"
#include "main/code_0209b1a4.h"
#include "main/code_020b567c.h"
#include "main/code_020a2fb4.h"
#include "main/code_02000b88.h"
#include "main/code_020b7ce0.h"

#pragma thumb on

void func_020013bc(Unk02001378 *a) {
    Unk02001378 *b = a->mUnk_08;
    if (b == 0) {
        a->mUnk_04->mUnk_08 = a->mUnk_0c;
        Unk02001378B *c = a->mUnk_04;
        Unk02001378 *d = c->mUnk_08;
        if (d != 0) {
            d->mUnk_08 = 0;
        }
    } else {
        b->mUnk_0c = a->mUnk_0c;
    }
    Unk02001378 *e = a->mUnk_0c;
    if (e == 0) {
        a->mUnk_04->mUnk_0c = a->mUnk_08;
        Unk02001378B *f = a->mUnk_04;
        Unk02001378 *g = f->mUnk_0c;
        if (g != 0) {
            g->mUnk_0c = 0;
        }
    } else {
        e->mUnk_08 = a->mUnk_08;
    }
    a->mUnk_0c = 0;
    a->mUnk_08 = a->mUnk_0c;
    a->mUnk_04->mUnk_04--;
    a->mUnk_04 = 0;
}

void func_02001398(Unk02001378 *a, Unk02001378B *b) {
    a->mUnk_04 = b;
    if (b->mUnk_08 != 0) {
        a->mUnk_08 = b->mUnk_0c;
        b->mUnk_0c->mUnk_0c = a;
        b->mUnk_0c = a;
    } else {
        b->mUnk_0c = a;
        b->mUnk_08 = b->mUnk_0c;
    }
    b->mUnk_04++;
}

void func_02001378(Unk02001378 *a, Unk02001378B *b) {
    a->mUnk_04 = b;
    Unk02001378 *c = b->mUnk_08;
    if (c != 0) {
        a->mUnk_0c = c;
        b->mUnk_08->mUnk_08 = a;
        b->mUnk_08 = a;
    } else {
        b->mUnk_0c = a;
        b->mUnk_08 = b->mUnk_0c;
    }
    b->mUnk_04++;
}

void func_02001368(UnkStruct_0200103c *a, s32 b) {
    a->func_020010b4(b);
}

u32 func_02001364(Unk02001378B *a) {
    return (u32) a->mUnk_0c;
}

u32 func_02001360(Unk02001378B *a) {
    return (u32) a->mUnk_08;
}

// non-matching: size: the D0 copy this definition emits is 0x1c bytes (Thumb) where the function at its address is 0x30
// bytes (ARM)
UnkStruct_0200103c::~UnkStruct_0200103c() {
    func_020010b8();
}

// non-matching: size, frame: the zero stores to the stack locals at [sp,#12], [sp,#8], [sp,#4], [sp,#24], [sp,#20],
// [sp,#16] vs [sp,#8], [sp,#4], [sp,#20], [sp,#16], [sp,#12]; the first flag lives in r5 and the second in [sp,#0] vs
// the reverse (cmp r5, #0 vs ldr r0, [sp,#0] / cmp r0, #0); 4 bytes larger
void func_020011fc() {
    u32 r5 = 0;
    u32 v0 = r5;
    u32 v8 = r5;
    u32 v4 = r5;
    u32 v20 = r5;
    u32 v16 = r5;
    u32 v12 = r5;
    Unk020011fc *p;
    while (1) {
        p = (Unk020011fc *) func_020b2118(0x146ec);
        if (p != 0) {
            p = func_020015a4(p);
        }
        while (1) {
            G3X_Reset();
            if (data_020f5004 != 0) {
                func_020b5530();
            }
            if (func_020014c0() != 0) {
                break;
            }
            func_02001494(p);
            reg_G3_SWAP_BUFFERS = p->mUnk_146e4 | (p->mUnk_146e8 << 1);
            if (data_020f500c != 0) {
                func_020b7df0();
            }
            if (v0 != 0) {
                if (((u16) (((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff) &
                     0x30c) == 0x30c) {
                    if (func_02001464(p) != 0) {
                        if (p->mUnk_146dc != 0) {
                            p->mUnk_146dc();
                        }
                        StopDmaSendPxiThenWaitForReset(v4);
                    } else {
                        v0 = v8;
                    }
                } else {
                    v0 = v8;
                }
            } else {
                if (((u16) (((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff) &
                     0x30c) != 0x30c) {
                    v0 = 1;
                }
            }
            if (((((OSSystemWork *) 0x027ffc00)->mButtonXY & 0x8000) >> 15) != 0) {
                if (func_02001434(p) != 0) {
                    PM_GoSleepMode(12, v12, v12);
                } else {
                    PM_SetLCDPower(v16);
                    r5 = 1;
                }
            } else if (r5 != 0) {
                if (PM_SetLCDPower(1) != 0) {
                    r5 = v20;
                }
            }
            VBlankIntrWait();
            func_020b1178();
        }
        if (p != 0) {
            func_02001568(p);
            func_020b20cc(p);
        }
    }
}

// non-matching: size: the D1 copy is 8 bytes smaller (0x14 vs 0x1c) and the D0 copy 12 bytes smaller (0x1c vs
// 0x28); both call UnkStruct_02001184 D2 with bl instead of storing the vtable and data_020f1860 inline
UnkStruct_020011a4::~UnkStruct_020011a4() {}

UnkStruct_02001184::~UnkStruct_02001184() {
    data_020f1860 = 0;
}

#pragma thumb off
