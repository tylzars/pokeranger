#pragma once

#include "types.h"
#define MIC_STATE_OFF 0
#define MIC_STATE_WARMING 1
#define MIC_STATE_READY 2
#define MIC_BUFFER_SIZE 0x100

struct Unk020b46fc {
    /* 00 */ u32 mUnk_00;
};

class Unk020b4734 {
public:
    Unk020b4734(u32 b, ...);

    /* 00 */ u32 mUnk_00;
};

// Powers the microphone amplifier and reads single samples once it has warmed up.
class Unk020b4780 {
public:
    Unk020b4780();

    /* 00 */ u32 mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ u32 mUnk_0c;
    /* 10 */ u32 mUnk_10;
    /* 14 */ void (*mUnk_14)(s32 a, s8 *b, ...);
    /* 18 */ u32 mUnk_18;
    /* 1c */ u8 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */ u32 mUnk_28;
    /* 2c */ u32 mUnk_2c;
    /* 30 */ u64 mUnk_30;
};

extern Unk020b4734 *gFileSystem;
extern Unk020b4780 *data_020f4ff0;
extern s32 gMicBufferFullCount;

extern "C" {
s32 _u32_div_f(s32 a, s32 b);
void DC_FlushRange(const void *a, u32 b);
s32 _ll_udiv(u64 a, u64 b);
u64 _ll_mul(u64 a, u64 b);
}

u32 func_020b46fc(Unk020b46fc *table);
u32 FileSystemAllocFromIndexedHeap(u32 size, u32 heapIndex);
BOOL PollMicReady(Unk020b4780 *mic);
u32 func_020b47e0(Unk020b4780 *mic);
void func_020b4828(Unk020b4780 *mic, u8 enable, ...);
void OnMicBufferFull(s32 result, s8 *buffer, ...);
