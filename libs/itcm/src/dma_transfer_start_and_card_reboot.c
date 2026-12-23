#include "dma_transfer_start_and_card_reboot.h"
#include "reset_request_and_mac_address.h"
#include "interrupt_and_copy_declarations.h"
#include "boot_memory_clear_and_jump.h"
#include "cache_flush_and_invalidate.h"
#include "console_type_detection.h"

void StartDmaTransfer(u32 channelIndex, const void *source, u32 destination, u32 control) {
    u32 enabled;

    enabled = OS_DisableInterrupts();
    ((vu32 *) ((u8 *) &reg_MI_DMA0SAD + channelIndex * 12))[0] = (u32) source;
    ((vu32 *) ((u8 *) &reg_MI_DMA0SAD + channelIndex * 12))[1] = destination;
    ((vu32 *) ((u8 *) &reg_MI_DMA0SAD + channelIndex * 12))[2] = control;
    OS_RestoreInterrupts(enabled);
}

void StartDmaTransferAndChannel0Dummy(u32 channelIndex, u32 source, u32 destination, u32 control) {
    u32 enabled;
    vu32 *channelRegs;

    enabled = OS_DisableInterrupts();
    channelRegs = (vu32 *) ((u8 *) &reg_MI_DMA0SAD + channelIndex * 12);
    ((vu32 *) ((u8 *) &reg_MI_DMA0SAD + channelIndex * 12))[0] = source;
    channelRegs[1] = destination;
    channelRegs[2] = control;
    reg_MI_DMA0SAD;
    reg_MI_DMA0SAD;
    if (channelIndex == 0) {
        channelRegs[0] = 0;
        channelRegs[1] = 0;
        channelRegs[2] = 0x81400001;
    }
    OS_RestoreInterrupts(enabled);
}

void StartDmaTransferAndChannel0DummyWithoutIrqDisable(u32 channelIndex, u32 source, u32 destination, u32 control) {
    vu32 *channelRegs;

    channelRegs = (vu32 *) ((u8 *) &reg_MI_DMA0SAD + channelIndex * 12);
    ((vu32 *) ((u8 *) &reg_MI_DMA0SAD + channelIndex * 12))[0] = source;
    channelRegs[1] = destination;
    channelRegs[2] = control;
    reg_MI_DMA0SAD;
    reg_MI_DMA0SAD;
    if (channelIndex == 0) {
        channelRegs[0] = 0;
        channelRegs[1] = 0;
        channelRegs[2] = 0x81400001;
    }
    reg_MI_DMA0SAD;
    reg_MI_DMA0SAD;
}

void WaitForResetThenReadCardAndBoot(void) {
    while (OSi_IsResetOccurred == 0) {
    }
    reg_OS_IME = 0;
    ReadHeaderAndTwoRegionsFromCard();
    OSi_DoBoot();
}

void ReadHeaderAndTwoRegionsFromCard(void) {
    u32 romBase;
    u32 firstSrc;
    u32 firstDst;
    u32 firstSize;
    u32 secondSrc;
    u32 secondDst;
    u32 secondSize;
    u32 enabled;
    u32 i;
    romBase = SYSTEM_WORK_PTR->mUnk_02c;
    if (romBase >= 0x8000) {
        ReadCardBlocksToBuffer(romBase, 0x027ffe00, 0x160);
    }
    firstSrc = SYSTEM_WORK_PTR->mRomHeader.mHead.mMainRomOffset;
    firstDst = SYSTEM_WORK_PTR->mRomHeader.mHead.mMainRamAddress;
    firstSize = SYSTEM_WORK_PTR->mRomHeader.mHead.mMainSize;
    secondSrc = SYSTEM_WORK_PTR->mRomHeader.mHead.mSubRomOffset;
    secondDst = SYSTEM_WORK_PTR->mRomHeader.mHead.mSubRamAddress;
    secondSize = SYSTEM_WORK_PTR->mRomHeader.mHead.mSubSize;
    enabled = OS_DisableInterrupts();
    DC_StoreAll();
    InvalidateEntireDataCache();
    OS_RestoreInterrupts(enabled);
    IC_InvalidateAll();
    DC_WaitWriteBufferEmpty();
    firstSrc += romBase;
    secondSrc += romBase;
    if (firstSrc < 0x8000) {
        i = 0x8000 - firstSrc;
        firstDst += i;
        firstSize -= i;
        firstSrc = 0x8000;
    }
    ReadCardBlocksToBuffer(firstSrc, firstDst, firstSize);
    ReadCardBlocksToBuffer(secondSrc, secondDst, secondSize);
}

void ReadCardBlocksToBuffer(u32 src, u32 dst, s32 size) {
    u32 cardControl;
    s32 offset;
    u32 cardStatus;
    u32 word;

    cardControl = (SYSTEM_WORK_PTR->mRomHeader.mRomCtrl & ~0x07000000) | 0xa1000000;
    offset = -(src & 0x1ff);
    while (reg_MI_MCCNT1 & 0x80000000) {
    }
    reg_MI_MCCNT0_B1 = 0x80;
    src += offset;
    if (offset >= size) {
        return;
    }
    do {
        reg_MI_MCCMD0_B0 = 0xb7;
        reg_MI_MCCMD0_B1 = src >> 24;
        reg_MI_MCCMD0_B2 = src >> 16;
        reg_MI_MCCMD0_B3 = src >> 8;
        reg_MI_MCCMD1_B0 = src;
        reg_MI_MCCMD1_B1 = 0;
        reg_MI_MCCMD1_B2 = 0;
        reg_MI_MCCMD1_B3 = 0;
        reg_MI_MCCNT1 = cardControl;
        do {
            cardStatus = reg_MI_MCCNT1;
            if (cardStatus & 0x800000) {
                word = reg_MI_MCD1;
                if (offset >= 0 && offset < size) {
                    *(u32 *) (dst + offset) = word;
                }
                offset += 4;
            }
        } while (cardStatus & 0x80000000);
        src += 0x200;
    } while (offset < size);
}
