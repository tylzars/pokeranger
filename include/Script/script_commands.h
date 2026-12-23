#pragma once

#include "types.h"
#include "Character/character_mgr.h"
#include "Character/character_handle_struct.h"
#include "Script/script_threads.h"
#include "Math/sin_cos.h"
#include "Script/map_point.h"
#include "Yakumono/yakumono_state_update.h"
#include "Message/message_window.h"
#include "memory_copy_fill_and_search.h"

class Character;
struct ScriptMgr;
struct ScriptThread;

s32 StartPartyScriptThread(ScriptMgr *mgr, s32 scriptId, s32 partyIndex, Character *owner);
void ExecNewScriptThreads(ScriptMgr *mgr);
void ExecScriptThreads(ScriptMgr *mgr);
void JumpThreadToScript(ScriptThread *thread, s32 scriptId);
BOOL IsThreadAtScriptEnd(ScriptThread *thread);
BOOL IsThreadAtScriptStart(ScriptThread *thread);
void SetThreadOwnerAndExec(ScriptThread *thread, Character *owner);
void ExecScriptMgrThread(ScriptThread *thread);

s32 GetEightWayHeading(s32 direction);
BOOL AddPokemonEntryOrReset(ScriptMgr *mgr, s32 characterId);
BOOL AddSpeciesEntry(ScriptMgr *mgr, s32 species);
void RequestListedCapture(ScriptMgr *mgr, s32 partyIndex, s32 captureMapId, s32 captureSeqId);

#include "Pokemon/move_target_view_and_spawn.h"

void ReloadSoundForBaseSeq(s32 partyIndex, s32 seqId, s32 fadeFrames);

#include "Pokemon/states_fly_away_and_circle.h"
#include "Effect/effect_spawn.h"
#include "Save/game_data.h"
#include "Weather/map_weather_layers.h"
#include "Character/control_set_wait.h"
#include "Character/character_script_remove.h"
#include "Character/character_script_set.h"
#include "Camera/map_screen_shake.h"
#include "Camera/shake_pattern_start.h"
#include "Camera/map_camera.h"
#include "Camera/map_camera_class.h"
#include "Character/character_handle_set.h"
#include "Sound/stream_and_waza_sound.h"

#include "Character/script_control_create.h"
#include "Character/move_controls_and_palette_anim.h"

struct ScriptThread;

// First opcode of the opcode table, and the opcode that runs a command named by the next byte
#define SCRIPT_OPCODE_BASE 0x80
#define SCRIPT_OPCODE_COMMAND 0x9a

