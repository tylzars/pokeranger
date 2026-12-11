#include "code_020c833c.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
void StartDmaTransferAndChannel0DummyWithoutIrqDisable(u32 channelIndex, u32 source, u32 destination, u32 control);
void StartDmaTransferAndChannel0Dummy(u32 channelIndex, u32 source, u32 destination, u32 control);
void OSi_EnterDmaCallback(u32 dmaNo, void (*callback)(u32), u32 arg);
void StartDmaTransfer(u32 channelIndex, u8 *source, u32 destination, u32 control);
void func_020c80ec(void);

// Copies size bytes from srcp to destp, a halfword at a time.
void MIi_CpuCopy16(const void *srcp, void *destp, s32 size) {
    s32 offset;

    offset = 0;
    do {
        if (offset >= size) {
            break;
        }
        *(u16 *) ((u32) destp + offset) = *(const u16 *) ((u32) srcp + offset);
        offset += 2;
    } while (1);
}

// Stores data at destp, a halfword at a time, for size bytes.
void MIi_CpuClear16(u16 data, void *destp, s32 size) {
    s32 offset;

    offset = 0;
    do {
        if (offset >= size) {
            break;
        }
        *(u16 *) ((u32) destp + offset) = data;
        offset += 2;
    } while (1);
}

void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size) {
    vu32 *p;
    u32 s;

    if (size == 0) {
        return;
    }
    p = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*p & 0x80000000) {
    }
    s = OS_DisableInterrupts();
    *(&reg_MI_DMA0_CLR_DATA + dmaNo) = data;
    StartDmaTransferAndChannel0DummyWithoutIrqDisable(dmaNo, 0x040000e0 + dmaNo * 4, (u32) dest,
                                                      (size >> 2) | 0x85000000);
    OS_RestoreInterrupts(s);
    while (*p & 0x80000000) {
    }
}

void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *p;

    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    if (size == 0) {
        return;
    }
    p = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*p & 0x80000000) {
    }
    StartDmaTransferAndChannel0Dummy(dmaNo, (u32) src, (u32) dest, (size >> 2) | 0x84000000);
    while (*p & 0x80000000) {
    }
}

void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *p;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    p = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*p & 0x80000000) {
    }
    StartDmaTransferAndChannel0Dummy(dmaNo, (u32) src, (u32) dest, (size >> 1) | 0x80000000);
    while (*p & 0x80000000) {
    }
}

void MI_DmaCopy32Async(u32 dmaNo, const void *src, void *dest, u32 size, void (*callback)(u32), u32 arg) {
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    if (size == 0) {
        if (callback != 0) {
            callback(arg);
        }
        return;
    }
    MI_WaitDma(dmaNo);
    if (callback != 0) {
        OSi_EnterDmaCallback(dmaNo, callback, arg);
        StartDmaTransfer(dmaNo, src, (u32) dest, (size >> 2) | 0xc4000000);
    } else {
        StartDmaTransfer(dmaNo, src, (u32) dest, (size >> 2) | 0x84000000);
    }
}

void MI_WaitDma(u32 dmaNo) {
    u32 enabled;
    vu32 *dmaRegs;

    enabled = OS_DisableInterrupts();
    while (*(vu32 *) (0x40000b0 + (dmaNo * 3 + 2) * 4) & 0x80000000) {
    }
    if (dmaNo == 0) {
        *(vu32 *) (0x4000000 + dmaNo * 12 + 0xb0) = 0;
        dmaRegs = (vu32 *) (0x40000b0 + dmaNo * 12);
        dmaRegs[1] = 0;
        dmaRegs[2] = 0x81400001;
    }
    OS_RestoreInterrupts(enabled);
}

void MI_StopDma(u32 dmaNo) {
    u32 enabled;
    vu32 *dmaRegs;

    enabled = OS_DisableInterrupts();
    *(vu16 *) (0x4000000 + (dmaNo * 6 + 5) * 2 + 0xb0) &= ~0x3a00;
    *(vu16 *) (0x4000000 + (dmaNo * 6 + 5) * 2 + 0xb0) &= ~0x8000;
    *(vu16 *) (0x4000000 + (dmaNo * 6 + 5) * 2 + 0xb0);
    *(vu16 *) (0x4000000 + (dmaNo * 6 + 5) * 2 + 0xb0);
    if (dmaNo == 0) {
        *(vu32 *) (0x4000000 + dmaNo * 12 + 0xb0) = 0;
        dmaRegs = (vu32 *) (0x40000b0 + dmaNo * 12);
        dmaRegs[1] = 0;
        dmaRegs[2] = 0x81400001;
    }
    OS_RestoreInterrupts(enabled);
}

void MIi_CheckAnotherAutoDMA(u32 dmaNo, u32 dmaType) {
    s32 channel;
    u32 *control;
    u32 timing;
    u32 value;

    control = (u32 *) &reg_MI_DMA0CNT;
    for (channel = 0; channel < 3; channel++, control += 3) {
        if (channel == dmaNo) {
            continue;
        }
        value = *control;
        if ((value & 0x80000000) == 0) {
            continue;
        }
        timing = value & 0x38000000;
        if (timing == dmaType) {
            continue;
        }
        if (timing == 0x8000000 && dmaType == 0x10000000) {
            continue;
        }
        if (timing == 0x10000000 && dmaType == 0x8000000) {
            continue;
        }
        if (timing == 0x18000000 || timing == 0x20000000 || timing == 0x28000000 || timing == 0x30000000 ||
            timing == 0x38000000 || timing == 0x8000000 || timing == 0x10000000) {
            func_020c80ec();
        }
    }
}

void MIi_CheckDma0SourceAddress(u32 dmaNo, const void *src, u32 size, u32 dir) {
    u32 end;
    u32 srcTop;

    if (dmaNo != 0) {
        return;
    }
    end = (u32) src;
    srcTop = end & 0xff000000;
    if (dir != 0) {
        if (dir == 0x800000) {
            end = end - size;
        }
    } else {
        end = end + size;
    }
    if (srcTop == 0x4000000 || srcTop >= 0x8000000 || (end & 0xff000000) == 0x4000000 ||
        (end & 0xff000000) >= 0x8000000) {
        func_020c80ec();
    }
}

// Writes bank to the WRAM bank control byte at 0x4000247.
void MI_SetWramBank(u32 bank) {
    *(u8 *) 0x4000247 = bank;
}
