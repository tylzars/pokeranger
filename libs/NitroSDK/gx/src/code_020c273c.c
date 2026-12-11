#include "code_020c273c.h"

void GX_VRAMCNT_SetLCDC_(u32 lcdc);
extern Unk020c2678 gVramBankMasks;

void GX_SetBankForLCDC(u32 lcdc) {
    gVramBankMasks.mUnk_00 |= lcdc;
    GX_VRAMCNT_SetLCDC_(lcdc);
}

void GX_SetBankForSubBG(s32 subBg) {
    gVramBankMasks.mUnk_00 = ~subBg & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_12);
    gVramBankMasks.mUnk_12 = subBg;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}

void GX_SetBankForSubOBJ(s32 subObj) {
    gVramBankMasks.mUnk_00 = ~subObj & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_14);
    gVramBankMasks.mUnk_14 = subObj;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}

void GX_SetBankForSubBGExtPltt(s32 subBgExtPltt) {
    gVramBankMasks.mUnk_00 = ~subBgExtPltt & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_16);
    gVramBankMasks.mUnk_16 = subBgExtPltt;
    switch (subBgExtPltt) {
        case 0x80:
            reg_GXS_DB_DISPCNT |= 0x40000000;
            reg_GX_VRAMCNT_H = 0x82;
            break;
        case 0:
            reg_GXS_DB_DISPCNT &= ~0x40000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}
