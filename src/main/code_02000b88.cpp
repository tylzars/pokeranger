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
#include "main/code_0209b0fc.h"
#include "main/code_020b2690.h"
#include "main/code_02000d88.h"
#include "main/code_02000dd8.h"
#include "main/code_020a2fb4.h"
#include "main/code_02006e80.h"
#include "main/code_02001418.h"
#include "main/code_0206fd84.h"
#include "code_020c39b8.h"
#include "power_management_commands.h"
#include "arena_cache_init_2.h"
#include "main/code_020b5504.h"
#include "main/code_020b7ce0.h"

static const s32 data_02000b88_a[4] = {0xc00, -0xc00, -0x1000, 0x1000};

struct Unk02000b88F {
    /* 00 */ s32 mUnk_00;
    /* 04 */ const char *mUnk_04;
    /* 08 */ const char *mUnk_08;
    /* 0c */ u8 mUnk_0c;
    /* 0d */ u8 mUnk_0d;
};

static Unk02000b88F data_02000b88_b[1] = {{0, "font10x11.dat", "ptbl10x11.dat", 10, 14}};

inline char *func_020e3ec4_inline(s32 a) {
    static char *gAnchorStems[17] = {
        "normal", "kakutou", "doku",  "jimen", "hikou", "musi", "iwa",    "normal", "normal",
        "honoo",  "mizu",    "denki", "kusa",  "koori", "esp",  "normal", "aku",
    };
    return gAnchorStems[a];
}

inline s32 func_020dc684_inline(s32 a) {
    static const u8 gFlashPaletteNumbers[18] = {0, 0, 1, 0, 2, 0, 0, 3, 0, 4, 5, 6, 7, 8, 9, 0, 10, 0};
    return gFlashPaletteNumbers[a];
}

static const s32 data_02000b88_c[3] = {0};

#pragma push
#pragma thumb off

inline HSN::InitializeStd::~InitializeStd() {}

#pragma pop

#define SOFT_RESET_KEYS 0x30c

namespace HSN {

template <> class Singleton<MainLoop<Game> > {
public:
    Singleton() {
        gMainLoop = (MainLoop<Game> *) this;
    }
    ~Singleton() {
        gMainLoop = 0;
    }
};

// Each pass builds the game system, runs its frames, then deletes it; also handles soft reset and the closed lid.
template <class T> void MainLoop<T>::RunGameMainLoop() {
    u32 resetArmed = FALSE;
    u32 lcdOff = FALSE;
    u32 zeroArmed = 0;
    u32 resetParameter = 0;
    u32 zeroLcdOff = 0;
    u32 zeroPower = 0;
    u32 zeroSleepArg = 0;
    T *system;
    while (1) {
        system = new T;
        while (1) {
            G3X_Reset();
            if (gTextureVramMgr != NULL) {
                FreeDelayedVramRefs(gTextureVramMgr);
            }
            if (UpdateGameSystem(system) != 0) {
                break;
            }
            DrawGameSystem(system);
            enum Unk020011fcA { Unk020011fcA_0 };
            Unk020011fcA swapHighBit = (Unk020011fcA) system->mUnk_146e8;
            reg_G3_SWAP_BUFFERS = system->mUnk_146e4 | (swapHighBit << 1);
            if (gSound != NULL) {
                UpdateSound();
            }
            if (resetArmed != 0) {
                if (((u16) (((reg_PAD_KEYINPUT | ((OSSystemWork *) 0x027ffc00)->mButtonXY) ^ 0x2fff) & 0x2fff) &
                     SOFT_RESET_KEYS) == SOFT_RESET_KEYS &&
                    IsResetAllowed(system) != 0) {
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
                if (IsSleepAllowed(system) != 0) {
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
        delete system;
    }
}

} // namespace HSN

#pragma thumb on

class GameMainLoop : public HSN::MainLoop<Game> {
public:
    GameMainLoop() {
        VBlankIntrWait();
    }
    virtual ~GameMainLoop() {}
};

s32 func_02000ec0() {
    return 0;
}

void main() {
    HeapView *previousHeap;
    HeapView *newHeap;
    HeapView *previousHeapCopy;
    InitializeParams params;
    params.mExtraHeapCount = 2;
    params.mGxDmaNo = 3;
    params.mFsDmaNo = -1;
    params.mLoadsFileTable = 1;
    static HSN::InitializeStd initialize(&params);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    u32 *buffer = AllocMainArenaRegion(gArenaHeaps, 0);
    static UnkStruct_02000e10 heapMgr;
    static HSN::HeapExp gameHeap(buffer, GetAllocSize(0, buffer));
    newHeap = (HeapView *) &gameHeap;
    previousHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &newHeap);
    static SaveFileMgr saveFileMgr;
    static GameMainLoop *mainLoop = new GameMainLoop;
    mainLoop->RunGameMainLoop();
    previousHeapCopy = *(HeapView **) &previousHeap;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &previousHeapCopy);
}
