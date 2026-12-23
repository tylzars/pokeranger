#include "code_020cbec0.h"
#include "code_020caef8.h"
#include "callees_020ca000.h"
#include "code_020cbf14.h"

u32 SetDefaultFsDma(u32 dmaNo) {
    u32 enabled;
    u32 prevDmaNo;
    u32 wasRunning;

    enabled = OS_DisableInterrupts();
    prevDmaNo = fsi_default_dma_no;
    wasRunning = SuspendArchive(&fsi_arc_rom);
    fsi_default_dma_no = dmaNo;
    if (wasRunning != 0) {
        ResumeArchive(&fsi_arc_rom);
    }
    OS_RestoreInterrupts(enabled);
    return prevDmaNo;
}
