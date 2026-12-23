#include "card_dma_copy.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "dma_transfer_start_and_card_reboot.h"

void MIi_CardDmaCopy32(u32 dmaNo, const void *src, void *dest, u32 size) {
    vu32 *channel;

    MIi_CheckAnotherAutoDMA(dmaNo, -1);
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0x1000000);
    if (size == 0) {
        return;
    }
    channel = &reg_MI_DMA0SAD + (dmaNo * 3 + 2);
    while (*channel & 0x80000000) {
    }
    StartDmaTransfer(dmaNo, src, (u32)dest, 0xaf000001);
}
