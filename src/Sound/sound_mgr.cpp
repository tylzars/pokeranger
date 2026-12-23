#include "Sound/sound_mgr.h"
#include "Sound/current_sound_archive.h"
#include "sound_sequence_players.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_archive_data_loading.h"
#include "sound_archive_sequence_start.h"
#include "sound_system_init_update_and_sleep.h"
#include "Mode/sound_mgr_and_game.h"
#include "sound_archive_open_and_lookup.h"
#include "Sound/sound_handle_control.h"

SoundMgr *gSound;

#pragma thumb on
#pragma optimization_level 0

SoundMgr::SoundMgr(void *heapStart, u32 heapSize, ...) {
    mSeqHandleIndex = 0;
    mSoundHeapStart = heapStart;
    mSoundHeapSize = heapSize;
    mSeqVolume = 127;
    gSound = this;
    NNS_SndInit();
    mSoundHeap = NNS_SndHeapCreate(heapStart, heapSize);
    HandleInit(&mSeqHandles[0]);
    HandleInit(&mSeqHandles[1]);
}

SoundMgr::~SoundMgr() {
    NNS_SndHeapClear(mSoundHeap);
    gSound = NULL;
}

BOOL LoadSoundArchive(SoundMgr *sound, const u8 *path, ...) {
    BOOL isSetUp;
    ArcInit(&sound->mSoundArchive, path, sound->mSoundHeap, 0);
    isSetUp = NNS_SndArcPlayerSetup(sound->mSoundHeap) != FALSE;
    return isSetUp;
}

void ReloadSoundArchive(SoundMgr *sound) {
    NNS_SndHeapClear(sound->mSoundHeap);
    ArcSetup(&sound->mSoundArchive, sound->mSoundHeap, 0);
}

BOOL LoadSoundGroup(SoundMgr *sound, s32 groupNo, ...) {
    BOOL isLoaded;
    SetCurrentSoundArchive(&sound->mSoundArchive);
    isLoaded = NNS_SndArcLoadGroup(groupNo, sound->mSoundHeap);
    if (isLoaded != 0) {
        0;
    } else {
        0;
    }
    return isLoaded != 0;
}

s32 SaveSoundHeapState(SoundMgr *sound) {
    s32 level = NNS_SndHeapSaveState(sound->mSoundHeap);
    if (level == -1) {
        0;
    }
    return level;
}

void LoadSoundHeapState(SoundMgr *sound, s32 level) {
    if (level > 0) {
        NNS_SndHeapLoadState(sound->mSoundHeap, level);
    } else {
        ReloadSoundArchive(sound);
    }
}

void UpdateSound() {
    NNS_SndMain();
}

BOOL StartSoundSeq(SoundMgr *sound, s32 seqNo, s32 fadeFrames, ...) {
    BOOL isLoaded;
    BOOL isStarted;
    SetCurrentSoundArchive(&sound->mSoundArchive);
    isLoaded = ArcLoadSeq(seqNo, sound->mSoundHeap);
    if (isLoaded != 0) {
        0;
    } else {
        0;
    }
    if (isLoaded == 0) {
        return FALSE;
    }
    isStarted = NNS_SndArcPlayerStartSeq(&sound->mSeqHandles[sound->mSeqHandleIndex], seqNo) != FALSE;
    if (isStarted != 0 && fadeFrames > 0) {
        NNS_SndPlayerMoveVolume(&sound->mSeqHandles[sound->mSeqHandleIndex], 0, 0);
        NNS_SndPlayerMoveVolume(&sound->mSeqHandles[sound->mSeqHandleIndex], sound->mSeqVolume, fadeFrames);
    } else {
        NNS_SndPlayerMoveVolume(&sound->mSeqHandles[sound->mSeqHandleIndex], sound->mSeqVolume, 0);
    }
    return isStarted;
}

u32 StopSoundSeq(SoundMgr *sound, u32 fadeFrames, ...) {
    SetCurrentSoundArchive(&sound->mSoundArchive);
    return NNS_SndPlayerStopSeq(&sound->mSeqHandles[sound->mSeqHandleIndex], fadeFrames);
}

BOOL IsSoundSeqPlaying(SoundMgr *sound) {
    SetCurrentSoundArchive(&sound->mSoundArchive);
    return IsSoundHandlePlaying(sound, &sound->mSeqHandles[sound->mSeqHandleIndex]);
}

void StopAllSoundSeqs(SoundMgr *sound, u32 fadeSteps, ...) {
    SetCurrentSoundArchive(&sound->mSoundArchive);
    NNS_SndPlayerStopSeqAll(fadeSteps);
}
