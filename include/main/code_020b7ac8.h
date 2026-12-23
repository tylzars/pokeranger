#pragma once

#include "types.h"
#include "code_020bc990.h"

namespace HSN {

class FgmHandle {
public:
    FgmHandle();
    virtual ~FgmHandle();
    virtual s32 Play(s32 a);
    virtual s32 Replay(s32 a);
    virtual void Stop(s32 a);
    virtual s32 IsPlayingNumber(s32 a);
    virtual s32 IsPlaying(...);
    virtual s32 IsNotPlayingNumber(s32 number);
    virtual void SetVolume(s32 a);
    virtual void SetPitch(s32 a);
    virtual void SetPan(s32 a);

    /* 04 */ u32 mSeqArcNo;
    /* 08 */ s32 mFgmNumber;
    /* 0c */ NNSSndSeqPlayer *mHandle;
};

} // namespace HSN
