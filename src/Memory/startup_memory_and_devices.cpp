#include "Memory/startup_memory_and_devices.h"
#include "Save/save_store.h"
#include "File/file_system_and_microphone.h"
#include "Sprite/billboard.h"
#include "Input/touch_and_keys.h"
#include "Camera/camera.h"
#include "Graphics/texture_vram_mgr.h"
#include "registers.h"
#include "display_mode_and_brightness.h"
#include "graphics_hardware_startup.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "cpu_copy_fill.h"
#include "memory_arena_bounds_and_init.h"
#include "tick_counter_and_alarm_init.h"
#include "Mode/game_main_loop.h"
#include "Graphics/call_queue.h"
#include "Graphics/vblank_interrupt.h"
#include "graphics_dma_channel_select.h"
#include "system_startup_init_calls.h"
#include "heap_block_alloc_and_free.h"
#include "rom_archive_init_and_callbacks.h"

FontHolder *gFontHolder;

#pragma optimization_level 0
#pragma thumb on

void InitHardware() {
    InitOs();
    OS_InitTick();
    OS_InitAlarm();
    RTC_Init();
    GX_Init();
    NopFixedPoint();
    GX_DispOff();
    reg_GXS_DB_DISPCNT &= 0xfffeffff;
}

void ClearVideoMemory() {
    vu32 oamFill;
    vu32 vramFill;
    vu32 paletteFill;
    GX_SetBankForLCDC(0x1ff);
    vramFill = 0;
    MIi_CpuClearFast(vramFill, (void *) HW_LCDC_VRAM_A, 0xa4000);
    DisableBankForLCDC();
    oamFill = 0xc0;
    MIi_CpuClearFast(oamFill, (void *) HW_OAM, 0x400);
    paletteFill = 0;
    MIi_CpuClearFast(paletteFill, (void *) HW_BG_PLTT, 0x400);
}

HSN::Initialize::Initialize(InitializeParams *params) {
    gArenaHeaps = mArenaHeaps;
    SetExceptionHandlerPointer(&mExceptionHandler);
    gUnusedVBlankWord = &mUnusedVBlankWord;
    InitCardBackup(&mCardBackup);
    InitDevices();
    if (params->mGxDmaNo != -1) {
        SetGxDmaChannel(params->mGxDmaNo);
    } else {
        SetGxDmaChannel(-1);
    }
    InitArenaHeaps(mArenaHeaps, params->mExtraHeapCount);
}

void HSN::Initialize::InitDevices() {
    InitHardware();
    ClearVideoMemory();
    InitVBlankIntr(&mUnusedVBlankWord);
    InstallExceptionHandler(&mExceptionHandler);
    u32 lockId = OS_GetLockID();
    mLockId = lockId;
    SetupCardBackup(&mCardBackup);
}

static inline s32 GetFsDmaNo(const InitializeParams *params) {
    return params->mFsDmaNo;
}

HSN::InitializeStd::InitializeStd(InitializeParams *params) : Initialize(params) {
    CreateSystemObjects();
    if (params->mLoadsFileTable != 0) {
        LoadFileSystemTable(mFileSystem);
    }
    if (params->mFsDmaNo != -1) {
        SetDefaultFsDma(GetFsDmaNo(params));
    }
}

void HSN::InitializeStd::CreateSystemObjects() {
    mController = new (0) HSN::ControllerStd();
    mFileSystem = new (0) FileSystem(-1);
    mCallQueue = new (0) CallQueue();
    mMicrophone = new (0) Microphone();
    mTextureVramMgr = NULL;
    CreateTextureVramMgr();
}

void HSN::InitializeStd::CreateTextureVramMgr() {
    if (mTextureVramMgr != NULL) {
        delete mTextureVramMgr;
    }
    mTextureVramMgr = new (1) TextureVramMgr();
}

inline HSN::InitializeStd::~InitializeStd() {}

#pragma thumb off
