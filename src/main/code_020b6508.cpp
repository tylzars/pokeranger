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
        case 1:
            GX_SetBankForBG(call->mArg);
            return;
        case 2:
            GX_SetBankForOBJ(call->mArg);
            return;
        case 3:
            GX_SetBankForBGExtPltt(call->mArg);
            return;
        case 4:
            GX_SetBankForOBJExtPltt(call->mArg);
            return;
        case 5:
            GX_SetBankForTex(call->mArg);
            return;
        case 6:
            GX_SetBankForTexPltt(call->mArg);
            return;
        case 7:
            GX_SetBankForClearImage(call->mArg);
            return;
        case 8:
            GX_SetBankForSubBG(call->mArg);
            return;
        case 9:
            GX_SetBankForSubOBJ(call->mArg);
            return;
        case 10:
            GX_SetBankForSubBGExtPltt(call->mArg);
            return;
        case 11:
            GX_SetBankForSubOBJExtPltt(call->mArg);
            return;
        case 12:
            GX_SetBankForARM7(call->mArg);
            return;
        case 13:
            GX_SetBankForLCDC(call->mArg);
            return;
        case 14:
            GX_ResetBankForBG();
            return;
        case 15:
            GX_ResetBankForOBJ();
            return;
        case 16:
            GX_ResetBankForBGExtPltt();
            return;
        case 17:
            GX_ResetBankForOBJExtPltt();
            return;
        case 18:
            GX_ResetBankForTex();
            return;
        case 19:
            GX_ResetBankForTexPltt();
            return;
        case 20:
            GX_ResetBankForClearImage();
            return;
        case 21:
            GX_ResetBankForSubBG();
            return;
        case 22:
            GX_ResetBankForSubOBJ();
            return;
        case 23:
            GX_ResetBankForSubBGExtPltt();
            return;
        case 24:
            GX_ResetBankForSubOBJExtPltt();
            return;
        case 25:
            SetArm7VramBanksToLcdc();
            return;
        case 26:
            DisableBankForBG();
            return;
        case 27:
            DisableBankForOBJ();
            return;
        case 28:
            DisableBankForBGExtPltt();
            return;
        case 29:
            DisableBankForOBJExtPltt();
            return;
        case 30:
            DisableBankForTex();
            return;
        case 31:
            DisableBankForTexPltt();
            return;
        case 32:
            DisableBankForClearImage();
            return;
        case 33:
            DisableBankForSubBG();
            return;
        case 34:
            DisableBankForSubOBJ();
            return;
        case 35:
            DisableBankForSubBGExtPltt();
            return;
        case 36:
            DisableBankForSubOBJExtPltt();
            return;
        case 37:
            DisableArm7VramBanks();
            return;
        case 38:
            DisableBankForLCDC();
            return;
        // Graphics mode, display on or off, and the display control bits of both screens.
        case 39:
            GX_SetGraphicsMode(call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 43:
            GX_DispOff();
            return;
        case 42:
            GX_DispOn();
            return;
        case 40:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (call->mArg << 8);
            return;
        case 41:
            reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (call->mArg << 13);
            return;
        case 47:
            reg_GXS_DB_DISPCNT &= ~0x10000;
            return;
        case 46:
            reg_GXS_DB_DISPCNT |= 0x10000;
            return;
        case 44:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (call->mArg << 8);
            return;
        case 45:
            reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0xe000) | (call->mArg << 13);
            return;
        case 48:
            reg_GX_DISPCNT = (call->mArg << 27) | (reg_GX_DISPCNT & ~0x38000000);
            return;
        case 49:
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
        case 54:
            GX_LoadBGPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 55:
            GX_LoadOBJPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 53:
            GX_LoadOAM((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 52:
            GX_LoadOBJ((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 56:
            LoadBG0Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 57:
            LoadBG1Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 58:
            LoadBG2Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 59:
            LoadBG3Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 60:
            LoadBG2Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 61:
            LoadBG3Scr((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 62:
            LoadBG0Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 63:
            LoadBG1Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 64:
            LoadBG2Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 65:
            LoadBG3Char((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 66:
            GX_BeginLoadBGExtPltt();
            return;
        case 67:
            GX_LoadBGExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 68:
            GX_EndLoadBGExtPltt();
            return;
        case 69:
            GX_BeginLoadOBJExtPltt();
            return;
        case 70:
            LoadOBJExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 71:
            EndLoadOBJExtPltt();
            return;
        // Background layer settings, scroll, mosaic and affine matrices of the main screen.
        case 72:
            reg_G2_BG0CNT = (call->mArg << 14) | (reg_G2_BG0CNT & 0x43) | (call->mArgTwo << 7) |
                            (call->mArgThree << 8) | (call->mArgFour << 2) | (call->mArgFive << 13);
            return;
        case 73:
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
        case 85:
            reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | call->mArg;
            return;
        case 86:
            reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | call->mArg;
            return;
        case 87:
            reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | call->mArg;
            return;
        case 88:
            reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | call->mArg;
            return;
        case 89:
            if (call->mArg) {
                reg_G2_BG0CNT |= 0x40;
            } else {
                reg_G2_BG0CNT &= ~0x40;
            }
            return;
        case 90:
            if (call->mArg) {
                reg_G2_BG1CNT |= 0x40;
            } else {
                reg_G2_BG1CNT &= ~0x40;
            }
            return;
        case 91:
            if (call->mArg) {
                reg_G2_BG2CNT |= 0x40;
            } else {
                reg_G2_BG2CNT &= ~0x40;
            }
            return;
        case 92:
            if (call->mArg) {
                reg_G2_BG3CNT |= 0x40;
            } else {
                reg_G2_BG3CNT &= ~0x40;
            }
            return;
        case 93:
            ((vu8 *) &reg_G2_MOSAIC)[0] = call->mArg | (call->mArgTwo << 4);
            return;
        case 94:
            ((vu8 *) &reg_G2_MOSAIC)[1] = call->mArg | (call->mArgTwo << 4);
            return;
        case 95:
            reg_G2_BG0OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case 96:
            reg_G2_BG1OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case 97:
            reg_G2_BG2OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case 98:
            reg_G2_BG3OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case 99:
            G2x_SetBGyAffine_(&reg_G2_BG2PA, (const s32 *) call->mArg, call->mArgTwo, call->mArgThree, call->mArgFour,
                              call->mArgFive);
            return;
        case 100:
            G2x_SetBGyAffine_(&reg_G2_BG3PA, (const s32 *) call->mArg, call->mArgTwo, call->mArgThree, call->mArgFour,
                              call->mArgFive);
            return;
        // The same uploads and layer settings for the sub screen.
        case 103:
            GXS_LoadBGPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 104:
            GXS_LoadOBJPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 102:
            GXS_LoadOAM((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 101:
            GXS_LoadOBJ((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 105:
            LoadBG0ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 106:
            LoadBG1ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 107:
            LoadBG2ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 108:
            LoadBG3ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 109:
            LoadBG2ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 110:
            LoadBG3ScrSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 111:
            LoadBG0CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 112:
            LoadBG1CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 113:
            LoadBG2CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 114:
            LoadBG3CharSub((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 115:
            BeginLoadBGExtPltt();
            return;
        case 116:
            GXS_LoadBGExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 117:
            EndLoadBGExtPltt();
            return;
        case 118:
            BeginLoadOBJExtPltt();
            return;
        case 119:
            GXS_LoadOBJExtPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 120:
            EndLoadOBJExtPlttSub();
            return;
        case 121:
            if (call->mArg) {
                reg_G2S_DB_BG0CNT |= 0x40;
            } else {
                reg_G2S_DB_BG0CNT &= ~0x40;
            }
            return;
        case 122:
            if (call->mArg) {
                reg_G2S_DB_BG1CNT |= 0x40;
            } else {
                reg_G2S_DB_BG1CNT &= ~0x40;
            }
            return;
        case 123:
            if (call->mArg) {
                reg_G2S_DB_BG2CNT |= 0x40;
            } else {
                reg_G2S_DB_BG2CNT &= ~0x40;
            }
            return;
        case 124:
            if (call->mArg) {
                reg_G2S_DB_BG3CNT |= 0x40;
            } else {
                reg_G2S_DB_BG3CNT &= ~0x40;
            }
            return;
        case 125:
            ((vu8 *) &reg_G2S_DB_MOSAIC)[0] = call->mArg | (call->mArgTwo << 4);
            return;
        case 126:
            ((vu8 *) &reg_G2S_DB_MOSAIC)[1] = call->mArg | (call->mArgTwo << 4);
            return;
        case 127:
            reg_G2S_DB_BG0OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case 128:
            reg_G2S_DB_BG1OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case 129:
            reg_G2S_DB_BG2OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        case 130:
            reg_G2S_DB_BG3OFS = (call->mArg & 0x1ff) | ((call->mArgTwo << 16) & 0x01ff0000);
            return;
        // Texture and clear image uploads.
        case 132:
            GX_BeginLoadTex();
            return;
        case 133:
            GX_LoadTex((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 134:
            GX_EndLoadTex();
            return;
        case 135:
            LoadTexToBank(call->mArg, (const void *) call->mArgTwo, call->mArgThree, call->mArgFour);
            return;
        case 136:
            GX_BeginLoadTexPltt();
            return;
        case 137:
            LoadTexPltt((const void *) call->mArg, call->mArgTwo, call->mArgThree);
            return;
        case 138:
            EndLoadTexPltt();
            return;
        case 139:
            LoadTexPlttToBank(call->mArg, (const void *) call->mArgTwo, call->mArgThree, call->mArgFour);
            return;
        case 140:
            GX_BeginLoadClearImage();
            return;
        case 141:
            GX_LoadClearImageColor((const void *) call->mArg, call->mArgTwo);
            return;
        case 142:
            GX_LoadClearImageDepth((const void *) call->mArg, call->mArgTwo);
            return;
        case 143:
            EndLoadClearImage();
            return;
        // Screen brightness.
        case 145:
            GXx_SetMasterBrightness_(&reg_GX_MASTER_BRIGHT, call->mArg);
            return;
        case 146:
            GXx_SetMasterBrightness_(&reg_GXS_DB_MASTER_BRIGHT, call->mArg);
            return;
        // Any other function, with up to four arguments.
        case 147:
            ((void (*)(void)) call->mArg)();
            return;
        case 148:
            ((void (*)(s32)) call->mArg)(call->mArgTwo);
            return;
        case 149:
            ((void (*)(s32, s32)) call->mArg)(call->mArgTwo, call->mArgThree);
            return;
        case 150:
            ((void (*)(s32, s32, s32)) call->mArg)(call->mArgTwo, call->mArgThree, call->mArgFour);
            return;
        case 151:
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
