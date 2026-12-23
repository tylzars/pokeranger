#include "main/code_02097b48.h"
#include "main/code_020346f0.h"
#include "main/code_0206fd84.h"
#include "main/code_02097e70.h"
#include "main/code_02098a3c.h"
#include "main/code_0209abc0.h"

#pragma thumb off

UnkStruct_02097b48::UnkStruct_02097b48(s32 a) {
    mState = 0;
    mUnk_08 = a;
}

UnkStruct_02097b48::~UnkStruct_02097b48() {}

BOOL func_02097b48(UnkStruct_02097b48 *task) {
    switch (task->mState) {
        case 0:
            task->mMessageWindow = ShowMessageWithArgs(1, 0x012e0003, 0, 0, 0, 0);
            {
                MessageWindow *window = task->mMessageWindow;
                window->mUnk_f4 = 0;
                window->mUnk_f6 = 0;
            }
            data_020f18c8->vfunc_96(task->mUnk_08, 0);
            task->mState = 1;
            break;
        case 1:
            if (data_020f18c8->vfunc_97() != 0) {
                task->mState = 2;
            }
            break;
        case 2:
            if ((task->mMessageWindow->mUnk_4d & 2) > 0) {
                task->mState = 3;
                task->mMessageWindow->mUnk_4d |= 7;
            }
            break;
        case 3:
            return TRUE;
    }
    return FALSE;
}
