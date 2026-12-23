#include "main/code_020b799c.h"
#include "code_020bc990.h"
#include "main/code_02001184.h"
#include "main/code_020b7ac8.h"
#include "main/code_020b7b9c.h"

#pragma thumb on
#pragma optimization_level 0

BOOL HSN::FgmHandle::Play(s32 number) {
    BOOL isStarted = StartSoundSeqArc(gSound, &mHandle, mSeqArcNo, number);
    if (isStarted != 0) {
        mFgmNumber = number;
    }
    return isStarted;
}

BOOL HSN::FgmHandle::Replay(s32 number) {
    Stop(0);
    return Play(number);
}

void HSN::FgmHandle::Stop(s32 fadeFrames) {
    StopSoundHandle(gSound, &mHandle, fadeFrames);
    mFgmNumber = -1;
}

BOOL HSN::FgmHandle::IsPlayingNumber(s32 number) {
    if (number != mFgmNumber) {
        return FALSE;
    }
    return IsSoundHandlePlaying(gSound, &mHandle);
}

BOOL HSN::FgmHandle::IsPlaying(...) {
    return IsSoundHandlePlaying(gSound, &mHandle);
}

void HSN::FgmHandle::SetVolume(s32 volume) {
    SetSoundHandleVolume(gSound, &mHandle, volume);
}

void HSN::FgmHandle::SetPitch(s32 pitch) {
    SetSoundHandlePitch(gSound, &mHandle, pitch);
}

void HSN::FgmHandle::SetPan(s32 pan) {
    SetSoundHandlePan(gSound, &mHandle, pan);
}
