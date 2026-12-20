#include "code_020cbec0.h"
#include "code_020caef8.h"
#include "callees_020ca000.h"

extern u32 fsi_default_dma_no;
extern FSArchive fsi_arc_rom;

u32 func_020cbec0(u32 a) {
    u32 b;
    u32 c;
    u32 d;

    b = OS_DisableInterrupts();
    c = fsi_default_dma_no;
    d = func_020cb014(&fsi_arc_rom);
    fsi_default_dma_no = a;
    if (d != 0) {
        func_020caf98(&fsi_arc_rom);
    }
    OS_RestoreInterrupts(b);
    return c;
}
