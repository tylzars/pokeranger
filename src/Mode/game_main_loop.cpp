#include "Mode/game_main_loop.h"
#include "Memory/initialize_class_and_arena_heap.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Mode/sound_mgr_and_game.h"
#include "Memory/heap_swap.h"
#include "Memory/new_and_block_alloc.h"
#include "Memory/new_and_delete.h"
#include "Memory/heap_base.h"
#include "Memory/two_end_heap_init.h"
#include "registers.h"
#include "Memory/startup_memory_and_devices.h"
#include "Script/script_threads.h"
#include "Memory/heap_find_and_current_alloc.h"
#include "Memory/heap_base_class.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "types.h"
#include "Character/character_mgr.h"
#include "Character/character_handle_struct.h"
#include "Math/sin_cos.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Mode/game.h"
#include "Menu/menu_screens.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "power_management_commands.h"
#include "memory_arena_bounds_and_init.h"
#include "Graphics/texture_vram_mgr.h"
#include "Sound/sound_mgr.h"
#include "Capture/flash_palette_and_table_includes.h"
#include "Input/input_mgr_and_random_player_id.h"

#pragma push
#pragma thumb off

inline HSN::InitializeStd::~InitializeStd() {}

#pragma pop

#define SOFT_RESET_KEYS (KEY_SELECT | KEY_START | KEY_R | KEY_L)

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
            if (UpdateGameSystem(system) != FALSE) {
                break;
            }
            DrawGameSystem(system);
            EnumInt swapHighBit = (EnumInt) system->mSwapBuffersBit1;
            reg_G3_SWAP_BUFFERS = system->mSwapBuffersBit0 | (swapHighBit << 1);
            if (gSound != NULL) {
                UpdateSound();
            }
            if (resetArmed != 0) {
                if (((u16) (((reg_PAD_KEYINPUT | SYSTEM_WORK_PTR->mButtonXY) ^ 0x2fff) & 0x2fff) & SOFT_RESET_KEYS) ==
                        SOFT_RESET_KEYS &&
                    IsResetAllowed(system) != FALSE) {
                    if (system->mResetCallback != NULL) {
                        system->mResetCallback();
                    }
                    StopDmaSendPxiThenWaitForReset(resetParameter);
                } else {
                    resetArmed = zeroArmed;
                }
            } else {
                if (((u16) (((reg_PAD_KEYINPUT | SYSTEM_WORK_PTR->mButtonXY) ^ 0x2fff) & 0x2fff) & SOFT_RESET_KEYS) !=
                    SOFT_RESET_KEYS) {
                    resetArmed = TRUE;
                }
            }
            if (((SYSTEM_WORK_PTR->mButtonXY & PAD_DETECT_FOLD_MASK) >> 15) != 0) {
                if (IsSleepAllowed(system) != FALSE) {
                    PM_GoSleepMode(12, zeroSleepArg, zeroSleepArg);
                } else {
                    PM_SetLCDPower(zeroPower);
                    lcdOff = TRUE;
                }
            } else if (lcdOff != 0) {
                if (PM_SetLCDPower(1) != FALSE) {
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

s32 GetCommonDataWord() {
    return 0;
}

void main() {
    HSN::HeapExpBase *volatile previousHeap;
    HSN::HeapExpBase *newHeap;
    HSN::HeapExpBase *previousHeapCopy;
    InitializeParams params;
    params.mExtraHeapCount = 2;
    params.mGxDmaNo = 3;
    params.mFsDmaNo = -1;
    params.mLoadsFileTable = 1;
    static HSN::InitializeStd initialize(&params);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    u32 *buffer = AllocMainArenaRegion(gArenaHeaps, 0);
    static HeapMgr heapMgr;
    static HSN::HeapExp gameHeap(buffer, GetAllocSize(0, buffer));
    newHeap = &gameHeap;
    previousHeap = ExchangeWord(&gHeapMgr->mCurrentHeap, &newHeap);
    static SaveFileMgr saveFileMgr;
    static GameMainLoop *mainLoop = new GameMainLoop;
    mainLoop->RunGameMainLoop();
    previousHeapCopy = previousHeap;
    ExchangeWord(&gHeapMgr->mCurrentHeap, &previousHeapCopy);
}
