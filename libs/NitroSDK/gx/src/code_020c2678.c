#include "code_020c2678.h"

void GX_VRAMCNT_SetLCDC_(u32 lcdc);
extern Unk020c2678 gVramBankMasks;

u32 resetBankForX_(u16 *group) {
    u16 r;

    r = *group;
    *group = 0;
    gVramBankMasks.mUnk_00 |= r;
    GX_VRAMCNT_SetLCDC_(r);
    return r;
}
