#include "code_020c22f0.h"
#include "code_020c2678.h"
#include "vram_bank_display_setup_4.h"
#include "registers.h"

VramBankMasks gVramBankMasks;

u32 DisableBankForBG(void) {
    return disableBankForX_(&gVramBankMasks.mBg);
}

u32 DisableBankForOBJ(void) {
    return disableBankForX_(&gVramBankMasks.mObj);
}

u32 DisableBankForBGExtPltt(void) {
    reg_GX_DISPCNT &= ~0x40000000;
    return disableBankForX_(&gVramBankMasks.mBgExtPltt);
}

u32 DisableBankForOBJExtPltt(void) {
    reg_GX_DISPCNT &= ~0x80000000;
    return disableBankForX_(&gVramBankMasks.mObjExtPltt);
}

u32 DisableBankForTex(void) {
    return disableBankForX_(&gVramBankMasks.mTex);
}

u32 DisableBankForTexPltt(void) {
    return disableBankForX_(&gVramBankMasks.mTexPltt);
}

u32 DisableBankForClearImage(void) {
    return disableBankForX_(&gVramBankMasks.mClearImage);
}

u32 DisableArm7VramBanks(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_06);
}

u32 DisableBankForLCDC(void) {
    return disableBankForX_(&gVramBankMasks.mLcdc);
}

u32 DisableBankForSubBG(void) {
    return disableBankForX_(&gVramBankMasks.mSubBg);
}

u32 DisableBankForSubOBJ(void) {
    return disableBankForX_(&gVramBankMasks.mSubObj);
}

u32 DisableBankForSubBGExtPltt(void) {
    reg_GXS_DB_DISPCNT &= ~0x40000000;
    return disableBankForX_(&gVramBankMasks.mSubBgExtPltt);
}

u32 DisableBankForSubOBJExtPltt(void) {
    reg_GXS_DB_DISPCNT &= ~0x80000000;
    return disableBankForX_(&gVramBankMasks.mSubObjExtPltt);
}

u16 GetObjExtPlttBank(void) {
    return gVramBankMasks.mObjExtPltt;
}

u16 GetSubObjExtPlttBank(void) {
    return gVramBankMasks.mSubObjExtPltt;
}
