#include "vram_bank_assign_reset_and_disable.h"
#include "background_screen_and_character_addresses.h"
#include "registers.h"
#include "vram_lock_init_and_release.h"
#include "display_mode_and_brightness.h"

void GX_VRAMCNT_SetLCDC_(u32 lcdc) {
    if (lcdc & VRAM_BANK_BIT_A) {
        reg_GX_VRAMCNT_A = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_B) {
        reg_GX_VRAMCNT_B = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_C) {
        reg_GX_VRAMCNT_C = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_D) {
        reg_GX_VRAMCNT_D = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_E) {
        reg_GX_VRAMCNT_E = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_F) {
        reg_GX_VRAMCNT_F = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_G) {
        reg_GX_VRAMCNT_G = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_H) {
        reg_GX_VRAMCNT_H = 0x80;
    }
    if (lcdc & VRAM_BANK_BIT_I) {
        reg_GX_VRAMCNT_I = 0x80;
    }
}

void GX_SetBankForBG(s32 bg) {
    u16 prevBg = gVramBankMasks.mBg;
    u16 prevLcdc = gVramBankMasks.mLcdc;

    gVramBankMasks.mLcdc = ~bg & (prevLcdc | prevBg);
    gVramBankMasks.mBg = bg;
    switch (bg) {
    case 8:
        reg_GX_VRAMCNT_D = 0x81;
        break;
    case 12:
        reg_GX_VRAMCNT_D = 0x89;
    case 4:
        reg_GX_VRAMCNT_C = 0x81;
        break;
    case 14:
        reg_GX_VRAMCNT_D = 0x91;
    case 6:
        reg_GX_VRAMCNT_C = 0x89;
    case 2:
        reg_GX_VRAMCNT_B = 0x81;
        break;
    case 15:
        reg_GX_VRAMCNT_D = 0x99;
    case 7:
        reg_GX_VRAMCNT_C = 0x91;
    case 3:
        reg_GX_VRAMCNT_B = 0x89;
    case 1:
        reg_GX_VRAMCNT_A = 0x81;
        break;
    case 11:
        reg_GX_VRAMCNT_A = 0x81;
        reg_GX_VRAMCNT_B = 0x89;
        reg_GX_VRAMCNT_D = 0x91;
        break;
    case 13:
        reg_GX_VRAMCNT_D = 0x91;
    case 5:
        reg_GX_VRAMCNT_A = 0x81;
        reg_GX_VRAMCNT_C = 0x89;
        break;
    case 9:
        reg_GX_VRAMCNT_A = 0x81;
        reg_GX_VRAMCNT_D = 0x89;
        break;
    case 10:
        reg_GX_VRAMCNT_B = 0x81;
        reg_GX_VRAMCNT_D = 0x89;
        break;
    case 112:
        reg_GX_VRAMCNT_G = 0x99;
    case 48:
        reg_GX_VRAMCNT_F = 0x91;
    case 16:
        reg_GX_VRAMCNT_E = 0x81;
        break;
    case 80:
        reg_GX_VRAMCNT_G = 0x91;
        reg_GX_VRAMCNT_E = 0x81;
        break;
    case 96:
        reg_GX_VRAMCNT_G = 0x89;
    case 32:
        reg_GX_VRAMCNT_F = 0x81;
        break;
    case 64:
        reg_GX_VRAMCNT_G = 0x81;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForOBJ(s32 obj) {
    gVramBankMasks.mLcdc = ~obj & (gVramBankMasks.mLcdc | gVramBankMasks.mObj);
    gVramBankMasks.mObj = obj;
    switch (obj) {
        case 0:
            break;
        case 0x40:
            reg_GX_VRAMCNT_G = 0x82;
            break;
        case 3:
            reg_GX_VRAMCNT_B = 0x8a;
        case 1:
            reg_GX_VRAMCNT_A = 0x82;
            break;
        case 2:
            reg_GX_VRAMCNT_B = 0x82;
            break;
        case 0x70:
            reg_GX_VRAMCNT_G = 0x9a;
        case 0x30:
            reg_GX_VRAMCNT_F = 0x92;
        case 0x10:
            reg_GX_VRAMCNT_E = 0x82;
            break;
        case 0x50:
            reg_GX_VRAMCNT_G = 0x92;
            reg_GX_VRAMCNT_E = 0x82;
            break;
        case 0x60:
            reg_GX_VRAMCNT_G = 0x8a;
        case 0x20:
            reg_GX_VRAMCNT_F = 0x82;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForBGExtPltt(s32 bgExtPltt) {
    gVramBankMasks.mLcdc = ~bgExtPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mBgExtPltt);
    gVramBankMasks.mBgExtPltt = bgExtPltt;
    switch (bgExtPltt) {
        case 0:
            reg_GX_DISPCNT &= ~0x40000000;
            break;
        case 0x10:
            reg_GX_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_E = 0x84;
            break;
        case 0x40:
            reg_GX_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_G = 0x8c;
            break;
        case 0x60:
            reg_GX_VRAMCNT_G = 0x8c;
        case 0x20:
            reg_GX_VRAMCNT_F = 0x84;
            reg_GX_DISPCNT |= 0x40000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForOBJExtPltt(s32 objExtPltt) {
    gVramBankMasks.mLcdc = ~objExtPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mObjExtPltt);
    gVramBankMasks.mObjExtPltt = objExtPltt;
    switch (objExtPltt) {
        case 0x20:
            reg_GX_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_F = 0x85;
            break;
        case 0x40:
            reg_GX_DISPCNT |= 0x80000000;
            reg_GX_VRAMCNT_G = 0x85;
            break;
        case 0:
            reg_GX_DISPCNT &= ~0x80000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForTex(s32 tex) {
    gVramBankMasks.mLcdc = ~tex & (gVramBankMasks.mLcdc | gVramBankMasks.mTex);
    gVramBankMasks.mTex = tex;
    if (tex == 0) {
        reg_G3X_DISP3DCNT &= 0xcffe;
    } else {
        reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & ~0x3000) | 1;
        switch (tex) {
            case 5:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_C = 0x8b;
                break;
            case 9:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_D = 0x8b;
                break;
            case 10:
                reg_GX_VRAMCNT_B = 0x83;
                reg_GX_VRAMCNT_D = 0x8b;
                break;
            case 11:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_B = 0x8b;
                reg_GX_VRAMCNT_D = 0x93;
                break;
            case 13:
                reg_GX_VRAMCNT_A = 0x83;
                reg_GX_VRAMCNT_C = 0x8b;
                reg_GX_VRAMCNT_D = 0x93;
                break;
            case 8:
                reg_GX_VRAMCNT_D = 0x83;
                break;
            case 12:
                reg_GX_VRAMCNT_D = 0x8b;
            case 4:
                reg_GX_VRAMCNT_C = 0x83;
                break;
            case 14:
                reg_GX_VRAMCNT_D = 0x93;
            case 6:
                reg_GX_VRAMCNT_C = 0x8b;
            case 2:
                reg_GX_VRAMCNT_B = 0x83;
                break;
            case 15:
                reg_GX_VRAMCNT_D = 0x9b;
            case 7:
                reg_GX_VRAMCNT_C = 0x93;
            case 3:
                reg_GX_VRAMCNT_B = 0x8b;
            case 1:
                reg_GX_VRAMCNT_A = 0x83;
                break;
        }
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForTexPltt(s32 texPltt) {
    gVramBankMasks.mLcdc = ~texPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mTexPltt);
    gVramBankMasks.mTexPltt = texPltt;
    switch (texPltt) {
        case 0x40:
            reg_GX_VRAMCNT_G = 0x83;
            break;
        case 0x60:
            reg_GX_VRAMCNT_G = 0x8b;
        case 0x20:
            reg_GX_VRAMCNT_F = 0x83;
            break;
        case 0x70:
            reg_GX_VRAMCNT_G = 0x9b;
        case 0x30:
            reg_GX_VRAMCNT_F = 0x93;
        case 0x10:
            reg_GX_VRAMCNT_E = 0x83;
            break;
        case 0:
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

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

void GX_SetBankForLCDC(u32 lcdc) {
    gVramBankMasks.mLcdc |= lcdc;
    GX_VRAMCNT_SetLCDC_(lcdc);
}

void GX_SetBankForSubBG(s32 subBg) {
    gVramBankMasks.mLcdc = ~subBg & (gVramBankMasks.mLcdc | gVramBankMasks.mSubBg);
    gVramBankMasks.mSubBg = subBg;
    switch (subBg) {
        case 0:
            break;
        case 4:
            reg_GX_VRAMCNT_C = 0x84;
            break;
        case 0x180:
            reg_GX_VRAMCNT_I = 0x81;
        case 0x80:
            reg_GX_VRAMCNT_H = 0x81;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForSubOBJ(s32 subObj) {
    gVramBankMasks.mLcdc = ~subObj & (gVramBankMasks.mLcdc | gVramBankMasks.mSubObj);
    gVramBankMasks.mSubObj = subObj;
    switch (subObj) {
        case 0:
            break;
        case 0x100:
            reg_GX_VRAMCNT_I = 0x82;
            break;
        case 8:
            reg_GX_VRAMCNT_D = 0x84;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

void GX_SetBankForSubBGExtPltt(s32 subBgExtPltt) {
    gVramBankMasks.mLcdc = ~subBgExtPltt & (gVramBankMasks.mLcdc | gVramBankMasks.mSubBgExtPltt);
    gVramBankMasks.mSubBgExtPltt = subBgExtPltt;
    switch (subBgExtPltt) {
        case 0x80:
            reg_GXS_DB_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_H = 0x82;
            break;
        case 0:
            reg_GXS_DB_DISPCNT &= ~0x40000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mLcdc);
}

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

u32 resetBankForX_(u16 *group) {
    u16 banks;

    banks = *group;
    *group = 0;
    gVramBankMasks.mLcdc |= banks;
    GX_VRAMCNT_SetLCDC_(banks);
    return banks;
}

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

u32 disableBankForX_(u16 *group) {
    u32 banks;

    banks = *group;
    *group = 0;
    if (banks & 1) {
        reg_GX_VRAMCNT_A = 0;
    }
    if (banks & 2) {
        reg_GX_VRAMCNT_B = 0;
    }
    if (banks & 4) {
        reg_GX_VRAMCNT_C = 0;
    }
    if (banks & 8) {
        reg_GX_VRAMCNT_D = 0;
    }
    if (banks & 0x10) {
        reg_GX_VRAMCNT_E = 0;
    }
    if (banks & 0x20) {
        reg_GX_VRAMCNT_F = 0;
    }
    if (banks & 0x40) {
        reg_GX_VRAMCNT_G = 0;
    }
    if (banks & 0x80) {
        reg_GX_VRAMCNT_H = 0;
    }
    if (banks & 0x100) {
        reg_GX_VRAMCNT_I = 0;
    }
    OSi_UnlockVram(banks, gVramLockId);
    return banks;
}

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
