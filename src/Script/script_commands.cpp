#include "Sound/sound_mgr.h"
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
#include "Trial/trial.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_talk.h"
#include "Sprite/anim_player.h"
#include "Character/character_mgr.h"
#include "Save/play_stats.h"
#include "Sound/mode_sound_load.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map.h"
#include "Effect/flying_effect.h"
#include "Menu/menu_screens.h"
#include "Yakumono/yakumono.h"
#include "Message/message_text_mgr.h"
#include "Script/map_point_position.h"
#include "Script/script_threads.h"
#include "Pokemon/pokemon_data.h"
#include "Script/map_point.h"
#include "Player/player_states_and_movement.h"
#include "Message/message_bitmap.h"
#include "Message/message_window.h"
#include "Character/character_script_remove.h"
#include "Character/control_set_wait_all_and_moves.h"
#include "Message/message_window_show_close.h"
#include "Runtime/memory_clear.h"
#include "Mission/mission_variables.h"
#include "Camera/map_camera_class.h"
#include "Camera/shake_pattern_start.h"
#include "Graphics/screen_fade.h"
#include "Character/control_set_wait.h"
#include "Map/map_point_spawns.h"
#include "Character/character_visibility.h"
#include "types.h"
#include "Character/outline_and_character_defaults.h"
#include "Effect/effect_mgr_by_serial_and_owner.h"
#include "fixed_vector_operations.h"
#include "Map/map_data.h"
#include "terminate_by_endless_halt.h"
#include "Character/character_destructors.h"
#include "Character/control_remove.h"
#include "Yakumono/yakumono_reactions.h"
#include "Character/character_script_set.h"
#include "Menu/hp_gauge.h"
#include "Effect/polygon_effect.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Weather/map_weather_layers.h"
#include "Effect/polygon_effect_spawn_and_list.h"
#include "Memory/new_and_delete.h"
#include "Map/map_special.h"
#include "Map/spawn_slot.h"
#include "Sprite/billboard.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Camera/map_camera.h"
#include "Pokemon/hit_rate.h"
#include "Message/text_printer.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "File/compressible_file.h"
#include "file_open_read_and_seek.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "Collision/hit_area_find.h"
// ScriptMgr::mCaptureFlags
#define CAPTURE_FLAG_ICON18_FORBIDDEN 1
#define CAPTURE_FLAG_NO_PARTNERS 2
#define CAPTURE_FLAG_SKIPS_JOIN_PARTY 4
#define CAPTURE_FLAG_USES_REVIVE 8
#define CAPTURE_FLAG_DELETES_CAPTURED 16
#define CAPTURE_FLAG_NOT_NEW_POKEMON 32
#define CAPTURE_FLAG_EXPERIENCE_DISABLED 128

struct ScriptFileNames {
    /* 00 */ const char *mScriptName;
    /* 04 */ const char *mParamName;
};

ScriptMgr *gScriptMgr;

static ScriptFileNames gScriptFileNames[45] = {
    {"mission/script_mission100.dat", "mission/param_mission100.dat"},
    {"mission/script_mission001.dat", "mission/param_mission001.dat"},
    {"mission/script_mission002.dat", "mission/param_mission002.dat"},
    {"mission/script_mission003.dat", "mission/param_mission003.dat"},
    {"mission/script_mission004.dat", "mission/param_mission004.dat"},
    {"mission/script_mission005.dat", "mission/param_mission005.dat"},
    {"mission/script_mission006.dat", "mission/param_mission006.dat"},
    {"mission/script_mission007.dat", "mission/param_mission007.dat"},
    {"mission/script_mission008.dat", "mission/param_mission008.dat"},
    {"mission/script_mission009.dat", "mission/param_mission009.dat"},
    {"mission/script_mission010.dat", "mission/param_mission010.dat"},
    {"mission/script_mission011.dat", "mission/param_mission011.dat"},
    {"mission/script_mission012.dat", "mission/param_mission012.dat"},
    {"mission/script_mission013.dat", "mission/param_mission013.dat"},
    {"mission/script_mission014.dat", "mission/param_mission014.dat"},
    {"mission/script_mission015.dat", "mission/param_mission015.dat"},
    {"mission/script_mission016.dat", "mission/param_mission016.dat"},
    {"mission/script_mission017.dat", "mission/param_mission017.dat"},
    {"mission/script_mission018.dat", "mission/param_mission018.dat"},
    {"mission/script_mission019.dat", "mission/param_mission019.dat"},
    {"mission/script_mission020.dat", "mission/param_mission020.dat"},
    {"mission/script_mission021.dat", "mission/param_mission021.dat"},
    {"mission/script_mission022.dat", "mission/param_mission022.dat"},
    {"mission/script_mission023.dat", "mission/param_mission023.dat"},
    {"mission/script_mission024.dat", "mission/param_mission024.dat"},
    {"mission/script_rangertest.dat", "mission/param_rangertest.dat"},
    {"mission/script_arena.dat", "mission/param_arena.dat"},
    {"mission/script_rangerbase.dat", "mission/param_rangerbase.dat"},
    {"mission/script_m000m001.dat", "mission/param_m000m001.dat"},
    {"mission/script_m001m002.dat", "mission/param_m001m002.dat"},
    {"mission/script_m002m003.dat", "mission/param_m002m003.dat"},
    {"mission/script_m003m004.dat", "mission/param_m003m004.dat"},
    {"mission/script_m004m005.dat", "mission/param_m004m005.dat"},
    {"mission/script_m005m006.dat", "mission/param_m005m006.dat"},
    {"mission/script_m006m007.dat", "mission/param_m006m007.dat"},
    {"mission/script_m007m008.dat", "mission/param_m007m008.dat"},
    {"mission/script_m008m009.dat", "mission/param_m008m009.dat"},
    {"mission/script_m010m011.dat", "mission/param_m010m011.dat"},
    {"mission/script_m011m012.dat", "mission/param_m011m012.dat"},
    {"mission/script_m012m013.dat", "mission/param_m012m013.dat"},
    {"mission/script_m013m014.dat", "mission/param_m013m014.dat"},
    {"mission/script_m014m016.dat", "mission/param_m014m016.dat"},
    {"mission/script_m016m018.dat", "mission/param_m016m018.dat"},
    {"mission/script_m018m020.dat", "mission/param_m018m020.dat"},
    {"mission/script_quest.dat", "mission/param_quest.dat"},
};

ScriptOpcodeFunc gScriptOpcodeTable[32] = {&ScriptThread::ScriptAllocLocals,
                                           &ScriptThread::ScriptReturn,
                                           &ScriptThread::ScriptPushByte,
                                           &ScriptThread::ScriptPushHalf,
                                           &ScriptThread::ScriptPushWord,
                                           &ScriptThread::ScriptPushLocal,
                                           &ScriptThread::ScriptPop,
                                           &ScriptThread::ScriptPopToLocal,
                                           &ScriptThread::ScriptPushSwitch,
                                           &ScriptThread::ScriptCaseByte,
                                           &ScriptThread::ScriptCaseHalf,
                                           &ScriptThread::ScriptCaseWord,
                                           &ScriptThread::NopScriptOpcode8C,
                                           &ScriptThread::ScriptCountDownOrJump,
                                           &ScriptThread::NopScriptOpcode8E,
                                           &ScriptThread::NopScriptOpcode8F,
                                           &ScriptThread::NopScriptOpcode90,
                                           &ScriptThread::NopScriptOpcode91,
                                           &ScriptThread::ScriptJump,
                                           &ScriptThread::ScriptJumpIfZero,
                                           &ScriptThread::ScriptJumpToEnd,
                                           &ScriptThread::NopScriptOpcode95,
                                           &ScriptThread::NopScriptOpcode96,
                                           &ScriptThread::NopScriptOpcode97,
                                           &ScriptThread::NopScriptOpcode98,
                                           &ScriptThread::ScriptPopSwitch,
                                           0,
                                           0,
                                           0,
                                           0,
                                           0,
                                           &ScriptThread::ScriptCall};

ScriptStepFunc gScriptCommandTable[234] = {&ScriptThread::ScriptAdd,
                                           &ScriptThread::ScriptSubtract,
                                           &ScriptThread::ScriptMultiply,
                                           &ScriptThread::ScriptDivide,
                                           &ScriptThread::ScriptModulo,
                                           &ScriptThread::ScriptBitAnd,
                                           &ScriptThread::ScriptBitOr,
                                           &ScriptThread::ScriptBitXor,
                                           &ScriptThread::ScriptLogicalAnd,
                                           &ScriptThread::ScriptLogicalOr,
                                           &ScriptThread::ScriptGreaterOrEqual,
                                           &ScriptThread::ScriptLessOrEqual,
                                           &ScriptThread::ScriptEqual,
                                           &ScriptThread::ScriptNotEqual,
                                           &ScriptThread::ScriptGreater,
                                           &ScriptThread::ScriptLess,
                                           &ScriptThread::ScriptShiftLeft,
                                           &ScriptThread::ScriptShiftRight,
                                           &ScriptThread::ScriptNegate,
                                           &ScriptThread::ScriptLogicalNot,
                                           &ScriptThread::ScriptBitNot,
                                           &ScriptThread::ScriptSetThreadScript,
                                           &ScriptThread::ScriptStartThread,
                                           &ScriptThread::ScriptWaitForThread,
                                           &ScriptThread::ScriptWait,
                                           &ScriptThread::ScriptRaiseAllPriorityLimits,
                                           &ScriptThread::ScriptRestoreAllPriorityLimits,
                                           &ScriptThread::ScriptSetFreezeFlag4,
                                           &ScriptThread::ScriptClearFreezeFlag4,
                                           &ScriptThread::NopScriptCommand1D,
                                           &ScriptThread::NopScriptCommand1E,
                                           &ScriptThread::NopScriptCommand1F,
                                           &ScriptThread::NopScriptCommand20,
                                           &ScriptThread::NopScriptCommand21,
                                           &ScriptThread::NopScriptCommand22,
                                           &ScriptThread::NopScriptCommand23,
                                           &ScriptThread::ScriptShowSpeakerMessage,
                                           &ScriptThread::ScriptCloseMessage,
                                           &ScriptThread::ScriptShowMessage,
                                           &ScriptThread::ScriptCloseOwnMessage,
                                           &ScriptThread::ScriptChooseFromMenu,
                                           &ScriptThread::ScriptSetCaptureEndScript,
                                           &ScriptThread::ScriptClearCaptureEndScript,
                                           &ScriptThread::ScriptSetEnabledFlag1,
                                           &ScriptThread::ScriptClearEnabledFlag1,
                                           &ScriptThread::ScriptCountCapturedPokemon,
                                           &ScriptThread::ScriptCountCapturedPokemonOfId,
                                           &ScriptThread::NopScriptCommand2F,
                                           &ScriptThread::NopScriptCommand30,
                                           &ScriptThread::ScriptWaitCharacterControl,
                                           &ScriptThread::ScriptSetCharacterControlWait,
                                           &ScriptThread::ScriptWalkToMapPoint,
                                           &ScriptThread::ScriptRunToMapPoint,
                                           &ScriptThread::ScriptWalkPoints,
                                           &ScriptThread::ScriptRunPoints,
                                           &ScriptThread::ScriptTurnToCharacter,
                                           &ScriptThread::ScriptKeepTurnedToCharacter,
                                           &ScriptThread::ScriptTurnToHeading,
                                           &ScriptThread::ScriptWalkTowardHeading,
                                           &ScriptThread::ScriptWalkCharacterBack,
                                           &ScriptThread::ScriptWalkCharacterAhead,
                                           &ScriptThread::ScriptSetCharacterDirection,
                                           &ScriptThread::ScriptGetCharacterHeading,
                                           &ScriptThread::NopScriptCommand3F,
                                           &ScriptThread::ScriptSetCharacterEffect,
                                           &ScriptThread::ScriptPlaceCharacterAtMapPoint,
                                           &ScriptThread::ScriptHideCharacter,
                                           &ScriptThread::ScriptShowCharacter,
                                           &ScriptThread::ScriptIsCharacterHidden,
                                           &ScriptThread::ScriptIsCharacterOnScreen,
                                           &ScriptThread::ScriptEnableCharacterCollisionFlag,
                                           &ScriptThread::ScriptDisableCharacterCollisionFlag,
                                           &ScriptThread::ScriptGetCharacterCollisionFlag,
                                           &ScriptThread::ScriptEnableCharacterCollision,
                                           &ScriptThread::ScriptDisableCharacterCollision,
                                           &ScriptThread::ScriptWaitCharactersNear,
                                           &ScriptThread::ScriptWaitCharactersApart,
                                           &ScriptThread::ScriptPlaceCharacterAtRecord,
                                           &ScriptThread::ScriptGetPlayerCharacterIndex,
                                           &ScriptThread::ScriptWalkPlayerToMapPoint,
                                           &ScriptThread::ScriptWalkPlayerToMapPoint50,
                                           &ScriptThread::ScriptSetPlayerWait,
                                           &ScriptThread::ScriptTurnPlayerToDirection,
                                           &ScriptThread::ScriptTurnPlayerToNpc,
                                           &ScriptThread::NopScriptCommand54,
                                           &ScriptThread::ScriptKeepPlayerTurnedToNpc,
                                           &ScriptThread::NopScriptCommand56,
                                           &ScriptThread::ScriptEnablePlayerAnimUpdates,
                                           &ScriptThread::ScriptDisablePlayerAnimUpdates,
                                           &ScriptThread::ScriptSetPlayerDirection,
                                           &ScriptThread::ScriptSetPlayerHeadingToNpc,
                                           &ScriptThread::NopScriptCommand5B,
                                           &ScriptThread::NopScriptCommand5C,
                                           &ScriptThread::ScriptWalkPlayerInDirection,
                                           &ScriptThread::ScriptWalkPlayerBack,
                                           &ScriptThread::NopScriptCommand5F,
                                           &ScriptThread::NopScriptCommand60,
                                           &ScriptThread::ScriptGetPlayerIdOrPokemonLimit,
                                           &ScriptThread::ScriptWaitPlayerControl,
                                           &ScriptThread::ScriptFindNpcIndex,
                                           &ScriptThread::ScriptRemoveNpcMember,
                                           &ScriptThread::ScriptFindPokemonIndex,
                                           &ScriptThread::ScriptSpawnPokemon,
                                           &ScriptThread::ScriptDeletePokemon,
                                           &ScriptThread::ScriptRemoveFollowerMember,
                                           &ScriptThread::ScriptFindYakumonoIndex,
                                           &ScriptThread::ScriptHasYakumono,
                                           &ScriptThread::ScriptSetHelpDoneScript,
                                           &ScriptThread::ScriptSpawnYakumono,
                                           &ScriptThread::ScriptFadeInMainScreen,
                                           &ScriptThread::ScriptFadeInMainScreenByParam,
                                           &ScriptThread::ScriptWaitMainScreenFade,
                                           &ScriptThread::ScriptFadeMainScreenToBlack,
                                           &ScriptThread::ScriptFadeMainScreenToBlackByParam,
                                           &ScriptThread::ScriptFadeMainScreenToWhite,
                                           &ScriptThread::ScriptFadeMainScreenToWhiteByParam,
                                           &ScriptThread::ScriptRequestMapChange,
                                           &ScriptThread::ScriptRequestMapChangeNoScript,
                                           &ScriptThread::ScriptStartShakePattern,
                                           &ScriptThread::ScriptStopShakePattern,
                                           &ScriptThread::ScriptIsScreenShaking,
                                           &ScriptThread::ScriptForceCharacterSpawns,
                                           &ScriptThread::ScriptCameraFollowParty,
                                           &ScriptThread::ScriptCameraFollowNpc,
                                           &ScriptThread::NopScriptCommand7C,
                                           &ScriptThread::ScriptCameraToMapPoint,
                                           &ScriptThread::ScriptCameraToPlayer,
                                           &ScriptThread::ScriptCameraToNpc,
                                           &ScriptThread::NopScriptCommand80,
                                           &ScriptThread::ScriptWaitCamera,
                                           &ScriptThread::ScriptStartSoundSeqById,
                                           &ScriptThread::ScriptSetBaseSoundSeq,
                                           &ScriptThread::ScriptStopCurrentSoundSeq,
                                           &ScriptThread::ScriptSetMissionVariable,
                                           &ScriptThread::ScriptGetMissionVariable,
                                           &ScriptThread::ScriptPlaceNpcsBelowPlayer,
                                           &ScriptThread::ScriptWalkNpcsBelowPlayer,
                                           &ScriptThread::ScriptPlaceNpcBelowPlayer,
                                           &ScriptThread::ScriptWalkNpcBelowPlayer,
                                           &ScriptThread::ScriptPlaceNpcAboveRightOfPlayer,
                                           &ScriptThread::ScriptPlaceNpcLeftOfPlayer,
                                           &ScriptThread::ScriptWalkNpcLeftOfPlayer,
                                           &ScriptThread::ScriptRequestModeCheckSystem,
                                           &ScriptThread::ScriptAddNpcMember,
                                           &ScriptThread::ScriptSpawnNpcMember,
                                           &ScriptThread::ScriptRemoveNpcMemberNoResult,
                                           &ScriptThread::ScriptHasPokemonMember,
                                           &ScriptThread::ScriptPlaceNpcAtMapPoint,
                                           &ScriptThread::ScriptPlacePlayerAtMapPoint,
                                           &ScriptThread::ScriptHasNpcMember,
                                           &ScriptThread::ScriptPlayStreamSound,
                                           &ScriptThread::ScriptSetCharacterScript,
                                           &ScriptThread::ScriptRemoveCharacterScript,
                                           &ScriptThread::ScriptDeleteBetbeterMembers,
                                           &ScriptThread::ScriptStartApproachAction,
                                           &ScriptThread::ScriptWaitApproachAction,
                                           &ScriptThread::ScriptWaitActionControl,
                                           &ScriptThread::ScriptWalkCharacterToMapPoint,
                                           &ScriptThread::ScriptRunCharacterToMapPoint,
                                           &ScriptThread::ScriptKeepPlayerTurnedToCharacter,
                                           &ScriptThread::ScriptSetDirectionUnchecked,
                                           &ScriptThread::ScriptStartShakePattern2,
                                           &ScriptThread::ScriptWaitScreenShake,
                                           &ScriptThread::ScriptWalkCharacterToPlayer,
                                           &ScriptThread::ScriptDropValue,
                                           &ScriptThread::ScriptIsPartyMember,
                                           &ScriptThread::ScriptRemovePartyMember,
                                           &ScriptThread::ScriptDeletePartyMember,
                                           &ScriptThread::ScriptSetCharacterHeadingToPoint,
                                           &ScriptThread::ScriptDeletePokemonMembers,
                                           &ScriptThread::ScriptRequestCapture,
                                           &ScriptThread::ScriptRequestPairCapture,
                                           &ScriptThread::ScriptFindNearbyYakumono,
                                           &ScriptThread::ScriptGetPlayerMapId,
                                           &ScriptThread::ScriptShowMapWeatherKiri3,
                                           &ScriptThread::ScriptHideMapWeatherKiri3,
                                           &ScriptThread::ScriptSetHelpDoneScriptByIndex,
                                           &ScriptThread::ScriptGetCharacterKind,
                                           &ScriptThread::ScriptSpawnPokemonMember,
                                           &ScriptThread::ScriptSpawnNpc,
                                           &ScriptThread::ScriptCountPokemonMembers,
                                           &ScriptThread::ScriptSetCharacterTalkScript,
                                           &ScriptThread::ScriptSpawnEffect,
                                           &ScriptThread::ScriptSpawnAnimLoopEffect,
                                           &ScriptThread::ScriptClearCharacterTalkScript,
                                           &ScriptThread::ScriptClearHelpDoneScriptByIndex,
                                           &ScriptThread::ScriptClearHelpDoneScript,
                                           &ScriptThread::NopScriptCommandBB,
                                           &ScriptThread::ScriptTurnToEachOther,
                                           &ScriptThread::ScriptWaitBothCharacterControls,
                                           &ScriptThread::ScriptResetCameraToPlayer,
                                           &ScriptThread::ScriptCameraToCharacter,
                                           &ScriptThread::ScriptGetParam,
                                           &ScriptThread::ScriptFreezeWithLimitsRestored,
                                           &ScriptThread::ScriptUnfreezeWithLimitsRaised,
                                           &ScriptThread::ScriptPushMapPoint,
                                           &ScriptThread::ScriptPushOffsetMapPoint,
                                           &ScriptThread::ScriptPushCharacterOffsetPoint,
                                           &ScriptThread::ScriptGetMapPointX,
                                           &ScriptThread::ScriptGetMapPointY,
                                           &ScriptThread::ScriptResetTrail,
                                           &ScriptThread::ScriptGetPlayerHpOrRevives,
                                           &ScriptThread::ScriptSetPlayerHpOrRevives,
                                           &ScriptThread::ScriptGetCharacterIdOrIndex,
                                           &ScriptThread::ScriptSetCharacterId,
                                           &ScriptThread::ScriptRandomBelow,
                                           &ScriptThread::ScriptSpawnPokemonWithId,
                                           &ScriptThread::ScriptGetPartnerSpecies,
                                           &ScriptThread::ScriptGetOwnerIndex,
                                           &ScriptThread::ScriptFindCharacterIndex,
                                           &ScriptThread::ScriptGetCoordinate,
                                           &ScriptThread::ScriptProcessTargetCharacter,
                                           &ScriptThread::ScriptStartCharacterApproach,
                                           &ScriptThread::ScriptShowCharacterMessage,
                                           &ScriptThread::ScriptExecIdleAndDelayedScript,
                                           &ScriptThread::ScriptGetCaptureResult,
                                           &ScriptThread::ScriptExecCapture,
                                           &ScriptThread::ScriptSetMessagePosition,
                                           &ScriptThread::ScriptExecCharacterScript,
                                           &ScriptThread::ScriptExecMisc,
                                           &ScriptThread::ScriptExecMission,
                                           &ScriptThread::ScriptExecMap,
                                           &ScriptThread::ScriptExecPlayer,
                                           &ScriptThread::ScriptSpawnItem,
                                           &ScriptThread::ScriptExecSound,
                                           &ScriptThread::ScriptProcessMessage,
                                           &ScriptThread::ScriptExecTrial,
                                           &ScriptThread::ScriptRequestMission,
                                           &ScriptThread::ScriptRequestCompe,
                                           &ScriptThread::ScriptStartMoveToMapPoint,
                                           &ScriptThread::ScriptExecCompe,
                                           &ScriptThread::ScriptExecObtainedItems,
                                           &ScriptThread::ScriptProcessCharacter,
                                           &ScriptThread::ScriptPushMidpoint};

