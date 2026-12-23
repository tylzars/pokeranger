#include "main/code_0201d528.h"
#include "main/code_0201d5a8.h"
#include "main/code_0201d38c.h"
#include "main/code_0201d0dc.h"
#include "main/code_0201d4e4.h"

#pragma thumb off

void SetBgHandleRegistered(BgHandle *handle, BOOL registered) {
    if (registered) {
        if (handle->mIsRegistered == 0) {
            AddBgHandle(gBgHandleEntries, handle);
        }
        handle->mIsRegistered = TRUE;
    } else {
        if (handle->mIsRegistered != 0) {
            if (handle->mIsRegistered != 0 ? handle->mIsSetUp : 0) {
                DeactivateBgHandle(*handle);
            }
            RemoveBgHandle(gBgHandleEntries, handle);
        }
        handle->mIsRegistered = FALSE;
    }
}
