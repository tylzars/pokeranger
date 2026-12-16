#include "code_020c08a8.h"

void func_020c08a8(NNSSndStrmPlayer *a) {
    if (a->mAllocChannelCount == 0) {
        return;
    }
    a->mAllocChannelCount--;
    if (a->mAllocChannelCount != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&a->mStream);
}
