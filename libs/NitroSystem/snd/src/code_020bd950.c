#include "code_020bd950.h"
#include "code_020bc990.h"

BOOL func_020bd950(NNSSndStrm *stream, s32 count, u8 *channels) {
    u32 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < count; i++) {
        stream->mChannelNo[i] = channels[i];
        mask |= 1 << channels[i];
    }
    if (NNS_SndLockChannel(mask) == 0) {
        return 0;
    }
    stream->mNumChannels = count;
    stream->mChBitMask = mask;
    return 1;
}
