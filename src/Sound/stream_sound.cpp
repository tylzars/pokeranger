#include "Sound/stream_and_waza_sound.h"
#include "Save/game_data.h"
#include "Memory/new_and_delete.h"
#include "File/compressible_file.h"
#include "types.h"
#include "file_open_read_and_seek.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_archive_data_loading.h"
#include "sound_sequence_players.h"
#include "sound_archive_sequence_start.h"
#include "sound_archive_stream_player.h"
#include "Sound/current_sound_archive_wrapper.h"
#include "Trial/trial.h"
#include "Pokemon/pokemon_data_table.h"
#include "Yakumono/yakumono.h"
#include "Mode/sound_mgr_and_game.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/hit_rate.h"

#pragma thumb on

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
            InitStreamHeap(stream);
        }
        if (isStreamNo == 0) {
            number = gPokemonDataTable->mEntries[number].mRecord->mSpeciesNo - 1;
        }
        SetCurrentSoundArchiveWrapper(&gSound->mSoundArchive);
        if (GetStrmInfo(number)->mPlayerNo == 2) {
            StartStrm(&stream->mStrmPlayer, -1, -1, number, 0);
        } else {
            StartStrm(&stream->mStrmPlayer, stream->mNextPlayerIndex, -1, number, 0);
            if (stream->mNextPlayerIndex == 0) {
                stream->mNextPlayerIndex = 1;
            } else {
                stream->mNextPlayerIndex = 0;
            }
            MoveStrmVolume(&stream->mStrmPlayer, stream->mVolume, 0);
        }
    }
}

BOOL IsStreamPlaying(StreamSound *stream) {
    if (stream->mSetupStatus != -1) {
        SetCurrentSoundArchiveWrapper(&gSound->mSoundArchive);
        if (GetStrmPlayPositionMs(&stream->mStrmPlayer) != 0) {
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
    MoveStrmVolume(&stream->mStrmPlayer, stream->mVolume, 0);
}
