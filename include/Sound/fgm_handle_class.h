#pragma once

#include "types.h"
#include "sound_channel_alarm_and_capture_locks.h"
#include "sound_sequence_players.h"

namespace HSN {

class FgmHandle {
public:
    FgmHandle();
    virtual ~FgmHandle();
    virtual BOOL Play(s32 number);
    virtual BOOL Replay(s32 number);
    virtual void Stop(s32 fadeFrames);
    virtual BOOL IsPlayingNumber(s32 number);
    virtual BOOL IsPlaying(...);
    virtual BOOL IsNotPlayingNumber(s32 number);
    virtual void SetVolume(s32 volume);
    virtual void SetPitch(s32 pitch);
    virtual void SetPan(s32 pan);

    /* 04 */ u32 mSeqArcNo;
    /* 08 */ s32 mFgmNumber;
    /* 0c */ NNSSndSeqPlayer *mHandle;
};

} // namespace HSN
