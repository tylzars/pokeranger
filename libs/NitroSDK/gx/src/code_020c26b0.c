#include "code_020c26b0.h"
#include "code_020c2b08.h"

extern u16 gVramBankMasks[13];

void GX_SetBankForSubOBJExtPltt(u32 subObjExtPltt) {
    gVramBankMasks[0] = (gVramBankMasks[0] | gVramBankMasks[12]) & ~subObjExtPltt;
    gVramBankMasks[12] = subObjExtPltt;
    if (subObjExtPltt != 0) {
        if (subObjExtPltt == 0x100) {
            reg_GXS_DB_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_I = 0x83;
        }
    } else {
        reg_GXS_DB_DISPCNT &= ~0x80000000;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks[0]);
}
