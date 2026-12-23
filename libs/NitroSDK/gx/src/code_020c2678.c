#include "code_020c2678.h"
#include "code_020c22f0.h"
#include "code_020c2b08.h"

u32 resetBankForX_(u16 *group) {
    u16 banks;

    banks = *group;
    *group = 0;
    gVramBankMasks.mLcdc |= banks;
    GX_VRAMCNT_SetLCDC_(banks);
    return banks;
}
