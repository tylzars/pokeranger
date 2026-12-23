#include "main/code_02096674.h"
#include "main/code_02096af4.h"
#include "main/code_02001af4.h"
#include "main/code_02001afc.h"
#include "main/code_0206fd84.h"
#include "main/code_020a5c54.h"
#include "main/code_020b7ce0.h"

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

static inline BOOL IsTouchOrKeyHeld(InputState *input) {
    if ((GetHeldKeys(input) & GetTouchOrKeyMask(input)) != 0) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsTouchOrKeyPressed(InputState *input) {
    if ((GetPressedKeys(input) & GetTouchOrKeyMask(input)) != 0) {
        return TRUE;
    }
    return FALSE;
}

void SetMessageDefaultColor(MessageScript *runner) {
    runner->mHighlightKind = 0;
    SetMsgWindowTextColors(runner->mWindow, 1, 2, 15);
}

// Runs a message each frame: opens its window, prints it with delays and key waits, then closes it.
void UpdateMessageScript(MessageScript *runner) {
    BOOL isHeld;
    BOOL isPressed;
    if (IsObjOpenWinBusy(&runner->mOpenWin) != FALSE) {
        return;
    }
    if (runner->mUnk_2423 != 8 && runner->mUnk_2423 != 2) {
        isHeld = IsTouchOrKeyHeld(&gInputMgr->mInput);
    } else {
        isHeld = IsTouchOrKeyHeld(&gInputMgr->mDirectInput);
    }
    // Holding a key or the screen long enough skips the print delays.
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
        isPressed = IsTouchOrKeyPressed(&gInputMgr->mInput);
    } else {
        isPressed = IsTouchOrKeyPressed(&gInputMgr->mDirectInput);
    }
    switch (runner->mState) {
        case MSG_STATE_OPEN:
            AddMsgWindow(gMsgWindowMgr, runner->mWindow);
            OpenMsgWindow(runner->mWindow, runner->mWindowCol, runner->mWindowRow);
            runner->mFgmHandle.Play(SE_OPEN_B);
            runner->mState = MSG_STATE_PRINT;
            break;
        case MSG_STATE_KEY_WAIT:
            if (isPressed != 0) {
                HideKeyWaitObj(gMsgWindowMgr);
                runner->mFgmHandle.Play(SE_ENTER_B);
                StopWazaSound(gWazaSound, 0);
                runner->mKeyDownFrames = 0;
                runner->mSkipsDelays = 0;
                runner->mState = MSG_STATE_PRINT;
            }
            break;
        case MSG_STATE_END_WAIT:
            if (isPressed != 0) {
                runner->mState = MSG_STATE_CLOSE_WAIT;
            }
            break;
        case MSG_STATE_CLOSE_WAIT:
            if ((isPressed & 0x100) != 0) {
                runner->mState = MSG_STATE_CLOSE;
            }
            break;
        case MSG_STATE_CLOSE:
            CloseObjOpenWin(&runner->mOpenWin);
            CloseMsgWindow(runner->mWindow);
            runner->mState = MSG_STATE_REMOVE;
            break;
        case MSG_STATE_REMOVE:
            RemoveMsgWindow(gMsgWindowMgr, runner->mWindow);
            runner->mFgmHandle.Play(SE_CLOSE_B);
            runner->mState = MSG_STATE_IDLE;
            break;
        case MSG_STATE_PRINT:
            if (IsMsgWindowScrolling(runner->mWindow) != FALSE) {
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
            runner->mState = MSG_STATE_END_WAIT;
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
            runner->mState = MSG_STATE_KEY_WAIT;
            MsgWindowMgr *mgr = gMsgWindowMgr;
            u32 cursorX = GetMsgWindowPenX(runner->mWindow);
            ShowKeyWaitObj(mgr, cursorX + 8, GetMsgWindowPenY(runner->mWindow) + 9);
            runner->mCodeIndex++;
            break;
        }
        case MSG_CODE_STOP:
            runner->mState = MSG_STATE_STOP;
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
