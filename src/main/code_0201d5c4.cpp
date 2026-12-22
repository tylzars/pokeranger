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

void func_0201d5e0(BgHandle &handle, int bgNumber) {
    SetBgHandleRegistered(&handle, FALSE);
    handle.mUnk_06 = bgNumber;
    SetBgHandleRegistered(&handle, TRUE);
}

void func_0201d5c4(BgHandle *handle) {
    ActivateBgHandleInTable(gBgHandleEntries, handle);
}
