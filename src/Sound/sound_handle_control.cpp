#include "Sound/sound_handle_control.h"
#include "Sound/current_sound_archive.h"
#include "code_020bd20c.h"
#include "code_020bd298.h"
#include "code_020bf474.h"
#include "Mode/sound_mgr_and_game.h"
#include "code_020bd17c.h"
#define SOUND_PAN_MIN -128
#define SOUND_PAN_MAX 127
#include "code_020bf404.h"

#pragma thumb on
#pragma optimization_level 0

static inline BOOL HasSeqPlayer(NNSSndSeqPlayer **handle) {
    if (*handle != NULL) {
        return TRUE;
    }
    return FALSE;
}

BOOL StartSoundSeqArc(SoundMgr *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...) {
    s32 isLoaded;
    SetCurrentSoundArchive(&sound->mSoundArchive);
    if (HasSeqPlayer(handle) != FALSE) {
        StopSoundHandle(sound, handle, 0);
    }
    isLoaded = ArcLoadSeqArc(seqArcNo, sound->mSoundHeap);
    if (isLoaded == 0) {
        return FALSE;
    }
    return NNS_SndArcPlayerStartSeqArc(handle, seqArcNo, index) != FALSE;
}

void StopSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, u32 fadeFrames, ...) {
    SetCurrentSoundArchive(&sound->mSoundArchive);
    NNS_SndPlayerStopSeq(handle, fadeFrames);
}

BOOL IsSoundHandlePlaying(SoundMgr *sound, NNSSndSeqPlayer **handle) {
    return HasSeqPlayer(handle) != FALSE;
}

void SetSoundHandleVolume(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 volume, ...) {
    SetCurrentSoundArchive(&sound->mSoundArchive);
    NNS_SndPlayerSetVolume(handle, volume);
}

void SetSoundHandlePitch(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 pitch, ...) {
    SetCurrentSoundArchive(&sound->mSoundArchive);
    PlayerSetTrackPitch(handle, 0xffff, pitch);
}

void SetSoundHandlePan(SoundMgr *sound, NNSSndSeqPlayer **handle, s32 pan, ...) {
    SetCurrentSoundArchive(&sound->mSoundArchive);
    if (pan >= SOUND_PAN_MIN && pan <= SOUND_PAN_MAX) {
        PlayerSetTrackPan(handle, 0xffff, pan);
    }
}
