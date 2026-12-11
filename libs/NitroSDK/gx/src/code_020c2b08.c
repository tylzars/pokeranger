#include "code_020c2b08.h"

extern Unk020c2678 gVramBankMasks;

void *G2_GetBG0ScrPtr(void) {
    u32 control;
    u32 offset;

    control = reg_G2_BG0CNT;
    offset = (reg_GX_DISPCNT & 0x38000000) >> 27;
    control &= 0x1f00;
    offset <<= 16;
    control = (s32) control >> 8;
    return (void *) (offset + 0x6000000 + (control << 11));
}

void *G2S_GetBG0ScrPtr(void) {
    u32 control;

    control = reg_G2S_DB_BG0CNT;
    control &= 0x1f00;
    control = (s32) control >> 8;
    return (void *) ((control << 11) + 0x6200000);
}

void *G2_GetBG1ScrPtr(void) {
    u32 control;
    u32 offset;

    control = reg_G2_BG1CNT;
    offset = (reg_GX_DISPCNT & 0x38000000) >> 27;
    control &= 0x1f00;
    offset <<= 16;
    control = (s32) control >> 8;
    return (void *) (offset + 0x6000000 + (control << 11));
}

void *G2S_GetBG1ScrPtr(void) {
    u32 control;

    control = reg_G2S_DB_BG1CNT;
    control &= 0x1f00;
    control = (s32) control >> 8;
    return (void *) ((control << 11) + 0x6200000);
}

void *G2_GetBG2ScrPtr(void) {
    u32 mode;
    u32 control;
    u32 offset;
    u32 block;

    mode = reg_GX_DISPCNT & 0x7;
    control = reg_G2_BG2CNT;
    offset = ((reg_GX_DISPCNT & 0x38000000) >> 27) << 16;
    block = (control & 0x1f00) >> 8;
    switch (mode) {
        case BGMODE_ID_0:
        case BGMODE_ID_1:
        case BGMODE_ID_2:
        case BGMODE_ID_3:
        case BGMODE_ID_4:
            return (void *) (offset + 0x6000000 + (block << 11));
        case BGMODE_ID_5:
            if (control & 0x80) {
                return (void *) ((block << 14) + 0x6000000);
            }
            return (void *) (offset + 0x6000000 + (block << 11));
        case BGMODE_ID_6:
            return (void *) 0x6000000;
    }
    return 0;
}

// Returns the sub engine BG VRAM address of the screen base block set in BG2CNT.
void *G2S_GetBG2ScrPtr(void) {
    u32 mode;
    u32 control;
    u32 block;

    mode = reg_GXS_DB_DISPCNT & 0x7;
    control = reg_G2S_DB_BG2CNT;
    block = (control & 0x1f00) >> 8;
    switch (mode) {
        case BGMODE_ID_0:
        case BGMODE_ID_1:
        case BGMODE_ID_2:
        case BGMODE_ID_3:
        case BGMODE_ID_4:
            return (void *) ((block << 11) + 0x6200000);
        case BGMODE_ID_5:
            if (control & 0x80) {
                return (void *) ((block << 14) + 0x6200000);
            }
            return (void *) ((block << 11) + 0x6200000);
        case BGMODE_ID_6:
            return 0;
    }
    return 0;
}

// Returns the main engine BG VRAM address of the screen base block set in BG3CNT.
void *G2_GetBG3ScrPtr(void) {
    u32 mode;
    u32 control;
    u32 offset;
    u32 block;

    mode = reg_GX_DISPCNT & 0x7;
    control = reg_G2_BG3CNT;
    offset = ((reg_GX_DISPCNT & 0x38000000) >> 27) << 16;
    block = (control & 0x1f00) >> 8;
    switch (mode) {
        case BGMODE_ID_0:
        case BGMODE_ID_1:
        case BGMODE_ID_2:
            return (void *) (offset + 0x6000000 + (block << 11));
        case BGMODE_ID_3:
        case BGMODE_ID_4:
        case BGMODE_ID_5:
            if (control & 0x80) {
                return (void *) ((block << 14) + 0x6000000);
            }
            return (void *) (offset + 0x6000000 + (block << 11));
        case BGMODE_ID_6:
            return 0;
    }
    return 0;
}

// Returns the sub engine BG VRAM address of the screen base block set in BG3CNT.
void *G2S_GetBG3ScrPtr(void) {
    u32 mode;
    u32 control;
    u32 block;

    mode = reg_GXS_DB_DISPCNT & 0x7;
    control = reg_G2S_DB_BG3CNT;
    block = (control & 0x1f00) >> 8;
    switch (mode) {
        case BGMODE_ID_0:
        case BGMODE_ID_1:
        case BGMODE_ID_2:
            return (void *) ((block << 11) + 0x6200000);
        case BGMODE_ID_3:
        case BGMODE_ID_4:
        case BGMODE_ID_5:
            if (control & 0x80) {
                return (void *) ((block << 14) + 0x6200000);
            }
            return (void *) ((block << 11) + 0x6200000);
        case BGMODE_ID_6:
            return 0;
    }
    return 0;
}

