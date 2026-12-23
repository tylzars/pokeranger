#include "main/code_020b7b9c.h"
#include "main/code_020b7b88.h"
#include "code_020bd20c.h"
#include "code_020bd298.h"
#include "code_020bf474.h"
#include "main/code_02001184.h"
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

BOOL StartSoundSeqArc(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...) {
    s32 isLoaded;
    SetCurrentSoundArchive(&sound->mUnk_00);
    if (HasSeqPlayer(handle) != 0) {
        StopSoundHandle(sound, handle, 0);
    }
    isLoaded = ArcLoadSeqArc(seqArcNo, sound->mUnk_8c);
    if (isLoaded == 0) {
        return FALSE;
    }
    return NNS_SndArcPlayerStartSeqArc(handle, seqArcNo, index) != 0;
}

void StopSoundHandle(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 fadeFrames, ...) {
    SetCurrentSoundArchive(&sound->mUnk_00);
    NNS_SndPlayerStopSeq(handle, fadeFrames);
}

BOOL IsSoundHandlePlaying(Unk020f500c *sound, NNSSndSeqPlayer **handle) {
    return HasSeqPlayer(handle) != 0;
}

void SetSoundHandleVolume(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 volume, ...) {
    SetCurrentSoundArchive(&sound->mUnk_00);
    NNS_SndPlayerSetVolume(handle, volume);
}

void SetSoundHandlePitch(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pitch, ...) {
    SetCurrentSoundArchive(&sound->mUnk_00);
    PlayerSetTrackPitch(handle, 0xffff, pitch);
}

void SetSoundHandlePan(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pan, ...) {
    SetCurrentSoundArchive(&sound->mUnk_00);
    if (pan >= SOUND_PAN_MIN && pan <= SOUND_PAN_MAX) {
        PlayerSetTrackPan(handle, 0xffff, pan);
    }
}
