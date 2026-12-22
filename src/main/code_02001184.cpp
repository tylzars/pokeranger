#include "main/code_02006e80.h"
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

inline UnkStruct_02001184::~UnkStruct_02001184() {
    data_020f1860 = 0;
}

inline GameMainLoop::~GameMainLoop() {}

void func_020011fc() {
    u32 v0 = 0;
    u32 r5 = 0;
    u32 v8 = 0;
    u32 v4 = 0;
    u32 v20 = 0;
    u32 v16 = 0;
    u32 v12 = 0;
    Unk020011fc *p;
    while (1) {
        p = ::new ((void *) ::operator new(0x146ec)) Unk020011fc();
        while (1) {
            G3X_Reset();
            if (data_020f5004 != 0) {
                func_020b5530();
            }
            if (func_020014c0(p) != 0) {
                break;
            }
            func_02001494(p);
            enum Unk020011fcA { Unk020011fcA_0 };
            Unk020011fcA g = (Unk020011fcA) p->mUnk_146e8;
            reg_G3_SWAP_BUFFERS = p->mUnk_146e4 | ((u32) g << 1);
            if (data_020f500c != 0) {
                func_020b7df0();
            }
            if (v0 != 0) {
                if (((u16) (((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff) &
                     0x30c) == 0x30c &&
                    func_02001464(p) != 0) {
                    if (p->mUnk_146dc != 0) {
                        p->mUnk_146dc();
                    }
                    StopDmaSendPxiThenWaitForReset(v4);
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
            p->~Unk020011fc();
            ::operator delete(p);
        }
    }
}

static void func_020011e8_inline(UnkStruct_02001184 *a) {
    a->~UnkStruct_02001184();
}

static void func_020011c0_inline(GameMainLoop *a) {
    delete a;
}

static void func_020011a4_inline(GameMainLoop *a) {
    a->~GameMainLoop();
}

static void func_02001184_inline(UnkStruct_02001184 *a) {
    delete a;
}

#pragma thumb off
