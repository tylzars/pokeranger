#include "main/code_0201d678.h"
#include "main/code_0201d528.h"

#pragma thumb off
void ResetBgHandle(BgHandle *handle) {
    SetBgHandleRegistered(handle, FALSE);
    handle->mUnk_06 = -1;
    handle->mUnk_08 = 0x1000;
}
#pragma thumb on
