#include "code_020c22f0.h"
#include "code_020c2678.h"
#include "vram_bank_display_setup_4.h"
#include "registers.h"

extern Unk020c2678 gVramBankMasks;

u32 func_020c2448(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_02);
}

u32 func_020c2434(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_04);
}

u32 func_020c2410(void) {
    reg_GX_DISPCNT &= ~0x40000000;
    return disableBankForX_(&gVramBankMasks.mUnk_0e);
}

u32 func_020c23ec(void) {
    reg_GX_DISPCNT &= ~0x80000000;
    return disableBankForX_(&gVramBankMasks.mUnk_10);
}

u32 func_020c23d8(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_08);
}

u32 func_020c23c4(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_0a);
}

u32 func_020c23b0(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_0c);
}

u32 func_020c239c(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_06);
}

u32 func_020c2388(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_00);
}

u32 func_020c2374(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_12);
}

u32 func_020c2360(void) {
    return disableBankForX_(&gVramBankMasks.mUnk_14);
}

u32 func_020c2338(void) {
    reg_GXS_DB_DISPCNT &= ~0x40000000;
    return disableBankForX_(&gVramBankMasks.mUnk_16);
}

u32 func_020c2310(void) {
    reg_GXS_DB_DISPCNT &= ~0x80000000;
    return disableBankForX_(&gVramBankMasks.mUnk_18);
}

u16 func_020c2300(void) {
    return gVramBankMasks.mUnk_10;
}

u16 func_020c22f0(void) {
    return gVramBankMasks.mUnk_18;
}
