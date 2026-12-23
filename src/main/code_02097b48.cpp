#include "main/code_02097b48.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_0209abc0.h"

#pragma thumb off

SaveMessageTask::SaveMessageTask(s32 a) {
    mState = 0;
    mSaveKind = a;
}

SaveMessageTask::~SaveMessageTask() {}

BOOL UpdateSaveMessageTask(SaveMessageTask *task) {
    switch (task->mState) {
        case 0:
            task->mMessageWindow = ShowMessageWithArgs(1, 0x012e0003, 0, 0, 0, 0);
            {
                MessageWindow *messageWindow = task->mMessageWindow;
                messageWindow->mKeyWaitFgmNumber = 0;
                messageWindow->mEndFgmNumber = 0;
            }
            gModeMgr->vfunc_96(task->mSaveKind, 0);
            task->mState = 1;
            break;
        case 1:
            if (gModeMgr->vfunc_97() != 0) {
                task->mState = 2;
            }
            break;
        case 2:
            if ((task->mMessageWindow->mWindowFlags & MESSAGE_WINDOW_HIDDEN) > 0) {
                task->mState = 3;
                task->mMessageWindow->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
            }
            break;
        case 3:
            return TRUE;
    }
    return FALSE;
}
