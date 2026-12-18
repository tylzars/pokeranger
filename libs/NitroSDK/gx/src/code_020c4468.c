#include "code_020c4468.h"
#include "code_020c26b0.h"
#include "code_020c833c.h"

extern u32 GXi_DmaId;

void func_020c4468(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubOBJExtPltt(data_020f6904);
    data_020f6904 = 0;
}
