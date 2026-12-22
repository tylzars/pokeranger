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

s32 func_020b7c44(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 seqArcNo, u32 index, ...) {
    s32 isLoaded;
    SetCurrentSoundArchive((s32) sound);
    if (HasSeqPlayer(handle) != 0) {
        func_020b7c28(sound, handle, 0);
    }
    isLoaded = ArcLoadSeqArc(seqArcNo, sound->mUnk_8c);
    if (isLoaded == 0) {
        return FALSE;
    }
    return NNS_SndArcPlayerStartSeqArc(handle, seqArcNo, index) != 0;
}

void func_020b7c28(Unk020f500c *sound, NNSSndSeqPlayer **handle, u32 fadeFrames, ...) {
    SetCurrentSoundArchive((s32) sound);
    NNS_SndPlayerStopSeq(handle, fadeFrames);
}

s32 func_020b7c0c(Unk020f500c *sound, NNSSndSeqPlayer **handle) {
    return HasSeqPlayer(handle) != 0;
}

void func_020b7bf0(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 volume, ...) {
    SetCurrentSoundArchive((s32) sound);
    NNS_SndPlayerSetVolume(handle, volume);
}

void func_020b7bcc(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pitch, ...) {
    SetCurrentSoundArchive((s32) sound);
    PlayerSetTrackPitch(handle, 0xffff, pitch);
}

void func_020b7b9c(Unk020f500c *sound, NNSSndSeqPlayer **handle, s32 pan, ...) {
    SetCurrentSoundArchive((s32) sound);
    if (pan >= -128 && pan <= 127) {
        PlayerSetTrackPan(handle, 0xffff, pan);
    }
}
