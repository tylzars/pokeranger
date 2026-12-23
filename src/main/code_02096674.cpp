#include "main/code_02096674.h"
#include "main/code_02096af4.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020a5c54.h"

#pragma thumb on

// Set the highlighted span's text color, one of four.
void SetMessageHighlightColor(UnkStruct_02096674 *runner) {
    u8 textColor;
    switch (runner->mUnk_242c) {
        case 1:
            textColor = 5;
            break;
        case 2:
            textColor = 3;
            break;
        case 3:
            textColor = 7;
            break;
        default:
            textColor = 1;
            break;
    }
    func_02097708(runner->mUnk_0000, textColor, textColor + 1, 15);
}

static inline s32 func_02096890_inline(Unk02001af4 *p) {
    if ((GetHeldKeys(p) & GetTouchOrKeyMask(p)) != 0) {
        return 1;
    }
    return 0;
}

static inline s32 func_02096890_inline_b(Unk02001af4 *p) {
    if ((GetPressedKeys(p) & GetTouchOrKeyMask(p)) != 0) {
        return 1;
    }
    return 0;
}

void SetMessageDefaultColor(UnkStruct_02096674 *runner) {
    runner->mUnk_242c = 0;
    func_02097708(runner->mUnk_0000, 1, 2, 15);
}

void UpdateMessageScript(UnkStruct_02096674 *runner) {
    s32 isHeld;
    s32 isPressed;
    if (func_02096c58(&runner->mUnk_2440) != 0) {
        return;
    }
    if (runner->mUnk_2423 != 8 && runner->mUnk_2423 != 2) {
        isHeld = func_02096890_inline(&gInputMgr->mUnk_1c);
    } else {
        isHeld = func_02096890_inline(&gInputMgr->mUnk_38);
    }
    if (isHeld != 0) {
        if (runner->mUnk_2424 < 10) {
            runner->mUnk_2424++;
        } else {
            runner->mUnk_2428 = 1;
        }
    }
    if (runner->mUnk_240c != 0 && runner->mUnk_2428 == 0) {
        runner->mUnk_240c = runner->mUnk_240c - 1;
        return;
    }
    if (runner->mUnk_2423 != 8 && runner->mUnk_2423 != 2) {
        isPressed = func_02096890_inline_b(&gInputMgr->mUnk_1c);
    } else {
        isPressed = func_02096890_inline_b(&gInputMgr->mUnk_38);
    }
    switch (runner->mUnk_2408) {
        case 1:
            func_02096df4(data_020f4744, runner->mUnk_0000);
            func_0209782c(runner->mUnk_0000, runner->mUnk_2421, runner->mUnk_2422);
            ((HSN::FgmHandle *) &runner->mUnk_2430)->func_v2(31);
            runner->mUnk_2408 = 2;
            break;
        case 3:
            if (isPressed != 0) {
                func_02096d18(data_020f4744);
                ((HSN::FgmHandle *) &runner->mUnk_2430)->func_v2(34);
                StopWazaSound(gWazaSound, 0);
                runner->mUnk_2424 = 0;
                runner->mUnk_2428 = 0;
                runner->mUnk_2408 = 2;
            }
            break;
        case 4:
            if (isPressed != 0) {
                runner->mUnk_2408 = 5;
            }
            break;
        case 5:
            if ((isPressed & 0x100) != 0) {
                runner->mUnk_2408 = 7;
            }
            break;
        case 7:
            func_02096c60(&runner->mUnk_2440);
            func_020977d0(runner->mUnk_0000);
            runner->mUnk_2408 = 8;
            break;
        case 8:
            func_02096dbc(data_020f4744, runner->mUnk_0000);
            ((HSN::FgmHandle *) &runner->mUnk_2430)->func_v2(32);
            runner->mUnk_2408 = 0;
            break;
        case 2:
            if (func_02097738(runner->mUnk_0000) != 0) {
                func_0209774c(runner->mUnk_0000);
            } else {
                while (ExecMessageCommand(runner) != 0) {
                }
            }
            break;
    }
}

// Run one script command; nonzero when the next one may run at once.
s32 ExecMessageCommand(UnkStruct_02096674 *runner) {
    s32 runNext = 0;
    switch (runner->mUnk_2004[runner->mUnk_2404]) {
        case 0:
            runner->mUnk_2404 = -1;
            runner->mUnk_2408 = 4;
            break;
        case 4:
            runner->mUnk_2429 = 1;
            runner->mUnk_2404++;
            SetMessageHighlightColor(runner);
            break;
        case 5:
            runner->mUnk_2429 = runNext;
            runner->mUnk_2404++;
            SetMessageDefaultColor(runner);
            break;
        case 10:
            func_02097768(runner->mUnk_0000);
            if (runner->mUnk_2429 != 0) {
                runner->mUnk_240c = runNext;
            } else {
                runner->mUnk_240c = runner->mUnk_2410;
            }
            runner->mUnk_2404++;
            if (runner->mUnk_240c == 0 || runner->mUnk_2428 != 0) {
                runNext = 1;
            }
            break;
        case 12:
            func_02097778(runner->mUnk_0000);
            runner->mUnk_2404++;
            break;
        case 13: {
            runner->mUnk_2408 = 3;
            UnkStruct_02096d18 *mgr = data_020f4744;
            u32 cursorX = func_020976f4(runner->mUnk_0000);
            func_02096d34(mgr, cursorX + 8, func_020976e0(runner->mUnk_0000) + 9);
            runner->mUnk_2404++;
            break;
        }
        case 24:
            runner->mUnk_2408 = 6;
            runner->mUnk_2404++;
            break;
        case 6:
            runner->mUnk_2404 = runner->mUnk_2404 + 1;
            runner->mUnk_240c = runner->mUnk_2004[runner->mUnk_2404] << 4;
            runner->mUnk_2404++;
            break;
        case 7:
            runner->mUnk_2404 = runner->mUnk_2404 + 1;
            runner->mUnk_240c = runner->mUnk_2004[runner->mUnk_2404];
            runner->mUnk_2404++;
            break;
        case 8:
        case 9:
        case 11:
            runner->mUnk_2404 = runner->mUnk_2404 + 1;
            runner->mUnk_2404++;
            break;
        case 0xff01:
        case 0xff02:
        case 0xff03:
        case 0xff04:
        case 0xff05:
            runner->mUnk_2404++;
            break;
        default:
            func_02097794(runner->mUnk_0000, runner->mUnk_2004[runner->mUnk_2404]);
            if (runner->mUnk_2429 != 0) {
                runner->mUnk_240c = 0;
            } else {
                runner->mUnk_240c = runner->mUnk_240e;
            }
            runner->mUnk_2404++;
            if (runner->mUnk_240c == 0 || runner->mUnk_2428 != 0 || runner->mUnk_2429 != 0) {
                runNext = 1;
            }
            break;
    }
    return runNext;
}
