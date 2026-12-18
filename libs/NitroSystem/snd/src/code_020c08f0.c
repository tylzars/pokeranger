#include "code_020c08f0.h"
#include "code_020bd950.h"

BOOL func_020c08f0(NNSSndStrmPlayer *a, s32 b, u8 *c) {
    if (a->mAllocChannelCount == 0) {
        if (func_020bd950(&a->mStream, b, c) == 0) {
            return 0;
        }
    }
    a->mAllocChannelCount++;
    return 1;
}
