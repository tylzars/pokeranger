#include "main/code_02006e80.h"
#include "main/code_02001184.h"
#include "main/code_02000f90.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_02001418.h"
#include "main/code_0206fd84.h"
#include "code_020c39b8.h"
#include "power_management_commands.h"
#include "registers.h"
#include "arena_cache_init_2.h"
#include "main/code_0209b0fc.h"
#include "main/code_020b5504.h"
#include "main/code_020a2fb4.h"
#include "main/code_02000b88.h"
#include "main/code_020b7ce0.h"

#pragma thumb on
#define SOFT_RESET_KEYS 0x30c

inline UnkStruct_02001184::~UnkStruct_02001184() {
    gMainLoop = 0;
}

inline GameMainLoop::~GameMainLoop() {}

// Each pass builds the game system, runs its frames, then deletes it; also handles soft reset and the closed lid.
void RunGameMainLoop() {
    u32 resetArmed = FALSE;
    u32 lcdOff = FALSE;
    u32 zeroArmed = 0;
    u32 resetParameter = 0;
    u32 zeroLcdOff = 0;
    u32 zeroPower = 0;
    u32 zeroSleepArg = 0;
    GameSystem *system;
    while (1) {
        system = ::new (::operator new(0x146ec)) GameSystem();
        while (1) {
            G3X_Reset();
            if (gTextureVramMgr != NULL) {
                FreeDelayedVramRefs(gTextureVramMgr);
            }
            if (func_020014c0(system) != 0) {
                break;
            }
            func_02001494(system);
            enum Unk020011fcA { Unk020011fcA_0 };
            Unk020011fcA swapHighBit = (Unk020011fcA) system->mUnk_146e8;
            reg_G3_SWAP_BUFFERS = system->mUnk_146e4 | (swapHighBit << 1);
            if (data_020f500c != NULL) {
                UpdateSound();
            }
            if (resetArmed != 0) {
                if (((u16) (((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff) &
                     SOFT_RESET_KEYS) == SOFT_RESET_KEYS &&
                    func_02001464(system) != 0) {
                    if (system->mResetCallback != NULL) {
                        system->mResetCallback();
                    }
                    StopDmaSendPxiThenWaitForReset(resetParameter);
                } else {
                    resetArmed = zeroArmed;
                }
            } else {
                if (((u16) (((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff) &
                     SOFT_RESET_KEYS) != SOFT_RESET_KEYS) {
                    resetArmed = TRUE;
                }
            }
            if (((((OSSystemWork *) 0x027ffc00)->mButtonXY & PAD_DETECT_FOLD_MASK) >> 15) != 0) {
                if (func_02001434(system) != 0) {
                    PM_GoSleepMode(12, zeroSleepArg, zeroSleepArg);
                } else {
                    PM_SetLCDPower(zeroPower);
                    lcdOff = TRUE;
                }
            } else if (lcdOff != 0) {
                if (PM_SetLCDPower(1) != 0) {
                    lcdOff = zeroLcdOff;
                }
            }
            VBlankIntrWait();
            NopAfterVBlankWait();
        }
        if (system != NULL) {
            system->~GameSystem();
            ::operator delete(system);
        }
    }
}

static void DestructMainLoop(UnkStruct_02001184 *mainLoop) {
    mainLoop->~UnkStruct_02001184();
}

static void DeleteGameMainLoop(GameMainLoop *mainLoop) {
    delete mainLoop;
}

static void DestructGameMainLoop(GameMainLoop *mainLoop) {
    mainLoop->~GameMainLoop();
}

static void DeleteMainLoop(UnkStruct_02001184 *mainLoop) {
    delete mainLoop;
}

#pragma thumb off
