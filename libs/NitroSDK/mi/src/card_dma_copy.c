#include "card_dma_copy.h"

void MIi_CheckAnotherAutoDMA(u32 dmaNo, u32 dmaType);
void StartDmaTransfer(u32 channelIndex, u8 *source, u32 destination, u32 control);
void MIi_CheckDma0SourceAddress(u32 dmaNo, const void *src, u32 size, u32 dir);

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
