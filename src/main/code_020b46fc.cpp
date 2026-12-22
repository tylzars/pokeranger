#include "main/code_020b46fc.h"
#include "overlay_rom_loader.h"
#include "code_020cbea0.h"
#include "code_020cdee0.h"
#include "code_020c7d94.h"
#include "code_020ce480.h"
#include "main/code_02000f90.h"
#include "main/code_02000b88.h"
#include "main/code_020b0be8.h"
#include "code_020cbe54.h"
#include "code_020cddc0.h"
#include "code_020ce440.h"

#pragma thumb on
#pragma optimization_level 0

Unk020b4780 *data_020f4ff0;
s32 gCompressionHeader;
Unk020b4734 *gFileSystem;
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

Unk020b4780::Unk020b4780() {
    u32 b;
    mUnk_1c = 0;
    mUnk_20 = MIC_STATE_OFF;
    mUnk_24 = 0;
    data_020f4ff0 = this;
    mUnk_28 = (u32) func_020b0e98(data_020f1870, 0, 0x102);
    b = 0x40 - (mUnk_28 & 0x3f);
    mUnk_2c = mUnk_28 + b;
    mUnk_00 = 2;
    mUnk_04 = mUnk_2c;
    mUnk_08 = MIC_BUFFER_SIZE;
    mUnk_0c = 0x105d;
    mUnk_10 = 1;
    mUnk_14 = OnMicBufferFull;
    mUnk_18 = mUnk_2c;
    MIC_Init();
    func_020b4828(this, FALSE);
}

void func_020b4828(Unk020b4780 *mic, u8 enable, ...) {
    u32 status;
    u32 result;
    result = func_020ce440(&status);
    if (enable != 0) {
        if (status == 0) {
            result = PM_SetAmp(1);
            mic->mUnk_30 = OS_GetTick();
            mic->mUnk_20 = MIC_STATE_WARMING;
        }
    } else if (status == 1) {
        result = PM_SetAmp(0);
        mic->mUnk_20 = MIC_STATE_OFF;
    }
}

u32 func_020b47e0(Unk020b4780 *mic) {
    u32 result;
    s32 sample;
    if (PollMicReady(mic) == 0) {
        return 0;
    }
    if (mic->mUnk_1c == 0) {
        result = func_020cddc0(mic->mUnk_00, &sample);
        if (mic->mUnk_24 != 0) {
            mic->mUnk_24 -= 1;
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

BOOL PollMicReady(Unk020b4780 *mic) {
    u32 elapsedMs;
    switch (mic->mUnk_20) {
        case MIC_STATE_OFF:
            return FALSE;
        case MIC_STATE_WARMING:
            elapsedMs = _ll_udiv(_ll_mul(OS_GetTick() - mic->mUnk_30, 64), 0x82ea);
            if (elapsedMs > 0x12c) {
                mic->mUnk_20 = MIC_STATE_READY;
                mic->mUnk_24 = 2;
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
    return (u32) func_020b0e98(data_020f1870, heapIndex, size);
}

Unk020b4734::Unk020b4734(u32 b, ...) {
    mUnk_00 = 0;
    gFileSystem = this;
    if (func_020cbe54() == 0) {
        FS_Init(b);
    }
}

u32 func_020b46fc(Unk020b46fc *table) {
    u32 size;
    size = FS_TryLoadTable(0, 0);
    table->mUnk_00 = FileSystemAllocFromIndexedHeap(_u32_div_f(size, 4) << 2, 0);
    if (FS_TryLoadTable(table->mUnk_00, size) <= size) {
        return TRUE;
    }
    return FALSE;
}
