#include "code_020bd60c.h"
#include "code_020c8db8.h"

void func_020bd60c(NNSSndStrm *stream, s32 index, u32 value) {
    if (index > stream->mNumChannels - 1) {
        return;
    }
    func_020c8db8(1 << stream->mChannelNo[index], value);
}
