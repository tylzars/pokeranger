#include "Capture/flash_palette_and_table_includes.h"
#include "Script/script_commands.h"
#include "Character/script_control_and_microphone.h"
#include "Math/random.h"
#include "Save/game_data.h"
#include "Character/character_handle.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "File/file_system_and_microphone.h"
#include "Capture/capture_line_fgm.h"
#include "Sound/stream_and_waza_sound.h"
#include "types.h"
#include "Character/character.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_sequence_players.h"
#include "console_type_detection.h"
#include "Sound/fgm_handle.h"
#include "Player/player_data.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Mode/mode_mgr_classes.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_talk.h"
#include "Sprite/anim_player.h"
#include "Character/character_mgr.h"
#include "Save/play_stats.h"
#include "Graphics/screen_fade.h"
#include "Sound/mode_sound_load.h"
#include "Character/spawns_from_character.h"
#include "Map/map.h"
#include "Effect/flying_effect.h"
#include "Yakumono/yakumono.h"
#include "Message/message_text_mgr.h"
#include "Script/map_point_position.h"
#include "Script/script_threads.h"
#include "Pokemon/pokemon_data_table.h"
#include "Menu/menu_screens.h"
#include "Script/map_point.h"
#include "Player/player_states_and_movement.h"
#include "Message/message_bitmap.h"
#include "Message/message_window.h"
#include "Character/character_script_remove.h"
#include "Message/message_window_show_close.h"
#include "Runtime/memory_clear.h"

#pragma thumb on

void SetWazaVolume(WazaSound *waza, s32 volume) {
    s32 i;
    if (volume < 0) {
        volume = 0;
    }
    if (volume > 127) {
        volume = 127;
    }
    waza->mVolume = volume;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
        NNS_SndPlayerSetVolume(&waza->mSeqPlayers[i], volume);
    }
}

// Plays the sound a message code names.
void PlayMessageSound(u32 taggedId) {
    HSN::FgmHandle handle;
    switch (taggedId & MESSAGE_SOUND_KIND_MASK) {
        case MESSAGE_SOUND_KIND_FGM:
            handle.HSN::FgmHandle::Play(taggedId & MESSAGE_SOUND_ID_MASK);
            break;
        case MESSAGE_SOUND_KIND_SEQ:
            gModeMgr->StartSoundSeqById(taggedId & MESSAGE_SOUND_ID_MASK, 0);
            break;
        case MESSAGE_SOUND_KIND_WAZA:
            PlayWazaSound(gWazaSound, taggedId & MESSAGE_SOUND_ID_MASK);
            break;
    }
}

#pragma thumb off
