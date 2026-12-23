#include "main/code_02096674.h"
#include "main/code_02096af4.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020a5c54.h"

#pragma thumb on

// Set the highlighted span's text color, one of four.
void SetMessageHighlightColor(MessageScript *runner) {
    u8 textColor;
    switch (runner->mHighlightKind) {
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
    SetMsgWindowTextColors(runner->mWindow, textColor, textColor + 1, 15);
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

void SetMessageDefaultColor(MessageScript *runner) {
    runner->mHighlightKind = 0;
    SetMsgWindowTextColors(runner->mWindow, 1, 2, 15);
}

void UpdateMessageScript(MessageScript *runner) {
    s32 isHeld;
    s32 isPressed;
    if (IsObjOpenWinBusy(&runner->mOpenWin) != 0) {
        return;
    }
    if (runner->mUnk_2423 != 8 && runner->mUnk_2423 != 2) {
        isHeld = func_02096890_inline(&gInputMgr->mInput);
    } else {
        isHeld = func_02096890_inline(&gInputMgr->mDirectInput);
    }
    if (isHeld != 0) {
        if (runner->mKeyDownFrames < MSG_SKIP_KEY_DOWN_FRAMES) {
            runner->mKeyDownFrames++;
        } else {
            runner->mSkipsDelays = 1;
        }
    }
    if (runner->mPrintTimer != 0 && runner->mSkipsDelays == 0) {
        runner->mPrintTimer = runner->mPrintTimer - 1;
        return;
    }
    if (runner->mUnk_2423 != 8 && runner->mUnk_2423 != 2) {
        isPressed = func_02096890_inline_b(&gInputMgr->mInput);
    } else {
        isPressed = func_02096890_inline_b(&gInputMgr->mDirectInput);
    }
    switch (runner->mState) {
        case 1:
            AddMsgWindow(gMsgWindowMgr, runner->mWindow);
            OpenMsgWindow(runner->mWindow, runner->mWindowCol, runner->mWindowRow);
            ((HSN::FgmHandle *) &runner->mUnk_2430)->Play(31);
            runner->mState = 2;
            break;
        case 3:
            if (isPressed != 0) {
                HideKeyWaitObj(gMsgWindowMgr);
                ((HSN::FgmHandle *) &runner->mUnk_2430)->Play(34);
                StopWazaSound(gWazaSound, 0);
                runner->mKeyDownFrames = 0;
                runner->mSkipsDelays = 0;
                runner->mState = 2;
            }
            break;
        case 4:
            if (isPressed != 0) {
                runner->mState = 5;
            }
            break;
        case 5:
            if ((isPressed & 0x100) != 0) {
                runner->mState = 7;
            }
            break;
        case 7:
            CloseObjOpenWin(&runner->mOpenWin);
            CloseMsgWindow(runner->mWindow);
            runner->mState = 8;
            break;
        case 8:
            RemoveMsgWindow(gMsgWindowMgr, runner->mWindow);
            ((HSN::FgmHandle *) &runner->mUnk_2430)->Play(32);
            runner->mState = 0;
            break;
        case 2:
            if (IsMsgWindowScrolling(runner->mWindow) != 0) {
                ScrollMsgWindowText(runner->mWindow);
            } else {
                while (ExecMessageCommand(runner) != 0) {
                }
            }
            break;
    }
}

// Run one script command; nonzero when the next one may run at once.
s32 ExecMessageCommand(MessageScript *runner) {
    s32 runNext = 0;
    switch (runner->mCodes[runner->mCodeIndex]) {
        case MSG_CODE_END:
            runner->mCodeIndex = -1;
            runner->mState = 4;
            break;
        case MSG_CODE_HIGHLIGHT_ON:
            runner->mIsHighlighted = 1;
            runner->mCodeIndex++;
            SetMessageHighlightColor(runner);
            break;
        case MSG_CODE_HIGHLIGHT_OFF:
            runner->mIsHighlighted = runNext;
            runner->mCodeIndex++;
            SetMessageDefaultColor(runner);
            break;
        case '\n':
            PrintMsgWindowNewline(runner->mWindow);
            if (runner->mIsHighlighted != 0) {
                runner->mPrintTimer = runNext;
            } else {
                runner->mPrintTimer = runner->mNewlineDelay;
            }
            runner->mCodeIndex++;
            if (runner->mPrintTimer == 0 || runner->mSkipsDelays != 0) {
                runNext = 1;
            }
            break;
        case MSG_CODE_CLEAR:
            ClearMsgWindowText(runner->mWindow);
            runner->mCodeIndex++;
            break;
        case MSG_CODE_KEY_WAIT: {
            runner->mState = 3;
            MsgWindowMgr *mgr = gMsgWindowMgr;
            u32 cursorX = GetMsgWindowPenX(runner->mWindow);
            ShowKeyWaitObj(mgr, cursorX + 8, GetMsgWindowPenY(runner->mWindow) + 9);
            runner->mCodeIndex++;
            break;
        }
        case MSG_CODE_STOP:
            runner->mState = 6;
            runner->mCodeIndex++;
            break;
        case MSG_CODE_PAUSE:
            runner->mCodeIndex = runner->mCodeIndex + 1;
            runner->mPrintTimer = runner->mCodes[runner->mCodeIndex] << 4;
            runner->mCodeIndex++;
            break;
        case MSG_CODE_CHAR_FRAMES:
            runner->mCodeIndex = runner->mCodeIndex + 1;
            runner->mPrintTimer = runner->mCodes[runner->mCodeIndex];
            runner->mCodeIndex++;
            break;
        case 8:
        case 9:
        case MSG_CODE_SOUND:
            runner->mCodeIndex = runner->mCodeIndex + 1;
            runner->mCodeIndex++;
            break;
        case MSG_CODE_COLORS_FF01:
        case MSG_CODE_COLORS_FF02:
        case MSG_CODE_COLORS_FF03:
        case MSG_CODE_COLORS_FF04:
        case MSG_CODE_TEXT_COLORS:
            runner->mCodeIndex++;
            break;
        default:
            PrintMsgWindowChar(runner->mWindow, runner->mCodes[runner->mCodeIndex]);
            if (runner->mIsHighlighted != 0) {
                runner->mPrintTimer = 0;
            } else {
                runner->mPrintTimer = runner->mCharDelay;
            }
            runner->mCodeIndex++;
            if (runner->mPrintTimer == 0 || runner->mSkipsDelays != 0 || runner->mIsHighlighted != 0) {
                runNext = 1;
            }
            break;
    }
    return runNext;
}
