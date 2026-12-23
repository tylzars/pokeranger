#pragma once

#include "types.h"
#include "code_020bc990.h"

namespace HSN {

class FgmHandle {
public:
    FgmHandle();
    virtual ~FgmHandle();
    virtual BOOL Play(s32 a);
    virtual BOOL Replay(s32 a);
    virtual void Stop(s32 a);
    virtual BOOL IsPlayingNumber(s32 a);
    virtual BOOL IsPlaying(...);
    virtual BOOL IsNotPlayingNumber(s32 number);
    virtual void SetVolume(s32 a);
    virtual void SetPitch(s32 a);
    virtual void SetPan(s32 a);

    /* 04 */ u32 mSeqArcNo;
    /* 08 */ s32 mFgmNumber;
    /* 0c */ NNSSndSeqPlayer *mHandle;
};

} // namespace HSN
