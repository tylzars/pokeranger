#include "Capture/flash_palette_and_table_includes.h"
#include "Script/script_commands.h"
#include "Character/script_control_and_microphone.h"
#include "Math/random_below.h"
#include "Math/random.h"
#include "Save/game_data.h"
#include "Character/character_handle_set.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "File/file_system_and_microphone.h"
#include "Capture/capture_line_fgm.h"
#include "Sound/stream_and_waza_sound.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "sound_archive_open_and_lookup.h"
#include "sound_sequence_players.h"
#include "console_type_detection.h"
#include "Character/script_control_create.h"
#include "Player/player_data.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Player/player.h"
#include "Mission/mission_state.h"
#include "Mode/mode_mgr_classes.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_talk.h"
#include "Sprite/anim_player_set.h"
#include "Character/character_mgr.h"
#include "Save/play_stats_get_64.h"
#include "Graphics/screen_fade.h"
#include "Save/play_stats_get.h"
#include "Sound/mode_sound_load.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map.h"
#include "Effect/flying_effect.h"
#include "Yakumono/yakumono_state_update.h"
#include "Message/message_text_mgr.h"
#include "Script/map_point_position.h"
#include "Script/script_threads.h"
#include "Pokemon/pokemon_data.h"
#include "Yakumono/yakumono_spawns_and_extras.h"
#include "Menu/menu_screens.h"
#include "Script/map_point.h"
#include "Player/player_states_and_movement.h"
#include "Message/message_bitmap_class.h"
#include "Message/message_window.h"
#include "Character/character_script_remove.h"
#include "Character/control_set_wait_all_and_moves.h"
#include "Save/play_stats_set_add_64.h"
#include "Message/message_window_show_close.h"
#include "Runtime/memory_clear.h"
#include "Math/random_next.h"

#pragma thumb on

StreamSound *gStreamSound;
MicrophoneHistory *gMicrophoneHistory;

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

MicrophoneHistory::MicrophoneHistory() {
    s32 i;
    mWriteIndex = 0;
    mLevelSum = 0;
    mPeakLevel = 0;
    mSumsValid = FALSE;
    mMicrophoneDisabled = FALSE;
    gMicrophoneHistory = this;
    mLastQueryVBlank = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    for (i = 0; i < 30; i++) {
        mLevels[i] = 0;
        mLevelChanges[i] = 0;
    }
    SetMicrophoneEnabled(gMicrophone, TRUE);
}

MicrophoneHistory::~MicrophoneHistory() {
    SetMicrophoneEnabled(gMicrophone, FALSE);
    gMicrophoneHistory = NULL;
}

// Sample the microphone into the level and change rings.
void UpdateMicrophoneHistory(MicrophoneHistory *history) {
    u32 sample;
    if (((OSSystemWork *) 0x027ffc00)->mVblankCount - history->mLastQueryVBlank > 600) {
        if (history->mMicrophoneDisabled == 0) {
            SetMicrophoneEnabled(gMicrophone, FALSE);
            history->mMicrophoneDisabled = TRUE;
        }
    } else if (history->mMicrophoneDisabled == 1) {
        SetMicrophoneEnabled(gMicrophone, TRUE);
        history->mMicrophoneDisabled = FALSE;
    }
    if (history->mMicrophoneDisabled != 0) {
        history->mLevels[history->mWriteIndex] = 0;
        history->mLevelChanges[history->mWriteIndex] = 0;
    } else {
        u8 previousLevel;
        u32 threshold;
        u8 level;
        s32 change;
        s32 amplitude;
        sample = SampleMicrophone(gMicrophone);
        previousLevel = GetMicrophoneHistoryValue(history, history->mLevels, -1);
        if (previousLevel > 2) {
            threshold = 1;
        } else {
            threshold = 2;
        }
        amplitude = ((s8 *) &sample)[0];
        if (amplitude < 0) {
            amplitude = -amplitude;
        }
        level = amplitude;
        if (level < threshold) {
            level = 0;
        }
        history->mLevels[history->mWriteIndex] = level;
        change = level - previousLevel;
        if (change < 0) {
            change = -change;
        }
        history->mLevelChanges[history->mWriteIndex] = change;
    }
    history->mWriteIndex = history->mWriteIndex + 1;
    if (history->mWriteIndex >= 30) {
        history->mWriteIndex = 0;
    }
    history->mSumsValid = FALSE;
}

// Peak level and level total both pass limits that grow with strength.
BOOL IsMicrophoneLoud(MicrophoneHistory *history, u32 strength) {
    history->mLastQueryVBlank = ((OSSystemWork *) 0x027ffc00)->mVblankCount;
    RefreshMicrophoneStats(history);
    if (strength > 100) {
        strength = 100;
    }
    if ((strength >> 2) + 4 <= history->mPeakLevel && ((strength >> 1) + 1) * 15 <= history->mLevelSum) {
        return TRUE;
    }
    return FALSE;
}

void RefreshMicrophoneStats(MicrophoneHistory *history) {
    if (history->mSumsValid == 0) {
        u32 i;
        history->mPeakLevel = 0;
        history->mLevelSum = 0;
        for (i = 0; i < 30; i++) {
            if (history->mPeakLevel < history->mLevels[i]) {
                history->mPeakLevel = history->mLevels[i];
            }
            history->mLevelSum += history->mLevels[i];
        }
        history->mSumsValid = TRUE;
    }
}

