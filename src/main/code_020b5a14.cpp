#include "main/code_020b5a14.h"
#include "main/code_020b5504.h"
#include "main/code_02001184.h"

#pragma thumb off

TextureVramMgr::~TextureVramMgr() {
    while (mReleasedRefs != NULL || mFreePendingRefs != NULL) {
        FreeDelayedVramRefs(this);
    }
    gTextureVramMgr = NULL;
}
