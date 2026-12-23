#include "graphics_dma_channel_select.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "display_mode_and_brightness.h"
#include "interrupt_and_copy_declarations.h"

u32 SetGxDmaChannel(u32 dmaNo) {
    u32 prevDmaNo = GXi_DmaId;
    u32 enabled;

    if (prevDmaNo != -1) {
        MI_WaitDma(prevDmaNo);
    }
    enabled = OS_DisableInterrupts();
    GXi_DmaId = dmaNo;
    OS_RestoreInterrupts(enabled);
    return prevDmaNo;
}

void NopFixedPoint(void) {}