static const s32 gScriptEffectIds[10] = {
    0x0, 0x77, 0x78, 0x79, 0x148, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f,
};

static s32 gEightWayHeadings[8] = {0x0,     RADIANS_EIGHTH_TURN,   RADIANS_QUARTER_TURN, 0x25b3, RADIANS_HALF_TURN,
                                   -0x25b3, -RADIANS_QUARTER_TURN, -RADIANS_EIGHTH_TURN};

s32 GetSpeciesNo(s32 pokemonId) {
    return gPokemonDataTable->mEntries[pokemonId].mRecord->mSpeciesNo;
}

s32 GetListYakumonoIndex(s32 listIndex) {
    return gYakumonoCsv->mYakumonoList[listIndex].mEntry->mYakumonoIndex;
}

void StartPartyMapColorFade(s32 party, s32 color, s32 frames) {
    Character *leader = GetMemberCharacter(&gGameData->mParties[party], 0);
    switch (color) {
        case MAP_COLOR_FADE_BLACK:
            SetMapGrayTint(leader->mAccessMap, FALSE, frames, 0);
            break;
        case MAP_COLOR_FADE_WHITE:
            SetMapGrayTint(leader->mAccessMap, FALSE, frames, 0xffff);
            break;
        case MAP_COLOR_FADE_GRAY:
            SetMapGrayTint(leader->mAccessMap, TRUE, frames, 0xffff);
            break;
    }
}

void RequestScriptMode(s32 request, s32 party) {
    switch (request) {
        case SCRIPT_MODE_CHECK_SYSTEM:
            RequestNextFactory(gModeMgr, gFactoryModeCheckSystem);
            break;
        case SCRIPT_MODE_NAMESELECT:
            RequestNextFactory(gModeMgr, gFactoryModeNameselect);
            break;
        case SCRIPT_MODE_LETTER:
            RequestNextFactory(gModeMgr, gFactoryModeLetter);
            break;
        case SCRIPT_MODE_TRAVEL:
            RequestNextFactory(gModeMgr, gFactoryModeTravel);
            break;
        case SCRIPT_MODE_STAFFROLL:
            gModeMgr->RequestStaffroll(party);
            break;
    }
}

s32 GetScriptPlayStat(s32 stat) {
    s32 result;
    switch (stat) {
        case 0:
            result = 0;
            break;
        case 1:
            result = GetStat64(gPlayStats, 0x13000000) / 60;
            break;
        case 2: {
            s64 total = GetSignedStat64(gPlayStats, 0x14000000);
            result = total / 0x4000;
            if (total > 0 && result == 0) {
                result = 1;
            }
            break;
        }
        case 3: {
            s64 total = GetSignedStat64(gPlayStats, 0x14000001);
            result = total / 0x4000;
            if (total > 0 && result == 0) {
                result = 1;
            }
            break;
        }
        case 4:
            result = GetStat(gPlayStats, 0x11200014);
            break;
        case 5:
            result = GetStat(gPlayStats, 0x11200015);
            break;
    }
    return result;
}

// The three kind tests cannot all hold for one value
void SetPartyMembersFlag(s32 party, s32 enable) {
    s32 memberCount = gGameData->mParties[party].mMemberCount;
    s32 i;
    for (i = 0; i < memberCount; i++) {
        Character *member = GetMemberCharacter(&gGameData->mParties[party], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_NPC &&
            member->GetCharacterKind() == CHARACTER_KIND_PLAYER &&
            member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
            if (enable != 0) {
                member->mFlags |= COLLISION_FLAG_SOLID;
            } else {
                member->mFlags &= ~COLLISION_FLAG_SOLID;
            }
        }
    }
}

// Eighth turns 0..8 to a signed angle
s32 GetEighthTurnHeading(s32 eighth) {
    if (eighth <= 4) {
        return eighth * RADIANS_EIGHTH_TURN;
    }
    return (8 - eighth) * -RADIANS_EIGHTH_TURN;
}

void ExecScriptThreadWrapper(ScriptThread *thread) {
    ExecScriptThread(thread);
}

// A command that does not return 3 is rewound by its two bytes and run again on the next call
void ExecScriptThread(ScriptThread *thread) {
    s32 step = thread->mCommandStep;
    while (thread->mWaitTimer == 0) {
        u8 opcode = *thread->mPc++;
        if (opcode != SCRIPT_OPCODE_COMMAND) {
            (thread->*gScriptOpcodeTable[opcode - SCRIPT_OPCODE_BASE])();
        } else {
            s32 stackTop = thread->mStackTop;
            step = CallScriptCommand(thread, step);
            if (step == 3) {
                step = 0;
            } else {
                thread->mPc = thread->mPc - 2;
                thread->mStackTop = stackTop;
                break;
            }
        }
    }
    thread->mCommandStep = step;
    if (thread->mWaitTimer != 0) {
        thread->mWaitTimer--;
    }
}

void ScriptThread::ScriptAllocLocals() {
    s32 frameBase = mFrameBase;
    mCallStack[++mCallStackTop] = frameBase;
    mFrameBase = mFrameBase - *mPc++;
}

void ScriptThread::ScriptReturn() {
    mFrameBase = mCallStack[mCallStackTop--];
    if (mCallStackTop != -1) {
        mCodeSize = mCallStack[mCallStackTop--];
        mCode = (u8 *) mCallStack[mCallStackTop--];
        mPc = (u8 *) mCallStack[mCallStackTop--];
    } else {
        mWaitTimer = 1;
    }
}

