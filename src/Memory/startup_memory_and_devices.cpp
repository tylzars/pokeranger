#include "Memory/startup_memory_and_devices.h"
#include "Memory/initialize_class_and_arena_heap.h"
#include "Save/save_store.h"
#include "File/file_system_and_microphone.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Input/touch_and_keys.h"
#include "Camera/camera.h"
#include "Graphics/texture_vram_mgr_dtor.h"
#include "Graphics/texture_vram_mgr_ctor.h"
#include "registers.h"
#include "display_mode_and_brightness.h"
#include "graphics_hardware_startup.h"
#include "vram_bank_assign_reset_and_disable.h"
#include "cpu_copy_fill.h"
#include "memory_arena_bounds_and_init.h"
#include "tick_counter_and_alarm_init.h"
#include "Mode/game_main_loop.h"
#include "Graphics/call_queue.h"
#include "Memory/heap_exp_and_heap_mgr.h"
#include "Graphics/vblank_interrupt.h"
#include "graphics_dma_channel_select.h"
#include "system_startup_init_calls.h"
#include "heap_block_alloc_and_free.h"
#include "rom_archive_init_and_callbacks.h"

FontHolder *gFontHolder;

#pragma thumb on

#pragma optimization_level 0

// The arena bounds are read and not used.
void ReadArenaBounds(ArenaHeap *arenaHeaps) {
    void *arenaLo = OS_GetArenaLo(ARENA_SLOT_MAIN_RAM);
    void *arenaHi = OS_GetArenaHi(ARENA_SLOT_MAIN_RAM);
}

void InitArenaHeap(ArenaHeap *arenaHeaps, ArenaHeap *arenaHeap, OSArenaId arenaId, u32 size, ...) {
    arenaHeap->mArenaId = arenaId;
    arenaHeap->mBlock = OS_AllocFromArenaLo(arenaId, size, 32);
    arenaHeap->mHeap = OS_CreateHeap(arenaId, arenaHeap->mBlock, (u8 *) arenaHeap->mBlock + size);
}

static inline ArenaHeap *GetArenaHeaps(void) {
    return gArenaHeaps;
}

void InitArenaHeaps(ArenaHeap *arenaHeaps, u32 extraHeapCount, ...) {
    void *arenaLo;
    ReadArenaBounds(arenaHeaps);
    OS_SetArenaLo(ARENA_SLOT_MAIN_RAM, arenaLo = OS_InitAlloc(ARENA_SLOT_MAIN_RAM, OS_GetArenaLo(ARENA_SLOT_MAIN_RAM),
                                                              OS_GetArenaHi(ARENA_SLOT_MAIN_RAM), extraHeapCount + 2));
    InitArenaHeap(arenaHeaps, arenaHeaps, ARENA_SLOT_MAIN_RAM, 0x13000);
    InitArenaHeap(arenaHeaps, arenaHeaps + 1, ARENA_SLOT_MAIN_RAM, 0x28c0);
    OS_SetCurrentHeap(ARENA_SLOT_MAIN_RAM, GetArenaHeaps()[1].mHeap);
    ReadArenaBounds(arenaHeaps);
}

s32 CreateArenaHeap(ArenaHeap *arenaHeaps, OSArenaId arenaId, u32 size, ...) {
    void *block = OS_AllocFromArenaLo(arenaId, size, 32);
    s32 heap = OS_CreateHeap(arenaId, block, (u8 *) block + size);
    return heap;
}

// A size of 0 takes all of the free arena.
u32 *AllocArenaRegion(ArenaHeap *arenaHeaps, u32 size, OSArenaId arenaId, ...) {
    u32 *region;
    u32 heapSize;
    s32 heap;
    u32 *words;
    u32 i;
    if (size == 0) {
        heapSize = (u32) OS_GetArenaHi(arenaId) - (u32) OS_GetArenaLo(arenaId);
        size = heapSize - 0x4c;
    } else {
        heapSize = size + 0x4c;
    }
    heap = CreateArenaHeap(arenaHeaps, arenaId, heapSize);
    region = (u32 *) OS_AllocFromHeap(arenaId, heap, size);
    words = region;
    for (i = 0; i < size / 4; i++) {
        words[i] = 0xffff0000;
    }
    return region;
}

u32 *AllocMainArenaRegion(ArenaHeap *arenaHeaps, u32 size, ...) {
    return AllocArenaRegion(arenaHeaps, size, ARENA_SLOT_MAIN_RAM);
}

void *AllocArenaHeapBlock(ArenaHeap *arenaHeaps, s32 heapIndex, s32 size, ...) {
    void *block = OS_AllocFromHeap(arenaHeaps[heapIndex].mArenaId, arenaHeaps[heapIndex].mHeap, size);
    if (block == NULL) {
        0;
    }
    s32 result = CheckHeap(arenaHeaps[heapIndex].mArenaId, arenaHeaps[heapIndex].mHeap);
    if (result >= 0) {
        0;
    } else {
        0;
    }
    return block;
}

void FreeArenaHeapBlock(ArenaHeap *arenaHeaps, s32 heapIndex, void *block, ...) {
    OS_FreeToHeap(arenaHeaps[heapIndex].mArenaId, arenaHeaps[heapIndex].mHeap, block);
}

void *AllocGlobalHeapBlock(s32 size, s32 heapIndex, ...) {
    return AllocArenaHeapBlock(gArenaHeaps, heapIndex, size);
}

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
