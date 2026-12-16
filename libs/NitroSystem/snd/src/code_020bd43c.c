#include "code_020bd43c.h"
#include "code_020bd650.h"
#include "code_020c8de4.h"
#include "code_020c931c.h"
#include "code_020c931c.h"
#include "code_020c931c.h"

s32 _u32_div_f(s32 a, s32 b);

extern void *data_020f5940[16];
extern NNSSndStrmChannel sStrmChannel[16];

void func_020bd43c(NNSSndStrm *stream) {
    u32 tag;

    if (!stream->mStartFlag) {
        return;
    }
    SND_StopTimer(stream->mChBitMask, 0, 1 << stream->mAlarmNo, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

// non-matching: regs: the mul and the loop counter use ip and lr swapped
void func_020bd490(NNSSndStrm *stream, s32 status) {
    s32 i;
    u32 len;
    u32 offset;

    len = _u32_div_f(stream->mChBufLen, stream->mInterval);
    offset = len * stream->mCurBuffer;
    for (i = 0; i < stream->mNumChannels; i++) {
        data_020f5940[i] = (u8 *) sStrmChannel[stream->mChannelNo[i]].mBuffer + offset;
    }
    stream->mCallback(status, stream->mNumChannels, data_020f5940, len, stream->mFormat, stream->mCallbackArg);
    stream->mCurBuffer++;
    if (stream->mCurBuffer >= stream->mInterval) {
        stream->mCurBuffer = 0;
    }
}
