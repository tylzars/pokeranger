#include "code_020c2540.h"
#include "code_020c2678.h"
#include "registers.h"

extern Unk020c2678 gVramBankMasks;

u32 GX_ResetBankForBG(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_02);
}

u32 GX_ResetBankForOBJ(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_04);
}

u32 GX_ResetBankForBGExtPltt(void) {
    reg_GX_DISPCNT &= ~0x40000000;
    return resetBankForX_(&gVramBankMasks.mUnk_0e);
}

u32 GX_ResetBankForOBJExtPltt(void) {
    reg_GX_DISPCNT &= ~0x80000000;
    return resetBankForX_(&gVramBankMasks.mUnk_10);
}

u32 GX_ResetBankForTex(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_08);
}

u32 GX_ResetBankForTexPltt(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_0a);
}

u32 GX_ResetBankForClearImage(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_0c);
}

u32 func_020c25b8(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_06);
}

u32 GX_ResetBankForSubBG(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_12);
}

u32 GX_ResetBankForSubOBJ(void) {
    return resetBankForX_(&gVramBankMasks.mUnk_14);
}

u32 GX_ResetBankForSubBGExtPltt(void) {
    reg_GXS_DB_DISPCNT &= ~0x40000000;
    return resetBankForX_(&gVramBankMasks.mUnk_16);
}

u32 GX_ResetBankForSubOBJExtPltt(void) {
    reg_GXS_DB_DISPCNT &= ~0x80000000;
    return resetBankForX_(&gVramBankMasks.mUnk_18);
}