// Returns the main engine BG VRAM address of the character base block set in BG0CNT.
void *G2_GetBG0CharPtr(void) {
    u32 control;
    u32 offset;

    control = reg_G2_BG0CNT;
    offset = (reg_GX_DISPCNT & 0x7000000) >> 24;
    control &= 0x3c;
    offset <<= 16;
    control = (s32) control >> 2;
    return (void *) (offset + 0x6000000 + (control << 14));
}

void *G2S_GetBG0CharPtr(void) {
    u32 control;

    control = reg_G2S_DB_BG0CNT;
    control &= 0x3c;
    control = (s32) control >> 2;
    return (void *) ((control << 14) + 0x6200000);
}

void *G2_GetBG1CharPtr(void) {
    u32 control;
    u32 offset;

    control = reg_G2_BG1CNT;
    offset = (reg_GX_DISPCNT & 0x7000000) >> 24;
    control &= 0x3c;
    offset <<= 16;
    control = (s32) control >> 2;
    return (void *) (offset + 0x6000000 + (control << 14));
}

void *G2S_GetBG1CharPtr(void) {
    u32 control;

    control = reg_G2S_DB_BG1CNT;
    control &= 0x3c;
    control = (s32) control >> 2;
    return (void *) ((control << 14) + 0x6200000);
}

void *G2_GetBG2CharPtr(void) {
    s32 mode;
    u32 control;

    mode = reg_GX_DISPCNT & 0x7;
    control = reg_G2_BG2CNT;
    if (mode < 5 || !(control & 0x80)) {
        return (void *) ((((reg_GX_DISPCNT & 0x7000000) >> 24) << 16) + 0x6000000 + (((control & 0x3c) >> 2) << 14));
    }
    return 0;
}

// Returns the sub engine BG VRAM address of the character base block set in BG2CNT,
// or 0 in mode 5 or 6 with the 256 color bit set.
void *G2S_GetBG2CharPtr(void) {
    s32 mode;
    u32 control;

    mode = reg_GXS_DB_DISPCNT & 0x7;
    control = reg_G2S_DB_BG2CNT;
    if (mode < 5 || !(control & 0x80)) {
        return (void *) ((((control & 0x3c) >> 2) << 14) + 0x6200000);
    }
    return 0;
}

// Returns the main engine BG VRAM address of the character base block set in BG3CNT,
// or 0 when the mode is 6 or higher or in mode 3 to 5 with the 256 color bit set.
void *G2_GetBG3CharPtr(void) {
    s32 mode;
    u32 control;

    mode = reg_GX_DISPCNT & 0x7;
    control = reg_G2_BG3CNT;
    if (mode < 3 || (mode < 6 && !(control & 0x80))) {
        return (void *) ((((reg_GX_DISPCNT & 0x7000000) >> 24) << 16) + 0x6000000 + (((control & 0x3c) >> 2) << 14));
    }
    return 0;
}

// Returns the sub engine BG VRAM address of the character base block set in BG3CNT,
// or 0 when the mode is 6 or higher or in mode 3 to 5 with the 256 color bit set.
void *G2S_GetBG3CharPtr(void) {
    s32 mode;
    u32 control;

    mode = reg_GXS_DB_DISPCNT & 0x7;
    control = reg_G2S_DB_BG3CNT;
    if (mode < 3 || (mode < 6 && !(control & 0x80))) {
        return (void *) ((((control & 0x3c) >> 2) << 14) + 0x6200000);
    }
    return 0;
}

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
    u16 b = gVramBankMasks.mUnk_02;
    u16 c = gVramBankMasks.mUnk_00;

    gVramBankMasks.mUnk_00 = ~bg & (c | b);
    gVramBankMasks.mUnk_02 = bg;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}

void GX_SetBankForOBJ(s32 obj) {
    gVramBankMasks.mUnk_00 = ~obj & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_04);
    gVramBankMasks.mUnk_04 = obj;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}

void GX_SetBankForBGExtPltt(s32 bgExtPltt) {
    gVramBankMasks.mUnk_00 = ~bgExtPltt & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_0e);
    gVramBankMasks.mUnk_0e = bgExtPltt;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}

void GX_SetBankForOBJExtPltt(s32 objExtPltt) {
    gVramBankMasks.mUnk_00 = ~objExtPltt & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_10);
    gVramBankMasks.mUnk_10 = objExtPltt;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}

void GX_SetBankForTex(s32 tex) {
    gVramBankMasks.mUnk_00 = ~tex & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_08);
    gVramBankMasks.mUnk_08 = tex;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}

void GX_SetBankForTexPltt(s32 texPltt) {
    gVramBankMasks.mUnk_00 = ~texPltt & (gVramBankMasks.mUnk_00 | gVramBankMasks.mUnk_0a);
    gVramBankMasks.mUnk_0a = texPltt;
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
    GX_VRAMCNT_SetLCDC_(gVramBankMasks.mUnk_00);
}
