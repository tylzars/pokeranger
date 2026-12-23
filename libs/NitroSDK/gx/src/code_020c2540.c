#include "code_020c2540.h"
#include "code_020c2678.h"
#include "registers.h"
#include "code_020c22f0.h"

u32 GX_ResetBankForBG(void) {
    return resetBankForX_(&gVramBankMasks.mBg);
}

u32 GX_ResetBankForOBJ(void) {
    return resetBankForX_(&gVramBankMasks.mObj);
}

u32 GX_ResetBankForBGExtPltt(void) {
    reg_GX_DISPCNT &= ~0x40000000;
    return resetBankForX_(&gVramBankMasks.mBgExtPltt);
}

u32 GX_ResetBankForOBJExtPltt(void) {
    reg_GX_DISPCNT &= ~0x80000000;
    return resetBankForX_(&gVramBankMasks.mObjExtPltt);
}

u32 GX_ResetBankForTex(void) {
    return resetBankForX_(&gVramBankMasks.mTex);
}

u32 GX_ResetBankForTexPltt(void) {
    return resetBankForX_(&gVramBankMasks.mTexPltt);
}

u32 GX_ResetBankForClearImage(void) {
    return resetBankForX_(&gVramBankMasks.mClearImage);
}

u32 SetArm7VramBanksToLcdc(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_06);
}

u32 GX_ResetBankForSubBG(void) {
    return resetBankForX_(&gVramBankMasks.mSubBg);
}

u32 GX_ResetBankForSubOBJ(void) {
    return resetBankForX_(&gVramBankMasks.mSubObj);
}

u32 GX_ResetBankForSubBGExtPltt(void) {
    reg_GXS_DB_DISPCNT &= ~0x40000000;
    return resetBankForX_(&gVramBankMasks.mSubBgExtPltt);
}

u32 GX_ResetBankForSubOBJExtPltt(void) {
    reg_GXS_DB_DISPCNT &= ~0x80000000;
    return resetBankForX_(&gVramBankMasks.mSubObjExtPltt);
}
