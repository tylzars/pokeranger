#include "Save/save_message_task.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Menu/menu_screens.h"
#include "Message/message_bitmap_class.h"
#include "Message/message_window.h"
#include "Message/message_window_show_close.h"
#include "Mode/mode_mgr_classes.h"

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
