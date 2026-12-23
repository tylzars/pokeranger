#pragma once

#include "types.h"
#define MIC_STATE_OFF 0
#define MICROPHONE_WARMUP_MS 0x12c
#define MICROPHONE_WARMUP_SKIP_COUNT 2
#define MIC_STATE_WARMING 1
#define MIC_STATE_READY 2
#define MIC_BUFFER_SIZE 0x100

class FileSystem {
public:
    FileSystem(u32 dmaNo, ...);

    /* 00 */ u32 mBuffer;
};

// Powers the microphone amplifier and reads single samples once it has warmed up.
class Microphone {
public:
    Microphone();

    /* 00 */ u32 mSamplingType;
    /* 04 */ u32 mSamplingBuffer;
    /* 08 */ u32 mSamplingBufferSize;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ void (*mSamplingCallback)(s32 result, s8 *buffer, ...);
    /* 18 */ u32 mSamplingCallbackArg;
    /* 1c */ u8 mSamplingDisabled;
    /* 20 */ s32 mState;
    /* 24 */ s32 mSkipRemaining;
    /* 28 */ u32 mBufferBlock;
    /* 2c */ u32 mAlignedBuffer;
    /* 30 */ u64 mAmpOnTick;
};

extern FileSystem *gFileSystem;
extern Microphone *gMicrophone;
extern s32 gMicBufferFullCount;

extern "C" {
void DC_FlushRange(const void *startAddr, u32 nBytes);
u64 _ll_mul(u64 firstFactor, u64 secondFactor);
}

BOOL LoadFileSystemTable(FileSystem *table);
u32 FileSystemAllocFromIndexedHeap(u32 size, u32 heapIndex);
BOOL PollMicReady(Microphone *mic);
u32 SampleMicrophone(Microphone *mic);
void SetMicrophoneEnabled(Microphone *mic, u8 enable, ...);
void OnMicBufferFull(s32 result, s8 *buffer, ...);
