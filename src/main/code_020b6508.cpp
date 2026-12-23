#include "main/code_020b6508.h"
#include "main/code_02000f90.h"
#include "code_020c1f28.h"
#include "vram_bank_display_setup.h"
#include "code_020c2540.h"
#include "code_020c2678.h"
#include "code_020c26b0.h"
#include "code_020c273c.h"
#include "code_020c2910.h"
#include "code_020c2b08.h"
#include "code_020c39b8.h"
#include "code_020c4468.h"
#include "code_020c4fd4.h"
#include "code_020c5034.h"
#include "code_020c5094.h"
#include "code_020c52ec.h"
#include "main/code_0206fd84.h"
#include "types.h"
#include "code_020c22f0.h"
#include "code_020c4954.h"
#include "code_020c58cc.h"
#include "registers.h"
#include "main/code_020b0be8.h"
#include "main/code_02000b88.h"

CallQueue *gCallQueue;

#pragma optimize_for_size off
#pragma thumb off

// Carries out one queued call: mostly video changes asked for earlier, done when the queue is run.
void RunQueuedCall(void *queue, QueuedCall *call) {
    switch (call->mCode) {
        // Video memory bank setup, reset and release.
        case QUEUED_CALL_SET_MAIN_BG_BANKS:
            GX_SetBankForBG(call->mArg);
            return;
        case QUEUED_CALL_SET_MAIN_OBJ_BANKS:
            GX_SetBankForOBJ(call->mArg);
            return;
        case QUEUED_CALL_SET_MAIN_BG_EXT_PALETTE_BANKS:
            GX_SetBankForBGExtPltt(call->mArg);
            return;
        case QUEUED_CALL_SET_MAIN_OBJ_EXT_PALETTE_BANKS:
            GX_SetBankForOBJExtPltt(call->mArg);
            return;
        case QUEUED_CALL_SET_TEXTURE_BANKS:
            GX_SetBankForTex(call->mArg);
            return;
        case QUEUED_CALL_SET_TEXTURE_PALETTE_BANKS:
            GX_SetBankForTexPltt(call->mArg);
            return;
        case QUEUED_CALL_SET_CLEAR_IMAGE_BANKS:
            GX_SetBankForClearImage(call->mArg);
            return;
        case QUEUED_CALL_SET_SUB_BG_BANKS:
            GX_SetBankForSubBG(call->mArg);
            return;
        case QUEUED_CALL_SET_SUB_OBJ_BANKS:
            GX_SetBankForSubOBJ(call->mArg);
            return;
        case QUEUED_CALL_SET_SUB_BG_EXT_PALETTE_BANKS:
            GX_SetBankForSubBGExtPltt(call->mArg);
            return;
        case QUEUED_CALL_SET_SUB_OBJ_EXT_PALETTE_BANKS:
            GX_SetBankForSubOBJExtPltt(call->mArg);
            return;
        case QUEUED_CALL_SET_ARM7_BANKS:
            GX_SetBankForARM7(call->mArg);
            return;
        case QUEUED_CALL_SET_LCDC_BANKS:
            GX_SetBankForLCDC(call->mArg);
            return;
        case QUEUED_CALL_RESET_MAIN_BG_BANKS:
            GX_ResetBankForBG();
            return;
        case QUEUED_CALL_RESET_MAIN_OBJ_BANKS:
            GX_ResetBankForOBJ();
            return;
        case QUEUED_CALL_RESET_MAIN_BG_EXT_PALETTE_BANKS:
            GX_ResetBankForBGExtPltt();
            return;
        case QUEUED_CALL_RESET_MAIN_OBJ_EXT_PALETTE_BANKS:
            GX_ResetBankForOBJExtPltt();
            return;
        case QUEUED_CALL_RESET_TEXTURE_BANKS:
            GX_ResetBankForTex();
            return;
        case QUEUED_CALL_RESET_TEXTURE_PALETTE_BANKS:
            GX_ResetBankForTexPltt();
            return;
        case QUEUED_CALL_RESET_CLEAR_IMAGE_BANKS:
            GX_ResetBankForClearImage();
            return;
        case QUEUED_CALL_RESET_SUB_BG_BANKS:
            GX_ResetBankForSubBG();
            return;
        case QUEUED_CALL_RESET_SUB_OBJ_BANKS:
            GX_ResetBankForSubOBJ();
            return;
        case QUEUED_CALL_RESET_SUB_BG_EXT_PALETTE_BANKS:
            GX_ResetBankForSubBGExtPltt();
            return;
        case QUEUED_CALL_RESET_SUB_OBJ_EXT_PALETTE_BANKS:
            GX_ResetBankForSubOBJExtPltt();
            return;
        case 25:
            SetArm7VramBanksToLcdc();
            return;
        case QUEUED_CALL_DISABLE_MAIN_BG_BANKS:
            DisableBankForBG();
            return;
        case QUEUED_CALL_DISABLE_MAIN_OBJ_BANKS:
            DisableBankForOBJ();
            return;
        case QUEUED_CALL_DISABLE_MAIN_BG_EXT_PALETTE_BANKS:
            DisableBankForBGExtPltt();
            return;
        case QUEUED_CALL_DISABLE_MAIN_OBJ_EXT_PALETTE_BANKS:
            DisableBankForOBJExtPltt();
            return;
        case QUEUED_CALL_DISABLE_TEXTURE_BANKS:
            DisableBankForTex();
            return;
        case QUEUED_CALL_DISABLE_TEXTURE_PALETTE_BANKS:
            DisableBankForTexPltt();
            return;
        case QUEUED_CALL_DISABLE_CLEAR_IMAGE_BANKS:
            DisableBankForClearImage();
            return;
        case QUEUED_CALL_DISABLE_SUB_BG_BANKS:
            DisableBankForSubBG();
            return;
        case QUEUED_CALL_DISABLE_SUB_OBJ_BANKS:
            DisableBankForSubOBJ();
            return;
        case QUEUED_CALL_DISABLE_SUB_BG_EXT_PALETTE_BANKS:
            DisableBankForSubBGExtPltt();
            return;
        case QUEUED_CALL_DISABLE_SUB_OBJ_EXT_PALETTE_BANKS:
            DisableBankForSubOBJExtPltt();
            return;
        case 37:
            DisableArm7VramBanks();
            return;
        case QUEUED_CALL_DISABLE_LCDC_BANKS:
            DisableBankForLCDC();
            return;
        // Graphics mode, display on or off, and the display control bits of both screens.
        case QUEUED_CALL_SET_MAIN_DISPLAY_MODE:
            GX_SetGraphicsMode(call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_TURN_OFF_MAIN_DISPLAY:
            GX_DispOff();
            return;
        case QUEUED_CALL_TURN_ON_MAIN_DISPLAY:
            GX_DispOn();
            return;
        case QUEUED_CALL_SET_MAIN_VISIBLE_PLANES:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (call->mArg << 8);
            return;
        case 41:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (call->mArg << 13);
            return;
        case QUEUED_CALL_TURN_OFF_SUB_DISPLAY:
            reg_GXS_DB_DISPCNT &= ~0x10000;
            return;
        case QUEUED_CALL_TURN_ON_SUB_DISPLAY:
            reg_GXS_DB_DISPCNT |= 0x10000;
            return;
        case QUEUED_CALL_SET_SUB_VISIBLE_PLANES:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (call->mArg << 8);
            return;
        case 45:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0xe000) | (call->mArg << 13);
            return;
        case QUEUED_CALL_SET_MAIN_SCREEN_MAP_BASE:
            reg_GX_DISPCNT = (call->mArg << 27) | (reg_GX_DISPCNT & ~0x38000000);
            return;
        case QUEUED_CALL_SET_MAIN_CHARS_BASE:
            reg_GX_DISPCNT = (call->mArg << 24) | (reg_GX_DISPCNT & ~0x7000000);
            return;
        case 50: {
            EnumInt bits = (EnumInt) call->mArg;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | bits;
        }
            return;
        case 51: {
            EnumInt bits = (EnumInt) call->mArg;
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffbfff9f) | bits;
        }
            return;
        // Palette, object, map and tile data uploads for the main screen.
        case QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE:
            GX_LoadBGPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_OBJ_PALETTE:
            GX_LoadOBJPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_OAM:
            GX_LoadOAM((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_OBJ_CHARS:
            GX_LoadOBJ((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG0_SCREEN_MAP:
            LoadBG0Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG1_SCREEN_MAP:
            LoadBG1Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG2_SCREEN_MAP:
            LoadBG2Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG3_SCREEN_MAP:
            LoadBG3Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 60:
            LoadBG2Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 61:
            LoadBG3Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG0_CHARS:
            LoadBG0Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG1_CHARS:
            LoadBG1Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG2_CHARS:
            LoadBG2Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG3_CHARS:
            LoadBG3Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_START_MAIN_BG_EXT_PALETTE_UPLOAD:
            GX_BeginLoadBGExtPltt();
            return;
        case QUEUED_CALL_UPLOAD_MAIN_BG_EXT_PALETTE:
            GX_LoadBGExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_FINISH_MAIN_BG_EXT_PALETTE_UPLOAD:
            GX_EndLoadBGExtPltt();
            return;
        case QUEUED_CALL_START_MAIN_OBJ_EXT_PALETTE_UPLOAD:
            GX_BeginLoadOBJExtPltt();
            return;
        case QUEUED_CALL_UPLOAD_MAIN_OBJ_EXT_PALETTE:
            LoadOBJExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_FINISH_MAIN_OBJ_EXT_PALETTE_UPLOAD:
            EndLoadOBJExtPltt();
            return;
        // Background layer settings, scroll, mosaic and affine matrices of the main screen.
        case QUEUED_CALL_SET_MAIN_BG0_CONTROL:
            reg_G2_BG0CNT = (call->mArg << 14) | (reg_G2_BG0CNT & 0x43) | (call->mArgTwo << 7) |
                            (call->mArgThree << 8) | (call->mArgFour << 2) | (call->mArgFive << 13);
            return;
        case QUEUED_CALL_SET_MAIN_BG1_CONTROL:
            reg_G2_BG1CNT = (call->mArg << 14) | (reg_G2_BG1CNT & 0x43) | (call->mArgTwo << 7) |
                            (call->mArgThree << 8) | (call->mArgFour << 2) | (call->mArgFive << 13);
            return;
        case 74:
            reg_G2_BG2CNT = (call->mArg << 14) | (reg_G2_BG2CNT & 0x43) | (call->mArgTwo << 7) |
                            (call->mArgThree << 8) | (call->mArgFour << 2);
            return;
        case 75:
            reg_G2_BG2CNT = (call->mArg << 14) | (reg_G2_BG2CNT & 0x43) | (call->mArgThree << 8) |
                            (call->mArgFour << 2) | (call->mArgTwo << 13);
            return;
        case 76: {
            EnumInt charBase = (EnumInt) call->mArgFour;
            reg_G2_BG2CNT = (call->mArg << 14) | (reg_G2_BG2CNT & 0x43) | (charBase << 2) | (call->mArgThree << 8) |
                            (call->mArgTwo << 13);
        }
            return;
        case 77: {
            EnumInt screenBase = (EnumInt) call->mArgThree;
            reg_G2_BG2CNT =
                (call->mArg << 14) | (reg_G2_BG2CNT & 0x43) | 128 | (screenBase << 8) | (call->mArgTwo << 13);
        }
            return;
        case 78: {
            EnumInt screenBase = (EnumInt) call->mArgThree;
            reg_G2_BG2CNT =
                (call->mArg << 14) | (reg_G2_BG2CNT & 0x43) | 132 | (screenBase << 8) | (call->mArgTwo << 13);
        }
            return;
        case 79:
            reg_G2_BG2CNT = (call->mArg << 14) | (reg_G2_BG2CNT & 0x43) | (call->mArgTwo << 13);
            return;
        case 80:
            reg_G2_BG3CNT = (call->mArg << 14) | (reg_G2_BG3CNT & 0x43) | (call->mArgTwo << 7) |
                            (call->mArgThree << 8) | (call->mArgFour << 2);
            return;
        case 81:
            reg_G2_BG3CNT = (call->mArg << 14) | (reg_G2_BG3CNT & 0x43) | (call->mArgThree << 8) |
                            (call->mArgFour << 2) | (call->mArgTwo << 13);
            return;
        case 82: {
            EnumInt charBase = (EnumInt) call->mArgFour;
            reg_G2_BG3CNT = (call->mArg << 14) | (reg_G2_BG3CNT & 0x43) | (charBase << 2) | (call->mArgThree << 8) |
                            (call->mArgTwo << 13);
        }
            return;
        case 83: {
            EnumInt screenBase = (EnumInt) call->mArgThree;
            reg_G2_BG3CNT =
                (call->mArg << 14) | (reg_G2_BG3CNT & 0x43) | 128 | (screenBase << 8) | (call->mArgTwo << 13);
        }
            return;
        case 84: {
            EnumInt screenBase = (EnumInt) call->mArgThree;
            reg_G2_BG3CNT =
                (call->mArg << 14) | (reg_G2_BG3CNT & 0x43) | 132 | (screenBase << 8) | (call->mArgTwo << 13);
        }
            return;
        case QUEUED_CALL_SET_MAIN_BG0_PRIORITY:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | call->mArg;
            return;
        case QUEUED_CALL_SET_MAIN_BG1_PRIORITY:
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | call->mArg;
            return;
        case QUEUED_CALL_SET_MAIN_BG2_PRIORITY:
            reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | call->mArg;
            return;
        case QUEUED_CALL_SET_MAIN_BG3_PRIORITY:
            reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | call->mArg;
            return;
        case QUEUED_CALL_SET_MAIN_BG0_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2_BG0CNT |= 0x40;
            } else {
                reg_G2_BG0CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_MAIN_BG1_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2_BG1CNT |= 0x40;
            } else {
                reg_G2_BG1CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_MAIN_BG2_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2_BG2CNT |= 0x40;
            } else {
                reg_G2_BG2CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_MAIN_BG3_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2_BG3CNT |= 0x40;
            } else {
                reg_G2_BG3CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_MAIN_BG_MOSAIC_SIZE:
            ((vu8 *) &reg_G2_MOSAIC)[0] = call->mArg | (call->mArgTwo << 4);
            return;
        case QUEUED_CALL_SET_MAIN_OBJ_MOSAIC_SIZE:
            ((vu8 *) &reg_G2_MOSAIC)[1] = call->mArg | (call->mArgTwo << 4);
            return;
        case QUEUED_CALL_SET_MAIN_BG0_SCROLL:
            reg_G2_BG0OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case QUEUED_CALL_SET_MAIN_BG1_SCROLL:
            reg_G2_BG1OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case QUEUED_CALL_SET_MAIN_BG2_SCROLL:
            reg_G2_BG2OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case QUEUED_CALL_SET_MAIN_BG3_SCROLL:
            reg_G2_BG3OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case QUEUED_CALL_SET_MAIN_BG2_AFFINE:
            G2x_SetBGyAffine_(&reg_G2_BG2PA, (const s32 *) call->mArg, call->mArgTwo, call->mArgThree, call->mArgFour,
                              call->mArgFive);
            return;
        case QUEUED_CALL_SET_MAIN_BG3_AFFINE:
            G2x_SetBGyAffine_(&reg_G2_BG3PA, (const s32 *) call->mArg, call->mArgTwo, call->mArgThree, call->mArgFour,
                              call->mArgFive);
            return;
        // The same uploads and layer settings for the sub screen.
        case QUEUED_CALL_UPLOAD_SUB_BG_PALETTE:
            GXS_LoadBGPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_OBJ_PALETTE:
            GXS_LoadOBJPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_OAM:
            GXS_LoadOAM((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_OBJ_CHARS:
            GXS_LoadOBJ((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG0_SCREEN_MAP:
            LoadBG0ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG1_SCREEN_MAP:
            LoadBG1ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG2_SCREEN_MAP:
            LoadBG2ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG3_SCREEN_MAP:
            LoadBG3ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 109:
            LoadBG2ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 110:
            LoadBG3ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG0_CHARS:
            LoadBG0CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG1_CHARS:
            LoadBG1CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG2_CHARS:
            LoadBG2CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG3_CHARS:
            LoadBG3CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_START_SUB_BG_EXT_PALETTE_UPLOAD:
            BeginLoadBGExtPltt();
            return;
        case QUEUED_CALL_UPLOAD_SUB_BG_EXT_PALETTE:
            GXS_LoadBGExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_FINISH_SUB_BG_EXT_PALETTE_UPLOAD:
            EndLoadBGExtPltt();
            return;
        case QUEUED_CALL_START_SUB_OBJ_EXT_PALETTE_UPLOAD:
            BeginLoadOBJExtPltt();
            return;
        case QUEUED_CALL_UPLOAD_SUB_OBJ_EXT_PALETTE:
            GXS_LoadOBJExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_FINISH_SUB_OBJ_EXT_PALETTE_UPLOAD:
            EndLoadOBJExtPlttSub();
            return;
        case QUEUED_CALL_SET_SUB_BG0_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2S_DB_BG0CNT |= 0x40;
            } else {
                reg_G2S_DB_BG0CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_SUB_BG1_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2S_DB_BG1CNT |= 0x40;
            } else {
                reg_G2S_DB_BG1CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_SUB_BG2_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2S_DB_BG2CNT |= 0x40;
            } else {
                reg_G2S_DB_BG2CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_SUB_BG3_MOSAIC_ENABLED:
            if (call->mArg) {
                reg_G2S_DB_BG3CNT |= 0x40;
            } else {
                reg_G2S_DB_BG3CNT &= ~0x40;
            }
            return;
        case QUEUED_CALL_SET_SUB_BG_MOSAIC_SIZE:
            ((vu8 *) &reg_G2S_DB_MOSAIC)[0] = call->mArg | (call->mArgTwo << 4);
            return;
        case QUEUED_CALL_SET_SUB_OBJ_MOSAIC_SIZE:
            ((vu8 *) &reg_G2S_DB_MOSAIC)[1] = call->mArg | (call->mArgTwo << 4);
            return;
        case QUEUED_CALL_SET_SUB_BG0_SCROLL:
            reg_G2S_DB_BG0OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case QUEUED_CALL_SET_SUB_BG1_SCROLL:
            reg_G2S_DB_BG1OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case QUEUED_CALL_SET_SUB_BG2_SCROLL:
            reg_G2S_DB_BG2OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case QUEUED_CALL_SET_SUB_BG3_SCROLL:
            reg_G2S_DB_BG3OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        // Texture and clear image uploads.
        case QUEUED_CALL_START_TEXTURE_UPLOAD:
            GX_BeginLoadTex();
            return;
        case QUEUED_CALL_UPLOAD_TEXTURE:
            GX_LoadTex((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_FINISH_TEXTURE_UPLOAD:
            GX_EndLoadTex();
            return;
        case 135:
            LoadTexToBank(call->mArg, (const void *) call->mArgTwo, call->mArgThree, call->mArgFour);
            return;
        case QUEUED_CALL_START_TEXTURE_PALETTE_UPLOAD:
            GX_BeginLoadTexPltt();
            return;
        case QUEUED_CALL_UPLOAD_TEXTURE_PALETTE:
            LoadTexPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_FINISH_TEXTURE_PALETTE_UPLOAD:
            EndLoadTexPltt();
            return;
        case 139:
            LoadTexPlttToBank(call->mArg, (const void *) call->mArgTwo, call->mArgThree, call->mArgFour);
            return;
        case QUEUED_CALL_START_CLEAR_IMAGE_UPLOAD:
            GX_BeginLoadClearImage();
            return;
        case QUEUED_CALL_UPLOAD_CLEAR_IMAGE_COLOR:
            GX_LoadClearImageColor((const void *) call->mArg, call->mArgTwo);
            return;
        case QUEUED_CALL_UPLOAD_CLEAR_IMAGE_DEPTH:
            GX_LoadClearImageDepth((const void *) call->mArg, call->mArgTwo);
            return;
        case QUEUED_CALL_FINISH_CLEAR_IMAGE_UPLOAD:
            EndLoadClearImage();
            return;
        // Screen brightness.
        case QUEUED_CALL_SET_MAIN_BRIGHTNESS:
            GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, call->mArg);
            return;
        case QUEUED_CALL_SET_SUB_BRIGHTNESS:
            GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, call->mArg);
            return;
        // Any other function, with up to four arguments.
        case QUEUED_CALL_FUNCTION:
            ((void (*)(void)) call->mArg)();
            return;
        case QUEUED_CALL_FUNCTION_ONE_ARG:
            ((void (*)(s32)) call->mArg)(call->mArgTwo);
            return;
        case QUEUED_CALL_FUNCTION_TWO_ARGS:
            ((void (*)(s32, s32)) call->mArg)(call->mArgTwo, call->mArgThree);
            return;
        case QUEUED_CALL_FUNCTION_THREE_ARGS:
            ((void (*)(s32, s32, s32)) call->mArg)(call->mArgTwo, call->mArgThree, call->mArgFour);
            return;
        case QUEUED_CALL_FUNCTION_FOUR_ARGS:
            ((void (*)(s32, s32, s32, s32)) call->mArg)(call->mArgTwo, call->mArgThree, call->mArgFour, call->mArgFive);
            return;
    }
}
#pragma thumb on

#pragma thumb off

void QueueCall(CallQueue *queue, s32 code) {
    queue->mCalls[queue->mWriteIndex].mCode = code;
    queue->mWriteIndex++;
    if (queue->mWriteIndex >= CALL_QUEUE_SIZE) {
        queue->mWriteIndex = 0;
    }
}

void QueueCallOneArg(CallQueue *queue, s32 code, s32 arg) {
    QueuedCall *call = &queue->mCalls[queue->mWriteIndex];

    call->mCode = code;
    call->mArg = arg;
    queue->mWriteIndex++;
    if (queue->mWriteIndex >= CALL_QUEUE_SIZE) {
        queue->mWriteIndex = 0;
    }
}
#pragma thumb on

#pragma thumb off

void QueueCallTwoArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo) {
    QueuedCall *call = &queue->mCalls[queue->mWriteIndex];
    call->mCode = code;
    call->mArg = arg;
    call->mArgTwo = argTwo;
    queue->mWriteIndex = queue->mWriteIndex + 1;
    if (queue->mWriteIndex >= CALL_QUEUE_SIZE) {
        queue->mWriteIndex = 0;
    }
}

void QueueCallThreeArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo, s32 argThree) {
    QueuedCall *call = &queue->mCalls[queue->mWriteIndex];
    call->mCode = code;
    call->mArg = arg;
    call->mArgTwo = argTwo;
    call->mArgThree = argThree;
    queue->mWriteIndex = queue->mWriteIndex + 1;
    if (queue->mWriteIndex >= CALL_QUEUE_SIZE) {
        queue->mWriteIndex = 0;
    }
}

void QueueCallFourArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo, s32 argThree, s32 argFour) {
    QueuedCall *call = &queue->mCalls[queue->mWriteIndex];
    call->mCode = code;
    call->mArg = arg;
    call->mArgTwo = argTwo;
    call->mArgThree = argThree;
    call->mArgFour = argFour;
    queue->mWriteIndex = queue->mWriteIndex + 1;
    if (queue->mWriteIndex >= CALL_QUEUE_SIZE) {
        queue->mWriteIndex = 0;
    }
}
#pragma thumb on

#pragma thumb off
#pragma optimize_for_size off

void QueueCallFiveArgs(CallQueue *queue, s32 code, s32 arg, s32 argTwo, s32 argThree, s32 argFour, s32 argFive) {
    QueuedCall *call = &queue->mCalls[queue->mWriteIndex];
    call->mCode = code;
    call->mArg = arg;
    call->mArgTwo = argTwo;
    call->mArgThree = argThree;
    call->mArgFour = argFour;
    call->mArgFive = argFive;
    queue->mWriteIndex = queue->mWriteIndex + 1;
    if (queue->mWriteIndex >= CALL_QUEUE_SIZE) {
        queue->mWriteIndex = 0;
    }
}

void RunCallQueue(CallQueue *queue) {
    while (queue->mReadIndex != queue->mWriteIndex &&
           (queue->mReadIndex != 0 || queue->mWriteIndex != CALL_QUEUE_SIZE)) {
        RunQueuedCall(queue, &queue->mCalls[queue->mReadIndex]);
        queue->mReadIndex = queue->mReadIndex + 1;
        if (queue->mReadIndex >= CALL_QUEUE_SIZE) {
            queue->mReadIndex = 0;
        }
    }
}

void FlushCallQueue(CallQueue *queue) {
    if (queue->mHeld != 0) {
        queue->mRunSkipped = 1;
        return;
    }
    RunCallQueue(queue);
}

void *AllocFromIndexedHeap(u32 size, s32 heapIndex) {
    return AllocArenaHeapBlock(gArenaHeaps, heapIndex, size);
}
#pragma thumb on
