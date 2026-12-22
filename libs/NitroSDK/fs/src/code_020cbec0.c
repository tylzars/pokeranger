#include "code_020cbec0.h"
#include "code_020caef8.h"
#include "callees_020ca000.h"
#include "code_020cbf14.h"

u32 SetDefaultFsDma(u32 a) {
    u32 b;
    u32 c;
    u32 d;

    b = OS_DisableInterrupts();
    c = fsi_default_dma_no;
    d = SuspendArchive(&fsi_arc_rom);
    fsi_default_dma_no = a;
    if (d != 0) {
        ResumeArchive(&fsi_arc_rom);
    }
    OS_RestoreInterrupts(b);
    return c;
}
