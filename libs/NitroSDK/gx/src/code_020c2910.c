#include "code_020c2910.h"
#include "code_020c2b08.h"
#include "code_020c22f0.h"

void GX_SetBankForClearImage(u32 clrImg) {
    gVramBankMasks.mLcdc = (gVramBankMasks.mLcdc | gVramBankMasks.mClearImage) & ~clrImg;
    gVramBankMasks.mClearImage = clrImg;
    switch (clrImg) {
        case VRAM_BANK_A | VRAM_BANK_B:
            reg_GX_VRAMCNT_A = 0x93;
        case VRAM_BANK_B:
            reg_GX_VRAMCNT_B = 0x9b;
            reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_PRI_MASK;
            break;
        case VRAM_BANK_C | VRAM_BANK_D:
            reg_GX_VRAMCNT_C = 0x93;
        case VRAM_BANK_D:
            reg_GX_VRAMCNT_D = 0x9b;
            reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_PRI_MASK;
            break;
        case VRAM_BANK_NONE:
            reg_G3X_DISP3DCNT &= ~REG_G3X_DISP3DCNT_PRI_MASK;
            break;
        case VRAM_BANK_A:
            reg_GX_VRAMCNT_A = 0x9b;
            reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_PRI_MASK;
            break;
        case VRAM_BANK_C:
            reg_GX_VRAMCNT_C = 0x9b;
            reg_G3X_DISP3DCNT |= REG_G3X_DISP3DCNT_PRI_MASK;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForARM7(s32 arm7) {
    gVramBankMasks.mLcdc = (gVramBankMasks.mLcdc | gVramBankMasks.mUnk_06) & ~arm7;
    gVramBankMasks.mUnk_06 = arm7;
    switch (arm7) {
        case VRAM_BANK_NONE:
            break;
        case VRAM_BANK_C | VRAM_BANK_D:
            reg_GX_VRAMCNT_D = 0x8a;
            reg_GX_VRAMCNT_C = 0x82;
            break;
        case VRAM_BANK_C:
            reg_GX_VRAMCNT_C = 0x82;
            break;
        case VRAM_BANK_D:
            reg_GX_VRAMCNT_D = 0x82;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}
