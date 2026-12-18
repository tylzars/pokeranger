#include "code_020c460c.h"
#include "cpu_copy_fill.h"
#include "code_020c4468.h"
#include "code_020c2540.h"
#include "code_020c2b08.h"
#include "code_020c833c.h"

extern u32 GXi_DmaId;
extern u32 gObjExtPaletteLoadBase;
extern u32 sOBJExtPltt;

void func_020c4688(const void *a, u32 b, u32 c) {
    u32 d = gObjExtPaletteLoadBase + b;

    if (GXi_DmaId != -1) {
        MI_DmaCopy32Async(GXi_DmaId, a, (void *) d, c, 0, 0);
    } else {
        MIi_CpuCopy32(a, (void *) d, c);
    }
}

void func_020c4630(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForOBJExtPltt(sOBJExtPltt);
    sOBJExtPltt = 0;
    gObjExtPaletteLoadBase = 0;
}

void func_020c460c(void) {
    data_020f68ec = GX_ResetBankForSubBGExtPltt();
}
