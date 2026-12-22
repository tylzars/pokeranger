#include "code_020c1ed8.h"
#include "code_020c833c.h"
#include "code_020c1f28.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);

u32 SetGxDmaChannel(u32 a) {
    u32 b = GXi_DmaId;
    u32 e;

    if (b != -1) {
        MI_WaitDma(b);
    }
    e = OS_DisableInterrupts();
    GXi_DmaId = a;
    OS_RestoreInterrupts(e);
    return b;
}

void NopFixedPoint(void) {}
