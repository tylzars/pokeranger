#include "main/code_0201d528.h"
#include "main/code_0201d5a8.h"
#include "main/code_0201d38c.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d4e4.h"

#pragma thumb off

void SetBgHandleRegistered(BgHandle *handle, int registered) {
    if (registered) {
        if (handle->mUnk_04 == 0) {
            AddBgHandle(gBgHandleEntries, handle);
        }
        handle->mUnk_04 = TRUE;
    } else {
        if (handle->mUnk_04 != 0) {
            if (handle->mUnk_04 != 0 ? handle->mUnk_05 : 0) {
                func_0201d5a8(*handle);
            }
            RemoveBgHandle(gBgHandleEntries, handle);
        }
        handle->mUnk_04 = FALSE;
    }
}
