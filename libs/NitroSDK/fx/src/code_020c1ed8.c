#include "code_020c1ed8.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"
#include "callees_020ca000.h"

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
