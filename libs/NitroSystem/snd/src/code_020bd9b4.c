#include "code_020bd9b4.h"
#include "code_020bd3c4.h"
#include "code_020bd43c.h"
#include "linked_list_init.h"

extern s32 data_020f5930;
extern NNSFndList sStrmList;

void func_020bd9b4(NNSSndStrm *stream) {
    if (data_020f5930 == 0) {
        NNS_FndInitList(&sStrmList, 0);
        data_020f5930 = 1;
    }
    stream->mPreSleepInfo.mCallback = (PMSleepCallback) func_020bd43c;
    stream->mPreSleepInfo.mArg = stream;
    stream->mPostSleepInfo.mCallback = (PMSleepCallback) func_020bd3c4;
    stream->mPostSleepInfo.mArg = stream;
    stream->mChBitMask = 0;
    stream->mNumChannels = 0;
    stream->mActiveFlag = 0;
    stream->mStartFlag = 0;
}
