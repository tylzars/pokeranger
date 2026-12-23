#include "main/code_0201d678.h"
#include "main/code_0201d528.h"

#pragma thumb off
void ResetBgHandle(BgHandle *handle) {
    SetBgHandleRegistered(handle, FALSE);
    handle->mBg = -1;
    handle->mPriority = 0x1000;
}
#pragma thumb on
