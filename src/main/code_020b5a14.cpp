#include "main/code_020b5a14.h"
#include "main/code_020b5504.h"
#include "main/code_02001184.h"

#pragma thumb off

Unk020b5504::~Unk020b5504() {
    while (mUnk_000c != NULL || mUnk_0010 != NULL) {
        FreeDelayedVramRefs(this);
    }
    data_020f5004 = NULL;
}
