#include "code_020bd750.h"
#include "code_020bc154.h"
#include "code_020bd43c.h"
#include "code_020bd548.h"
#include "code_020bd650.h"
#include "code_020c8de4.h"
#include "sound_command_requests.h"
#include "sound_main_init_and_channel_locks.h"
#include "linked_list_ops.h"

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 a);
extern NNSFndList sStrmList;
extern NNSSndStrmChannel sStrmChannel[16];

BOOL func_020bd750(NNSSndStrm *stream, u32 b, void *c, u32 d, s32 e, s32 f, NNSSndStrmCallback g, void *h) {
    s32 i;
    u32 tick;
    u32 enabled;

    if (stream->mActiveFlag) {
        NNS_SndStrmStop(stream);
    }
    tick = d / (stream->mNumChannels * (f << 5));
    tick *= f;
    stream->mChBufLen = tick << 5;
    tick = stream->mChBufLen;
    if (b == 1) {
        tick >>= 1;
    }
    tick = e * tick / f;
    stream->mAlarmNo = NNS_SndAllocAlarm();
    if (stream->mAlarmNo < 0) {
        return 0;
    }
    for (i = 0; i < stream->mNumChannels; i++) {
        u32 ch = stream->mChannelNo[i];

        sStrmChannel[ch].mBuffer = (u8 *) c + stream->mChBufLen * i;
        sStrmChannel[ch].mVolume = 0;
        SND_SetupChannelPcm(ch, b, sStrmChannel[ch].mBuffer, 1, 0, stream->mChBufLen >> 2, 0x7f, 0, e << 5, 0x40);
    }
    SND_SetupAlarm(stream->mAlarmNo, tick, tick, (SNDAlarmHandler) func_020bd548, stream);
    NNS_FndAppendListObject(&sStrmList, stream);
    stream->mFormat = b;
    stream->mInterval = f;
    stream->mCallback = g;
    stream->mCallbackArg = h;
    stream->mCurBuffer = 0;
    stream->mVolume = 0;
    stream->mActiveFlag = 1;
    enabled = OS_DisableInterrupts();
    stream->mInterval = 1;
    func_020bd490(stream, 0);
    stream->mInterval = f;
    OS_RestoreInterrupts(enabled);
    return 1;
}
