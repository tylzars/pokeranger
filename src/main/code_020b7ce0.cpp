#include "main/code_020b7ce0.h"
#include "main/code_020b7b88.h"
#include "code_020bd20c.h"
#include "code_020bd28c.h"
#include "code_020bd298.h"
#include "code_020be510.h"
#include "code_020bf474.h"
#include "sound_system_main.h"
#include "main/code_02001184.h"
#include "code_020bdd10.h"
#include "main/code_020b7b9c.h"
#include "code_020be1a8.h"
#include "code_020bf404.h"

Unk020f500c *data_020f500c;

#pragma thumb on
#pragma optimization_level 0

Unk020f500c *InitSound(Unk020f500c *sound, void *heapStart, u32 heapSize, ...) {
    sound->mUnk_90 = 0;
    sound->mUnk_9c = heapStart;
    sound->mUnk_a0 = heapSize;
    sound->mUnk_a4 = 127;
    data_020f500c = sound;
    NNS_SndInit();
    sound->mUnk_8c = NNS_SndHeapCreate(heapStart, heapSize);
    HandleInit(&sound->mUnk_94[0]);
    HandleInit(&sound->mUnk_94[1]);
    return sound;
}

Unk020f500c *ReleaseSound(Unk020f500c *sound) {
    NNS_SndHeapClear(sound->mUnk_8c);
    data_020f500c = NULL;
    return sound;
}

s32 LoadSoundArchive(Unk020f500c *sound, const u8 *path, ...) {
    BOOL isSetUp;
    ArcInit(&sound->mUnk_00, path, sound->mUnk_8c, 0);
    isSetUp = NNS_SndArcPlayerSetup(sound->mUnk_8c) != 0;
    return isSetUp;
}

void ReloadSoundArchive(Unk020f500c *sound) {
    NNS_SndHeapClear(sound->mUnk_8c);
    ArcSetup(&sound->mUnk_00, sound->mUnk_8c, 0);
}

s32 LoadSoundGroup(Unk020f500c *sound, s32 groupNo, ...) {
    BOOL isLoaded;
    SetCurrentSoundArchive(&sound->mUnk_00);
    isLoaded = NNS_SndArcLoadGroup(groupNo, sound->mUnk_8c);
    if (isLoaded != 0) {
        0;
    } else {
        0;
    }
    return isLoaded != 0;
}

s32 SaveSoundHeapState(Unk020f500c *sound) {
    s32 level = NNS_SndHeapSaveState(sound->mUnk_8c);
    if (level == -1) {
        0;
    }
    return level;
}

void LoadSoundHeapState(Unk020f500c *sound, s32 level) {
    if (level > 0) {
        NNS_SndHeapLoadState(sound->mUnk_8c, level);
    } else {
        ReloadSoundArchive(sound);
    }
}

void UpdateSound() {
    NNS_SndMain();
}

s32 StartSoundSeq(Unk020f500c *sound, s32 seqNo, s32 fadeFrames, ...) {
    BOOL isLoaded;
    BOOL isStarted;
    SetCurrentSoundArchive(&sound->mUnk_00);
    isLoaded = ArcLoadSeq(seqNo, sound->mUnk_8c);
    if (isLoaded != 0) {
        0;
    } else {
        0;
    }
    if (isLoaded == 0) {
        return FALSE;
    }
    isStarted = NNS_SndArcPlayerStartSeq(&sound->mUnk_94[sound->mUnk_90], seqNo) != 0;
    if (isStarted != 0 && fadeFrames > 0) {
        NNS_SndPlayerMoveVolume(&sound->mUnk_94[sound->mUnk_90], 0, 0);
        NNS_SndPlayerMoveVolume(&sound->mUnk_94[sound->mUnk_90], sound->mUnk_a4, fadeFrames);
    } else {
        NNS_SndPlayerMoveVolume(&sound->mUnk_94[sound->mUnk_90], sound->mUnk_a4, 0);
    }
    return isStarted;
}

u32 StopSoundSeq(Unk020f500c *sound, u32 fadeFrames, ...) {
    SetCurrentSoundArchive(&sound->mUnk_00);
    return NNS_SndPlayerStopSeq(&sound->mUnk_94[sound->mUnk_90], fadeFrames);
}

BOOL IsSoundSeqPlaying(Unk020f500c *sound) {
    SetCurrentSoundArchive(&sound->mUnk_00);
    return IsSoundHandlePlaying(sound, &sound->mUnk_94[sound->mUnk_90]);
}

void StopAllSoundSeqs(Unk020f500c *sound, ...) {
    SetCurrentSoundArchive(&sound->mUnk_00);
    NNS_SndPlayerStopSeqAll(*(u32 *) (&sound + 1));
}
