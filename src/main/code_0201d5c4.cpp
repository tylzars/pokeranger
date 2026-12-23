#include "main/code_0201d5c4.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d678.h"
#include "main/code_0201d528.h"
#include "main/code_020b20e8.h"
#include "main/code_0201d4e4.h"

#pragma thumb off

BgHandle::~BgHandle() {
    ResetBgHandle(this);
}

void SetBgHandleBg(BgHandle &handle, s32 bgNumber) {
    SetBgHandleRegistered(&handle, FALSE);
    handle.mBg = bgNumber;
    SetBgHandleRegistered(&handle, TRUE);
}

void ActivateBgHandle(BgHandle &handle) {
    ActivateBgHandleInTable(gBgHandleEntries, &handle);
}
