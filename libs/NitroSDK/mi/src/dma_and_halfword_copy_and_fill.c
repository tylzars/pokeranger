#include "dma_and_halfword_copy_and_fill.h"
#include "interrupt_and_copy_declarations.h"
#include "dma_transfer_start_and_card_reboot.h"
#include "interrupt_callbacks_and_enable_mask.h"
#include "terminate_by_endless_halt.h"
#include "color_blend_and_background_affine.h"

// Copies size bytes from srcp to destp, a halfword at a time.
void MIi_CpuCopy16(const void *srcp, void *destp, s32 size) {
    s32 offset;

    offset = 0;
    do {
        if (offset >= size) {
            break;
        }
        *(u16 *) (destp + offset) = *(const u16 *) (srcp + offset);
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
        *(u16 *) (destp + offset) = data;
        offset += 2;
    } while (1);
}

void MI_DmaFill32(u32 dmaNo, void *dest, u32 data, u32 size) {
    vu32 *dmaCnt;
    u32 enabled;

    if (size == 0) {
        return;
    }
    dmaCnt = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*dmaCnt & 0x80000000) {
    }
    enabled = OS_DisableInterrupts();
    *(&reg_MI_DMA0_CLR_DATA + dmaNo) = data;
    StartDmaTransferAndChannel0DummyWithoutIrqDisable(dmaNo, 0x040000e0 + dmaNo * 4, (u32) dest,
                                                      (size >> 2) | 0x85000000);
    OS_RestoreInterrupts(enabled);
    while (*dmaCnt & 0x80000000) {
    }
}

void MI_DmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *dmaCnt;

    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    if (size == 0) {
        return;
    }
    dmaCnt = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*dmaCnt & 0x80000000) {
    }
    StartDmaTransferAndChannel0Dummy(dmaNo, (u32) src, (u32) dest, (size >> 2) | 0x84000000);
    while (*dmaCnt & 0x80000000) {
    }
}

void MI_DmaCopy16(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *dmaCnt;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0);
    dmaCnt = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*dmaCnt & 0x80000000) {
    }
    StartDmaTransferAndChannel0Dummy(dmaNo, (u32) src, (u32) dest, (size >> 1) | 0x80000000);
    while (*dmaCnt & 0x80000000) {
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
    vu32 *control;
    u32 timing;
    u32 value;

    control = &reg_MI_DMA0CNT;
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
            OS_Terminate();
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
        OS_Terminate();
    }
}

// Writes bank to the WRAM bank control byte at 0x4000247.
void MI_SetWramBank(u32 bank) {
    reg_GX_VRAMCNT_WRAM = bank;
}
