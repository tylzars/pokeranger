#include "main/code_02097b48.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_0209abc0.h"
#include "main/code_0201dba4.h"

#pragma thumb off

SaveMessageTask::SaveMessageTask(s32 saveKind) {
    mState = SAVE_MESSAGE_STATE_START;
    mSaveKind = saveKind;
}

SaveMessageTask::~SaveMessageTask() {}

BOOL UpdateSaveMessageTask(SaveMessageTask *task) {
    switch (task->mState) {
        case SAVE_MESSAGE_STATE_START:
            task->mMessageWindow = ShowMessageWithArgs(1, 0x012e0003, 0, 0, 0, 0);
            {
                MessageWindow *messageWindow = task->mMessageWindow;
                messageWindow->mKeyWaitFgmNumber = 0;
                messageWindow->mEndFgmNumber = 0;
            }
            gModeMgr->RequestSave(task->mSaveKind, 0);
            task->mState = SAVE_MESSAGE_STATE_WAIT_SAVE;
            break;
        case SAVE_MESSAGE_STATE_WAIT_SAVE:
            if (gModeMgr->IsSaveDone() != FALSE) {
                task->mState = SAVE_MESSAGE_STATE_WAIT_WINDOW;
            }
            break;
        case SAVE_MESSAGE_STATE_WAIT_WINDOW:
            if ((task->mMessageWindow->mWindowFlags & MESSAGE_WINDOW_HIDDEN) > 0) {
                task->mState = SAVE_MESSAGE_STATE_DONE;
                task->mMessageWindow->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
            }
            break;
        case SAVE_MESSAGE_STATE_DONE:
            return TRUE;
    }
    return FALSE;
}
