#include "Sound/sound_handle.h"
#include "sound_sequence_players.h"
#include "sound_archive_data_loading.h"
#include "sound_archive_sequence_start.h"
#include "Mode/sound_mgr_and_game.h"
#include "Sound/sound_mgr.h"
#include "sound_archive_open_and_lookup.h"

#pragma optimization_level 0

void SetCurrentSoundArchiveWrapper(NNSSndArc *sound, ...) {
    SetCurrentSoundArchive(sound);
}

void InitSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...) {
    HandleInit(handle);
}

void ReleaseSoundHandle(SoundMgr *sound, NNSSndSeqPlayer **handle, ...) {
    NNS_SndHandleReleaseSeq(handle);
}

#define SOUND_PAN_MIN -128
#define SOUND_PAN_MAX 127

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

void SetCurrentSoundArchive(NNSSndArc *sound, ...) {
    NNS_SndArcSetCurrent(sound);
}

#pragma optimization_level 4
