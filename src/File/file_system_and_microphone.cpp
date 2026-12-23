#include "File/file_system_and_microphone.h"
#include "overlay_rom_loader.h"
#include "code_020cbea0.h"
#include "code_020cdee0.h"
#include "code_020c7d94.h"
#include "code_020ce480.h"
#include "Memory/initialize_class_and_arena_heap.h"
#include "Mode/game_main_loop.h"
#include "Memory/startup_memory_and_devices.h"
#include "code_020cbe54.h"
#include "code_020cddc0.h"
#include "code_020ce440.h"

#pragma thumb on
#pragma optimization_level 0

Microphone *gMicrophone;
u32 gCompressionHeader;
FileSystem *gFileSystem;
s32 gMicBufferFullCount;

void OnMicBufferFull(s32 result, s8 *buffer, ...) {
    s8 *samples;
    s32 sum;
    s32 index;
    gMicBufferFullCount += 1;
    samples = buffer;
    sum = 0;
    DC_FlushRange(buffer, MIC_BUFFER_SIZE);
    for (index = 0; index < MIC_BUFFER_SIZE; index++) {
        if ((samples[index] < 0 ? -samples[index] : samples[index]) > 3) {
            sum += samples[index];
        }
    }
}

Microphone::Microphone() {
    u32 alignPadding;
    mSamplingDisabled = FALSE;
    mState = MIC_STATE_OFF;
    mSkipRemaining = 0;
    gMicrophone = this;
    mBufferBlock = (u32) AllocArenaHeapBlock(gArenaHeaps, 0, 0x102);
    alignPadding = 0x40 - (mBufferBlock & 0x3f);
    mAlignedBuffer = mBufferBlock + alignPadding;
    mSamplingType = 2;
    mSamplingBuffer = mAlignedBuffer;
    mSamplingBufferSize = MIC_BUFFER_SIZE;
    mUnk_0c = 0x105d;
    mUnk_10 = 1;
    mSamplingCallback = OnMicBufferFull;
    mSamplingCallbackArg = mAlignedBuffer;
    MIC_Init();
    SetMicrophoneEnabled(this, FALSE);
}

void SetMicrophoneEnabled(Microphone *mic, u8 enable, ...) {
    u32 status;
    u32 result;
    result = GetAmplifier(&status);
    if (enable != 0) {
        if (status == 0) {
            result = PM_SetAmp(1);
            mic->mAmpOnTick = OS_GetTick();
            mic->mState = MIC_STATE_WARMING;
        }
    } else if (status == 1) {
        result = PM_SetAmp(0);
        mic->mState = MIC_STATE_OFF;
    }
}

u32 SampleMicrophone(Microphone *mic) {
    u32 result;
    s32 sample;
    if (PollMicReady(mic) == FALSE) {
        return 0;
    }
    if (mic->mSamplingDisabled == 0) {
        result = ReadMicSample(mic->mSamplingType, &sample);
        if (mic->mSkipRemaining != 0) {
            mic->mSkipRemaining -= 1;
            return 0;
        }
    } else {
        return 0;
    }
    if (result != 0) {
        return 0;
    }
    return sample;
}

BOOL PollMicReady(Microphone *mic) {
    u32 elapsedMs;
    switch (mic->mState) {
        case MIC_STATE_OFF:
            return FALSE;
        case MIC_STATE_WARMING:
            elapsedMs = ((OS_GetTick() - mic->mAmpOnTick) * 64) / 0x82ea;
            if (elapsedMs > MICROPHONE_WARMUP_MS) {
                mic->mState = MIC_STATE_READY;
                mic->mSkipRemaining = 2;
                return TRUE;
            }
            return FALSE;
        case MIC_STATE_READY:
            return TRUE;
        default:
            return FALSE;
    }
}

u32 FileSystemAllocFromIndexedHeap(u32 size, u32 heapIndex) {
    return (u32) AllocArenaHeapBlock(gArenaHeaps, heapIndex, size);
}

FileSystem::FileSystem(u32 dmaNo, ...) {
    mBuffer = 0;
    gFileSystem = this;
    if (IsAvailable() == 0) {
        FS_Init(dmaNo);
    }
}

BOOL LoadFileSystemTable(FileSystem *table) {
    u32 size;
    size = FS_TryLoadTable(0, 0);
    table->mBuffer = FileSystemAllocFromIndexedHeap((size / 4) << 2, 0);
    if (FS_TryLoadTable(table->mBuffer, size) <= size) {
        return TRUE;
    }
    return FALSE;
}
