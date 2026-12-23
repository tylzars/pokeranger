#include "main/code_020b7ac8.h"
#include "main/code_020b7ca4.h"
#include "main/code_020b7cb8.h"
#include "main/code_02001184.h"

#pragma thumb on
#pragma optimization_level 0

HSN::FgmHandle::FgmHandle() : mSeqArcNo(0), mFgmNumber(-1) {
    InitSoundHandle((s32) gSound, &mHandle);
}

HSN::FgmHandle::~FgmHandle() {
    ReleaseSoundHandle((s32) gSound, &mHandle);
}
