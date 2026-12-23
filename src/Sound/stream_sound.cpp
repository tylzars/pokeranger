#include "Trial/trial.h"
#include "Sprite/billboard.h"
#include "Input/input_mgr.h"
#include "Map/map.h"
#include "Save/game_data.h"
#include "Character/character_mgr.h"
#include "Player/player.h"
#include "Character/character_handle.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Menu/menu_screens.h"
#include "Trial/trial_data_tables.h"
#include "Memory/new_and_delete.h"
#include "File/compressible_file.h"
#include "File/data_file_entries.h"
#include "File/data_file_load.h"
#include "Math/random.h"
#include "Math/vector_math.h"
#include "tick_counter_and_alarm_init.h"
#include "file_open_read_and_seek.h"
#include "Player/player_data.h"
#include "Mode/mode_mgr.h"
#include "Save/save_file_mgr.h"
#include "Message/message_window.h"
#include "Message/message_window_show_close.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/billboard_draw.h"
#include "Player/player_motions.h"
#include "Sound/sound_mgr.h"
#include "Character/character_handle_struct.h"
#include "Mission/mission_triggers.h"
#include "Yakumono/yakumono.h"
#include "Script/script_threads.h"
#include "Pokemon/pokemon_data_table.h"
#include "Script/script_commands.h"
#include "Pokemon/hit_rate.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Sound/waza_sound.h"
#include "Sound/sound_handle.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Save/play_stats.h"
#include "Graphics/screen_fade.h"
#include "Weather/map_weather_layers.h"
#include "Menu/hp_gauge.h"
#include "Camera/map_camera_class.h"
#include "sound_heap_allocation_and_levels.h"
#include "sound_archive_data_loading.h"
#include "sound_archive_stream_player.h"
#include "Character/spawns_from_character.h"
#include "Message/message_text_mgr.h"
#include "Message/message_bitmap.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_sequence_players.h"
#include "sound_archive_sequence_start.h"
#include "Mode/sound_mgr_and_game.h"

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
    InitStreamHeap(this);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void InitStreamHeap(StreamSound *stream) {
    stream->mHeapBuffer = AllocBlock(0x20e0);
    stream->mSoundHeap = NNS_SndHeapCreate((void *) (((u32) stream->mHeapBuffer + 31) & ~31), 0x20c0);
    InitStrmPlayers(10, stream->mSoundHeap);
    InitStrmHandle(&stream->mStrmPlayer);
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
