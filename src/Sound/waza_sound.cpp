#include "Sound/waza_sound.h"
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
#include "Sound/sound_handle.h"
#include "Trial/trial.h"
#include "Pokemon/pokemon_data_table.h"
#include "Yakumono/yakumono.h"
#include "Mode/sound_mgr_and_game.h"
#include "Sound/sound_mgr.h"
#include "Pokemon/hit_rate.h"
#include "Capture/flash_palette_numbers.h"
#include "Script/script_commands.h"
#include "Character/script_controls.h"
#include "Math/random.h"
#include "Character/character_handle.h"
#include "Math/vector_math.h"
#include "File/file_system.h"
#include "Capture/capture_line_fgm.h"
#include "Character/character.h"
#include "console_type_detection.h"
#include "Sound/fgm_handle.h"
#include "Player/player_data.h"
#include "Mission/mission_data.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Mode/mode_mgr.h"
#include "Save/save_file_mgr.h"
#include "Character/character_talk.h"
#include "Sprite/anim_player.h"
#include "Character/character_mgr.h"
#include "Save/play_stats.h"
#include "Graphics/screen_fade.h"
#include "Sound/mode_sound_load.h"
#include "Character/spawns_from_character.h"
#include "Map/map.h"
#include "Effect/flying_effect.h"
#include "Message/message_text_mgr.h"
#include "Script/map_point_position.h"
#include "Script/script_threads.h"
#include "Menu/menu_screens.h"
#include "Script/map_point.h"
#include "Player/player_motions.h"
#include "Message/message_bitmap.h"
#include "Message/message_window.h"
#include "Character/character_script_remove.h"
#include "Message/message_window_show_close.h"
#include "Runtime/memory_clear.h"

WazaSound *gWazaSound;

WazaSound::WazaSound() {
    CompressibleFile file;
    InitFile(&file);
    OpenCompressibleFile(&file, "snd_waza.sad");
    mBankNos = (u8 *) AllocBlock(GetFileTotalSize(&file, 1));
    ReadFileData(&file, mBankNos, 0);
    mVolume = 0x7f;
    mUseFullVolume = FALSE;
    gWazaSound = this;
    InitWazaSoundPlayers(this);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

WazaSound::~WazaSound() {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndHandleReleaseSeq(&mSeqPlayers[i]);
        FreeBlock(mHeapBuffers[i]);
    }
    FreeBlock(mBankNos);
    gWazaSound = NULL;
}

void InitWazaSoundPlayers(WazaSound *sounds) {
    s32 i;
    s32 zeroGroup = 0;
    s32 zeroFlag = 0;
    s32 zeroPlayer = 0;
    for (i = 0; i < 2; i++) {
        NNSSndArc *arc;
        sounds->mHeapBuffers[i] = AllocBlock(0x6f00);
        sounds->mSoundHeaps[i] = NNS_SndHeapCreate((void *) (((u32) sounds->mHeapBuffers[i] + 31) & ~31), 0x6ee0);
        arc = &sounds->mSoundArcs[i];
        ArcInit(arc, (const u8 *) "waza.sad", sounds->mSoundHeaps[i], zeroGroup);
        NNS_SndArcSetCurrent(arc);
        NNS_SndArcPlayerSetup(sounds->mSoundHeaps[i]);
        ArcSetup(arc, sounds->mSoundHeaps[i], zeroFlag);
        ArcLoadSeqArc(zeroPlayer, sounds->mSoundHeaps[i]);
        HandleInit(&sounds->mSeqPlayers[i]);
        sounds->mHeapStates[i] = NNS_SndHeapSaveState(sounds->mSoundHeaps[i]);
    }
    sounds->mNextPlayerIndex = 0;
    sounds->mLastSerial = 0;
}

s32 PlayWazaSoundEx(WazaSound *waza, u32 soundId, s32 volume) {
    s32 i = waza->mNextPlayerIndex;
    waza->mNextPlayerIndex = i + 1;
    if (waza->mNextPlayerIndex == 2) {
        waza->mNextPlayerIndex = 0;
    }
    waza->mLastSerial++;
    if (waza->mLastSerial == 0) {
        waza->mLastSerial = 1;
    }
    NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
    NNSSndSeqPlayer **seqPlayer = &waza->mSeqPlayers[i];
    NNS_SndPlayerStopSeq(seqPlayer, 0);
    NNS_SndHeapLoadState(waza->mSoundHeaps[i], waza->mHeapStates[i]);
    soundId &= 0xff;
    ArcLoadBank(waza->mBankNos[soundId], waza->mSoundHeaps[i]);
    NNS_SndArcPlayerStartSeqArcEx(seqPlayer, i + 10, -1, -1, 0, soundId);
    NNS_SndPlayerSetVolume(seqPlayer, volume);
    waza->mPlayingSerials[i] = waza->mLastSerial;
    return waza->mLastSerial;
}

s32 PlayWazaSound(WazaSound *waza, s32 soundId) {
    if (waza->mUseFullVolume != 0) {
        return PlayWazaSoundEx(waza, soundId, 0x7f);
    } else {
        return PlayWazaSoundEx(waza, soundId, waza->mVolume);
    }
}

void StopWazaSound(WazaSound *waza, s32 serial) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (serial == waza->mPlayingSerials[i]) {
            waza->mPlayingSerials[i] = 0;
            NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
            NNS_SndPlayerStopSeq(&waza->mSeqPlayers[i], 0);
            return;
        }
    }
}

void StopAllWazaSounds(WazaSound *waza, s32 fadeFrames) {
    s32 i;
    for (i = 0; i < 2; i++) {
        NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
        NNS_SndPlayerStopSeq(&waza->mSeqPlayers[i], fadeFrames);
    }
}

BOOL HasFreeWazaPlayer(WazaSound *waza) {
    s32 i;
    s32 zero = 0;
    for (i = 0; i < 2; i++) {
        if (waza->mPlayingSerials[i] == 0) {
            return TRUE;
        }
        NNS_SndArcSetCurrent(&waza->mSoundArcs[i]);
        s32 playing = (waza->mSeqPlayers[i] != 0) ? 1 : zero;
        if (playing == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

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
