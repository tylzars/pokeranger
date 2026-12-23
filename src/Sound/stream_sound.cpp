#include "Trial/trial.h"
#include "Map/map.h"
#include "Save/game_data.h"
#include "File/compressible_file.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/pokemon_data_table.h"
#include "Sound/sound_handle.h"
#include "sound_archive_stream_player.h"
#include "Sound/stream_sound.h"

void PlaySharedStream(void *owner, s32 number, BOOL isStreamNo) {
    PlayStream(gStreamSound, number, isStreamNo);
}

BOOL IsSharedStreamPlaying(void *owner) {
    return IsStreamPlaying(gStreamSound);
}

void StopSharedStream(void *owner, s32 fadeFrames) {
    StopStream(gStreamSound, fadeFrames);
}

StreamSound::StreamSound() {
    CompressibleFile file;
    InitFile(&file);
    gStreamSound = this;
    mSetupStatus = -1;
    mNextPlayerIndex = 0;
    mVolume = 0x7f;
    mSoundHeap = NULL;
    InitStreamSound(this);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void InitStreamSound(StreamSound *stream) {
    stream->mHeapBuffer = AllocBlock(0x20e0);
    stream->mSoundHeap = NNS_SndHeapCreate((void *) (((u32) stream->mHeapBuffer + 31) & ~31), 0x20c0);
    InitStrmPlayers(10, stream->mSoundHeap);
    InitStrmHandle(&stream->mStreamHandle);
    stream->mSetupStatus = 0;
}

BOOL IsSpeciesTableLoaded() {
    if (gPokemonDataTable != NULL) {
        return TRUE;
    }
    return FALSE;
}

// unless the last argument is set, the number names a species and its stream is played
void PlayStream(StreamSound *stream, s32 number, BOOL isStreamNo) {
    if (IsSpeciesTableLoaded() != FALSE) {
        if (stream->mSetupStatus == -1) {
            InitStreamSound(stream);
        }
        if (isStreamNo == 0) {
            number = gPokemonDataTable->mEntries[number].mRecord->mSpeciesNo - 1;
        }
        SetCurrentSoundArchiveWrapper(&gSound->mSoundArchive);
        if (GetStrmInfo(number)->mPlayerNo == 2) {
            StartStrm(&stream->mStreamHandle, -1, -1, number, 0);
        } else {
            StartStrm(&stream->mStreamHandle, stream->mNextPlayerIndex, -1, number, 0);
            if (stream->mNextPlayerIndex == 0) {
                stream->mNextPlayerIndex = 1;
            } else {
                stream->mNextPlayerIndex = 0;
            }
            MoveStrmVolume(&stream->mStreamHandle, stream->mVolume, 0);
        }
    }
}

BOOL IsStreamPlaying(StreamSound *stream) {
    if (stream->mSetupStatus != -1) {
        SetCurrentSoundArchiveWrapper(&gSound->mSoundArchive);
        if (GetStrmPlayPositionMs(&stream->mStreamHandle) != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

void StopStream(StreamSound *stream, s32 fadeFrames) {
    if (stream->mSetupStatus != -1) {
        SetCurrentSoundArchiveWrapper(&gSound->mSoundArchive);
        StopAllStrm(fadeFrames);
    }
}

void SetStreamVolume(StreamSound *stream, s32 volume) {
    if (volume < 0) {
        volume = 0;
    }
    if (volume > 127) {
        volume = 127;
    }
    stream->mVolume = volume;
    MoveStrmVolume(&stream->mStreamHandle, stream->mVolume, 0);
}
