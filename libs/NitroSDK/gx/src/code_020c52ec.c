#include "code_020c52ec.h"
#include "code_020c2910.h"
#include "code_020c833c.h"

extern u32 GXi_DmaId;
extern u32 gClearImageLoadBankMask;
extern u8 *gClearImageLoadBase;

void func_020c52ec(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForClearImage(gClearImageLoadBankMask);
    gClearImageLoadBankMask = 0;
    gClearImageLoadBase = 0;
}
