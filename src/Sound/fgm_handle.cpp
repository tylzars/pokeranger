#include "Sound/fgm_handle.h"
#include "Sound/fgm_handle_class.h"
#include "Sound/sound_handle_release.h"
#include "Sound/sound_handle_init.h"
#include "Mode/sound_mgr_and_game.h"
#include "sound_channel_alarm_and_capture_locks.h"
#include "sound_sequence_players.h"
#include "Sound/sound_handle_control.h"

#pragma optimization_level 0

HSN::FgmHandle::FgmHandle() : mSeqArcNo(0), mFgmNumber(-1) {
    InitSoundHandle(gSound, &mHandle);
}

HSN::FgmHandle::~FgmHandle() {
    ReleaseSoundHandle(gSound, &mHandle);
}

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
