#include "main/code_020b7b9c.h"
#include "main/code_020b7b88.h"
#include "code_020bd20c.h"
#include "code_020bd298.h"
#include "code_020bf474.h"
#include "main/code_02001184.h"
#include "code_020bd17c.h"
#include "code_020bf404.h"

#pragma thumb on
#pragma optimization_level 0

static inline BOOL HasSeqPlayer(NNSSndSeqPlayer **handle) {
    if (*handle != NULL) {
        return TRUE;
    }
    return FALSE;
}

s32 StartSoundSeqArc(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...) {
    s32 isLoaded;
    SetCurrentSoundArchive((s32) sound);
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
    SetCurrentSoundArchive((s32) sound);
    NNS_SndPlayerStopSeq(handle, fadeFrames);
}

s32 IsSoundHandlePlaying(Unk020f500c *sound, NNSSndSeqPlayer **handle) {
    return HasSeqPlayer(handle) != 0;
}

void SetSoundHandleVolume(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 volume, ...) {
    SetCurrentSoundArchive((s32) sound);
    NNS_SndPlayerSetVolume(handle, volume);
}

void SetSoundHandlePitch(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pitch, ...) {
    SetCurrentSoundArchive((s32) sound);
    PlayerSetTrackPitch(handle, 0xffff, pitch);
}

void SetSoundHandlePan(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pan, ...) {
    SetCurrentSoundArchive((s32) sound);
    if (pan >= -128 && pan <= 127) {
        PlayerSetTrackPan(handle, 0xffff, pan);
    }
}