void ScriptThread::ScriptPushByte() {
    s32 value = *mPc++;
    if (value >= 0x80) {
        value -= 0x100;
    }
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPushHalf() {
    s32 value = ReadScriptHalf(this);
    if (value >= 0x8000) {
        value -= 0x10000;
    }
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPushWord() {
    s32 value = ReadScriptWord(this);
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPushLocal() {
    s32 value = mVariables[mFrameBase + *mPc++];
    mStack[++mStackTop] = value;
}

void ScriptThread::ScriptPop() {
    mStackTop--;
}

void ScriptThread::ScriptPopToLocal() {
    s32 value = mStack[mStackTop--];
    mVariables[mFrameBase + *mPc++] = value;
}

u32 ReadScriptByte(ScriptThread *thread) {
    return *thread->mPc++;
}

u32 ReadScriptHalf(ScriptThread *thread) {
    u32 value = *thread->mPc++;
    value |= *thread->mPc++ << 8;
    return value;
}

u32 ReadScriptWord(ScriptThread *thread) {
    u32 value = *thread->mPc++;
    value |= *thread->mPc++ << 8;
    value |= *thread->mPc++ << 16;
    value |= *thread->mPc++ << 24;
    return value;
}

void ScriptThread::ScriptCountDownOrJump() {
    s32 count = mStack[mStackTop--];
    if (count > 0) {
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = count - 1;
        mPc = mPc + 4;
    } else {
        mPc = (u8 *) ReadScriptWord(this);
    }
}

void ScriptThread::ScriptJumpToEnd() {
    mPc = mCode + mCodeSize - 2;
}

void ScriptThread::ScriptJump() {
    mPc = (u8 *) ReadScriptWord(this);
}

void ScriptThread::ScriptJumpIfZero() {
    s32 value = mStack[mStackTop--];
    if (value == 0) {
        mPc = (u8 *) ReadScriptWord(this);
    } else {
        mPc = mPc + 4;
    }
}

void ScriptThread::ScriptPushSwitch() {
    s32 value = mStack[mStackTop--];
    mSwitchStack[++mSwitchStackTop] = value << 1;
}

// The switch entry is the value times 2, bit 0 set once a case matched
void ScriptThread::ScriptCaseByte() {
    s32 caseValue = ReadScriptByte(this);
    s32 entry = mSwitchStack[mSwitchStackTop];
    if ((entry & 1) == 0) {
        if (caseValue == entry >> 1) {
            mStack[++mStackTop] = 1;
            mSwitchStack[mSwitchStackTop] |= 1;
            return;
        }
        mStack[++mStackTop] = 0;
        return;
    }
    mStack[++mStackTop] = 1;
}

void ScriptThread::ScriptCaseHalf() {
    s32 caseValue = ReadScriptHalf(this);
    s32 entry = mSwitchStack[mSwitchStackTop];
    if ((entry & 1) == 0) {
        if (caseValue == entry >> 1) {
            mStack[++mStackTop] = 1;
            mSwitchStack[mSwitchStackTop] |= 1;
            return;
        }
        mStack[++mStackTop] = 0;
        return;
    }
    mStack[++mStackTop] = 1;
}

void ScriptThread::ScriptCaseWord() {
    s32 caseValue = ReadScriptWord(this);
    s32 entry = mSwitchStack[mSwitchStackTop];
    if ((entry & 1) == 0) {
        if (caseValue == entry >> 1) {
            mStack[++mStackTop] = 1;
            mSwitchStack[mSwitchStackTop] |= 1;
            return;
        }
        mStack[++mStackTop] = 0;
        return;
    }
    mStack[++mStackTop] = 1;
}

void ScriptThread::ScriptPopSwitch() {
    mSwitchStackTop--;
}

void ScriptThread::ScriptCall() {
    s32 returnPos = (s32) mPc + 4;
    mCallStack[++mCallStackTop] = returnPos;
    s32 codeStart = (s32) mCode;
    mCallStack[++mCallStackTop] = codeStart;
    s32 codeSize = mCodeSize;
    mCallStack[++mCallStackTop] = codeSize;
    mCode = (u8 *) ReadScriptWord(this);
    mPc = mCode;
    mCodeSize = ReadScriptWord(this) + 4;
}

void ScriptThread::NopScriptOpcode8C() {}

void ScriptThread::NopScriptOpcode8F() {}

void ScriptThread::NopScriptOpcode90() {}

void ScriptThread::NopScriptOpcode8E() {}

void ScriptThread::NopScriptOpcode95() {}

void ScriptThread::NopScriptOpcode96() {}

void ScriptThread::NopScriptOpcode97() {}

void ScriptThread::NopScriptOpcode98() {}

void ScriptThread::NopScriptOpcode91() {}

s32 CallScriptCommand(ScriptThread *thread, s32 step) {
    return (thread->*gScriptCommandTable[*thread->mPc++])(step);
}

s32 ScriptThread::ScriptAdd(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first + second;
    return 3;
}

s32 ScriptThread::ScriptSubtract(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first - second;
    return 3;
}

s32 ScriptThread::ScriptMultiply(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first * second;
    return 3;
}

s32 ScriptThread::ScriptDivide(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first / second;
    return 3;
}

s32 ScriptThread::ScriptModulo(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first % second;
    return 3;
}

s32 ScriptThread::ScriptBitAnd(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first & second;
    return 3;
}

s32 ScriptThread::ScriptBitOr(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first | second;
    return 3;
}

s32 ScriptThread::ScriptBitXor(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first ^ second;
    return 3;
}

s32 ScriptThread::ScriptLogicalAnd(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    s32 result = (first != 0 && second != 0) ? 1 : 0;
    mStack[++mStackTop] = result;
    return 3;
}

s32 ScriptThread::ScriptLogicalOr(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    s32 result = (first != 0 || second != 0) ? 1 : 0;
    mStack[++mStackTop] = result;
    return 3;
}

s32 ScriptThread::ScriptGreaterOrEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first >= second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptLessOrEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first <= second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first == second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptNotEqual(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first != second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptGreater(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first > second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptLess(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = first < second ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptShiftLeft(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first << second;
    return 3;
}

s32 ScriptThread::ScriptShiftRight(s32) {
    s32 second = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    mStack[++mStackTop] = first >> second;
    return 3;
}

s32 ScriptThread::ScriptNegate(s32) {
    s32 value = mStack[mStackTop--];
    mStack[++mStackTop] = -value;
    return 3;
}

s32 ScriptThread::ScriptLogicalNot(s32) {
    s32 value = mStack[mStackTop--];
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = value == 0 ? 1 : 0;
    return 3;
}

s32 ScriptThread::ScriptBitNot(s32) {
    s32 value = mStack[mStackTop--];
    mStack[++mStackTop] = ~value;
    return 3;
}

s32 ScriptThread::ScriptSetThreadScript(s32) {
    JumpThreadToScript(this, mStack[mStackTop--]);
    return 3;
}

s32 ScriptThread::ScriptStartThread(s32) {
    s32 scriptId = mStack[mStackTop--];
    Character *owner = mOwner.GetCharacter();
    mStack[++mStackTop] = StartPartyScriptThread(mScriptMgr, scriptId, mPartyIndex, owner);
    return 3;
}

s32 ScriptThread::ScriptWaitForThread(s32) {
    if (IsScriptThreadFinished(mScriptMgr, mStack[mStackTop--]) != FALSE) {
        return 3;
    }
    return 1;
}

s32 ScriptThread::ScriptWait(s32) {
    mWaitTimer = mStack[mStackTop--];
    return 3;
}

s32 ScriptThread::ScriptRaiseAllPriorityLimits(s32) {
    gModeMgr->SetAllPriorityLimitsRaised(TRUE);
    return 3;
}

// Puts every player's touch priority limit back to 3.
s32 ScriptThread::ScriptRestoreAllPriorityLimits(s32) {
    gModeMgr->SetAllPriorityLimitsRaised(FALSE);
    return 3;
}

s32 ScriptThread::ScriptSetFreezeFlag4(s32) {
    gModeMgr->SetFreezeFlag4(TRUE);
    return 3;
}

s32 ScriptThread::ScriptClearFreezeFlag4(s32) {
    gModeMgr->SetFreezeFlag4(FALSE);
    return 3;
}

s32 ScriptThread::NopScriptCommand1D(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand1E(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand1F(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand20(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand21(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand22(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand23(s32) {
    return 3;
}

s32 ScriptThread::ScriptShowSpeakerMessage(s32 step) {
    s32 messageId = mStack[mStackTop--];
    s32 characterId = mStack[mStackTop--];
    if (step == 0) {
        Character *character = FindCharacter(gCharacterMgr, characterId);
        if (character != NULL) {
            character->mCharacterFlags &= ~CHARACTER_FLAGS_OUTLINES;
            character->mCharacterFlags |= CHARACTER_FLAG_GREEN_OUTLINE;
            MessageWindow *oldWindow = mMessageWindow;
            if (oldWindow != NULL) {
                delete oldWindow;
            }
            mMessageWindow = ShowCharacterMessage(1, characterId, messageId);
            s32 lineCount = mMessageLines;
            s32 windowWidth = mMessageWidth;
            if ((windowWidth | lineCount) != 0) {
                mMessageWindow->SetSize(lineCount, windowWidth);
                mMessageWidth = 0;
                mMessageLines = 0;
            }
            if (mMessagePosition == 0) {
                MessageWindow *window = mMessageWindow;
                window->mCol = 2;
                window->mRow = 1;
            }
            mMessagePosition = 0xff;
        }
        return 1;
    }
    if ((mMessageWindow->mWindowFlags & MESSAGE_WINDOW_HIDDEN) <= 0 &&
        (mMessageWindow->mWindowFlags & MESSAGE_WINDOW_STOPPED) <= 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptCloseMessage(s32 step) {
    MessageWindow *window = mMessageWindow;
    if (window != NULL) {
        if (step == 0) {
            window->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
            SetAllCharacterGreenOutlines(gCharacterMgr, 0);
            return 1;
        }
        mMessageWindow = NULL;
        return 3;
    }
    if (step == 0) {
        CloseMessageWindow(6);
        SetAllCharacterGreenOutlines(gCharacterMgr, 0);
        return 1;
    }
    if (IsMessageWindowClosed(6) != FALSE) {
        return 3;
    }
    return 1;
}

s32 ScriptThread::ScriptShowMessage(s32 step) {
    s32 messageId = mStack[mStackTop--];
    if (step == 0) {
        MessageWindow *oldWindow = mMessageWindow;
        if (oldWindow != NULL) {
            delete oldWindow;
        }
        mMessageWindow = ShowCharacterMessage(2, 0, messageId);
        s32 lineCount = mMessageLines;
        s32 windowWidth = mMessageWidth;
        if ((windowWidth | lineCount) != 0) {
            mMessageWindow->SetSize(lineCount, windowWidth);
            mMessageWidth = 0;
            mMessageLines = 0;
        }
        if (mMessagePosition == 0) {
            MessageWindow *window = mMessageWindow;
            window->mCol = 2;
            window->mRow = 1;
        }
        return 1;
    }
    if ((mMessageWindow->mWindowFlags & MESSAGE_WINDOW_HIDDEN) <= 0 &&
        (mMessageWindow->mWindowFlags & MESSAGE_WINDOW_STOPPED) <= 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptCloseOwnMessage(s32 step) {
    if (step == 0) {
        mMessageWindow->mWindowFlags |= MESSAGE_WINDOW_CLOSE;
        mMessageWindow = NULL;
        SetAllCharacterGreenOutlines(gCharacterMgr, 0);
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptChooseFromMenu(s32 step) {
    if (step == 0) {
        RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
        return 1;
    }
    MenuBase *menu = gMenuMgr->mMenu;
    s32 choice = menu != NULL ? menu->GetMenuChoice() : -1;
    if (choice == -1) {
        return 1;
    }
    mStack[++mStackTop] = choice;
    return 3;
}

s32 ScriptThread::ScriptSetCaptureEndScript(s32) {
    s32 flag = mStack[mStackTop--];
    s32 valueIndex = mStackTop--;
    gModeMgr->SetCaptureEndScript(mPartyIndex, mStack[valueIndex], flag != 0);
    return 3;
}

s32 ScriptThread::ScriptClearCaptureEndScript(s32) {
    gModeMgr->SetCaptureEndScript(mPartyIndex, 0, 0);
    return 3;
}

s32 ScriptThread::ScriptSetEnabledFlag1(s32) {
    gModeMgr->SetEnabledFlag1(TRUE);
    return 3;
}

s32 ScriptThread::ScriptClearEnabledFlag1(s32) {
    gModeMgr->SetEnabledFlag1(FALSE);
    return 3;
}

s32 ScriptThread::ScriptCountCapturedPokemon(s32) {
    CaptureResults *entries = gModeMgr->GetCaptureResult(0);
    s32 count = 0;
    s32 i;
    for (i = 0; i < entries->mResultPokemonCount; i++) {
        if (entries->mResults[i].mCaptured != 0) {
            count++;
        }
    }
    mStack[++mStackTop] = count;
    return 3;
}

s32 ScriptThread::ScriptCountCapturedPokemonOfId(s32) {
    s32 entryId = mStack[mStackTop--];
    CaptureResults *entries = gModeMgr->GetCaptureResult(0);
    s32 count = 0;
    s32 i;
    for (i = 0; i < entries->mResultPokemonCount; i++) {
        if (entries->mResults[i].mCaptured != 0 && entryId == entries->mResults[i].mPokemonId) {
            count++;
        }
    }
    mStack[++mStackTop] = count;
    return 3;
}

s32 ScriptThread::NopScriptCommand2F(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand30(s32) {
    return 3;
}

s32 ScriptThread::ScriptWalkToMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 point = GetMapPointPosition(gScriptMgr, pointId);
        SetWalkControl(gCharacterMgr, character, &point);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptRunToMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 point = GetMapPointPosition(gScriptMgr, pointId);
        SetRunControl(gCharacterMgr, character, &point);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

// A last point of 0 means the one before the next point at x 0, z 0
s32 ScriptThread::ScriptWalkPoints(s32) {
    Character *character;
    s32 last = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    character = (Character *) FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        if (last == 0) {
            s32 i;
            for (i = first; last == 0; i++) {
                Vec3 point;
                point = GetMapMgrPointPosition(gMapMgr, i);
                if (point.x == 0 && point.z == 0) {
                    last = i - 1;
                }
            }
        }
        SetWalkPointsControl(gCharacterMgr, character, first, last);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptRunPoints(s32) {
    Character *character;
    s32 last = mStack[mStackTop--];
    s32 first = mStack[mStackTop--];
    character = (Character *) FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        if (last == 0) {
            s32 i;
            for (i = first; last == 0; i++) {
                Vec3 point;
                point = GetMapMgrPointPosition(gMapMgr, i);
                if (point.x == 0 && point.z == 0) {
                    last = i - 1;
                }
            }
        }
        SetRunPointsControl(gCharacterMgr, character, first, last);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptTurnToHeading(s32) {
    s32 eighth = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        CharacterMgr *characterMgr = gCharacterMgr;
        SetTurnControl(characterMgr, character, GetEighthTurnHeading(eighth), RADIANS_FULL_TURN);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptTurnToCharacter(s32) {
    s32 targetId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Character *target = FindCharacter(gCharacterMgr, targetId);
    if (character != NULL && target != NULL) {
        SetTurnToCharacterControl(gCharacterMgr, character, target, RADIANS_FULL_TURN);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptKeepTurnedToCharacter(s32) {
    s32 targetId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Character *target = FindCharacter(gCharacterMgr, targetId);
    if (character != NULL && target != NULL) {
        SetKeepTurnedControl(gCharacterMgr, character, target, RADIANS_FULL_TURN);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptWalkTowardHeading(s32) {
    s32 eighth = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        s32 angle = GetEighthTurnHeading(eighth);
        Vec3 offset;
        __clear(&offset, 12);
        s32 sine;
        sine = LookupSin(angle);
        offset.x = -sine;
        offset.z = -LookupCos(angle);
        Vec3 position = *character->GetPosition();
        position.x = position.x + MUL_FIXED12_ROUNDED(offset.x, 0x2000);
        position.z = position.z + MUL_FIXED12_ROUNDED(offset.z, 0x2000);
        SetWalkControl(gCharacterMgr, character, &position);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

struct ScreenPixel {
    s32 x;
    s32 y;
};

static inline s32 SetFlagIfOnScreen(ScreenPixel pixel, s32 &flag) {
    if (pixel.x >= 0 && pixel.x < 0x100 && pixel.y >= 0 && pixel.y < 192) {
        flag = 1;
    }
    return flag;
}

static inline ScreenPixel MakeScreenPixel(EnumInt y, s32 x) {
    ScreenPixel pixel;
    pixel.x = x + 128;
    pixel.y = y + 96;
    return pixel;
}

// Walks the character to the point two units behind its heading
s32 ScriptThread::ScriptWalkCharacterBack(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        s32 heading = character->GetHeading() + RADIANS_HALF_TURN;
        Vec3 direction;
        __clear(&direction, 12);
        s32 sine;
        sine = LookupSin(heading);
        direction.x = -sine;
        direction.z = -LookupCos(heading);
        Vec3 goal = *character->GetPosition();
        goal.x = goal.x + MUL_FIXED12_ROUNDED(direction.x, 0x2000);
        goal.z = goal.z + MUL_FIXED12_ROUNDED(direction.z, 0x2000);
        SetWalkControl(gCharacterMgr, character, &goal);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

// Walks the character two units ahead along its heading
s32 ScriptThread::ScriptWalkCharacterAhead(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        s32 heading = character->GetHeading();
        Vec3 direction;
        __clear(&direction, 12);
        s32 sine;
        sine = LookupSin(heading);
        direction.x = -sine;
        direction.z = -LookupCos(heading);
        Vec3 goal = *character->GetPosition();
        goal.x = goal.x + MUL_FIXED12_ROUNDED(direction.x, 0x2000);
        goal.z = goal.z + MUL_FIXED12_ROUNDED(direction.z, 0x2000);
        SetWalkControl(gCharacterMgr, character, &goal);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

// The script stays on this command until the control is done
s32 ScriptThread::ScriptWaitCharacterControl(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        if (character->IsControlDone() == FALSE) {
            return 1;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptSetCharacterControlWait(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        SetWaitControl(gCharacterMgr, character);
    }
    return 3;
}

s32 ScriptThread::ScriptHideCharacter(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
        SetCharacterScriptHidden(character, 1);
    }
    return 3;
}

s32 ScriptThread::ScriptShowCharacter(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mCharacterFlags = character->mCharacterFlags & ~CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
        SetCharacterScriptHidden(character, 0);
    }
    return 3;
}

s32 ScriptThread::ScriptIsCharacterHidden(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        if (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
            character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
            BOOL isHidden = character->IsHiddenOutOfPlay();
            mStack[++mStackTop] = isHidden;
        } else {
            s32 isHidden = (character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) != 0 ? 1 : 0;
            mStack[++mStackTop] = isHidden;
        }
    } else {
        mStack[++mStackTop] = 0;
    }
    return 3;
}

// Pushes 1 when the character is not hidden and its position is inside the screen
s32 ScriptThread::ScriptIsCharacterOnScreen(s32) {
    s32 characterId = mStack[mStackTop--];
    s32 isOnScreen = 0;
    Character *character = FindCharacter(gCharacterMgr, characterId);
    if (character != NULL && (character->mCharacterFlags & CHARACTER_FLAGS_HIDDEN) == 0) {
        Map *map = character->mAccessMap;
        Vec3 *position = character->GetPosition();
        SetFlagIfOnScreen(MakeScreenPixel((EnumInt) (((position->z - map->mLookAtInMap.z - map->mOrigin.z) >> 9) -
                                                     ((position->y - map->mLookAtInMap.y - map->mOrigin.y) >> 9)),
                                          ((position->x - map->mLookAtInMap.x - map->mOrigin.x) >> 9)),
                          isOnScreen);
    }
    mStack[++mStackTop] = isOnScreen;
    return 3;
}

s32 ScriptThread::ScriptSetCharacterEffect(s32) {
    s32 duration = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    u32 effectNumber = mStack[mStackTop--];
    s32 characterIndex = mStack[mStackTop--];
    if (effectNumber >= 10) {
        OS_Terminate();
        effectNumber = 1;
    }
    s32 effectId = gScriptEffectIds[effectNumber];
    Character *character = FindCharacter(gCharacterMgr, characterIndex);
    if (character != NULL) {
        Map *map = character->mAccessMap;
        if (map != NULL) {
            EffectMgr *effects = &map->mEffectMgr;
            if (effectNumber != 0) {
                if (pointId != -1) {
                    Vec3 point = GetMapPointPosition(gScriptMgr, pointId);
                    EffectHandle pointEffect;
                    SetEffectHandle(&pointEffect,
                                    SpawnEffect(effects, effectId, character, NULL, NULL, &point, duration, 0, 0, 6));
                } else {
                    Vec3 position = *character->GetPosition();
                    Vec3 offset = character->GetEffectOffset();
                    EffectHandle positionEffect;
                    SetEffectHandle(&positionEffect, SpawnEffect(effects, effectId, character, &position, NULL, &offset,
                                                                 duration, 0, 0, 6));
                }
            } else {
                StopAllEffectsByOwner(effects, character);
            }
        }
    }
    return 3;
}

s32 ScriptThread::NopScriptCommand3F(s32) {
    return 3;
}

s32 ScriptThread::ScriptPlaceCharacterAtMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        character->SetPosition(&position);
    }
    return 3;
}

s32 ScriptThread::ScriptSetCharacterDirection(s32) {
    s32 direction = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->SetHeading(GetEighthTurnHeading(direction));
    }
    return 3;
}

s32 ScriptThread::ScriptGetCharacterHeading(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        s32 heading = character->GetHeading();
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = heading;
    }
    return 3;
}

s32 ScriptThread::ScriptDisableCharacterCollisionFlag(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mFlags = character->mFlags & ~COLLISION_FLAG_ENABLED;
    }
    return 3;
}

s32 ScriptThread::ScriptEnableCharacterCollisionFlag(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mFlags = character->mFlags | COLLISION_FLAG_ENABLED;
    }
    return 3;
}

s32 ScriptThread::ScriptGetCharacterCollisionFlag(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        BOOL bit = (character->mFlags & COLLISION_FLAG_ENABLED) ? TRUE : FALSE;
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = bit;
    } else {
        mStackTop = mStackTop + 1;
        mStack[mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::ScriptDisableCharacterCollision(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mDisabled = TRUE;
    }
    return 3;
}

s32 ScriptThread::ScriptEnableCharacterCollision(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mDisabled = FALSE;
    }
    return 3;
}

s32 ScriptThread::ScriptWaitCharactersNear(s32) {
    s32 limit = mStack[mStackTop--];
    s32 otherIndex = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Character *other = FindCharacter(gCharacterMgr, otherIndex);
    if (character != NULL && other != NULL) {
        Vec3 position = *character->GetPosition();
        Vec3 otherPosition = *other->GetPosition();
        if (VEC_Distance(&position, &otherPosition) >> 9 <= limit) {
            return 3;
        } else {
            return 1;
        }
    } else {
        return 3;
    }
}

s32 ScriptThread::ScriptWaitCharactersApart(s32) {
    s32 limit = mStack[mStackTop--];
    s32 otherIndex = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Character *other = FindCharacter(gCharacterMgr, otherIndex);
    if (character != NULL && other != NULL) {
        Vec3 position = *character->GetPosition();
        Vec3 otherPosition = *other->GetPosition();
        if (VEC_Distance(&position, &otherPosition) >> 9 >= limit) {
            return 3;
        } else {
            return 1;
        }
    } else {
        return 3;
    }
}

s32 ScriptThread::ScriptPlaceCharacterAtRecord(s32) {
    s32 recordIndex = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Map *map = character->mAccessMap;
        if (map != NULL) {
            MapRecord *record = map->GetMapRecord(recordIndex);
            Vec3 position = GetMapRecordPosition(map, record);
            s32 heading = map->GetMapRecordHeading(record);
            character->SetPosition(&position);
            character->SetHeading(heading);
        }
    }
    return 3;
}

s32 ScriptThread::ScriptGetPlayerCharacterIndex(s32) {
    s32 index = FindOrAddCharacterHandle(gCharacterMgr, GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0));
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptFindNpcIndex(s32) {
    s32 index = FindNpc(gCharacterMgr, mStack[mStackTop--]);
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptFindPokemonIndex(s32) {
    s32 index = FindPokemonIndex(gCharacterMgr, mStack[mStackTop--]);
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptFindYakumonoIndex(s32) {
    s32 index = FindYakumono(gCharacterMgr, mStack[mStackTop--]);
    mStackTop = mStackTop + 1;
    mStack[mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptWalkPlayerToMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        SetWalkControl(gCharacterMgr, player, &position);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptWalkPlayerToMapPoint50(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        SetWalkControl(gCharacterMgr, player, &position);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptSetPlayerWait(s32) {
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        SetWaitControl(gCharacterMgr, player);
    }
    return 3;
}

s32 ScriptThread::ScriptTurnPlayerToDirection(s32) {
    s32 direction = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        CharacterMgr *mgr = gCharacterMgr;
        SetTurnControl(mgr, player, GetEighthTurnHeading(direction), RADIANS_FULL_TURN);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptTurnPlayerToNpc(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        SetTurnToCharacterControl(gCharacterMgr, player, npc, RADIANS_FULL_TURN);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::NopScriptCommand54(s32) {
    return 3;
}

s32 ScriptThread::ScriptKeepPlayerTurnedToNpc(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        SetKeepTurnedControl(gCharacterMgr, player, npc, RADIANS_FULL_TURN);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::NopScriptCommand56(s32) {
    return 3;
}

// While disabled, plain anim and heading changes do not show on the player's character.
s32 ScriptThread::ScriptEnablePlayerAnimUpdates(s32) {
    GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->SetAnimUpdatesEnabled(TRUE);
    return 3;
}

s32 ScriptThread::ScriptDisablePlayerAnimUpdates(s32) {
    GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->SetAnimUpdatesEnabled(FALSE);
    return 3;
}

s32 ScriptThread::ScriptSetPlayerDirection(s32) {
    s32 direction = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        player->SetHeading(GetEighthTurnHeading(direction));
    }
    return 3;
}

s32 ScriptThread::ScriptSetPlayerHeadingToNpc(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        Vec3 *source = player->GetPosition();
        Vec3 playerPosition;
        playerPosition.x = source->x;
        playerPosition.y = source->y;
        playerPosition.z = source->z;
        source = npc->GetPosition();
        Vec3 npcPosition;
        npcPosition.x = source->x;
        npcPosition.y = source->y;
        npcPosition.z = source->z;
        SubtractFromVec(&npcPosition, playerPosition);
        NormalizeVec(&npcPosition);
        player->SetHeading(FX_Atan2(-npcPosition.x, -npcPosition.z));
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::NopScriptCommand5B(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand5C(s32) {
    return 3;
}

s32 ScriptThread::ScriptWalkPlayerInDirection(s32) {
    s32 direction = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        s32 heading = GetEighthTurnHeading(direction);
        Vec3 forward;
        __clear(&forward, 12);
        s32 sine;
        sine = LookupSin(heading);
        forward.x = -sine;
        forward.z = -LookupCos(heading);
        Vec3 point = *player->GetPosition();
        point.x = point.x + MUL_FIXED12_ROUNDED(forward.x, 0x2000);
        point.z = point.z + MUL_FIXED12_ROUNDED(forward.z, 0x2000);
        SetWalkControl(gCharacterMgr, player, &point);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptWalkPlayerBack(s32) {
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        s32 heading = player->GetHeading() + RADIANS_HALF_TURN;
        Vec3 backward;
        __clear(&backward, 12);
        s32 sine;
        sine = LookupSin(heading);
        backward.x = -sine;
        backward.z = -LookupCos(heading);
        Vec3 point = *player->GetPosition();
        point.x = point.x + MUL_FIXED12_ROUNDED(backward.x, 0x2000);
        point.z = point.z + MUL_FIXED12_ROUNDED(backward.z, 0x2000);
        SetWalkControl(gCharacterMgr, player, &point);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::NopScriptCommand5F(s32) {
    return 3;
}

s32 ScriptThread::NopScriptCommand60(s32) {
    return 3;
}

// What ScriptGetPlayerIdOrPokemonLimit is asked for.
#define SCRIPT_GET_PLAYER_ID 1
#define SCRIPT_GET_POKEMON_MAX 2
s32 ScriptThread::ScriptGetPlayerIdOrPokemonLimit(s32) {
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    s32 valueKind = mStack[mStackTop--];
    if (player != NULL) {
        switch (valueKind) {
            case SCRIPT_GET_PLAYER_ID:
                mStack[++mStackTop] = player->GetCharacterId();
                break;
            case SCRIPT_GET_POKEMON_MAX: {
                s32 memberLimit = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mPokemonMax;
                mStack[++mStackTop] = memberLimit;
                break;
            }
            default:
                mStack[++mStackTop] = 0;
                break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptWaitPlayerControl(s32) {
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        if (player->IsControlDone() == FALSE) {
            return 1;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptRemoveNpcMember(s32) {
    s32 i;
    s32 count;
    s32 index;
    s32 npcId = mStack[mStackTop--];
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    i = 0;
    index = -1;
    for (; i < count; i++) {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_NPC && member->GetCharacterId() == npcId) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
            index = FindOrAddCharacterHandle(gCharacterMgr, member);
            break;
        }
    }
    mStack[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptSpawnPokemon(s32) {
    s32 pointId = mStack[mStackTop--];
    s32 pokemonId = mStack[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    s32 index = SpawnPokemonAtPoint(gCharacterMgr, pokemonId, &position);
    CharacterMgr *mgr = gCharacterMgr;
    SetWaitControl(mgr, FindCharacter(mgr, index));
    mStack[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptDeletePokemon(s32) {
    Character *pokemon = FindCharacter(gCharacterMgr, FindPokemonIndex(gCharacterMgr, mStack[mStackTop--]));
    if (pokemon != NULL) {
        delete pokemon;
    }
    return 3;
}

// Removes the first kind 4 member with the id, holds it in place and pushes its handle, else -1.
s32 ScriptThread::ScriptRemoveFollowerMember(s32) {
    s32 i;
    s32 index;
    s32 count;
    s32 pokemonId = mStack[mStackTop--];
    i = 0;
    index = -1;
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    for (; i < count; i++) {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER &&
            member->GetCharacterId() == pokemonId) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
            SetWaitControl(gCharacterMgr, member);
            index = FindOrAddCharacterHandle(gCharacterMgr, member);
            break;
        }
    }
    mStack[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptSetHelpDoneScript(s32) {
    s32 scriptId = mStack[mStackTop--];
    s32 index = FindYakumono(gCharacterMgr, mStack[mStackTop--]);
    if (index != -1) {
        Character *yakumono = FindCharacter(gCharacterMgr, index);
        if (yakumono != NULL) {
            yakumono->SetHelpDoneScriptId(scriptId);
        }
    }
    return 3;
}

s32 ScriptThread::ScriptHasYakumono(s32) {
    s32 index = FindYakumono(gCharacterMgr, mStack[mStackTop--]);
    BOOL found = FALSE;
    if (index != -1) {
        found = TRUE;
    }
    mStack[++mStackTop] = found;
    return 3;
}

s32 ScriptThread::ScriptSpawnYakumono(s32) {
    s32 pointId = mStack[mStackTop--];
    s32 yakumonoId = mStack[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    s32 index = SpawnYakumonoAtPoint(gCharacterMgr, yakumonoId, &position);
    CharacterMgr *mgr = gCharacterMgr;
    SetWaitControl(mgr, FindCharacter(mgr, index));
    mStack[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptFadeInMainScreen(s32) {
    gModeMgr->FadeInMainScreen(mStack[mStackTop--]);
    return 3;
}

s32 ScriptThread::ScriptFadeInMainScreenByParam(s32) {
    gModeMgr->FadeInMainScreen(GetScriptParam(mScriptMgr, mStack[mStackTop--]));
    return 3;
}

s32 ScriptThread::ScriptWaitMainScreenFade(s32) {
    return gModeMgr->IsMainScreenFadeDone() ? 3 : 1;
}

s32 ScriptThread::ScriptFadeMainScreenToBlack(s32) {
    gModeMgr->StartMainFadeToBlack(mStack[mStackTop--]);
    return 3;
}

s32 ScriptThread::ScriptFadeMainScreenToBlackByParam(s32) {
    gModeMgr->StartMainFadeToBlack(GetScriptParam(mScriptMgr, mStack[mStackTop--]));
    return 3;
}

s32 ScriptThread::ScriptFadeMainScreenToWhite(s32) {
    gModeMgr->StartMainScreenFadeToWhite(mStack[mStackTop--]);
    return 3;
}

s32 ScriptThread::ScriptFadeMainScreenToWhiteByParam(s32) {
    gModeMgr->StartMainScreenFadeToWhite(GetScriptParam(mScriptMgr, mStack[mStackTop--]));
    return 3;
}

s32 ScriptThread::ScriptRequestMapChange(s32) {
    s32 recordIndex = mStack[mStackTop--];
    s32 mapId = mStack[mStackTop--];
    gModeMgr->RequestIndexedMapChange(mPartyIndex, mapId, recordIndex, 0);
    return 3;
}

s32 ScriptThread::ScriptRequestMapChangeNoScript(s32) {
    s32 recordIndex = mStack[mStackTop--];
    s32 mapId = mStack[mStackTop--];
    gModeMgr->RequestIndexedMapChangeNoScript(mPartyIndex, mapId, recordIndex);
    return 3;
}

s32 ScriptThread::ScriptStartShakePattern(s32) {
    s32 patternId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Map *map = player->mAccessMap;
    if (map != NULL) {
        StartShakePattern(&map->mScreenShake, patternId);
    }
    return 3;
}

s32 ScriptThread::ScriptStopShakePattern(s32) {
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Map *map = player->mAccessMap;
    if (map != NULL) {
        StartShakePattern(&map->mScreenShake, 0);
    }
    return 3;
}

s32 ScriptThread::ScriptIsScreenShaking(s32) {
    s32 shaking = 0;
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], shaking);
    Map *map = player->mAccessMap;
    if (map != NULL) {
        ScreenShake *shake = &map->mScreenShake;
        if (shake->mRandomShakeEnabled != 0 || shake->mPatternId != 0) {
            shaking = 1;
        }
    }
    mStack[++mStackTop] = shaking;
    return 3;
}

s32 ScriptThread::ScriptForceCharacterSpawns(s32) {
    ForceMapSpawns(gMapMgr);
    return 3;
}

s32 ScriptThread::ScriptCameraFollowParty(s32) {
    s32 frameCount = mStack[mStackTop--];
    MapCamera *camera = gModeMgr->GetCamera(mPartyIndex);
    camera->FollowLocalParty(frameCount);
    return 3;
}

s32 ScriptThread::ScriptCameraFollowNpc(s32) {
    s32 frameCount = mStack[mStackTop--];
    s32 npcId = mStack[mStackTop--];
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    MapCamera *camera = gModeMgr->GetCamera(mPartyIndex);
    if (npc != NULL && camera != NULL) {
        camera->FollowCharacter(npc, frameCount);
    }
    return 3;
}

s32 ScriptThread::NopScriptCommand7C(s32) {
    return 3;
}

s32 ScriptThread::ScriptCameraToMapPoint(s32) {
    s32 frameCount = mStack[mStackTop--];
    Vec3 point = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
    Vec3 position = point;
    gModeMgr->GetCamera(mPartyIndex)->LookAtPoint(&position, frameCount);
    return 3;
}

s32 ScriptThread::ScriptCameraToPlayer(s32) {
    s32 frameCount = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        Vec3 position = *player->GetPosition();
        gModeMgr->GetCamera(mPartyIndex)->LookAtPoint(&position, frameCount);
    }
    return 3;
}

s32 ScriptThread::ScriptCameraToNpc(s32) {
    s32 frameCount = mStack[mStackTop--];
    s32 npcId = mStack[mStackTop--];
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (npc != NULL) {
        Vec3 position = *npc->GetPosition();
        gModeMgr->GetCamera(mPartyIndex)->LookAtPoint(&position, frameCount);
    }
    return 3;
}

s32 ScriptThread::NopScriptCommand80(s32) {
    return 3;
}

s32 ScriptThread::ScriptWaitCamera(s32) {
    MapCamera *camera = gModeMgr->GetCamera(mPartyIndex);
    if (camera->mBlendFrames != camera->mBlendFrameCount) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptStartSoundSeqById(s32) {
    gModeMgr->StartSoundSeqById(mStack[mStackTop--], 0);
    return 3;
}

s32 ScriptThread::ScriptSetBaseSoundSeq(s32) {
    gModeMgr->SetBaseSoundSeq(mStack[mStackTop--], 0);
    return 3;
}

s32 ScriptThread::ScriptStopCurrentSoundSeq(s32) {
    gModeMgr->StopCurrentSoundSeq(mStack[mStackTop--]);
    return 3;
}

s32 ScriptThread::ScriptSetMissionVariable(s32) {
    u32 value = mStack[mStackTop--];
    u32 variableId = mStack[mStackTop--];
    SetVariable(gMissionState, variableId, value);
    return 3;
}

s32 ScriptThread::ScriptGetMissionVariable(s32) {
    s32 value = GetVariable(gMissionState, mStack[mStackTop--]);
    mStack[++mStackTop] = value;
    return 3;
}

s32 ScriptThread::ScriptPlaceNpcsBelowPlayer(s32) {
    s32 firstId = mStack[mStackTop--];
    s32 secondId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *first = FindCharacter(mgr, FindNpc(mgr, firstId));
    CharacterMgr *secondMgr = gCharacterMgr;
    Character *second = FindCharacter(secondMgr, FindNpc(secondMgr, secondId));
    if (player != NULL && first != NULL && second != NULL) {
        Vec3 firstPoint = *player->GetPosition();
        Vec3 secondPoint = *player->GetPosition();
        firstPoint.x = firstPoint.x - 0x4000;
        firstPoint.z = firstPoint.z + 0x10000;
        secondPoint.x = secondPoint.x + 0x2000;
        secondPoint.z = secondPoint.z + 0x10000;
        first->SetPosition(&firstPoint);
        second->SetPosition(&secondPoint);
    }
    return 3;
}

s32 ScriptThread::ScriptWalkNpcsBelowPlayer(s32) {
    s32 firstId = mStack[mStackTop--];
    s32 secondId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *first = FindCharacter(mgr, FindNpc(mgr, firstId));
    CharacterMgr *secondMgr = gCharacterMgr;
    Character *second = FindCharacter(secondMgr, FindNpc(secondMgr, secondId));
    if (player != NULL && first != NULL && second != NULL) {
        Vec3 firstPoint = *player->GetPosition();
        Vec3 secondPoint = *player->GetPosition();
        firstPoint.x = firstPoint.x - 0x4000;
        firstPoint.z = firstPoint.z + 0x6000;
        secondPoint.x = secondPoint.x + 0x2000;
        secondPoint.z = secondPoint.z + 0x6000;
        firstPoint.y = 0;
        secondPoint.y = 0;
        SetWalkControl(gCharacterMgr, first, &firstPoint);
        SetWalkControl(gCharacterMgr, second, &secondPoint);
        first->mCharacterFlags = first->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
        second->mCharacterFlags = second->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptPlaceNpcBelowPlayer(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        Vec3 point = *player->GetPosition();
        point.z = point.z + 0x10000;
        npc->SetPosition(&point);
    }
    return 3;
}

s32 ScriptThread::ScriptWalkNpcBelowPlayer(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        Vec3 point = *player->GetPosition();
        point.z = point.z + 0x6000;
        point.y = 0;
        SetWalkControl(gCharacterMgr, npc, &point);
        npc->mCharacterFlags = npc->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptPlaceNpcAboveRightOfPlayer(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        Vec3 point = *player->GetPosition();
        point.x = point.x + 0x2000;
        point.z = point.z - 0x2000;
        npc->SetPosition(&point);
    }
    return 3;
}

s32 ScriptThread::ScriptPlaceNpcLeftOfPlayer(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        Vec3 point = *player->GetPosition();
        point.x = point.x - 0x10000;
        npc->SetPosition(&point);
    }
    return 3;
}

s32 ScriptThread::ScriptWalkNpcLeftOfPlayer(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, npcId));
    if (player != NULL && npc != NULL) {
        Vec3 point = *player->GetPosition();
        point.x = point.x - 0x6000;
        point.y = 0;
        SetWalkControl(gCharacterMgr, npc, &point);
        npc->mCharacterFlags = npc->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptRequestModeCheckSystem(s32) {
    RequestNextFactory(gModeMgr, gFactoryModeCheckSystem);
    return 3;
}

s32 ScriptThread::ScriptAddNpcMember(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *npc = FindCharacter(gCharacterMgr, FindNpc(gCharacterMgr, npcId));
    AddPlayerCharacter(&gGameData->mParties[mPartyIndex], npc, -1);
    return 3;
}

s32 ScriptThread::ScriptSpawnNpcMember(s32) {
    s32 npcId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Vec3 position = *player->GetPosition();
    Character *npc = FindCharacter(gCharacterMgr, SpawnNpc(gCharacterMgr, npcId, &position));
    npc->SetHeading(0);
    AddPlayerCharacter(&gGameData->mParties[mPartyIndex], npc, -1);
    return 3;
}

s32 ScriptThread::ScriptRemoveNpcMemberNoResult(s32) {
    s32 count;
    s32 npcId = mStack[mStackTop--];
    s32 i;
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    for (i = 0; i < count; i++) {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_NPC && npcId == member->GetCharacterId()) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptHasPokemonMember(s32) {
    s32 count;
    BOOL found;
    s32 i;
    s32 species = mStack[mStackTop--];
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    found = FALSE;
    for (i = 0; i < count; i++) {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER &&
            species == member->GetCharacterId()) {
            found = TRUE;
            break;
        }
    }
    mStack[++mStackTop] = found;
    return 3;
}

s32 ScriptThread::ScriptPlaceNpcAtMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    s32 stackIndex = mStackTop--;
    CharacterMgr *mgr = gCharacterMgr;
    Character *npc = FindCharacter(mgr, FindNpc(mgr, mStack[stackIndex]));
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    npc->SetPosition(&position);
    return 3;
}

s32 ScriptThread::ScriptPlacePlayerAtMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[0], 0);
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    player->SetPosition(&position);
    return 3;
}

s32 ScriptThread::ScriptHasNpcMember(s32) {
    s32 count;
    BOOL found;
    s32 i;
    s32 npcId = mStack[mStackTop--];
    count = gGameData->mParties[mPartyIndex].mMemberCount;
    found = FALSE;
    for (i = 0; i < count; i++) {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_NPC && npcId == member->GetCharacterId()) {
            found = TRUE;
            break;
        }
    }
    mStack[++mStackTop] = found;
    return 3;
}

s32 ScriptThread::ScriptPlayStreamSound(s32) {
    PlayStream(gStreamSound, mStack[mStackTop--], FALSE);
    return 3;
}

s32 ScriptThread::ScriptSetCharacterScript(s32) {
    s32 scriptId = mStack[mStackTop--];
    SetCharacterScript(gCharacterMgr, FindCharacter(gCharacterMgr, mStack[mStackTop--]), scriptId);
    return 3;
}

s32 ScriptThread::ScriptRemoveCharacterScript(s32) {
    RemoveCharacterScript(gCharacterMgr, FindCharacter(gCharacterMgr, mStack[mStackTop--]));
    return 3;
}

s32 ScriptThread::ScriptDeleteBetbeterMembers(s32) {
    s32 i = 0;
    do {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER &&
            member->GetCharacterId() == SPECIES_BETBETER) {
            RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
            delete member;
        } else {
            i++;
        }
    } while (i < (s32) gGameData->mParties[mPartyIndex].mMemberCount);
    return 3;
}

s32 ScriptThread::ScriptStartApproachAction(s32) {
    s32 yakumonoId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    CharacterMgr *mgr = gCharacterMgr;
    Character *yakumono = FindCharacter(mgr, FindYakumono(mgr, yakumonoId));
    if (character != NULL) {
        character->StartApproach(yakumono, 0);
        character->StartApproachAction();
    }
    return 3;
}

s32 ScriptThread::ScriptWaitApproachAction(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character->HasFinishedApproachAction() != FALSE) {
        return 3;
    }
    return 1;
}

s32 ScriptThread::ScriptWaitActionControl(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL && character->IsControlDone() == FALSE) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptWalkCharacterToMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        SetWalkControl(gCharacterMgr, character, &position);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptRunCharacterToMapPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        SetRunControl(gCharacterMgr, character, &position);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptKeepPlayerTurnedToCharacter(s32) {
    s32 characterId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Character *character = FindCharacter(gCharacterMgr, characterId);
    if (player != NULL && character != NULL) {
        SetKeepTurnedControl(gCharacterMgr, player, character, RADIANS_FULL_TURN);
        player->mCharacterFlags = player->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptSetDirectionUnchecked(s32) {
    s32 direction = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    character->SetHeading(GetEighthTurnHeading(direction));
    return 3;
}

s32 ScriptThread::ScriptStartShakePattern2(s32) {
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
    if (map != NULL) {
        StartShakePattern2(&map->mScreenShake);
    }
    return 3;
}

s32 ScriptThread::ScriptWaitScreenShake(s32) {
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
    if (map != NULL) {
        ScreenShake *shake = &map->mScreenShake;
        if (shake->mRandomShakeEnabled != 0 || shake->mPatternId != 0) {
            return 1;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptWalkCharacterToPlayer(s32) {
    s32 characterId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    Character *character = FindCharacter(gCharacterMgr, characterId);
    if (player != NULL && character != NULL) {
        Vec3 position = *player->GetPosition();
        SetWalkControl(gCharacterMgr, character, &position);
        character->mCharacterFlags = character->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptDropValue(s32) {
    mStackTop--;
    return 3;
}

s32 ScriptThread::ScriptIsPartyMember(s32) {
    s32 stackIndex = mStackTop--;
    BOOL found = FALSE;
    Character *character = FindCharacter(gCharacterMgr, mStack[stackIndex]);
    if (character != NULL) {
        s32 count = gGameData->mParties[mPartyIndex].mMemberCount;
        s32 i;
        for (i = 0; i < count; i++) {
            if (GetMemberCharacter(&gGameData->mParties[mPartyIndex], i) == character) {
                found = TRUE;
                break;
            }
        }
    }
    mStack[++mStackTop] = found;
    return 3;
}

s32 ScriptThread::ScriptRemovePartyMember(s32) {
    s32 count;
    s32 i;
    s32 characterId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, characterId);
    if (character != NULL) {
        count = gGameData->mParties[mPartyIndex].mMemberCount;
        for (i = 0; i < count; i++) {
            Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
            if (member == character) {
                RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                break;
            }
        }
    }
    mStack[++mStackTop] = characterId;
    return 3;
}

s32 ScriptThread::ScriptDeletePartyMember(s32) {
    s32 count;
    s32 i;
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        count = gGameData->mParties[mPartyIndex].mMemberCount;
        for (i = 0; i < count; i++) {
            Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
            if (member == character) {
                RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                break;
            }
        }
        delete character;
    }
    return 3;
}

s32 ScriptThread::ScriptSetCharacterHeadingToPoint(s32) {
    s32 pointId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 *positionPointer = character->GetPosition();
        Vec3 position;
        position.x = positionPointer->x;
        position.y = positionPointer->y;
        position.z = positionPointer->z;
        Vec3 direction;
        direction = GetMapPointPosition(gScriptMgr, pointId);
        SubtractFromVec(&direction, position);
        NormalizeVec(&direction);
        character->SetHeading(FX_Atan2(-direction.x, -direction.z));
    }
    return 3;
}

s32 ScriptThread::ScriptDeletePokemonMembers(s32) {
    s32 i;
    for (i = gGameData->mParties[mPartyIndex].mMemberCount - 1; i > 0; i--) {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
            s32 species = member->GetCharacterId();
            if (species != SPECIES_PLUSLE_PARTNER && species != SPECIES_MINUN_PARTNER) {
                RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                delete member;
            }
        }
    }
    return 3;
}

s32 ScriptThread::ScriptRequestCapture(s32) {
    s32 captureValue = mStack[mStackTop--];
    s32 requestValue = mStack[mStackTop--];
    s32 characterId = mStack[mStackTop--];
    Character *character = NULL;
    if (characterId != -1) {
        character = FindCharacter(gCharacterMgr, characterId);
    }
    if (character != NULL) {
        Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
        MapCamera *camera = gModeMgr->GetCamera(mPartyIndex);
        ModeMgr *modeMgr = gModeMgr;
        const Vec3 &lookAt = GetCameraLookAtInMap(camera, map);
        CaptureRequest request = modeMgr->MakeCaptureRequest(&lookAt, 0);
        request.mPartyIndex = mPartyIndex;
        request.mPokemonCount = 1;
        request.mPokemon.mEntries[0].mSpecies = character->GetCharacterId();
        request.mPokemon.mEntries[0].mHasCharacter = 1;
        SetCharacterHandle(&request.mPokemon.mEntries[0].mHandle, character);
        request.mPokemon.mEntries[0].mHeading = character->GetHeading();
        request.mPokemon.mEntries[0].mNotRemovable = (character->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) != 0;
        if (requestValue != 0) {
            request.mCaptureMapId = requestValue;
        }
        if (captureValue == -1) {
            captureValue = SOUND_SEQ_ID(GROUP_CAPTURE_BGM, SEQ_CAPTURE01);
        }
        request.mCaptureSeqId = captureValue;
        gModeMgr->RequestCapture(&request);
    }
    return 3;
}

// Starts a capture against one or two characters of the field, seen from where the camera looks.
s32 ScriptThread::ScriptRequestPairCapture(s32) {
    s32 captureValue = mStack[mStackTop--];
    s32 requestValue = mStack[mStackTop--];
    s32 secondId = mStack[mStackTop--];
    s32 firstId = mStack[mStackTop--];
    Character *first = NULL;
    Character *second;
    if (firstId != -1) {
        first = FindCharacter(gCharacterMgr, firstId);
    }
    second = NULL;
    if (secondId != -1) {
        second = FindCharacter(gCharacterMgr, secondId);
    }
    if (first == NULL) {
        if (second == NULL) {
            return 3;
        }
        first = second;
        second = NULL;
    }
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
    MapCamera *camera = gModeMgr->GetCamera(mPartyIndex);
    ModeMgr *modeMgr = gModeMgr;
    const Vec3 &lookAt = GetCameraLookAtInMap(camera, map);
    CaptureRequest request = modeMgr->MakeCaptureRequest(&lookAt, 0);
    request.mPartyIndex = mPartyIndex;
    request.mPokemonCount = 1;
    request.mPokemon.mEntries[0].mSpecies = first->GetCharacterId();
    request.mPokemon.mEntries[0].mHasCharacter = 1;
    SetCharacterHandle(&request.mPokemon.mEntries[0].mHandle, first);
    request.mPokemon.mEntries[0].mHeading = first->GetHeading();
    request.mPokemon.mEntries[0].mNotRemovable = (first->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) != 0;
    if (second != NULL) {
        request.mPokemonCount = 2;
        request.mPokemon.mEntries[1].mSpecies = second->GetCharacterId();
        request.mPokemon.mEntries[1].mHasCharacter = 1;
        SetCharacterHandle(&request.mPokemon.mEntries[1].mHandle, second);
        request.mPokemon.mEntries[1].mHeading = second->GetHeading();
        request.mPokemon.mEntries[1].mNotRemovable = (second->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) != 0;
    }
    if (requestValue != 0) {
        request.mCaptureMapId = requestValue;
    }
    if (captureValue == -1) {
        captureValue = SOUND_SEQ_ID(GROUP_CAPTURE_BGM, SEQ_CAPTURE01);
    }
    request.mCaptureSeqId = captureValue;
    gModeMgr->RequestCapture(&request);
    return 3;
}

s32 ScriptThread::ScriptFindNearbyYakumono(s32) {
    s32 maxDistance = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    s32 yakumonoId = mStack[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    mStack[++mStackTop] = FindNearbyYakumono(gCharacterMgr, yakumonoId, &position, maxDistance);
    return 3;
}

s32 ScriptThread::ScriptGetPlayerMapId(s32) {
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    s32 mapId = player->mAccessMap->mMapId;
    mStack[++mStackTop] = mapId;
    return 3;
}

s32 ScriptThread::ScriptShowMapWeatherKiri3(s32) {
    s32 frames = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    SetMapWeatherKiri3(&player->mAccessMap->mWeather, TRUE, frames);
    return 3;
}

s32 ScriptThread::ScriptHideMapWeatherKiri3(s32) {
    s32 frames = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    SetMapWeatherKiri3(&player->mAccessMap->mWeather, FALSE, frames);
    return 3;
}

s32 ScriptThread::ScriptSetHelpDoneScriptByIndex(s32) {
    s32 scriptId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
        character->SetHelpDoneScriptId(scriptId);
    }
    return 3;
}

s32 ScriptThread::ScriptGetCharacterKind(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    mStack[++mStackTop] = character != NULL ? character->GetCharacterKind() : 0;
    return 3;
}

s32 ScriptThread::ScriptSpawnPokemonMember(s32) {
    PokemonSpawnParams spawnData;
    s32 species = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    spawnData.mSpecies = species;
    spawnData.mPokemonFlags = 0;
    spawnData.mPosition.mVec = *player->GetPosition();
    spawnData.mSpawnMapId = 0;
    spawnData.mSpawnId = -1;
    spawnData.mSourcePokemon = 0;
    spawnData.mKind = POKEMON_KIND_FOLLOWER;
    spawnData.mPartyIndex = mPartyIndex;
    spawnData.mUnk_2a = 0;
    Character *pokemon = SpawnPartyCharacter(&gGameData->mParties[mPartyIndex],
                                             InsertPokemonMember(&gGameData->mParties[mPartyIndex], &spawnData, 0, -1),
                                             player->mAccessMap);
    SetWaitControl(gCharacterMgr, pokemon);
    mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, pokemon);
    return 3;
}

s32 ScriptThread::ScriptSpawnNpc(s32) {
    s32 pointId = mStack[mStackTop--];
    s32 npcId = mStack[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    s32 index = SpawnNpc(gCharacterMgr, npcId, &position);
    CharacterMgr *mgr = gCharacterMgr;
    SetWaitControl(mgr, FindCharacter(mgr, index));
    mStack[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptCountPokemonMembers(s32) {
    s32 species = mStack[mStackTop--];
    s32 count = gGameData->mParties[mPartyIndex].mMemberCount;
    s32 matches = 0;
    s32 i;
    for (i = 0; i < count; i++) {
        Character *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
        if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER &&
            species == member->GetCharacterId()) {
            matches++;
        }
    }
    mStack[++mStackTop] = matches;
    return 3;
}

s32 ScriptThread::ScriptSetCharacterTalkScript(s32) {
    s32 scriptId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mTalkScriptId = scriptId;
    }
    return 3;
}

s32 ScriptThread::ScriptSpawnEffect(s32) {
    s32 duration = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    s32 effectId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        Map *map = player->mAccessMap;
        if (map != NULL) {
            Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
            EffectHandle effect;
            SetEffectHandle(&effect,
                            SpawnEffect(&map->mEffectMgr, effectId, NULL, &position, NULL, NULL, duration, 0, 0, 6));
        }
    }
    return 3;
}

s32 ScriptThread::ScriptSpawnAnimLoopEffect(s32) {
    s32 loops = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    s32 effectId = mStack[mStackTop--];
    Character *player = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
    if (player != NULL) {
        Map *map = player->mAccessMap;
        if (map != NULL) {
            Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
            EffectHandle effect;
            SetEffectHandle(&effect, SpawnEffect(&map->mEffectMgr, effectId, NULL, &position, NULL, NULL, loops, 0, 0,
                                                 EFFECT_END_ANIM_LOOPS));
        }
    }
    return 3;
}

s32 ScriptThread::ScriptClearCharacterTalkScript(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mTalkScriptId = 0;
    }
    return 3;
}

s32 ScriptThread::ScriptClearHelpDoneScriptByIndex(s32) {
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
        character->SetHelpDoneScriptId(0);
    }
    return 3;
}

s32 ScriptThread::ScriptClearHelpDoneScript(s32) {
    s32 index = FindYakumono(gCharacterMgr, mStack[mStackTop--]);
    if (index != -1) {
        Character *yakumono = FindCharacter(gCharacterMgr, index);
        if (yakumono != NULL) {
            yakumono->SetHelpDoneScriptId(0);
        }
    }
    return 3;
}

s32 ScriptThread::NopScriptCommandBB(s32) {
    return 3;
}

s32 ScriptThread::ScriptTurnToEachOther(s32) {
    s32 secondId = mStack[mStackTop--];
    Character *first = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Character *second = FindCharacter(gCharacterMgr, secondId);
    if (first != NULL && second != NULL) {
        SetTurnToCharacterControl(gCharacterMgr, first, second, RADIANS_FULL_TURN);
        SetTurnToCharacterControl(gCharacterMgr, second, first, RADIANS_FULL_TURN);
        first->mCharacterFlags = first->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
        second->mCharacterFlags = second->mCharacterFlags | CHARACTER_FLAG_ALWAYS_UPDATE;
    }
    return 3;
}

s32 ScriptThread::ScriptWaitBothCharacterControls(s32) {
    s32 secondId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL && character->IsControlDone() == FALSE) {
        return 1;
    }
    character = FindCharacter(gCharacterMgr, secondId);
    if (character != NULL && character->IsControlDone() == FALSE) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptResetCameraToPlayer(s32) {
    s32 frames = mStack[mStackTop--];
    gModeMgr->ResetCameraToPlayer(mPartyIndex, frames);
    return 3;
}

s32 ScriptThread::ScriptCameraToCharacter(s32) {
    s32 isFollowing = mStack[mStackTop--];
    s32 frames = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        MapCamera *camera = gModeMgr->GetCamera(mPartyIndex);
        if (isFollowing != 0) {
            camera->FollowCharacter(character, frames);
        } else {
            Vec3 position = *character->GetPosition();
            camera->LookAtPoint(&position, frames);
        }
    }
    return 3;
}

// The player values the script commands read and set, by selector.
#define SCRIPT_PLAYER_VALUE_HP 1
#define SCRIPT_PLAYER_VALUE_HP_MAX 2
#define SCRIPT_PLAYER_VALUE_HP_LOST 3
#define SCRIPT_PLAYER_VALUE_REVIVES 4
#define SCRIPT_PLAYER_VALUE_REVIVES_MAX 5
#define SCRIPT_PLAYER_VALUE_REVIVES_USED 6
// What a position is read from, by selector
#define SCRIPT_POSITION_CHARACTER 1
#define SCRIPT_POSITION_MAP_POINT 3
// The coordinate a script reads, by selector
#define SCRIPT_COORDINATE_X 100
#define SCRIPT_COORDINATE_Z 101
#define SCRIPT_COORDINATE_Y 102

s32 ScriptThread::ScriptGetParam(s32) {
    s32 paramIndex = mStack[mStackTop--];
    mStack[++mStackTop] = GetScriptParam(mScriptMgr, paramIndex);
    return 3;
}

s32 ScriptThread::ScriptFreezeWithLimitsRestored(s32) {
    gModeMgr->SetAllPriorityLimitsRaised(FALSE);
    gModeMgr->SetFreezeFlag4(TRUE);
    return 3;
}

s32 ScriptThread::ScriptUnfreezeWithLimitsRaised(s32) {
    gModeMgr->SetFreezeFlag4(FALSE);
    gModeMgr->SetAllPriorityLimitsRaised(TRUE);
    gModeMgr->SetHpGaugeShowNowRequested(0);
    SetPartyMembersFlag(mPartyIndex, TRUE);
    return 3;
}

s32 ScriptThread::ScriptPushMapPoint(s32) {
    s32 cellY = mStack[mStackTop--];
    s32 cellX = mStack[mStackTop--];
    mStack[++mStackTop] =
        PushMapPoint(gScriptMgr, cellX, cellY,
                     GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap->mMapId, mStack[74]);
    return 3;
}

s32 ScriptThread::ScriptPushOffsetMapPoint(s32) {
    s32 offsetY = mStack[mStackTop--];
    s32 offsetX = mStack[mStackTop--];
    Vec3 base = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
    mStack[++mStackTop] = PushMapPointAtPosition(
        gScriptMgr, base, offsetX, offsetY,
        GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap->mMapId, mStack[74]);
    return 3;
}

s32 ScriptThread::ScriptPushCharacterOffsetPoint(s32) {
    s32 offsetY = mStack[mStackTop--];
    s32 offsetX = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        Vec3 position = *character->GetPosition();
        if (character->mAccessMap != NULL) {
            mStack[++mStackTop] = PushMapPointAtPosition(gScriptMgr, position, offsetX, offsetY,
                                                         character->mAccessMap->mMapId, mStack[74]);
        } else {
            mStack[++mStackTop] = 0;
        }
    } else {
        mStack[++mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::ScriptGetMapPointX(s32) {
    Vec3 point = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
    Vec3 origin = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap->mOrigin;
    mStack[++mStackTop] = (point.x - origin.x) >> 9;
    return 3;
}

s32 ScriptThread::ScriptGetMapPointY(s32) {
    Vec3 point = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
    Vec3 origin = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap->mOrigin;
    mStack[++mStackTop] = (point.y - origin.y) >> 9;
    return 3;
}

s32 ScriptThread::ScriptResetTrail(s32) {
    ResetTrail(&gGameData->mParties[mPartyIndex]);
    return 3;
}

// The selector picks HP, revives, their maximum or the amount used up; unknown ones push 0.
s32 ScriptThread::ScriptGetPlayerHpOrRevives(s32) {
    s32 selector = mStack[mStackTop--];
    s32 value = 0;
    switch (selector) {
        case 0:
            break;
        case SCRIPT_PLAYER_VALUE_HP:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mHp;
            break;
        case SCRIPT_PLAYER_VALUE_HP_MAX:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mHpMax;
            break;
        case SCRIPT_PLAYER_VALUE_HP_LOST: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            value = record->mHpMax - record->mHp;
            break;
        }
        case SCRIPT_PLAYER_VALUE_REVIVES:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mReviveCount;
            break;
        case SCRIPT_PLAYER_VALUE_REVIVES_MAX:
            value = (gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex])->mReviveMax;
            break;
        case SCRIPT_PLAYER_VALUE_REVIVES_USED: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            value = record->mReviveMax - record->mReviveCount;
            break;
        }
    }
    mStack[++mStackTop] = value;
    return 3;
}

// Only HP and revives can be set; -1 sets them to the maximum.
s32 ScriptThread::ScriptSetPlayerHpOrRevives(s32) {
    s32 selector = mStack[mStackTop--];
    s32 value = mStack[mStackTop--];
    switch (selector) {
        case 0:
        case SCRIPT_PLAYER_VALUE_HP_MAX:
        case SCRIPT_PLAYER_VALUE_HP_LOST:
        case SCRIPT_PLAYER_VALUE_REVIVES_MAX:
            break;
        case SCRIPT_PLAYER_VALUE_HP: {
            if (value == -1) {
                GameData *game = gGameData;
                PlayerRecord *record = game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex];
                SetHp(record, record->mHpMax);
            } else {
                GameData *game = gGameData;
                SetHp(game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex], value);
            }
            GameData *game = gGameData;
            SetMenuHpGaugeHp(gMenuMgr, (game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex])->mHp);
            game = gGameData;
            SetMenuHpGaugeHpMax(gMenuMgr, (game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex])->mHpMax);
            break;
        }
        case SCRIPT_PLAYER_VALUE_REVIVES: {
            if (value == -1) {
                GameData *game = gGameData;
                PlayerRecord *record = game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex];
                SetReviveCount(record, record->mReviveMax);
            } else {
                GameData *game = gGameData;
                SetReviveCount(game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex], value);
            }
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptGetCharacterIdOrIndex(s32) {
    s32 value = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, value);
    if (character != NULL) {
        if (value < 0x5000) {
            s32 spawnCharacterId = character->mSpawnCharacterId;
            mStack[++mStackTop] = spawnCharacterId;
        } else {
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
        }
    } else {
        mStack[++mStackTop] = 0;
    }
    return 3;
}

s32 ScriptThread::ScriptSetCharacterId(s32) {
    s32 spawnCharacterId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    if (character != NULL) {
        character->mSpawnCharacterId = spawnCharacterId;
    }
    return 3;
}

s32 ScriptThread::ScriptRandomBelow(s32) {
    s32 limit = mStack[mStackTop--];
    mStack[++mStackTop] = RandomBelow(&gMapMgr->mRandom, limit);
    return 3;
}

s32 ScriptThread::ScriptSpawnPokemonWithId(s32) {
    s64 spawnCharacterId = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    s32 species = mStack[mStackTop--];
    Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
    s32 index = SpawnPokemonAtPoint(gCharacterMgr, species, &position);
    Character *character = FindCharacter(gCharacterMgr, index);
    if (character != NULL) {
        character->mSpawnCharacterId = spawnCharacterId;
        SetWaitControl(gCharacterMgr, character);
    }
    mStack[++mStackTop] = index;
    return 3;
}

s32 ScriptThread::ScriptGetPartnerSpecies(s32) {
    GameData *game = gGameData;
    mStack[++mStackTop] = GetPartnerSpecies(game->mPlayerRecords + game->mPlayerRecordIndices[mPartyIndex]);
    return 3;
}

s32 ScriptThread::ScriptGetOwnerIndex(s32) {
    Character *owner = mOwner.GetCharacter();
    if (owner != NULL) {
        Character *ownerAgain = mOwner.GetCharacter();
        mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, ownerAgain);
    } else {
        mStack[++mStackTop] = -1;
    }
    return 3;
}

s32 ScriptThread::ScriptFindCharacterIndex(s32) {
    s32 value = mStack[mStackTop--];
    Character *character = value < 0x5000 ? 0 : FindCharacter(gCharacterMgr, value);
    if (character != NULL) {
        mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
    } else {
        mStack[++mStackTop] = -1;
    }
    return 3;
}

// Pushes one coordinate of a character or a map point, in the units scripts use; zero if there is none.
s32 ScriptThread::ScriptGetCoordinate(s32) {
    s32 coordinate = mStack[mStackTop--];
    s32 targetId = mStack[mStackTop--];
    s32 source = mStack[mStackTop--];
    s32 x;
    s32 y;
    s32 z;
    switch (source) {
        case SCRIPT_POSITION_CHARACTER: {
            Character *character = FindCharacter(gCharacterMgr, targetId);
            if (character != NULL) {
                Vec3 *position = character->GetPosition();
                x = position->x;
                y = position->y;
                z = position->z;
            } else {
                mStack[++mStackTop] = 0;
                return 3;
            }
            break;
        }
        case SCRIPT_POSITION_MAP_POINT: {
            Vec3 point;
            point = GetMapPointPosition(gScriptMgr, targetId);
            x = point.x;
            y = point.y;
            z = point.z;
            break;
        }
        default:
            ++mStackTop;
            mStack[mStackTop] = 0;
            return 3;
    }
    if (coordinate == SCRIPT_COORDINATE_X) {
        mStack[++mStackTop] = x >> 9;
    } else if (coordinate == SCRIPT_COORDINATE_Z) {
        mStack[++mStackTop] = z >> 9;
    } else if (coordinate == SCRIPT_COORDINATE_Y) {
        mStack[++mStackTop] = y >> 9;
    } else {
        mStack[++mStackTop] = 0;
    }
    return 3;
}

// Script commands on a character given by handle: flags, party, movement and reactions.
s32 ScriptThread::ScriptProcessTargetCharacter(s32) {
    s32 operand;
    PokemonSpawnParams spawnData;
    Vec3 fromPosition;
    Vec3 toPosition;
    Vec3 position;
    Vec3 pointCopy;
    Vec3 pointPosition;
    s32 subCommand = mStack[mStackTop--];
    operand = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, operand);
    // A handle that no longer leads to a character answers zero.
    if (character == NULL) {
        mStack[++mStackTop] = 0;
        return 3;
    }
    Yakumono *yakumono = (Yakumono *) character;
    switch (subCommand) {
        case 1:
            if (mStack[mStackTop--] != 0) {
                character->mCharacterFlags |= 0x00080000;
            } else {
                character->mCharacterFlags &= 0xfff7ffff;
            }
            mStack[++mStackTop] = 0;
            break;
        case 2:
            mStack[++mStackTop] = (character->mCharacterFlags & 0x00080000) == 0 ? 1 : 0;
            break;
        case SCRIPT_TARGET_EXISTS:
            if (character != NULL) {
                mStack[++mStackTop] = 1;
                break;
            }
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_ENABLE_LEADER_ANIM:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->SetAnimUpdatesEnabled(TRUE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_DISABLE_LEADER_ANIM:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->SetAnimUpdatesEnabled(FALSE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_ENABLE_ANIM:
            character->SetAnimUpdatesEnabled(TRUE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_DISABLE_ANIM:
            character->SetAnimUpdatesEnabled(FALSE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_RESUME_ANIM:
            SetCharacterAnimPaused(character, FALSE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_PAUSE_ANIM:
            SetCharacterAnimPaused(character, TRUE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_SET_ALWAYS_ON_SCREEN:
            character->mCharacterFlags |= CHARACTER_FLAG_ALWAYS_ON_SCREEN;
            mStack[++mStackTop] = 0;
            break;
        // Join the party; a character of one kind is rebuilt as a party member first.
        case SCRIPT_TARGET_JOIN_PARTY:
            if (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON) {
                Player *leader = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
                spawnData.mSpecies = character->GetCharacterId();
                spawnData.mPokemonFlags = 0;
                spawnData.mPosition.mVec = *character->GetPosition();
                spawnData.mSpawnMapId = character->GetSpawnMapId();
                spawnData.mSpawnId = character->GetSpawnId();
                spawnData.mSourcePokemon = 0;
                spawnData.mKind = POKEMON_KIND_FOLLOWER;
                spawnData.mPartyIndex = mPartyIndex;
                spawnData.mUnk_2a = 0;
                s32 spawnCharacterId = character->mSpawnCharacterId;
                delete character;
                character = SpawnPartyCharacter(
                    &gGameData->mParties[mPartyIndex],
                    InsertPokemonMember(&gGameData->mParties[mPartyIndex], &spawnData, spawnCharacterId, -1),
                    leader->mAccessMap);
                SetWaitControl(gCharacterMgr, character);
                mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
                break;
            }
            AddPlayerCharacter(&gGameData->mParties[mPartyIndex], character, -1);
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
            break;
        case SCRIPT_TARGET_GET_PLAYER_KIND:
            mStack[++mStackTop] = character->GetPlayerKind();
            break;
        case SCRIPT_TARGET_DISABLE_MAP_TINT:
            character->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT0_DISABLED;
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_ENABLE_MAP_TINT:
            character->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT0_DISABLED;
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_SET_REMOVABLE:
            SetCharacterRemovable(&gGameData->mParties[mPartyIndex], character, TRUE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_CLEAR_REMOVABLE:
            SetCharacterRemovable(&gGameData->mParties[mPartyIndex], character, FALSE);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_GET_DISTANCE: {
            Character *other = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL && other != NULL) {
                fromPosition = *character->GetPosition();
                toPosition = *other->GetPosition();
                // Distance between two characters in map pixels.
                s32 distance = VEC_Distance(&fromPosition, &toPosition) >> 9;
                mStack[++mStackTop] = distance;
                break;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_TARGET_SET_SHOWN_ON_MAP:
            if (mStack[mStackTop--] != 0) {
                character->mCharacterFlags &= ~CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
            } else {
                character->mCharacterFlags |= CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
            }
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_IS_SHOWN_ON_MAP:
            mStack[++mStackTop] = IsCharacterShownOnMap(character);
            break;
        case SCRIPT_TARGET_SET_MAP_ICON7:
            if (mStack[mStackTop--] != 0) {
                character->mCharacterFlags |= CHARACTER_FLAG_MAP_ICON7;
            } else {
                character->mCharacterFlags &= ~CHARACTER_FLAG_MAP_ICON7;
            }
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_HAS_MAP_ICON7:
            mStack[++mStackTop] = (character->mCharacterFlags & CHARACTER_FLAG_MAP_ICON7) != 0 ? 1 : 0;
            break;
        case SCRIPT_TARGET_START_FIRST_REACTION:
            StartYakumonoReactionByIndex(yakumono, 0, -1);
            RemoveActionControl(gCharacterMgr, character);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_START_REACTION:
            StartYakumonoReactionByIndex(yakumono, mStack[mStackTop--], -1);
            RemoveActionControl(gCharacterMgr, character);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_SET_HEIGHT:
            position = *character->GetPosition();
            position.y = mStack[mStackTop--] << 9;
            character->SetPosition(&position);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_FORCE_LEAVE:
            RemoveActionControl(gCharacterMgr, character);
            if (character->IsHiddenOutOfPlay() != FALSE) {
                character->LeaveOutOfPlayState();
            }
            character->StartForcedLeave();
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_FORCE_LEAVE_EFFECT:
            RemoveActionControl(gCharacterMgr, character);
            if (character->IsHiddenOutOfPlay() != FALSE) {
                character->LeaveOutOfPlayState();
            }
            character->StartForcedLeaveWithEffect();
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_WAIT_FORCE_LEAVE:
            if (character->HasFinishedForcedLeave() == FALSE) {
                return 1;
            }
            mStack[++mStackTop] = 1;
            break;
        // Drop every follower of this species except the leader; two species are never dropped.
        case SCRIPT_TARGET_REMOVE_FOLLOWERS: {
            s32 removedCount = 0;
            s32 i = gGameData->mParties[mPartyIndex].mMemberCount - 1;
            for (; i > 0; i--) {
                Player *member = GetMemberCharacter(&gGameData->mParties[mPartyIndex], i);
                if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                    s32 species = member->GetCharacterId();
                    if (species != SPECIES_PLUSLE_PARTNER && species != SPECIES_MINUN_PARTNER && species == operand) {
                        RemoveMemberCharacter(&gGameData->mParties[mPartyIndex], member);
                        removedCount++;
                        delete member;
                    }
                }
            }
            mStack[++mStackTop] = removedCount;
            break;
        }
        case SCRIPT_TARGET_WAIT_MOVE_TO_POINT:
            if (character->IsMovingToPoint() == TRUE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_START_YAKUMONO_ANIM:
            StartYakumonoAnim(yakumono, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_WAIT_ANIM_UNFINISHED:
            if (IsYakumonoAnimFinished(yakumono) == TRUE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        // Send the character toward a map point at the given speed.
        case SCRIPT_TARGET_RUN_TO_MAP_POINT:
            pointPosition = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
            pointCopy = pointPosition;
            CopyVec(&position, &pointCopy);
            SetRunSpeedControl(gCharacterMgr, character, &position, mStack[mStackTop--] << 16);
            character->mCharacterFlags |= CHARACTER_FLAG_ALWAYS_UPDATE;
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_SET_MESSAGES_DISABLED:
            gModeMgr->SetMessagesDisabled(mStack[mStackTop--] != 0);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_TARGET_SET_AUTO_REACT_OFF:
            yakumono->mAutoReactTimerDisabled = mStack[mStackTop--] != 0 ? TRUE : FALSE;
            mStack[++mStackTop] = 0;
            break;
    }
    return 3;
}

s32 ScriptThread::ScriptStartCharacterApproach(s32) {
    s32 secondId = mStack[mStackTop--];
    Character *first = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Character *second = FindCharacter(gCharacterMgr, secondId);
    if (first != NULL && second != NULL) {
        first->StartApproach(second, 0);
        first->StartApproachAction();
    }
    return 3;
}

// Shows one of two messages for a character and waits until the window is done.
s32 ScriptThread::ScriptShowCharacterMessage(BOOL isWaiting) {
    s32 useAltText = mStack[mStackTop--];
    s32 textId = mStack[mStackTop--];
    s32 altTextId = mStack[mStackTop--];
    s32 speakerId = mStack[mStackTop--];
    if (isWaiting == 0) {
        Character *speaker = FindCharacter(gCharacterMgr, speakerId);
        if (speaker != NULL) {
            speaker->mCharacterFlags &= ~CHARACTER_FLAGS_OUTLINES;
            speaker->mCharacterFlags |= CHARACTER_FLAG_GREEN_OUTLINE;
            MessageWindow *oldWindow = mMessageWindow;
            if (oldWindow != NULL) {
                delete oldWindow;
            }
            if (useAltText != 0) {
                mMessageWindow = ShowCharacterMessage(1, speakerId, altTextId);
            } else {
                mMessageWindow = ShowCharacterMessage(1, speakerId, textId);
            }
            if ((mMessageWidth | mMessageLines) != 0) {
                mMessageWindow->SetSize(mMessageLines, mMessageWidth);
                mMessageWidth = 0;
                mMessageLines = 0;
            }
            if (mMessagePosition == 0) {
                MessageWindow *window = mMessageWindow;
                window->mCol = 2;
                window->mRow = 1;
            }
        }
        return 1;
    }
    u8 windowBits = mMessageWindow->mWindowFlags;
    if ((windowBits & MESSAGE_WINDOW_HIDDEN) <= 0 && (windowBits & MESSAGE_WINDOW_STOPPED) <= 0) {
        return 1;
    }
    return 3;
}

s32 ScriptThread::ScriptExecIdleAndDelayedScript(s32) {
    s32 operation = mStack[mStackTop--];
    switch (operation) {
        case SCRIPT_IDLE_OP_SET_IDLE: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            bool cancelsOnMove = x != 0;
            gModeMgr->SetIdleScript(mPartyIndex, mStack[mStackTop--], y, cancelsOnMove);
            mStack[++mStackTop] = 0;
            break;
        }

        case SCRIPT_IDLE_OP_HAS_IDLE: {
            s32 hasIdleScript = gModeMgr->GetIdleScript(mPartyIndex) != 0 ? 1 : 0;
            mStack[++mStackTop] = hasIdleScript;
            break;
        }

        case SCRIPT_IDLE_OP_SET_DELAYED: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            gModeMgr->SetDelayedScript(mPartyIndex, y, x);
            mStack[++mStackTop] = 0;
            break;
        }

        case SCRIPT_IDLE_OP_HAS_DELAYED: {
            s32 hasDelayedScript = gModeMgr->GetDelayedScript(mPartyIndex) != 0 ? 1 : 0;
            mStack[++mStackTop] = hasDelayedScript;
            break;
        }
    }

    return 3;
}

// Pushes one figure from the last capture: a count, a time or how often one Pokemon turns up.
s32 ScriptThread::ScriptGetCaptureResult(s32) {
    s32 operation = mStack[mStackTop--];
    CaptureResults *record = gModeMgr->GetCaptureResult(0);
    s32 result = 0;
    switch (operation) {
        case CAPTURE_RESULT_POKEMON_COUNT:
            result = record->mResultPokemonCount;
            break;
        case CAPTURE_RESULT_TIME_LIMIT:
            result = record->mTimeLimit;
            break;
        case CAPTURE_RESULT_TIME_REMAINING:
            result = record->mTimeRemaining;
            break;
        case CAPTURE_RESULT_SPECIES_APPEARED: {
            s32 x = mStack[mStackTop--];
            s32 i = 0;
            s32 resultCount = record->mResultPokemonCount;
            for (; i < resultCount; i++) {
                if (x == record->mResults[i].mPokemonId) {
                    result++;
                }
            }
            break;
        }
        case CAPTURE_RESULT_CAPTURED_COUNT: {
            s32 resultCount;
            s32 i = 0;
            resultCount = record->mResultPokemonCount;
            for (; i < resultCount; i++) {
                if (record->mResults[i].mCaptured != 0) {
                    result++;
                }
            }
            break;
        }
        case CAPTURE_RESULT_SPECIES_CAPTURED: {
            s32 resultCount;
            s32 x = mStack[mStackTop--];
            s32 i = 0;
            resultCount = record->mResultPokemonCount;
            for (; i < resultCount; i++) {
                if (record->mResults[i].mCaptured != 0) {
                    if (x == record->mResults[i].mPokemonId) {
                        result++;
                    }
                }
            }
            break;
        }
        case CAPTURE_RESULT_MAX_AT_ONCE:
            result = record->mMaxCapturedAtOnce;
            break;
    }
    mStack[++mStackTop] = result;
    return 3;
}

// Prepares a capture one setting at a time and starts it; the first value says which step this is.
s32 ScriptThread::ScriptExecCapture(s32) {
    s32 operation = mStack[mStackTop--];
    switch (operation) {
        case SCRIPT_CAPTURE_ADD_POKEMON: {
            s32 result = AddPokemonEntryOrReset(gScriptMgr, mStack[mStackTop--]);
            mStack[++mStackTop] = result;
            break;
        }
        case SCRIPT_CAPTURE_START: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            RequestListedCapture(gScriptMgr, mPartyIndex, y, x);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_CAPTURE_ADD_FLAGS:
            gScriptMgr->mCaptureFlags |= mStack[mStackTop--];
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        case SCRIPT_CAPTURE_ADD_SPECIES: {
            s32 result = AddSpeciesEntry(gScriptMgr, mStack[mStackTop--]);
            mStack[++mStackTop] = result;
            break;
        }
        case SCRIPT_CAPTURE_ENCOUNT_TEXT: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mEncountTextId = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
        case SCRIPT_CAPTURE_ENCOUNT_SPECIES: {
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                gScriptMgr->mEncountSpeciesNo = character->GetNameNo();
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_CAPTURE_SEQ_ID: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mCaptureSeqId = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
        case SCRIPT_CAPTURE_ENCOUNT_KIND: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mEncountKind = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
        case SCRIPT_CAPTURE_BLOCK_SCRIPT: {
            s32 x = mStack[mStackTop--];
            gModeMgr->SetCaptureBlockScript(mPartyIndex, x);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_CAPTURE_CLEAR_MESSAGE: {
            s32 x = mStack[mStackTop--];
            gScriptMgr->mClearMessageId = x;
            ++mStackTop;
            mStack[mStackTop] = 0;
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptSetMessagePosition(s32) {
    mMessagePosition = mStack[mStackTop--];
    return 3;
}

// Sets or takes away the help, talk or behaviour script of a character.
s32 ScriptThread::ScriptExecCharacterScript(s32) {
    s32 operation = mStack[mStackTop--];
    s32 value = mStack[mStackTop--];
    s32 lookupId = mStack[mStackTop--];
    switch (operation) {
        case SCRIPT_CHARACTER_OP_YAKUMONO_HELP: {
            s32 x = FindYakumono(gCharacterMgr, lookupId);
            if (x != -1) {
                Character *character = FindCharacter(gCharacterMgr, x);
                if (character != NULL) {
                    character->SetHelpDoneScriptId(value);
                }
            }
            break;
        }
        case SCRIPT_CHARACTER_OP_HELP_DONE: {
            Character *character = FindCharacter(gCharacterMgr, lookupId);
            if (character != NULL) {
                if (character->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
                    character->SetHelpDoneScriptId(value);
                }
            }
            break;
        }
        case SCRIPT_CHARACTER_OP_TALK: {
            Character *character = FindCharacter(gCharacterMgr, lookupId);
            if (character != NULL) {
                character->mTalkScriptId = value;
            }
            break;
        }
        case SCRIPT_CHARACTER_OP_REMOVE: {
            Character *character = FindCharacter(gCharacterMgr, lookupId);
            if (character != NULL) {
                RemoveCharacterScript(gCharacterMgr, character);
            }
            break;
        }
        case SCRIPT_CHARACTER_OP_WAIT: {
            Character *character = FindCharacter(gCharacterMgr, lookupId);
            if (character != NULL) {
                SetCharacterScript(gCharacterMgr, character, CHARACTER_SCRIPT_WAIT);
            }
            break;
        }
        case SCRIPT_CHARACTER_OP_SET: {
            Character *character = FindCharacter(gCharacterMgr, lookupId);
            if (character != NULL) {
                SetCharacterScript(gCharacterMgr, character, value);
            }
            break;
        }
    }
    return 3;
}

// Script commands for the party, the player's records, saving and menus.
s32 ScriptThread::ScriptExecMisc(BOOL isResumed) {
    switch (mStack[mStackTop--]) {
        case 0: {
            s32 memberCount = gGameData->mParties[mPartyIndex].mMemberCount;
            mStack[++mStackTop] = memberCount;
            break;
        }
        // Get a handle to a party member.
        case 30: {
            u32 x = mStack[mStackTop--];
            mStackTop--;
            Party *party = &gGameData->mParties[mPartyIndex];
            if (x > party->mMemberCount) {
                mStack[++mStackTop] = -1;
                break;
            }
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, GetMemberCharacter(party, x));
            break;
        }
        // Mark a species as seen and bring up its entry.
        case 1: {
            s32 x = mStack[mStackTop--];
            s32 y = GetSpeciesNo(x);
            SetZukanEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], y);
            RequestDetailMenu(gMenuMgr, MENU_KIND_POKEMON_NEW_ENTRY, x, y, 0);
            mStack[++mStackTop] = 0;
            break;
        }
        case 38: {
            s32 speciesNo = GetSpeciesNo(mStack[mStackTop--]);
            SetZukanEntrySeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], speciesNo);
            mStack[++mStackTop] = 0;
            break;
        }
        case 2: {
            s32 speciesNo = GetSpeciesNo(mStack[mStackTop--]);
            SetZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], speciesNo);
            mStack[++mStackTop] = 0;
            break;
        }
        case 36: {
            s32 speciesNo = GetSpeciesNo(mStack[mStackTop--]);
            ClearZukanEntry(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], speciesNo);
            mStack[++mStackTop] = 0;
            break;
        }
        case 3: {
            s32 yakumonoIndex = GetListYakumonoIndex(mStack[mStackTop--]);
            NopRecordYakumonoSeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex],
                                  yakumonoIndex);
            mStack[++mStackTop] = 0;
            break;
        }
        case 4: {
            s32 yakumonoIndex = GetListYakumonoIndex(mStack[mStackTop--]);
            NopRecordYakumonoReaction(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex],
                                      yakumonoIndex);
            mStack[++mStackTop] = 0;
            break;
        }
        case 5: {
            s32 freeSlotCount = 24 - gGameData->mParties[mPartyIndex].mMemberCount;
            mStack[++mStackTop] = freeSlotCount;
            break;
        }
        // For a scenario, give the mission of its map.
        case 6: {
            s32 missionId = gMissionData->mMissionId;
            if (missionId >= 0x1000) {
                s32 scenarioIndex = missionId - 0x1000;
                if (scenarioIndex < 0) {
                    scenarioIndex = 0;
                }
                missionId = gMissionData->mScenarioList[scenarioIndex].mMapMissionId;
            }
            mStack[++mStackTop] = missionId;
            break;
        }
        case 7: {
            s32 speciesNo = GetSpeciesNo(mStack[mStackTop--]);
            mStack[++mStackTop] = IsZukanEntrySeenOnly(
                gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], speciesNo);
            break;
        }
        case 8: {
            s32 speciesNo = GetSpeciesNo(mStack[mStackTop--]);
            mStack[++mStackTop] = IsZukanEntryCaptured(
                gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], speciesNo);
            break;
        }
        case 9: {
            s32 yakumonoIndex = GetListYakumonoIndex(mStack[mStackTop--]);
            mStack[++mStackTop] = IsYakumonoEntrySeen(
                gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], yakumonoIndex);
            break;
        }
        case 10: {
            s32 yakumonoIndex = GetListYakumonoIndex(mStack[mStackTop--]);
            mStack[++mStackTop] = IsYakumonoReactionSeen(
                gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], yakumonoIndex);
            break;
        }
        case 11:
            mStack[++mStackTop] = 0;
            break;
        // One random number is drawn and kept, so every later request gets the same value.
        case 12:
            if (gScriptMgr->mRandomValue == 0) {
                gScriptMgr->mRandomValue = RandomBelow(&gMapMgr->mRandom, 0x00010000);
            }
            {
                s32 randomValue = gScriptMgr->mRandomValue;
                mStack[++mStackTop] = randomValue;
            }
            break;
        case 13:
            mStack[++mStackTop] = 19;
            break;
        case 14: {
            // Count the captured species.
            s32 capturedCount = 0;
            s32 i = 0;
            for (; i < 214; i++) {
                if (IsZukanEntryCaptured(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], i) !=
                    FALSE) {
                    capturedCount++;
                }
            }
            mStack[++mStackTop] = capturedCount;
            break;
        }
        case 15: {
            s32 reactionCount = 0;
            s32 i = 0;
            for (; i < 214; i++) {
                if (IsYakumonoReactionSeen(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex],
                                           i) != FALSE) {
                    reactionCount++;
                }
            }
            mStack[++mStackTop] = reactionCount;
            break;
        }
        case 16:
            mStack[++mStackTop] = GetScriptPlayStat(mStack[mStackTop--]);
            break;
        case 17:
            mParamBase = mStack[mStackTop--];
            mStack[++mStackTop] = 0;
            break;
        case 18: {
            s32 scriptParam = GetScriptParam(mScriptMgr, mParamBase + mStack[mStackTop--]);
            mStack[++mStackTop] = scriptParam;
            break;
        }
        case 19:
            gModeMgr->SetMenuCloseScript(mPartyIndex, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        // Start a save, then wait here until it is done.
        case 20:
            gModeMgr->RequestSave(0, 0);
            mStack[++mStackTop] = 0;
        case 21:
            if (gModeMgr->IsSaveDone() == FALSE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        case 42:
            gModeMgr->RequestSave(0, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case 22: {
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                PolygonEffectRef effectRef;
                SpawnRepeatingParticleEffect(&effectRef, gPolygonEffectMgr, character, mStack[mStackTop--]);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 23:
            RequestScriptMode(mStack[mStackTop--], mPartyIndex);
            mStack[++mStackTop] = 0;
            break;
        case 24:
            gModeMgr->SetMenuOpenMode(mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        // Play a recorded pen demonstration and wait for it to end.
        case 25: {
            s32 x = mStack[mStackTop--];
            if (isResumed == 0) {
                SetDemoPenEnabled(gInputMgr, TRUE);
                StartDemoPen(gInputMgr, x);
                return 1;
            }
            if (IsDemoPenFinished(gInputMgr) == FALSE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 26:
            SetDemoPenEnabled(gInputMgr, FALSE);
            mStack[++mStackTop] = 0;
            break;
        case 27:
            gModeMgr->SetTouchDragDisabled(mStack[mStackTop--] != 0);
            mStack[++mStackTop] = 0;
            break;
        case 28:
            gModeMgr->SetHpGaugeShowNowRequested(mStack[mStackTop--] != 0);
            mStack[++mStackTop] = 0;
            break;
        // Show a message while the game saves.
        case 29: {
            s32 x = mStack[mStackTop--];
            mStack[++mStackTop] = 0;
            if (isResumed == 0) {
                MessageWindow *window = mMessageWindow;
                if (window != NULL) {
                    delete window;
                }
                mMessageWindow = ShowCharacterMessage(2, 0, x);
                s32 lineCount = mMessageLines;
                s32 width = mMessageWidth;
                if ((width | lineCount) != 0) {
                    mMessageWindow->SetSize(lineCount, width);
                    mMessageWidth = 0;
                    mMessageLines = 0;
                }
                gModeMgr->RequestSave(0, 0);
                return 1;
            }
            if (gModeMgr->IsSaveDone() == FALSE) {
                break;
            }
            return 1;
        }
        case 31:
            gModeMgr->SetMenuSaveEnabled(mStack[mStackTop--] != 0);
            mStack[++mStackTop] = 0;
            break;
        case 32: {
            Character *character = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
            MenuMgr *menuMgr = gMenuMgr;
            RequestNoteTapMenu(menuMgr, character->GetSpawnMapId());
            mStack[++mStackTop] = 0;
            break;
        }
        case 33:
            CloseMenuToMap(gMenuMgr);
            mStack[++mStackTop] = 0;
            break;
        case 34:
            gModeMgr->SetMenuBlocked(mPartyIndex, mStack[mStackTop--] != 0);
            mStack[++mStackTop] = 0;
            break;
        // Open a menu choice and wait for the player to answer.
        case 35: {
            if (isResumed == 0) {
                RequestMenuByKind(gMenuMgr, MENU_KIND_TOWN_BUTTONS, 128, 96, 0);
                return 1;
            }
            s32 menuChoice = gMenuMgr->mMenu != NULL ? gMenuMgr->mMenu->GetMenuChoice() : -1;
            if (menuChoice == -1) {
                return 1;
            }
            mStack[++mStackTop] = menuChoice;
            return 3;
        }
        // Refresh the party's menu status and make the last partner gauge segment hop.
        case 37: {
            SetMenuStatus(&gGameData->mParties[mPartyIndex]);
            s32 segment = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mPartnerGaugeMax - 1;
            MenuMgr *menuMgr = gMenuMgr;
            if (segment >= 0) {
                StartHpGaugePartnerHop(&menuMgr->mHpGauge, segment);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 39: {
            s32 x = mStack[mStackTop--];
            if (x == 1) {
                RequestMenuByKind(gMenuMgr, MENU_KIND_PLAYER_NO_MENU, 128, 96, 0);
            } else {
                CloseMenuToMap(gMenuMgr);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        // Change or read the state of the stamp.
        case 40: {
            s32 x = mStack[mStackTop--];
            if (x == 0) {
                ClearStampState(gGameData);
            } else if (x == 1) {
                SetStampDate(gGameData);
            } else if (x == 2) {
                SetStampSent(gGameData);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 41:
            if (IsStampUndated(gGameData) != FALSE) {
                mStack[++mStackTop] = 0;
                break;
            }
            if (IsStampDated(gGameData) != FALSE) {
                mStack[++mStackTop] = 1;
                break;
            }
            if (IsStampSent(gGameData) != FALSE) {
                mStack[++mStackTop] = 2;
                break;
            }
            mStack[++mStackTop] = -1;
            break;
        default:
            mStack[++mStackTop] = 0;
            break;
    }
    return 3;
}

// Script commands for missions: restart values, mission status and finishing the current mission.
s32 ScriptThread::ScriptExecMission(BOOL isResumed) {
    switch (mStack[mStackTop--]) {
        case 0: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            MissionState *missionState = gMissionState;
            missionState->mUnk_18 = x;
            missionState->mUnk_1c = y;
            mStack[++mStackTop] = 0;
            break;
        }
        case 1: {
            s32 x = mStack[mStackTop--];
            gMissionState->mUnk_20 = x;
            mStack[++mStackTop] = 0;
            break;
        }
        case 2: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            s32 x = mStack[mStackTop--];
            // Only numbers past the first scenario number reach a record; others read false and ignore writes.
            s32 result = x > 0x1000 ? (record->mMissionRecords[x - 0x1000].mStatus == 0 ? 1 : 0) : 0;
            mStack[++mStackTop] = result;
            break;
        }
        case 3: {
            s32 x = mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            if (x > 0x1000) {
                record->mMissionRecords[x - 0x1000].mStatus = 0;
                SetProgressVariable(record);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 4: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            s32 x = mStack[mStackTop--];
            s32 result = x > 0x1000 ? (record->mMissionRecords[x - 0x1000].mStatus == 1 ? 1 : 0) : 0;
            mStack[++mStackTop] = result;
            break;
        }
        case 5: {
            s32 x = mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            if (x > 0x1000) {
                record->mMissionRecords[x - 0x1000].mStatus = 1;
                SetProgressVariable(record);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 6: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            s32 x = mStack[mStackTop--];
            s32 result = x > 0x1000 ? (record->mMissionRecords[x - 0x1000].mStatus == 2 ? 1 : 0) : 0;
            mStack[++mStackTop] = result;
            break;
        }
        case 7: {
            s32 x = mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            if (x > 0x1000) {
                record->mMissionRecords[x - 0x1000].mStatus = 2;
                SetProgressVariable(record);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 8: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            s32 x = mStack[mStackTop--];
            s32 result = x > 0x1000 ? (record->mMissionRecords[x - 0x1000].mStatus == 3 ? 1 : 0) : 0;
            mStack[++mStackTop] = result;
            break;
        }
        case 9: {
            s32 x = mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            if (x > 0x1000) {
                record->mMissionRecords[x - 0x1000].mStatus = 3;
                SetProgressVariable(record);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 10: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            s32 x = mStack[mStackTop--];
            s32 result = x > 0x1000 ? (record->mMissionRecords[x - 0x1000].mStatus == 4 ? 1 : 0) : 0;
            mStack[++mStackTop] = result;
            break;
        }
        case 11: {
            s32 x = mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            if (x > 0x1000) {
                record->mMissionRecords[x - 0x1000].mStatus = 4;
                SetProgressVariable(record);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 12: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            s32 x = mStack[mStackTop--];
            s32 result = x > 0x1000 ? (record->mMissionRecords[x - 0x1000].mStatus == 5 ? 1 : 0) : 0;
            mStack[++mStackTop] = result;
            break;
        }
        case 13: {
            s32 x = mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            if (x > 0x1000) {
                // The last status also marks the mission as completed.
                record->mMissionRecords[x - 0x1000].mStatus = 5;
                if (x > 0x1000) {
                    record->mMissionRecords[x - 0x1000].mIsCompleted = 1;
                    SetProgressVariable(record);
                }
                SetProgressVariable(record);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 14: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            s32 x = mStack[mStackTop--];
            s32 result = x > 0x1000 ? (record->mMissionRecords[x - 0x1000].mIsCompleted != 0 ? 1 : 0) : 0;
            mStack[++mStackTop] = result;
            break;
        }
        case 15: {
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            mStack[++mStackTop] = FindFlaggedMissionByStatus(record) != MISSION_ID_NONE ? 1 : 0;
            break;
        }
        case 16:
            mStack[++mStackTop] = 0;
            break;
        case 17:
            gModeMgr->FinishMission();
            mStack[++mStackTop] = 0;
            break;
        case 18: {
            s32 x = mStack[mStackTop--];
            gModeMgr->FinishMissionAndChangeMap(mStack[mStackTop--], x);
            mStack[++mStackTop] = 0;
            break;
        }
        case 19: {
            s32 x = mStack[mStackTop--];
            gModeMgr->FinishAndStartMission(mStack[mStackTop--], x);
            mStack[++mStackTop] = 0;
            break;
        }
        case 20: {
            s32 x = mStack[mStackTop--];
            // Start a telop and wait for it to finish.
            if (isResumed == 0) {
                gModeMgr->RequestTelop(mPartyIndex, x);
                return 1;
            }
            if (gModeMgr->IsTelopDone(mPartyIndex) == FALSE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 21: {
            s32 x = mStack[mStackTop--];
            s32 j = mStackTop--;
            MissionState *missionState = gMissionState;
            missionState->mRestartScriptId = mStack[j];
            missionState->mRestartMessageId = x;
            mStack[++mStackTop] = 0;
            break;
        }
        case 22:
            gModeMgr->FinishDeliveryMission();
            mStack[++mStackTop] = 0;
            break;
        default:
            mStack[++mStackTop] = 0;
            break;
    }
    return 3;
}

// Script commands for the leader's map: animations, flows, fades, collision entries and map changes.
s32 ScriptThread::ScriptExecMap(s32) {
    s32 command = mStack[mStackTop--];
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
    switch (command) {
        case SCRIPT_MAP_START_ANIM:
            StartMapAnimByIndex(map, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_MAP_STOP_ANIM:
            StopMapAnimByIndex(map, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_MAP_RESET_FLOW_SPEED: {
            s32 flowKind = mStack[mStackTop--];
            if (map->mSpecial != NULL) {
                map->mSpecial->ResetFlowKindSpeed(flowKind);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_RESET_FLOW_BY_SPEED: {
            // The reset is handed the flow's present speed, without its sign, as the flow number.
            s32 flowKind = mStack[mStackTop--];
            s32 speed = map->mSpecial != NULL ? map->mSpecial->GetFlowKindSpeed(flowKind) : 0;
            if (speed < 0) {
                speed = -speed;
            }
            if (map->mSpecial != NULL) {
                map->mSpecial->ResetFlowKindSpeed(speed);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_REVERSE_FLOW_AFTER_RESET: {
            // Negate the flow's speed, after a reset that is handed that speed as the flow number.
            s32 flowKind = mStack[mStackTop--];
            s32 speed = map->mSpecial != NULL ? map->mSpecial->GetFlowKindSpeed(flowKind) : 0;
            if (speed < 0) {
                speed = -speed;
            }
            if (map->mSpecial != NULL) {
                map->mSpecial->ResetFlowKindSpeed(speed);
            }
            s32 reversedSpeed = -(map->mSpecial != NULL ? map->mSpecial->GetFlowKindSpeed(flowKind) : 0);
            if (map->mSpecial != NULL) {
                map->mSpecial->SetFlowKindSpeed(flowKind, reversedSpeed);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_REVERSE_FLOW: {
            s32 flowKind = mStack[mStackTop--];
            s32 reversedSpeed = -(map->mSpecial != NULL ? map->mSpecial->GetFlowKindSpeed(flowKind) : 0);
            if (map->mSpecial != NULL) {
                map->mSpecial->SetFlowKindSpeed(flowKind, reversedSpeed);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        // The script gives the speed in pixels per second.
        case SCRIPT_MAP_SET_FLOW_SPEED: {
            s32 speedPerSecond = mStack[mStackTop--];
            s32 flowKind = mStack[mStackTop--];
            if (map->mSpecial != NULL) {
                map->mSpecial->SetFlowKindSpeed(flowKind, (speedPerSecond << 9) / 60);
            }
            break;
        }
        case SCRIPT_MAP_IRIS_FADE_OUT: {
            s32 fadeFrames = mStack[mStackTop--];
            map->mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
            map->mFgmFadeTimer = fadeFrames;
            gModeMgr->StartMainScreenIrisFadeOut(mPartyIndex, fadeFrames);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_IRIS_FADE_IN: {
            s32 fadeFrames = mStack[mStackTop--];
            map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
            map->mFgmFadeTimer = fadeFrames;
            gModeMgr->StartMainScreenIrisFadeIn(mPartyIndex, fadeFrames);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_WIPE_FADE_OUT:
            map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
            map->mFgmFadeTimer = 30;
            gModeMgr->StartMainScreenWipeFadeOut(0);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_MAP_SET_SPECIAL_DISABLED: {
            s32 value = mStack[mStackTop--];
            BOOL isDisabled = value != 0 ? TRUE : FALSE;
            if (map->mSpecial != NULL) {
                map->mSpecial->SetDisabled(isDisabled);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_SET_COLL_ENTRY_ENABLED: {
            s32 value = mStack[mStackTop--];
            s32 i = mStackTop--;
            BOOL isOn = value != 0 ? TRUE : FALSE;
            SetMapCollEntryEnabled(map, mStack[i], isOn);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_IS_COLL_ENTRY_ENABLED:
            mStack[++mStackTop] = IsMapCollEntryEnabled(map, mStack[mStackTop--]);
            break;
        case SCRIPT_MAP_CHANGE_MAP_NO_SCRIPT: {
            s32 recordIndex = mStack[mStackTop--];
            gModeMgr->RequestIndexedMapChangeNoScript(mPartyIndex, mStack[mStackTop--], recordIndex);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_WAIT_IDLE:
            if (gModeMgr->IsIdle(mPartyIndex) != FALSE) {
                mStack[++mStackTop] = 0;
                return 3;
            }
            return 1;
        case SCRIPT_MAP_IS_IDLE:
            mStack[++mStackTop] = gModeMgr->IsIdle(mPartyIndex);
            break;
        case SCRIPT_MAP_SET_DARK_TINT: {
            s32 value = mStack[mStackTop--];
            SetMapDarkTint(map, value != 0 ? TRUE : FALSE, 0, 0xffff);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_IS_DARK_TINT_ACTIVE: {
            u8 x = map->mDarkTintActive;
            mStack[++mStackTop] = x;
            break;
        }
        case SCRIPT_MAP_NOP_QUERY:
            mStack[++mStackTop] = NopMapScriptQuery(map, mStack[mStackTop--]);
            break;
        case SCRIPT_MAP_CHANGE_MAP: {
            s32 value = mStack[mStackTop--];
            s32 recordIndex = mStack[mStackTop--];
            s32 j = mStackTop--;
            bool isOn = value != 0;
            gModeMgr->RequestIndexedMapChange(mPartyIndex, mStack[j], recordIndex, isOn);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_START_COLOR_FADE: {
            s32 fadeFrames = mStack[mStackTop--];
            StartPartyMapColorFade(mPartyIndex, mStack[mStackTop--], fadeFrames);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_CHANGE_WITH_CHARACTER: {
            s32 value = mStack[mStackTop--];
            s32 mapId = mStack[mStackTop--];
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                gModeMgr->RequestMapChangeWithCharacter(mPartyIndex, mapId, character, value != 0, FALSE);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_SHOW_KIRI: {
            s32 fadeFrames = mStack[mStackTop--];
            switch (mStack[mStackTop--]) {
                case SCRIPT_KIRI_WHITE:
                    if (map->mSpecial != NULL) {
                        map->mSpecial->ShowKiriWhite(fadeFrames);
                    }
                    break;
                case SCRIPT_KIRI_BLACK:
                    if (map->mSpecial != NULL) {
                        map->mSpecial->ShowKiriBlack(fadeFrames);
                    }
                    break;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_HIDE_KIRI: {
            s32 fadeFrames = mStack[mStackTop--];
            switch (mStack[mStackTop--]) {
                case SCRIPT_KIRI_WHITE:
                    if (map->mSpecial != NULL) {
                        map->mSpecial->HideKiriWhite(fadeFrames);
                    }
                    break;
                case SCRIPT_KIRI_BLACK:
                    if (map->mSpecial != NULL) {
                        map->mSpecial->HideKiriBlack(fadeFrames);
                    }
                    break;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_CHANGE_MAP_BY_ENTRY: {
            s32 recordIndex = mStack[mStackTop--];
            gModeMgr->RequestMapChangeByEntry(mPartyIndex, mStack[mStackTop--], recordIndex);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_MAP_SET_BLACK_COVER: {
            s32 fadeFrames = mStack[mStackTop--];
            s32 isFadeOut = mStack[mStackTop--];
            if (isFadeOut == 1) {
                // Cover or uncover the map while fading the sound and the sub screen with it.
                SetMapBlackCover(map, TRUE, fadeFrames);
                map->mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
                map->mFgmFadeTimer = fadeFrames;
                gModeMgr->StartSubFadeToBlack(fadeFrames);
            } else {
                SetMapBlackCover(map, FALSE, fadeFrames);
                map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
                map->mFgmFadeTimer = fadeFrames;
                gModeMgr->FadeInSubScreen(fadeFrames);
            }
            mStack[++mStackTop] = 0;
            break;
        }
    }
    return 3;
}

// Script commands for the player: pose, position, rank, level, riding, damage and healing.
s32 ScriptThread::ScriptExecPlayer(BOOL isWaiting) {
    Vec3 position;
    PlayerMemberRecord spawn;
    u16 zeroes[6];
    switch (mStack[mStackTop--]) {
        case 0: {
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                if (character->GetCharacterKind() == CHARACTER_KIND_PLAYER ||
                    character->GetCharacterKind() == CHARACTER_KIND_NPC) {
                    ((Player *) character)->StartPose(FALSE);
                }
            }
            mStack[++mStackTop] = 0;
            break;
        }
        // Put the leader on a map point.
        case 1: {
            s32 x = mStack[mStackTop--];
            Player *character = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
            position = GetMapPointPosition(gScriptMgr, x);
            character->SetPosition(&position);
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
            break;
        }
        // Reuse the character of this ID if it is on the map, else spawn it, then move it to the point.
        case 2: {
            s32 x = mStack[mStackTop--];
            u32 y = mStack[mStackTop--];
            CharacterMgr *characterMgr = gCharacterMgr;
            Character *character = FindCharacter(characterMgr, FindNpc(characterMgr, y));
            if (character == NULL) {
                position = GetMapPointPosition(gScriptMgr, x);
                character = FindCharacter(gCharacterMgr, SpawnNpc(gCharacterMgr, y, &position));
                SetWaitControl(gCharacterMgr, character);
            }
            position = GetMapPointPosition(gScriptMgr, x);
            character->SetPosition(&position);
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
            break;
        }
        case 3: {
            s32 value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mRank;
            mStack[++mStackTop] = value;
            break;
        }
        case 4: {
            s32 oldRank = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mRank;
            s32 x = mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            record->mRank = x;
            RefreshLevelStats(record);
            SyncStatusVariables(record);
            SetMenuHpGaugeHpMax(gMenuMgr,
                                gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mHpMax);
            mStack[++mStackTop] = oldRank;
            break;
        }
        case 5: {
            s32 oldRank = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mRank;
            s32 newRank = oldRank + mStack[mStackTop--];
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            record->mRank = newRank;
            RefreshLevelStats(record);
            SyncStatusVariables(record);
            SetMenuHpGaugeHpMax(gMenuMgr,
                                gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mHpMax);
            mStack[++mStackTop] = newRank;
            break;
        }
        case 6:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->TryEnterState(PLAYER_STATE_DAMAGE);
            mStack[++mStackTop] = 0;
            break;
        case 7:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->TryEnterState(49);
            mStack[++mStackTop] = 0;
            break;
        case 8:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->TryEnterState(48);
            mStack[++mStackTop] = 0;
            break;
        case 9:
            GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->TryEnterState(PLAYER_STATE_PUSH_BACK);
            mStack[++mStackTop] = 0;
            break;
        // Show the mission clear telop and wait for it to finish.
        case 10: {
            s32 x = mStack[mStackTop--];
            if (isWaiting == 0) {
                gModeMgr->RequestMissionClearTelop(mPartyIndex, x != 0 ? 1 : 0);
                return 1;
            }
            if (gModeMgr->IsIdle(mPartyIndex) == FALSE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        // Watch for the leader travelling a set distance from here.
        case 11: {
            s32 x = mStack[mStackTop--];
            position = *GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->GetPosition();
            s32 y = mStack[mStackTop--];
            MissionState *moveEvent = gMissionState;
            moveEvent->mMoveEventId = x;
            moveEvent->mMoveStartPosition.x = position.x;
            moveEvent->mMoveStartPosition.y = position.y;
            moveEvent->mMoveStartPosition.z = position.z;
            moveEvent->mMoveEventDistance = y;
            mStack[++mStackTop] = 0;
            break;
        }
        case 12:
            gMissionState->mMoveEventId = 0;
            mStack[++mStackTop] = 0;
            break;
        case 13: {
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                MoveMemberToIndex(&gGameData->mParties[mPartyIndex], character, mStack[mStackTop--]);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 14: {
            s32 x = mStack[mStackTop--];
            gModeMgr->RequestEffects(mPartyIndex, x);
            mStack[++mStackTop] = 0;
            break;
        }
        // Spawn an extra player character at a map point.
        case 15: {
            position = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
            spawn.mPlayerKind = PLAYER_CHARACTER_NPC;
            spawn.mRideKind = PLAYER_RIDE_KIND_DODORIO;
            __clear(zeroes, 12);
            spawn.mStatusValues.mValues[0] = zeroes[0];
            spawn.mStatusValues.mValues[1] = zeroes[1];
            spawn.mStatusValues.mValues[2] = zeroes[2];
            spawn.mStatusValues.mValues[3] = zeroes[3];
            spawn.mStatusValues.mValues[4] = zeroes[4];
            spawn.mStatusValues.mValues[5] = zeroes[5];
            spawn.mPlayerIndex = -1;
            spawn.mIds.mPlayerIdOrDataIndex = mStack[mStackTop--];
            spawn.mIds.mCharacterIndex = -1;
            spawn.mIds.mSpawnId = -1;
            spawn.mPosition.mVec = position;
            spawn.mHeading = 0;
            Character *character = new (TakeFreeCharacter(gCharacterMgr))
                Player(&spawn, GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap);
            mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
            break;
        }
        case 16: {
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                ((Player *) character)->StopRide(character->GetPosition(), FALSE, 0);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 17: {
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                ((Player *) character)->StartRide(FindCharacter(gCharacterMgr, mStack[mStackTop--]));
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 18: {
            s32 value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mLevel;
            mStack[++mStackTop] = value;
            break;
        }
        case 19: {
            s32 x = mStackTop--;
            PlayerRecord *record = gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex];
            record->mLevel = mStack[x];
            RefreshLevelStats(record);
            SyncStatusVariables(record);
            mStack[++mStackTop] = 0;
            break;
        }
        case 20: {
            s32 value = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mExperience;
            mStack[++mStackTop] = value;
            break;
        }
        case 21:
            mStack[++mStackTop] =
                GetNextLevelExperience(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        // Make one character, or the whole party, solid or not.
        case 22: {
            s32 x = mStack[mStackTop--];
            if (x != -1) {
                Character *character = FindCharacter(gCharacterMgr, x);
                if (character != NULL) {
                    if (mStack[mStackTop--] != 0) {
                        character->mFlags = character->mFlags | COLLISION_FLAG_SOLID;
                    } else {
                        character->mFlags = character->mFlags & ~COLLISION_FLAG_SOLID;
                    }
                }
            } else {
                SetPartyMembersFlag(mPartyIndex, mStack[mStackTop--]);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 23: {
            Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
            if (character != NULL) {
                ((Player *) character)->SetSecondPose(mStack[mStackTop--] != 0 ? TRUE : FALSE);
            } else {
                mStackTop = mStackTop - 1;
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case 24: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            if (y == -1) {
                y = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mHpMax;
            }
            gModeMgr->AddHealAmount(mPartyIndex, y, x != 0);
            mStack[++mStackTop] = 0;
            break;
        }
        case 25:
            if (gModeMgr->IsHealDone(mPartyIndex) == FALSE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
    }
    return 3;
}

void ReloadSoundForBaseSeq(s32 partyIndex, s32 seqId, s32 fadeFrames) {
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
    gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
    LoadMapSoundGroup(GetMemberCharacter(&gGameData->mParties[partyIndex], 0)->mAccessMap);
    gModeMgr->SetBaseSoundSeq(seqId, fadeFrames);
}

s32 ScriptThread::ScriptSpawnItem(s32) {
    s32 kind = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    s32 characterId = mStack[mStackTop--];
    s32 handle;
    if (kind == 4) {
        Vec3 position = GetMapPointPosition(gScriptMgr, pointId);
        handle = SpawnItemAtPoint(gCharacterMgr, characterId, &position);
        CharacterMgr *characterMgr = gCharacterMgr;
        SetWaitControl(characterMgr, FindCharacter(characterMgr, handle));
    }
    mStack[++mStackTop] = handle;
    return 3;
}

// Script sound commands: play, stop and change music and sounds.
s32 ScriptThread::ScriptExecSound(s32) {
    s32 command = mStack[mStackTop--];
    s32 baseSeqId = gModeMgr->GetBaseSoundSeqId();
    switch (command) {
        case SCRIPT_SOUND_START_SEQ: {
            s32 x = mStack[mStackTop--];
            gModeMgr->StartSoundSeqById(x, 0);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_RELOAD_BASE_SEQ: {
            s32 x = mStack[mStackTop--];
            if (x != -1) {
                baseSeqId = x;
            }
            ReloadSoundForBaseSeq(mPartyIndex, baseSeqId, 0);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_STOP_SEQ: {
            s32 x = mStack[mStackTop--];
            gModeMgr->StopCurrentSoundSeq(x);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_PLAY_FGM: {
            s32 x = mStack[mStackTop--];
            mMapFgm.Play(x);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_STOP_FGM: {
            s32 x = mStack[mStackTop--];
            mMapFgm.Stop(x);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_SET_OVERRIDE_SEQ: {
            s32 x = mStack[mStackTop--];
            if (x == 0x270f) {
                x = SOUND_SEQ_ID(GROUP_BGMOFF, SEQ_BGMOFF);
            }
            gModeMgr->SetOverrideSoundSeq(x, 0);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_CLEAR_OVERRIDE_SEQ:
            gModeMgr->SetOverrideSoundSeq(0xffff0000, 0);
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_SOUND_CLEAR_OVERRIDE_FADE: {
            s32 x = mStack[mStackTop--];
            gModeMgr->SetOverrideSoundSeq(0xffff0000, x);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_START_SEQ_FADE: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            gModeMgr->StartSoundSeqById(x, y);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_RELOAD_BASE_SEQ_FADE: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            ReloadSoundForBaseSeq(mPartyIndex, x, y);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_START_OR_RELOAD_SEQ: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            if (x == -1) {
                ReloadSoundForBaseSeq(mPartyIndex, baseSeqId, y);
            } else {
                gModeMgr->StartSoundSeqById(x, y);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_UNLOAD_FROM_KIND2:
            gModeMgr->UnloadSoundGroupsFromKind2();
            mStack[++mStackTop] = 0;
            break;
        case SCRIPT_SOUND_SET_FGM_POINT_VOLUME: {
            // The script gives a percentage, turned into a fixed-point scale.
            s32 x = mStack[mStackTop--];
            if (x > 100) {
                x = 100;
            }
            if (x < 0) {
                x = 0;
            }
            Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
            SetMapFgmPointVolumeScale(map, x != 100 ? x * 40 : 0x1000);
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_ADD_SCRIPT_FGM: {
            s32 x = mStack[mStackTop--];
            Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
            if (map->mSpecial != NULL) {
                map->mSpecial->AddScriptFgm(x);
            }
            mStack[++mStackTop] = 0;
            break;
        }
        case SCRIPT_SOUND_STOP_SCRIPT_FGM: {
            s32 x = mStack[mStackTop--];
            Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
            s32 y = mStack[mStackTop--];
            if (map->mSpecial != NULL) {
                map->mSpecial->StopScriptFgm(x, y);
            }
            mStack[++mStackTop] = 0;
            break;
        }
    }
    return 3;
}

// Script message command: sets text arguments, shows or changes message windows and waits for them.
s32 ScriptThread::ScriptProcessMessage(BOOL isWaiting) {
    switch (mStack[mStackTop--]) {
        case 0: {
            s32 x = mStack[mStackTop--];
            (&gMessageTextMgr->mNumber1)[mStack[mStackTop--]] = x;
            break;
        }
        case 6: {
            s32 x = mStack[mStackTop--];
            s32 y = mStack[mStackTop--];
            (&gMessageTextMgr->mSpeciesNo1)[y] = GetSpeciesNo(x);
            break;
        }
        case 7: {
            s32 x = mStack[mStackTop--];
            (&gMessageTextMgr->mYakumonoId1)[mStack[mStackTop--]] = x;
            break;
        }
        case 8: {
            s32 x = mStack[mStackTop--];
            (&gMessageTextMgr->mSpeciesNo3)[mStack[mStackTop--]] = x;
            break;
        }
        // A line spoken by a character: open it on the first pass, then wait until it is closed or stopped.
        case 1: {
            s32 textIndex = mStack[mStackTop--];
            s32 textFile = mStack[mStackTop--];
            s32 speakerId = mStack[mStackTop--];
            if (isWaiting == 0) {
                Character *speaker = FindCharacter(gCharacterMgr, speakerId);
                if (speaker != NULL) {
                    speaker->mCharacterFlags &= ~CHARACTER_FLAGS_OUTLINES;
                    speaker->mCharacterFlags |= CHARACTER_FLAG_GREEN_OUTLINE;
                    MessageWindow *oldWindow = mMessageWindow;
                    if (oldWindow != NULL) {
                        delete oldWindow;
                    }
                    mMessageWindow = ShowCharacterMessage(1, speakerId, (textFile << 16) | textIndex);
                    if ((mMessageWidth | mMessageLines) != 0) {
                        mMessageWindow->SetSize(mMessageLines, mMessageWidth);
                        mMessageWidth = 0;
                        mMessageLines = 0;
                    }
                }
                return 1;
            }
            u8 windowBits = mMessageWindow->mWindowFlags;
            if ((windowBits & MESSAGE_WINDOW_HIDDEN) <= 0 && (windowBits & MESSAGE_WINDOW_STOPPED) <= 0) {
                return 1;
            }
            return 3;
        }
        // The same without a speaker.
        case 2: {
            s32 textIndex = mStack[mStackTop--];
            s32 textFile = mStack[mStackTop--];
            if (isWaiting == 0) {
                MessageWindow *oldWindow = mMessageWindow;
                if (oldWindow != NULL) {
                    delete oldWindow;
                }
                mMessageWindow = ShowCharacterMessage(2, 0, (textFile << 16) | textIndex);
                if ((mMessageWidth | mMessageLines) != 0) {
                    mMessageWindow->SetSize(mMessageLines, mMessageWidth);
                    mMessageWidth = 0;
                    mMessageLines = 0;
                }
                return 1;
            }
            u8 windowBits = mMessageWindow->mWindowFlags;
            if ((windowBits & MESSAGE_WINDOW_HIDDEN) <= 0 && (windowBits & MESSAGE_WINDOW_STOPPED) <= 0) {
                return 1;
            }
            return 3;
        }
        case 3:
            if (IsMenuMgrChoiceOpen(gMenuMgr) == TRUE) {
                return 1;
            }
            break;
        case 4: {
            s32 x = mStack[mStackTop--];
            ModeMgr *modeMgr = gModeMgr;
            modeMgr->SetMessageCharacter(FindCharacter(gCharacterMgr, x));
            break;
        }
        case 5: {
            s32 x = mStack[mStackTop--];
            if (isWaiting == 0) {
                if (mMessageWindow != NULL) {
                    mMessageWindow->RestartWithTextId(x);
                }
                return 1;
            }
            u8 windowBits = mMessageWindow->mWindowFlags;
            if ((windowBits & MESSAGE_WINDOW_HIDDEN) <= 0 && (windowBits & MESSAGE_WINDOW_STOPPED) <= 0) {
                return 1;
            }
            break;
        }
        // Size for the next window.
        case 9:
            mMessageLines = mStack[mStackTop--];
            mMessageWidth = mStack[mStackTop--];
            break;
    }
    return 3;
}

// Script trial command: asks which trials are cleared, starts one and reads back its result.
s32 ScriptThread::ScriptExecTrial(s32) {
    switch (mStack[mStackTop--]) {
        case 0:
            mStack[++mStackTop] =
                GetFirstUnclearedTrial(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        case 1: {
            s32 top = mStackTop;
            mStackTop--;
            mStack[++mStackTop] =
                gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPartyIndex]].mTrialClearFlags[mStack[top]] !=
                        0
                    ? 1
                    : 0;
            break;
        }
        case 2:
            mStack[++mStackTop] =
                GetLeadingClearedTrialCount(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex]);
            break;
        case 4:
            mStack[++mStackTop] = gModeMgr->IsTrialRequested(mPartyIndex);
            break;
        case 3: {
            TrialParams request;
            request.mPlayerIndex = mPartyIndex;
            request.mUnk_08 = mStack[mStackTop--] != 0 ? 1 : 0;
            request.mTrialId = mStack[mStackTop--];
            request.mUseEndEffect = gTrialData->mTable[request.mTrialId].mUseEndEffect != 0 ? 1 : 0;
            request.mCarriesProgress = 0;
            mStack[++mStackTop] = gModeMgr->RequestTrial(&request);
            break;
        }
        // Cleared, an end requested, or neither.
        case 5: {
            TrialResult *result = gModeMgr->GetTrialResult(mPartyIndex);
            if (result->mCleared != 0) {
                mStack[++mStackTop] = 1;
            } else if (result->mEndRequested != 0) {
                mStack[++mStackTop] = 2;
            } else {
                mStack[++mStackTop] = 0;
            }
            break;
        }
        case 6:
            if (gModeMgr->IsTrialRequested(mPartyIndex) != FALSE) {
                return 1;
            }
            mStack[++mStackTop] = 0;
            break;
        case 7:
            RequestRangerTestMenu(gMenuMgr, mStack[mStackTop--]);
            mStack[++mStackTop] = 0;
            break;
        case 8:
            CloseMenuToMap(gMenuMgr);
            mStack[++mStackTop] = 0;
            break;
        case 9: {
            TrialResult *result = gModeMgr->GetTrialResult(mPartyIndex);
            switch (mStack[mStackTop--]) {
                case 0:
                    if (result->mKeepsBestResults == 0) {
                        mStack[++mStackTop] = 0;
                    } else if (result->mEndRequested != 0) {
                        mStack[++mStackTop] = 2;
                    } else if (result->mCleared != 0) {
                        mStack[++mStackTop] = 1;
                    } else {
                        mStack[++mStackTop] = 3;
                    }
                    break;
                case 1: {
                    s32 score = result->mScore;
                    mStack[++mStackTop] = score;
                    break;
                }
                case 2: {
                    s32 captureCount = result->mCaptureCount;
                    mStack[++mStackTop] = captureCount;
                    break;
                }
                case 3: {
                    s32 playFrames = result->mPlayFrames;
                    mStack[++mStackTop] = playFrames;
                    break;
                }
            }
            break;
        }
    }
    return 3;
}

s32 ScriptThread::ScriptRequestMission(s32) {
    s32 x = mStack[mStackTop--];
    s32 y = mStack[mStackTop--];
    gModeMgr->RequestMission(y, x);
    return 3;
}

s32 ScriptThread::ScriptRequestCompe(s32) {
    s32 x = mStack[mStackTop--];
    mStackTop--;
    mStackTop--;
    gModeMgr->RequestCompe(mPartyIndex, x);
    return 3;
}

s32 ScriptThread::ScriptStartMoveToMapPoint(s32) {
    s32 height = mStack[mStackTop--];
    s32 callCount = mStack[mStackTop--];
    s32 pointId = mStack[mStackTop--];
    Character *character = FindCharacter(gCharacterMgr, mStack[mStackTop--]);
    Vec3 position;
    position = GetMapPointPosition(gScriptMgr, pointId);
    position.y = height << 9;
    if (character != NULL) {
        character->StartMoveToPointState(&position, callCount);
    }
    return 3;
}

// Script competition commands: read a result or a count of captured species, or cancel.
s32 ScriptThread::ScriptExecCompe(s32) {
    Map *map = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap;
    s32 command = mStack[mStackTop--];
    s32 count = 0;
    s32 i;
    switch (command) {
        case SCRIPT_COMPE_GET_TIME_UP: {
            CompeResult *compeResult = gModeMgr->GetCompeResult(mPartyIndex);
            if (compeResult != NULL) {
                {
                    s32 timeUp = compeResult->mCompeTimeUp;
                    mStack[++mStackTop] = timeUp;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case SCRIPT_COMPE_GET_SCORE: {
            CompeResult *compeResult = gModeMgr->GetCompeResult(mPartyIndex);
            if (compeResult != NULL) {
                {
                    s32 score = compeResult->mCompeScore;
                    mStack[++mStackTop] = score;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case SCRIPT_COMPE_CLEAR_AND_COUNT_SPECIES:
            // Clear each species' capture count, keeping its captured flag, then count the flags.
            if (map->mSpeciesNoCaptureCounts != NULL) {
                for (i = 0; i < 214; i++) {
                    map->mSpeciesNoCaptureCounts[i] =
                        map->mSpeciesNoCaptureCounts != NULL ? ((map->mSpeciesNoCaptureCounts[i] & 1) > 0 ? 1 : 0) : 0;
                }
            }
            for (i = 0; i < 214; i++) {
                u8 *speciesNoCounts = map->mSpeciesNoCaptureCounts;
                s32 isCaptured = speciesNoCounts != NULL ? ((speciesNoCounts[i] & 1) > 0 ? 1 : 0) : 0;
                if (isCaptured != 0) {
                    count++;
                }
            }
            mStack[++mStackTop] = count;
            break;
        // Counts flagged species with no captures recorded besides the flag.
        case SCRIPT_COMPE_COUNT_FLAG_ONLY: {
            u8 *isSpeciesNoCaptured = (u8 *) AllocBlock(214);
            memset(isSpeciesNoCaptured, count, 214);
            for (i = 0; i < 214; i++) {
                s32 isCaptured =
                    map->mSpeciesNoCaptureCounts != NULL ? ((map->mSpeciesNoCaptureCounts[i] & 1) > 0 ? 1 : 0) : 0;
                if (isCaptured != 0) {
                    isSpeciesNoCaptured[i] = 1;
                    count++;
                }
            }
            for (i = 0; i < 214; i++) {
                if (isSpeciesNoCaptured[i] != 0) {
                    s32 mapCaptureCount =
                        map->mSpeciesNoCaptureCounts != NULL ? (map->mSpeciesNoCaptureCounts[i] >> 1) : 0;
                    if (mapCaptureCount != 0) {
                        count--;
                    }
                }
            }
            mStack[++mStackTop] = count;
            ::operator delete(isSpeciesNoCaptured);
            break;
        }
        case SCRIPT_COMPE_CANCEL:
            gModeMgr->CancelCompe(mPartyIndex);
            mStack[++mStackTop] = count;
            break;
        case SCRIPT_COMPE_GET_CANCELLED: {
            CompeResult *compeResult = gModeMgr->GetCompeResult(mPartyIndex);
            if (compeResult != NULL) {
                {
                    s32 cancelled = compeResult->mCompeCancelled;
                    mStack[++mStackTop] = cancelled;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case SCRIPT_COMPE_GET_KNOCKED_OUT: {
            CompeResult *compeResult = gModeMgr->GetCompeResult(mPartyIndex);
            if (compeResult != NULL) {
                {
                    s32 knockedOut = compeResult->mCompeKnockedOut;
                    mStack[++mStackTop] = knockedOut;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
        case SCRIPT_COMPE_GET_CAPTURE_COUNT: {
            CompeResult *compeResult = gModeMgr->GetCompeResult(mPartyIndex);
            if (compeResult != NULL) {
                {
                    s32 captureCount = compeResult->mCompeCaptureCount;
                    mStack[++mStackTop] = captureCount;
                }
            } else {
                mStack[++mStackTop] = count;
            }
            break;
        }
    }
    return 3;
}

// Case 2 turns variables 0x200015..0x200032 from 1 to 2; case 1 counts those at 2 as kind 3 items.
s32 ScriptThread::ScriptExecObtainedItems(s32) {
    s32 command = mStack[mStackTop--];
    s32 countOrId = 0;
    s32 i;
    switch (command) {
        case SCRIPT_ITEMS_FIND_PENDING:
            for (i = 0x200015; countOrId == 0 && i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 1) {
                    countOrId = i;
                }
            }
            mStack[++mStackTop] = i;
            break;
        case SCRIPT_ITEMS_COUNT: {
            s32 obtainedCount =
                CountObtainedItemsOfKind(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[mPartyIndex], 3);
            for (i = 0x200015; i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 2) {
                    obtainedCount++;
                }
            }
            mStack[++mStackTop] = obtainedCount;
            break;
        }
        case SCRIPT_ITEMS_OBTAIN_PENDING:
            for (i = 0x200015; i < 0x200033; i++) {
                if (GetVariable(gMissionState, i) == 1) {
                    SetVariable(gMissionState, i, 2);
                    countOrId++;
                }
            }
            mStack[++mStackTop] = countOrId;
            break;
    }
    return 3;
}

s32 GetEightWayHeading(s32 direction) {
    return gEightWayHeadings[direction & 7];
}

// Script commands for Pokemon and followers: spawn one by the leader or drive existing ones.
s32 ScriptThread::ScriptProcessCharacter(s32) {
    PokemonSpawnParams request;
    s32 command = mStack[mStackTop--];
    if (command == SCRIPT_POKEMON_SPAWN) {
        Player *leader = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
        request.mSpecies = mStack[mStackTop--];
        request.mPokemonFlags = 0;
        request.mPosition.mVec = *leader->GetPosition();
        request.mSpawnMapId = 0;
        request.mSpawnId = -1;
        request.mSourcePokemon = NULL;
        request.mKind = POKEMON_KIND_FOLLOWER;
        request.mPartyIndex = mPartyIndex;
        request.mUnk_2a = 0;
        Pokemon *character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&request, leader->mAccessMap);
        SetWaitControl(gCharacterMgr, character);
        mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
        character->mCharacterFlags |= 0x80000;
        character->mSpawnCharacterId = 0;
        return 3;
    }
    // The commands on one Pokemon take its handle and answer zero when it is not a Pokemon.
    Pokemon *character;
    if (command <= SCRIPT_POKEMON_IS_STEERED) {
        character = (Pokemon *) FindCharacter(gCharacterMgr, mStack[mStackTop--]);
        if (character == NULL) {
            mStack[++mStackTop] = 0;
            return 3;
        }
        if (character->GetCharacterKind() != CHARACTER_KIND_FIELD_POKEMON &&
            character->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
            mStack[++mStackTop] = 0;
            return 3;
        }
    }
    {
        switch (command) {
            case SCRIPT_POKEMON_JUMP_AHEAD:
                character->StartJumpAheadState(GetEightWayHeading(mStack[mStackTop--] & 7));
                mStack[++mStackTop] = 0;
                break;
            case SCRIPT_POKEMON_FALL:
                character->SetFallState();
                mStack[++mStackTop] = 0;
                break;
            case 2:
                character->SetState106();
                mStack[++mStackTop] = 0;
                break;
            case 3:
                character->SetState107();
                mStack[++mStackTop] = 0;
                break;
            case SCRIPT_POKEMON_NOT_IN_FALL_OR_JUMP:
                mStack[++mStackTop] = character->IsNotInFallOrJumpState();
                break;
            // Rebuild the Pokemon as the party's own, keeping its place and spawn slot.
            case SCRIPT_POKEMON_MAKE_FOLLOWER: {
                Player *leader = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0);
                request.mSpecies = character->GetCharacterId();
                request.mPokemonFlags = 0;
                request.mPosition.mVec = *character->GetPosition();
                request.mSpawnMapId = character->GetSpawnMapId();
                request.mSpawnId = character->GetSpawnId();
                request.mSourcePokemon = NULL;
                request.mKind = POKEMON_KIND_FOLLOWER;
                request.mPartyIndex = mPartyIndex;
                request.mUnk_2a = 0;
                u16 oldValue = character->mSpawnCharacterId;
                delete character;
                character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&request, leader->mAccessMap);
                SetWaitControl(gCharacterMgr, character);
                mStack[++mStackTop] = FindOrAddCharacterHandle(gCharacterMgr, character);
                character->mCharacterFlags |= 0x80000;
                character->mSpawnCharacterId = oldValue;
                if (request.mSpawnId != -1) {
                    MapSpawnMgr *spawner = leader->mAccessMap->mSpawnMgr;
                    if (spawner != NULL) {
                        SetSpawnSlotCharacter(spawner, character, character->GetSpawnId());
                    }
                }
                break;
            }
            case SCRIPT_POKEMON_START_ACTION:
                character->StartIndexedAction(mStack[mStackTop--]);
                mStack[++mStackTop] = 0;
                break;
            case SCRIPT_POKEMON_IS_STEERED:
                mStack[++mStackTop] = character->IsInSteeredState();
                break;
            case SCRIPT_POKEMON_RUN_FOLLOWERS:
                StartFollowerRunsToPosition(&gGameData->mParties[mPartyIndex], FALSE);
                mStack[++mStackTop] = 0;
                break;
            case SCRIPT_POKEMON_RETURN_FOLLOWERS:
                ReturnRecalledFollowers(&gGameData->mParties[mPartyIndex]);
                mStack[++mStackTop] = 0;
                break;
            case SCRIPT_POKEMON_WAIT_FOLLOWERS:
                if (AreFollowerControlsDone(&gGameData->mParties[mPartyIndex]) == FALSE) {
                    return 1;
                }
                mStack[++mStackTop] = 0;
                break;
            case SCRIPT_POKEMON_RECALL_FOLLOWERS: {
                s32 plainOnly = mStack[mStackTop--];
                RecallFollowers(&gGameData->mParties[mPartyIndex], plainOnly != 0 ? 1 : 0);
                mStack[++mStackTop] = 0;
                break;
            }
        }
    }
    return 3;
}

// Pushes a map point halfway between two characters or two map points, as the first value says.
s32 ScriptThread::ScriptPushMidpoint(s32) {
    Vec3 basePosition;
    Vec3 firstPoint;
    Vec3 secondPoint;
    s32 mapId;
    s32 command;
    command = mStack[mStackTop--];
    mapId = GetMemberCharacter(&gGameData->mParties[mPartyIndex], 0)->mAccessMap->mMapId;
    switch (command) {
        case SCRIPT_MIDPOINT_CHARACTERS: {
            Vec3 *firstPosition = FindCharacter(gCharacterMgr, mStack[mStackTop--])->GetPosition();
            basePosition.x = firstPosition->x;
            basePosition.y = firstPosition->y;
            basePosition.z = firstPosition->z;
            Vec3 *secondPosition = FindCharacter(gCharacterMgr, mStack[mStackTop--])->GetPosition();
            s32 x = (secondPosition->x - basePosition.x) / 2;
            s32 z = (secondPosition->z - basePosition.z) / 2;
            mStack[++mStackTop] = PushMapPointAtPosition(gScriptMgr, basePosition, x >> 9, z >> 9, mapId, mStack[74]);
            break;
        }
        case SCRIPT_MIDPOINT_MAP_POINTS: {
            firstPoint = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
            basePosition.x = firstPoint.x;
            basePosition.y = firstPoint.y;
            basePosition.z = firstPoint.z;
            secondPoint = GetMapPointPosition(gScriptMgr, mStack[mStackTop--]);
            s32 x = (secondPoint.x - basePosition.x) / 2;
            s32 z = (secondPoint.z - basePosition.z) / 2;
            mStack[++mStackTop] = PushMapPointAtPosition(gScriptMgr, basePosition, x >> 9, z >> 9, mapId, mStack[74]);
            break;
        }
    }
    return 3;
}

// Adds a character id to the Pokemon entries once; -1 empties them and resets their options
BOOL AddPokemonEntryOrReset(ScriptMgr *mgr, s32 characterId) {
    s32 i;
    if (characterId != -1) {
        if (FindCharacter(gCharacterMgr, characterId) != NULL) {
            for (i = 0; i < 8; i++) {
                s32 entry = mgr->mPokemonEntries[i];
                if (characterId == entry) {
                    return FALSE;
                }
                if (entry == -1) {
                    mgr->mPokemonEntries[i] = characterId;
                    return TRUE;
                }
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            mgr->mPokemonEntries[i] = -1;
        }
        mgr->mCaptureFlags = 0;
        mgr->mEncountTextId = 0;
        mgr->mClearMessageId = 0;
        mgr->mEncountSpeciesNo = 0;
        mgr->mCaptureSeqId = 0;
        mgr->mEncountKind = -1;
        return TRUE;
    }
    return FALSE;
}

// Adds a species as an entry with no character; the top byte marks it
BOOL AddSpeciesEntry(ScriptMgr *mgr, s32 species) {
    s32 i;
    if (species <= 0 || species >= 236) {
        return FALSE;
    }
    for (i = 0; i < 8; i++) {
        if (mgr->mPokemonEntries[i] == -1) {
            mgr->mPokemonEntries[i] = species | 0xff000000;
            return TRUE;
        }
    }
    return FALSE;
}

// Starts a capture with the Pokemon the script has collected, then empties that list.
void RequestListedCapture(ScriptMgr *mgr, s32 partyIndex, s32 captureMapId, s32 captureSeqId) {
    s32 entryCount = 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        entryCount += mgr->mPokemonEntries[i] != -1 ? 1 : 0;
    }
    if (entryCount == 0) {
        return;
    }
    Player *leader = GetMemberCharacter(&gGameData->mParties[partyIndex], 0);
    MapCamera *camera = gModeMgr->GetCamera(partyIndex);
    ModeMgr *modeMgr = gModeMgr;
    Vec3Result lookAt = GetCameraLookAtInMap(camera, leader->mAccessMap);
    CaptureRequest request = modeMgr->MakeCaptureRequest(&lookAt, 0);
    request.mPartyIndex = partyIndex;
    request.mPokemonCount = entryCount;
    request.mEncountTextId = mgr->mEncountTextId;
    request.mClearMessageId = mgr->mClearMessageId;
    request.mEncountSpeciesNo = mgr->mEncountSpeciesNo;
    request.mCaptureSeqId = mgr->mCaptureSeqId;
    if (mgr->mEncountKind == -1) {
        if (leader->GetCharacterId() == 1) {
            request.mEncountKind = 0;
        }
        if (leader->GetCharacterId() == 2) {
            request.mEncountKind = 1;
        }
    } else {
        request.mEncountKind = mgr->mEncountKind;
    }
    if (captureMapId != 0) {
        request.mCaptureMapId = captureMapId;
    }
    if (captureSeqId == -1) {
        captureSeqId = SOUND_SEQ_ID(GROUP_CAPTURE_BGM, SEQ_CAPTURE01);
    }
    request.mCaptureSeqId = captureSeqId;
    if ((mgr->mCaptureFlags & CAPTURE_FLAG_ICON18_FORBIDDEN) != 0) {
        request.mIcon18Forbidden = 1;
    }
    if ((mgr->mCaptureFlags & CAPTURE_FLAG_NO_PARTNERS) != 0) {
        request.mNoPartners = 1;
    }
    if ((mgr->mCaptureFlags & CAPTURE_FLAG_SKIPS_JOIN_PARTY) != 0) {
        request.mSkipsJoinParty = 1;
    }
    if ((mgr->mCaptureFlags & CAPTURE_FLAG_USES_REVIVE) != 0) {
        request.mUsesRevive = 1;
    }
    if ((mgr->mCaptureFlags & CAPTURE_FLAG_DELETES_CAPTURED) != 0) {
        request.mDeletesCaptured = 1;
    }
    if ((mgr->mCaptureFlags & CAPTURE_FLAG_EXPERIENCE_DISABLED) != 0) {
        request.mExperienceDisabled = 1;
    }
    if ((mgr->mCaptureFlags & CAPTURE_FLAG_NOT_NEW_POKEMON) != 0) {
        request.mRecordsNewPokemon = 0;
        request.mShowsNewPokemon = 0;
    }
    for (i = 0; i < entryCount; i++) {
        s32 entry = mgr->mPokemonEntries[i];
        // A listed entry is a character in the field, or with its high byte set just a species.
        if ((entry & 0xff000000) == 0) {
            Character *character = FindCharacter(gCharacterMgr, entry);
            request.mPokemon.mEntries[i].mSpecies = character->GetCharacterId();
            request.mPokemon.mEntries[i].mHasCharacter = 1;
            SetCharacterHandle(&request.mPokemon.mEntries[i].mHandle, character);
            request.mPokemon.mEntries[i].mHeading = character->GetHeading();
            request.mPokemon.mEntries[i].mNotRemovable =
                (character->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) != 0 ? 1 : 0;
        } else {
            request.mPokemon.mEntries[i].mSpecies = entry & 0xffffff;
            request.mPokemon.mEntries[i].mHasCharacter = 0;
            SetCharacterHandle(&request.mPokemon.mEntries[i].mHandle, NULL);
            request.mPokemon.mEntries[i].mHeading = RADIANS_HALF_TURN;
            request.mPokemon.mEntries[i].mNotRemovable = 0;
        }
    }
    gModeMgr->RequestCapture(&request);
    AddPokemonEntryOrReset(mgr, -1);
}

void ExecScriptMgrThread(ScriptThread *thread) {
    ExecScriptThreadWrapper(thread);
}

void SetThreadOwnerAndExec(ScriptThread *thread, Character *owner) {
    SetCharacterHandle(&thread->mOwner, owner);
    ExecScriptThreadWrapper(thread);
}

BOOL IsThreadAtScriptStart(ScriptThread *thread) {
    if (thread->mPc == thread->mCode && thread->mWaitTimer == 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsThreadAtScriptEnd(ScriptThread *thread) {
    if (thread->mPc >= thread->mCode + thread->mCodeSize - 1) {
        return TRUE;
    }
    return FALSE;
}

void JumpThreadToScript(ScriptThread *thread, s32 scriptId) {
    SetThreadScript(thread->mScriptMgr, thread, scriptId);
}

// Sets up the script manager: the mission's script and parameters, and the pool of threads.
ScriptMgr::ScriptMgr(s32 threadCount, s32 missionId) {
    CompressibleFile file;
    DataFile scriptPack;
    DataFile paramPack;
    DataFile missionScriptPack;
    DataFile missionParamPack;
    const char *scriptPath;
    const char *paramPath;
    s32 fileNameIndex;
    u32 fileSize;
    void *fileData;
    s32 i;
    s32 j;
    s32 threadNo;
    ScriptThread *thread;
    mScriptData = NULL;
    mScripts = NULL;
    mParamData = NULL;
    mParams = NULL;
    mScriptCount = 0;
    mRandomValue = 0;
    gScriptMgr = this;
    ClearMapPoints(this);
    fileNameIndex = missionId;
    if (missionId > 0) {
        // Delivery missions bring their script in memory; the rest are read from files.
        if (missionId < DELIVERY_MISSION_FIRST_ID || missionId > DELIVERY_MISSION_LAST_ID) {
            // Numbers below the scenarios use the file name table, a few moved to another row.
            if (missionId < 0x1000) {
                if (missionId == 100) {
                    fileNameIndex = 0;
                }
                if (missionId == 200) {
                    fileNameIndex = 25;
                }
                if (missionId == 201) {
                    fileNameIndex = 26;
                }
                if (missionId == 202) {
                    fileNameIndex = 27;
                }
                if (missionId >= 50 && missionId < 100) {
                    fileNameIndex = missionId - 22;
                }
                scriptPath = gScriptFileNames[fileNameIndex].mScriptName;
                paramPath = gScriptFileNames[fileNameIndex].mParamName;
            } else {
                scriptPath = gMissionData->mScriptFilePath;
                paramPath = gMissionData->mParamFilePath;
            }
            InitFile(&file);
            if (OpenCompressibleFile(&file, scriptPath)) {
                mScriptData = AllocBlock((GetFileDataSize(&file) + 4) >> 2 << 2);
                ReadFileData(&file, mScriptData, 0);
                DC_FlushRange(mScriptData, GetFileDataSize(&file));
                fileSize = GetFileDataSize(&file);
                fileData = mScriptData;
                ClearDataFile(&scriptPack);
                LoadDataFileData(&scriptPack, fileData, fileSize);
                mScripts = (ScriptRecord **) FindDataFileEntry(&scriptPack, "table");
                mScriptCount = *(s32 *) mScripts;
            }
            if (OpenCompressibleFile(&file, paramPath)) {
                mParamData = AllocBlock((GetFileDataSize(&file) + 4) >> 2 << 2);
                ReadFileData(&file, mParamData, 0);
                DC_FlushRange(mParamData, GetFileDataSize(&file));
                fileSize = GetFileDataSize(&file);
                fileData = mParamData;
                ClearDataFile(&paramPack);
                LoadDataFileData(&paramPack, fileData, fileSize);
                mParams = (s32 *) FindDataFileEntry(&paramPack, "paramlist");
            }
            if (IsFileOpen(&file) != FALSE) {
                FS_CloseFile(&file);
            }
        } else {
            const void *data = gMissionData->mScriptData;
            u32 size = gMissionData->mScriptDataSize;
            ClearDataFile(&missionScriptPack);
            LoadDataFileData(&missionScriptPack, data, size);
            mScripts = (ScriptRecord **) FindDataFileEntry(&missionScriptPack, "table");
            mScriptCount = *(s32 *) mScripts;
            data = gMissionData->mParamData;
            size = gMissionData->mParamDataSize;
            ClearDataFile(&missionParamPack);
            LoadDataFileData(&missionParamPack, data, size);
            mParams = (s32 *) FindDataFileEntry(&missionParamPack, "paramlist");
        }
    }
    mFirst = NULL;
    mLast = NULL;
    mCount = 0;
    mFreeThreads.mFirst = NULL;
    mFreeThreads.mLast = NULL;
    mFreeThreads.mCount = 0;
    threadNo = 1;
    for (i = 0; i < threadCount; i++) {
        thread = new ScriptThread(this, threadNo++);
        AppendListNode(&mFreeThreads, thread);
    }
    for (j = 0; j < 8; j++) {
        mPokemonEntries[j] = -1;
    }
    mCaptureFlags = 0;
    mEncountTextId = 0;
    mClearMessageId = 0;
    mEncountSpeciesNo = 0;
    mCaptureSeqId = 0;
    mEncountKind = -1;
}

ScriptMgr::~ScriptMgr() {
    ScriptThread *thread;
    if (mParamData != NULL) {
        FreeBlock(mParamData);
    }
    if (mScriptData != NULL) {
        FreeBlock(mScriptData);
    }
    while (mFirst != NULL) {
        thread = RemoveLastListNode(this);
        delete thread;
    }
    while (mFreeThreads.mFirst != NULL) {
        thread = RemoveLastListNode(&mFreeThreads);
        delete thread;
    }
    gScriptMgr = NULL;
}

void ExecScriptThreads(ScriptMgr *mgr) {
    ScriptThread *thread = mgr->mFirst;
    s32 i;
    for (i = 0; i < mgr->mCount; i++) {
        if (thread->mRunByMgr == TRUE) {
            ExecScriptMgrThread(thread);
        }
        if (IsThreadAtScriptEnd(thread) != FALSE) {
            ScriptThread *finished = thread;
            thread = thread->mNext;
            StopScriptThread(mgr, finished);
        } else {
            thread = thread->mNext;
        }
    }
}

void ExecNewScriptThreads(ScriptMgr *mgr) {
    ScriptThread *thread = mgr->mFirst;
    s32 i;
    for (i = 0; i < mgr->mCount; i++) {
        if (thread->mRunByMgr == TRUE) {
            if (IsThreadAtScriptStart(thread) != FALSE) {
                ExecScriptMgrThread(thread);
            }
        }
        if (IsThreadAtScriptEnd(thread) != FALSE) {
            ScriptThread *finished = thread;
            thread = thread->mNext;
            StopScriptThread(mgr, finished);
        } else {
            thread = thread->mNext;
        }
    }
}

s32 StartPartyScriptThread(ScriptMgr *mgr, s32 scriptId, s32 partyIndex, Character *owner) {
    ScriptThread *thread = mgr->RemoveLastListNode(&mgr->mFreeThreads);
    if (thread != NULL) {
        thread->mPartyIndex = partyIndex;
        SetCharacterHandle(&thread->mOwner, owner);
        thread->mRunByMgr = TRUE;
        SetThreadScript(mgr, thread, scriptId);
        mgr->AppendListNode(mgr, thread);
    } else {
        OS_Terminate();
    }
    return thread->mThreadNo;
}
