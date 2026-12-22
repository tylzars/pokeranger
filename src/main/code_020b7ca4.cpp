#include "main/code_020b7ca4.h"

#pragma thumb on

void func_020b7ca4(s32 sound, ...) {
    NNS_SndHandleReleaseSeq(*(NNSSndSeqPlayer ***) (&sound + 1));
}

#pragma thumb off