// Ring entry at an offset from the write index.
u8 GetMicrophoneHistoryValue(MicrophoneHistory *history, u8 *values, s32 offset) {
    s32 index = history->mWriteIndex + offset;
    if (index > 30) {
        while (index > 30) {
            index -= 30;
        }
    } else if (index < 0) {
        while (index < -30) {
            index += 30;
        }
        index += 30;
    }
    return values[index];
}

// Index of the party nearest on XZ within range; 1 when there is none.
s32 FindNearestPlayerIndex(Vec3 *position, s32 range) {
    s32 playerCount = gGameData->mPlayerCount;
    s32 nearestIndex = 1;
    s32 i;
    for (i = 0; i < playerCount; i++) {
        Party *party = &gGameData->mParties[i];
        Vec3 *partyPosition = &party->mPosition;
        Vec3 delta;
        s32 distance;
        delta.x = partyPosition->x;
        delta.y = partyPosition->y;
        delta.z = partyPosition->z;
        SubtractVec(&delta, position);
        distance = GetVecLengthXZ(&delta);
        if (range > distance) {
            range = distance;
            nearestIndex = i;
        }
    }
    return nearestIndex;
}

// The first pick keeps the current heading; later ones come after a random wait, in eighth turns.
void ScriptControlRandomDir::UpdateControl(Character *ownerAddress) {
    Character *character = ownerAddress;
    if (mPickTimer > 0) {
        mPickTimer--;
    } else {
        if (mFirstPick != 0) {
            s32 heading = character->GetHeading();
            mStartPending = 1;
            mDone = 0;
            mAtTargetFrames = 0;
            mTargetHeading = heading;
            mFirstPick = FALSE;
        } else {
            s32 randomHeading = RandomSigned(&gMapMgr->mRandom, 4) * RADIANS_EIGHTH_TURN;
            mStartPending = 1;
            mDone = 0;
            mAtTargetFrames = 0;
            mTargetHeading = randomHeading;
        }
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x4b0) + 0x258;
    }
    if (mDone == 0) {
        ControlTurn::UpdateControl(ownerAddress);
    } else {
        mMoveX = 0;
        mMoveY = 0;
    }
}

// Only every second call looks, and never at player 1: its index also means that none is near.
void ScriptControlLookPlayer::UpdateControl(Character *ownerAddress) {
    Character *character = ownerAddress;
    mCallCount = mCallCount + 1;
    if ((mCallCount & 1) != 0) {
        mMoveX = 0;
        mMoveY = 0;
        mLookingAtPlayer = 0;
    } else {
        s32 i = FindNearestPlayerIndex(character->GetPosition(), 0x8000);
        if (i != 1) {
            SetCharacterHandle(&mTargetHandle, GetPlayerCharacter(&gGameData->mParties[i]));
            ControlTurnChar::UpdateControl(ownerAddress);
            mLookingAtPlayer = 1;
        } else {
            mMoveX = 0;
            mMoveY = 0;
            mLookingAtPlayer = 0;
        }
    }
}

// Wanders about the spot it started from, picking a new point there every few seconds.
void ScriptControlRandomWalk::UpdateControl(Character *ownerAddress) {
    Character *character = ownerAddress;
    if (mHomePending != 0) {
        mHomePending = FALSE;
        Vec3 *position = character->GetPosition();
        mHomeX = position->x;
        mHomeY = position->y;
        mHomeZ = position->z;
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x12c) + 0x12c;
        mTargetPosition.x = mHomeX;
        mTargetPosition.y = mHomeY;
        mTargetPosition.z = mHomeZ;
        mDone = 0;
    }
    if (mPickTimer != 0) {
        mPickTimer--;
        IsDone();
    } else {
        s32 range;
        u32 span;
        mPickTimer = RandomBelow(&gMapMgr->mRandom, 0x12c) + 0x12c;
        // Characters listed by the mission have their own walking range.
        range = 0x4000;
        if (character->GetCharacterKind() == 2) {
            s32 i = character->GetCharacterId();
            MissionDataView *table = gMissionData->mLoadedData;
            NpcParams *record;
            if (table != NULL) {
                record = &table->mNpcParams[i];
            } else {
                record = NULL;
            }
            range = record->mRandomWalkExtent << 9;
        }
        mTargetPosition.x = mHomeX;
        mTargetPosition.y = mHomeY;
        mTargetPosition.z = mHomeZ;
        span = range * 2 - 1;
        mTargetPosition.x += NextRandomBelow(&gMapMgr->mRandom, span) - (range = range - 1u);
        mTargetPosition.z += NextRandomBelow(&gMapMgr->mRandom, span) - range;
        mDone = 0;
    }
    ControlWalk::UpdateControl(ownerAddress);
}

void ScriptControlRandomWalk::SaveState(ScriptControlState *state) {
    state->mHomePending = mHomePending;
    state->mHomeX = mHomeX;
    state->mHomeY = mHomeY;
    state->mHomeZ = mHomeZ;
}

void ScriptControlRandomWalk::RestoreState(ScriptControlState *state) {
    mHomePending = state->mHomePending;
    if (mHomePending == 0) {
        mHomeX = state->mHomeX;
        mHomeY = state->mHomeY;
        mHomeZ = state->mHomeZ;
    }
    mPickTimer = 0;
}

s32 ScriptControlRandomWalk::GetScriptControlId() {
    return 0x8003;
}

s32 ScriptControlLookPlayer::GetScriptControlId() {
    return 0x8002;
}

s32 ScriptControlRandomDir::GetScriptControlId() {
    return 0x8001;
}

#pragma thumb off