// Operations of the idle and delayed script command
#define SCRIPT_IDLE_OP_SET_IDLE 0
#define SCRIPT_IDLE_OP_HAS_IDLE 1
#define SCRIPT_IDLE_OP_SET_DELAYED 2
#define SCRIPT_IDLE_OP_HAS_DELAYED 3
// Operations of the capture result command
#define CAPTURE_RESULT_POKEMON_COUNT 0
#define CAPTURE_RESULT_TIME_LIMIT 1
#define CAPTURE_RESULT_TIME_REMAINING 2
#define CAPTURE_RESULT_SPECIES_APPEARED 3
#define CAPTURE_RESULT_CAPTURED_COUNT 4
#define CAPTURE_RESULT_SPECIES_CAPTURED 5
#define CAPTURE_RESULT_MAX_AT_ONCE 6
// Operations of the capture command
#define SCRIPT_CAPTURE_ADD_POKEMON 0
#define SCRIPT_CAPTURE_START 1
#define SCRIPT_CAPTURE_ADD_FLAGS 2
#define SCRIPT_CAPTURE_ADD_SPECIES 3
#define SCRIPT_CAPTURE_ENCOUNT_TEXT 4
#define SCRIPT_CAPTURE_ENCOUNT_SPECIES 5
#define SCRIPT_CAPTURE_SEQ_ID 6
#define SCRIPT_CAPTURE_ENCOUNT_KIND 7
#define SCRIPT_CAPTURE_BLOCK_SCRIPT 8
#define SCRIPT_CAPTURE_CLEAR_MESSAGE 9
// Operations of the character script command
#define SCRIPT_CHARACTER_OP_YAKUMONO_HELP 0
#define SCRIPT_CHARACTER_OP_HELP_DONE 1
#define SCRIPT_CHARACTER_OP_TALK 2
#define SCRIPT_CHARACTER_OP_REMOVE 3
#define SCRIPT_CHARACTER_OP_WAIT 4
#define SCRIPT_CHARACTER_OP_SET 5
// Commands of the script map command
#define SCRIPT_MAP_START_ANIM 0
#define SCRIPT_MAP_STOP_ANIM 1
#define SCRIPT_MAP_RESET_FLOW_SPEED 2
#define SCRIPT_MAP_RESET_FLOW_BY_SPEED 3
#define SCRIPT_MAP_REVERSE_FLOW_AFTER_RESET 4
#define SCRIPT_MAP_REVERSE_FLOW 5
#define SCRIPT_MAP_SET_FLOW_SPEED 24
#define SCRIPT_MAP_IRIS_FADE_OUT 6
#define SCRIPT_MAP_IRIS_FADE_IN 7
#define SCRIPT_MAP_WIPE_FADE_OUT 8
#define SCRIPT_MAP_SET_SPECIAL_DISABLED 9
#define SCRIPT_MAP_SET_COLL_ENTRY_ENABLED 10
#define SCRIPT_MAP_IS_COLL_ENTRY_ENABLED 11
#define SCRIPT_MAP_CHANGE_MAP_NO_SCRIPT 12
#define SCRIPT_MAP_WAIT_IDLE 13
#define SCRIPT_MAP_IS_IDLE 14
#define SCRIPT_MAP_SET_DARK_TINT 15
#define SCRIPT_MAP_IS_DARK_TINT_ACTIVE 16
#define SCRIPT_MAP_NOP_QUERY 17
#define SCRIPT_MAP_CHANGE_MAP 18
#define SCRIPT_MAP_START_COLOR_FADE 19
#define SCRIPT_MAP_CHANGE_WITH_CHARACTER 20
#define SCRIPT_MAP_SHOW_KIRI 21
#define SCRIPT_MAP_HIDE_KIRI 22
#define SCRIPT_MAP_CHANGE_MAP_BY_ENTRY 23
#define SCRIPT_MAP_SET_BLACK_COVER 25
// Kiri colors of the show and hide commands
#define SCRIPT_KIRI_WHITE 0
#define SCRIPT_KIRI_BLACK 1
// Commands of the script sound command
#define SCRIPT_SOUND_START_SEQ 0
#define SCRIPT_SOUND_RELOAD_BASE_SEQ 1
#define SCRIPT_SOUND_STOP_SEQ 2
#define SCRIPT_SOUND_PLAY_FGM 3
#define SCRIPT_SOUND_STOP_FGM 4
#define SCRIPT_SOUND_SET_OVERRIDE_SEQ 5
#define SCRIPT_SOUND_CLEAR_OVERRIDE_SEQ 6
#define SCRIPT_SOUND_CLEAR_OVERRIDE_FADE 10
#define SCRIPT_SOUND_START_SEQ_FADE 7
#define SCRIPT_SOUND_RELOAD_BASE_SEQ_FADE 8
#define SCRIPT_SOUND_START_OR_RELOAD_SEQ 9
#define SCRIPT_SOUND_UNLOAD_FROM_KIND2 11
#define SCRIPT_SOUND_SET_FGM_POINT_VOLUME 12
#define SCRIPT_SOUND_ADD_SCRIPT_FGM 13
#define SCRIPT_SOUND_STOP_SCRIPT_FGM 14
// Commands of the script command on one character
#define SCRIPT_TARGET_EXISTS 3
#define SCRIPT_TARGET_ENABLE_LEADER_ANIM 4
#define SCRIPT_TARGET_DISABLE_LEADER_ANIM 5
#define SCRIPT_TARGET_ENABLE_ANIM 6
#define SCRIPT_TARGET_DISABLE_ANIM 7
#define SCRIPT_TARGET_RESUME_ANIM 8
#define SCRIPT_TARGET_PAUSE_ANIM 9
#define SCRIPT_TARGET_SET_ALWAYS_ON_SCREEN 10
#define SCRIPT_TARGET_JOIN_PARTY 11
#define SCRIPT_TARGET_GET_PLAYER_KIND 12
#define SCRIPT_TARGET_DISABLE_MAP_TINT 13
#define SCRIPT_TARGET_ENABLE_MAP_TINT 14
#define SCRIPT_TARGET_SET_REMOVABLE 15
#define SCRIPT_TARGET_CLEAR_REMOVABLE 16
#define SCRIPT_TARGET_GET_DISTANCE 17
#define SCRIPT_TARGET_SET_SHOWN_ON_MAP 18
#define SCRIPT_TARGET_IS_SHOWN_ON_MAP 19
#define SCRIPT_TARGET_SET_MAP_ICON7 20
#define SCRIPT_TARGET_HAS_MAP_ICON7 21
#define SCRIPT_TARGET_START_FIRST_REACTION 22
#define SCRIPT_TARGET_START_REACTION 28
#define SCRIPT_TARGET_SET_HEIGHT 23
#define SCRIPT_TARGET_FORCE_LEAVE 24
#define SCRIPT_TARGET_FORCE_LEAVE_EFFECT 25
#define SCRIPT_TARGET_WAIT_FORCE_LEAVE 26
#define SCRIPT_TARGET_REMOVE_FOLLOWERS 27
#define SCRIPT_TARGET_WAIT_MOVE_TO_POINT 29
#define SCRIPT_TARGET_START_YAKUMONO_ANIM 30
// WAIT_ANIM_UNFINISHED repeats while the animation is finished
#define SCRIPT_TARGET_WAIT_ANIM_UNFINISHED 31
#define SCRIPT_TARGET_RUN_TO_MAP_POINT 32
#define SCRIPT_TARGET_SET_MESSAGES_DISABLED 33
#define SCRIPT_TARGET_SET_AUTO_REACT_OFF 34
// Commands of the script competition command
#define SCRIPT_COMPE_GET_TIME_UP 0
#define SCRIPT_COMPE_GET_SCORE 1
#define SCRIPT_COMPE_CLEAR_AND_COUNT_SPECIES 2
#define SCRIPT_COMPE_COUNT_FLAG_ONLY 3
#define SCRIPT_COMPE_CANCEL 4
#define SCRIPT_COMPE_GET_CANCELLED 5
#define SCRIPT_COMPE_GET_KNOCKED_OUT 6
#define SCRIPT_COMPE_GET_CAPTURE_COUNT 7
// Commands of the script obtained items command
#define SCRIPT_ITEMS_FIND_PENDING 0
#define SCRIPT_ITEMS_COUNT 1
#define SCRIPT_ITEMS_OBTAIN_PENDING 2
// Commands of the script Pokemon command
#define SCRIPT_POKEMON_JUMP_AHEAD 0
#define SCRIPT_POKEMON_FALL 1
#define SCRIPT_POKEMON_NOT_IN_FALL_OR_JUMP 4
#define SCRIPT_POKEMON_SPAWN 5
#define SCRIPT_POKEMON_MAKE_FOLLOWER 6
#define SCRIPT_POKEMON_START_ACTION 7
#define SCRIPT_POKEMON_IS_STEERED 8
#define SCRIPT_POKEMON_RUN_FOLLOWERS 9
#define SCRIPT_POKEMON_RETURN_FOLLOWERS 10
#define SCRIPT_POKEMON_WAIT_FOLLOWERS 11
#define SCRIPT_POKEMON_RECALL_FOLLOWERS 12
// Which two places the script midpoint command takes
#define SCRIPT_MIDPOINT_CHARACTERS 0
#define SCRIPT_MIDPOINT_MAP_POINTS 1
// Color of a party map color fade
#define MAP_COLOR_FADE_BLACK 0
#define MAP_COLOR_FADE_WHITE 1
#define MAP_COLOR_FADE_GRAY 2
// Screens a script can request
#define SCRIPT_MODE_CHECK_SYSTEM 0
#define SCRIPT_MODE_NAMESELECT 1
#define SCRIPT_MODE_LETTER 2
#define SCRIPT_MODE_TRAVEL 3
#define SCRIPT_MODE_STAFFROLL 4
typedef void (ScriptThread::*ScriptOpcodeFunc)();
typedef s32 (ScriptThread::*ScriptStepFunc)(s32 step);

extern ScriptOpcodeFunc gScriptOpcodeTable[32];
extern ScriptStepFunc gScriptCommandTable[234];

s32 CallScriptCommand(ScriptThread *thread, s32 step);
u32 ReadScriptWord(ScriptThread *thread);
u32 ReadScriptHalf(ScriptThread *thread);
u32 ReadScriptByte(ScriptThread *thread);
void ExecScriptThread(ScriptThread *thread);
void ExecScriptThreadWrapper(ScriptThread *thread);
s32 GetEighthTurnHeading(s32 eighth);
void SetPartyMembersFlag(s32 party, s32 enable);
s32 GetScriptPlayStat(s32 stat);
void RequestScriptMode(s32 request, s32 party);
void StartPartyMapColorFade(s32 party, s32 color, s32 frames);
s32 GetListYakumonoIndex(s32 listIndex);
s32 GetSpeciesNo(s32 pokemonId);

#include "Character/script_control_and_microphone.h"
