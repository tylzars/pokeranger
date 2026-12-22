#include "code_020c26b0.h"
#include "code_020c2b08.h"
#include "code_020c22f0.h"

void GX_SetBankForSubOBJExtPltt(u32 subObjExtPltt) {
    gVramBankMasks.mLcdc = (gVramBankMasks.mLcdc | gVramBankMasks.mSubObjExtPltt) & ~subObjExtPltt;
    gVramBankMasks.mSubObjExtPltt = subObjExtPltt;
    if (subObjExtPltt != 0) {
        if (subObjExtPltt == 0x100) {
            reg_GXS_DB_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_I = 0x83;
        }
    } else {
        reg_GXS_DB_DISPCNT &= ~0x80000000;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}
