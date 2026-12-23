#include "Trial/trial.h"
#include "Sprite/billboard.h"
#include "Input/input_mgr_and_random_player_id.h"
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
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Math/random.h"
#include "Math/vector_arithmetic.h"
#include "tick_counter_and_alarm_init.h"
#include "file_open_read_and_seek.h"
#include "Player/player_data.h"
#include "Mode/mode_mgr_classes.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Message/message_window.h"
#include "Message/message_window_show_close.h"
#include "types.h"
#include "Sprite/anim_command_runner.h"
#include "Sprite/character_and_billboard.h"
#include "Player/player_states_and_movement.h"
#include "Sound/sound_mgr.h"
#include "Character/character_handle_struct.h"
#include "Mission/mission_data_and_triggers.h"
#include "Yakumono/yakumono.h"
#include "Script/script_threads.h"
#include "Pokemon/pokemon_data_table.h"
#include "Script/script_commands.h"
#include "Pokemon/hit_rate.h"
#include "Sprite/anim_player.h"
#include "Character/character.h"
#include "Pokemon/pokemon.h"
#include "Sound/stream_and_waza_sound.h"
#include "Sound/current_sound_archive_wrapper.h"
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

inline DemoArrow::DemoArrow() : EffectBase("demo/arrow.dat") {
    Vec3 position;
    mStandDesc = FindEffectBaseEntry(this, "standObjDesc");
    SetBillboardDataAndRestart(*this, mStandDesc);
    SetVec(&position, 0, 0, 0x800);
    SetBillboardPosition(*this, position);
    SetEffectBasePolygonId(this, 21);
}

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
