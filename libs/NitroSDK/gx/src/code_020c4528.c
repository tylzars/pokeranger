#include "code_020c4528.h"
#include "code_020c4468.h"
#include "code_020c2540.h"
#include "code_020c273c.h"
#include "code_020c833c.h"

extern u32 GXi_DmaId;

void func_020c454c(void) {
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubBGExtPltt(data_020f68ec);
    data_020f68ec = 0;
}

void func_020c4528(void) {
    data_020f6904 = GX_ResetBankForSubOBJExtPltt();
}
