#include "Field/field_mode.h"
#include "Save/game_data.h"
#include "Player/player_data.h"
#include "Script/script_commands.h"
#include "Mission/mission_state.h"
#include "Yakumono/map_object_records.h"
#include "Map/map.h"
#include "Mission/mission_data_and_triggers.h"
#include "File/data_file_cache.h"
#include "Graphics/texture_vram_mgr.h"
#include "Graphics/vblank_interrupt.h"
#include "Sound/sound_mgr.h"
#include "Runtime/array_runtime.h"
#include "Sound/stream_and_waza_sound.h"
#include "Menu/menu_screens.h"
#include "Message/msg_window_and_script.h"
#include "Message/text_printer.h"
#include "Graphics/screen_fade.h"
#include "Graphics/call_queue.h"
#include "Memory/region_allocator.h"
#include "Memory/range_allocator.h"
#include "Mode/mode_mgr_classes.h"
#include "Mode/mode_bank.h"
#include "Map/map_bg.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "display_mode_and_brightness.h"
#include "Mission/mission_file_load.h"
#include "Map/map_special.h"
#include "Effect/flying_effect.h"
#include "Yakumono/yakumono.h"
#include "Script/map_point_position.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Script/map_point.h"
#include "Player/player_states_and_movement.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Character/character_talk.h"
#include "Character/character_script_remove.h"
#include "Mode/sound_mgr_and_game.h"
#include "Sprite/billboard.h"
#include "Input/tp_target_mgr.h"
#include "Player/player.h"
#include "Message/message_window_show_close.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Sprite/billboard_and_telop.h"
#include "Message/message_window.h"
#include "Map/map_base_and_mgr_parts.h"
#include "File/compressible_file.h"
#include "Message/message_bitmap.h"
#include "Mode/game.h"
#include "Camera/map_camera.h"
#include "Camera/map_camera_class.h"
#include "Collision/map_collision.h"
#include "Pokemon/pokemon_data.h"
#include "Math/vector_arithmetic.h"
#include "Math/vector_length_xz.h"
#include "Character/character_handle.h"
#include "Mission/mission_variables.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Save/play_stats.h"
#include "Character/control_remove.h"
#include "fixed_arctangent.h"
#include "Menu/hp_gauge.h"
#include "Trial/trial.h"
#include "Character/character_handle_queries.h"
#include "Character/control_set_wait_all_and_moves.h"
#include "Math/arc_cosine.h"
#include "Math/vector_resize.h"
#include "Player/player_timers_and_step_effects.h"
#include "Weather/smoke_starts.h"
#include "Character/character_mgr.h"
#include "Character/control_remove_all.h"
#include "Character/outline_and_character_defaults.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/spawn_slot.h"
#include "Character/script_control_create.h"
#include "Input/demo_pen_script.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "registers.h"
#include "Character/control_set_wait.h"
#include "Capture/time_bonus_numbers.h"
#include "Map/map_data.h"
#include "Map/dragon_fire_71_and_arrows.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_emitter.h"
#include "Yakumono/yakumono_reactions.h"
#include "Item/item.h"
#include "Math/random.h"
#include "Map/map_arrows.h"
#include "Message/message_text_mgr.h"
#include "Save/save_store.h"
#include "Memory/heap_setting_exchange.h"
#include "Character/character_handle_struct.h"
#include "Memory/heap_mgr.h"
#include "Mode/game_main_loop.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Pokemon/waza_icon_count.h"
#include "Pokemon/pokemon.h"
#include "Graphics/line_scroll_mgr.h"
#include "Weather/map_weather_and_scroll_paths.h"
#include "Weather/map_weather_layers.h"
#include "Collision/cell_collision_and_radius.h"
#include "Character/character_visibility.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Character/character_move_input.h"
#include "Graphics/shadow_mgr_class.h"
#include "Sprite/character_and_billboard.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Camera/camera.h"
#include "file_open_read_and_seek.h"
#include "Player/player_state_update.h"
#include "File/data_file_load.h"
#include "Character/character_destructors.h"
#include "Pokemon/hit_rate.h"

// ModeField.mState: build the field from the save data or a new mission
#define MODE_FIELD_STATE_LOAD 1
// ModeField.mState: build the field for the next mission
#define MODE_FIELD_STATE_RELOAD 2
// ModeField.mState: the field is running
#define MODE_FIELD_STATE_PLAY 3
// ModeField.mState: wait for the main screen fade, then stop
#define MODE_FIELD_STATE_FADE_OUT 4
// ModeField.mState: the load failed, run the save steps
#define MODE_FIELD_STATE_LOAD_ERROR 5
// ModeField.mSaveStep: start writing the save block
#define MODE_FIELD_SAVE_STEP_WRITE 100
// ModeField.mSaveStep: wait for the write to end
#define MODE_FIELD_SAVE_STEP_WAIT_WRITE 160
// ModeField.mSaveStep: read the save data back and apply it
#define MODE_FIELD_SAVE_STEP_READ_BACK 161
// ModeField.mSaveStep: close the message and fade out
#define MODE_FIELD_SAVE_STEP_CLOSE 162
// ModeField.mSaveStep: wait for the fade, then leave
#define MODE_FIELD_SAVE_STEP_WAIT_FADE 163
// ModeField.mSaveStep: show the message for a failed load
#define MODE_FIELD_SAVE_STEP_READ_ERROR 240
// ModeField.mSaveStep: show the message for a failed write
#define MODE_FIELD_SAVE_STEP_WRITE_ERROR 250
// ModeField.mSaveStep: nothing further runs
#define MODE_FIELD_SAVE_STEP_END 255
// FieldPlayer.mHelpState: no help action
#define FIELD_HELP_IDLE 0
// FieldPlayer.mHelpState: the helpers are ready, open the choice
#define FIELD_HELP_PREPARE 1
// FieldPlayer.mHelpState: wait for the answer
#define FIELD_HELP_ASK 2
// FieldPlayer.mHelpState: start the action of the object
#define FIELD_HELP_ACCEPTED 3
// FieldPlayer.mHelpState: release the helpers
#define FIELD_HELP_CANCELLED 4
// FieldPlayer.mHelpState: helpers start after their delays
#define FIELD_HELP_ACTING 5
// FieldPlayer.mHelpState: finish early once the object is done
#define FIELD_HELP_WAIT_DONE 6
// FieldPlayer.mHelpState: wait for the message, then give back control
#define FIELD_HELP_MESSAGE 7
// FieldPlayer.mHelpState: wait for the camera
#define FIELD_HELP_CAMERA_BACK 8
// FieldPlayer.mHelpState: wait for the helpers to leave
#define FIELD_HELP_LEAVE 9
// FieldPlayer.mHelpState: reset the help action
#define FIELD_HELP_END 10
// FieldPlayer.mHelpState: short pause before the next one
#define FIELD_HELP_COOLDOWN 11
// FieldPlayer.mHelpState: wait for the member to arrive
#define FIELD_HELP_JUMP_ONE_APPROACH 12
// FieldPlayer.mHelpState: wait for the player to arrive
#define FIELD_HELP_JUMP_ONE_WAIT_PLAYER 13
// FieldPlayer.mHelpState: wait for the object, then jump
#define FIELD_HELP_JUMP_ONE_WAIT_OBJECT 14
// FieldPlayer.mHelpState: one character jumping
#define FIELD_HELP_JUMP_ONE 15
// FieldPlayer.mHelpState: wait for the member to arrive
#define FIELD_HELP_JUMP_TWO_APPROACH 16
// FieldPlayer.mHelpState: wait for member and player
#define FIELD_HELP_JUMP_TWO_WAIT 17
// FieldPlayer.mHelpState: member and player jumping
#define FIELD_HELP_JUMP_TWO 18
// FieldPlayer.mState: does nothing
#define FIELD_PLAYER_STATE_STOPPED 0
// FieldPlayer.mState: takes input and serves requests
#define FIELD_PLAYER_STATE_IDLE 1
// FieldPlayer.mState: turns input back on, then idle
#define FIELD_PLAYER_STATE_RESUME 2
// FieldPlayer.mState: members leave while a message shows
#define FIELD_PLAYER_STATE_LEAVE_MESSAGE 4
// FieldPlayer.mState: turn input back on after members left
#define FIELD_PLAYER_STATE_LEAVE_END 5
// FieldPlayer.mState: wait for the removed member to leave
#define FIELD_PLAYER_STATE_REMOVE_MEMBER 6
// FieldPlayer.mState: create the map of the other members
#define FIELD_PLAYER_STATE_PARTY_MAP_CREATE 7
// FieldPlayer.mState: start the party map
#define FIELD_PLAYER_STATE_PARTY_MAP_START 8
// FieldPlayer.mState: wait for the party map, then fade out
#define FIELD_PLAYER_STATE_PARTY_MAP_WAIT 9
// FieldPlayer.mState: delete the party map
#define FIELD_PLAYER_STATE_PARTY_MAP_DELETE 10
// FieldPlayer.mState: start the encounter wipe once faded
#define FIELD_PLAYER_STATE_CAPTURE_PREPARE 13
// FieldPlayer.mState: run the encounter wipe
#define FIELD_PLAYER_STATE_ENCOUNT_WIPE 14
// FieldPlayer.mState: open the capture screen
#define FIELD_PLAYER_STATE_CAPTURE_START 15
// FieldPlayer.mState: run the capture
#define FIELD_PLAYER_STATE_CAPTURE 16
// FieldPlayer.mState: fade out after capture result 0
#define FIELD_PLAYER_STATE_RESULT0_FADE 17
// FieldPlayer.mState: fade both screens out of the capture
#define FIELD_PLAYER_STATE_CAPTURE_CLOSE_FADE 18
// FieldPlayer.mState: slow fade with no revive left
#define FIELD_PLAYER_STATE_KNOCKOUT_FADE 19
// FieldPlayer.mState: leave a capture ended on request
#define FIELD_PLAYER_STATE_CAPTURE_ENDED_FADE 20
// FieldPlayer.mState: wait for the capture to finish
#define FIELD_PLAYER_STATE_CAPTURE_END_WAIT 27
// FieldPlayer.mState: show the next new Pokemon
#define FIELD_PLAYER_STATE_NEW_POKEMON_SHOW 28
// FieldPlayer.mState: message about the new Pokemon
#define FIELD_PLAYER_STATE_NEW_POKEMON_MESSAGE 29
// FieldPlayer.mState: apply the result and delete the capture map
#define FIELD_PLAYER_STATE_CAPTURE_APPLY 30
// FieldPlayer.mState: return to the field
#define FIELD_PLAYER_STATE_CAPTURE_RETURN 31
// FieldPlayer.mState: menu opened for a party over the limit
#define FIELD_PLAYER_STATE_LIMIT_MENU 34
// FieldPlayer.mState: wait for members to leave, then check
#define FIELD_PLAYER_STATE_LIMIT_LEAVE_WAIT 35
// FieldPlayer.mState: test the party against the limit
#define FIELD_PLAYER_STATE_CHECK_LIMIT 36
// FieldPlayer.mState: no revive left: release members, read the save, ask how to go on
#define FIELD_PLAYER_STATE_KNOCKED_OUT 39
// FieldPlayer.mState: message and fade before the restart script
#define FIELD_PLAYER_STATE_RESTART 41
// FieldPlayer.mState: the restart script runs
#define FIELD_PLAYER_STATE_RESTART_SCRIPT 42
// FieldPlayer.mState: followers run to the player before the map change
#define FIELD_PLAYER_STATE_EXIT_FOLLOWERS 43
// FieldPlayer.mState: fade out and release the old map
#define FIELD_PLAYER_STATE_MAP_CHANGE_FADE 44
// FieldPlayer.mState: no map, wait for a load request
#define FIELD_PLAYER_STATE_MAP_RELEASED 45
// FieldPlayer.mState: create the next map
#define FIELD_PLAYER_STATE_MAP_LOAD 46
// FieldPlayer.mState: fade in and start the entry script
#define FIELD_PLAYER_STATE_MAP_ARRIVE 47
// FieldPlayer.mState: wait for fade and followers
#define FIELD_PLAYER_STATE_MAP_ARRIVE_WAIT 48
// FieldPlayer.mState: message before a change that releases members
#define FIELD_PLAYER_STATE_MAP_CHANGE_MESSAGE 49
// FieldPlayer.mState: wait for the yes or no answer
#define FIELD_PLAYER_STATE_MAP_CHANGE_ANSWER 50
// FieldPlayer.mState: release the members one by one
#define FIELD_PLAYER_STATE_MAP_CHANGE_DISMISS 51
// FieldPlayer.mState: walk forward and drop the map change
#define FIELD_PLAYER_STATE_MAP_CHANGE_DECLINED 52
// FieldPlayer.mState: wait for the player being carried
#define FIELD_PLAYER_STATE_CARRY_WAIT 53
// FieldPlayer.mState: turn the talkers to each other
#define FIELD_PLAYER_STATE_TALK_TURN 54
// FieldPlayer.mState: wait for the talk message
#define FIELD_PLAYER_STATE_TALK_MESSAGE 55
// FieldPlayer.mState: show one queued message pair
#define FIELD_PLAYER_STATE_PAIR_MESSAGE 56
// FieldPlayer.mState: the player menu is open
#define FIELD_PLAYER_STATE_MENU 57
// FieldPlayer.mState: ask about a member
#define FIELD_PLAYER_STATE_MEMBER_ASK_MESSAGE 58
// FieldPlayer.mState: wait for the answer
#define FIELD_PLAYER_STATE_MEMBER_ASK_ANSWER 59
// FieldPlayer.mState: wait after the answer was yes
#define FIELD_PLAYER_STATE_MEMBER_ASK_WAIT 60
// FieldPlayer.mState: message before the action of one member
#define FIELD_PLAYER_STATE_SOLO_MESSAGE 61
// FieldPlayer.mState: wait for the answer and set up the action
#define FIELD_PLAYER_STATE_SOLO_ANSWER 62
// FieldPlayer.mState: wait for the member and the camera
#define FIELD_PLAYER_STATE_SOLO_CAMERA 63
// FieldPlayer.mState: run the action of the member
#define FIELD_PLAYER_STATE_SOLO_ACTION 64
// FieldPlayer.mState: wait for the camera, then show the message about the member
#define FIELD_PLAYER_STATE_SOLO_CAMERA_BACK 65
// FieldPlayer.mState: the used member leaves
#define FIELD_PLAYER_STATE_SOLO_LEAVE 66
// FieldPlayer.mState: the member takes the player to another map
#define FIELD_PLAYER_STATE_SOLO_CARRY 67
// FieldPlayer.mState: wait for the player
#define FIELD_PLAYER_STATE_SOLO_CARRY_WAIT 68
// FieldPlayer.mState: run the trial wipe, or wait for the fade and aim the camera
#define FIELD_PLAYER_STATE_TRIAL_PREPARE 69
// FieldPlayer.mState: wait for both screens to fade in
#define FIELD_PLAYER_STATE_TRIAL_FADE_IN 70
// FieldPlayer.mState: run the trial
#define FIELD_PLAYER_STATE_TRIAL 71
// FieldPlayer.mState: delete the trial and start the next one
#define FIELD_PLAYER_STATE_TRIAL_NEXT 72
// FieldPlayer.mState: delete the trial and return
#define FIELD_PLAYER_STATE_TRIAL_END 73
// FieldPlayer.mState: wait to show the countdown
#define FIELD_PLAYER_STATE_COMPE_START_WAIT 74
// FieldPlayer.mState: wait for the countdown
#define FIELD_PLAYER_STATE_COMPE_COUNTDOWN 75
// FieldPlayer.mState: the time ran out: record the score
#define FIELD_PLAYER_STATE_COMPE_TIME_UP 76
// FieldPlayer.mState: ask whether to quit
#define FIELD_PLAYER_STATE_COMPE_QUIT_ASK 77
// FieldPlayer.mState: show the mission clear telop
#define FIELD_PLAYER_STATE_MISSION_CLEAR 78
// FieldPlayer.mState: run the queued effect, then the classup telop
#define FIELD_PLAYER_STATE_CLASSUP 79
// FieldPlayer.mState: show the item beside the player
#define FIELD_PLAYER_STATE_ITEM 81
// FieldPlayer.mState: prepare the save
#define FIELD_PLAYER_STATE_SAVE_START 82
// FieldPlayer.mState: write the save files
#define FIELD_PLAYER_STATE_SAVE_WRITE 83
// FieldPlayer.mState: wait for the write
#define FIELD_PLAYER_STATE_SAVE_WAIT 84
// FieldPlayer.mState: message after a failed write, or a failed read before one
#define FIELD_PLAYER_STATE_SAVE_ERROR 85
// FieldPlayer.mState: message after a failed read
#define FIELD_PLAYER_STATE_READ_ERROR 86
// FieldPlayer.mState: message after a save that ends play
#define FIELD_PLAYER_STATE_SAVE_END_MESSAGE 87
// FieldPlayer.mState: freeze the player before the reload
#define FIELD_PLAYER_STATE_RELOAD_START 88
// FieldPlayer.mState: build the save data and apply it again
#define FIELD_PLAYER_STATE_RELOAD 89
// FieldPlayer.mState: wait for the fade, then leave
#define FIELD_PLAYER_STATE_RELOAD_END 90
// FieldPlayer.mState: followers run back and are recalled
#define FIELD_PLAYER_STATE_RECALL 92
// FieldPlayer.mStep: answer yes, then count to the END value
#define FIELD_PLAYER_STEP_YES 0x3e8
#define FIELD_PLAYER_STEP_YES_END 0x424
// FieldPlayer.mStep: answer no, then count to the END value
#define FIELD_PLAYER_STEP_NO 0x7d0
#define FIELD_PLAYER_STEP_NO_END 0x80c
// FieldPlayer.mStep in the mission clear state: bits for what has finished
#define FIELD_CLEAR_STEP_TELOP_DONE 16
#define FIELD_CLEAR_STEP_SOUND_DONE 0x100
// FieldPlayer.mTelopStep: no telop requested
#define FIELD_TELOP_IDLE 0
// FieldPlayer.mTelopStep: fade out the music and the map sounds
#define FIELD_TELOP_START 1
// FieldPlayer.mTelopStep: show the telop
#define FIELD_TELOP_SHOW 30
// FieldPlayer.mTelopStep: wait for the telop and its sound
#define FIELD_TELOP_WAIT 40
// FieldPlayer.mTelopStep: from here the fade back starts
#define FIELD_TELOP_END 70
// Telop numbers passed to StartScreenTelop
#define TELOP_ID_NONE 0
#define TELOP_ID_COUNTDOWN 1
#define TELOP_ID_TIME_UP 5
#define TELOP_ID_MISSION_CLEAR 6
#define TELOP_ID_CLASSUP 7
// Field action numbers: one member jumps to the object
#define FIELD_ACTION_JUMP_ONE 13
// Field action numbers: member and player jump
#define FIELD_ACTION_JUMP_TWO 14
// Field action numbers: line scroll wave
#define FIELD_ACTION_LINE_WAVE 18
// Field action numbers: white circle from the member
#define FIELD_ACTION_WHITE_CIRCLE 23
// Field action numbers: take the player to another map
#define FIELD_ACTION_CARRY 29
// Field action numbers: refill the HP
#define FIELD_ACTION_HEAL 30
// Frames of a compe, by the map
#define FIELD_COMPE_FRAME_COUNT 0x4650
#define FIELD_COMPE_SHORT_FRAME_COUNT 0x2a30
// Sizes of the FieldPlayer arrays
#define FIELD_HELPER_MAX 6
#define FIELD_LEAVING_MAX 8
#define FIELD_QUEUED_SCRIPT_MAX 4
// FieldPlayer.mSaveKind: resume play after the save
#define FIELD_SAVE_RESUME 0
// FieldPlayer.mSaveKind: end play after the save
#define FIELD_SAVE_END 1
static const u8 gBlackColor[4] = {0, 0, 0, 0};
static s32 gMenuPauseDelayFrameCount = 10;
static s32 gPokemonChangePauseFrameCount = 3;
static s32 gMenuPauseFrameCount = 5;
static char gStandObjDescName[] = "standObjDesc";
static const EncountWipeNames gEncountWipeNames = {{"wipe/encount.dat", "wipe/encount2.dat", "wipe/encount3.dat"}};
static u16 gFieldSaveFrames;
static s32 gHelpMessageIndex;
static s32 gPokemonChangePauseDelayFrameCount;

// Stores the arguments that the request kind uses; always TRUE.
BOOL ModeField::RequestMenu(s32 request, s32 requestArg1, s32 requestArg2, s32 flag) {
    mMenuRequest = request;
    switch (request) {
        case FIELD_MENU_REQUEST_POKEMON_CHANGE:
        case FIELD_MENU_REQUEST_POKEMON:
        case FIELD_MENU_REQUEST_HIDDEN_POKEMON:
        case FIELD_MENU_REQUEST_PARTY_POKEMON:
        case FIELD_MENU_REQUEST_YAKUMONO:
            mMenuRequestSpecies = requestArg1;
            mMenuRequestNoInKind = requestArg2;
            break;
        case FIELD_MENU_REQUEST_PLAYER:
        case FIELD_MENU_REQUEST_POKEMON_FROM_MAP:
            mMenuRequestPos[0] = requestArg1;
            mMenuRequestPos[1] = requestArg2;
            mMenuRequestPokeIconOnly = flag != 0 ? 1 : 0;
            break;
    }
    return TRUE;
}

// Runs each frame: hands a waiting request to the menu screen and pauses the game for it.
void ModeField::UpdateMenuRequest() {
    u8 pauseOrIconOnly;
    if (mMenuRequestTimer != 0) {
        mMenuRequestTimer--;
        return;
    }
    if (mMenuRequest == FIELD_MENU_REQUEST_NONE) {
        return;
    }
    pauseOrIconOnly = 0;
    switch (mMenuRequest) {
        case FIELD_MENU_REQUEST_POKEMON:
            RequestDetailMenuIfAllowed(gMenuMgr, MENU_KIND_POKEMON_TAP, mMenuRequestSpecies, mMenuRequestNoInKind, 0);
            pauseOrIconOnly = 1;
            break;
        case FIELD_MENU_REQUEST_HIDDEN_POKEMON:
            RequestDetailMenuIfAllowed(gMenuMgr, MENU_KIND_POKEMON_TAP, mMenuRequestSpecies, mMenuRequestNoInKind, 1);
            pauseOrIconOnly = 1;
            break;
        case FIELD_MENU_REQUEST_PARTY_POKEMON:
            RequestDetailMenuIfAllowed(gMenuMgr, MENU_KIND_POKEMON_TAP_PARTY, mMenuRequestSpecies, mMenuRequestNoInKind,
                                       0);
            pauseOrIconOnly = 1;
            break;
        case FIELD_MENU_REQUEST_YAKUMONO:
            RequestDetailMenuIfAllowed(gMenuMgr, MENU_KIND_YAKUMONO, mMenuRequestSpecies, mMenuRequestNoInKind, 0);
            pauseOrIconOnly = 1;
            break;
        case 1:
        case FIELD_MENU_REQUEST_CLOSE:
            CloseMenuToMap(gMenuMgr);
            pauseOrIconOnly = 1;
            break;
        case FIELD_MENU_REQUEST_PLAYER_NO_MENU:
            RequestMenuByKind(gMenuMgr, MENU_KIND_PLAYER_NO_MENU, 0x80, 0x60, 0);
            pauseOrIconOnly = 1;
            break;
        case FIELD_MENU_REQUEST_PLAYER:
            if (mMenuRequestPokeIconOnly != 0) {
                pauseOrIconOnly = 1;
            }
            RequestMenuByKind(gMenuMgr, MENU_KIND_PLAYER, mMenuRequestPos[0], mMenuRequestPos[1], pauseOrIconOnly);
            pauseOrIconOnly = 1;
            break;
        case FIELD_MENU_REQUEST_POKEMON_FROM_MAP:
            RequestMenuByKind(gMenuMgr, MENU_KIND_POKEMON_FROM_MAP, mMenuRequestPos[0], mMenuRequestPos[1], 0);
            pauseOrIconOnly = 1;
            break;
        case FIELD_MENU_REQUEST_POKEMON_CHANGE: {
            s32 noInKind = mMenuRequestNoInKind;
            s32 species = mMenuRequestSpecies;
            MenuBase *menu = gMenuMgr->mMenu;
            if (menu != NULL) {
                menu->RequestMenuPokemonChange(species, noInKind);
            }
            s32 pauseFrameCount = gPokemonChangePauseFrameCount;
            s32 pauseDelayFrameCount = gPokemonChangePauseDelayFrameCount;
            ModeMgr *modeMgr = gModeMgr;
            if (pauseDelayFrameCount == 0) {
                modeMgr->mPauseDelayTimer = 0;
                modeMgr->mPauseTimer = pauseFrameCount;
            } else {
                modeMgr->mPauseDelayTimer = pauseDelayFrameCount;
                modeMgr->mPendingPauseFrameCount = pauseFrameCount;
            }
            break;
        }
    }
    mMenuRequest = FIELD_MENU_REQUEST_NONE;
    mMenuRequestTimer = 20;
    if (pauseOrIconOnly != 0) {
        s32 pauseFrameCount = gMenuPauseFrameCount;
        s32 pauseDelayFrameCount = gMenuPauseDelayFrameCount;
        ModeMgr *modeMgr = gModeMgr;
        if (pauseDelayFrameCount == 0) {
            modeMgr->mPauseDelayTimer = 0;
            modeMgr->mPauseTimer = pauseFrameCount;
        } else {
            modeMgr->mPauseDelayTimer = pauseDelayFrameCount;
            modeMgr->mPendingPauseFrameCount = pauseFrameCount;
        }
    }
}

BOOL ModeField::IsMenuRequestDone() {
    if (mMenuRequestTimer == 0 && mMenuRequest == FIELD_MENU_REQUEST_NONE) {
        return TRUE;
    }
    return FALSE;
}

void ModeFieldVBlank() {
    if (gBgAffineMgr != NULL) {
        gBgAffineMgr->CopyNextToCurrent();
    }
    IRQ_CHECK_FLAGS |= 1;
}

// Sets up video memory, both screens and the frame interrupt for the field.
ModeFieldInit::ModeFieldInit() {
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 3);
    SetBgBank(*this, 12);
    SetTexPlttBank(*this, 32);
    SetObjBank(*this, 16);
    SetBgExtPlttBank(*this, 64);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 5, 1);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    SetMainVisiblePlanes(31);
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG0_PRIORITY, 2);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 8, 16, 16);
    G2x_SetBlendAlpha_(&reg_G2_BLDCNT, 1, 12, 16, 16);
    gCallQueue->QueueCallFiveArgs(QUEUED_CALL_SET_MAIN_BG1_CONTROL, 0, 0, 0, 2, 0);
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG1_PRIORITY, 1);
    gCallQueue->QueueCallFourArgs(0x4c, 2, 0, 1, 4);
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, 1);
    gCallQueue->QueueCallFourArgs(0x52, 2, 0, 5, 8);
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG3_PRIORITY, 2);
    ResetVramHeaps(gTextureVramMgr, 0x40000, 0x4000);
    SetRegionRangesEx(gRegionAllocator, 0, 0, 0x8000, 0x10000, 0x10000, 0x20000, 0x20000, 0x40000, 0, 0x8000, 0, 0x8000,
                      0, 0x8000, 0, 0x8000);
    ResetRanges(gRangeAllocator);
    SetIntrHandler(1, ModeFieldVBlank);
    SetSubBgBank(*this, 128);
    SetSubObjBank(*this, 256);
    GXS_SetGraphicsMode(0);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1700;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffcfffef) | 0x10;
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0xc00;
    reg_G2S_DB_BG0CNT &= ~3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4d00;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0xf00;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
}

ModeField::ModeField()
    : mMissionState(0), mMenuOpenMode(0), mCurrentSoundSeqId(-0x10000), mBaseSoundSeqId(-0x10000),
      mOverrideSoundSeqId(-0x10000), mHoldBaseSoundSeq(0), mMapFrozen(0), mMapUpdateFrozen(0), mExitRequested(0),
      mMessagesDisabled(0), mTouchDragDisabled(0), mMenuSaveEnabled(1), mHpGaugeHidden(0), mHpGaugeHideRequested(0),
      mHpGaugeHideRequestedByFreeze(0), mHpGaugeShowRequested(0), mHpGaugeEnabled(0), mHpGaugeShowNowRequested(0),
      mHpGaugeShowTimer(0), mFreezeFlags(0), mSaveData(0), mTelop(0) {
    s32 *gameDataWords = &gGameData->mUnk_7448;
    gameDataWords[0] = gameDataWords[6];
    gameDataWords[1] = gameDataWords[7];
    mMenuMgr = new MenuMgr();
    SetMenuStatus(&gGameData->mParties[0]);
    mMenuRequest = FIELD_MENU_REQUEST_NONE;
    mMenuRequestTimer = 0;
    LoadDefaultMsgWindowKind(&mMsgWindowMgr);
    mPlayers[0] = 0;
    StopStream(gStreamSound, 0);
    gStreamSoundVolumeFollowsFade = 1;
    gWazaVolumeFollowsFade = 1;
    mState = MODE_FIELD_STATE_LOAD;
}

ModeField::~ModeField() {
    MissionState *missionState;
    delete mMenuMgr;
    missionState = mMissionState;
    if (missionState != 0) {
        delete missionState;
    }
    UnloadMissionFile(gMissionData);
    ReleasePlayers();
    RemoveUnusedDataFiles(GetDataFileCache());
    FreeAllReleasedVramRefs(gTextureVramMgr);
    SetIntrHandler(1, 0);
    gStreamSoundVolumeFollowsFade = 0;
    gWazaVolumeFollowsFade = 0;
}

TouchLine::~TouchLine() {}

void ModeField::FillSaveData(SaveData *saveData) {
    FieldPlayer *player = mPlayers[gGameData->mLocalPlayerIndex];
    s16 missionId;
    MissionData *missionData;
    s32 scenarioNameId = 0;
    saveData->mUnk_0003 = 0;
    missionData = *((MissionData *volatile *) (&gMissionData));
    missionId = missionData->mMissionId;
    if (missionId >= 0x1000) {
        s32 i = missionId - 0x1000;
        if (i < 0) {
            i = 0;
        }
        scenarioNameId = missionData->mScenarioList[i].mScenarioNameId;
    }
    if (scenarioNameId > 0) {
        saveData->mScenarioNameId = scenarioNameId;
        saveData->mMapNameId = 0;
    } else {
        saveData->mScenarioNameId = 0;
        saveData->mMapNameId = player->mMap->mParams->mNameTextIndex;
    }
    saveData->mSoundSeqs.mIsWritten = 1;
    saveData->mSoundSeqs.mSoundSeqId = mCurrentSoundSeqId;
    saveData->mSoundSeqs.mBaseSoundSeqId = mBaseSoundSeqId;
    saveData->mSoundSeqs.mOverrideSoundSeqId = mOverrideSoundSeqId;
    saveData->mSoundSeqs.mMenuSaveEnabled = mMenuSaveEnabled;
    mPlayers[0]->StoreScriptFields(saveData);
    if (mMissionState != 0) {
        SaveMissionState(mMissionState, saveData);
    }
    CopyOutMapObjectRecords(mMapObjectRecords.mRecords, saveData);
    SaveMapRandomValue(&mMapMgr, saveData);
}

void ModeField::RequestMission(s32 missionId, s32 missionInfoIndex) {
    NewMissionRequest request;
    GameData *gameData;
    gMissionData->mRequestedId = missionId;
    new (&request) NewMissionRequest;
    request.mMapId = 0;
    request.mUnk_0d = 0;
    request.mIsFreeMode = 0;
    gameData = gGameData;
    gameData->mNextMissionId = missionId;
    gameData->mNextMissionInfoIndex = missionInfoIndex;
    gameData->mNextMapId = request.mMapId;
    gameData->mNextIsFreeMode = request.mIsFreeMode;
    gameData->mUnk_7429 = request.mUnk_0d;
    mState = MODE_FIELD_STATE_LOAD;
}

// Requests a reload of the mission files, after which the player goes to the given map.
void ModeField::RequestMissionReload(s32 player, s32 mapId) {
    mReloadPlayer = player;
    mReloadMapId = mapId;
    mState = MODE_FIELD_STATE_RELOAD;
}

void ModeField::ResetPlayerValues(s32 playerIndex) {
    s32 memberCount;
    s32 memberIndex;
    Player *memberCharacter;
    SetCaptureEndScript(playerIndex, 0, 0);
    SetIdleScript(playerIndex, 0, 0, 0);
    SetDelayedScript(playerIndex, 0, 0);
    SetMenuCloseScript(playerIndex, 0);
    SetHelpDoneScript(playerIndex, 0);
    memberCount = gGameData->mParties[playerIndex].mMemberCount;
    for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
        memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
        if (memberCharacter != NULL) {
            memberCharacter->mTalkScriptId = 0;
        }
    }
}

void ModeField::FinishMission() {
    s16 missionId = gMissionData->mMissionId;
    u16 playerIndex;
    PlayerRecord *record;
    if (missionId == -1) {
        missionId = 0;
    }
    playerIndex = gGameData->mLocalPlayerIndex;
    mOverrideSoundSeqId = -0x10000;
    ResetPlayerValues(playerIndex);
    record = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]];
    if (missionId > 0x1000) {
        record->mMissionRecords[missionId - 0x1000].mStatus = 5;
        if (missionId > 0x1000) {
            record->mMissionRecords[missionId - 0x1000].mIsCompleted = 1;
            SetProgressVariable(record);
        }
        SetProgressVariable(record);
    }
}

void ModeField::FinishAndStartMission(s32 missionId, s32 missionInfoIndex) {
    FinishMission();
    RequestMission(missionId, missionInfoIndex);
}

void ModeField::FinishMissionAndChangeMap(s32 mapIndex, s32 recordIndex) {
    u16 playerIndex = gGameData->mLocalPlayerIndex;
    FinishMission();
    RequestIndexedMapChange(playerIndex, mapIndex, recordIndex, 0);
    ReleasePlayerMaps();
    gMissionData->mRequestedId = -1;
    RequestMissionReload(playerIndex, mapIndex);
}

static inline PlayerRecord *GetPlayerRecordAt(u16 index) {
    return &gGameData->mPlayerRecords[index];
}

static inline u16 GetLocalPlayerIndex(GameData *gameData) {
    return gameData->mLocalPlayerIndex;
}

void ModeField::FinishDeliveryMission() {
    u16 playerIndex = GetLocalPlayerIndex(gGameData);
    s16 missionId = gMissionData->mMissionId;
    PlayerRecord *record;
    FieldPlayer *player;
    if (missionId == -1) {
        missionId = 0;
    }
    if (missionId >= DELIVERY_MISSION_FIRST_ID && missionId <= DELIVERY_MISSION_LAST_ID) {
        record = GetPlayerRecordAt(gGameData->mPlayerRecordIndices[playerIndex]);
        if (missionId > 0x1000) {
            record->mMissionRecords[missionId - 0x1000].mStatus = 5;
            if (missionId > 0x1000) {
                record->mMissionRecords[missionId - 0x1000].mIsCompleted = 1;
                SetProgressVariable(record);
            }
            SetProgressVariable(record);
        }
        SetDeliveryMissionNew(gGameData, missionId, FALSE);
    }
    player = mPlayers[playerIndex];
    if (player != NULL) {
        player->mDeliveryFinishRequested = 1;
    }
}

void ModeField::CreatePlayers() {
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < gGameData->mPlayerCount; playerIndex++) {
        mPlayers[playerIndex] = new FieldPlayer(playerIndex, this);
    }
}

void ModeField::ApplyPlayerSaveData(SaveData *saveData) {
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < gGameData->mPlayerCount; playerIndex++) {
        if (mPlayers[playerIndex] != 0) {
            LoadPlayerMap(mPlayers[playerIndex], saveData);
        }
    }
}

// Only slot 0 is deleted: mPlayers holds one entry.
void ModeField::ReleasePlayers() {
    FieldPlayer **playerSlot = &mPlayers[0];
    FieldPlayer *player = *playerSlot;
    if (player != NULL) {
        delete player;
    }
    *playerSlot = 0;
}

void ModeField::ReleasePlayerMaps() {
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < gGameData->mPlayerCount; playerIndex++) {
        if (mPlayers[playerIndex] != 0) {
            mPlayers[playerIndex]->ReleaseMap();
        }
    }
}

void ModeField::RequestPlayerMapLoads() {
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < gGameData->mPlayerCount; playerIndex++) {
        if (mPlayers[playerIndex] != 0) {
            mPlayers[playerIndex]->RequestMapLoad();
        }
    }
}

// With a capture block script set, some species start it instead of a capture and FALSE is returned.
BOOL ModeField::TryRequestCaptureAt(s32 playerIndex, Vec3 *position, Character *character) {
    FieldPlayer **playerSlot = &mPlayers[playerIndex];
    s32 scriptId;
    s32 characterIdOrBlocked;
    if (*playerSlot != 0 && (*playerSlot)->mDisabledFlags == 0 && (*playerSlot)->IsDraggingOrHelping() == FALSE &&
        (*playerSlot)->mCaptureRequested == 0) {
        scriptId = (*playerSlot)->mCaptureBlockScriptId;
        if (scriptId > 0 && character != NULL) {
            characterIdOrBlocked = character->GetCharacterId();
            if (characterIdOrBlocked == SPECIES_KEMUSSO || characterIdOrBlocked == SPECIES_AGEHUNT ||
                characterIdOrBlocked == SPECIES_KARASALIS || characterIdOrBlocked == SPECIES_ARIADOS ||
                characterIdOrBlocked == 6 || characterIdOrBlocked == SPECIES_SUBAME ||
                characterIdOrBlocked == SPECIES_ENECO || characterIdOrBlocked == SPECIES_REGIROCK ||
                characterIdOrBlocked == SPECIES_REGICE || characterIdOrBlocked == SPECIES_REGISTEEL ||
                characterIdOrBlocked == SPECIES_PURIN || characterIdOrBlocked == SPECIES_KONPAN) {
                characterIdOrBlocked = 1;
            } else {
                characterIdOrBlocked = 0;
            }
            if (characterIdOrBlocked != 0) {
                gModeMgr->QueueScript(playerIndex, scriptId, 0, 0);
                return FALSE;
            }
        }
        (*playerSlot)->RequestCaptureAt(position, character, 0);
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::ForceCaptureAt(s32 playerIndex, Vec3 *position, Character *character) {
    FieldPlayer **playerSlot = &mPlayers[playerIndex];
    if (*playerSlot != 0 && (*playerSlot)->mDisabledFlags == 0 && (*playerSlot)->IsDraggingOrHelping() == FALSE) {
        (*playerSlot)->RequestCaptureAt(position, character, 1);
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::RequestCapture(CaptureRequest *request) {
    FieldPlayer *player = mPlayers[request->mPartyIndex];
    if (player != NULL) {
        player->RequestCapture(request, 1);
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::RequestTrial(TrialParams *params) {
    FieldPlayer *player = mPlayers[params->mPlayerIndex];
    if (player != NULL) {
        player->RequestTrial(params);
        return TRUE;
    }
    return FALSE;
}

void ModeField::StartScriptThread(s32 playerIndex, s32 script, Character *owner) {
    StartPartyScriptThread(gScriptMgr, script, playerIndex, owner);
}

void ModeField::QueueScript(s32 playerIndex, s32 script, Character *owner, u8 lowPriority) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->QueueScript(script, owner, lowPriority);
    }
}

void ModeField::RequestRecall(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->RequestRecall();
    }
}

s32 ModeField::GetReleaseCount(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->GetReleaseCount();
    }
    return 0;
}

void DetachAllPartiesFromSpawns() {
    s32 playerCount = gGameData->mPlayerCount;
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < playerCount; playerIndex++) {
        DetachPartyFromSpawns(&gGameData->mParties[playerIndex]);
    }
}

// Readies the saved data for the given mission, dropping members that do not carry over.
void SaveDataView::ResetForNextMission(s32 missionId) {
    s32 i = 0;
    s32 j;
    s32 k;
    u16 count;
    mIsFieldPlayerWritten = 0;
    mIsSoundSeqsWritten = 0;
    mHasMapObjectRecords = 0;
    mIsMapStateWritten = 0;
    if (mIsPartyWritten != 0) {
        count = mMemberCount;
        for (; count > i; i++) {
            if (mMembers[i].mIsPlayer != 0) {
                if (mMembers[i].mMemberWords.mWords[1] == 1) {
                    continue;
                }
            }
            if (mMembers[i].mSpawnCharacterId == SPAWN_CHARACTER_ID_PARTNER) {
                continue;
            }
            if (mMembers[i].mIsPlayer == 0) {
                continue;
            }
            j = i;
            k = count - 1;
            for (; j < k; j++) {
                mMembers[j].mIsPlayer = mMembers[j + 1].mIsPlayer;
                mMembers[j].mRecalled = mMembers[j + 1].mRecalled;
                mMembers[j].mMemberWords = mMembers[j + 1].mMemberWords;
                mMembers[j].mTalkScriptId = mMembers[j + 1].mTalkScriptId;
                mMembers[j].mSpawnCharacterId = mMembers[j + 1].mSpawnCharacterId;
                mMembers[j].mUnk_3c = mMembers[j + 1].mUnk_3c;
            }
            count--;
            i--;
        }
        mMemberCount = count;
    }
    mIsMissionStateWritten = TRUE;
    mMissionId = missionId;
    mMissionInfoIndex = 0;
    mIsFreeMode = 0;
    mUnk_152d = 0;
    mMapId = 0;
    mUnk_1530 = 0;
    mUnk_1534 = 0;
    mUnk_1538 = 0;
    mRestartScriptId = 0;
    mRestartMessageId = 0;
    for (i = 0; i < 32; i++) {
        mVariables[i] = 0;
    }
    for (j = 0; j < 32; j++) {
        mPlayerVariables[j] = 0;
    }
}

static inline BOOL IsNonFreeByIdOrFirstFlag(MissionData *missionData) {
    s32 result = 0;
    s32 missionId = missionData->mMissionId;
    if (missionId != 0) {
        if (missionId <= 20) {
            result = 1;
        } else if (missionId >= 0x1000) {
            s32 i = missionId - 0x1000;
            if (i < 0) {
                i = 0;
            }
            ScenarioListEntry *entry = missionData->mScenarioList + i;
            result = entry->mFirstNonFreeFlag != 0;
        }
    }
    return result;
}

static inline BOOL IsNonFreeBySecondFlag(const MissionData *missionData) {
    s32 result = 0;
    s32 missionId = missionData->mMissionId;
    if (missionId != 0 && missionId > 20 && missionId >= 0x1000) {
        s32 i = missionId - 0x1000;
        if (i < 0) {
            i = 0;
        }
        ScenarioListEntry *entry = missionData->mScenarioList + i;
        result = entry->mSecondNonFreeFlag != 0;
    }
    return result;
}

static inline BOOL IsNonFreeModeMission(MissionData *missionData) {
    s32 result = IsNonFreeByIdOrFirstFlag(missionData);
    if (!result) {
        result = IsNonFreeBySecondFlag(missionData);
    }
    return result;
}

// Runs field play each frame: loads or restarts the mission, plays it and handles load errors.
FactoryBase *ModeField::UpdateMode() {
    s32 mapFrozen = 0;
    s32 mapUpdateFrozen = 0;
    SaveData *saveData;
    s32 hasSavedSoundSeqs;
    UpdateTouch(*this);
    if (mState == 0) {
        return NULL;
    }
    // Entering the field: drop the old data, then build players and the mission from the save.
    if (mState == MODE_FIELD_STATE_LOAD) {
        GameData *gameData = gGameData;
        MissionRequest request;
        MissionState *fieldMissionState;
        saveData = GetSaveData(gGameData);
        gameData = gGameData;
        gameData->mPlayerRecords[gameData->mPlayerRecordIndices[gameData->mLocalPlayerIndex]].mVariables[202] = 0;
        fieldMissionState = mMissionState;
        if (fieldMissionState != NULL) {
            delete fieldMissionState;
        }
        UnloadMissionFile(gMissionData);
        ReleasePlayers();
        RemoveUnusedDataFiles(GetDataFileCache());
        FreeAllReleasedVramRefs(gTextureVramMgr);
        DetachAllPartiesFromSpawns();
        hasSavedSoundSeqs = 0;
        if (saveData->mSoundSeqs.mIsWritten != 0) {
            mCurrentSoundSeqId = saveData->mSoundSeqs.mSoundSeqId;
            mBaseSoundSeqId = saveData->mSoundSeqs.mBaseSoundSeqId;
            mOverrideSoundSeqId = saveData->mSoundSeqs.mOverrideSoundSeqId;
            hasSavedSoundSeqs = 1;
            mMenuSaveEnabled = saveData->mSoundSeqs.mMenuSaveEnabled;
        }
        CreatePlayers();
        ResetPlayerValues(gGameData->mLocalPlayerIndex);
        // Two results mean the mission is usable; anything else goes to the error screens.
        mLoadResult = LoadRequestedMission(gMissionData);
        if (mLoadResult != MISSION_LOAD_OK && mLoadResult != MISSION_LOAD_NONE) {
            mSaveStep = 0;
            mState = MODE_FIELD_STATE_LOAD_ERROR;
            goto L5;
        } else {
            CopyNextMission(&request, gGameData);
            {
                MissionData *missionData = gMissionData;
                if (!IsNonFreeModeMission(missionData)) {
                    request.mIsFreeMode = TRUE;
                }
            }
            fieldMissionState = new MissionState(&request, saveData);
            mMissionState = fieldMissionState;
            CopyInMapObjectRecords(mMapObjectRecords.mRecords, saveData);
            ApplyPlayerSaveData(saveData);
            if (saveData->mSoundSeqs.mIsWritten != 0) {
                Player *player = GetPlayerCharacter(&gGameData->mParties[gGameData->mLocalPlayerIndex]);
                if (player != NULL) {
                    IgnorePlayerHeldInput(player);
                }
            }
            SetMenuStatus(gGameData->mParties);
            ResetSaveData(gGameData);
            // Resume the saved music, or pick it from the map and the mission.
            if (hasSavedSoundSeqs != 0) {
                StartSoundSeqById(mCurrentSoundSeqId, 0);
            } else {
                Map *map = mPlayers[gGameData->mLocalPlayerIndex]->mMap;
                EnumInt mapId = (EnumInt) map->mMapId;
                s32 soundSeqId = GetMapSoundSeqId(gMapMgr, mapId, map);
                if (mMissionState != 0) {
                    s32 missionSoundSeqId = GetMissionSoundSeqId(mMissionState);
                    if (missionSoundSeqId == 0x270f) {
                        soundSeqId = SOUND_SEQ_ID(GROUP_BGMOFF, SEQ_BGMOFF);
                    } else if (missionSoundSeqId != 0) {
                        soundSeqId = missionSoundSeqId;
                    }
                }
                if (request.mMissionId != 0x1012) {
                    SetBaseSoundSeq(soundSeqId, 0);
                }
            }
            {
                s32 hadFreezeFlag4 = (mFreezeFlags & 4) > 0 ? 1 : 0;
                ClearFreezeFlags();
                if (hadFreezeFlag4 != 0) {
                    SetFreezeFlag4(TRUE);
                }
            }
            SetMainScreenFadeDelay(30);
            SetSubScreenFadeDelay(30);
            FadeInMainScreen(10);
            mState = MODE_FIELD_STATE_PLAY;
        }
    }
    // A mission reload keeps a few values from the old mission state.
    if (mState == MODE_FIELD_STATE_RELOAD) {
        MissionState *missionState = gMissionState;
        MissionRequest request;
        MissionState *fieldMissionState;
        s32 keptFirstValue = missionState->mUnk_18;
        s32 keptSecondValue = missionState->mUnk_1c;
        s32 keptThirdValue = missionState->mUnk_20;
        s32 restartScriptId = missionState->mRestartScriptId;
        s32 restartMessageId = missionState->mRestartMessageId;
        GameData *gameData;
        ResetPlayerValues(gGameData->mLocalPlayerIndex);
        gameData = gGameData;
        gameData->mPlayerRecords[gameData->mPlayerRecordIndices[gameData->mLocalPlayerIndex]].mVariables[202] = 1;
        fieldMissionState = mMissionState;
        if (fieldMissionState != NULL) {
            delete fieldMissionState;
        }
        LoadMapMission(gMissionData, mReloadPlayer, mReloadMapId);
        CopyNextMission(&request, gGameData);
        {
            const MissionData *missionData = gMissionData;
            s32 isNonFree = IsNonFreeByIdOrFirstFlag(gMissionData);
            if (!isNonFree) {
                isNonFree = IsNonFreeBySecondFlag(missionData);
            }
            request.mIsFreeMode = !isNonFree;
        }
        fieldMissionState = new MissionState(&request, NULL);
        mMissionState = fieldMissionState;
        missionState = gMissionState;
        missionState->mUnk_18 = keptFirstValue;
        missionState->mUnk_1c = keptSecondValue;
        missionState = gMissionState;
        missionState->mUnk_20 = keptThirdValue;
        missionState = gMissionState;
        missionState->mRestartScriptId = restartScriptId;
        missionState->mRestartMessageId = restartMessageId;
        RequestPlayerMapLoads();
        SetMenuStatus(gGameData->mParties);
        mState = MODE_FIELD_STATE_PLAY;
    }
    if (mState == MODE_FIELD_STATE_PLAY) {
        UpdateMissionScripts(mMissionState);
        if (mExitRequested != 0) {
            if (mState != MODE_FIELD_STATE_FADE_OUT) {
                StartMainFadeToBlack(30);
                mState = MODE_FIELD_STATE_FADE_OUT;
            }
        }
    }
    if (mState == MODE_FIELD_STATE_FADE_OUT) {
        if (IsMainScreenFadeDone() != FALSE) {
            mState = 0;
        }
    }
    // Load errors run one step per frame; one kind deletes the delivery and rewrites the save.
    if (mState == MODE_FIELD_STATE_LOAD_ERROR) {
    L5:
        u8 saveStep = mSaveStep;
        if (saveStep == 0) {
            SetMainVisiblePlanes(18);
            ReleasePlayers();
            ResetSaveData(gGameData);
            mPaletteBlock = AllocInRange(gRangeAllocator, 2, TRUE);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, gBlackColor, (**mPaletteBlock).mStart,
                                           2);
            FadeInMainScreen(1);
            if (mLoadResult == MISSION_LOAD_SAVE_UNUSABLE) {
                ShowMessageWithArgs(3, 0x012e0065, 0, 0, 0, 0);
                gModeMgr->mResetEnabled = 0;
                mSaveStep = 1;
            } else {
                mSaveStep = MODE_FIELD_SAVE_STEP_READ_ERROR;
            }
        } else if (saveStep == 1) {
            if (IsMessageWindowBusy(3) == FALSE) {
                MessageWindow *messageWindow;
                CloseMessageWindow(3);
                messageWindow = ShowMessageWithArgs(3, 0x012e0067, 0, 0, 0, 0);
                messageWindow->mKeyWaitFgmNumber = 0;
                messageWindow->mEndFgmNumber = 0;
                gModeMgr->mResetEnabled = 0;
                mSaveStep = 2;
            }
        } else if (saveStep >= 2 && saveStep < MODE_FIELD_SAVE_STEP_WRITE) {
            // A few frames pass before the write starts.
            mSaveStep = saveStep + 1;
        } else if (saveStep == MODE_FIELD_SAVE_STEP_WRITE) {
            DeleteDeliveryMission(gMissionData);
            mSaveBuffer = new CommonData;
            BuildCommonData(gGameData, mSaveBuffer);
            DC_FlushRange(mSaveBuffer, sizeof(CommonData));
            if (WriteSaveFile(gSaveFileMgr, mSaveBuffer, sizeof(CommonData), 0, 0) == SAVE_FILE_RESULT_OK) {
                mSaveStep = MODE_FIELD_SAVE_STEP_WAIT_WRITE;
            } else {
                delete mSaveBuffer;
                mSaveBuffer = NULL;
                mSaveStep = MODE_FIELD_SAVE_STEP_WRITE_ERROR;
            }
        } else if (saveStep == MODE_FIELD_SAVE_STEP_WAIT_WRITE) {
            s32 saveResult = AdvanceSaveRequests(gSaveFileMgr);
            if (saveResult != SAVE_FILE_RESULT_PENDING) {
                if (saveResult == SAVE_FILE_RESULT_OK) {
                    mSaveStep = MODE_FIELD_SAVE_STEP_READ_BACK;
                } else {
                    mSaveStep = MODE_FIELD_SAVE_STEP_WRITE_ERROR;
                }
                delete mSaveBuffer;
                mSaveBuffer = NULL;
            }
        } else if (saveStep == MODE_FIELD_SAVE_STEP_READ_BACK) {
            mSaveData = new SaveData;
            if (ReadSaveFile(gSaveFileMgr, mSaveData, sizeof(SaveData), 1) == SAVE_FILE_RESULT_OK) {
                ApplySaveData(gGameData, mSaveData);
                mSaveStep = MODE_FIELD_SAVE_STEP_CLOSE;
            } else {
                mSaveStep = MODE_FIELD_SAVE_STEP_READ_ERROR;
            }
            delete mSaveData;
            mSaveData = 0;
        } else if (saveStep == MODE_FIELD_SAVE_STEP_CLOSE) {
            FreeRangeBlock(gRangeAllocator, mPaletteBlock);
            CloseMessageWindow(3);
            StartMainFadeToBlack(30);
            mSaveStep = MODE_FIELD_SAVE_STEP_WAIT_FADE;
        } else if (saveStep == MODE_FIELD_SAVE_STEP_WAIT_FADE) {
            if (IsMainScreenFadeDone() != FALSE) {
                RequestNextFactory(gModeMgr, gFactoryModeTitle);
            }
        } else if (saveStep == MODE_FIELD_SAVE_STEP_READ_ERROR) {
            MessageWindow *messageWindow;
            CloseMessageWindow(3);
            messageWindow = ShowMessageWithArgs(3, 0x012e0066, 0, 0, 0, 0);
            messageWindow->mKeyWaitFgmNumber = 0;
            messageWindow->mEndFgmNumber = 0;
            gModeMgr->mResetEnabled = 0;
            mSaveStep = MODE_FIELD_SAVE_STEP_END;
        } else if (saveStep == MODE_FIELD_SAVE_STEP_WRITE_ERROR) {
            MessageWindow *messageWindow;
            CloseMessageWindow(3);
            messageWindow = ShowMessageWithArgs(3, 0x012e0069, 0, 0, 0, 0);
            messageWindow->mKeyWaitFgmNumber = 0;
            messageWindow->mEndFgmNumber = 0;
            gModeMgr->mResetEnabled = 0;
            mSaveStep = MODE_FIELD_SAVE_STEP_END;
        }
    }
    // The first player's update, or a freeze flag, decides how much of the map still runs.
    if (mPlayers[0] != 0) {
        s32 playerResult = UpdateFieldPlayer(mPlayers[0]);
        if (playerResult == 1) {
            mapFrozen = 1;
        } else if (playerResult == 2) {
            mapUpdateFrozen = 1;
        }
    }
    if (mMapFrozen != 0 || mapFrozen != 0) {
        mMapMgr.UpdateMapCamerasAndVolume();
    } else if (mMapUpdateFrozen != 0 || mapUpdateFrozen != 0) {
        mMapMgr.AnimateMapsOnly();
    } else {
        mMapMgr.UpdateAndAnimateMaps();
    }
    UpdateHpGaugeSlide();
    if (mState == MODE_FIELD_STATE_PLAY) {
        UpdateMenuRequest();
        UpdateMenuMgr(mMenuMgr);
        if (gModeMgr->mPauseTimer == 0) {
            mTelop.Update();
        }
    }
    if (mState == MODE_FIELD_STATE_PLAY || mState == MODE_FIELD_STATE_LOAD_ERROR) {
        UpdateMsgWindows(&mMsgWindowMgr);
        UpdateMessageWindows(&mWindowMgr);
        UploadMsgWindows(&mMsgWindowMgr);
    }
    UpdatePartyAndPlayFrames(gGameData->mParties);
    return NULL;
}

void ModeField::DrawMode() {
    s32 playerIndex = gGameData->mLocalPlayerIndex;
    FieldPlayer **playerSlot;
    DrawMenuMgr(mMenuMgr);
    playerSlot = &mPlayers[playerIndex];
    if (*playerSlot != 0) {
        (*playerSlot)->PrepareDraw();
    }
    mMapMgr.DrawViewMap();
    if (*playerSlot != 0) {
        (*playerSlot)->Draw();
    }
    DrawTouchDrag(*this);
    mTelop.Draw();
}

BOOL IsAllowedCharacter(Character *character) {
    PokemonDataTable *pokemonDataTable;
    if (character != NULL && (character->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) == 0) {
        if (character->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON) {
            pokemonDataTable = gPokemonDataTable;
            if (IsAllowedSpecies(pokemonDataTable, character->GetCharacterId()) != FALSE) {
                return TRUE;
            }
        } else if (character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
            return IsRemovableCharacter(&gGameData->mParties[character->GetCharacterPartyIndex()], character);
        }
    }
    return FALSE;
}

static inline Vec3 GetTouchMapPosition(Map *map, ScreenPoint *touchPos) {
    Vec3 position;
    position.x = map->mOrigin.x + (map->mLookAtInMap.x + ((touchPos->mX - 0x80) << 9));
    position.y = 0;
    position.z = map->mOrigin.y + (map->mLookAtInMap.z + ((touchPos->mY - 0x60) << 9));
    return position;
}

static inline void SetTouchMapPosition(Vec3 *position, Map *map, ScreenPoint *touchPos) {
    Vec3 touched = GetTouchMapPosition(map, touchPos);
    position->x = touched.x;
    position->y = touched.y;
    position->z = touched.z;
}

static inline void AssignVec(Vec3 *vec, const Vec3 &value) {
    vec->x = value.x;
    vec->y = value.y;
    vec->z = value.z;
}

static inline void SubtractPosition(Vec3 *vec, const Vec3 &position) {
    Vec3 copy;
    AssignVec(&copy, position);
    SubtractFromVec(vec, copy);
}

static inline void AddScaledVec(Vec3 *vec, const Vec3 &direction, s32 scale) {
    Vec3 step;
    Vec3 scaled;
    scaled = direction;
    step = *ScaleVec(&scaled, scale);
    AddToVec(vec, step);
}

// The map the main camera looks at.
static inline Map *GetViewedMap(MapMgr *mapMgr) {
    Vec3Result viewPoint = GetCameraLookAt(mapMgr->mMainCamera);
    s32 i;
    for (i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != 0 && mapMgr->mMaps[i]->ContainsPoint(&viewPoint) != FALSE) {
            return mapMgr->mMaps[i];
        }
    }
    return 0;
}

// TRUE when a wall lies between the player and the touched point or character.
BOOL IsTouchPathBlocked(s32 playerIndex, ScreenPoint *touchPos, Character *character) {
    MapMgr *mapMgr = gMapMgr;
    Map *map;
    Vec3 targetPos;
    s32 distance;
    s32 isTargetBlocked;
    s32 wasBlocked;
    s32 sampleDistance;
    if (mapMgr->mMainCamera != NULL) {
        map = GetViewedMap(mapMgr);
        if (map != NULL) {
            if (character != NULL) {
                targetPos = *character->GetPosition();
            } else {
                SetTouchMapPosition(&targetPos, map, touchPos);
            }
            Vec3 playerPos = *GetPlayerCharacter(&gGameData->mParties[playerIndex])->GetPosition();
            Vec3 toTarget;
            toTarget = targetPos;
            SubtractPosition(&toTarget, playerPos);
            toTarget.y = 0;
            distance = GetVecLengthXZ(&toTarget);
            if (distance > 0x800) {
                isTargetBlocked = GetMapNonFlowCollisionBitsAt(&targetPos, 2) != 0 ? 1 : 0;
                wasBlocked = 0;
                NormalizeVec(&toTarget);
                sampleDistance = 0x800;
                for (;;) {
                    Vec3 samplePos;
                    AssignVec(&samplePos, playerPos);
                    if (sampleDistance < distance) {
                        AddScaledVec(&samplePos, toTarget, sampleDistance);
                    } else {
                        CopyPosition(&samplePos, &targetPos);
                    }
                    if (GetMapNonFlowCollisionBitsAt(&samplePos, 2) != 0) {
                        if (isTargetBlocked == 0) {
                            return TRUE;
                        }
                        wasBlocked = 1;
                    } else if (wasBlocked != 0 && isTargetBlocked != 0) {
                        return TRUE;
                    }
                    if (sampleDistance > distance) {
                        break;
                    }
                    sampleDistance += 0x800;
                }
            }
        }
    }
    return FALSE;
}

s32 ModeField::SetPlayerDragVisible(s32 player, BOOL visible) {
    SetDragVisible(*this, player, visible);
    return 1;
}

s32 ModeField::SetPlayerPriorityLimit(s32 player, s32 limit) {
    SetPriorityLimit(*this, player, limit);
    return 1;
}

static inline BOOL IsTouchableInDarkTint(Character *character) {
    if (character != NULL) {
        s32 kind = character->GetCharacterKind();
        if (kind == CHARACTER_KIND_YAKUMONO || kind == CHARACTER_KIND_FIELD_POKEMON ||
            (kind == CHARACTER_KIND_NPC && character->GetMemberIndex() == 255)) {
            return FALSE;
        }
    }
    return TRUE;
}

static inline BOOL IsTouchablePokemon(Character *character) {
    if (character == NULL) {
        return FALSE;
    }
    if (character->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
        return FALSE;
    }
    if (character->IsHiddenOutOfPlay() != FALSE) {
        return FALSE;
    }
    if (((Pokemon *) character)->mClaimed != 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL IsSoloWazaKind(s32 wazaKind) {
    if (wazaKind == 23) {
        return TRUE;
    }
    if (wazaKind == 24) {
        return FALSE;
    }
    if (wazaKind == 29) {
        return TRUE;
    }
    if (wazaKind == 30) {
        return TRUE;
    }
    if (wazaKind == 48) {
        return TRUE;
    }
    if (wazaKind == 49) {
        return TRUE;
    }
    if (wazaKind == 7) {
        return TRUE;
    }
    if (wazaKind > 16 && wazaKind < 21) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsYakumonoWazaKind(s32 wazaKind) {
    if (wazaKind == 7) {
        return FALSE;
    }
    if (wazaKind > 1 && wazaKind < 15) {
        return TRUE;
    }
    return FALSE;
}

static inline Vec3 GetMapTouchPosition(Map *map, ScreenPoint *touchPos) {
    Vec3 mapPos;
    mapPos.x = map->mOrigin.x + (map->mLookAtInMap.x + ((touchPos->mX - 128) << 9));
    mapPos.y = 0;
    mapPos.z = map->mOrigin.y + (map->mLookAtInMap.z + ((touchPos->mY - 96) << 9));
    return mapPos;
}

static inline Map *FindMapAtLookAt(MapMgr *mapMgr) {
    const Vec3 &lookAt = GetCameraLookAt(mapMgr->mMainCamera);
    for (s32 i = 0; i < 4; i++) {
        if (mapMgr->mMaps[i] != 0 && mapMgr->mMaps[i]->ContainsPoint(&lookAt) != FALSE) {
            return mapMgr->mMaps[i];
        }
    }
    return NULL;
}

static inline s32 RequestCharacterMemberAsk(Character *character) {
    ModeMgr *modeMgr = gModeMgr;
    s32 player = character->GetCharacterPartyIndex();
    s32 memberIndex = character->GetMemberIndex();
    return modeMgr->RequestMemberAsk(player, memberIndex, TRUE);
}

static inline s32 StartCharacterSoloAction(Character *character) {
    ModeMgr *modeMgr = gModeMgr;
    s32 player = character->GetCharacterPartyIndex();
    s32 memberIndex = character->GetMemberIndex();
    return modeMgr->StartSoloAction(player, memberIndex);
}

// Handles a new touch: selects and outlines what was touched; the result says drag or handled.
s32 ModeField::StartTouchWhileIdle(s32 playerIndex, ScreenPoint *touchPos, TPTarget *touched) {
    FieldPlayer *player;
    s32 startsDrag;
    s32 showsInMenu;
    s32 isHandled;
    s32 isDarkTint;
    s32 isTalkOrScriptStarted;
    s32 isPathBlocked;
    s32 wazaKind;
    Character *nextPressedCharacter;
    Character *nextActionObject;
    Character *nextSelectedMember;
    Character *oldCharacter;
    Character *touchedCharacter;
    MapMgr *mapMgr;
    Map *map;
    startsDrag = 0;
    showsInMenu = 0;
    isHandled = 0;
    player = mPlayers[playerIndex];
    if (player->mMap != NULL) {
        isDarkTint = player->mMap->mDarkTintActive;
    } else {
        isDarkTint = startsDrag;
    }
    if (player->IsHelpIdle() != FALSE) {
        nextPressedCharacter = player->mPressedCharacter.GetCharacter();
        nextActionObject = player->mActionObject.GetCharacter();
        nextSelectedMember = player->mSelectedMember.GetCharacter();
        player->mSelectionTimer = 240;
        if (touched != NULL) {
            touchedCharacter = touched->GetTouchOwner();
        } else {
            touchedCharacter = NULL;
        }
        isPathBlocked = IsTouchPathBlocked(playerIndex, touchPos, touchedCharacter);
        isTalkOrScriptStarted = 0;
        // A darkened map allows only some things to be touched.
        if (isDarkTint != 0) {
            if (IsTouchableInDarkTint(touchedCharacter) == FALSE) {
                touchedCharacter = NULL;
            }
        }
        if (touchedCharacter == NULL) {
            // Nothing touched: the map position may set off a touch trigger.
            if (touched == NULL && isPathBlocked == 0) {
                if (IsPriorityAllowed(*this, gGameData->mPlayerInputIndices[player->mPlayerIndex], 5) != FALSE &&
                    isDarkTint == 0) {
                    mapMgr = gMapMgr;
                    if (mapMgr->mMainCamera != NULL) {
                        map = FindMapAtLookAt(mapMgr);
                        if (map != NULL) {
                            Vec3 mapPos = GetMapTouchPosition(map, touchPos);
                            if (CheckTouchTriggers(gMissionState, playerIndex, map, &mapPos) != FALSE) {
                                UpdateInputStateEmpty(
                                    &gInputMgr->mPlayerPadInputs[gGameData->mPlayerInputIndices[playerIndex]]);
                                isHandled = 1;
                            }
                        }
                    }
                }
            }
            if (IsPriorityAllowed(*this, gGameData->mPlayerInputIndices[player->mPlayerIndex], 5) != FALSE) {
                player->ClearSelectionsIfIdle(0);
            }
            nextSelectedMember = NULL;
            nextActionObject = NULL;
            nextPressedCharacter = NULL;

        } else {
            if (isPathBlocked == 0 && touchedCharacter->TryStartTalkOrScript(playerIndex) != FALSE) {
                isTalkOrScriptStarted = 1;
            } else {
                isTalkOrScriptStarted = 0;
            }
            if (touchedCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                if (IsTouchablePokemon(touchedCharacter) != FALSE) {
                    AddStat(gPlayStats, 0x1100000d, 1);
                    wazaKind = touchedCharacter->GetWazaKind();
                    // Some of the party's Pokemon ask a question or act on their own as soon as they are touched.
                    if (wazaKind > 32 && wazaKind < 36 && playerIndex == touchedCharacter->GetCharacterPartyIndex() &&
                        (IsAllowedCharacter(touchedCharacter) != FALSE || GetVariable(gMissionState, 0x10007b) != 0) &&
                        RequestCharacterMemberAsk(touchedCharacter) != 0) {
                        nextPressedCharacter = NULL;
                        nextActionObject = NULL;
                    } else {
                        if (IsSoloWazaKind(touchedCharacter->GetWazaKind()) != FALSE &&
                            playerIndex == touchedCharacter->GetCharacterPartyIndex() &&
                            (IsAllowedCharacter(touchedCharacter) != FALSE ||
                             GetVariable(gMissionState, 0x10007b) != 0) &&
                            StartCharacterSoloAction(touchedCharacter) != 0) {
                            nextPressedCharacter = NULL;
                            nextActionObject = NULL;
                            showsInMenu = 1;
                        } else {
                            if (IsYakumonoWazaKind(touchedCharacter->GetWazaKind()) == FALSE) {
                                nextPressedCharacter = touchedCharacter;
                                nextSelectedMember = touchedCharacter;
                                startsDrag = 0;
                                showsInMenu = 1;
                            } else {
                                nextPressedCharacter = touchedCharacter;
                                nextSelectedMember = touchedCharacter;
                                startsDrag = 1;
                                showsInMenu = 1;
                            }
                        }
                    }
                    player->mFgmHandle.Play(SE_ENTER_B);
                    isHandled = 1;
                } else {
                    isHandled = 0;
                }
            } else if (touchedCharacter->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
                AddStat(gPlayStats, 0x1100000e, 1);
                nextPressedCharacter = touchedCharacter;
                nextActionObject = touchedCharacter;
                startsDrag = 0;
                showsInMenu = 1;
                player->mFgmHandle.Play(SE_ENTER_A);
                isHandled = 1;
            } else if (touchedCharacter->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON) {
                AddStat(gPlayStats, 0x1100000c, 1);
                nextPressedCharacter = touchedCharacter;
                nextActionObject = touchedCharacter;
                showsInMenu = 1;
                player->mFgmHandle.Play(SE_ENTER_B);
                isHandled = 1;
            } else if (touchedCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                if (isTalkOrScriptStarted != 0) {
                    nextPressedCharacter = NULL;
                    nextActionObject = NULL;
                } else {
                    nextPressedCharacter = touchedCharacter;
                    nextActionObject = touchedCharacter;
                }
                isHandled = 1;
            } else if (touchedCharacter->GetCharacterKind() == CHARACTER_KIND_NPC) {
                if (isTalkOrScriptStarted != 0) {
                    AddStat(gPlayStats, 0x1100000b, 1);
                }
                if (isTalkOrScriptStarted != 0) {
                    nextPressedCharacter = touchedCharacter;
                    nextActionObject = touchedCharacter;
                    player->mFgmHandle.Play(SE_ENTER_B);
                } else {
                    nextPressedCharacter = touchedCharacter;
                    nextActionObject = touchedCharacter;
                    player->mFgmHandle.Play(SE_TAPCANCEL);
                }
                isHandled = 1;
            }
            UpdateInputStateEmpty(&gInputMgr->mPlayerPadInputs[gGameData->mPlayerInputIndices[playerIndex]]);
        }
        oldCharacter = player->mPressedCharacter.GetCharacter();
        if (oldCharacter != nextPressedCharacter) {
            SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
            SetCharacterHandle(&player->mPressedCharacter, nextPressedCharacter);
        }
        SetCharacterKindOutline(&player->mPressedCharacter, TRUE);
        oldCharacter = player->mSelectedMember.GetCharacter();
        if (oldCharacter != nextSelectedMember) {
            SetCharacterKindOutline(&player->mSelectedMember, FALSE);
            SetCharacterOrangeOutline(&player->mSelectedMember, FALSE);
            SetCharacterHandle(&player->mSelectedMember, nextSelectedMember);
        }
        SetCharacterKindOutline(&player->mSelectedMember, TRUE);
        oldCharacter = player->mActionObject.GetCharacter();
        if (oldCharacter != nextActionObject) {
            SetCharacterKindOutline(&player->mActionObject, FALSE);
            SetCharacterOrangeOutline(&player->mActionObject, FALSE);
            SetCharacterHandle(&player->mActionObject, nextActionObject);
        }
        SetCharacterKindOutline(&player->mActionObject, TRUE);
        if (showsInMenu != 0) {
            ShowCharacterInMenu(playerIndex, touchedCharacter);
        }
        if (isTalkOrScriptStarted != 0) {
            SetCharacterHandle(&player->mPressedCharacter, 0);
            SetCharacterHandle(&player->mActionObject, 0);
        }
    }
    if (mTouchDragDisabled != 0) {
        startsDrag = 0;
    }
    // A drag starts for members whose field move is aimed at an object.
    if (startsDrag != 0) {
        player->mDraggingMember = 1;
        UpdateInputStateEmpty(&gInputMgr->mPlayerPadInputs[gGameData->mPlayerInputIndices[playerIndex]]);
    }
    return startsDrag | (isHandled != 0 ? 2 : 0);
}

static inline BOOL IsHeldTouchablePokemon(Character *character) {
    if (character != NULL) {
        if (character->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
            return FALSE;
        }
        if (character->IsHiddenOutOfPlay() != FALSE) {
            return FALSE;
        }
        if (((Pokemon *) character)->mClaimed != 0) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

// While the touch is held: follows the pointer from the pressed character to a possible target.
BOOL ModeField::UpdateTouchWhileIdle(s32 playerIndex, TPTarget *touched) {
    FieldPlayer *player;
    s32 isSoloWazaDrag;
    BOOL result;
    s32 isDarkTint;
    Character *nextCharacter;
    Character *nextActionObject;
    Character *nextSelectedMember;
    Character *nextPointedCharacter;
    CharacterHandle prevPointed;
    Character *heldCharacter;
    Character *touchedCharacter;
    s32 wazaKind;
    s32 levelOrInputIndex;
    s32 testedKind;
    isSoloWazaDrag = 0;
    result = FALSE;
    player = mPlayers[playerIndex];
    if (player->mMap != NULL) {
        isDarkTint = player->mMap->mDarkTintActive;
    } else {
        isDarkTint = isSoloWazaDrag;
    }
    if (player->IsHelpIdle() != FALSE) {
        nextCharacter = player->mPressedCharacter.GetCharacter();
        nextActionObject = player->mActionObject.GetCharacter();
        nextSelectedMember = player->mSelectedMember.GetCharacter();
        nextPointedCharacter = player->mPointedCharacter.GetCharacter();
        prevPointed.mCharacter = player->mPointedCharacter.mCharacter;
        prevPointed.mSerial = player->mPointedCharacter.mSerial;
        player->mSelectionTimer = 240;
        heldCharacter = player->mPressedCharacter.GetCharacter();
        if (touched != NULL) {
            touchedCharacter = touched->GetTouchOwner();
        } else {
            touchedCharacter = NULL;
        }
        if (isDarkTint != 0) {
            if (IsTouchableInDarkTint(touchedCharacter) == FALSE) {
                touchedCharacter = NULL;
            }
        }
        if (mTouchDragDisabled != 0) {
            touchedCharacter = NULL;
        }
        // Once the pointer leaves the pressed character, work out what it may be aimed at.
        if (heldCharacter == NULL) {
            nextPointedCharacter = NULL;
        } else if (heldCharacter != NULL && heldCharacter == touchedCharacter) {
        } else {
            nextPointedCharacter = NULL;
            if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                nextActionObject = NULL;
                if (IsHeldTouchablePokemon(heldCharacter) == FALSE) {
                    TPTargetMgr::mPlayerStates[gGameData->mPlayerInputIndices[playerIndex]].mUnk_03 = 1;
                    heldCharacter = NULL;
                    nextCharacter = NULL;
                    nextSelectedMember = NULL;
                    nextActionObject = NULL;
                } else if (IsAllowedCharacter(heldCharacter) != FALSE || GetVariable(gMissionState, 0x10007b) != 0) {
                    if (touchedCharacter == NULL) {
                        if (IsSoloWazaKind(heldCharacter->GetWazaKind()) != FALSE) {
                            nextActionObject = touchedCharacter;
                            nextPointedCharacter = touchedCharacter;
                            isSoloWazaDrag = 1;
                        }
                    } else if (touchedCharacter->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
                        // Aiming at an object the move can work on sends the member over to help.
                        if (IsYakumonoWazaKind(heldCharacter->GetWazaKind()) != FALSE) {
                            wazaKind = heldCharacter->GetWazaKind();
                            levelOrInputIndex = heldCharacter->GetWazaLevel();
                            if (touchedCharacter->CheckRequirement(wazaKind, levelOrInputIndex, TRUE) != -1) {
                                if (heldCharacter->ShouldDoFieldAction(touchedCharacter) != FALSE) {
                                    nextActionObject = touchedCharacter;
                                    nextPointedCharacter = touchedCharacter;
                                    RemoveActionControl(gCharacterMgr, heldCharacter);
                                    player->AddHelper(heldCharacter);
                                }
                            }
                        }
                    }
                }
            } else if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
                nextSelectedMember = NULL;
                if (heldCharacter == touchedCharacter) {
                    nextActionObject = touchedCharacter;
                    nextPointedCharacter = touchedCharacter;
                }
            } else if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON) {
                if (heldCharacter == touchedCharacter) {
                    nextActionObject = touchedCharacter;
                    nextPointedCharacter = touchedCharacter;
                }
            } else if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                if (heldCharacter == touchedCharacter) {
                    nextActionObject = touchedCharacter;
                    nextPointedCharacter = touchedCharacter;
                }
            } else if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_NPC) {
                if (heldCharacter == touchedCharacter) {
                    nextActionObject = touchedCharacter;
                    nextPointedCharacter = touchedCharacter;
                }
            }
            // The result says whether this held touch may still become a drag.
            result = TRUE;
            if (mTouchDragDisabled != 0) {
                result = FALSE;
            } else if (player->IsHelpRunning() != FALSE) {
                result = FALSE;
            } else if (heldCharacter == NULL) {
                result = FALSE;
            } else if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
                result = FALSE;
            } else if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON ||
                       heldCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER ||
                       heldCharacter->GetCharacterKind() == CHARACTER_KIND_NPC) {
                result = FALSE;
            } else if (heldCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                if (IsAllowedCharacter(heldCharacter) == FALSE && GetVariable(gMissionState, 0x10007b) == 0) {
                    result = FALSE;
                } else {
                    wazaKind = heldCharacter->GetWazaKind();
                    if (((testedKind = heldCharacter->GetWazaKind()) > 22 && testedKind < 26) ||
                        ((testedKind = heldCharacter->GetWazaKind()) > 27 && testedKind < 31) ||
                        ((testedKind = heldCharacter->GetWazaKind()) > 32 && testedKind < 36)) {
                        result = FALSE;
                    }
                    if (IsYakumonoWazaKind(wazaKind) == FALSE) {
                        result = FALSE;
                    }
                }
            }
        }
        heldCharacter = player->mPressedCharacter.GetCharacter();
        if (heldCharacter != nextCharacter) {
            SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
            SetCharacterHandle(&player->mPressedCharacter, nextCharacter);
        }
        SetCharacterKindOutline(&player->mPressedCharacter, TRUE);
        heldCharacter = player->mSelectedMember.GetCharacter();
        if (heldCharacter != nextSelectedMember) {
            SetCharacterKindOutline(&player->mSelectedMember, FALSE);
            SetCharacterOrangeOutline(&player->mSelectedMember, FALSE);
            SetCharacterHandle(&player->mSelectedMember, nextSelectedMember);
        }
        SetCharacterKindOutline(&player->mSelectedMember, TRUE);
        heldCharacter = player->mActionObject.GetCharacter();
        if (heldCharacter != nextActionObject) {
            SetCharacterKindOutline(&player->mActionObject, FALSE);
            SetCharacterOrangeOutline(&player->mActionObject, FALSE);
            SetCharacterHandle(&player->mActionObject, nextActionObject);
        }
        SetCharacterKindOutline(&player->mActionObject, TRUE);
        heldCharacter = player->mPointedCharacter.GetCharacter();
        if (heldCharacter != nextPointedCharacter) {
            SetCharacterKindOutline(&player->mPointedCharacter, FALSE);
            SetCharacterHandle(&player->mPointedCharacter, nextPointedCharacter);
        }
        SetCharacterKindOutline(&player->mPointedCharacter, TRUE);
        // While something is aimed at, lock the drag and outline both ends in orange.
        levelOrInputIndex = gGameData->mPlayerInputIndices[player->mPlayerIndex];
        if (IsCharacterHandleValid(&player->mPointedCharacter) != FALSE || isSoloWazaDrag != 0) {
            SetHoldAfterDrag(levelOrInputIndex, 1);
            SetCharacterOrangeOutline(&player->mSelectedMember, TRUE);
            SetCharacterOrangeOutline(&player->mActionObject, TRUE);
            StartDrag(levelOrInputIndex);
            SetDragLocked(levelOrInputIndex, TRUE);
            StopDrag(levelOrInputIndex);
            result = FALSE;
        } else {
            SetHoldAfterDrag(levelOrInputIndex, 0);
            SetCharacterOrangeOutline(&player->mSelectedMember, FALSE);
            SetCharacterOrangeOutline(&player->mActionObject, FALSE);
        }
        if (IsCharacterHandleValid(&player->mPointedCharacter) != FALSE || isSoloWazaDrag != 0) {
            heldCharacter = prevPointed.GetCharacter();
            nextCharacter = player->mPointedCharacter.GetCharacter();
            if (nextCharacter != heldCharacter) {
                player->mFgmHandle.Play(SE_ENTER_D);
            }
        }
    }
    return result;
}

// Handles the pen lifting: a tap selects a character, a drag that ends on a partner adds it as a helper.
BOOL ModeField::StopTouchWhileIdle(s32 playerIndex, TPTarget *touched) {
    BOOL result = FALSE;
    FieldPlayer *player = mPlayers[playerIndex];
    Character *nextActionObject;
    Character *nextSelectedMember;
    Character *pressedCharacter;
    Character *releasedCharacter;
    if (player->IsHelpIdle() != FALSE) {
        nextActionObject = player->mActionObject.GetCharacter();
        nextSelectedMember = player->mSelectedMember.GetCharacter();
        pressedCharacter = player->mPressedCharacter.GetCharacter();
        releasedCharacter = touched != NULL ? touched->GetTouchOwner() : 0;
        if (pressedCharacter != NULL) {
            if (releasedCharacter == NULL) {
                if (pressedCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                    if (player->mPointedCharacter.GetCharacter() == releasedCharacter) {
                        if (player->AddHelper(releasedCharacter) != -1) {
                            result = TRUE;
                        }
                    }
                }
            } else if (releasedCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                if (pressedCharacter == releasedCharacter) {
                    nextActionObject = releasedCharacter;
                    nextSelectedMember = NULL;
                } else if (player->mPointedCharacter.GetCharacter() == releasedCharacter) {
                    RemoveActionControl(gCharacterMgr, releasedCharacter);
                    if (player->AddHelper(releasedCharacter) != -1) {
                        result = TRUE;
                    }
                }
            } else if (releasedCharacter->GetCharacterKind() == CHARACTER_KIND_FIELD_POKEMON) {
                if (pressedCharacter == releasedCharacter) {
                    nextActionObject = releasedCharacter;
                    nextSelectedMember = NULL;
                }
            } else if (releasedCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                if (pressedCharacter == releasedCharacter) {
                    nextActionObject = releasedCharacter;
                    nextSelectedMember = NULL;
                }
            } else if (releasedCharacter->GetCharacterKind() == CHARACTER_KIND_NPC) {
                if (pressedCharacter == releasedCharacter) {
                    nextActionObject = releasedCharacter;
                    nextSelectedMember = NULL;
                }
            } else if (releasedCharacter->GetCharacterKind() == CHARACTER_KIND_YAKUMONO) {
                if (pressedCharacter == releasedCharacter) {
                    nextActionObject = releasedCharacter;
                    nextSelectedMember = NULL;
                } else if (player->mPointedCharacter.GetCharacter() == releasedCharacter) {
                    SetDragLocked(gGameData->mPlayerInputIndices[player->mPlayerIndex], TRUE);
                    result = TRUE;
                }
            } else {
                result = FALSE;
            }
            SetCharacterKindOutline(&player->mPointedCharacter, FALSE);
            SetCharacterHandle(&player->mPointedCharacter, 0);
            SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
            if (player->mActionObject.GetCharacter() != nextActionObject) {
                SetCharacterKindOutline(&player->mActionObject, FALSE);
                SetCharacterOrangeOutline(&player->mActionObject, FALSE);
                SetCharacterHandle(&player->mActionObject, nextActionObject);
            }
            SetCharacterKindOutline(&player->mActionObject, TRUE);
            if (player->mSelectedMember.GetCharacter() != nextSelectedMember) {
                SetCharacterKindOutline(&player->mSelectedMember, FALSE);
                SetCharacterOrangeOutline(&player->mSelectedMember, FALSE);
                SetCharacterHandle(&player->mSelectedMember, nextSelectedMember);
            }
            SetCharacterKindOutline(&player->mSelectedMember, TRUE);
        }
    }
    player->mDraggingMember = 0;
    return result;
}

s32 ModeField::StartTouchWhileHelping(s32 playerIndex, TPTarget *touched) {
    FieldPlayer *player = mPlayers[playerIndex];
    Character *touchedCharacter;
    if (player->IsHelpIdle() != FALSE) {
        player->mSelectionTimer = 0xf0;
        touchedCharacter = touched != NULL ? touched->GetTouchOwner() : 0;
        if (touchedCharacter == NULL) {
            player->ClearSelectionsIfIdle(0);
        } else if (touchedCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
            if (player->IsHelper(touchedCharacter) != FALSE) {
                if (player->CanRemoveHelper(touchedCharacter) != FALSE) {
                    touchedCharacter->CancelApproach();
                    player->RemoveHelper(touchedCharacter);
                    player->mFgmHandle.Play(SE_CANCEL01);
                }
            } else if (player->CanAddHelper() != FALSE) {
                if (player->GetHelpActionKind() == touchedCharacter->GetWazaKind()) {
                    RemoveActionControl(gCharacterMgr, touchedCharacter);
                    player->AddHelper(touchedCharacter);
                    player->mFgmHandle.Play(SE_ENTER_B);
                }
            }
        } else {
            touchedCharacter = NULL;
        }
        SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
        SetCharacterHandle(&player->mPressedCharacter, touchedCharacter);
        SetCharacterKindOutline(&player->mPointedCharacter, FALSE);
        SetCharacterHandle(&player->mPointedCharacter, 0);
        SetCharacterKindOutline(&player->mPressedCharacter, TRUE);
        SetCharacterKindOutline(&player->mSelectedMember, TRUE);
        SetCharacterKindOutline(&player->mActionObject, TRUE);
    }
    return 0;
}

BOOL ModeField::UpdateTouchWhileHelping(s32 playerIndex, TPTarget *touched) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player->IsHelpIdle() != FALSE) {
        player->mSelectionTimer = 0xf0;
        SetCharacterKindOutline(&player->mPointedCharacter, FALSE);
        SetCharacterHandle(&player->mPointedCharacter, touched != NULL ? touched->GetTouchOwner() : 0);
        SetCharacterKindOutline(&player->mPressedCharacter, TRUE);
        SetCharacterKindOutline(&player->mSelectedMember, TRUE);
        SetCharacterKindOutline(&player->mActionObject, TRUE);
        SetCharacterKindOutline(&player->mPointedCharacter, TRUE);
    }
    return FALSE;
}

BOOL ModeField::StopTouchWhileHelping(s32 playerIndex, TPTarget *target) {
    mPlayers[playerIndex]->IsHelpIdle();
    return FALSE;
}

s32 ModeField::StartTouchWhileCapturing(s32 playerIndex, TPTarget *touched) {
    s32 result = 0;
    FieldPlayer *player = mPlayers[playerIndex];
    Character *touchedCharacter;
    if (player->IsHelpIdle() != FALSE) {
        player->mSelectionTimer = 0xf0;
        touchedCharacter = touched != NULL ? touched->GetTouchOwner() : 0;
        if (touchedCharacter == NULL) {
            if (player->mCaptureMap != NULL) {
                player->mCaptureMap->PickPokemon(0);
                result = 1;
            }
        } else {
            if (touchedCharacter->TryStartTalkOrScript(playerIndex) != FALSE) {
                player->mFgmHandle.Play(SE_ENTER_B);
            } else {
                touchedCharacter = NULL;
            }
            result = 1;
        }
        SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
        SetCharacterHandle(&player->mPressedCharacter, touchedCharacter);
        SetCharacterKindOutline(&player->mPressedCharacter, TRUE);
    }
    return result != 0 ? 2 : 0;
}

BOOL ModeField::UpdateTouchWhileCapturing(s32 playerIndex, TPTarget *touched) {
    return FALSE;
}

BOOL ModeField::StopTouchWhileCapturing(s32 playerIndex, TPTarget *touched) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player->IsHelpIdle() != FALSE) {
        SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
        SetCharacterHandle(&player->mPressedCharacter, 0);
    }
    return FALSE;
}

s32 ModeField::StartTouchWhileInTrial(s32 playerIndex, TPTarget *touched) {
    s32 result = 0;
    FieldPlayer *player = mPlayers[playerIndex];
    Character *touchedCharacter;
    if (player != NULL && player->mTrial->mHasMap != 0) {
        touchedCharacter = touched != NULL ? touched->GetTouchOwner() : 0;
        if (touchedCharacter == NULL) {
            if (GetTrialMap(player->mTrial) != NULL) {
                GetTrialMap(player->mTrial)->PickPokemon(0);
                result = 1;
            }
        } else {
            if (touchedCharacter->TryStartTalkOrScript(playerIndex) != FALSE) {
                player->mFgmHandle.Play(SE_ENTER_B);
            } else {
                touchedCharacter = NULL;
            }
            result = 1;
        }
        SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
        SetCharacterHandle(&player->mPressedCharacter, touchedCharacter);
        SetCharacterKindOutline(&player->mPressedCharacter, TRUE);
    }
    return result != 0 ? 2 : 0;
}

BOOL ModeField::StopTouchWhileInTrial(s32 playerIndex, TPTarget *touched) {
    return FALSE;
}

BOOL ModeField::UpdateTouchWhileInTrial(s32 playerIndex, TPTarget *touched) {
    return FALSE;
}

s32 ModeField::StartTouchWhileOnPartyMap(s32 playerIndex, TPTarget *touched) {
    FieldPlayer *player = mPlayers[playerIndex];
    s32 result = 0;
    s32 pickResult;
    if (player != NULL) {
        Character *touchedCharacter = touched != NULL ? touched->GetTouchOwner() : 0;
        if (touchedCharacter != NULL) {
            pickResult = player->mPartyMap->PickPokemon(touchedCharacter);
            if (pickResult == 3 || pickResult == 4) {
                player->mFgmHandle.Play(SE_ENTER_B);
                result = 1;
            } else if (pickResult == 5) {
                player->mFgmHandle.Play(SE_CANCEL01);
                result = 1;
            }
        }
    }
    return result != 0 ? 2 : 0;
}

// The player a touch or pad input belongs to; 1 when it is nobody's.
static inline s32 FindPlayerOfInput(s32 inputIndex) {
    GameData *gameData = gGameData;
    s32 playerIndex = 0;
    s32 playerCount = gameData->mPlayerCount;
    for (; playerIndex < playerCount; playerIndex++) {
        if (inputIndex == gameData->mPlayerInputIndices[playerIndex]) {
            return playerIndex;
        }
    }
    return 1;
}

// Routes a new touch to its player, once the menu and the HP gauge have had their claim on it.
s32 ModeField::OnTouchPressed(s32 inputIndex, ScreenPoint *touchPos, TPTarget *touched) {
    s32 result;
    s32 playerIndex;
    FieldPlayer *player;
    if (IsPointOnMenu(mMenuMgr, touchPos->mX, touchPos->mY) != FALSE) {
        return 0;
    }
    if (IsPointOnHpGaugeDisk(&mMenuMgr->mHpGauge, touchPos->mX, touchPos->mY) != FALSE) {
        return 0;
    }
    result = 0;
    playerIndex = FindPlayerOfInput(inputIndex);
    player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_IDLE) {
            if (player->IsHelpRunning() == FALSE) {
                result = StartTouchWhileIdle(playerIndex, touchPos, touched);
            } else {
                result = StartTouchWhileHelping(playerIndex, touched);
            }
        } else if (player->mState == FIELD_PLAYER_STATE_CAPTURE) {
            result = StartTouchWhileCapturing(playerIndex, touched);
        } else if (player->mState == FIELD_PLAYER_STATE_TRIAL) {
            result = StartTouchWhileInTrial(playerIndex, touched);
        } else if (player->mState == FIELD_PLAYER_STATE_PARTY_MAP_WAIT) {
            result = StartTouchWhileOnPartyMap(playerIndex, touched);
        }
    }
    if (result & 1) {
        UpdateInputStateEmpty(&gInputMgr->mPlayerPadInputs[gGameData->mPlayerInputIndices[playerIndex]]);
    }
    return result;
}

BOOL ModeField::OnTouchDown(s32 inputIndex, TPTarget *touched) {
    BOOL result = FALSE;
    s32 playerIndex;
    FieldPlayer *player;
    playerIndex = FindPlayerOfInput(inputIndex);
    player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_IDLE) {
            if (player->IsHelpRunning() == FALSE) {
                result = UpdateTouchWhileIdle(playerIndex, touched);
            } else {
                result = UpdateTouchWhileHelping(playerIndex, touched);
            }
        } else if (player->mState == FIELD_PLAYER_STATE_CAPTURE) {
            result = UpdateTouchWhileCapturing(playerIndex, touched);
        } else if (player->mState == FIELD_PLAYER_STATE_TRIAL) {
            result = UpdateTouchWhileInTrial(playerIndex, touched);
        }
        if (IsCharacterHandleValid(&player->mPressedCharacter) != FALSE) {
            UpdateInputStateEmpty(&gInputMgr->mPlayerPadInputs[gGameData->mPlayerInputIndices[playerIndex]]);
        }
    }
    return result;
}

BOOL ModeField::OnTouchReleased(s32 inputIndex, TPTarget *touched) {
    BOOL result = FALSE;
    FieldPlayer *player;
    s32 playerIndex;
    playerIndex = FindPlayerOfInput(inputIndex);
    player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_IDLE) {
            if (player->IsHelpRunning() == FALSE) {
                result = StopTouchWhileIdle(playerIndex, touched);
            } else {
                result = StopTouchWhileHelping(playerIndex, touched);
            }
        } else if (player->mState == FIELD_PLAYER_STATE_CAPTURE) {
            result = StopTouchWhileCapturing(playerIndex, touched);
        } else if (player->mState == FIELD_PLAYER_STATE_TRIAL) {
            result = StopTouchWhileInTrial(playerIndex, touched);
        }
        SetCharacterKindOutline(&player->mPointedCharacter, FALSE);
        SetCharacterKindOutline(&player->mPressedCharacter, FALSE);
        SetCharacterHandle(&player->mPointedCharacter, 0);
        SetCharacterKindOutline(&player->mActionObject, TRUE);
        SetCharacterKindOutline(&player->mSelectedMember, TRUE);
        player->mDraggingMember = 0;
    }
    return result;
}

// Drops what the player has selected; one mode leaves the open menu up, another keeps selected map objects.
void FieldPlayer::ClearSelections(u32 mode) {
    if (mode <= 1) {
        SetCharacterKindOutline(&mActionObject, FALSE);
        SetCharacterOrangeOutline(&mActionObject, FALSE);
        SetCharacterHandle(&mActionObject, 0);
        SetCharacterKindOutline(&mSelectedMember, FALSE);
        SetCharacterOrangeOutline(&mSelectedMember, FALSE);
        SetCharacterHandle(&mSelectedMember, 0);
        SetCharacterKindOutline(&mUnk_434, FALSE);
        SetCharacterHandle(&mUnk_434, 0);
        SetCharacterKindOutline(&mPressedCharacter, FALSE);
        SetCharacterHandle(&mPressedCharacter, 0);
        if (mode != 1 && mMenuOpenRequested == 0 && mModeField->IsFieldDetailMenuOpen(mPlayerIndex) != FALSE) {
            mModeField->CloseLocalMenu(mPlayerIndex);
        }
        SetCharacterKindOutline(&mPointedCharacter, FALSE);
        SetCharacterHandle(&mPointedCharacter, 0);
    } else if (mode == 2) {
        if (IsCharacterHandleValid(&mActionObject) != FALSE &&
            GetCharacterHandleKind(&mActionObject) != CHARACTER_KIND_YAKUMONO) {
            SetCharacterKindOutline(&mActionObject, FALSE);
            SetCharacterOrangeOutline(&mActionObject, FALSE);
            SetCharacterHandle(&mActionObject, 0);
        }
        SetCharacterKindOutline(&mSelectedMember, FALSE);
        SetCharacterOrangeOutline(&mSelectedMember, FALSE);
        SetCharacterHandle(&mSelectedMember, 0);
        SetCharacterKindOutline(&mUnk_434, FALSE);
        SetCharacterHandle(&mUnk_434, 0);
        if (IsCharacterHandleValid(&mPressedCharacter) != FALSE &&
            GetCharacterHandleKind(&mPressedCharacter) != CHARACTER_KIND_YAKUMONO) {
            SetCharacterKindOutline(&mPressedCharacter, FALSE);
            SetCharacterHandle(&mPressedCharacter, 0);
            if (mMenuOpenRequested == 0 && mModeField->IsFieldDetailMenuOpen(mPlayerIndex) != FALSE) {
                mModeField->CloseLocalMenu(mPlayerIndex);
            }
        }
        if (IsCharacterHandleValid(&mPointedCharacter) != FALSE &&
            GetCharacterHandleKind(&mPointedCharacter) != CHARACTER_KIND_YAKUMONO) {
            SetCharacterKindOutline(&mPointedCharacter, FALSE);
            SetCharacterHandle(&mPointedCharacter, 0);
        }
    }
}

void FieldPlayer::ClearSelectionsIfIdle(s32 mode) {
    if (IsNotHelping() != FALSE) {
        if (mModeField->IsPlayerMenuOpen(mPlayerIndex) == FALSE) {
            ClearSelections(mode);
        }
    }
}

void TurnPlayerTo(s32 playerIndex, Character *character) {
    Vec3 fromPos;
    Vec3 toTarget;
    Player *playerCharacter = GetPlayerCharacter(&gGameData->mParties[playerIndex]);
    fromPos = *playerCharacter->GetPosition();
    toTarget = *character->GetPosition();
    SubtractFromVec(&toTarget, fromPos);
    if (IsZeroVec(&toTarget) == FALSE) {
        NormalizeVec(&toTarget);
        playerCharacter->SetHeading(FX_Atan2(-toTarget.x, -toTarget.z));
    }
    SetKeepTurnedControl(gCharacterMgr, playerCharacter, character, RADIANS_HALF_TURN);
}

void RunPlayerTo(s32 playerIndex, Vec3 *pos) {
    Vec3 fromPos;
    Vec3 toTarget;
    Player *playerCharacter = GetPlayerCharacter(&gGameData->mParties[playerIndex]);
    fromPos = *playerCharacter->GetPosition();
    toTarget = *pos;
    SubtractFromVec(&toTarget, fromPos);
    if (IsZeroVec(&toTarget) == FALSE) {
        NormalizeVec(&toTarget);
        playerCharacter->SetHeading(FX_Atan2(-toTarget.x, -toTarget.z));
    }
    SetRunControl(gCharacterMgr, playerCharacter, pos);
}

void SetPlayerProbeDisabled(s32 playerIndex, u8 disabled) {
    GetPlayerCharacter(&gGameData->mParties[playerIndex])->mDisabled = disabled;
}

void WalkPlayerBack(s32 playerIndex) {
    Vec3 goal;
    Vec3 playerPos;
    s32 heading;
    Player *playerCharacter;
    playerCharacter = GetPlayerCharacter(&gGameData->mParties[playerIndex]);
    goal.z = 0;
    goal.y = 0;
    goal.x = 0;
    heading = playerCharacter->GetHeading();
    goal.x = LookupSin(heading);
    goal.y = 0;
    goal.z = LookupCos(heading);
    goal.y = 0;
    if (goal.x != 0 || goal.z != 0) {
        ResizeVec(&goal, 0x4000);
    }
    playerPos = *playerCharacter->GetPosition();
    AddToVec(&goal, playerPos);
    SetWalkControl(gCharacterMgr, playerCharacter, &goal);
}

void RunPlayerToOffsetX(s32 playerIndex, Vec3 *pos) {
    Player *playerCharacter = GetPlayerCharacter(&gGameData->mParties[playerIndex]);
    Vec3 goal = *pos;
    goal.x += 0x14000;
    SetRunControl(gCharacterMgr, playerCharacter, &goal);
}

void RunPlayerToOffsetZ(s32 playerIndex, Vec3 *pos) {
    Player *playerCharacter = GetPlayerCharacter(&gGameData->mParties[playerIndex]);
    Vec3 goal = *pos;
    goal.z += 0x14000;
    SetRunControl(gCharacterMgr, playerCharacter, &goal);
}

void RunPlayerInCurve(s32 playerIndex, Vec3 *unusedPos) {
    SetRunCurveControl(gCharacterMgr, GetPlayerCharacter(&gGameData->mParties[playerIndex]), -RADIANS_QUARTER_TURN,
                       -0x3ed5, 0x50);
}

BOOL IsPlayerControlDone(s32 playerIndex) {
    return GetPlayerCharacter(&gGameData->mParties[playerIndex])->IsControlDone();
}

void StartPartyRide(s32 playerIndex, Character *character) {
    s32 memberCount;
    s32 memberIndex;
    s32 rideKind;
    s32 species;
    s32 riddenIndex;
    Party *party;
    character->mFlags &= ~COLLISION_FLAG_SOLID;
    memberCount = gGameData->mParties[playerIndex].mMemberCount;
    for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
        Player *member = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
        if (member->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
            member->StartRide(character);
        }
    }
    party = &gGameData->mParties[playerIndex];
    species = character->GetCharacterId();
    if (species == SPECIES_DODO) {
        rideKind = PLAYER_RIDE_KIND_DODO;
    } else if (species == SPECIES_DODORIO) {
        rideKind = PLAYER_RIDE_KIND_DODORIO;
    } else if (species == SPECIES_LAPLACE) {
        rideKind = PLAYER_RIDE_KIND_LAPLACE;
    } else {
        rideKind = PLAYER_RIDE_KIND_NONE;
    }
    SetPartyRideKind(party, rideKind);
    riddenIndex = FindMemberIndex(&gGameData->mParties[playerIndex], character);
    if (riddenIndex != -1) {
        party = &gGameData->mParties[playerIndex];
        if (party->mMembers[riddenIndex].mKind == PARTY_MEMBER_POKEMON) {
            party->mMembers[riddenIndex].mData.mRidden = 1;
        }
    }
}

void StopPartyRide(s32 playerIndex, Vec3 pos, u8 isAnimated, u8 ridePokemonLeaves) {
    GetPlayerCharacter(&gGameData->mParties[playerIndex])->StopRide(&pos, isAnimated, ridePokemonLeaves);
    ClearPartyRide(&gGameData->mParties[playerIndex]);
}

Pokemon *FindRidePokemon(Map *map) {
    Pokemon *pokemon = map->GetPokemonList()->mFirst;
    s32 rideKind;
    while (pokemon != NULL) {
        s32 species = pokemon->GetCharacterId();
        if (species == SPECIES_DODO) {
            rideKind = PLAYER_RIDE_KIND_DODO;
        } else if (species == SPECIES_DODORIO) {
            rideKind = PLAYER_RIDE_KIND_DODORIO;
        } else if (species == SPECIES_LAPLACE) {
            rideKind = PLAYER_RIDE_KIND_LAPLACE;
        } else {
            rideKind = PLAYER_RIDE_KIND_NONE;
        }
        if (rideKind != PLAYER_RIDE_KIND_NONE && pokemon->mKind == POKEMON_KIND_FIELD) {
            return pokemon;
        }
        pokemon = pokemon->mNext;
    }
    return NULL;
}

// Puts the party members with the partner tag into state 107.
void SetPartnerState107(s32 playerIndex) {
    s32 memberCount = gGameData->mParties[playerIndex].mMemberCount;
    s32 memberIndex;
    for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
        Player *memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
        if (memberCharacter != NULL && memberCharacter->mSpawnCharacterId == SPAWN_CHARACTER_ID_PARTNER) {
            memberCharacter->SetState107();
        }
    }
}

s32 GetPokemonCountOverLimit(s32 playerIndex) {
    GameData *gameData = gGameData;
    s32 pokemonLimit = gameData->mPlayerRecords[gameData->mPlayerRecordIndices[playerIndex]].mPokemonMax;
    return CountPokemonTowardLimit(&gameData->mParties[playerIndex]) - pokemonLimit;
}

// Some maps are replaced by another map once a progress variable is set.
s32 RemapMapId(s32 mapId) {
    if (mapId == MAP_VOLCANO_B) {
        if (GetVariable(gMissionState, 0x100001) > 0) {
            return MAP_VOLCANO_N;
        }
    }
    if (mapId == MAP_ENEMYBASE_B) {
        if (GetVariable(gMissionState, 0x100076) > 0) {
            return MAP_ENEMYBASE_B2;
        }
    }
    if (mapId == MAP_ENEMYBASE_C) {
        if (GetVariable(gMissionState, 0x100076) > 0) {
            return MAP_ENEMYBASE_C2;
        }
    }
    if (mapId == MAP_ENEMYBASE_G) {
        if (GetVariable(gMissionState, 0x100076) > 0) {
            return MAP_ENEMYBASE_G2;
        }
    }
    return mapId;
}

static inline BOOL IsRidingSpawnMap(MapParams *params) {
    if (params != NULL) {
        if (params->mUseRide4 != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

static inline BOOL IsPartyRideKeptMap(MapParams *params) {
    if (params != NULL) {
        if (params->mUseSideFollowPoints != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

static inline PartyMember *GetPartyMember(Party *party, s32 index) {
    return &party->mMembers[index];
}

static inline Party *GetPlayerParty(u32 playerIndex) {
    return &gGameData->mParties[playerIndex];
}

// Puts the party where an arrival record says and starts its way in. TRUE if followers were recalled.
s32 ModeField::PlacePartyOnMap(s32 playerIndex, MapRecord *arrivalRecord, Map *map, s32 arrivalKind,
                               BOOL usesArrivalRecord) {
    s32 memberIndex;
    s32 memberCount;
    s32 followersRecalled;
    BOOL leaderOnly;
    Player *memberCharacter;
    followersRecalled = 0;
    leaderOnly = FALSE;
    memberCount = gGameData->mParties[playerIndex].mMemberCount;
    // In a contest only the leader is spawned.
    if (map->mIsCompe != 0) {
        leaderOnly = TRUE;
    }
    Vec3 position = GetMapRecordPosition(map, arrivalRecord);
    SetPartyPosition(GetPlayerParty(playerIndex), &position, map->GetMapRecordHeading(arrivalRecord));
    ResetTrail(GetPlayerParty(playerIndex));
    gMapMgr->SpawnMapPartyCharacters(playerIndex, map, leaderOnly);
    if (IsRidingSpawnMap(map->mParams) != FALSE || IsPartyRideKeptMap(map->mParams) != FALSE) {
        for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
            if (IsPartnerMember(&gGameData->mParties[playerIndex], memberIndex) != FALSE) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    memberCharacter->EnterOutOfPlayState();
                }
            }
        }
    }
    s32 followerIndex = 1;
    if (followerIndex < memberCount) {
        for (; followerIndex < memberCount; followerIndex++) {
            if (GetPartyMember(&gGameData->mParties[playerIndex], followerIndex)->mRecalled != 0) {
                followersRecalled = 1;
            }
        }
    }
    if (usesArrivalRecord != 0) {
        if (arrivalRecord->mArrivalWalkKind == ARRIVAL_WALK_AT_ONCE) {
            RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
            followersRecalled = 1;
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        EnterDelayedSlideInState(memberCharacter, 0, 0);
                    } else if (memberCharacter->GetCharacterKind() != CHARACTER_KIND_NPC) {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else if (arrivalRecord->mArrivalWalkKind == ARRIVAL_WALK_DELAYED) {
            RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
            followersRecalled = 1;
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        EnterDelayedSlideInState(memberCharacter, 18, 200);
                    } else if (memberCharacter->GetCharacterKind() != CHARACTER_KIND_NPC) {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else if (arrivalRecord->mDirection == 100 || arrivalKind == 1) {
            RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
            followersRecalled = 1;
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    position = *memberCharacter->GetPosition();
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER ||
                        memberCharacter->GetCharacterKind() == CHARACTER_KIND_NPC) {
                        // They come from above, each member higher than the one before.
                        position.y += (memberIndex * 40 + 92) << 9;
                        ReturnRecalledMember(GetPartyMember(&gGameData->mParties[playerIndex], memberIndex), &position);
                        memberCharacter->SetPosition(&position);
                        memberCharacter->TryEnterState(44);
                    } else {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else if (arrivalRecord->mDirection == 101) {
            RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
            followersRecalled = 1;
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    position = *memberCharacter->GetPosition();
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER ||
                        memberCharacter->GetCharacterKind() == CHARACTER_KIND_NPC) {
                        position.y += (memberIndex * 40 + 92) << 9;
                        memberCharacter->SetPosition(&position);
                        memberCharacter->TryEnterState(42);
                    } else {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else if (arrivalRecord->mDirection == 102) {
            RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
            followersRecalled = 1;
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        memberCharacter->TryEnterState(PLAYER_STATE_SLIDE_IN);
                    } else if (memberCharacter->GetCharacterKind() != CHARACTER_KIND_NPC) {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else if (arrivalRecord->mDirection == 103) {
            RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
            followersRecalled = 1;
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        memberCharacter->TryEnterState(PLAYER_STATE_FADE_IN);
                    } else if (memberCharacter->GetCharacterKind() != CHARACTER_KIND_NPC) {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else if (arrivalRecord->mDirection == 104) {
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        memberCharacter->TryEnterState(PLAYER_STATE_SPIN_IN);
                    } else if (memberCharacter->GetCharacterKind() != CHARACTER_KIND_NPC) {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else if (arrivalRecord->mUnk_0b != 8) {
            RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
            followersRecalled = 1;
            for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
                if (memberCharacter != NULL) {
                    if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        memberCharacter->TryEnterState(PLAYER_STATE_WALK_IN);
                    } else if (memberCharacter->GetCharacterKind() != CHARACTER_KIND_NPC) {
                        memberCharacter->GetCharacterKind();
                    }
                }
            }
        } else {
            usesArrivalRecord = 0;
            if (GetPartyRideKind(&gGameData->mParties[playerIndex]) == PLAYER_RIDE_KIND_LAPLACE) {
                if (IsPartyRideKeptMap(map->mParams) == FALSE) {
                    usesArrivalRecord = 1;
                    StopPartyRide(playerIndex, position, 1, 1);
                }
            }
        }
    }
    if (arrivalRecord->mSpawnsYakumono != 0 && map->mSpecial != NULL) {
        map->mSpecial->FindOrSpawnYakumono();
    }
    if (usesArrivalRecord == 0) {
        for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
            memberCharacter = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
            if (memberCharacter != NULL) {
                if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_PLAYER ||
                    memberCharacter->GetCharacterKind() == CHARACTER_KIND_NPC) {
                    memberCharacter->TryEnterState(PLAYER_STATE_ARRIVE_WAIT);
                }
            }
        }
    }
    if (followersRecalled == 0 && map->mIsCompe != 0) {
        RecallFollowers(&gGameData->mParties[playerIndex], FALSE);
        followersRecalled = 1;
    }
    return followersRecalled;
}

void ModeField::ClearFreezeFlags() {
    mFreezeFlags = 0;
    RemoveAllActionControls(gCharacterMgr);
}

// Freezes or releases the field for one of the reasons to freeze it; TRUE while any reason remains.
BOOL ModeField::SetFreezeFlag4(BOOL enable) {
    if (enable != 0) {
        SetHpGaugeHideRequestedByFreeze(TRUE);
        mPlayers[0]->SetEnabledFlag32(FALSE);
        gModeMgr->SetPlayerPriorityLimitRaised(gGameData->mLocalPlayerIndex, FALSE);
        if ((mFreezeFlags & 4) == 0) {
            mFreezeFlags |= 4;
            SetAllWaitControls(gCharacterMgr, WAIT_CONTROLS_SKIP_CONTROLLED);
            if (mPlayers[0] != 0) {
                MapSpecial *mapSpecial = mPlayers[0]->mMap->mSpecial;
                if (mapSpecial != NULL) {
                    mapSpecial->SetPaused(TRUE);
                }
            }
        }
        if (mPlayers[0] != 0) {
            mPlayers[0]->RequestAllStopFollowing();
        }
    } else {
        SetHpGaugeHideRequestedByFreeze(FALSE);
        mPlayers[0]->SetEnabledFlag32(TRUE);
        gModeMgr->SetPlayerPriorityLimitRaised(gGameData->mLocalPlayerIndex, TRUE);
        ClearAllCharacterOutlines(gCharacterMgr);
        if ((mFreezeFlags & 4) != 0) {
            mFreezeFlags &= ~4;
            if (mFreezeFlags == 0) {
                RemoveAllActionControls(gCharacterMgr);
            }
            if (mPlayers[0] != 0) {
                MapSpecial *mapSpecial = mPlayers[0]->mMap->mSpecial;
                if (mapSpecial != NULL) {
                    mapSpecial->SetPaused(FALSE);
                }
            }
        }
    }
    if (mFreezeFlags != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::SetFreezeFlag8(BOOL enable, BOOL stopsFollowing) {
    if (enable != 0) {
        SetHpGaugeHideRequested(TRUE);
        if ((mFreezeFlags & 8) == 0) {
            mFreezeFlags |= 8;
            SetAllWaitControls(gCharacterMgr, WAIT_CONTROLS_SKIP_CONTROLLED);
        }
        if (stopsFollowing != 0 && mPlayers[0] != 0) {
            mPlayers[0]->RequestAllStopFollowing();
        }
    } else {
        SetHpGaugeHideRequested(FALSE);
        if ((mFreezeFlags & 8) != 0) {
            mFreezeFlags &= ~8;
            if (mFreezeFlags == 0) {
                RemoveAllActionControls(gCharacterMgr);
            }
        }
    }
    if (mFreezeFlags != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::SetFreezeFlag1(BOOL enable) {
    if (enable != 0) {
        if ((mFreezeFlags & 1) == 0) {
            mFreezeFlags |= 1;
            SetAllWaitControls(gCharacterMgr, WAIT_CONTROLS_SKIP_CONTROLLED);
        }
    } else {
        if ((mFreezeFlags & 1) != 0) {
            mFreezeFlags &= ~1;
            if (mFreezeFlags == 0) {
                RemoveAllActionControls(gCharacterMgr);
            }
        }
    }
    if (mFreezeFlags != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::SetFreezeFlag2(BOOL enable) {
    if (enable != 0) {
        if ((mFreezeFlags & 2) == 0) {
            mFreezeFlags |= 2;
            SetAllWaitControls(gCharacterMgr, WAIT_CONTROLS_SKIP_FOLLOWERS | WAIT_CONTROLS_SKIP_CONTROLLED);
        }
    } else {
        if ((mFreezeFlags & 2) != 0) {
            mFreezeFlags &= ~2;
            if (mFreezeFlags == 0) {
                RemoveAllActionControls(gCharacterMgr);
            }
        }
    }
    if (mFreezeFlags != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::SetFreezeFlag16(BOOL enable) {
    FieldPlayer **playerSlot;
    MapSpecial *mapSpecial;
    if (enable != 0) {
        if ((mFreezeFlags & 0x10) == 0) {
            mFreezeFlags |= 0x10;
            SetAllWaitControls(gCharacterMgr, WAIT_CONTROLS_SKIP_CONTROLLED);
            playerSlot = &mPlayers[0];
            if (*playerSlot != 0) {
                (*playerSlot)->mMap->mWeather.mUpdateDisabled = 1;
                mapSpecial = (*playerSlot)->mMap->mSpecial;
                if (mapSpecial != NULL) {
                    mapSpecial->SetPaused(TRUE);
                }
            }
        }
    } else {
        if ((mFreezeFlags & 0x10) != 0) {
            mFreezeFlags &= ~0x10;
            if (mFreezeFlags == 0) {
                RemoveAllActionControls(gCharacterMgr);
            }
            playerSlot = &mPlayers[0];
            if (*playerSlot != 0) {
                (*playerSlot)->mMap->mWeather.mUpdateDisabled = 0;
                mapSpecial = (*playerSlot)->mMap->mSpecial;
                if (mapSpecial != NULL) {
                    mapSpecial->SetPaused(FALSE);
                }
            }
        }
    }
    if (mFreezeFlags != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL ModeField::PickLineupPokemon(s32 playerIndex, Pokemon *character) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_CAPTURE) {
            if (player->mCaptureMap->PickPokemon(character) != 0) {
                return TRUE;
            }
            return FALSE;
        }
        if (player->mState == FIELD_PLAYER_STATE_TRIAL) {
            if (PickTrialPokemon(player->mTrial, character) != 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

// Notes a Pokemon as used in the running capture, counting each party member only once.
BOOL ModeField::AddUsedPokemon(s32 playerIndex, Pokemon *pokemon, s32 entryKind) {
    FieldPlayer *player = mPlayers[playerIndex];
    Party *party;
    PartyMember *member;
    Character *character;
    u32 i;
    s32 j;
    s32 count;
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_CAPTURE) {
            if (entryKind == LINEUP_ENTRY_MEMBER) {
                party = &gGameData->mParties[player->mCaptureOwner.mPartyIndex];
                for (i = 0; i < party->mMemberCount; i++) {
                    member = &party->mMembers[i];
                    if (member->mKind == PARTY_MEMBER_POKEMON) {
                        character = member->mCharacter.GetCharacter();
                        if (character->GetSpeciesId() == pokemon->GetSpeciesId()) {
                            if (IsAllowedCharacter(character) != FALSE) {
                                j = 0;
                                count = player->mUsedPokemonCount;
                                for (; j < count; j++) {
                                    if (i == player->mUsedPokemon[j].mMemberIndex) {
                                        break;
                                    }
                                }
                                if (j >= count) {
                                    player->mUsedPokemon[count].mMemberIndex = i;
                                    player->mUsedPokemon[player->mUsedPokemonCount].mPokemonId =
                                        pokemon->GetSpeciesId();
                                    player->mUsedPokemonCount++;
                                    return TRUE;
                                }
                            }
                        }
                    }
                }
            } else if (entryKind == LINEUP_ENTRY_NOT_MEMBER) {
                player->mUsedPokemon[player->mUsedPokemonCount].mMemberIndex = -1;
                player->mUsedPokemon[player->mUsedPokemonCount].mPokemonId = pokemon->GetSpeciesId();
                player->mUsedPokemonCount++;
                return TRUE;
            }
        } else if (player->mState == FIELD_PLAYER_STATE_TRIAL) {
            if (entryKind == LINEUP_ENTRY_MEMBER || entryKind == LINEUP_ENTRY_NOT_MEMBER) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL ModeField::ShowMenuCapturePokemon(s32 playerIndex, Pokemon *pokemon) {
    FieldPlayer *player = mPlayers[playerIndex];
    s32 speciesNo;
    s32 species;
    MenuBase *menu;
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_CAPTURE || player->mState == FIELD_PLAYER_STATE_TRIAL) {
            if (playerIndex == gGameData->mLocalPlayerIndex) {
                speciesNo = pokemon->GetNoInKind();
                species = pokemon->GetCharacterId();
                menu = mMenuMgr->mMenu;
                if (menu != NULL) {
                    menu->ShowMenuCapturePokemon(species, speciesNo);
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

BOOL ModeField::HideMenuCapturePokemon(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    MenuBase *menu;
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_CAPTURE || player->mState == FIELD_PLAYER_STATE_TRIAL) {
            if (playerIndex == gGameData->mLocalPlayerIndex) {
                menu = mMenuMgr->mMenu;
                if (menu != NULL) {
                    menu->HideMenuCapturePokemon();
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

void ModeField::RequestLineupToggle(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_CAPTURE) {
            player->mCaptureMap->RequestLineupToggle();
        } else if (player->mState == FIELD_PLAYER_STATE_TRIAL) {
            RequestTrialLineupToggle(player->mTrial);
        }
    }
}

void ModeField::RequestCaptureEnd(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mState == FIELD_PLAYER_STATE_CAPTURE) {
            player->mEndRequested = 1;
            return;
        }
        if (player->mState == FIELD_PLAYER_STATE_TRIAL) {
            player->mEndRequested = 1;
            SetMenuItem19Enabled(playerIndex, FALSE);
            SetMenuItem18Enabled(playerIndex, FALSE);
        }
    }
}

void ModeField::SetOverrideSoundSeq(s32 seqId, s32 fadeFrames) {
    mOverrideSoundSeqId = seqId;
    if (seqId != 0xffff0000) {
        ModeField::StartSoundSeqById(seqId, fadeFrames);
    } else {
        ModeField::StopCurrentSoundSeq(fadeFrames);
    }
}

void ModeField::SetBaseSoundSeq(s32 seqId, s32 fadeFrames) {
    mBaseSoundSeqId = seqId;
    if (mHoldBaseSoundSeq == 0) {
        if (mOverrideSoundSeqId != 0xffff0000) {
            seqId = mOverrideSoundSeqId;
        }
        ModeField::StartSoundSeqById(seqId, fadeFrames);
    }
}

void ModeField::StartSoundSeqById(s32 seqId, s32 fadeFrames) {
    if (mCurrentSoundSeqId != seqId || gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
        mCurrentSoundSeqId = seqId;
        ModeBase::StartSoundSeqById(seqId, fadeFrames);
    }
}

void ModeField::StopCurrentSoundSeq(s32 fadeFrames) {
    ModeBase::StopCurrentSoundSeq(fadeFrames);
    mCurrentSoundSeqId = 0xffff0000;
}

// Builds a capture request at a point: the given Pokemon and others close by, up to eight.
CaptureRequest ModeField::MakeCaptureRequest(const Vec3 *center, Character *character) {
    CaptureRequest result;
    Map *map;
    Pokemon *other;
    Vec3 offset;
    Vec3 centerCopy;
    s32 foundCount;
    s32 scale;
    s32 extent;
    s32 heading;
    s32 distance;
    s32 isNear;
    map = FindMapAtPosition(center);
    result.mPartyIndex = gGameData->mLocalPlayerIndex;
    result.mCaptureMapId = 0;
    result.mTimeLimit = -1;
    result.mPosition.x = center->x;
    result.mPosition.y = center->y;
    result.mPosition.z = center->z;
    result.mCaptureSeqId = SOUND_SEQ_ID(GROUP_CAPTURE_BGM, SEQ_CAPTURE01);
    result.mEncountTextId = 0;
    result.mEncountSpeciesNo = 0;
    result.mClearMessageId = 0;
    if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[result.mPartyIndex]].mPlayerKind == 0) {
        result.mEncountKind = 0;
    } else {
        result.mEncountKind = 1;
    }
    foundCount = 0;
    result.mIcon18Forbidden = 0;
    result.mNoPartners = 0;
    result.mSkipsJoinParty = 0;
    result.mUsesRevive = 0;
    result.mForcedCapture = 0;
    result.mDeletesCaptured = 0;
    result.mRecordsNewPokemon = 1;
    result.mShowsNewPokemon = 1;
    result.mExperienceDisabled = 0;
    result.mUnk_2f = 0;
    if (character != NULL) {
        result.mPokemon.mEntries[0].mSpecies = character->GetSpeciesId();
        result.mPokemon.mEntries[0].mHasCharacter = 1;
        SetCharacterHandle(&result.mPokemon.mEntries[0].mHandle, character);
        // A heading within a quarter turn of zero is replaced by half a turn.
        heading = character != NULL ? character->GetHeading() : foundCount;
        if (ABS(heading) < RADIANS_QUARTER_TURN) {
            heading = RADIANS_HALF_TURN;
        }
        result.mPokemon.mEntries[0].mHeading = heading;
        result.mPokemon.mEntries[0].mNotRemovable =
            (character->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) != 0 ? 1 : 0;
        foundCount++;
    }
    other = map->GetPokemonList()->mFirst;
    while (other != NULL) {
        // Skips party members, hidden ones and any marked to be left out.
        if (other != character) {
            if (other->GetMemberIndex() == 255 && (other->mCharacterFlags & 0x80000) == 0) {
                if (IsNotInHiddenWait(other) != FALSE) {
                    offset = *other->GetShapePosition();
                    centerCopy = *center;
                    SubtractFromVec(&offset, centerCopy);
                    CollCommon &coll = *other;
                    scale = coll.GetShapeScale();
                    extent = other->GetShapeExtent();
                    distance = GetVecLengthXZ(&offset);
                    isNear = distance < MUL_FIXED12_ROUNDED(extent, scale) + 0x8000 ? 1 : 0;
                    if (isNear != 0) {
                        result.mPokemon.mEntries[foundCount].mSpecies = other->GetSpeciesId();
                        result.mPokemon.mEntries[foundCount].mHasCharacter = 1;
                        SetCharacterHandle(&result.mPokemon.mEntries[foundCount].mHandle, other);
                        result.mPokemon.mEntries[foundCount].mHeading = other->mHeading;
                        result.mPokemon.mEntries[foundCount].mNotRemovable =
                            (other->mCharacterFlags & CHARACTER_FLAG_NOT_REMOVABLE) != 0 ? 1 : 0;
                        foundCount++;
                        if (foundCount == 8) {
                            break;
                        }
                    }
                }
            }
        }
        other = other->mNext;
    }
    result.mPokemonCount = foundCount;
    return result;
}

BOOL ModeField::RequestMemberAsk(s32 playerIndex, u32 memberIndex, BOOL enabled) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestMemberAsk(memberIndex, enabled);
    }
    return FALSE;
}

BOOL ModeField::StartSoloAction(s32 playerIndex, s32 memberIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->StartSoloAction(memberIndex);
    }
    return FALSE;
}

BOOL ModeField::RequestMapChangeByEntry(s32 playerIndex, s32 mapId, s32 recordIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestMapChangeByEntry(mapId, recordIndex);
    }
    return TRUE;
}

BOOL ModeField::RequestMapChangeByName(s32 playerIndex, s32 mapId, const char *recordName, s32 exitKind) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestMapChangeByName(mapId, recordName, exitKind);
    }
    return TRUE;
}

BOOL ModeField::RequestMapChangeWithCharacter(s32 playerIndex, s32 mapId, Character *character, bool fades,
                                              u8 isolatesCharacter) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestMapChangeWithCharacter(mapId, character, fades, isolatesCharacter);
    }
    return TRUE;
}

BOOL ModeField::RequestIndexedMapChange(s32 playerIndex, s32 mapIndex, s32 recordIndex, bool usesRecord) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestIndexedMapChange(mapIndex, recordIndex, usesRecord);
    }
    return FALSE;
}

BOOL ModeField::RequestMapChangeWithArrival(s32 playerIndex, s32 mapId, const char *recordName, s32 arrivalKind) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestMapChangeWithArrival(mapId, recordName, arrivalKind);
    }
    return FALSE;
}

BOOL ModeField::RequestIndexedMapChangeNoScript(s32 playerIndex, s32 mapIndex, s32 recordIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestIndexedMapChangeNoScript(mapIndex, recordIndex);
    }
    return FALSE;
}

BOOL ModeField::RequestCompe(s32 playerIndex, s32 scriptId) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestCompe(scriptId);
    }
    return FALSE;
}

BOOL ModeField::CancelCompe(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->CancelCompe();
    }
    return FALSE;
}

BOOL ModeField::IsCompeRunning(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->IsCompeRunning();
    }
    return FALSE;
}

s32 ModeField::GetCompeScore(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->mCompeResult.mCompeScore;
    }
    return 0;
}

s32 ModeField::GetCompeTimer(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->mCompeTimer;
    }
    return 0;
}

BOOL ModeField::IsKeepingBestResults(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->IsKeepingBestResults();
    }
    return FALSE;
}

s32 ModeField::GetTrialScore(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->GetTrialScore();
    }
    return 0;
}

void ModeField::AddTrialScore(s32 playerIndex, s32 score) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->AddTrialScore(score);
    }
}

s32 ModeField::GetTrialRemovedCount(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->GetTrialRemovedCount();
    }
    return 0;
}

s32 ModeField::GetPlayerTrialTime(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->GetPlayerTrialTime();
    }
    return 0;
}

void ModeField::NopModeBase(s32 playerIndex, s32 unused) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->NopFieldPlayer(unused);
    }
}

BOOL ModeField::StartTalk(s32 playerIndex, s32 messageId, Character *character) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->StartTalk(messageId, character);
    }
    return FALSE;
}

BOOL ModeField::AddMessagePair(s32 playerIndex, Pokemon *firstCharacter, Pokemon *secondCharacter) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->AddMessagePair(firstCharacter, secondCharacter);
    }
    return FALSE;
}

BOOL ModeField::SetHelpMessage(s32 playerIndex, s32 messageId, Character *firstCharacter, Character *secondCharacter,
                               Character *thirdCharacter) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->SetHelpMessage(messageId, firstCharacter, secondCharacter, thirdCharacter);
    }
    return FALSE;
}

BOOL ModeField::SetHelpDoneScript(s32 playerIndex, s32 scriptId) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->SetHelpDoneScript(scriptId);
    }
    return FALSE;
}

BOOL ModeField::RequestMenuOpen(s32 playerIndex, BOOL open) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestMenuOpen(open);
    }
    return FALSE;
}

void ModeField::SetMenuBlocked(s32 playerIndex, bool blocked) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->SetMenuBlocked(blocked);
    }
}

BOOL ModeField::StopMenuTint(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->StopMenuTint();
    }
    return FALSE;
}

BOOL ModeField::RequestReload(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestReload();
    }
    return FALSE;
}

// Tells the menu screen what was pointed at, a Pokemon, a member or an object, and marks a Pokemon as seen.
BOOL ModeField::ShowCharacterInMenu(s32 playerIndex, Character *character) {
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        if (IsItemObtained(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]], 12) != FALSE &&
            character != NULL) {
            s32 showsPokemon = 0;
            s32 showsWithoutDetails = 0;
            s32 showsMemberPokemon = 0;
            s32 showsYakumono = 0;
            s32 shownId;
            s32 zukanNo;
            s32 shownKind;
            shownKind = character->GetShownKind();
            if (shownKind == CHARACTER_KIND_FIELD_POKEMON) {
                // A hidden Pokemon is shown without details and is not marked as seen.
                if (character->IsHidden() != FALSE) {
                    showsWithoutDetails = 1;
                    shownId = character->GetShownId();
                    zukanNo = character->GetZukanNo();
                } else {
                    showsPokemon = 1;
                    shownId = character->GetShownId();
                    zukanNo = character->GetZukanNo();
                    SetZukanEntrySeen(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]],
                                      zukanNo);
                }
            } else if (shownKind == CHARACTER_KIND_FOLLOWER) {
                if (character->GetMemberIndex() != 255) {
                    showsMemberPokemon = 1;
                    shownId = character->GetShownId();
                    zukanNo = character->GetZukanNo();
                    SetZukanEntrySeen(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]],
                                      zukanNo);
                }
            } else if (shownKind == CHARACTER_KIND_YAKUMONO) {
                showsYakumono = 1;
                shownId = character->GetShownId();
                zukanNo = character->GetZukanNo();
                NopRecordYakumonoSeen(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]],
                                      zukanNo);
            }
            if (shownId != 0 && zukanNo != 0) {
                if (showsPokemon != 0) {
                    RequestMenu(FIELD_MENU_REQUEST_POKEMON, shownId, zukanNo, 0);
                } else if (showsWithoutDetails != 0) {
                    RequestMenu(FIELD_MENU_REQUEST_HIDDEN_POKEMON, shownId, zukanNo, 0);
                } else if (showsMemberPokemon != 0) {
                    RequestMenu(FIELD_MENU_REQUEST_PARTY_POKEMON, shownId, zukanNo, 0);
                } else if (showsYakumono != 0) {
                    RequestMenu(FIELD_MENU_REQUEST_YAKUMONO, shownId, zukanNo, 0);
                }
            } else {
                RequestMenu(FIELD_MENU_REQUEST_CLOSE, 0, 0, 0);
            }
        }
    }
    return TRUE;
}

BOOL ModeField::OpenPlayerCaptureMenu(s32 playerIndex) {
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        RequestMenuByKind(mMenuMgr, MENU_KIND_CAPTURE, 128, 96, 0);
    }
    return TRUE;
}

s32 ModeField::OpenPlayerContestMenu(s32 playerIndex) {
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        RequestMenuByKind(mMenuMgr, MENU_KIND_CONTEST, 128, 96, 0);
    }
    return 1;
}

BOOL ModeField::OpenPlayerNoteTapMenu(s32 playerIndex) {
    FieldPlayer *player;
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        player = mPlayers[playerIndex];
        if (player != NULL) {
            Map *map = player->mMap;
            if (map != NULL) {
                RequestNoteTapMenu(mMenuMgr, map->mMapId);
            }
        }
    }
    return TRUE;
}

BOOL ModeField::CloseLocalMenu(s32 playerIndex) {
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        RequestMenu(FIELD_MENU_REQUEST_CLOSE, 0, 0, 0);
    }
    return TRUE;
}

s32 ModeField::OpenMenuMiniMap(s32 playerIndex, Map *map) {
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        RequestMapMenu(mMenuMgr, map->mMapId);
    }
    return 1;
}

BOOL ModeField::SetupCaptureMenuButtons(s32 playerIndex) {
    MenuBase *x;
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        x = mMenuMgr->mMenu;
        if (x != NULL) {
            x->OpenMenuIconSet(16);
        }
    }
    return TRUE;
}

BOOL ModeField::SetMenuItem19Enabled(s32 playerIndex, BOOL enabled) {
    FieldPlayer *player;
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        player = mPlayers[playerIndex];
        if (player != NULL) {
            s32 state = player->mState;
            if (state == 14 || state == 15 || state == 16 || state == 69 || state == 71 || state == 73) {
                return player->SetMenuItem19Enabled(enabled);
            }
        }
    }
    return FALSE;
}

BOOL ModeField::SetMenuItem18Enabled(s32 playerIndex, BOOL enabled) {
    FieldPlayer *player;
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        player = mPlayers[playerIndex];
        if (player != NULL) {
            s32 state = player->mState;
            if (state == 14 || state == 15 || state == 16 || state == 69 || state == 71 || state == 73) {
                return player->SetMenuItem18Enabled(enabled);
            }
        }
    }
    return FALSE;
}

BOOL ModeField::SetCaptureMenuLocked(s32 playerIndex, BOOL locked) {
    FieldPlayer *player;
    MenuBase *menu;
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        player = mPlayers[playerIndex];
        if (player != NULL) {
            s32 state = player->mState;
            if (state == 15 || state == 16 || state == 69 || state == 71) {
                if (locked != 0) {
                    menu = mMenuMgr->mMenu;
                    if (menu != NULL) {
                        menu->SlideOutMenuEscapeIcons();
                    }
                } else {
                    menu = mMenuMgr->mMenu;
                    if (menu != NULL) {
                        menu->ShowMenuEscapeIcons();
                    }
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

s32 ModeField::RequestRemoveMember(s32 playerIndex, u32 memberIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        return player->RequestRemoveMember(memberIndex);
    }
    return 0;
}

void ModeField::OpenPlayerMenu(u8 playerIndex, BOOL isOverLimit) {
    if (IsPlayerMenuOpen(playerIndex) == FALSE) {
        SetItemObtained(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]], 12);
        if (GetPlayerCharacter(&gGameData->mParties[playerIndex]) != NULL) {
            if (isOverLimit != 0) {
                RequestMenu(FIELD_MENU_REQUEST_POKEMON_FROM_MAP, 0, 0, 0);
            } else {
                RequestMenu(FIELD_MENU_REQUEST_PLAYER, 0, 0, mMenuOpenMode == 1);
            }
        } else {
            if (isOverLimit != 0) {
                RequestMenuByKind(mMenuMgr, MENU_KIND_POKEMON_FROM_MAP, 128, 96, 0);
            } else {
                RequestMenuByKind(mMenuMgr, MENU_KIND_PLAYER, 128, 96, 0);
            }
        }
    }
}

void ModeField::ClosePlayerMenu(u8 playerIndex) {
    if (IsPlayerMenuOpen(playerIndex) != FALSE) {
        RequestMenu(FIELD_MENU_REQUEST_CLOSE, 0, 0, 0);
    }
}

BOOL ModeField::IsPlayerMenuOpen(u8 playerIndex) {
    if (mPlayers[playerIndex] != 0) {
        if (IsItemObtained(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[playerIndex]], 12) != FALSE) {
            return IsNonDetailMenuOpen(mMenuMgr);
        }
    }
    return FALSE;
}

BOOL ModeField::IsFieldDetailMenuOpen(u8 playerIndex) {
    return IsDetailMenuOpen(mMenuMgr);
}

s32 ModeField::GetCaptureTime(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mCaptureMap != NULL) {
            return player->mCaptureMap->GetClockFrames();
        }
        if (player->mTrial != NULL) {
            return GetTrialTime(player->mTrial);
        }
    }
    return 0;
}

BOOL ModeField::IsCaptureTimed(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mCaptureMap != NULL) {
            return player->mCaptureMap->HasTimeLimit();
        }
        if (player->mTrial != NULL) {
            return IsTrialTimed(player->mTrial);
        }
    }
    return FALSE;
}

BOOL ModeField::IsPointOnCaptureMenu(s32 x, s32 y) {
    FieldPlayer *player = mPlayers[gGameData->mLocalPlayerIndex];
    if (player != NULL && (player->mCaptureMap != NULL || player->mTrial != NULL)) {
        return IsPointOnMenu(mMenuMgr, x, y);
    }
    return FALSE;
}

void ModeField::StartScreenTelop(s32 rowId, s32 variant) {
    mTelop.StartEx(rowId, variant);
}

BOOL ModeField::IsScreenTelopDone() {
    if (mTelop.IsDone() == FALSE) {
        return TRUE;
    }
    return FALSE;
}

void ModeField::ClearHpGaugeHidden() {
    mHpGaugeHidden = 0;
}

void ModeField::SetHpGaugeHideRequested(BOOL requested) {
    mHpGaugeHideRequested = requested;
}

void ModeField::SetHpGaugeHideRequestedByFreeze(BOOL requested) {
    mHpGaugeHideRequestedByFreeze = requested;
}

void ModeField::SetHpGaugeShowRequested(BOOL requested) {
    mHpGaugeShowRequested = requested;
}

void ModeField::SetHpGaugeEnabled(BOOL enabled) {
    mHpGaugeEnabled = enabled;
}

void ModeField::SetHpGaugeShowNowRequested(bool requested) {
    mHpGaugeShowNowRequested = requested;
    if (requested != 0) {
        ShowMenuHpGauge(gMenuMgr);
    }
}

// Slides the HP gauge off while a hide condition holds; it returns after mHpGaugeShowTimer runs out.
void ModeField::UpdateHpGaugeSlide() {
    GameData *gameData = gGameData;
    u16 playerIndex = gameData->mLocalPlayerIndex;
    s32 hideOrSlideState;
    if (mHpGaugeEnabled == 0) {
        hideOrSlideState = 1;
    } else {
        hideOrSlideState = 0;
    }
    if (IsItemObtained(&gameData->mPlayerRecords[gameData->mPlayerRecordIndices[playerIndex]], 12) == FALSE) {
        hideOrSlideState = 1;
    }
    if (mHpGaugeHideRequested != 0) {
        hideOrSlideState = 1;
    }
    if (mHpGaugeHideRequestedByFreeze != 0) {
        hideOrSlideState = 1;
    }
    if (mHpGaugeShowRequested != 0) {
        hideOrSlideState = 0;
    }
    if (mHpGaugeShowNowRequested != 0) {
        hideOrSlideState = 0;
        mHpGaugeShowTimer = hideOrSlideState;
    }
    if (mHpGaugeShowTimer != 0) {
        mHpGaugeShowTimer--;
    }
    if (mHpGaugeHidden != 0) {
        if (mHpGaugeDeleteTimer != 0) {
            mHpGaugeDeleteTimer--;
            if (mHpGaugeDeleteTimer == 0) {
                ReleaseMenuHpGauge(mMenuMgr);
            }
        }
    }
    if (hideOrSlideState != 0) {
        mHpGaugeShowTimer = 20;
        if (mHpGaugeHidden == 0) {
            hideOrSlideState = 1;
            mMenuMgr->mHpGauge.mSlideState = hideOrSlideState;
            mHpGaugeHidden = hideOrSlideState;
            mHpGaugeDeleteTimer = 20;
        }
    } else {
        if (mHpGaugeHidden != 0) {
            if (mHpGaugeShowTimer == 0) {
                if (mPlayers[playerIndex]->mMenuOpenRequested == 0) {
                    hideOrSlideState = HP_GAUGE_SLIDE_BACK;
                    mMenuMgr->mHpGauge.mSlideState = hideOrSlideState;
                    mHpGaugeHidden = 0;
                    ShowMenuHpGauge(mMenuMgr);
                }
            }
        }
    }
}

s32 FieldPlayer::ResetCameraToPlayer(s32 frames) {
    if (mMapSnatch != NULL) {
        s32 isMapFollowing = mMapSnatch->TryMapFollowWithCamera(mCamera, frames);
        if (isMapFollowing != 0) {
            return isMapFollowing;
        }
    }
    mCamera->FollowLocalParty(frames);
}

BOOL ModeField::RequestSave(s32 saveKind, s32 saveArgument) {
    FieldPlayer *player = mPlayers[gGameData->mLocalPlayerIndex];
    if (player != NULL) {
        return player->RequestSave(saveKind, saveArgument);
    }
    return FALSE;
}

BOOL ModeField::IsSaveDone() {
    FieldPlayer *player = mPlayers[gGameData->mLocalPlayerIndex];
    if (player != NULL) {
        return player->IsSaveDone();
    }
    return FALSE;
}

CharacterJump::CharacterJump() : mDone(1) {}

FieldPlayer::FieldPlayer(u8 playerIndex, ModeField *modeField)
    : mModeField(modeField), mState(FIELD_PLAYER_STATE_STOPPED), mStep(0), mPlayerIndex(playerIndex), mDisabledFlags(0),
      mDraggingMember(0), mPrevDraggingMember(0), mCaptureRequested(0), mCaptureForced(0), mMenuOpenRequested(0),
      mMenuBlocked(0), mReloadRequested(0), mRecallRequested(0), mUnk_18(0), mCamera(0), mPrevMapId(0), mNextMapId(0),
      mNextMapIndex(0), mCompeStartRequested(0), mTalkMessageId(0), mMessagePairCount(0), mCancelsIdleScript(0),
      mIdleScriptId(0), mIdleScriptDelay(0), mIdleScriptTimer(0), mDelayedScriptTimer(0), mDelayedScriptId(0),
      mKeepsCaptureEndScript(0), mCaptureEndScriptId(0), mCaptureMap(NULL), mEncountWipe(NULL), mTrialRequested(0),
      mTrial(0), mSelectionTimer(0), mCyanOutlineTimer(0), mHelpState(0), mHelpDoneScriptId(0), mUnk_580(0),
      mUnk_584(0), mRemoveMemberIndex(-1), mPartyMap(NULL), mEntryScriptId(0), mLoadedSave(NULL), mRestartScriptId(0),
      mStaffrollRequested(0), mDeliveryFinishRequested(0), mMemberAskRequested(0), mSoloActionObject(0),
      mCompeScriptId(0), mMissionClearTelopRequested(0), mTelopRequested(0), mItemRequested(0), mEffectRequested(0),
      mEffects(0), mTelopStep(0), mMenuCloseScriptId(0), mCaptureBlockScriptId(0), mHealAmount(0), mHealTimer(0) {
    mCamera = gMapMgr->AllocCamera(playerIndex);
    if (playerIndex == gGameData->mLocalPlayerIndex) {
        gMapMgr->mMainCamera = mCamera;
    }
    mTrialResult.mCleared = 0;
    mTrialResult.mEndRequested = 0;
    mTrialResult.mKeepsBestResults = 0;
    mTrialResult.mUnk_03 = 0;
    mTrialResult.mScore = 0;
    mTrialResult.mCaptureCount = 0;
    mTrialResult.mPlayFrames = 0;
    mTrialTime = 0;
}

FieldPlayer::~FieldPlayer() {
    if (mCamera != NULL) {
        gMapMgr->FreeCamera(mCamera);
    }
    if (mSoloActionObject != NULL) {
        delete mSoloActionObject;
    }
    if (mMapSnatch != NULL) {
        ReleaseLoadedMap(gMapMgr, mMap);
    }
    if (mCaptureMap != NULL) {
        ReleaseLoadedMap(gMapMgr, mCaptureMap);
    }
    if (mTrial != NULL) {
        delete mTrial;
    }
    if (mEffects != NULL) {
        delete mEffects;
    }
    if (mLoadedSave != NULL) {
        ::operator delete(mLoadedSave);
    }
}

CharacterJump::~CharacterJump() {}

void FieldPlayer::StoreScriptFields(SaveData *saveData) {
    if (mMapSnatch != NULL) {
        mMapSnatch->SaveMapState(saveData);
    }
    saveData->mScriptFields.mIsWritten = 1;
    saveData->mScriptFields.mIdleScriptTimer = mIdleScriptTimer;
    saveData->mScriptFields.mIdleScriptDelay = mIdleScriptDelay;
    saveData->mScriptFields.mIdleScriptId = mIdleScriptId;
    saveData->mScriptFields.mCancelsIdleScript = mCancelsIdleScript;
    saveData->mScriptFields.mDelayedScriptTimer = mDelayedScriptTimer;
    saveData->mScriptFields.mDelayedScriptId = mDelayedScriptId;
    saveData->mScriptFields.mKeepsCaptureEndScript = mKeepsCaptureEndScript;
    saveData->mScriptFields.mCaptureEndScriptId = mCaptureEndScriptId;
    saveData->mScriptFields.mCaptureBlockScriptId = mCaptureBlockScriptId;
    saveData->mScriptFields.mHelpDoneScriptId = mHelpDoneScriptId;
}

void FieldPlayer::LoadScriptFields(SaveData *saveData) {
    if (saveData->mScriptFields.mIsWritten != 0) {
        mIdleScriptTimer = saveData->mScriptFields.mIdleScriptTimer;
        mIdleScriptDelay = saveData->mScriptFields.mIdleScriptDelay;
        mIdleScriptId = saveData->mScriptFields.mIdleScriptId;
        mCancelsIdleScript = saveData->mScriptFields.mCancelsIdleScript;
        mDelayedScriptTimer = saveData->mScriptFields.mDelayedScriptTimer;
        mDelayedScriptId = saveData->mScriptFields.mDelayedScriptId;
        mKeepsCaptureEndScript = saveData->mScriptFields.mKeepsCaptureEndScript;
        mCaptureEndScriptId = saveData->mScriptFields.mCaptureEndScriptId;
        mCaptureBlockScriptId = saveData->mScriptFields.mCaptureBlockScriptId;
        mHelpDoneScriptId = saveData->mScriptFields.mHelpDoneScriptId;
    }
}

inline s32 GetScenarioMapMissionId(const MissionData *missionData, s32 missionId) {
    s32 k;
    if (missionId < 0x1000) {
        return missionId;
    }
    k = missionId - 0x1000;
    if (k < 0) {
        k = 0;
    }
    return missionData->mScenarioList[k].mMapMissionId;
}

inline s32 GetCurrentMapMissionId(const MissionData *missionData) {
    return GetScenarioMapMissionId(missionData, missionData->mMissionId);
}

// Loads the party from the save and creates the map the player starts on.
void LoadPlayerMap(FieldPlayer *fieldPlayer, SaveData *saveData) {
    fieldPlayer->ClearQueuedScripts(FALSE);
    ResetTrail(&gGameData->mParties[fieldPlayer->mPlayerIndex]);
    CopyPartyFromSaveData(&gGameData->mParties[fieldPlayer->mPlayerIndex], saveData);
    if (saveData != NULL && saveData->mMapState.mIsWritten != 0) {
        MapLoadParams mapParams;
        mapParams.mMapId = saveData->mMapState.mMapId;
        mapParams.mMapMissionId = GetCurrentMapMissionId(gMissionData);
        mapParams.mUpdateMode = MAP_UPDATE_MODE_IN_VIEW;
        mapParams.mReusesLoadedMap = 0;
        mapParams.mIsFreeMode = gMissionState->mIsFreeMode;
        mapParams.mIsCompe = 0;
        mapParams.mUnk_0e = 0;
        mapParams.mUsesCommonEntry = 0;
        fieldPlayer->mMap = LoadFieldMap(gMapMgr, &mapParams, saveData);
    } else {
        fieldPlayer->mMap = CreateMissionMap(gMissionState);
        AddStatEntry(gPlayStats, 0x41000000, fieldPlayer->mMapSnatch->mParams->mStatIndex, 1);
    }
    if (fieldPlayer->mModeField->mMissionState->mMissionId != 0x1012) {
        LoadMapSoundGroup(fieldPlayer->mMapSnatch);
    }
    MapSnatch *map = fieldPlayer->mMapSnatch;
    map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
    map->mFgmFadeTimer = 60;
    fieldPlayer->ResetCameraToPlayer(0);
    gMapMgr->SpawnMapPartyCharacters(fieldPlayer->mPlayerIndex, fieldPlayer->mMap, FALSE);
    fieldPlayer->mModeField->OpenMenuMiniMap(fieldPlayer->mPlayerIndex, fieldPlayer->mMap);
    SetDragEnabled(*fieldPlayer->mModeField, gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], TRUE);
    fieldPlayer->LoadScriptFields(saveData);
    fieldPlayer->mState = FIELD_PLAYER_STATE_IDLE;
    fieldPlayer->mStep = 90;
}

void FieldPlayer::ReleaseMap() {
    mCarriedPokemonId = 0;
    ResetTrail(&gGameData->mParties[mPlayerIndex]);
    gMapMgr->ReleaseMapPartyCharacters(mPlayerIndex);
    ReleaseLoadedMap(gMapMgr, mMap);
    mMapSnatch = NULL;
    RemoveUnusedDataFiles(GetDataFileCache());
    FreeAllReleasedVramRefs(gTextureVramMgr);
    if (mKeepsCaptureEndScript == 0) {
        mCaptureEndScriptId = 0;
        mKeepsCaptureEndScript = 0;
    }
    mState = FIELD_PLAYER_STATE_MAP_RELEASED;
}

void FieldPlayer::RequestMapLoad() {
    mState = FIELD_PLAYER_STATE_MAP_LOAD;
}

BOOL FieldPlayer::IsMosaicShakeRequested() {
    return FALSE;
}

// Steps the telop sequence: fade, show the telop with its jingle, fade back.
void FieldPlayer::UpdateTelop() {
    u16 step = mTelopStep;
    if (step == FIELD_TELOP_IDLE) {
        return;
    }
    if (step == FIELD_TELOP_START) {
        MapSnatch *map;
        mTelopStep = step + 1;
        gModeMgr->StopCurrentSoundSeq(30);
        map = mMapSnatch;
        map->mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
        map->mFgmFadeTimer = 30;
    } else if (step < FIELD_TELOP_SHOW) {
        mTelopStep = step + 1;
    } else if (step == FIELD_TELOP_SHOW) {
        u32 telopCode;
        mTelopStep = FIELD_TELOP_WAIT;
        telopCode = mTelopCode;
        if (telopCode < 100) {
            telopCode += 16;
        } else if (telopCode < 200) {
            telopCode -= 73;
        } else {
            telopCode -= 170;
        }
        mModeField->StartScreenTelop(telopCode, 0);
        gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_MISSION_START, SEQ_MISSION_START), 0);
    } else if (step < FIELD_TELOP_END) {
        if (mModeField->IsScreenTelopDone() != FALSE) {
            return;
        }
        if (gModeMgr->IsModeSoundSeqPlaying() != FALSE) {
            return;
        }
        mTelopStep = mTelopStep + 1;
    } else {
        MapSnatch *map;
        mModeField->StartScreenTelop(TELOP_ID_NONE, 0);
        StartMapExtraTint(mMapSnatch, 0x7fff, 10);
        mModeField->SetFreezeFlag8(FALSE, FALSE);
        mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[mPlayerIndex], TRUE);
        SetEnabledFlag16(TRUE);
        gModeMgr->ResetSoundGroups();
        gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
        gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
        gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
        LoadMapSoundGroup(mMapSnatch);
        mModeField->SetBaseSoundSeq(mModeField->GetBaseSoundSeqId(), 120);
        map = mMapSnatch;
        map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
        map->mFgmFadeTimer = 120;
        mTelopStep = FIELD_TELOP_IDLE;
    }
}

// Runs each frame: restores HP a point at a time, with a sound, until the amount is used or HP is full.
void FieldPlayer::UpdateHealing() {
    if (mHealAmount > 0) {
        if (mHealTimer == 0) {
            if (gMenuMgr->mHp >= gMenuMgr->mHpGauge.mHpMax) {
                mHealAmount = 0;
                mHealTimer = 0;
            } else {
                IncrementMenuHpGaugeHp(gMenuMgr);
                mFgmHandles[mHealAmount % 4].Play(SE_ICON_HEAL);
                mHealAmount = mHealAmount - 1;
                if (mHealAmount == 0 || gMenuMgr->mHp >= gMenuMgr->mHpGauge.mHpMax) {
                    if (mHealShowsEffect != 0) {
                        SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, FALSE);
                    }
                    mHealTimer = 0;
                } else {
                    if (mHealShowsEffect != 0) {
                        SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, TRUE);
                    }
                    mHealTimer = 10;
                }
            }
        } else {
            mHealTimer = mHealTimer - 1;
            if (mHealTimer == 0) {
                if (gMenuMgr->mHp >= gMenuMgr->mHpGauge.mHpMax) {
                    if (mHealShowsEffect != 0) {
                        SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, FALSE);
                    }
                    mHealAmount = 0;
                    mHealTimer = 0;
                } else {
                    IncrementMenuHpGaugeHp(gMenuMgr);
                    mFgmHandles[mHealAmount % 4].Play(SE_ICON_HEAL);
                    mHealAmount = mHealAmount - 1;
                    if (mHealAmount == 0 || gMenuMgr->mHp >= gMenuMgr->mHpGauge.mHpMax) {
                        if (mHealShowsEffect != 0) {
                            SetHpGaugeEffectVisible(&gMenuMgr->mHpGauge, FALSE);
                        }
                        mHealTimer = 0;
                    } else {
                        mHealTimer = 10;
                    }
                }
            }
        }
        SetHp(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]], gMenuMgr->mHp);
    }
}

// Always FALSE; TRUE would answer messages and start member actions without a touch.
BOOL FieldPlayer::IsAutoMode() {
    return FALSE;
}

GameData *GetGameData() {
    return gGameData;
}

PlayerRecord *GetPlayerRecord(GameData *gameData, s32 playerIndex) {
    return &gameData->mPlayerRecords[gameData->mPlayerRecordIndices[playerIndex]];
}

InputMgr *GetInputMgr() {
    return gInputMgr;
}

u16 GetPlayerInputIndex(GameData *gameData, s32 playerIndex) {
    return gameData->mPlayerInputIndices[playerIndex];
}

Party *GetParties(GameData *gameData) {
    return gameData->mParties;
}

Party *GetPartyAt(Party *parties, s32 playerIndex) {
    return &parties[playerIndex];
}

void SetHitDisabled(Player *character, u8 value) {
    character->mHitDisabled = value;
}

EffectMgr *Map::GetEffectMgr() {
    return &mEffectMgr;
}

MapYakumonoList *Map::GetYakumonoList() {
    return &mYakumonoList;
}

Yakumono *MapYakumonoList::GetFirstYakumono() {
    return mHead;
}

Yakumono *Yakumono::GetNextYakumono() {
    return mNext;
}

BOOL Pokemon::IsClaimed() {
    return mClaimed;
}

void Map::SetMapSunlightPaused(BOOL paused) {
    if (mSpecial != NULL) {
        mSpecial->SetSunlightPaused(paused);
    }
}

void Map::SetMapSpecialPaused(BOOL paused) {
    if (mSpecial != NULL) {
        mSpecial->SetPaused(paused);
    }
}

TrialData *GetTrialData() {
    return gTrialData;
}

PlayStats *GetPlayStats() {
    return gPlayStats;
}

s8 InfoHpGauge::GetPartnerGauge() {
    return mPartnerGauge;
}

s16 InfoHpGauge::GetPartnerGaugeFraction() {
    return mPartnerGaugeFraction;
}

PokemonRecord *PokemonDataTable::GetPokemonRecord(s32 pokemonId) {
    return mEntries[pokemonId].mRecord;
}

MissionState *GetMissionState() {
    return gMissionState;
}

MissionData *GetMissionData() {
    return gMissionData;
}

BOOL MissionData::IsMissionNonFreeByIdOrFirstFlag() {
    s32 result = 0;
    s32 missionId = mMissionId;
    if (missionId != 0) {
        if (missionId <= 20) {
            result = 1;
        } else if (missionId >= 0x1000) {
            missionId -= 0x1000;
            if (missionId < 0) {
                missionId = 0;
            }
            if (mScenarioList[missionId].mFirstNonFreeFlag != 0) {
                result = 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

BOOL MissionData::IsMissionNonFreeBySecondFlag() {
    s32 result = 0;
    s32 missionId = mMissionId;
    if (missionId != 0 && missionId > 20 && missionId >= 0x1000) {
        missionId -= 0x1000;
        if (missionId < 0) {
            missionId = 0;
        }
        if (mScenarioList[missionId].mSecondNonFreeFlag != 0) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

s32 MissionData::GetMapMissionId(s32 missionId) {
    s32 k;
    if (missionId < 0x1000) {
        return missionId;
    }
    k = missionId - 0x1000;
    if (k < 0) {
        k = 0;
    }
    return mScenarioList[k].mMapMissionId;
}

u8 Map::GetMapStatIndex() {
    return mParams->mStatIndex;
}

MapMgr *GetMapMgr() {
    return gMapMgr;
}

MenuMgr *GetMenuMgr() {
    return gMenuMgr;
}

void SetWeatherLayersHidden(Map *character, u8 value) {
    character->mWeather.mLayersHidden = value;
}

s32 MissionState::GetMissionId() {
    return mMissionId;
}

CharacterList *Map::GetCharacterList() {
    return &mCharacterList;
}

Player *CharacterList::GetFirstCharacter() {
    return mFirst;
}

void SetMapTint0Disabled(Character *character, BOOL enabled) {
    if (enabled != 0) {
        character->mCharacterFlags |= CHARACTER_FLAG_MAP_TINT0_DISABLED;
    } else {
        character->mCharacterFlags &= ~CHARACTER_FLAG_MAP_TINT0_DISABLED;
    }
}

Player *Player::GetNextCharacter() {
    return mNextCharacter;
}

Pokemon *PokemonList::GetFirstMapPokemon() {
    return mFirst;
}

Pokemon *Pokemon::GetNextMapPokemon() {
    return mNext;
}

MapItemList *Map::GetItemList() {
    return &mItemList;
}

Item *MapItemList::GetFirstItem() {
    return mHead;
}

Item *Item::GetNextItem() {
    return mNext;
}

ModeMgr *GetModeMgr() {
    return gModeMgr;
}

StreamSound *GetStreamSound() {
    return gStreamSound;
}

#pragma thumb on
inline Party *GetFieldParty(GameData *gameData, s32 playerIndex) {
    return &gameData->mParties[playerIndex];
}

inline void SetKeysDisabled(InputState *keyState, BOOL disabled) {
    keyState->mKeysDisabled = disabled;
}

inline s32 GetRecordReviveCount(const PlayerRecord *playerRecord) {
    return playerRecord->mReviveCount;
}

inline PlayerRecord *GetFieldPlayerRecord(GameData *gameData, s32 playerIndex) {
    return &gameData->mPlayerRecords[gameData->mPlayerRecordIndices[playerIndex]];
}

inline MapParams *GetMapMgrRecord(MapMgr *mapMgr, s32 mapId) {
    return &mapMgr->mMapParams[mapId];
}

inline BOOL IsIrisInAfterFlaggedMap(MapParams *params) {
    if (params != NULL) {
        return params->mIrisFadeGroup == 0;
    }
    return TRUE;
}

inline BOOL IsIrisInAfterPlainMap(MapParams *params) {
    if (params != NULL) {
        return params->mIrisFadeGroup != 0;
    }
    return TRUE;
}

inline BOOL IsIrisInMap(MapParams *params) {
    if (params != NULL) {
        return params->mUseIrisFade != 0;
    }
    return FALSE;
}

inline TrialTableEntry *GetTrialTableRecord(TrialData *trialData, s32 trialId) {
    return &trialData->mTable[trialId];
}

inline void SetTrialClearFlag(PlayerRecord *playerRecord, s32 trialId, s32 cleared) {
    playerRecord->mTrialClearFlags[trialId] = cleared;
}

inline void CloseMgrMenuIconSet(MenuMgr *menuMgr, s32 iconSet) {
    if (menuMgr->mMenu != NULL) {
        menuMgr->mMenu->CloseMenuIconSet(iconSet);
    }
}

inline EnumInt GetFieldMapId(Map *map) {
    return (EnumInt) map->mMapId;
}

inline EnumInt GetRecordSpeciesNo(PokemonRecord *record) {
    return (EnumInt) record->mSpeciesNo;
}

inline void SetMapMosaicShake(Map *map, BOOL active) {
    map->mMosaicShakeActive = active;
    map->mMosaicShakeFrames = 0;
}

inline void EnableKeyInput(InputState *keyState) {
    keyState->mKeysDisabled = keyState->mDisabled = 0;
}

inline void AddTrialMapStat(PlayStats *playStats, Map *trialMap) {
    AddSignedStat64(playStats, 0x14000003, trialMap->GetTotalLineLength());
}

inline s32 GetMaskedHeldKeys(InputState *keyState) {
    return GetHeldKeys(keyState) & GetCyanOutlineKeyMask(keyState);
}

inline void SetUnusedEffectHandle(EffectEmitter *emitter) {
    EffectHandle handle;
    SetEffectHandle(&handle, emitter);
}

static inline void AddVecCopy(Vec3 *vec, const Vec3 &source) {
    Vec3 offset;
    Vec3 copy = source;
    offset.x = copy.x;
    offset.y = copy.y;
    offset.z = copy.z;
    AddToVec(vec, offset);
}

static inline void CopyToVec(Vec3 &dest, const Vec3Result &source) {
    dest.x = source.x;
    dest.y = source.y;
    dest.z = source.z;
}

inline BOOL IsSoloMemberReady(CharacterHandle *handle) {
    Character *character;
    if (IsCharacterHandleValid(handle) != FALSE) {
        character = handle->mCharacter;
    } else {
        character = NULL;
    }
    if (character == NULL) {
        return FALSE;
    }
    if (character->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
        return FALSE;
    }
    if (character->IsHiddenOutOfPlay() != FALSE) {
        return FALSE;
    }
    if (((Pokemon *) character)->IsClaimed() != FALSE) {
        return FALSE;
    }
    return TRUE;
}

inline void SetMapFgmFade(Map *map, s32 mode, s32 frames) {
    map->mFgmFadeState = mode;
    map->mFgmFadeTimer = frames;
}

// Runs one frame of a player state; returns 1 or 2 in trial states, else 0.
s32 UpdateFieldPlayer(FieldPlayer *fieldPlayer) {
    s32 mapFrozen = 0;
    s32 mapUpdateFrozen = 0;
    s32 fileNumber;
    s32 unlockedDelivery;
    s32 status;
    s32 value;
    s32 prevMapId;
    s32 soundSeqValue;
    MapRecord *record;

    if (fieldPlayer->mCaptureRequested != 0 && fieldPlayer->mCaptureForced == 0) {
        fieldPlayer->IsDraggingOrHelping();
        fieldPlayer->mModeField->IsMainScreenFadeDone();
    }
    if (fieldPlayer->mPrevDraggingMember != fieldPlayer->mDraggingMember) {
        fieldPlayer->mPrevDraggingMember = fieldPlayer->mDraggingMember;
        if (fieldPlayer->mDraggingMember != 0) {
            fieldPlayer->mModeField->SetFreezeFlag2(TRUE);
        } else {
            fieldPlayer->mModeField->SetFreezeFlag2(FALSE);
        }
    }
    if (IsItemObtained(GetPlayerRecord(GetGameData(), fieldPlayer->mPlayerIndex), 12) != FALSE) {
        if (GetMaskedHeldKeys(
                &GetInputMgr()->mPlayerTouchInputs[GetPlayerInputIndex(GetGameData(), fieldPlayer->mPlayerIndex)]) !=
            0) {
            fieldPlayer->SetPartyCyanOutline(TRUE);
            fieldPlayer->mCyanOutlineTimer = 60;
        } else if (fieldPlayer->mCyanOutlineTimer != 0) {
            fieldPlayer->mCyanOutlineTimer = fieldPlayer->mCyanOutlineTimer - 1;
            if (fieldPlayer->mCyanOutlineTimer == 0) {
                fieldPlayer->SetPartyCyanOutline(FALSE);
            }
        }
    }
    if (fieldPlayer->mTelopRequested != 0) {
        fieldPlayer->mTelopRequested = 0;
        fieldPlayer->ClearSelectionsIfIdle(0);
        fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
        fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], FALSE);
        fieldPlayer->SetEnabledFlag16(FALSE);
        fieldPlayer->mCaptureForced = 0;
        fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
        StartMapExtraTint(fieldPlayer->mMapSnatch, 0x5294, 10);
        fieldPlayer->mTelopStep = FIELD_TELOP_START;
    }
    if (fieldPlayer->UpdateCompeTimer() != FALSE && fieldPlayer->mMap != NULL) {
        fieldPlayer->mMap->AdvanceSpawnConditions();
    }
    switch (fieldPlayer->mState) {
        case FIELD_PLAYER_STATE_STOPPED:
            return 0;
        case FIELD_PLAYER_STATE_RESUME:
            if (fieldPlayer->IsTelopDone() != FALSE) {
                fieldPlayer->mModeField->SetBaseSoundSeq(fieldPlayer->mModeField->GetBaseSoundSeqId(), 0);
            }
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_IDLE;
        case FIELD_PLAYER_STATE_IDLE:
            if (fieldPlayer->IsDraggingOrHelping() != FALSE || (fieldPlayer->mModeField->mFreezeFlags & 4) > 0) {
                Player *character =
                    GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    SetHitDisabled(character, 1);
                }
            } else {
                Player *character =
                    GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    SetHitDisabled(character, 0);
                }
            }
            fieldPlayer->UpdateSelectionTimer();
            fieldPlayer->mMap->UpdateSpawns();
            fieldPlayer->TryStartMemberAction();
            status = 0;
            if (fieldPlayer->mModeField->mFreezeFlags == 0 && fieldPlayer->mModeField->IsMainScreenFadedIn() != FALSE) {
                status = 1;
            }
            if (fieldPlayer->mModeField->mFreezeFlags == 0) {
                value = 1;
            } else {
                value = 0;
            }
            if (fieldPlayer->mStaffrollRequested != 0) {
                fieldPlayer->mModeField->SetFreezeFlag16(TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                fieldPlayer->mTalkMessageId = 0;
                SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = 93;
                break;
            }
            if (fieldPlayer->mDeliveryFinishRequested != 0) {
                fieldPlayer->mModeField->SetFreezeFlag16(TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                fieldPlayer->mTalkMessageId = 0;
                SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = 94;
                break;
            }
            if (fieldPlayer->mRestartScriptId != 0) {
                fieldPlayer->mModeField->SetFreezeFlag16(TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mTalkMessageId = 0;
                SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESTART;
                break;
            }
            if (value != 0 && fieldPlayer->mMessagePairCount > 0) {
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, FALSE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag2(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_PAIR_MESSAGE;
                break;
            }
            if (value != 0 && GetPokemonCountOverLimit(fieldPlayer->mPlayerIndex) > 0) {
                fieldPlayer->mModeField->FadeInMainScreen(30);
                fieldPlayer->mModeField->SetFreezeFlag16(TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mTalkMessageId = 0;
                SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mModeField->StartSubFadeToBlack(20);
                fieldPlayer->mModeField->StartMainFadeToBlack(20);
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_OUT, 20);
                fieldPlayer->mState = FIELD_PLAYER_STATE_PARTY_MAP_CREATE;
                break;
            }
            if (fieldPlayer->mRecallRequested != 0) {
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_RECALL;
                break;
            }
            if (fieldPlayer->mReloadRequested != 0) {
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mModeField->SetFreezeFlag16(TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                fieldPlayer->mState = FIELD_PLAYER_STATE_RELOAD_START;
                break;
            }
            if (fieldPlayer->mMissionClearTelopRequested != 0) {
                fieldPlayer->mMissionClearTelopRequested = 0;
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->RequestAllStopFollowing();
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                fieldPlayer->mState = FIELD_PLAYER_STATE_MISSION_CLEAR;
                break;
            }
            if (fieldPlayer->mItemRequested != 0) {
                fieldPlayer->mItemRequested = 0;
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                fieldPlayer->mState = FIELD_PLAYER_STATE_ITEM;
                break;
            }
            if (fieldPlayer->mEffectRequested != 0) {
                fieldPlayer->mEffectRequested = 0;
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mStep = 0;
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                fieldPlayer->mState = FIELD_PLAYER_STATE_CLASSUP;
                break;
            }
            if (fieldPlayer->mNextMapId != 0 && IsCharacterHandleValid(&fieldPlayer->mCarriedCharacter) != FALSE &&
                fieldPlayer->mCarryAwayRequested != 0) {
                fieldPlayer->mTalkMessageId = 0;
                SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
                SetMapArrowsHidden(fieldPlayer->mMap->mArrows, 1);
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
                {
                    Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                    if (GetPartyRideKind(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex)) !=
                        PLAYER_RIDE_KIND_NONE) {
                        Vec3 *position = character->GetPosition();
                        StopPartyRide(fieldPlayer->mPlayerIndex, *position, 1, 0);
                    }
                }
                {
                    Player *character = GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), 0);
                    Character *carried;
                    character->HoldInStandState();
                    carried = fieldPlayer->mCarriedCharacter.GetCharacter();
                    RemoveActionControl(gCharacterMgr, carried);
                    carried->mCharacterFlags |= CHARACTER_FLAG_ALWAYS_UPDATE;
                    carried->SetCarryAwayState(character);
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_CARRY_WAIT;
                break;
            }
            if (fieldPlayer->mNextMapId != 0) {
                s32 staysOnMap = 0;
                s32 runsFollowers = 0;
                fieldPlayer->mTalkMessageId = 0;
                SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
                SetMapArrowsHidden(fieldPlayer->mMap->mArrows, 1);
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
                fieldPlayer->mUsesArrivalRecord = 1;
                fieldPlayer->mRunsEntryScript = 1;
                fieldPlayer->mArrivalKind = fieldPlayer->mNextArrivalKind;
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->SetEnabledFlag4(FALSE);
                if (IsCharacterHandleValid(&fieldPlayer->mCarriedCharacter) != FALSE) {
                    Character *carried;
                    carried = fieldPlayer->mCarriedCharacter.GetCharacter();
                    RemoveMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), carried);
                    if (AreMapsInSameGroup(gMapMgr, fieldPlayer->mMap->mMapId, fieldPlayer->mNextMapId) == FALSE &&
                        CountRemovableMembers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) != 0) {
                        u32 memberIndex;
                        for (memberIndex = 0;
                             memberIndex < GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)->mMemberCount;
                             memberIndex++) {
                            Player *member =
                                GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                            if (member != NULL && member->GetCharacterKind() == CHARACTER_KIND_FOLLOWER &&
                                IsAllowedCharacter(member) != FALSE) {
                                RemoveMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), member);
                                memberIndex = -1;
                            }
                        }
                    }
                }
                if (AreMapsInSameGroup(gMapMgr, fieldPlayer->mMap->mMapId, fieldPlayer->mNextMapId) == FALSE &&
                    CountRemovableMembers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) != 0) {
                    Player *character;
                    fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                    character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                    if (character != NULL) {
                        Vec3 position = *character->GetPosition();
                        Vec3 effectOffset = character->GetEffectOffset();
                        SetUnusedEffectHandle(SpawnEffect(fieldPlayer->mMap->GetEffectMgr(), 119, character, &position,
                                                          NULL, &effectOffset, 0xffff, 0, 0, 6));
                    }
                    fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_CHANGE_MESSAGE;
                    fieldPlayer->mCaptureForced = 0;
                    fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                    fieldPlayer->mStep = 60;
                    break;
                }
                fieldPlayer->mStep = 1;
                {
                    s32 memberCount = GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)->mMemberCount;
                    s32 memberIndex;
                    if (fieldPlayer->mMapExitKind == MAP_EXIT_KIND_FADE_OUT) {
                        for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                            Player *character =
                                GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                            if (character != NULL) {
                                character->GetPosition();
                                if (character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                                    character->TryEnterState(PLAYER_STATE_FADE_OUT);
                                }
                            }
                        }
                        fieldPlayer->mStep = 40;
                    } else if (fieldPlayer->mMapExitKind == MAP_EXIT_KIND_SPIN_OUT ||
                               fieldPlayer->mExitKind == MAP_EXIT_KIND_SPIN_OUT) {
                        for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                            Player *character =
                                GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                            if (character != NULL) {
                                character->GetPosition();
                                if (character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                                    character->TryEnterState(PLAYER_STATE_SPIN_OUT);
                                }
                            }
                        }
                        fieldPlayer->mStep = 150;
                    } else if (fieldPlayer->mExitKind == EXIT_KIND_WALK) {
                        runsFollowers = 1;
                    } else if (fieldPlayer->mExitKind == EXIT_KIND_DELAYED_WALK) {
                        runsFollowers = 1;
                    } else if (fieldPlayer->mMapExitKind == MAP_EXIT_KIND_PARTY_RIDE ||
                               fieldPlayer->mExitKind == MAP_EXIT_KIND_PARTY_RIDE) {
                        if (fieldPlayer->mNextMapId == GetFieldMapId(fieldPlayer->mMap)) {
                            if (GetPartyRideKind(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) !=
                                PLAYER_RIDE_KIND_LAPLACE) {
                                StartPartyRide(fieldPlayer->mPlayerIndex, FindRidePokemon(fieldPlayer->mMap));
                            } else {
                                StopPartyRide(fieldPlayer->mPlayerIndex,
                                              GetMapRecordPosition(
                                                  fieldPlayer->mMap,
                                                  fieldPlayer->mMap->GetMapRecord(fieldPlayer->mMap->FindMapRecordIndex(
                                                      fieldPlayer->mNextRecordName))),
                                              1, 1);
                            }
                            fieldPlayer->mStep = 0;
                            staysOnMap = 1;
                        } else if (GetPartyRideKind(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) !=
                                   PLAYER_RIDE_KIND_LAPLACE) {
                            runsFollowers = 1;
                        }
                    } else if (fieldPlayer->mMapExitKind == 100) {
                        for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                            Player *character =
                                GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                            if (character != NULL) {
                                character->GetPosition();
                                character->GetCharacterKind();
                            }
                        }
                    } else if (IsCharacterHandleValid(&fieldPlayer->mCarriedCharacter) == FALSE) {
                        for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                            Player *character =
                                GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                            if (character != NULL) {
                                character->GetPosition();
                                if (character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                                    character->TryEnterState(PLAYER_STATE_EXIT_WAIT);
                                }
                            }
                        }
                    }
                }
                GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex))->mFlags &=
                    ~COLLISION_FLAG_SOLID;
                if (runsFollowers != 0) {
                    StartFollowerRunsToPosition(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), FALSE);
                } else {
                    if (fieldPlayer->mExitBgAnim != NULL) {
                        StartMapBgAnim(fieldPlayer->mMap->mMapBg, fieldPlayer->mExitBgAnim);
                    } else if (fieldPlayer->mExitKind == EXIT_KIND_DELAYED_WALK) {
                        Yakumono *yakumono = fieldPlayer->mMap->GetYakumonoList()->GetFirstYakumono();
                        while (yakumono != NULL) {
                            if (yakumono->GetCharacterId() == YAKUMONO_OOKINAIWA_KITI) {
                                StartYakumonoAnim(yakumono, 16);
                                break;
                            }
                            yakumono = yakumono->GetNextYakumono();
                        }
                    }
                    StartMapSecondFgmSequence(fieldPlayer->mMap, fieldPlayer->mExitFgmSequenceId);
                }
                if (staysOnMap != 0) {
                    fieldPlayer->mNextMapId = 0;
                    SetCharacterHandle(&fieldPlayer->mCarriedCharacter, NULL);
                    fieldPlayer->mNextMapIndex = 0;
                    fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_ARRIVE;
                    break;
                }
                if (runsFollowers != 0) {
                    fieldPlayer->mState = FIELD_PLAYER_STATE_EXIT_FOLLOWERS;
                    break;
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_CHANGE_FADE;
                break;
            }
            if (fieldPlayer->mNextMapIndex != 0) {
                fieldPlayer->mStep = 20;
                SetMapArrowsHidden(fieldPlayer->mMap->mArrows, 1);
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
                fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_CHANGE_FADE;
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mTalkMessageId = 0;
                SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
                fieldPlayer->SetEnabledFlag4(FALSE);
                break;
            }
            if (status != 0 && fieldPlayer->mTalkMessageId != 0) {
                Player *character;
                Player *talkPlayerCharacter;
                Character *talkCharacter;
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, FALSE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag2(FALSE);
                character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    SetHitDisabled(character, 1);
                }
                fieldPlayer->ClearSelections(1);
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                talkCharacter = fieldPlayer->mTalkCharacter.GetCharacter();
                if (talkCharacter != NULL) {
                    talkPlayerCharacter = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                    SetCharacterHandle(&fieldPlayer->mTalkPlayerCharacter, talkPlayerCharacter);
                    if (talkPlayerCharacter != NULL) {
                        if (talkCharacter->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
                            SetKeepTurnedControl(gCharacterMgr, talkCharacter, talkPlayerCharacter, RADIANS_FULL_TURN);
                        }
                        SetKeepTurnedControl(gCharacterMgr, talkPlayerCharacter, talkCharacter, RADIANS_FULL_TURN);
                    }
                }
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_TALK_TURN;
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                break;
            }
            if (fieldPlayer->mMemberAskRequested != 0) {
                if (GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex),
                                       fieldPlayer->mAskedMemberIndex) != NULL) {
                    fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                    fieldPlayer->mModeField->SetPlayerDragVisible(
                        gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], FALSE);
                    fieldPlayer->SetEnabledFlag2(FALSE);
                    fieldPlayer->ClearSelectionsIfIdle(0);
                    SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                    fieldPlayer->mStep = 20;
                    fieldPlayer->mState = FIELD_PLAYER_STATE_MEMBER_ASK_MESSAGE;
                }
                fieldPlayer->mMemberAskRequested = 0;
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                break;
            }
            if (IsCharacterHandleValid(&fieldPlayer->mSoloMember) != FALSE) {
                Player *character =
                    GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                s32 canUse;
                if (character == NULL) {
                    canUse = 0;
                } else {
                    canUse = IsTouchAllowed(character);
                }
                if (canUse != 0) {
                    Character *soloMember;
                    soloMember = fieldPlayer->mSoloMember.GetCharacter();
                    if (soloMember == NULL) {
                        canUse = 0;
                    } else if (soloMember->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
                        canUse = 0;
                    } else if (soloMember->IsHiddenOutOfPlay() != FALSE) {
                        canUse = 0;
                    } else if (((Pokemon *) soloMember)->IsClaimed() != FALSE) {
                        canUse = 0;
                    } else {
                        canUse = 1;
                    }
                    if (canUse != 0) {
                        SetCharacterOrangeOutline(&fieldPlayer->mSoloMember, TRUE);
                        fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                        fieldPlayer->mModeField->SetPlayerDragVisible(
                            gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], FALSE);
                        fieldPlayer->SetEnabledFlag2(FALSE);
                        fieldPlayer->mCaptureForced = 0;
                        fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                        fieldPlayer->mMap->SetMapSunlightPaused(TRUE);
                        fieldPlayer->mMap->SetMapSpecialPaused(TRUE);
                        fieldPlayer->mStep = 20;
                        fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_MESSAGE;
                        break;
                    }
                }
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                break;
            }
            if (fieldPlayer->mMenuOpenRequested != 0) {
                Player *character =
                    GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                s32 canOpenMenu;
                if (character == NULL) {
                    canOpenMenu = 0;
                } else {
                    canOpenMenu = IsMenuOpenAllowed(character);
                }
                if (canOpenMenu != 0) {
                    fieldPlayer->mModeField->SetFreezeFlag16(TRUE);
                    fieldPlayer->mModeField->SetPlayerDragVisible(
                        gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], FALSE);
                    StartMapExtraTint(fieldPlayer->mMapSnatch, 0x5294, 10);
                    SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_OUT, 10);
                    fieldPlayer->ClearSelectionsIfIdle(0);
                    fieldPlayer->mCaptureForced = 0;
                    fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                    SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                    if (fieldPlayer->mMap->mIsCompe != 0) {
                        fieldPlayer->mModeField->RequestMenu(FIELD_MENU_REQUEST_CLOSE, 0, 0, 0);
                        fieldPlayer->mState = FIELD_PLAYER_STATE_COMPE_QUIT_ASK;
                    } else {
                        fieldPlayer->mModeField->OpenPlayerMenu(fieldPlayer->mPlayerIndex, FALSE);
                        fieldPlayer->mState = FIELD_PLAYER_STATE_MENU;
                    }
                } else {
                    fieldPlayer->mMenuOpenRequested = 0;
                }
                fieldPlayer->mStep = 0;
                break;
            }
            if (fieldPlayer->mRemoveMemberIndex != -1) {
                fieldPlayer->mModeField->SetFreezeFlag16(TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->AddLeavingMember(fieldPlayer->mRemoveMemberIndex);
                fieldPlayer->mRemoveMemberIndex = -1;
                fieldPlayer->mState = FIELD_PLAYER_STATE_REMOVE_MEMBER;
                break;
            }
            if (fieldPlayer->mCaptureRequested != 0 && fieldPlayer->IsDraggingOrHelping() == FALSE &&
                (fieldPlayer->mDisabledFlags == 0 || fieldPlayer->mCaptureForced != 0)) {
                Player *character;
                SetDragEnabled(*fieldPlayer->mModeField, gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                               FALSE);
                fieldPlayer->ClearQueuedScripts(TRUE);
                fieldPlayer->ClearSelectionsIfIdle(0);
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    SetWaitControl(gCharacterMgr, character);
                }
                character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    SetHitDisabled(character, 1);
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_PREPARE;
                break;
            }
            if (fieldPlayer->mTrialRequested != 0) {
                s32 trialId = fieldPlayer->mTrialParams.mTrialId;
                if (GetTrialData()->mTable[trialId].mKeepsBestResults != 0) {
                    fieldPlayer->mModeField->OpenPlayerContestMenu(fieldPlayer->mPlayerIndex);
                } else {
                    fieldPlayer->mModeField->OpenPlayerCaptureMenu(fieldPlayer->mPlayerIndex);
                }
                ReleaseMenuHpGauge(fieldPlayer->mModeField->mMenuMgr);
                fieldPlayer->CreateTrial();
                fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL_PREPARE;
                break;
            }
            if (value != 0 && fieldPlayer->mMap->mIsCompe != 0 && fieldPlayer->HasQueuedScript() == FALSE &&
                fieldPlayer->mCompeTimer == 0 && fieldPlayer->mCompeScriptId != 0) {
                fieldPlayer->mCompeResult.mCompeTimeUp = 1;
                fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_TIME_UP, 0);
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mState = FIELD_PLAYER_STATE_COMPE_TIME_UP;
                fieldPlayer->mStep = 0;
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                break;
            }
            if (fieldPlayer->mModeField->mFreezeFlags == 0 && fieldPlayer->IsDraggingOrHelping() == FALSE &&
                fieldPlayer->IsMosaicShakeRequested() != FALSE) {
                fieldPlayer->ClearSelectionsIfIdle(0);
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              FALSE);
                SetMapMosaicShake(fieldPlayer->mMap, TRUE);
                fieldPlayer->SetEnabledFlag16(FALSE);
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mState = 38;
                break;
            }
            if (fieldPlayer->StartQueuedScripts() != FALSE) {
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->ClearSelections(1);
                ExecNewScriptThreads(gScriptMgr);
                break;
            }
            if (status == 0) {
                break;
            }
            if (fieldPlayer->IsDraggingOrHelping() != FALSE) {
                break;
            }
            if (fieldPlayer->UpdateDelayedScripts() == FALSE) {
                break;
            }
            fieldPlayer->mCaptureForced = 0;
            fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
            SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
            fieldPlayer->ClearSelectionsIfIdle(0);
            break;
        case FIELD_PLAYER_STATE_CAPTURE_PREPARE:
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            if (fieldPlayer->mModeField->IsMainScreenFadedIn() != FALSE) {
                Player *character;
                if (fieldPlayer->StartCapturePokemon() != FALSE) {
                    fieldPlayer->StartEncountWipe();
                    if (fieldPlayer->mMap->mSpecial != NULL) {
                        fieldPlayer->mMap->mSpecial->SetPaused(TRUE);
                    }
                    fieldPlayer->mState = FIELD_PLAYER_STATE_ENCOUNT_WIPE;
                    break;
                }
                character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    RemoveActionControl(gCharacterMgr, character);
                }
                fieldPlayer->mCaptureForced = 0;
                fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
                break;
            }
            if (fieldPlayer->mModeField->IsMainScreenFadedOut() == FALSE) {
                break;
            }
            {
                Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    RemoveActionControl(gCharacterMgr, character);
                }
            }
            fieldPlayer->mCaptureForced = 0;
            fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_ENCOUNT_WIPE:
            if (fieldPlayer->UpdateEncountWipe() == FALSE) {
                break;
            }
            fieldPlayer->EndEncountWipe();
            fieldPlayer->mModeField->FadeInMainScreen(10);
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_START;
            break;
        case FIELD_PLAYER_STATE_CAPTURE_START:
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            AddStat(GetPlayStats(), 0x11000000, 1);
            fieldPlayer->StartCapture();
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE;
            break;
        case FIELD_PLAYER_STATE_CAPTURE: {
            s32 hitPoints = fieldPlayer->mModeField->mMenuMgr->mHp;
            s32 partnerGauge = fieldPlayer->mModeField->mMenuMgr->mHpGauge.GetPartnerGauge();
            s32 partnerGaugeFraction = fieldPlayer->mModeField->mMenuMgr->mHpGauge.GetPartnerGaugeFraction();
            if (fieldPlayer->mCaptureOwner.mUsesRevive != 0 && hitPoints <= 0) {
                if (GetRecordReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)) > 0) {
                    SetReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex),
                                   GetRecordReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)) -
                                       1);
                    hitPoints = GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mHpMax;
                    SetMenuHpGaugeHp(fieldPlayer->mModeField->mMenuMgr, hitPoints);
                    SetMenuHpGaugeHpMax(fieldPlayer->mModeField->mMenuMgr,
                                        GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mHpMax);
                }
            }
            SetHp(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex), hitPoints);
            SetPartnerGauge(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex), partnerGauge);
            SetPartnerGaugeFraction(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex), partnerGaugeFraction);
            if (hitPoints <= 0 || fieldPlayer->mCaptureMap->IsTimeUp() != FALSE) {
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_ESCAPE);
                }
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_PEN);
                }
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_RETURN);
                }
                fieldPlayer->mCaptureMap->StopCapture();
                if (fieldPlayer->mModeField->mMenuMgr->mHp <= 0) {
                    SetReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex),
                                   GetRecordReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)) -
                                       1);
                    SetHp(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex),
                          GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mHpMax);
                }
                if (GetRecordReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)) == 0) {
                    DeleteMenuCompeTimer(fieldPlayer->mModeField->mMenuMgr);
                    fieldPlayer->mCaptureMap->StartSlowMotion();
                    fieldPlayer->mState = FIELD_PLAYER_STATE_KNOCKOUT_FADE;
                    fieldPlayer->mStep = 120;
                    break;
                }
                if (hitPoints <= 0) {
                    fieldPlayer->mCaptureResults.mEndKind = CAPTURE_END_NO_HP;
                } else {
                    fieldPlayer->mCaptureResults.mEndKind = CAPTURE_END_TIME_UP;
                }
                fieldPlayer->mModeField->StopCurrentSoundSeq(30);
                fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_CLOSE_FADE;
                fieldPlayer->mStep = 0;
                break;
            }
            if (fieldPlayer->mEndRequested != 0) {
                fieldPlayer->mModeField->StopCurrentSoundSeq(30);
                fieldPlayer->mCaptureMap->StopCapture();
                SetMapBlackCover(fieldPlayer->mCaptureMap, TRUE, 30);
                SetMapFgmFade(fieldPlayer->mCaptureMap, MAP_FGM_FADE_STATE_OUT, 30);
                fieldPlayer->mCaptureResults.mEndKind = CAPTURE_END_REQUESTED;
                fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_END_WAIT;
                fieldPlayer->mStep = 31;
                break;
            }
            if (fieldPlayer->mCaptureMap->IsCaptureFinished() != FALSE &&
                fieldPlayer->mCaptureMap->AreAllPokemonCaptured() != FALSE) {
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_ESCAPE);
                }
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_PEN);
                }
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_RETURN);
                }
                fieldPlayer->mCaptureMap->SetTimerEnabled(FALSE);
                fieldPlayer->mCaptureMap->StopCapture();
                fieldPlayer->mCaptureResults.mEndKind = CAPTURE_END_ALL_CAPTURED;
                fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_END_WAIT;
                fieldPlayer->mStep = 0;
                break;
            }
            if (fieldPlayer->mCaptureMap->IsCaptureFinished() != FALSE &&
                fieldPlayer->mCaptureMap->IsOnlyAssistActiveOnMap() != FALSE) {
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_ESCAPE);
                }
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_PEN);
                }
                if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                    fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_RETURN);
                }
                fieldPlayer->mCaptureMap->StopCapture();
                fieldPlayer->mCaptureResults.mEndKind = CAPTURE_END_ONLY_KIND3;
                fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_END_WAIT;
                fieldPlayer->mStep = 0;
                break;
            }
            if (fieldPlayer->mCaptureMap->IsCaptureFinished() == FALSE) {
                break;
            }
            if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_ESCAPE);
            }
            if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_PEN);
            }
            if (fieldPlayer->mModeField->mMenuMgr->mMenu != NULL) {
                fieldPlayer->mModeField->mMenuMgr->mMenu->SlideOutMenuIcon(MENU_ICON_KIND_RETURN);
            }
            fieldPlayer->mModeField->StopCurrentSoundSeq(30);
            fieldPlayer->mCaptureMap->StopCapture();
            fieldPlayer->mCaptureResults.mEndKind = CAPTURE_END_NOT_ALL_CAPTURED;
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_CLOSE_FADE;
            fieldPlayer->mStep = 0;
            break;
        }
        case FIELD_PLAYER_STATE_CAPTURE_END_WAIT:
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            if (fieldPlayer->mCaptureMap->IsCaptureFinished() == FALSE) {
                break;
            }
            SetKeysDisabled(&GetInputMgr()->mCaptureLineInput, TRUE);
            if (fieldPlayer->RecordNewPokemon() != FALSE && fieldPlayer->mCaptureOwner.mShowsNewPokemon != 0) {
                fieldPlayer->mState = FIELD_PLAYER_STATE_NEW_POKEMON_SHOW;
            } else {
                if (fieldPlayer->mCaptureResults.mEndKind == CAPTURE_END_ALL_CAPTURED) {
                    fieldPlayer->mState = FIELD_PLAYER_STATE_RESULT0_FADE;
                } else if (fieldPlayer->mCaptureResults.mEndKind == CAPTURE_END_ONLY_KIND3) {
                    fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_CLOSE_FADE;
                } else if (fieldPlayer->mCaptureResults.mEndKind == CAPTURE_END_REQUESTED) {
                    fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_ENDED_FADE;
                }
                gModeMgr->StopCurrentSoundSeq(60);
                fieldPlayer->mStep = 30;
            }
            fieldPlayer->mStep = 0;
            break;
        case FIELD_PLAYER_STATE_NEW_POKEMON_SHOW:
            SetKeysDisabled(&GetInputMgr()->mCaptureLineInput, TRUE);
            if (gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
                fieldPlayer->mModeField->StartSoundSeqById(SOUND_SEQ_ID(GROUP_CAP_BRIDGE, SEQ_CAP_BRIDGE), 0x258);
            }
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            RequestDetailMenu(
                fieldPlayer->mModeField->mMenuMgr, MENU_KIND_POKEMON_NEW_ENTRY, fieldPlayer->mNewPokemonIds[0],
                GetRecordSpeciesNo(gPokemonDataTable->GetPokemonRecord(fieldPlayer->mNewPokemonIds[0])), 0);
            fieldPlayer->mStep = 40;
            fieldPlayer->mState = FIELD_PLAYER_STATE_NEW_POKEMON_MESSAGE;
            break;
        case FIELD_PLAYER_STATE_NEW_POKEMON_MESSAGE: {
            s32 unused;
            s32 idIndex;
            SetKeysDisabled(&GetInputMgr()->mCaptureLineInput, TRUE);
            if (gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
                fieldPlayer->mModeField->StartSoundSeqById(SOUND_SEQ_ID(GROUP_CAP_BRIDGE, SEQ_CAP_BRIDGE), 0x258);
            }
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                if (fieldPlayer->mStep != 0) {
                    break;
                }
                (ShowMessageWithArgs(
                     3, 0x12e0054,
                     GetRecordSpeciesNo(gPokemonDataTable->GetPokemonRecord(fieldPlayer->mNewPokemonIds[0])), 0, 0, 0))
                    ->SetSize(2, 0);
                break;
            }
            if (IsMessageWindowBusy(3) != FALSE) {
                break;
            }
            CloseMessageWindow(3);
            fieldPlayer->mNewPokemonCount = fieldPlayer->mNewPokemonCount - 1;
            for (idIndex = 0; idIndex < fieldPlayer->mNewPokemonCount; idIndex++) {
                fieldPlayer->mNewPokemonIds[idIndex] = fieldPlayer->mNewPokemonIds[idIndex + 1];
            }
            if (fieldPlayer->mNewPokemonCount != 0) {
                fieldPlayer->mState = FIELD_PLAYER_STATE_NEW_POKEMON_SHOW;
                fieldPlayer->mStep = 0;
                break;
            }
            if (fieldPlayer->mCaptureResults.mEndKind == CAPTURE_END_ALL_CAPTURED) {
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESULT0_FADE;
            } else if (fieldPlayer->mCaptureResults.mEndKind == CAPTURE_END_ONLY_KIND3) {
                fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_CLOSE_FADE;
            } else if (fieldPlayer->mCaptureResults.mEndKind == CAPTURE_END_REQUESTED) {
                fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_ENDED_FADE;
            }
            gModeMgr->StopCurrentSoundSeq(60);
            fieldPlayer->mStep = 30;
            break;
        }
        case FIELD_PLAYER_STATE_RESULT0_FADE:
            SetKeysDisabled(&GetInputMgr()->mCaptureLineInput, TRUE);
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->mModeField->StartSubFadeToBlack(30);
            fieldPlayer->mModeField->StartMainFadeToBlack(30);
            SetMapFgmFade(fieldPlayer->mCaptureMap, MAP_FGM_FADE_STATE_OUT, 30);
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_APPLY;
            fieldPlayer->mStep = 0;
            break;
        case FIELD_PLAYER_STATE_CAPTURE_ENDED_FADE:
            SetKeysDisabled(&GetInputMgr()->mCaptureLineInput, TRUE);
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            AddStat(GetPlayStats(), 0x11000004, 1);
            fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
            fieldPlayer->mModeField->StartMainFadeToBlack(0);
            SetMapFgmFade(fieldPlayer->mCaptureMap, MAP_FGM_FADE_STATE_OUT, 0);
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_APPLY;
            fieldPlayer->mStep = 0;
            break;
        case FIELD_PLAYER_STATE_CAPTURE_CLOSE_FADE:
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->mModeField->StartSubFadeToBlack(30);
            fieldPlayer->mModeField->StartMainFadeToBlack(30);
            SetMapFgmFade(fieldPlayer->mCaptureMap, MAP_FGM_FADE_STATE_OUT, 30);
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_APPLY;
            fieldPlayer->mStep = 0;
            break;
        case FIELD_PLAYER_STATE_KNOCKOUT_FADE:
            SetKeysDisabled(&GetInputMgr()->mCaptureLineInput, TRUE);
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->mModeField->StartSubFadeToBlack(180);
            fieldPlayer->mModeField->StartMainFadeToBlack(180);
            SetMapFgmFade(fieldPlayer->mCaptureMap, MAP_FGM_FADE_STATE_OUT, 0);
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_APPLY;
            fieldPlayer->mStep = 0;
            break;
        case FIELD_PLAYER_STATE_CAPTURE_APPLY: {
            s32 outOfRevives;
            InputMgr *unusedInputMgr;
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            if (GetRecordReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)) == 0) {
                outOfRevives = 1;
            } else {
                outOfRevives = 0;
            }
            fieldPlayer->EndCapturePokemon(fieldPlayer->mCaptureResults.mEndKind);
            fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
            fieldPlayer->ApplyCaptureResult();
            fieldPlayer->mCaptureForced = 0;
            fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
            EnableKeyInput(&GetInputMgr()->mCaptureLineInput);
            SetDragEnabled(*fieldPlayer->mModeField, gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], TRUE);
            gModeMgr->UnloadSoundGroupsFromKind1();
            gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
            gModeMgr->StopCurrentSoundSeq(0);
            if (fieldPlayer->mMap != NULL) {
                LoadMapSoundGroup(fieldPlayer->mMap);
            }
            fieldPlayer->mModeField->CombineMainVisiblePlanes(4);
            fieldPlayer->mModeField->ClearHpGaugeHidden();
            if (outOfRevives != 0) {
                if (fieldPlayer->mCompeScriptId != 0) {
                    SetHp(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex),
                          GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mHpMax);
                    SetReviveCount(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex), 1);
                    fieldPlayer->mCompeResult.mCompeKnockedOut = 1;
                    gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mCompeScriptId, 0);
                    fieldPlayer->mCompeScriptId = 0;
                    fieldPlayer->mCompeStartRequested = 0;
                    fieldPlayer->mModeField->SetBaseSoundSeq(SOUND_SEQ_ID(GROUP_BGMOFF, SEQ_BGMOFF), 0);
                    fieldPlayer->mStep = 0;
                    fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
                    break;
                }
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
                fieldPlayer->mModeField->FadeInMainScreen(240);
                fieldPlayer->mStep = 0;
                {
                    Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                    if (character != NULL) {
                        if (GetPartyRideKind(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex)) !=
                                PLAYER_RIDE_KIND_NONE &&
                            GetPartyRideKind(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) !=
                                PLAYER_RIDE_KIND_LAPLACE) {
                            Vec3 *position = character->GetPosition();
                            StopPartyRide(fieldPlayer->mPlayerIndex, *position, 0, 0);
                        }
                        character->TryEnterState(PLAYER_STATE_REST);
                        character->mCharacterFlags |= 0x80000;
                    }
                }
                IncrementPendingCount(gGameData);
                fieldPlayer->mState = FIELD_PLAYER_STATE_KNOCKED_OUT;
                break;
            }
            if (fieldPlayer->mCaptureOwner.mForcedCapture != 0 && (fieldPlayer->mCaptureResults.mEndKind - 1) <= 2) {
                Character *captured;
                captured = fieldPlayer->mCaptureResults.mResults[0].mCharacterHandle.GetCharacter();
                if (captured != NULL) {
                    Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                    if (captured->StartRiseAwayState(character) != FALSE) {
                        character->StopAndEnterState11();
                    }
                }
            }
            if (GetPokemonCountOverLimit(fieldPlayer->mPlayerIndex) > 0) {
                fieldPlayer->mModeField->SetSubScreenFadeDelay(10);
                fieldPlayer->mModeField->SetMainScreenFadeDelay(10);
                fieldPlayer->mMap->mFgmFadeDelayTimer = 3;
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_CAPTURE_RETURN;
            break;
        }
        case FIELD_PLAYER_STATE_CAPTURE_RETURN: {
            Player *character;
            if (fieldPlayer->mCaptureEndScriptId != 0) {
                gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mCaptureEndScriptId, 0);
            } else {
                fieldPlayer->mModeField->FadeInMainScreen(30);
            }
            if (fieldPlayer->mMap->mSpecial != NULL) {
                fieldPlayer->mMap->mSpecial->SetPaused(FALSE);
            }
            character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
            if (character != NULL) {
                SetHitDisabled(character, 0);
            }
            if (fieldPlayer->mCaptureResults.mEndKind == CAPTURE_END_ALL_CAPTURED) {
                SetPartnerState107(fieldPlayer->mPlayerIndex);
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_EXIT_FOLLOWERS: {
            s32 memberCount;
            s32 memberIndex;
            if (AreFollowerControlsDone(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) == FALSE) {
                break;
            }
            RecallFollowers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), FALSE);
            memberCount = GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)->mMemberCount;
            if (fieldPlayer->mExitKind == EXIT_KIND_WALK) {
                for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                    Player *character =
                        GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                    if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        EnterExitWalkState(character, &fieldPlayer->mExitPos, 0, 0, 0);
                    }
                }
                fieldPlayer->mStep = 60;
            } else if (fieldPlayer->mExitKind == EXIT_KIND_DELAYED_WALK) {
                for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
                    Player *character =
                        GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                    if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                        EnterExitWalkState(character, &fieldPlayer->mExitPos, 8, 175, 60);
                    }
                }
                fieldPlayer->mStep = 300;
            } else if (fieldPlayer->mMapExitKind == MAP_EXIT_KIND_PARTY_RIDE ||
                       fieldPlayer->mExitKind == MAP_EXIT_KIND_PARTY_RIDE) {
                Pokemon *ridePokemon = FindRidePokemon(fieldPlayer->mMap);
                StartPartyRide(fieldPlayer->mPlayerIndex, ridePokemon);
                if (GetFieldMapId(fieldPlayer->mMap) == 45) {
                    RunPlayerInCurve(fieldPlayer->mPlayerIndex, ridePokemon->GetPosition());
                    fieldPlayer->mStep = 100;
                } else if (fieldPlayer->mMapExitKind == MAP_EXIT_KIND_RIDE_X) {
                    RunPlayerToOffsetX(fieldPlayer->mPlayerIndex, ridePokemon->GetPosition());
                    fieldPlayer->mStep = 90;
                } else if (fieldPlayer->mMapExitKind == MAP_EXIT_KIND_RIDE_Z) {
                    RunPlayerToOffsetZ(fieldPlayer->mPlayerIndex, ridePokemon->GetPosition());
                    fieldPlayer->mStep = 90;
                }
                GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex))->mDisabled = 1;
            }
            if (fieldPlayer->mExitBgAnim != NULL) {
                StartMapBgAnim(fieldPlayer->mMap->mMapBg, fieldPlayer->mExitBgAnim);
            } else if (fieldPlayer->mExitKind == EXIT_KIND_DELAYED_WALK) {
                Yakumono *yakumono = fieldPlayer->mMap->GetYakumonoList()->GetFirstYakumono();
                while (yakumono != NULL) {
                    if (yakumono->GetCharacterId() == YAKUMONO_OOKINAIWA_KITI) {
                        StartYakumonoAnim(yakumono, 16);
                        break;
                    }
                    yakumono = yakumono->GetNextYakumono();
                }
            }
            StartMapSecondFgmSequence(fieldPlayer->mMap, fieldPlayer->mExitFgmSequenceId);
            fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_CHANGE_FADE;
            break;
        }
        case FIELD_PLAYER_STATE_MAP_CHANGE_FADE:
            fieldPlayer->mPrevMapId = GetFieldMapId(fieldPlayer->mMap);
            prevMapId = fieldPlayer->mPrevMapId;
            if (fieldPlayer->mNextMapId != 0) {
                value = RemapMapId(fieldPlayer->mNextMapId);
            } else if (fieldPlayer->mNextRecordIndex != -1) {
                value = RemapMapId(fieldPlayer->mNextMapIndex);
            }
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                if (fieldPlayer->mStep != 0) {
                    goto block_45;
                }
                soundSeqValue = fieldPlayer->mModeField->GetSoundSeqId();
                {
                    s32 mapSoundSeqId = GetMapSoundSeqId(gMapMgr, value, NULL);
                    soundSeqValue =
                        fieldPlayer->mModeField->mOverrideSoundSeqId == 0xffff0000 && soundSeqValue != mapSoundSeqId
                            ? 1
                            : 0;
                }
                if (fieldPlayer->mMap->mIsCompe != 0 && fieldPlayer->mCompeScriptId != 0) {
                    soundSeqValue = 0;
                }
                {
                    MapParams *mapParams = gMapMgr->mMapParams;
                    if (mapParams[prevMapId].mStatIndex != mapParams[value].mStatIndex) {
                        fieldPlayer->mArrivalDelay = 30;
                    } else {
                        fieldPlayer->mArrivalDelay = 0;
                    }
                }
                if (fieldPlayer->mFadesOnExit != 0) {
                    if (IsCharacterHandleValid(&fieldPlayer->mCarriedCharacter) != FALSE) {
                        fieldPlayer->mModeField->StartMainScreenFadeToWhite(45);
                    } else if (fieldPlayer->mExitKind == MAP_EXIT_KIND_SPIN_OUT) {
                        fieldPlayer->mModeField->StartMainFadeToBlack(45);
                    } else if (fieldPlayer->mExitKind == EXIT_KIND_WALK) {
                        fieldPlayer->mModeField->StartMainFadeToBlack(45);
                    } else if (fieldPlayer->mExitKind == EXIT_KIND_DELAYED_WALK) {
                        fieldPlayer->mModeField->StartMainFadeToBlack(45);
                    } else {
                        s32 prevHasIrisGroup = gMapMgr->mMapParams[prevMapId].mIrisFadeGroup != 0 ? 1 : 0;
                        s32 nextUsesIrisFade = gMapMgr->mMapParams[value].mUseIrisFade != 0 ? 1 : 0;
                        s32 nextHasIrisGroup = gMapMgr->mMapParams[value].mIrisFadeGroup != 0 ? 1 : 0;
                        if (gMapMgr->mMapParams[prevMapId].mUseIrisFade != 0) {
                            if (nextUsesIrisFade != 0) {
                                fieldPlayer->mModeField->StartMainScreenIrisFadeOut(fieldPlayer->mPlayerIndex, 45);
                            } else {
                                fieldPlayer->mModeField->StartMainScreenWipeFadeOut(45);
                            }
                        } else if (prevHasIrisGroup != 0) {
                            if (nextHasIrisGroup != 0) {
                                fieldPlayer->mModeField->StartMainFadeToBlack(45);
                            } else {
                                fieldPlayer->mModeField->StartMainScreenIrisFadeOut(fieldPlayer->mPlayerIndex, 45);
                            }
                        } else if (nextUsesIrisFade != 0) {
                            fieldPlayer->mModeField->StartMainFadeToBlack(45);
                        } else if (nextHasIrisGroup != 0) {
                            fieldPlayer->mModeField->StartMainScreenIrisFadeOut(fieldPlayer->mPlayerIndex, 45);
                        } else {
                            fieldPlayer->mModeField->StartMainFadeToBlack(45);
                        }
                    }
                }
                fieldPlayer->mModeField->StartSubFadeToBlack(30);
                if (soundSeqValue != 0) {
                    fieldPlayer->mModeField->StopCurrentSoundSeq(30);
                }
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_OUT, 30);
            } else if (fieldPlayer->mFadesOnExit == 0 || fieldPlayer->mModeField->IsMainScreenFadeDone() != FALSE) {
                fieldPlayer->mCarriedPokemonId = IsCharacterHandleValid(&fieldPlayer->mCarriedCharacter) != FALSE
                                                     ? GetCharacterHandleTypeId(&fieldPlayer->mCarriedCharacter)
                                                     : 0;
                ResetTrail(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                gMapMgr->ReleaseMapPartyCharacters(fieldPlayer->mPlayerIndex);
                if (fieldPlayer->mCompeScriptId == 0 || fieldPlayer->mMap->mIsCompe == 0 || prevMapId != value) {
                    ReleaseLoadedMap(gMapMgr, fieldPlayer->mMap);
                    fieldPlayer->mMap = NULL;
                }
                StopStream(gStreamSound, 0);
                RemoveUnusedDataFiles(GetDataFileCache());
                FreeAllReleasedVramRefs(gTextureVramMgr);
                if (fieldPlayer->mKeepsCaptureEndScript == 0) {
                    fieldPlayer->mCaptureEndScriptId = 0;
                    fieldPlayer->mKeepsCaptureEndScript = 0;
                }
                fieldPlayer->mMenuCloseScriptId = 0;
                GetMissionState()->mMoveEventId = 0;
                fieldPlayer->mCaptureBlockScriptId = 0;
                if (GetMissionState()->mUnk_0d == 0) {
                    MissionData *missionData = GetMissionData();
                    if (missionData->IsMissionNonFreeByIdOrFirstFlag() == FALSE &&
                        missionData->IsMissionNonFreeBySecondFlag() == FALSE &&
                        DoesMissionPathDiffer(gMissionData, fieldPlayer->mPlayerIndex, prevMapId, value) != FALSE) {
                        fieldPlayer->mModeField->RequestMissionReload(fieldPlayer->mPlayerIndex, value);
                        fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_RELEASED;
                        goto block_45;
                    }
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_LOAD;
                goto block_46;
            }
        block_45:
        case FIELD_PLAYER_STATE_MAP_RELEASED:
            return 0;
        block_46:
        case FIELD_PLAYER_STATE_MAP_LOAD: {
            s32 missionId;
            MapLoadParams params;
            MapRecord *rec;
            fieldPlayer->ClearQueuedScripts(FALSE);
            missionId = gMissionState->mMissionId;
            if (missionId >= 0x1000) {
                missionId = gMissionData->GetMapMissionId(gMissionData->mMissionId);
            }
            params.mUpdateMode = MAP_UPDATE_MODE_IN_VIEW;
            params.mReusesLoadedMap = 1;
            params.mIsFreeMode = gMissionState->mIsFreeMode;
            params.mMapMissionId = missionId;
            params.mUnk_0e = gMissionState->mUnk_0d;
            params.mIsCompe = fieldPlayer->mCompeScriptId == 0 ? 0 : 1;
            params.mUsesCommonEntry = missionId == 0 ? 1 : 0;
            if (fieldPlayer->mNextMapId != 0) {
                params.mMapId = RemapMapId(fieldPlayer->mNextMapId);
                if (fieldPlayer->mMap == NULL) {
                    fieldPlayer->mMap = LoadFieldMap(gMapMgr, &params, NULL);
                }
                if (fieldPlayer->mCarriedPokemonId != 0) {
                    fieldPlayer->mNextRecordIndex = fieldPlayer->mMap->LookupMapRecordIndex();
                } else {
                    fieldPlayer->mNextRecordIndex = fieldPlayer->mMap->FindMapRecordIndex(fieldPlayer->mNextRecordName);
                }
                record = fieldPlayer->mMap->GetMapRecord(fieldPlayer->mNextRecordIndex);
            } else if (fieldPlayer->mNextRecordIndex != -1) {
                params.mMapId = RemapMapId(fieldPlayer->mNextMapIndex);
                if (fieldPlayer->mMap == NULL) {
                    fieldPlayer->mMap = LoadFieldMap(gMapMgr, &params, NULL);
                }
                record = fieldPlayer->mMap->GetMapRecord(fieldPlayer->mNextRecordIndex);
            }
            if (fieldPlayer->mMap != NULL) {
                LoadMapSoundGroup(fieldPlayer->mMap);
            }
            value = fieldPlayer->mMap->GetMapStatIndex();
            AddStatEntry(GetPlayStats(), 0x41000000, value, 1);
            fieldPlayer->mModeField->mHoldBaseSoundSeq = 1;
            fieldPlayer->mModeField->SetBaseSoundSeq(
                GetMapSoundSeqId(gMapMgr, GetFieldMapId(fieldPlayer->mMap), fieldPlayer->mMap), 0);
            if (fieldPlayer->mUsesArrivalRecord != 0) {
                if (record->mBgAnimScript != NULL) {
                    StartMapBgAnim(fieldPlayer->mMap->mMapBg, record->mBgAnimScript);
                } else if (record->mArrivalWalkKind == ARRIVAL_WALK_DELAYED) {
                    Yakumono *yakumono = fieldPlayer->mMap->GetYakumonoList()->GetFirstYakumono();
                    while (yakumono != NULL) {
                        if (yakumono->GetCharacterId() == YAKUMONO_OOKINAIWA_KITI) {
                            StartYakumonoAnim(yakumono, 16);
                            break;
                        }
                        yakumono = yakumono->GetNextYakumono();
                    }
                }
                StartMapFgmSequence(fieldPlayer->mMap, record->mFgmSequenceId);
            }
            fieldPlayer->mNextMapId = 0;
            SetCharacterHandle(&fieldPlayer->mCarriedCharacter, NULL);
            fieldPlayer->mNextMapIndex = 0;
            fieldPlayer->mFollowersRecalled =
                fieldPlayer->mModeField->PlacePartyOnMap(fieldPlayer->mPlayerIndex, record, fieldPlayer->mMap,
                                                         fieldPlayer->mArrivalKind, fieldPlayer->mUsesArrivalRecord);
            fieldPlayer->ResetCameraToPlayer(0);
            if (fieldPlayer->mCompeStartRequested != 0) {
                fieldPlayer->InitCompe(GetFieldMapId(fieldPlayer->mMap));
            }
            fieldPlayer->mModeField->OpenMenuMiniMap(fieldPlayer->mPlayerIndex, fieldPlayer->mMap);
            if ((fieldPlayer->mModeField->mFreezeFlags & 4) > 0) {
                value = 1;
            } else {
                value = 0;
            }
            fieldPlayer->mModeField->ClearFreezeFlags();
            if (value != 0) {
                fieldPlayer->mModeField->SetFreezeFlag4(TRUE);
            }
            fieldPlayer->mStep = fieldPlayer->mArrivalDelay + 2;
            if (fieldPlayer->SpawnCarriedPokemon(record, fieldPlayer->mMapSnatch) == FALSE) {
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, FALSE);
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_ARRIVE;
        }
        case FIELD_PLAYER_STATE_MAP_ARRIVE: {
            Player *character;
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                if (fieldPlayer->mStep != 0) {
                    break;
                }
                if (fieldPlayer->mCarriedPokemonId != 0) {
                    fieldPlayer->mModeField->FadeInMainScreen(45);
                } else {
                    if (GetMapMgrRecord(GetMapMgr(), fieldPlayer->mPrevMapId)->mIrisFadeGroup != 0 &&
                        IsIrisInAfterFlaggedMap(fieldPlayer->mMap->mParams)) {
                        fieldPlayer->mModeField->StartMainScreenIrisFadeIn(fieldPlayer->mPlayerIndex, -1);
                    } else if (GetMapMgrRecord(GetMapMgr(), fieldPlayer->mPrevMapId)->mIrisFadeGroup == 0 &&
                               IsIrisInAfterPlainMap(fieldPlayer->mMap->mParams)) {
                        fieldPlayer->mModeField->StartMainScreenIrisFadeIn(fieldPlayer->mPlayerIndex, -1);
                    } else if (IsIrisInMap(fieldPlayer->mMap->mParams)) {
                        fieldPlayer->mModeField->StartMainScreenIrisFadeIn(fieldPlayer->mPlayerIndex, -1);
                    } else {
                        fieldPlayer->mModeField->FadeInMainScreen(45);
                    }
                }
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_IN, 40);
                break;
            }
            character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
            if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
                KeepPlayerHeldInput(character);
            }
            fieldPlayer->mCaptureForced = 0;
            fieldPlayer->mCaptureRequested = fieldPlayer->mCaptureForced;
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            if (fieldPlayer->mRunsEntryScript != 0) {
                s32 startedScript = 0;
                u32 scriptId;
                scriptId = fieldPlayer->mEntryScriptId;
                if (scriptId != 0) {
                    fieldPlayer->mEntryScriptId = 0;
                    gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, scriptId, 0);
                    startedScript = 1;
                } else if (FindMapArrivalScript(gMissionData, GetFieldMapId(fieldPlayer->mMap),
                                                fieldPlayer->mNextRecordIndex, &scriptId) != FALSE &&
                           scriptId != 0) {
                    gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, scriptId, 0);
                    startedScript = 1;
                }
                if (startedScript != 0 && fieldPlayer->mFollowersRecalled != 0) {
                    ReturnRecalledFollowers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                    fieldPlayer->mFollowersRecalled = 0;
                }
            }
            if (fieldPlayer->mCompeStartRequested != 0) {
                fieldPlayer->mModeField->SetFreezeFlag8(TRUE, FALSE);
                fieldPlayer->mState = FIELD_PLAYER_STATE_COMPE_START_WAIT;
                fieldPlayer->mStep = 120;
                break;
            }
            if (GetFieldMapId(fieldPlayer->mMap) == 127) {
                Vec3 recordPosition = GetMapRecordPosition(
                    fieldPlayer->mMap, fieldPlayer->mMap->GetMapRecord(fieldPlayer->mNextRecordIndex));
                Player *firstMember = GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), 0);
                if (fieldPlayer->mNextRecordIndex == 2) {
                    recordPosition.x += 0xa0000;
                    recordPosition.z -= 0xa0000;
                    SetWalkControl(gCharacterMgr, firstMember, &recordPosition);
                    gModeMgr->RequestMapChangeByName(fieldPlayer->mPlayerIndex, MAP_HARBOR_A, "A4", 0);
                    fieldPlayer->mStep = 300;
                } else if (fieldPlayer->mNextRecordIndex == 1) {
                    recordPosition.x -= 0xa0000;
                    recordPosition.z += 0xa0000;
                    SetWalkControl(gCharacterMgr, firstMember, &recordPosition);
                    gModeMgr->RequestMapChangeByName(fieldPlayer->mPlayerIndex, MAP_SOUTH_A, "A7", 0);
                    fieldPlayer->mStep = 300;
                } else {
                    fieldPlayer->mStep = 0;
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_ARRIVE_WAIT;
                break;
            }
            if (GetFieldMapId(fieldPlayer->mMap) == 204) {
                fieldPlayer->mFollowersRecalled = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_ARRIVE_WAIT;
                fieldPlayer->mStep = 0;
                break;
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_ARRIVE_WAIT;
            fieldPlayer->mStep = 0;
            break;
        }
        case FIELD_PLAYER_STATE_MAP_ARRIVE_WAIT: {
            Player *character;
            if (fieldPlayer->mModeField->mHoldBaseSoundSeq != 0 &&
                fieldPlayer->mModeField->GetMainScreenFadeRemaining() < 15) {
                fieldPlayer->mModeField->mHoldBaseSoundSeq = 0;
                if (fieldPlayer->IsTelopDone() != FALSE) {
                    fieldPlayer->mModeField->SetBaseSoundSeq(fieldPlayer->mModeField->GetBaseSoundSeqId(), 0);
                }
            }
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            character = GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), 0);
            if (character != NULL && character->IsBusy() != FALSE) {
                break;
            }
            if (GetPartyRideKind(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex)) ==
                    PLAYER_RIDE_KIND_NONE &&
                fieldPlayer->mFollowersRecalled != 0) {
                ReturnRecalledFollowers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                fieldPlayer->mFollowersRecalled = 0;
            }
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->SetEnabledFlag4(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_TALK_TURN: {
            Character *talkCharacter;
            Character *talkPlayerCharacter;
            if (fieldPlayer->mStep < 10) {
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                break;
            }
            talkCharacter = fieldPlayer->mTalkCharacter.GetCharacter();
            talkPlayerCharacter = fieldPlayer->mTalkPlayerCharacter.GetCharacter();
            if ((talkCharacter != NULL && talkCharacter->IsControlDone() == FALSE &&
                 talkCharacter->GetCharacterKind() != CHARACTER_KIND_FIELD_POKEMON) ||
                (talkPlayerCharacter != NULL && talkPlayerCharacter->IsControlDone() == FALSE)) {
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                if (fieldPlayer->mStep <= 200) {
                    break;
                }
            }
            if (talkCharacter != NULL) {
                talkCharacter->mCharacterFlags &= ~CHARACTER_FLAGS_OUTLINES;
                talkCharacter->mCharacterFlags |= CHARACTER_FLAG_GREEN_OUTLINE;
                ShowCharacterMessage(6, FindOrAddCharacterHandle(gCharacterMgr, talkCharacter),
                                     fieldPlayer->mTalkMessageId);
            } else {
                ShowMessageWithArgs(6, fieldPlayer->mTalkMessageId, 0, 0, 0, 0);
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_TALK_MESSAGE;
            break;
        }
        case FIELD_PLAYER_STATE_TALK_MESSAGE:
            if (IsMessageWindowBusy(6) != FALSE) {
                break;
            }
            SetAllCharacterGreenOutlines(gCharacterMgr, 0);
            CloseMessageWindow(6);
            fieldPlayer->mTalkMessageId = 0;
            SetCharacterHandle(&fieldPlayer->mTalkCharacter, NULL);
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag2(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_PAIR_MESSAGE: {
            s32 step;
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            step = fieldPlayer->mStep;
            if (step == 0) {
                s32 firstNameId = fieldPlayer->mMessagePairs[0].mFirstNameId;
                s32 secondNameId = fieldPlayer->mMessagePairs[0].mSecondNameId;
                s32 pairIndex;
                fieldPlayer->mMessagePairCount = fieldPlayer->mMessagePairCount - 1;
                for (pairIndex = 0; pairIndex < fieldPlayer->mMessagePairCount; pairIndex++) {
                    fieldPlayer->mMessagePairs[pairIndex].mFirstNameId =
                        fieldPlayer->mMessagePairs[pairIndex + 1].mFirstNameId;
                    fieldPlayer->mMessagePairs[pairIndex].mSecondNameId =
                        fieldPlayer->mMessagePairs[pairIndex + 1].mSecondNameId;
                }
                ShowMessageWithArgs(3, 0x12e005b, firstNameId, secondNameId, 0, 0);
                fieldPlayer->mStep = 1;
                break;
            }
            fieldPlayer->mStep = step + 1;
            if (step <= 180) {
                break;
            }
            CloseMessageWindow(3);
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag2(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_MEMBER_ASK_MESSAGE:
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                if (fieldPlayer->mStep != 0) {
                    break;
                }
                ShowMessageWithArgs(3, 0x12e0052,
                                    GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex),
                                                       fieldPlayer->mAskedMemberIndex)
                                        ->GetNameNo(),
                                    0, 0, 0);
                break;
            }
            if (IsMessageWindowBusy(3) != FALSE) {
                break;
            }
            RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
            fieldPlayer->mState = FIELD_PLAYER_STATE_MEMBER_ASK_ANSWER;
            break;
        case FIELD_PLAYER_STATE_MEMBER_ASK_ANSWER: {
            s32 choice;
            if (IsMenuMgrChoiceOpen(gMenuMgr) != FALSE) {
                break;
            }
            if (gMenuMgr->mMenu != NULL) {
                choice = gMenuMgr->mMenu->GetMenuChoice();
            } else {
                choice = -1;
            }
            if (choice == 0) {
                Player *character;
                Player *askedMember;
                CloseMessageWindow(3);
                character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                askedMember = GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex),
                                                 fieldPlayer->mAskedMemberIndex);
                if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_PLAYER &&
                    askedMember != NULL && askedMember->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                    StartPartyRide(fieldPlayer->mPlayerIndex, askedMember);
                }
                fieldPlayer->mStep = 120;
                fieldPlayer->mState = FIELD_PLAYER_STATE_MEMBER_ASK_WAIT;
                break;
            }
            if (choice != 1) {
                break;
            }
            CloseMessageWindow(3);
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag2(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_MEMBER_ASK_WAIT:
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag2(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_SOLO_MESSAGE: {
            Player *character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
            s32 canUse;
            if (character == NULL) {
                canUse = 0;
            } else {
                canUse = IsTouchAllowed(character);
            }
            if (canUse == 0 || IsSoloMemberReady(&fieldPlayer->mSoloMember) == FALSE) {
                CloseMessageWindow(3);
                SetCharacterOrangeOutline(&fieldPlayer->mSoloMember, FALSE);
                fieldPlayer->mModeField->SetHpGaugeShowRequested(FALSE);
                fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              TRUE);
                fieldPlayer->SetEnabledFlag2(TRUE);
                fieldPlayer->mMap->SetMapSunlightPaused(FALSE);
                fieldPlayer->mMap->SetMapSpecialPaused(FALSE);
                SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
                break;
            }
            if (fieldPlayer->mModeField->IsMenuRequestDone() == FALSE) {
                break;
            }
            if (fieldPlayer->mStep > 0) {
                s32 wazaKind;
                MessageWindow *window;
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                if (fieldPlayer->mStep != 0) {
                    break;
                }
                wazaKind = GetCharacterWazaKind(&fieldPlayer->mSoloMember);
                if (fieldPlayer->IsAutoMode() != FALSE) {
                    break;
                }
                if (wazaKind == FIELD_ACTION_CARRY) {
                    window = ShowMessageWithArgs(3, 0x12e0053, GetCharacterNameNo(&fieldPlayer->mSoloMember), 0, 0, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                    break;
                }
                if (wazaKind == FIELD_ACTION_WHITE_CIRCLE) {
                    window = ShowMessageWithArgs(3, 0x12e0051, GetCharacterNameNo(&fieldPlayer->mSoloMember), 0, 0, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                    break;
                }
                if (wazaKind == FIELD_ACTION_HEAL) {
                    window = ShowMessageWithArgs(3, 0x12e0047, GetCharacterNameNo(&fieldPlayer->mSoloMember), 0, 0, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                    fieldPlayer->mModeField->SetHpGaugeShowRequested(TRUE);
                    break;
                }
                if (wazaKind == 7) {
                    window = ShowMessageWithArgs(3, 0x12e0047, GetCharacterNameNo(&fieldPlayer->mSoloMember), 0, 0, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                    fieldPlayer->mModeField->SetHpGaugeShowRequested(TRUE);
                    break;
                }
                window = ShowMessageWithArgs(3, 0x12e0043, GetCharacterNameNo(&fieldPlayer->mSoloMember), 0, 0, 0);
                window->mKeyWaitFgmNumber = 0;
                window->mEndFgmNumber = 0;
                break;
            }
            if (fieldPlayer->IsAutoMode() != FALSE) {
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_ANSWER;
                break;
            }
            if (IsMessageWindowBusy(3) != FALSE) {
                break;
            }
            RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
            fieldPlayer->mStep = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_ANSWER;
            break;
        }
        case FIELD_PLAYER_STATE_SOLO_ANSWER: {
            s32 step;
            if (fieldPlayer->mStep == 0) {
                Player *character =
                    GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                s32 canUse;
                s32 choice;
                if (character == NULL) {
                    canUse = 0;
                } else {
                    canUse = IsTouchAllowed(character);
                }
                if (canUse == 0 || IsSoloMemberReady(&fieldPlayer->mSoloMember) == FALSE) {
                    CloseMessageWindow(3);
                    CloseMgrMenuIconSet(GetMenuMgr(), 15);
                    fieldPlayer->mStep = FIELD_PLAYER_STEP_NO;
                    break;
                }
                if (fieldPlayer->IsAutoMode() != FALSE) {
                    choice = 0;
                } else if (gMenuMgr->mMenu != NULL) {
                    choice = gMenuMgr->mMenu->GetMenuChoice();
                } else {
                    choice = -1;
                }
                if (choice == 0) {
                    character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                    if (character != NULL) {
                        SetHitDisabled(character, 1);
                    }
                    CloseMessageWindow(3);
                    fieldPlayer->mStep = FIELD_PLAYER_STEP_YES;
                    break;
                }
                if (choice != 1) {
                    break;
                }
                character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    SetHitDisabled(character, 1);
                }
                CloseMessageWindow(3);
                fieldPlayer->mStep = FIELD_PLAYER_STEP_NO;
                break;
            }
            step = fieldPlayer->mStep;
            if (step >= FIELD_PLAYER_STEP_YES && step < FIELD_PLAYER_STEP_NO) {
                s32 canUse;
                s32 wazaKind;
                Vec3 position;
                MapObjectSpawnParams spawnParams;
                Character *soloMember;
                if (step != FIELD_PLAYER_STEP_YES_END) {
                    fieldPlayer->mStep = step + 1;
                    break;
                }
                if (IsMenuMgrChoiceOpen(gMenuMgr) != FALSE) {
                    break;
                }
                {
                    Character *candidate;
                    candidate = fieldPlayer->mSoloMember.GetCharacter();
                    if (candidate == NULL) {
                        canUse = 0;
                    } else if (candidate->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
                        canUse = 0;
                    } else if (candidate->IsHiddenOutOfPlay() != FALSE) {
                        canUse = 0;
                    } else if (((Pokemon *) candidate)->IsClaimed() != FALSE) {
                        canUse = 0;
                    } else {
                        canUse = 1;
                    }
                }
                if (canUse == 0) {
                    fieldPlayer->mStep = FIELD_PLAYER_STEP_NO_END;
                    break;
                }
                wazaKind = GetCharacterWazaKind(&fieldPlayer->mSoloMember);
                if (wazaKind == FIELD_ACTION_CARRY) {
                    fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_CARRY;
                    break;
                }
                if (wazaKind == 7) {
                    CopyToVec(position, GetCameraLookAtInMap(fieldPlayer->mCamera, fieldPlayer->mMap));
                } else {
                    position = *GetCharacterHandlePosition(&fieldPlayer->mSoloMember);
                }
                spawnParams.mObjectId = 0;
                spawnParams.mPosition.x = position.x;
                spawnParams.mPosition.y = position.y;
                spawnParams.mPosition.z = position.z;
                spawnParams.mSpawnMapId = 0;
                spawnParams.mSpawnId = -1;
                {
                    Yakumono *actionObject =
                        new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&spawnParams, fieldPlayer->mMap);
                    fieldPlayer->mSoloActionObject = actionObject;
                }
                StartCharacterApproach(&fieldPlayer->mSoloMember, fieldPlayer->mSoloActionObject, 0);
                SetMapDim(fieldPlayer->mMap, TRUE, 0);
                if (wazaKind == FIELD_ACTION_HEAL) {
                    soloMember = fieldPlayer->mSoloMember.GetCharacter();
                    fieldPlayer->SetOtherCharactersHidden(TRUE, NULL, soloMember, 0, FALSE);
                } else {
                    soloMember = fieldPlayer->mSoloMember.GetCharacter();
                    fieldPlayer->SetOtherCharactersHidden(TRUE, NULL, soloMember, 0, TRUE);
                }
                SetWeatherLayersHidden(fieldPlayer->mMap, 1);
                fieldPlayer->mMap->SetMapSunlightPaused(TRUE);
                fieldPlayer->mMap->SetMapSpecialPaused(TRUE);
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_CAMERA;
                break;
            }
            if (step < FIELD_PLAYER_STEP_NO) {
                break;
            }
            if (step != FIELD_PLAYER_STEP_NO_END) {
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                break;
            }
            if (IsMenuMgrChoiceOpen(gMenuMgr) != FALSE) {
                break;
            }
            SetCharacterOrangeOutline(&fieldPlayer->mSoloMember, FALSE);
            fieldPlayer->mModeField->SetHpGaugeShowRequested(FALSE);
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag2(TRUE);
            fieldPlayer->mMap->SetMapSunlightPaused(FALSE);
            fieldPlayer->mMap->SetMapSpecialPaused(FALSE);
            SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_SOLO_CAMERA:
            if (fieldPlayer->mStep == 0) {
                if (HasCharacterFinishedApproach(&fieldPlayer->mSoloMember) == FALSE) {
                    break;
                }
                if (GetCharacterWazaKind(&fieldPlayer->mSoloMember) == 7) {
                    Vec3 position = *GetCharacterHandlePosition(&fieldPlayer->mSoloMember);
                    position.z = position.z - position.y;
                    position.y = 0;
                    fieldPlayer->mCamera->LookAtPoint(&position, 20);
                }
                fieldPlayer->mStep = 1;
                break;
            }
            if (fieldPlayer->mCamera->mBlendFrames != fieldPlayer->mCamera->mBlendFrameCount) {
                break;
            }
            StartCharacterApproachAction(&fieldPlayer->mSoloMember);
            fieldPlayer->mStep = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_ACTION;
            break;
        case FIELD_PLAYER_STATE_SOLO_ACTION:
            if (fieldPlayer->UpdateSoloAction() != FALSE) {
                break;
            }
            SetMapDim(fieldPlayer->mMap, FALSE, 0);
            fieldPlayer->SetOtherCharactersHidden(FALSE, 0, 0, 0, FALSE);
            SetWeatherLayersHidden(fieldPlayer->mMap, 0);
            fieldPlayer->ResetCameraToPlayer(20);
            fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_CAMERA_BACK;
            break;
        case FIELD_PLAYER_STATE_SOLO_CAMERA_BACK: {
            Character *soloMember;
            if (fieldPlayer->mCamera->mBlendFrames != fieldPlayer->mCamera->mBlendFrameCount) {
                break;
            }
            SetCharacterKindOutline(&fieldPlayer->mSoloMember, FALSE);
            SetCharacterCyanOutline(&fieldPlayer->mSoloMember, FALSE);
            SetCharacterOrangeOutline(&fieldPlayer->mSoloMember, FALSE);
            StartCharacterForcedLeave(&fieldPlayer->mSoloMember);
            AddStat(GetPlayStats(), 0x11000011, 1);
            soloMember = fieldPlayer->mSoloMember.GetCharacter();
            TurnPlayerTo(fieldPlayer->mPlayerIndex, soloMember);
            (ShowMessageWithArgs(3, 0x12e0041, GetCharacterNameNo(&fieldPlayer->mSoloMember), 0, 0, 0))->SetSize(1, 0);
            fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_LEAVE;
            break;
        }
        case FIELD_PLAYER_STATE_SOLO_LEAVE: {
            Character *soloMember;
            Character *removedMember;
            if (HasCharacterFinishedForcedLeave(&fieldPlayer->mSoloMember) == FALSE) {
                break;
            }
            soloMember = fieldPlayer->mSoloMember.GetCharacter();
            RemoveMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), soloMember);
            removedMember = fieldPlayer->mSoloMember.GetCharacter();
            delete removedMember;
            delete fieldPlayer->mSoloActionObject;
            fieldPlayer->mSoloActionObject = NULL;
            if (IsMessageWindowClosed(3) == FALSE) {
                CloseMessageWindow(3);
            }
            fieldPlayer->mMap->SetMapSunlightPaused(FALSE);
            fieldPlayer->mMap->SetMapSpecialPaused(FALSE);
            fieldPlayer->mModeField->SetHpGaugeShowRequested(FALSE);
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag2(TRUE);
            SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_SOLO_CARRY: {
            Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
            Character *soloMember;
            if (GetPartyRideKind(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex)) !=
                PLAYER_RIDE_KIND_NONE) {
                Vec3 *position = character->GetPosition();
                StopPartyRide(fieldPlayer->mPlayerIndex, *position, 1, 0);
            }
            character->HoldInStandState();
            soloMember = fieldPlayer->mSoloMember.GetCharacter();
            RemoveActionControl(gCharacterMgr, soloMember);
            soloMember->SetCarryAwayState(character);
            SetMapDim(fieldPlayer->mMap, TRUE, 0);
            fieldPlayer->SetOtherCharactersHidden(TRUE, NULL, soloMember, 0, FALSE);
            SetWeatherLayersHidden(fieldPlayer->mMap, 1);
            fieldPlayer->mMap->SetMapSunlightPaused(TRUE);
            fieldPlayer->mMap->SetMapSpecialPaused(TRUE);
            fieldPlayer->RequestMapChangeWithCharacter(0, soloMember, 0, 0);
            fieldPlayer->mFadesOnExit = 1;
            SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
            fieldPlayer->mState = FIELD_PLAYER_STATE_SOLO_CARRY_WAIT;
            break;
        }
        case FIELD_PLAYER_STATE_CARRY_WAIT:
        case FIELD_PLAYER_STATE_SOLO_CARRY_WAIT:
            if (GetMemberCharacter(&gGameData->mParties[gGameData->mLocalPlayerIndex], 0)->IsStateHoldOver() == FALSE) {
                break;
            }
            fieldPlayer->mCarryAwayRequested = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_MENU: {
            Player *character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
            s32 canOpenMenu;
            if (character != NULL) {
                SetHitDisabled(character, 1);
            }
            if (fieldPlayer->mModeField->IsMenuRequestDone() == FALSE) {
                break;
            }
            if (fieldPlayer->mRemoveMemberIndex != -1) {
                fieldPlayer->CreatePartyMap();
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_PARTY_MAP_START;
                fieldPlayer->mRemoveMemberIndex = -1;
            }
            if (fieldPlayer->mRestartScriptId != 0) {
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESTART;
            }
            if (fieldPlayer->mModeField->IsPlayerMenuOpen(fieldPlayer->mPlayerIndex) == FALSE) {
                fieldPlayer->mMenuOpenRequested = 0;
                StartMapExtraTint(fieldPlayer->mMapSnatch, 0x7fff, 10);
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_IN, 10);
                fieldPlayer->mModeField->SetFreezeFlag16(FALSE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              TRUE);
                fieldPlayer->SetEnabledFlag16(TRUE);
                if (fieldPlayer->mMenuCloseScriptId > 0) {
                    gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mMenuCloseScriptId, 0);
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
                fieldPlayer->mRemoveMemberIndex = -1;
            }
            character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
            if (character == NULL) {
                canOpenMenu = 0;
            } else {
                canOpenMenu = IsMenuOpenAllowed(character);
            }
            if (canOpenMenu == 0) {
                fieldPlayer->mMenuOpenRequested = 0;
            }
            if (fieldPlayer->mMenuOpenRequested != 0) {
                break;
            }
            StartMapExtraTint(fieldPlayer->mMapSnatch, 0x7fff, 10);
            SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_IN, 10);
            fieldPlayer->mModeField->ClosePlayerMenu(fieldPlayer->mPlayerIndex);
            fieldPlayer->mModeField->SetFreezeFlag16(FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            if (fieldPlayer->mMenuCloseScriptId > 0) {
                gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mMenuCloseScriptId, 0);
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_REMOVE_MEMBER:
            if (fieldPlayer->UpdateLeavingCharacters() == 0) {
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag16(FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_LEAVE_MESSAGE:
            if (fieldPlayer->UpdateLeavingCharacters() == 0) {
                break;
            }
            if (IsMessageWindowBusy(3) != FALSE) {
                break;
            }
            CloseMessageWindow(3);
            fieldPlayer->mState = FIELD_PLAYER_STATE_LEAVE_END;
            break;
        case FIELD_PLAYER_STATE_LEAVE_END:
            fieldPlayer->mModeField->SetFreezeFlag16(FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            if (fieldPlayer->mMenuCloseScriptId > 0) {
                gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mMenuCloseScriptId, 0);
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_LIMIT_LEAVE_WAIT:
            if (fieldPlayer->UpdateLeavingCharacters() == 0) {
                break;
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_CHECK_LIMIT;
            break;
        case FIELD_PLAYER_STATE_CHECK_LIMIT:
            if (GetPokemonCountOverLimit(fieldPlayer->mPlayerIndex) > 0) {
                fieldPlayer->mModeField->OpenPlayerMenu(fieldPlayer->mPlayerIndex, TRUE);
                fieldPlayer->mState = FIELD_PLAYER_STATE_LIMIT_MENU;
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag16(FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            if (fieldPlayer->mCaptureEndScriptId != 0) {
                gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mCaptureEndScriptId, 0);
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_MAP_CHANGE_MESSAGE:
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                if (fieldPlayer->mStep != 0) {
                    break;
                }
                if (CountRemovableMembers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) == 1) {
                    ShowMessageWithArgs(3, 0x12e0038, 0, 0, 0, 0);
                    break;
                }
                ShowMessageWithArgs(3, 0x12e0039, 0, 0, 0, 0);
                break;
            }
            if (IsMessageWindowBusy(3) != FALSE) {
                break;
            }
            RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
            fieldPlayer->mStep = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_CHANGE_ANSWER;
            break;
        case FIELD_PLAYER_STATE_MAP_CHANGE_ANSWER: {
            s32 step = fieldPlayer->mStep;
            if (step == 0) {
                s32 choice;
                if (gMenuMgr->mMenu != NULL) {
                    choice = gMenuMgr->mMenu->GetMenuChoice();
                } else {
                    choice = -1;
                }
                if (choice == 0) {
                    CloseMessageWindow(3);
                    fieldPlayer->mStep = FIELD_PLAYER_STEP_YES;
                    break;
                }
                if (choice != 1) {
                    break;
                }
                CloseMessageWindow(3);
                fieldPlayer->mStep = FIELD_PLAYER_STEP_NO;
                break;
            }
            if (step >= FIELD_PLAYER_STEP_YES && step < FIELD_PLAYER_STEP_NO) {
                if (step != FIELD_PLAYER_STEP_YES_END) {
                    fieldPlayer->mStep = step + 1;
                    break;
                }
                if (IsMenuMgrChoiceOpen(gMenuMgr) != FALSE) {
                    break;
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_CHANGE_DISMISS;
                fieldPlayer->mRemoveMemberTimer = 0;
                fieldPlayer->mStep = 60;
                break;
            }
            if (step < FIELD_PLAYER_STEP_NO) {
                break;
            }
            if (step != FIELD_PLAYER_STEP_NO_END) {
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                break;
            }
            if (IsMenuMgrChoiceOpen(gMenuMgr) != FALSE) {
                break;
            }
            WalkPlayerBack(fieldPlayer->mPlayerIndex);
            fieldPlayer->mState = FIELD_PLAYER_STATE_MAP_CHANGE_DECLINED;
            fieldPlayer->mStep = 60;
            break;
        }
        case FIELD_PLAYER_STATE_MAP_CHANGE_DISMISS:
            if (CountRemovableMembers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) != 0) {
                s32 timer = fieldPlayer->mRemoveMemberTimer;
                s32 memberIndex;
                if (timer > 0) {
                    fieldPlayer->mRemoveMemberTimer = timer - 1;
                    break;
                }
                if (fieldPlayer->PickRandomMember(&memberIndex, TRUE) != FALSE) {
                    RemoveMemberAt(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                }
                fieldPlayer->mRemoveMemberTimer = RandomBelow(&gMapMgr->mRandom, 25) + 5;
                break;
            }
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->SetEnabledFlag4(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_MAP_CHANGE_DECLINED:
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag4(TRUE);
            fieldPlayer->mNextMapId = 0;
            SetCharacterHandle(&fieldPlayer->mCarriedCharacter, NULL);
            fieldPlayer->mNextMapIndex = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_KNOCKED_OUT: {
            s32 step;
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            step = fieldPlayer->mStep;
            if (step < 30) {
                fieldPlayer->mStep = step + 1;
            } else if (step == 30) {
                Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
                if (character != NULL) {
                    character->TryEnterState(PLAYER_STATE_STAND_FACE_DOWN);
                }
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                fieldPlayer->mRemoveMemberTimer = 0;
            } else if (step < 90) {
                fieldPlayer->mStep = step + 1;
            } else if (step == 90) {
                ShowMessageWithArgs(3, 0x12e0033, 0, 0, 0, 0);
                fieldPlayer->mStep = 900;
            } else if (step == 900) {
                s32 memberIndex;
                if (IsMessageWindowBusy(3) == FALSE) {
                    CloseMessageWindow(3);
                    while (CountRemovableMembers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) != 0) {
                        if (fieldPlayer->PickRandomMember(&memberIndex, TRUE) != FALSE) {
                            RemoveMemberAt(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                        }
                    }
                    SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_OUT, 60);
                    fieldPlayer->mModeField->StartMainFadeToBlack(60);
                    fieldPlayer->mModeField->StartSubFadeToBlack(60);
                    fieldPlayer->mStep = 901;
                }
            } else if (step >= 901 && step < 970) {
                s32 statOrMissionId;
                u32 readResult;
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                if (fieldPlayer->mStep == 970) {
                    statOrMissionId = GetStat(gPlayStats, 0x11000013);
                    fieldPlayer->mLoadedSave = (GameData *) ::operator new(0x56e0);
                    readResult = ReadSaveFile(gSaveFileMgr, fieldPlayer->mLoadedSave, sizeof(CommonData), 0);
                    if (readResult == SAVE_FILE_RESULT_OK) {
                        DC_FlushRange(fieldPlayer->mLoadedSave, sizeof(CommonData));
                        fieldPlayer->mLoadedSave->mDeliveryFlags = gGameData->mDeliveryFlags;
                        SetCommonData(gGameData, fieldPlayer->mLoadedSave);
                    } else if ((readResult - SAVE_FILE_RESULT_NEEDS_FORMAT) <= 1) {
                        InitCommonData(fieldPlayer->mLoadedSave);
                        SetCommonData(gGameData, fieldPlayer->mLoadedSave);
                        ::operator delete(fieldPlayer->mLoadedSave);
                        fieldPlayer->mLoadedSave = NULL;
                    } else if ((readResult - SAVE_FILE_RESULT_FAILED) <= 2) {
                        ::operator delete(fieldPlayer->mLoadedSave);
                        fieldPlayer->mLoadedSave = NULL;
                        fieldPlayer->mStep = 0;
                        fieldPlayer->mState = FIELD_PLAYER_STATE_READ_ERROR;
                        break;
                    }
                    if (fieldPlayer->mLoadedSave != NULL) {
                        readResult = ReadSaveFile(gSaveFileMgr, &fieldPlayer->mLoadedSave->mSaveData, 0x30d4, 1);
                        if (readResult == SAVE_FILE_RESULT_OK) {
                            DC_FlushRange(&fieldPlayer->mLoadedSave->mSaveData, 0x30d4);
                            ApplySaveData(gGameData, &fieldPlayer->mLoadedSave->mSaveData);
                            ::operator delete(fieldPlayer->mLoadedSave);
                        } else if ((readResult - SAVE_FILE_RESULT_NEEDS_FORMAT) <= 1) {
                            InitSaveData(&fieldPlayer->mLoadedSave->mSaveData);
                            ApplySaveData(gGameData, &fieldPlayer->mLoadedSave->mSaveData);
                            ::operator delete(fieldPlayer->mLoadedSave);
                            fieldPlayer->mLoadedSave = NULL;
                        } else if ((readResult - SAVE_FILE_RESULT_FAILED) <= 2) {
                            ::operator delete(fieldPlayer->mLoadedSave);
                            fieldPlayer->mLoadedSave = NULL;
                            fieldPlayer->mStep = 0;
                            fieldPlayer->mState = FIELD_PLAYER_STATE_READ_ERROR;
                            break;
                        }
                    }
                    if (statOrMissionId == 0) {
                        fieldPlayer->mLoadedSave = NULL;
                    }
                    statOrMissionId = GetMissionState()->GetMissionId();
                    if (statOrMissionId >= DELIVERY_MISSION_FIRST_ID && statOrMissionId <= DELIVERY_MISSION_LAST_ID) {
                        fieldPlayer->mStep = 4000;
                    } else {
                        fieldPlayer->mStep = 1000;
                    }
                }
            } else if (step >= 1000 && step < 1030) {
                MessageWindow *window;
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                if (fieldPlayer->mStep == 1030) {
                    if (fieldPlayer->mLoadedSave == NULL) {
                        fieldPlayer->mStep = 3000;
                    } else {
                        fieldPlayer->mModeField->FadeInMainScreen(1);
                        fieldPlayer->mMap->mDrawHidden = 1;
                        StartMapExtraTint(fieldPlayer->mMapSnatch, 0, 0);
                        window = ShowMessageWithArgs(3, 0x12e0013, 0, 0, 0, 0);
                        window->mKeyWaitFgmNumber = 0;
                        window->mEndFgmNumber = 0;
                        RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
                        fieldPlayer->mStep = 2000;
                    }
                }
            } else if (step == 2000) {
                s32 choice;
                if (gMenuMgr->mMenu != NULL) {
                    choice = gMenuMgr->mMenu->GetMenuChoice();
                } else {
                    choice = -1;
                }
                if (choice == 0) {
                    CloseMessageWindow(3);
                    fieldPlayer->mStep = 3000;
                } else if (choice == 1) {
                    fieldPlayer->mLoadedSave = NULL;
                    CloseMessageWindow(3);
                    fieldPlayer->mStep = 3000;
                }
            } else if (step >= 3000 && step < 3060) {
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                if (fieldPlayer->mStep == 3050) {
                    fieldPlayer->mModeField->StartMainFadeToBlack(1);
                    fieldPlayer->mModeField->StartSubFadeToBlack(1);
                }
            } else if (step == 3060) {
                if (fieldPlayer->mLoadedSave != NULL) {
                    fieldPlayer->mLoadedSave = NULL;
                    RequestNextFactory(gModeMgr, gFactoryModeField);
                } else {
                    RequestNextFactory(gModeMgr, gFactoryModeTitle);
                }
            } else if (step >= 4000 && step < 4030) {
                MessageWindow *window;
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                if (fieldPlayer->mStep == 4030) {
                    if (fieldPlayer->mLoadedSave == NULL) {
                        RequestNextFactory(gModeMgr, gFactoryModeCheckSystem);
                    } else {
                        fieldPlayer->mLoadedSave = NULL;
                        fieldPlayer->mModeField->FadeInMainScreen(1);
                        fieldPlayer->mMap->mDrawHidden = 1;
                        StartMapExtraTint(fieldPlayer->mMapSnatch, 0, 0);
                        window = ShowMessageWithArgs(3, 0x12e0008, 0, 0, 0, 0);
                        window->mKeyWaitFgmNumber = 0;
                        window->mEndFgmNumber = 0;
                        RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
                        fieldPlayer->mStep = 4100;
                    }
                }
            } else if (step == 4100) {
                s32 choice;
                if (gMenuMgr->mMenu != NULL) {
                    choice = gMenuMgr->mMenu->GetMenuChoice();
                } else {
                    choice = -1;
                }
                if (choice == 0) {
                    CloseMessageWindow(3);
                    fieldPlayer->mStep = 5000;
                } else if (choice == 1) {
                    CloseMessageWindow(3);
                    fieldPlayer->mStep = 6000;
                }
            } else if (step >= 5000 && step < 6000) {
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                if (fieldPlayer->mStep == 5050) {
                    fieldPlayer->mModeField->StartMainFadeToBlack(1);
                    fieldPlayer->mModeField->StartSubFadeToBlack(1);
                    gModeMgr->SetupGameForMission(gMissionState->mMissionId);
                    RequestNextFactory(gModeMgr, gFactoryModeField);
                }
            } else if (step >= 6000 && step < 7000) {
                fieldPlayer->mStep = fieldPlayer->mStep + 1;
                if (fieldPlayer->mStep == 6050) {
                    fieldPlayer->mModeField->StartMainFadeToBlack(1);
                    fieldPlayer->mModeField->StartSubFadeToBlack(1);
                    RequestNextFactory(gModeMgr, gFactoryModeTitle);
                }
            }
            if (fieldPlayer->mStep <= 60) {
                break;
            }
            if (fieldPlayer->mRemoveMemberTimer > 0) {
                fieldPlayer->mRemoveMemberTimer = fieldPlayer->mRemoveMemberTimer - 1;
                break;
            }
            {
                s32 memberIndex;
                if (fieldPlayer->PickRandomMember(&memberIndex, TRUE) != FALSE) {
                    RemoveMemberAt(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), memberIndex);
                }
            }
            fieldPlayer->mRemoveMemberTimer = RandomBelow(&gMapMgr->mRandom, 25) + 5;
            break;
        }
        case FIELD_PLAYER_STATE_RESTART:
            fieldPlayer->mStep = fieldPlayer->mStep + 1;
            if (fieldPlayer->mStep < 60) {
                break;
            }
            if (fieldPlayer->mStep == 60) {
                s32 messageId;
                Map *map;
                Pokemon *pokemon;
                gModeMgr->StopCurrentSoundSeq(60);
                messageId = gMissionState->mRestartMessageId;
                if (messageId == 0) {
                    messageId = 0x12e0009;
                }
                if (IsMessageWindowBusy(3) == FALSE) {
                    CloseMessageWindow(3);
                }
                ShowMessageWithArgs(3, messageId, 0, 0, 0, 0);
                map = fieldPlayer->mMap;
                for (Player *character = map->GetCharacterList()->GetFirstCharacter(); character != NULL;
                     character = character->GetNextCharacter()) {
                    SetMapTint0Disabled(character, FALSE);
                }
                for (pokemon = map->GetPokemonList()->GetFirstMapPokemon(); pokemon != NULL;
                     pokemon = pokemon->GetNextMapPokemon()) {
                    SetMapTint0Disabled(pokemon, FALSE);
                }
                for (Yakumono *yakumono = map->GetYakumonoList()->GetFirstYakumono(); yakumono != NULL;
                     yakumono = yakumono->GetNextYakumono()) {
                    SetMapTint0Disabled(yakumono, FALSE);
                }
                for (Item *item = map->GetItemList()->GetFirstItem(); item != NULL; item = item->GetNextItem()) {
                    SetMapTint0Disabled(item, FALSE);
                }
                SetMapBlackCover(fieldPlayer->mMap, TRUE, 120);
                fieldPlayer->mModeField->StartSubFadeToBlack(120);
                break;
            }
            if (IsMessageWindowBusy(3) == FALSE) {
                CloseMessageWindow(3);
            }
            if (fieldPlayer->mStep <= 200) {
                break;
            }
            if (IsMessageWindowClosed(3) == FALSE) {
                break;
            }
            fieldPlayer->mModeField->StartMainFadeToBlack(1);
            fieldPlayer->mModeField->StartSubFadeToBlack(1);
            SetupStartMembers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), TRUE);
            fieldPlayer->mModeField->SetMenuSaveEnabled(1);
            gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mRestartScriptId, 0);
            fieldPlayer->mRestartScriptId = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESTART_SCRIPT;
            break;
        case FIELD_PLAYER_STATE_TRIAL_PREPARE:
            if (fieldPlayer->mEncountWipe != NULL) {
                fieldPlayer->mEncountWipe->Update();
                if (fieldPlayer->mEncountWipe->IsDone() == FALSE) {
                    break;
                }
                delete fieldPlayer->mEncountWipe;
                fieldPlayer->mEncountWipe = NULL;
                fieldPlayer->mEndRequested = 0;
                fieldPlayer->mSavedPriorityLimit = GetPriorityLimit(
                    *fieldPlayer->mModeField, gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex]);
                fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL;
            } else {
                if (fieldPlayer->mModeField->IsSubScreenFadedOut() != FALSE) {
                    fieldPlayer->mTrialResult.mScore = fieldPlayer->mTrial->mScore;
                    fieldPlayer->mTrialResult.mCaptureCount = fieldPlayer->mTrial->mCaptureCount;
                    fieldPlayer->mTrialResult.mPlayFrames = fieldPlayer->mTrial->mPlayFrames;
                    fieldPlayer->mTrialTime = GetTrialTime(fieldPlayer->mTrial);
                }
                if (fieldPlayer->mModeField->IsMainScreenFadeDone() != FALSE) {
                    if (fieldPlayer->mTrialSoundSeqId != 0xffff0000) {
                        fieldPlayer->mModeField->StartSoundSeqById(fieldPlayer->mTrialSoundSeqId, 0);
                    }
                    {
                        Map *trialMap = GetTrialMap(fieldPlayer->mTrial);
                        MapCamera *camera = gMapMgr->mMainCamera;
                        Vec3 position;
                        SetVec(&position, 0x11000, 0, 0xc800);
                        AddVecCopy(&position, trialMap->mOrigin);
                        camera->LookAtPoint(&position, 0);
                    }
                    fieldPlayer->mModeField->FadeInMainScreen(30);
                    fieldPlayer->mEndRequested = 0;
                    fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL_FADE_IN;
                } else {
                    mapFrozen = 1;
                    break;
                }
            }
        case FIELD_PLAYER_STATE_TRIAL_FADE_IN:
            if (fieldPlayer->mModeField->IsMainScreenFadedIn() == FALSE ||
                fieldPlayer->mModeField->IsSubScreenFadedIn() == FALSE) {
                mapFrozen = 1;
                break;
            }
            fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL;
        case FIELD_PLAYER_STATE_TRIAL:
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                mapFrozen = 1;
                break;
            }
            if ((GetPressedKeys(&gInputMgr->mInput) & KEY_START) != 0 &&
                CanOpenQuitPrompt(fieldPlayer->mTrial) != FALSE) {
                fieldPlayer->mTrial->mQuitState = QUIT_STATE_REQUESTED;
            }
            value = UpdateTrial(fieldPlayer->mTrial);
            SetPriorityLimit(*fieldPlayer->mModeField, gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], 7);
            if (fieldPlayer->mTrialResult.mKeepsBestResults != 0) {
                fieldPlayer->mTrialResult.mScore = fieldPlayer->mTrial->mScore;
                fieldPlayer->mTrialResult.mCaptureCount = fieldPlayer->mTrial->mCaptureCount;
                fieldPlayer->mTrialResult.mPlayFrames = fieldPlayer->mTrial->mPlayFrames;
                fieldPlayer->mTrialTime = GetTrialTime(fieldPlayer->mTrial);
            }
            if (value == 6 || fieldPlayer->mEndRequested != 0) {
                if (fieldPlayer->mTrial->mNextTrialId == 0) {
                    fieldPlayer->mTrialResult.mCleared = 0;
                    fieldPlayer->mTrialResult.mEndRequested = 1;
                    fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
                    fieldPlayer->mModeField->StartMainFadeToBlack(10);
                    fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL_END;
                } else {
                    fieldPlayer->mModeField->StartMainFadeToBlack(1);
                    fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL_NEXT;
                }
                mapFrozen = 1;
                break;
            }
            if (value == 4) {
                fieldPlayer->mTrialResult.mCleared = 1;
                fieldPlayer->mTrialResult.mEndRequested = 0;
                fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
                fieldPlayer->mModeField->StartMainFadeToBlack(30);
                fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL_END;
                break;
            }
            if (value == 5) {
                fieldPlayer->mTrialResult.mCleared = 0;
                fieldPlayer->mTrialResult.mEndRequested = 0;
                fieldPlayer->mModeField->CloseLocalMenu(fieldPlayer->mPlayerIndex);
                fieldPlayer->mModeField->StartMainFadeToBlack(30);
                fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL_END;
                break;
            }
            if (value == 3) {
                mapFrozen = 1;
                break;
            }
            if (value != 2) {
                break;
            }
            mapUpdateFrozen = 1;
            break;
        case FIELD_PLAYER_STATE_TRIAL_NEXT: {
            Map *trialMap;
            fieldPlayer->SetMenuItem19Enabled(FALSE);
            fieldPlayer->SetMenuItem18Enabled(FALSE);
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            fieldPlayer->mTrialParams.mTrialId = fieldPlayer->mTrial->mNextTrialId;
            fieldPlayer->mTrialParams.mCarriesProgress = 1;
            fieldPlayer->mTrialParams.mCarriedProgress.mStartTime = GetTrialTime(fieldPlayer->mTrial);
            fieldPlayer->mTrialParams.mCarriedProgress.mPlayFrames = fieldPlayer->mTrial->mPlayFrames;
            fieldPlayer->mTrialParams.mCarriedProgress.mStartHp = fieldPlayer->mModeField->mMenuMgr->mHp;
            fieldPlayer->mTrialParams.mCarriedProgress.mScore = fieldPlayer->mTrial->mScore;
            fieldPlayer->mTrialParams.mCarriedProgress.mCaptureCount = fieldPlayer->mTrial->mCaptureCount;
            if (fieldPlayer->mTrial->mUsedDemoPen == 0) {
                trialMap = GetTrialMap(fieldPlayer->mTrial);
                AddTrialMapStat(gPlayStats, trialMap);
            }
            delete fieldPlayer->mTrial;
            fieldPlayer->mTrial = NULL;
            if (GetTrialTableRecord(GetTrialData(), fieldPlayer->mTrialParams.mTrialId)->mKeepsDataFiles == 0) {
                SetDeleteOnRelease(GetDataFileCache(), FALSE);
            } else {
                RemoveUnusedDataFiles(GetDataFileCache());
            }
            ReleaseMenuHpGauge(fieldPlayer->mModeField->mMenuMgr);
            DeleteMenuCompeTimer(fieldPlayer->mModeField->mMenuMgr);
            fieldPlayer->CreateTrial();
            fieldPlayer->mState = FIELD_PLAYER_STATE_TRIAL_PREPARE;
            break;
        }
        case FIELD_PLAYER_STATE_TRIAL_END: {
            fieldPlayer->SetMenuItem19Enabled(FALSE);
            fieldPlayer->SetMenuItem18Enabled(FALSE);
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                mapFrozen = 1;
                break;
            }
            SetPriorityLimit(*fieldPlayer->mModeField, gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                             fieldPlayer->mSavedPriorityLimit);
            if (fieldPlayer->mTrialResult.mCleared != 0) {
                SetTrialClearFlag(GetPlayerRecord(GetGameData(), fieldPlayer->mPlayerIndex),
                                  fieldPlayer->mTrialParams.mTrialId, 1);
            }
            if (fieldPlayer->mTrialResult.mKeepsBestResults != 0) {
                fieldPlayer->mTrialResult.mScore = fieldPlayer->mTrial->mScore;
                fieldPlayer->mTrialResult.mCaptureCount = fieldPlayer->mTrial->mCaptureCount;
                fieldPlayer->mTrialResult.mPlayFrames = fieldPlayer->mTrial->mPlayFrames;
                fieldPlayer->mTrialTime = GetTrialTime(fieldPlayer->mTrial);
                SetStat(gPlayStats, 0x11200014, fieldPlayer->mTrialResult.mScore);
                SetStat(gPlayStats, 0x11200015, fieldPlayer->mTrialResult.mCaptureCount);
                SetStat64(gPlayStats, 0x13200001, fieldPlayer->mTrialResult.mPlayFrames);
                fieldPlayer->mTrialResult.mUnk_03 =
                    GetStat(gPlayStats, 0x11200014) < fieldPlayer->mTrialResult.mScore ? 1 : 0;
            }
            if (fieldPlayer->mTrial->mUsedDemoPen == 0) {
                Map *trialMap = GetTrialMap(fieldPlayer->mTrial);
                AddTrialMapStat(gPlayStats, trialMap);
            }
            delete fieldPlayer->mTrial;
            fieldPlayer->mTrial = NULL;
            if (GetTrialTableRecord(GetTrialData(), fieldPlayer->mTrialParams.mTrialId)->mKeepsDataFiles == 0) {
                SetDeleteOnRelease(GetDataFileCache(), FALSE);
            } else {
                RemoveUnusedDataFiles(GetDataFileCache());
            }
            fieldPlayer->ResetCameraToPlayer(0);
            ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
            fieldPlayer->SetMenuItem19Enabled(FALSE);
            fieldPlayer->SetMenuItem18Enabled(FALSE);
            SetMenuStatus(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
            ReleaseMenuHpGauge(fieldPlayer->mModeField->mMenuMgr);
            DeleteMenuCompeTimer(fieldPlayer->mModeField->mMenuMgr);
            fieldPlayer->mModeField->ClearHpGaugeHidden();
            SetDemoPenEnabled(gInputMgr, FALSE);
            fieldPlayer->mTrialRequested = 0;
            SetDragEnabled(*fieldPlayer->mModeField, gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex], TRUE);
            gModeMgr->SetVolumeLimit(127);
            gModeMgr->UnloadSoundGroupsFromKind1();
            gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
            gModeMgr->StopCurrentSoundSeq(0);
            if (fieldPlayer->mMap != NULL) {
                LoadMapSoundGroup(fieldPlayer->mMap);
            }
            if (fieldPlayer->mMap != NULL) {
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_IN, 30);
            }
            fieldPlayer->mModeField->FadeInMainScreen(30);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_COMPE_START_WAIT: {
            Player *character;
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            fieldPlayer->SetEnabledFlag4(TRUE);
            character = GetMemberCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), 0);
            if (character != NULL && character->IsBusy() != FALSE) {
                break;
            }
            fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_COUNTDOWN, 0);
            fieldPlayer->mState = FIELD_PLAYER_STATE_COMPE_COUNTDOWN;
            break;
        }
        case FIELD_PLAYER_STATE_COMPE_COUNTDOWN:
            if (fieldPlayer->mModeField->IsScreenTelopDone() != FALSE) {
                break;
            }
            fieldPlayer->mModeField->mHoldBaseSoundSeq = 0;
            fieldPlayer->mModeField->SetBaseSoundSeq(fieldPlayer->mModeField->GetBaseSoundSeqId(), 0);
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_NONE, 0);
            fieldPlayer->mCompeStartRequested = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_COMPE_TIME_UP: {
            s32 score;
            s32 captureCount;
            s32 statIndex;
            if (fieldPlayer->mStep == 0) {
                if (fieldPlayer->mModeField->IsScreenTelopDone() != FALSE) {
                    break;
                }
                fieldPlayer->mModeField->StartMainFadeToBlack(60);
                fieldPlayer->mStep = 1;
                break;
            }
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            SetHp(GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex),
                  GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mHpMax);
            fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_NONE, 0);
            DeleteMenuCompeTimer(fieldPlayer->mModeField->mMenuMgr);
            score = fieldPlayer->mCompeResult.mCompeScore;
            captureCount = fieldPlayer->mCompeResult.mCompeCaptureCount;
            statIndex = fieldPlayer->mMap->mParams->mStatIndex;
            switch (statIndex) {
                case 20:
                    SetStat(gPlayStats, 0x11200016, score);
                    SetStat(gPlayStats, 0x11200017, captureCount);
                    break;
                case 12:
                    SetStat(gPlayStats, 0x11200018, score);
                    SetStat(gPlayStats, 0x11200019, captureCount);
                    break;
            }
            SetVariable(gMissionState, 0x1000cb, score);
            SetVariable(gMissionState, 0x1000cc, captureCount);
            if (fieldPlayer->mCompeScriptId != 0) {
                gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mCompeScriptId, 0);
            }
            fieldPlayer->mCompeScriptId = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_COMPE_QUIT_ASK: {
            s32 messageIdOrScore;
            s32 choiceOrCaptureCount;
            s32 statIndex;
            if (fieldPlayer->mStep == 0) {
                MessageWindow *window;
                if (fieldPlayer->mModeField->IsMainScreenFadedIn() == FALSE) {
                    break;
                }
                if (fieldPlayer->mModeField->IsSubScreenFadedIn() == FALSE) {
                    break;
                }
                if (fieldPlayer->mModeField->IsMenuRequestDone() == FALSE) {
                    break;
                }
                messageIdOrScore = 0;
                statIndex = fieldPlayer->mMap->mParams->mStatIndex;
                switch (statIndex) {
                    case 20:
                        messageIdOrScore = 0xd90016;
                        break;
                    case 12:
                        messageIdOrScore = 0xdb0018;
                        break;
                }
                window = ShowMessageWithArgs(3, messageIdOrScore, 0, 0, 0, 0);
                window->mKeyWaitFgmNumber = 0;
                window->mEndFgmNumber = 0;
                RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 128, 96, 0);
                fieldPlayer->mStep = 1;
                break;
            }
            if (fieldPlayer->mStep == 1) {
                if (gMenuMgr->mMenu != NULL) {
                    choiceOrCaptureCount = gMenuMgr->mMenu->GetMenuChoice();
                } else {
                    choiceOrCaptureCount = -1;
                }
                if (choiceOrCaptureCount == 0) {
                    CloseMessageWindow(3);
                    fieldPlayer->mModeField->StartMainFadeToBlack(60);
                    fieldPlayer->mModeField->StopCurrentSoundSeq(60);
                    fieldPlayer->mStep = 2;
                    break;
                }
                if (choiceOrCaptureCount != 1) {
                    break;
                }
                CloseMessageWindow(3);
                StartMapExtraTint(fieldPlayer->mMapSnatch, 0x7fff, 10);
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_IN, 10);
                fieldPlayer->mModeField->SetFreezeFlag16(FALSE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              TRUE);
                fieldPlayer->SetEnabledFlag16(TRUE);
                fieldPlayer->mMenuOpenRequested = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
                break;
            }
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            DeleteMenuCompeTimer(fieldPlayer->mModeField->mMenuMgr);
            fieldPlayer->mCompeResult.mCompeCancelled = 1;
            fieldPlayer->mCompeStartRequested = 0;
            messageIdOrScore = fieldPlayer->mCompeResult.mCompeScore;
            choiceOrCaptureCount = fieldPlayer->mCompeResult.mCompeCaptureCount;
            statIndex = fieldPlayer->mMap->mParams->mStatIndex;
            switch (statIndex) {
                case 20:
                    SetStat(gPlayStats, 0x11200016, messageIdOrScore);
                    SetStat(gPlayStats, 0x11200017, choiceOrCaptureCount);
                    break;
                case 12:
                    SetStat(gPlayStats, 0x11200018, messageIdOrScore);
                    SetStat(gPlayStats, 0x11200019, choiceOrCaptureCount);
                    break;
            }
            SetVariable(gMissionState, 0x1000cb, messageIdOrScore);
            SetVariable(gMissionState, 0x1000cc, choiceOrCaptureCount);
            gModeMgr->StartScriptThread(fieldPlayer->mPlayerIndex, fieldPlayer->mCompeScriptId, 0);
            fieldPlayer->mCompeScriptId = 0;
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            fieldPlayer->mMenuOpenRequested = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_IDLE;
            break;
        }
        case FIELD_PLAYER_STATE_MISSION_CLEAR: {
            Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
            s32 step = fieldPlayer->mStep;
            if (step == 0) {
                if (character != NULL) {
                    fieldPlayer->mPrevHeading = character->GetHeading();
                    SetTurnControl(gCharacterMgr, character, RADIANS_HALF_TURN, RADIANS_HALF_TURN);
                    character->StartPose(TRUE);
                }
                fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_MISSION_CLEAR, 0);
                fieldPlayer->mModeField->StopCurrentSoundSeq(30);
                fieldPlayer->mModeField->StartSoundSeqById(SOUND_SEQ_ID(GROUP_MISSION_CLEAR, SEQ_MISSION_CLEAR), 0);
                fieldPlayer->mStep = 1;
                break;
            }
            if (step < 0x200) {
                if ((step & FIELD_CLEAR_STEP_TELOP_DONE) == 0 &&
                    fieldPlayer->mModeField->IsScreenTelopDone() == FALSE) {
                    fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_NONE, 0);
                    fieldPlayer->mStep = fieldPlayer->mStep | FIELD_CLEAR_STEP_TELOP_DONE;
                }
                if ((fieldPlayer->mStep & FIELD_CLEAR_STEP_SOUND_DONE) == 0 &&
                    gModeMgr->IsModeSoundSeqPlaying() == FALSE) {
                    fieldPlayer->mStep = fieldPlayer->mStep | FIELD_CLEAR_STEP_SOUND_DONE;
                }
                if (fieldPlayer->mStep != (1 | FIELD_CLEAR_STEP_TELOP_DONE | FIELD_CLEAR_STEP_SOUND_DONE)) {
                    break;
                }
                if (character != NULL) {
                    character->StopPose();
                    SetTurnControl(gCharacterMgr, character, fieldPlayer->mPrevHeading, 0x1ac);
                }
                fieldPlayer->mStep = 0x200;
                break;
            }
            if (character != NULL && character->IsControlDone() == FALSE) {
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_CLASSUP: {
            Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
            s32 step = fieldPlayer->mStep;
            if (step == 0) {
                EffectOrbit *effects;
                fieldPlayer->mModeField->StopCurrentSoundSeq(120);
                SetTurnControl(gCharacterMgr, character, RADIANS_HALF_TURN, RADIANS_HALF_TURN);
                effects = new EffectOrbit;
                fieldPlayer->mEffects = effects;
                StartEffectOrbit(fieldPlayer->mEffects, character, fieldPlayer->mEffectCount);
                fieldPlayer->mStep = 1;
                break;
            }
            if (step == 1) {
                UpdateEffectOrbit(fieldPlayer->mEffects);
                if (IsEffectOrbitPast60Frames(fieldPlayer->mEffects) == FALSE) {
                    break;
                }
                character->StartPose(TRUE);
                fieldPlayer->mStep = 2;
                break;
            }
            if (step == 2) {
                UpdateEffectOrbit(fieldPlayer->mEffects);
                if (IsEffectOrbitFinished(fieldPlayer->mEffects) == FALSE) {
                    break;
                }
                delete fieldPlayer->mEffects;
                fieldPlayer->mEffects = NULL;
                fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_CLASSUP, 0);
                fieldPlayer->mModeField->StartSoundSeqById(SOUND_SEQ_ID(GROUP_LEVELUP_FANFARE, SEQ_LEVELUP_FANFARE), 0);
                fieldPlayer->mStep = 3;
                break;
            }
            if (step == 3) {
                if (fieldPlayer->mModeField->IsScreenTelopDone() != FALSE) {
                    break;
                }
                if (gModeMgr->IsModeSoundSeqPlaying() != FALSE) {
                    break;
                }
                fieldPlayer->mModeField->StartScreenTelop(TELOP_ID_NONE, 0);
                character->StopPose();
                fieldPlayer->mStep = 4;
                break;
            }
            if (step != 4) {
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case FIELD_PLAYER_STATE_ITEM: {
            Player *character = GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex));
            s32 step = fieldPlayer->mStep;
            if (step == 0) {
                if (character != NULL) {
                    character->StartPose(FALSE);
                    fieldPlayer->mPrevHeading = character->GetHeading();
                    SetTurnControl(gCharacterMgr, character, RADIANS_HALF_TURN, RADIANS_HALF_TURN);
                    Vec3 position = *character->GetPosition();
                    MapObjectSpawnParams spawnParams;
                    position.y += 0x3000;
                    position.z += 0x200;
                    spawnParams.mObjectId = fieldPlayer->mItemKind;
                    spawnParams.mPosition.x = position.x;
                    spawnParams.mPosition.y = position.y;
                    spawnParams.mPosition.z = position.z;
                    spawnParams.mSpawnMapId = 0;
                    spawnParams.mSpawnId = 0;
                    fieldPlayer->mItem =
                        new (TakeFreeCharacter(gCharacterMgr)) Item(&spawnParams, character->mAccessMap, character);
                }
                fieldPlayer->mStep = 1;
                break;
            }
            if (step == 1) {
                if (character != NULL && character->IsControlDone() == FALSE) {
                    break;
                }
                fieldPlayer->mStep = 2;
                break;
            }
            if (step == 2) {
                if (character != NULL) {
                    SetTurnControl(gCharacterMgr, character, fieldPlayer->mPrevHeading, 0x1ac);
                }
                if (fieldPlayer->mItem != NULL) {
                    delete fieldPlayer->mItem;
                    fieldPlayer->mItem = NULL;
                }
                fieldPlayer->mStep = 3;
                break;
            }
            if (step != 3) {
                break;
            }
            if (character != NULL && character->IsControlDone() == FALSE) {
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        }
        case 38:
            if (fieldPlayer->mMap->mMosaicShakeActive == 0) {
                break;
            }
            fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          TRUE);
            fieldPlayer->SetEnabledFlag16(TRUE);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
            break;
        case FIELD_PLAYER_STATE_SAVE_START: {
            Player *character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
            s32 canOpenMenu = (character == NULL) ? 0 : IsMenuOpenAllowed(character);
            if (canOpenMenu == 0 && fieldPlayer->mMenuOpenRequested != 0) {
                fieldPlayer->mMenuOpenRequested = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_MENU;
                break;
            }
            if (fieldPlayer->mSaveKind == FIELD_SAVE_RESUME) {
                AddStat(GetPlayStats(), 0x11000013, 1);
                SetVariable(gMissionState, 0x1000d7, 0);
            }
            gModeMgr->UnloadSoundGroupsFromKind2();
            fieldPlayer->mSavedSoundSeqId = fieldPlayer->mModeField->mCurrentSoundSeqId;
            fieldPlayer->mModeField->ModeBase::StartSoundSeqById(SOUND_SEQ_ID(GROUP_JINGLE, SEQ_SAVE_BRIDGE), 0);
            fieldPlayer->mModeField->SetFreezeFlag8(TRUE, TRUE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          FALSE);
            fieldPlayer->SetEnabledFlag16(FALSE);
            character = GetPlayerCharacter(GetPartyAt(GetParties(GetGameData()), fieldPlayer->mPlayerIndex));
            if (character != NULL) {
                SetHitDisabled(character, 1);
            }
            fieldPlayer->mStep = 30;
            fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_WRITE;
            break;
        }
        case FIELD_PLAYER_STATE_SAVE_WRITE: {
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            fieldPlayer->mSaveCommonData = new CommonData;
            fieldPlayer->mSaveData = new SaveData;
            BuildCommonData(gGameData, fieldPlayer->mSaveCommonData);
            BuildSaveData(gGameData, fieldPlayer->mSaveData);
            ResetPendingCount(gGameData);
            if (fieldPlayer->mSaveKind == FIELD_SAVE_RESUME) {
                fieldPlayer->mSaveData->mUnk_0003 = 0;
                if (fieldPlayer->mNextMissionId > 0x1000) {
                    fieldPlayer->mSaveDataView->ResetForNextMission(fieldPlayer->mNextMissionId);
                }
                fileNumber = 1;
            } else if (fieldPlayer->mSaveKind == FIELD_SAVE_END) {
                fieldPlayer->mSaveData->mUnk_0003 = 1;
                fileNumber = 2;
            }
            DC_FlushRange(fieldPlayer->mSaveCommonData, sizeof(CommonData));
            if (WriteSaveFile(gSaveFileMgr, fieldPlayer->mSaveCommonData, sizeof(CommonData), 0, 0) !=
                SAVE_FILE_RESULT_OK) {
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_ERROR;
                break;
            }
            DC_FlushRange(fieldPlayer->mSaveData, sizeof(SaveData));
            status = WriteSaveFile(gSaveFileMgr, fieldPlayer->mSaveData, sizeof(SaveData), fileNumber, 0);
            if (status != SAVE_FILE_RESULT_OK && status != SAVE_FILE_RESULT_PENDING) {
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_ERROR;
                break;
            }
            fieldPlayer->mStep = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_WAIT;
            break;
        }
        case FIELD_PLAYER_STATE_SAVE_WAIT: {
            if (fieldPlayer->mStep == 0) {
                status = AdvanceSaveRequests(gSaveFileMgr);
                if (status == SAVE_FILE_RESULT_PENDING) {
                    break;
                }
                if (status == SAVE_FILE_RESULT_OK) {
                    fieldPlayer->mStep = 1;
                    fieldPlayer->mModeField->ModeBase::StopCurrentSoundSeq(30);
                    break;
                }
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_ERROR;
                break;
            }
            if (gModeMgr->IsModeSoundSeqPlaying() != FALSE) {
                break;
            }
            delete fieldPlayer->mSaveCommonData;
            fieldPlayer->mSaveCommonData = NULL;
            delete fieldPlayer->mSaveData;
            fieldPlayer->mSaveData = NULL;
            if (fieldPlayer->mSaveKind == FIELD_SAVE_RESUME) {
                gModeMgr->UnloadSoundGroupsFromKind2();
                if (fieldPlayer->mMap != NULL) {
                    LoadMapSoundGroup(fieldPlayer->mMap);
                }
                fieldPlayer->mModeField->ModeBase::StartSoundSeqById(fieldPlayer->mSavedSoundSeqId, 120);
                fieldPlayer->mModeField->SetFreezeFlag8(FALSE, FALSE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              TRUE);
                fieldPlayer->SetEnabledFlag16(TRUE);
                fieldPlayer->mStep = 0;
                if (fieldPlayer->mMenuOpenRequested != 0) {
                    fieldPlayer->mState = FIELD_PLAYER_STATE_MENU;
                    break;
                }
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
                break;
            }
            SetMapBlackCover(fieldPlayer->mMap, TRUE, 60);
            fieldPlayer->mModeField->StartSubFadeToBlack(60);
            fieldPlayer->mStep = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_END_MESSAGE;
            break;
        }
        case FIELD_PLAYER_STATE_SAVE_END_MESSAGE: {
            MessageWindow *window;
            if (fieldPlayer->mStep != 0) {
                break;
            }
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            if (IsMessageWindowClosed(3) == FALSE) {
                break;
            }
            fieldPlayer->mModeField->FadeInMainScreen(1);
            fieldPlayer->mMap->mDrawHidden = 1;
            StartMapExtraTint(fieldPlayer->mMapSnatch, 0, 0);
            window = ShowMessageWithArgs(3, 0x12e002d, 0, 0, 0, 0);
            window->mKeyWaitFgmNumber = 0;
            window->mEndFgmNumber = 0;
            fieldPlayer->mStep = 1;
            break;
        }
        case FIELD_PLAYER_STATE_SAVE_ERROR: {
            MessageWindow *window;
            if (fieldPlayer->mStep == 0) {
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_OUT, 40);
                SetMapBlackCover(fieldPlayer->mMap, TRUE, 60);
                fieldPlayer->mModeField->StartSubFadeToBlack(60);
                fieldPlayer->mModeField->SetHpGaugeHideRequestedByFreeze(TRUE);
                fieldPlayer->mModeField->StopCurrentSoundSeq(40);
                fieldPlayer->mStep = 1;
                break;
            }
            if (fieldPlayer->mStep != 1) {
                break;
            }
            if (fieldPlayer->mModeField->IsSubScreenFadeDone() == FALSE) {
                break;
            }
            window = ShowMessageWithArgs(3, 0x12e0069, 0, 0, 0, 0);
            window->mKeyWaitFgmNumber = 0;
            window->mEndFgmNumber = 0;
            GetModeMgr()->mResetEnabled = 0;
            fieldPlayer->mStep = 2;
            break;
        }
        case FIELD_PLAYER_STATE_READ_ERROR: {
            MessageWindow *window;
            if (fieldPlayer->mStep == 0) {
                fieldPlayer->mModeField->FadeInMainScreen(1);
                fieldPlayer->mMap->mDrawHidden = 1;
                StartMapExtraTint(fieldPlayer->mMapSnatch, 0, 0);
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_OUT, 40);
                SetMapBlackCover(fieldPlayer->mMap, TRUE, 60);
                fieldPlayer->mModeField->StartSubFadeToBlack(60);
                fieldPlayer->mModeField->SetHpGaugeHideRequestedByFreeze(TRUE);
                fieldPlayer->mModeField->StopCurrentSoundSeq(40);
                fieldPlayer->mStep = 1;
                break;
            }
            if (fieldPlayer->mStep != 1) {
                break;
            }
            if (fieldPlayer->mModeField->IsSubScreenFadeDone() == FALSE) {
                break;
            }
            window = ShowMessageWithArgs(3, 0x12e0066, 0, 0, 0, 0);
            window->mKeyWaitFgmNumber = 0;
            window->mEndFgmNumber = 0;
            GetModeMgr()->mResetEnabled = 0;
            fieldPlayer->mStep = 2;
            break;
        }
        case 93: {
            if (fieldPlayer->mStep == 0) {
                s32 variableValue = GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mVariables[0x67];
                MissionState *missionState;
                GetPlayerRecord(GetGameData(), fieldPlayer->mPlayerIndex)->mVariables[0x67] = variableValue + 1;
                AddStat(GetPlayStats(), 0x1100001c, 1);
                AddStat(GetPlayStats(), 0x11000013, 1);
                SetVariable(gMissionState, 0x1000d7, 0);
                missionState = GetMissionState();
                if (GetVariable(missionState, 0x10006a) == 0) {
                    SetVariable(missionState, 0x10006a, 1);
                }
                fieldPlayer->mSaveCommonData = new CommonData;
                fieldPlayer->mSaveData = new SaveData;
                BuildCommonData(gGameData, fieldPlayer->mSaveCommonData);
                BuildSaveData(gGameData, fieldPlayer->mSaveData);
                ResetPendingCount(gGameData);
                fieldPlayer->mSaveDataView->ResetForNextMission(0x101f);
                ApplySaveData(gGameData, fieldPlayer->mSaveData);
                delete fieldPlayer->mSaveCommonData;
                fieldPlayer->mSaveCommonData = NULL;
                delete fieldPlayer->mSaveData;
                fieldPlayer->mSaveData = NULL;
                fieldPlayer->mStep = 4;
                break;
            }
            if (fieldPlayer->mStep != 4) {
                break;
            }
            RequestNextFactory(gModeMgr, gFactoryModeStaffroll);
            fieldPlayer->mStep = 0x3e8;
            break;
        }
        case FIELD_PLAYER_STATE_RELOAD_START:
            fieldPlayer->mModeField->SetFreezeFlag8(TRUE, FALSE);
            fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                          FALSE);
            fieldPlayer->SetEnabledFlag16(FALSE);
            fieldPlayer->mStep = 30;
            fieldPlayer->mState = FIELD_PLAYER_STATE_RELOAD;
            break;
        case FIELD_PLAYER_STATE_RELOAD: {
            CommonData *commonData;
            SaveData *saveData;
            if (fieldPlayer->mStep > 0) {
                fieldPlayer->mStep = fieldPlayer->mStep - 1;
                break;
            }
            commonData = new CommonData;
            saveData = new SaveData;
            BuildCommonData(gGameData, commonData);
            BuildSaveData(gGameData, saveData);
            SetCommonData(gGameData, commonData);
            ApplySaveData(gGameData, saveData);
            delete commonData;
            delete saveData;
            fieldPlayer->mStep = 1;
            fieldPlayer->mModeField->StartMainFadeToBlack(30);
            fieldPlayer->mModeField->StartSubFadeToBlack(30);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RELOAD_END;
            break;
        }
        case FIELD_PLAYER_STATE_RELOAD_END:
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            if (fieldPlayer->mModeField->IsSubScreenFadeDone() == FALSE) {
                break;
            }
            RequestNextFactory(gModeMgr, gFactoryModeDictionary);
            break;
        case 94: {
            s32 step;
            gFieldSaveFrames = gFieldSaveFrames + 1;
            step = fieldPlayer->mStep;
            if (step == 0) {
                fieldPlayer->mModeField->StopCurrentSoundSeq(40);
                fieldPlayer->mModeField->SetHpGaugeHideRequested(TRUE);
                SetMapBlackCover(fieldPlayer->mMap, TRUE, 60);
                fieldPlayer->mModeField->StartMainFadeToBlack(60);
                fieldPlayer->mModeField->StartSubFadeToBlack(60);
                fieldPlayer->mStep = 1;
            } else if (step == 1) {
                if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                    break;
                }
                fieldPlayer->mModeField->FadeInMainScreen(0);
                fieldPlayer->mStep = 2;
                unlockedDelivery = 0;
                if (GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mMissionRecords[58].mStatus == 5 &&
                    HasDeliveryUnlockBit(gGameData, 0x103b) == FALSE) {
                    UnlockDeliveryMission(gGameData, 0x103b);
                    unlockedDelivery = 1;
                }
                if (GetFieldPlayerRecord(gGameData, fieldPlayer->mPlayerIndex)->mMissionRecords[59].mStatus == 5 &&
                    HasDeliveryUnlockBit(gGameData, 0x103c) == FALSE) {
                    UnlockDeliveryMission(gGameData, 0x103c);
                    unlockedDelivery = 1;
                }
                if (unlockedDelivery == 0) {
                    break;
                }
                ShowMessageWithArgs(3, 0x12e008d, 0, 0, 0, 0);
                fieldPlayer->mStep = 90;
            } else if (step == 90) {
                if (IsMessageWindowBusy(3) != FALSE) {
                    break;
                }
                CloseMessageWindow(3);
                fieldPlayer->mStep = 2;
            } else if (step == 2) {
                fieldPlayer->mSaveCommonData = new CommonData;
                fieldPlayer->mSaveData = new SaveData;
                ShowMessageWithArgs(3, 0x12e0003, 0, 0, 0, 0);
                gFieldSaveFrames = 0;
                fieldPlayer->mModeField->ModeBase::StartSoundSeqById(SOUND_SEQ_ID(GROUP_JINGLE, SEQ_SAVE_BRIDGE), 0);
                AddStat(GetPlayStats(), 0x11000013, 1);
                SetVariable(gMissionState, 0x1000d7, 0);
                ResetPendingCount(gGameData);
                BuildCommonData(gGameData, fieldPlayer->mSaveCommonData);
                if (ReadSaveFile(gSaveFileMgr, fieldPlayer->mSaveData, sizeof(SaveData), 1) != SAVE_FILE_RESULT_OK) {
                    delete fieldPlayer->mSaveCommonData;
                    fieldPlayer->mSaveCommonData = NULL;
                    delete fieldPlayer->mSaveData;
                    fieldPlayer->mSaveData = NULL;
                    fieldPlayer->mStep = 0;
                    fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_ERROR;
                    break;
                }
                DC_FlushRange(fieldPlayer->mSaveData, sizeof(SaveData));
                CopyProgressToSaveData(gGameData, fieldPlayer->mSaveData);
                ApplySaveData(gGameData, fieldPlayer->mSaveData);
                DC_FlushRange(fieldPlayer->mSaveCommonData, sizeof(CommonData));
                if (WriteSaveFile(gSaveFileMgr, fieldPlayer->mSaveCommonData, sizeof(CommonData), 0, 0) !=
                    SAVE_FILE_RESULT_OK) {
                    fieldPlayer->mStep = 0;
                    fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_ERROR;
                    break;
                }
                DC_FlushRange(fieldPlayer->mSaveData, sizeof(SaveData));
                status = WriteSaveFile(gSaveFileMgr, fieldPlayer->mSaveData, sizeof(SaveData), 1, 0);
                if (status != SAVE_FILE_RESULT_OK && status != SAVE_FILE_RESULT_PENDING) {
                    fieldPlayer->mStep = 0;
                    fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_ERROR;
                    break;
                }
                fieldPlayer->mStep = 3;
            } else if (step == 3) {
                status = AdvanceSaveRequests(gSaveFileMgr);
                if (status != SAVE_FILE_RESULT_PENDING) {
                    delete fieldPlayer->mSaveCommonData;
                    fieldPlayer->mSaveCommonData = NULL;
                    delete fieldPlayer->mSaveData;
                    fieldPlayer->mSaveData = NULL;
                    if (status == SAVE_FILE_RESULT_OK) {
                        fieldPlayer->mStep = 4;
                    } else {
                        fieldPlayer->mStep = 0;
                        fieldPlayer->mState = FIELD_PLAYER_STATE_SAVE_ERROR;
                        break;
                    }
                }
                if (gFieldSaveFrames == 0x10e) {
                    fieldPlayer->mModeField->ModeBase::StopCurrentSoundSeq(30);
                }
            } else if (step == 4) {
                if (gFieldSaveFrames == 0x10e) {
                    fieldPlayer->mModeField->ModeBase::StopCurrentSoundSeq(30);
                }
                if (IsMessageWindowBusy(3) != FALSE) {
                    break;
                }
                CloseMessageWindow(3);
                fieldPlayer->mStep = 5;
            } else if (step == 5) {
                fieldPlayer->mModeField->StartMainFadeToBlack(30);
                fieldPlayer->mModeField->StartSubFadeToBlack(30);
                fieldPlayer->mStep = 6;
            } else if (step == 6) {
                if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                    break;
                }
                RequestNextFactory(gModeMgr, gFactoryModeTitle);
                fieldPlayer->mStep = 10;
            }
            break;
        }
        case FIELD_PLAYER_STATE_PARTY_MAP_CREATE:
            if (fieldPlayer->mStep == 0) {
                if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                    break;
                }
                fieldPlayer->CreatePartyMap();
                fieldPlayer->mModeField->RequestMenu(FIELD_MENU_REQUEST_POKEMON_FROM_MAP, 0, 0, 0);
                fieldPlayer->mStep = 1;
                break;
            }
            if (fieldPlayer->mStep != 1) {
                break;
            }
            if (fieldPlayer->mModeField->IsMenuRequestDone() == FALSE) {
                break;
            }
            fieldPlayer->mModeField->FadeInMainScreen(20);
            fieldPlayer->mState = FIELD_PLAYER_STATE_PARTY_MAP_START;
            break;
        case FIELD_PLAYER_STATE_PARTY_MAP_START:
            fieldPlayer->mPartyMap->StartReleaseSelection();
            fieldPlayer->mState = FIELD_PLAYER_STATE_PARTY_MAP_WAIT;
        case FIELD_PLAYER_STATE_PARTY_MAP_WAIT:
            if (fieldPlayer->mPartyMap->IsReleaseSelectionDone() == FALSE) {
                break;
            }
            fieldPlayer->mModeField->StartMainFadeToBlack(20);
            fieldPlayer->mState = FIELD_PLAYER_STATE_PARTY_MAP_DELETE;
            if (fieldPlayer->mPartyOverLimit != 0) {
                fieldPlayer->mModeField->RequestMenu(FIELD_MENU_REQUEST_CLOSE, 0, 0, 0);
                break;
            }
            RequestPlayerMenu(fieldPlayer->mModeField->mMenuMgr);
            fieldPlayer->mMenuOpenRequested = 1;
            break;
        case FIELD_PLAYER_STATE_PARTY_MAP_DELETE:
            if (fieldPlayer->mModeField->IsMainScreenFadeDone() == FALSE) {
                break;
            }
            GetModeMgr();
            gStreamSoundVolumeFollowsFade = 1;
            gWazaVolumeFollowsFade = 1;
            ReleaseLoadedMap(gMapMgr, fieldPlayer->mPartyMap);
            fieldPlayer->mPartyMap = NULL;
            StopAllWazaSounds(gWazaSound, 0);
            StopStream(GetStreamSound(), 0);
            SetDeleteOnRelease(GetDataFileCache(), FALSE);
            fieldPlayer->ResetCameraToPlayer(0);
            if (fieldPlayer->mPartyOverLimit != 0) {
                SetMapFgmFade(fieldPlayer->mMap, MAP_FGM_FADE_STATE_IN, 20);
                fieldPlayer->mModeField->FadeInMainScreen(20);
                fieldPlayer->mModeField->SetFreezeFlag16(FALSE);
                fieldPlayer->mModeField->SetPlayerDragVisible(gGameData->mPlayerInputIndices[fieldPlayer->mPlayerIndex],
                                                              TRUE);
                fieldPlayer->SetEnabledFlag16(TRUE);
                fieldPlayer->mStep = 0;
                fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
                break;
            }
            fieldPlayer->mModeField->FadeInMainScreen(20);
            fieldPlayer->mStep = 0;
            fieldPlayer->mState = FIELD_PLAYER_STATE_MENU;
            break;
        case FIELD_PLAYER_STATE_RECALL:
            if (fieldPlayer->mStep == 0) {
                StartFollowerRunsToPosition(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), TRUE);
                fieldPlayer->mStep = 1;
                break;
            }
            if (AreFollowerControlsDone(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex)) == FALSE) {
                break;
            }
            RecallFollowers(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex), FALSE);
            GetPlayerCharacter(GetFieldParty(gGameData, fieldPlayer->mPlayerIndex))->StartPendingLadderClimb();
            fieldPlayer->mRecallRequested = 0;
            SetCharacterHandle(&fieldPlayer->mSoloMember, NULL);
            fieldPlayer->mState = FIELD_PLAYER_STATE_RESUME;
    }
    fieldPlayer->NopByState();
    fieldPlayer->UpdateHelpers();
    fieldPlayer->UpdateHealing();
    fieldPlayer->UpdateTelop();
    if (mapFrozen != 0) {
        return 1;
    }
    if (mapUpdateFrozen != 0) {
        return 2;
    }
    return 0;
}

void FieldPlayer::NopByState() {
    switch (mState) {
        case FIELD_PLAYER_STATE_ENCOUNT_WIPE:
        case FIELD_PLAYER_STATE_CAPTURE_START:
        case FIELD_PLAYER_STATE_CAPTURE:
        case FIELD_PLAYER_STATE_RESULT0_FADE:
        case 24:
        case 25:
        case 26:
        case FIELD_PLAYER_STATE_CAPTURE_END_WAIT:
        case FIELD_PLAYER_STATE_NEW_POKEMON_SHOW:
        case FIELD_PLAYER_STATE_NEW_POKEMON_MESSAGE:
        case FIELD_PLAYER_STATE_CAPTURE_APPLY:
        case FIELD_PLAYER_STATE_CAPTURE_RETURN:
        case 32:
        case 33:
        case FIELD_PLAYER_STATE_LIMIT_MENU:
        case FIELD_PLAYER_STATE_LIMIT_LEAVE_WAIT:
        case FIELD_PLAYER_STATE_CHECK_LIMIT:
        case 37:
        case 38:
        case FIELD_PLAYER_STATE_KNOCKED_OUT:
        case 40:
        case FIELD_PLAYER_STATE_TRIAL_PREPARE:
        case FIELD_PLAYER_STATE_TRIAL_FADE_IN:
        case FIELD_PLAYER_STATE_TRIAL:
        case FIELD_PLAYER_STATE_TRIAL_END:
        case FIELD_PLAYER_STATE_SAVE_START:
        case FIELD_PLAYER_STATE_SAVE_WRITE:
        case FIELD_PLAYER_STATE_SAVE_WAIT:
        case FIELD_PLAYER_STATE_RELOAD_START:
        case FIELD_PLAYER_STATE_RELOAD:
        case FIELD_PLAYER_STATE_RELOAD_END:
        case 91:
            return;
    }
}

void FieldPlayer::PrepareDraw() {
    if (IsCharacterHandleValid(&mSelectedMember) != FALSE) {
        SetCharacterPolygonId(&mSelectedMember, 0);
    }
}

void FieldPlayer::Draw() {
    if (IsCharacterHandleValid(&mSelectedMember) != FALSE) {
        SetCharacterPolygonId(&mSelectedMember, -1);
    }
    if (mEncountWipe != NULL) {
        mEncountWipe->Draw();
    }
    if (mTrial != NULL) {
        DrawTrialArrow(mTrial);
    }
}

BOOL FieldPlayer::IsIdle() {
    if (mState == FIELD_PLAYER_STATE_IDLE) {
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::IsDraggingOrHelping() {
    if (mDraggingMember != 0) {
        return TRUE;
    }
    return IsHelpRunning();
}

s32 FieldPlayer::GetHelpActionKind() {
    s32 i;
    for (i = 0; i < FIELD_HELPER_MAX; i++) {
        HelperSlot *slot = &mHelpers[i];
        if (IsCharacterHandleValid(slot) != FALSE) {
            return GetCharacterWazaKind(&slot->mCharacter);
        }
    }
    return 0;
}

static inline BOOL IsReadyHelper(Pokemon *x) {
    if (x == NULL) {
        return FALSE;
    }
    if (x->GetCharacterKind() != CHARACTER_KIND_FOLLOWER) {
        return FALSE;
    }
    if (x->IsHiddenOutOfPlay() != FALSE) {
        return FALSE;
    }
    if (x->mClaimed != 0) {
        return FALSE;
    }
    return TRUE;
}

static inline Pokemon *GetHelperCharacter(FieldPlayer *fieldPlayer, s32 i, HelperSlot *slot) {
    if (IsCharacterHandleValid(slot) != FALSE) {
        return (Pokemon *) fieldPlayer->mHelpers[i].mCharacter.mCharacter;
    }
    return NULL;
}

BOOL FieldPlayer::AreHelpersReady() {
    s32 result = FALSE;
    s32 i;
    for (i = 0; i < FIELD_HELPER_MAX; i++) {
        HelperSlot *slot = &mHelpers[i];
        if (IsCharacterHandleValid(slot) != FALSE) {
            if (IsReadyHelper(GetHelperCharacter(this, i, slot)) != FALSE) {
                result = TRUE;
            } else {
                result = FALSE;
                break;
            }
        }
    }
    return result;
}

BOOL FieldPlayer::IsHelpIdle() {
    if (mHelpState == FIELD_HELP_IDLE) {
        return TRUE;
    }
    return FALSE;
}

// Builds the capture parameters for a position and requests the capture.
void FieldPlayer::RequestCaptureAt(Vec3 *pos, Character *character, u8 singlePokemon) {
    const CaptureRequest &request = gModeMgr->MakeCaptureRequest(pos, character);
    mCaptureOwner = request;
    mCaptureOwner.mPartyIndex = mPlayerIndex;
    mCaptureOwner.mForcedCapture = singlePokemon;
    if (singlePokemon != 0) {
        mCaptureOwner.mPokemonCount = 1;
    }
    if (IsCompeRunning() != FALSE) {
        mCaptureOwner.mExperienceDisabled = 1;
        mCaptureOwner.mNoPartners = 1;
    }
    mCaptureOwner.mUnk_2f = 1;
    mCaptureRequested = 1;
    mCaptureForced = 0;
}

void FieldPlayer::RequestCapture(CaptureRequest *request, u8 forced) {
    mCaptureOwner = *request;
    mCaptureRequested = 1;
    mCaptureForced = forced;
}

// Drops capture Pokemon that are gone and readies the ones left and the player for the capture.
BOOL FieldPlayer::StartCapturePokemon() {
    s32 i;
    s32 j;
    for (i = 0; i < mCaptureOwner.mPokemonCount; i++) {
        if (mCaptureOwner.mPokemon.mEntries[i].mHasCharacter != 0) {
            Pokemon *x = mCaptureOwner.mPokemon.mEntries[i].mHandle.GetPokemon();
            if (x != NULL) {
                if (IsNotInHiddenWait(x) != FALSE) {
                    continue;
                }
            }
            mCaptureOwner.mPokemonCount = mCaptureOwner.mPokemonCount - 1;
            for (j = i; j < mCaptureOwner.mPokemonCount; j++) {
                mCaptureOwner.mPokemon.mEntries[j] = mCaptureOwner.mPokemon.mEntries[j + 1];
            }
            i--;
        }
    }
    if (mCaptureOwner.mPokemonCount == 0) {
        return FALSE;
    }
    {
        Character *noCharacter = NULL;
        for (i = 0; i < mCaptureOwner.mPokemonCount; i++) {
            Character *x;
            x = mCaptureOwner.mPokemon.mEntries[i].mHandle.GetCharacter();
            if (x != NULL) {
                x->StartCaptureReaction();
            }
        }
    }
    {
        Player *playerCharacter = GetPlayerCharacter(&gGameData->mParties[mCaptureOwner.mPartyIndex]);
        if (playerCharacter != NULL) {
            playerCharacter->StartCaptureReaction();
            SetWaitControl(gCharacterMgr, playerCharacter);
        }
    }
    return TRUE;
}

void FieldPlayer::EndCapturePokemon(s32 captureResult) {
    s32 i;
    Character *noCharacter = NULL;
    for (i = 0; i < mCaptureOwner.mPokemonCount; i++) {
        Character *character;
        character = mCaptureOwner.mPokemon.mEntries[i].mHandle.GetCharacter();
        if (character != NULL) {
            character->StopCaptureReaction(captureResult);
        }
    }
    {
        Player *playerCharacter = GetPlayerCharacter(&gGameData->mParties[mCaptureOwner.mPartyIndex]);
        if (playerCharacter != NULL) {
            playerCharacter->StopCaptureReaction(captureResult);
            RemoveActionControl(gCharacterMgr, playerCharacter);
        }
    }
}

// Builds the capture map and the transition that leads into the capture.
void FieldPlayer::StartEncountWipe() {
    EncountHeapSettings k;
    EncountWipeParams wipeParams;
    EncountWipe *wipe;
    HSN::HeapExpBase *heap;
    s32 i;
    Character *nullCharacter = NULL;
    SetDeleteOnRelease(GetDataFileCache(), TRUE);
    mCaptureMap = CreateCaptureMap();
    switch (mCaptureOwner.mEncountKind) {
        case 0:
            wipeParams.mKind = 0;
            break;
        case 1:
            wipeParams.mKind = 1;
            break;
        case 2:
            wipeParams.mKind = 2;
            break;
    }
    wipeParams.mMap = mMap;
    wipeParams.mCaptureMap = mCaptureMap;
    wipeParams.mSoundSeqId = mCaptureOwner.mCaptureSeqId;
    wipeParams.mPosX = mCaptureOwner.mPosition.x;
    wipeParams.mPosY = mCaptureOwner.mPosition.y;
    wipeParams.mPosZ = mCaptureOwner.mPosition.z;
    if (mCaptureOwner.mEncountSpeciesNo != 0) {
        wipeParams.mSpeciesNo = mCaptureOwner.mEncountSpeciesNo;
    } else {
        Character *x;
        x = mCaptureOwner.mPokemon.mEntries[0].mHandle.GetCharacter();
        if (x != NULL) {
            wipeParams.mSpeciesNo = x->GetNameNo();
        } else {
            wipeParams.mSpeciesNo = 0;
        }
    }
    if (mCaptureOwner.mEncountTextId != 0) {
        wipeParams.mTextId = mCaptureOwner.mEncountTextId;
    } else if (mCaptureOwner.mPokemonCount == 1) {
        wipeParams.mTextId = 0x012e0049;
    } else {
        wipeParams.mTextId = 0x012e004a;
    }
    // The transition is allocated from the high end of the heap.
    k.mAllocFromLow = 0;
    heap = gHeapMgr->mCurrentHeap;
    k.mHeap = heap;
    k.mAlignment = 4;
    k.mSavedAlignment = ExchangeFirstByte(&heap->mAlignment, &k.mAlignment);
    k.mSavedAllocFromLow = ExchangeSecondByte(&heap->mAllocFromLow, &k.mAllocFromLow);
    wipe = new EncountWipe(&wipeParams);
    k.mHeap->mAllocFromLow = k.mSavedAllocFromLow;
    k.mHeap->mAlignment = k.mSavedAlignment;
    mEncountWipe = wipe;
    for (i = 0; i < mCaptureOwner.mPokemonCount; i++) {
        Character *x;
        if (IsCharacterHandleValid(&mCaptureOwner.mPokemon.mEntries[i].mHandle) != FALSE) {
            x = mCaptureOwner.mPokemon.mEntries[i].mHandle.mCharacter;
        } else {
            x = nullCharacter;
        }
        if (x != NULL) {
            x->mCharacterFlags |= CHARACTER_FLAG_DRAW_OVER_COVER;
        }
    }
}

BOOL FieldPlayer::UpdateEncountWipe() {
    mEncountWipe->Update();
    return mEncountWipe->IsDone();
}

void FieldPlayer::EndEncountWipe() {
    delete mEncountWipe;
    mEncountWipe = NULL;
    s32 i = 0;
    Character *z = NULL;
    for (; i < mCaptureOwner.mPokemonCount; i++) {
        Character *character;
        if (IsCharacterHandleValid(&mCaptureOwner.mPokemon.mEntries[i].mHandle) != FALSE) {
            character = mCaptureOwner.mPokemon.mEntries[i].mHandle.mCharacter;
        } else {
            character = z;
        }
        if (character != NULL) {
            character->mCharacterFlags &= ~CHARACTER_FLAG_DRAW_OVER_COVER;
        }
    }
}

// Opens the capture screen once the wipe has run.
void FieldPlayer::StartCapture() {
    s32 i;
    for (i = 0; i < mCaptureOwner.mPokemonCount; i++) {
        EnumInt pokemonId = (EnumInt) mCaptureOwner.mPokemon.mEntries[i].mSpecies;
        PokemonRecord *record = gPokemonDataTable->mEntries[pokemonId].mRecord;
        if (record != NULL) {
            GameData *gameData = gGameData;
            SetZukanEntrySeen(&gameData->mPlayerRecords[gameData->mPlayerRecordIndices[mPlayerIndex]],
                              record->mSpeciesNo);
        }
    }
    mUsedPokemonCount = 0;
    mEndRequested = 0;
    ShowMenuCompeTimer(mModeField->mMenuMgr, gGameData->mKeyLayout);
    ShowMenuHpGauge(mModeField->mMenuMgr);
    mModeField->mMenuMgr->mHpGauge.mSlideState = HP_GAUGE_SLIDE_BACK;
    if (mModeField->mMenuMgr->mCompeTimer.mShowMode != -1) {
        mModeField->mMenuMgr->mCompeTimer.mState = MENU_COMPE_TIMER_STATE_SLIDE_BACK;
    }
    mModeField->SetupCaptureMenuButtons(mPlayerIndex);
    mCaptureMap->SetTimerEnabled(TRUE);
    mCaptureMap->StartCapture();
    s32 captureSeqId = mCaptureOwner.mCaptureSeqId;
    if (captureSeqId != mModeField->GetSoundSeqId()) {
        gModeMgr->UnloadSoundGroupsFromKind1();
        gModeMgr->LoadKind1SoundGroup(GROUP_CAPTURE_FGM);
        gModeMgr->StopCurrentSoundSeq(0);
        mModeField->StartSoundSeqById(captureSeqId, 0);
    }
}

void MakeRoomInParty(s32 playerIndex) {
    s32 memberCount = gGameData->mParties[playerIndex].mMemberCount;
    if (memberCount == 24) {
        Player *character = NULL;
        s32 memberIndex;
        for (memberIndex = 0; memberIndex < memberCount; memberIndex++) {
            character = GetMemberCharacter(&gGameData->mParties[playerIndex], memberIndex);
            if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER &&
                IsAllowedCharacter(character) != FALSE) {
                break;
            }
        }
        RemoveMemberAt(&gGameData->mParties[playerIndex], memberIndex);
        delete character;
    }
}

BOOL FieldPlayer::RecordNewPokemon() {
    mNewPokemonCount = 0;
    if (mCaptureOwner.mRecordsNewPokemon != 0) {
        MapCaptureRecord *entries;
        s32 count = mCaptureMap->GetCaptureRecords(&entries);
        s32 i;
        for (i = 0; i < count; i++) {
            s32 pokemonId = entries[i].mSpecies;
            u32 speciesNo = gPokemonDataTable->mEntries[pokemonId].mRecord->mSpeciesNo;
            if (IsZukanEntryCaptured(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]],
                                     speciesNo) == FALSE) {
                SetZukanEntryCaptured(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]],
                                      speciesNo);
                mNewPokemonIds[mNewPokemonCount++] = pokemonId;
            }
        }

        if (mNewPokemonCount != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

static inline Party *GetPartyOfPlayer(u8 i) {
    return &gGameData->mParties[i];
}

// Applies the capture result: adds caught Pokemon and removes the ones used up.
void FieldPlayer::ApplyCaptureResult() {
    s32 doomedCount;
    s32 capturedCount;
    s32 i;
    s32 captured;
    Pokemon *pokemon;
    s32 speciesNo;
    s32 removesCharacter;
    s32 replacedUsed;
    s32 k;
    s32 usedSpeciesNo;
    s32 j;
    s32 pokemonId;
    Pokemon *character;
    u16 insertTag;
    u8 isNotRemovable;
    MapCaptureRecord *capturedEntries;
    PokemonSpawnParams newMember;
    CharacterHandle doomed[24];
    Character *usedCharacters[24];
    CharacterHandle *clearSlot;
    Map *map;
    Party *party;
    PlayStats *playStats;
    doomedCount = 0;
    clearSlot = doomed;
    do {
        clearSlot->mCharacter = 0;
        clearSlot++;
    } while (clearSlot != &doomed[24]);
    mCaptureResults.mTimeLimit = mCaptureMap->GetTimeLimit();
    mCaptureResults.mTimeRemaining = mCaptureMap->GetTimeRemaining();
    mCaptureResults.mResultPlayerIndex = gGameData->mLocalPlayerIndex;
    mCaptureResults.mResultPokemonCount = mCaptureOwner.mPokemonCount;
    mCaptureResults.mMaxCapturedAtOnce = mCaptureMap->GetMaxCapturedAtOnce();
    capturedCount = mCaptureMap->GetCaptureRecords(&capturedEntries);
    for (i = 0; i < mCaptureOwner.mPokemonCount; i++) {
        captured = 0;
        for (j = 0; j < capturedCount; j++) {
            if (i == capturedEntries[j].mTargetIndex) {
                captured = 1;
                break;
            }
        }

        pokemon = (Pokemon *) mCaptureMap->GetTarget(i);
        pokemonId = mCaptureOwner.mPokemon.mEntries[i].mSpecies;
        if (pokemonId != 0) {
            speciesNo = gPokemonDataTable->mEntries[pokemonId].mRecord->mSpeciesNo;
            character = NULL;
            removesCharacter = 0;
            if (captured != 0) {
                if (speciesNo == pokemon->GetNoInKind()) {
                    pokemon->IsCaptured();
                    AddStat(gPlayStats, 0x11000002, 1);
                    character = mCaptureOwner.mPokemon.mEntries[i].mHandle.GetPokemon();
                    mCaptureResults.mResults[i].mPokemonId = pokemonId;
                    mCaptureResults.mResults[i].mCaptured = 1;
                    SetCharacterHandle(&mCaptureResults.mResults[i].mCharacterHandle, NULL);
                    if (mMap->mIsCompe != 0) {
                        AddCompeScore(pokemonId);
                        removesCharacter = 1;
                    } else {
                        replacedUsed = 0;
                        for (k = 0; k < mUsedPokemonCount; k++) {
                            if (mUsedPokemon[k].mMemberIndex == -1 && mUsedPokemon[k].mPokemonId != 0) {
                                usedSpeciesNo =
                                    gPokemonDataTable->mEntries[mUsedPokemon[k].mPokemonId].mRecord->mSpeciesNo;
                                if (usedSpeciesNo == pokemon->GetNoInKind()) {
                                    mUsedPokemon[k].mPokemonId = 0;
                                    replacedUsed = 1;
                                    break;
                                }
                            }
                        }

                        if (replacedUsed != 0) {
                            removesCharacter = 1;
                        } else if (mCaptureOwner.mSkipsJoinParty == 0) {
                            isNotRemovable = mCaptureOwner.mPokemon.mEntries[i].mNotRemovable;
                            newMember.mSpecies = pokemonId;
                            newMember.mKind = POKEMON_KIND_FOLLOWER;
                            newMember.mPokemonFlags = 0;
                            newMember.mSpawnMapId = mMap->mMapId;
                            if (character != NULL) {
                                newMember.mPosition.mVec = *character->GetPosition();
                                newMember.mHeading = character->mHeading;
                                newMember.mSpawnId =
                                    (mMap->mSpawnMgr != NULL) ? (FindSpawnId(mMap->mSpawnMgr, character)) : (-1);
                                insertTag = character->mSpawnCharacterId;
                            } else {
                                newMember.mPosition.mVec.x = mCaptureOwner.mPosition.x;
                                newMember.mPosition.mVec.y = mCaptureOwner.mPosition.y;
                                newMember.mPosition.mVec.z = mCaptureOwner.mPosition.z;
                                newMember.mHeading = RADIANS_HALF_TURN;
                                newMember.mSpawnId = -1;
                                insertTag = 0;
                            }
                            newMember.mPartyIndex = mPlayerIndex;
                            newMember.mSourcePokemon = 0;
                            newMember.mUnk_2a = 0;
                            MakeRoomInParty(mCaptureOwner.mPartyIndex);
                            k = InsertPokemonMember(&gGameData->mParties[mCaptureOwner.mPartyIndex], &newMember,
                                                    insertTag, -1);
                            if (isNotRemovable != 0) {
                                SetMemberRemovable(&gGameData->mParties[mCaptureOwner.mPartyIndex], k, FALSE);
                            }
                            removesCharacter = 1;
                        }
                    }
                }
                if (character != NULL) {
                    CountMapSpeciesNoCapture(mMap, character);
                }
            } else {
                if (speciesNo == pokemon->GetNoInKind()) {
                    AddStat(gPlayStats, 0x11000003, 1);
                    character = mCaptureOwner.mPokemon.mEntries[i].mHandle.GetPokemon();
                    mCaptureResults.mResults[i].mPokemonId = mCaptureOwner.mPokemon.mEntries[i].mSpecies;
                    mCaptureResults.mResults[i].mCaptured = 0;
                    mCaptureResults.mResults[i].mCharacterHandle.mCharacter =
                        mCaptureOwner.mPokemon.mEntries[i].mHandle.mCharacter;
                    mCaptureResults.mResults[i].mCharacterHandle.mSerial =
                        mCaptureOwner.mPokemon.mEntries[i].mHandle.mSerial;
                    if (character != NULL) {
                        character->ApplyPokemonFlags(pokemon->mPokemonFlags);
                    }
                }
                SetCharacterHandle(&mCaptureOwner.mPokemon.mEntries[i].mHandle, NULL);
                mCaptureOwner.mPokemon.mEntries[i].mSpecies = 0;
            }
            if (character != NULL) {
                if (removesCharacter != 0 || mCaptureOwner.mDeletesCaptured != 0) {
                    SetCharacterHandle(&doomed[doomedCount++], character);
                }
            }
        }
    }

    playStats = gPlayStats;
    AddSignedStat64(playStats, 0x14000003, mCaptureMap->GetTotalLineLength());
    ReleaseLoadedMap(gMapMgr, mCaptureMap);
    mCaptureMap = NULL;
    StopAllWazaSounds(gWazaSound, 0);
    StopStream(gStreamSound, 0);
    SetDeleteOnRelease(GetDataFileCache(), FALSE);
    ResetCameraToPlayer(0);
    ((vu8 *) &reg_G2_MOSAIC)[0] = 0;
    mModeField->SetMenuItem19Enabled(mPlayerIndex, FALSE);
    mModeField->SetMenuItem18Enabled(mPlayerIndex, FALSE);
    DeleteMenuCompeTimer(gMenuMgr);
    if (mMap->mIsCompe == 0) {
        i = IsOnRecallLadder(GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]));
        for (k = 0; party = &gGameData->mParties[mPlayerIndex], k < party->mMemberCount; k++) {
            if (GetMemberCharacter(party, k) == NULL) {
                gMapMgr->SpawnMapPartyCharacter(mPlayerIndex, k, mMap);
                if (i != 0) {
                    RecallMember(&GetPartyOfPlayer(mPlayerIndex)->mMembers[k]);
                }
            }
        }
    }
    j = 0;
    for (k = 0; k < mUsedPokemonCount; k++) {
        if (mUsedPokemon[k].mMemberIndex != -1) {
            Character *usedCharacter =
                GetMemberCharacter(&gGameData->mParties[mPlayerIndex], mUsedPokemon[k].mMemberIndex);
            if (usedCharacter != NULL) {
                usedCharacters[j++] = usedCharacter;
            }
        }
    }

    for (k = 0; k < j; k++) {
        Character *usedCharacter = usedCharacters[k];
        RemoveMemberCharacter(&gGameData->mParties[mPlayerIndex], usedCharacter);
        delete usedCharacter;
    }

    for (k = 0; k < doomedCount; k++) {
        CharacterHandle *slot = &doomed[k];
        if (IsCharacterHandleValid(slot) != NULL) {
            Character *doomedCharacter;
            doomedCharacter = slot->GetCharacter();
            delete doomedCharacter;
        }
    }

    map = mMap;
    map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
    map->mFgmFadeTimer = 30;
}

static inline void CopyOffsetVec(Vec3 *vec, const Vec3 *src) {
    Vec3 copy;
    copy.x = src->x;
    copy.y = src->y;
    copy.z = src->z;
    CopyVec(vec, &copy);
}

// Creates the capture map with the partners and the wild Pokemon.
Map *FieldPlayer::CreateCaptureMap() {
    Vec3 *k = &mCaptureOwner.mPosition;
    SetMenuStatus(&gGameData->mParties[mPlayerIndex]);
    MapCreateParams mapParams = MakeCaptureMapParams(mPlayerIndex, mMapSnatch, k);
    mapParams.mUsesSmallEffectStore = IsCompeRunning();
    mapParams.mTime = mCaptureOwner.mTimeLimit;
    mapParams.mClearMessageId = mCaptureOwner.mClearMessageId;
    if (mCaptureOwner.mCaptureMapId != 0) {
        mapParams.mMapId = mCaptureOwner.mCaptureMapId;
    }
    if (mCaptureOwner.mIcon18Forbidden != 0) {
        mapParams.mIcon18Allowed = 0;
    }
    if (mCaptureOwner.mSkipsJoinParty != 0) {
        mapParams.mAddsTargetsToLineup = 0;
    }
    if (mCaptureOwner.mExperienceDisabled != 0) {
        mapParams.mExperienceEnabled = 0;
    }
    SetStat(gPlayStats, 0x11200001, mCaptureOwner.mPokemonCount);
    mapParams.mSecondSpawnCount = 0;
    if (mCaptureOwner.mNoPartners == 0) {
        Party *party = &gGameData->mParties[mPlayerIndex];
        s32 memberCount = party->mMemberCount;
        for (s32 i = 0; i < memberCount; i++) {
            Player *memberCharacter = GetMemberCharacter(party, i);
            if (memberCharacter != NULL && memberCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                if (IsPartnerMember(&gGameData->mParties[mPlayerIndex], i) != FALSE) {
                    mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mSpecies = memberCharacter->GetSpeciesId();
                    mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mIsPartner = 1;
                    mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mMemberIndex = i;
                    mapParams.mSecondSpawnCount++;
                } else if (memberCharacter->GetLineType() != LINE_TYPE_NORMAL && memberCharacter->GetLineType() != 17 &&
                           memberCharacter->GetLineType() != 18 && IsAllowedCharacter(memberCharacter) != FALSE) {
                    mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mSpecies = memberCharacter->GetSpeciesId();
                    mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mIsPartner = 0;
                    mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mMemberIndex = i;
                    mapParams.mSecondSpawnCount++;
                }
            }
        }
    }
    if (mCaptureOwner.mPokemonCount == 0) {
        mapParams.mSpawnCount = 1;
        mapParams.mSpawns[0].mSpecies = gGameData->mTuningValues.mDefaultSpecies;
        mapParams.mSpawns[0].mPokemonFlags = 0;
        mapParams.mSpawns[0].mPosX = 0;
        mapParams.mSpawns[0].mPosY = 0;
        mapParams.mSpawns[0].mPosZ = 0;
        mapParams.mSpawns[0].mHeading = RADIANS_HALF_TURN;
        mapParams.mSpawns[0].mScore = 0;
        mapParams.mSpawns[0].mStaysCounted = 0;
    } else {
        s32 unplacedCount = 0;
        mapParams.mSpawnCount = mCaptureOwner.mPokemonCount;
        for (s32 i = 0; i < mapParams.mSpawnCount; i++) {
            FieldPlayer *shiftedThis = (FieldPlayer *) ((u8 *) this + i * sizeof(CaptureRequestEntry));
            Pokemon *character = IsCharacterHandleValid(&mCaptureOwner.mPokemon.mEntries[i].mHandle) != FALSE
                                     ? (Pokemon *) shiftedThis->mCaptureOwner.mPokemon.mEntries[0].mHandle.mCharacter
                                     : NULL;
            Vec3 offset;
            offset.x = offset.y = offset.z = 0;
            if (character != NULL) {
                mapParams.mSpawns[i].mSpecies = character->GetSpeciesId();
                mapParams.mSpawns[i].mPokemonFlags = character->mPokemonFlags;
                character->IsHidden();
                CopyOffsetVec(&offset, character->GetPosition());
                SubtractVec(&offset, k);
            } else {
                mapParams.mSpawns[i].mSpecies = shiftedThis->mCaptureOwner.mPokemon.mEntries[0].mSpecies;
                mapParams.mSpawns[i].mPokemonFlags = 0;
                if (unplacedCount == 0) {
                    offset.x = offset.y = offset.z = 0;
                } else {
                    offset.x = RandomSigned(&gMapMgr->mRandom, 96) << 9;
                    offset.y = 0;
                    offset.z = RandomSigned(&gMapMgr->mRandom, 64) << 9;
                }
                unplacedCount++;
            }
            mapParams.mSpawns[i].mPosX = offset.x;
            mapParams.mSpawns[i].mPosY = offset.y;
            mapParams.mSpawns[i].mPosZ = offset.z;
            mapParams.mSpawns[i].mHeading = mCaptureOwner.mPokemon.mEntries[i].mHeading;
            mapParams.mSpawns[i].mScore = 0;
            mapParams.mSpawns[i].mStaysCounted = mCaptureOwner.mPokemon.mEntries[i].mNotRemovable;
        }
    }
    return LoadCaptureMap(gMapMgr, &mapParams);
}

BOOL FieldPlayer::RequestMemberAsk(u32 memberIndex, BOOL enabled) {
    if (enabled != 0) {
        Player *character = GetMemberCharacter(&gGameData->mParties[mPlayerIndex], memberIndex);
        if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
            s32 actionKind = character->GetWazaKind();
            if (actionKind > 32 && actionKind < 36 && mState == FIELD_PLAYER_STATE_IDLE && IsHelpRunning() == FALSE &&
                GetPlayerCharacter(&gGameData->mParties[mPlayerIndex])->mRideKind == PLAYER_RIDE_KIND_NONE) {
                mMemberAskRequested = 1;
                mAskedMemberIndex = memberIndex;
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL FieldPlayer::StartSoloAction(u32 memberIndex) {
    Player *character = GetMemberCharacter(&gGameData->mParties[mPlayerIndex], memberIndex);
    if (character != NULL && character->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
        s32 canAct;
        s32 actionKind = character->GetWazaKind();
        if (actionKind == FIELD_ACTION_WHITE_CIRCLE) {
            canAct = 1;
        } else if (actionKind == 24) {
            canAct = 0;
        } else if (actionKind == FIELD_ACTION_CARRY) {
            canAct = 1;
        } else if (actionKind == FIELD_ACTION_HEAL) {
            canAct = 1;
        } else if (actionKind == 48) {
            canAct = 1;
        } else if (actionKind == 49) {
            canAct = 1;
        } else if (actionKind == 7) {
            canAct = 1;
        } else if (actionKind > 16 && actionKind < 21) {
            canAct = 1;
        } else {
            canAct = 0;
        }
        if (canAct != 0 && mState == FIELD_PLAYER_STATE_IDLE && IsHelpRunning() == FALSE) {
            SetCharacterHandle(&mSoloMember, character);
            return TRUE;
        }
    }
    return FALSE;
}

static inline Map *FindLoadedMap(MapMgr *mapMgr, s32 mapId) {
    s32 i;
    for (i = 0; i < 4; i++) {
        Map *map = mapMgr->mMaps[i];
        if (map != NULL && mapId == map->mMapId) {
            return map;
        }
    }
    return NULL;
}

static inline void StoreMapChange(FieldPlayer *fieldPlayer, s32 mapId, const char *recordName, const Vec3 &pos,
                                  u8 mapExitKind, u8 exitKind, BgAnimCommand *bgAnim, u8 fgmSequenceId) {
    fieldPlayer->mNextMapId = mapId;
    strcpy(fieldPlayer->mNextRecordName, recordName);
    fieldPlayer->mMapExitKind = mapExitKind;
    fieldPlayer->mExitFgmSequenceId = fgmSequenceId;
    fieldPlayer->mExitKind = exitKind;
    fieldPlayer->mExitBgAnim = bgAnim;
    fieldPlayer->mNextArrivalKind = 0;
    SetCharacterHandle(&fieldPlayer->mCarriedCharacter, NULL);
    fieldPlayer->mExitPos.x = pos.x;
    fieldPlayer->mExitPos.y = pos.y;
    fieldPlayer->mExitPos.z = pos.z;
    fieldPlayer->mFadesOnExit = 1;
}

BOOL FieldPlayer::RequestMapChangeByEntry(s32 mapId, s32 recordIndex) {
    if (mNextMapId == 0) {
        u8 waitsScript;
        u32 scriptId;
        if (FindMapExitScript(gMissionData, mapId, recordIndex, &scriptId, &waitsScript)) {
            if (scriptId != 0) {
                if (waitsScript != 0) {
                    gModeMgr->StartScriptThread(mPlayerIndex, scriptId, 0);
                    ExecNewScriptThreads(gScriptMgr);
                } else {
                    gModeMgr->QueueScript(mPlayerIndex, scriptId, NULL, 0);
                }
            }
            if (waitsScript == 0) {
                return FALSE;
            }
        }
        Map *map = FindLoadedMap(gMapMgr, mapId);
        if (map != NULL) {
            MapCollEntry *record = map->GetMapCollEntry(recordIndex);
            StoreMapChange(this, record->mTargetMapId, record->mTargetRecordName,
                           GetMapCollEntryCenter(map, recordIndex), record->mKind, record->mVariant, record->mBgAnim,
                           record->mFgmSequenceId);
        }
    }
    return TRUE;
}

BOOL FieldPlayer::RequestMapChangeByName(s32 mapId, const char *recordName, s32 exitKind) {
    if (mNextMapId == 0) {
        u8 waitsScript;
        u32 scriptId;
        EnumInt currentMapId = (EnumInt) mMapSnatch->mMapId;
        if (FindMapExitScript(gMissionData, currentMapId, 0, &scriptId, &waitsScript)) {
            if (scriptId != 0) {
                if (waitsScript != 0) {
                    gModeMgr->StartScriptThread(mPlayerIndex, scriptId, 0);
                    ExecNewScriptThreads(gScriptMgr);
                } else {
                    gModeMgr->QueueScript(mPlayerIndex, scriptId, NULL, 0);
                }
            }
            if (waitsScript == 0) {
                return FALSE;
            }
        }
        mNextMapId = mapId;
        strcpy(mNextRecordName, recordName);
        mMapExitKind = 0;
        mExitFgmSequenceId = 0;
        mExitKind = exitKind;
        mExitBgAnim = NULL;
        mNextArrivalKind = 0;
        SetCharacterHandle(&mCarriedCharacter, NULL);
        mExitPos.x = 0;
        mExitPos.y = 0;
        mExitPos.z = 0;
        mFadesOnExit = 1;
    }
    return TRUE;
}

// Asks for a change of map that takes a character along, after letting any exit script have its say.
BOOL FieldPlayer::RequestMapChangeWithCharacter(s32 mapId, Character *character, bool fades, u8 setsFlag) {
    if (mNextMapId == 0) {
        // Three species have a destination of their own when none is given.
        if (mapId == 0) {
            if (character->GetSpeciesId() == SPECIES_ONIDRILL) {
                mapId = MAP_CITY_A;
            } else if (character->GetSpeciesId() == SPECIES_PERIPPER) {
                mapId = MAP_SOUTH_A;
            } else if (character->GetSpeciesId() == SPECIES_FRYGON) {
                mapId = MAP_NORTH_A;
            }
        }
        u8 waitsScript;
        u32 scriptId;
        EnumInt currentMapId = (EnumInt) mMapSnatch->mMapId;
        if (FindMapExitScript(gMissionData, currentMapId, 0, &scriptId, &waitsScript)) {
            if (scriptId != 0) {
                if (waitsScript != 0) {
                    gModeMgr->StartScriptThread(mPlayerIndex, scriptId, 0);
                    ExecNewScriptThreads(gScriptMgr);
                } else {
                    gModeMgr->QueueScript(mPlayerIndex, scriptId, NULL, 0);
                }
            }
            if (waitsScript == 0) {
                return FALSE;
            }
        }
        if (setsFlag != 0) {
            SetMapDim(mMapSnatch, TRUE, 0);
            SetOtherCharactersHidden(TRUE, NULL, character, 0, FALSE);
        }
        mNextMapId = mapId;
        ClearNextRecordName();
        mMapExitKind = 0;
        mExitFgmSequenceId = 0;
        mExitKind = 0;
        mExitBgAnim = NULL;
        mNextArrivalKind = 0;
        SetCharacterHandle(&mCarriedCharacter, character);
        mCarryAwayRequested = fades;
        mFadesOnExit = fades;
    }
    return TRUE;
}

BOOL FieldPlayer::RequestIndexedMapChange(s32 mapIndex, s32 recordIndex, bool usesRecord) {
    if (mNextMapId == 0) {
        mNextMapIndex = mapIndex;
        mNextRecordIndex = recordIndex;
        mUsesArrivalRecord = usesRecord;
        mRunsEntryScript = 1;
        mArrivalKind = 0;
        mFadesOnExit = 0;
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::RequestMapChangeWithArrival(s32 mapId, const char *recordName, s32 arrivalKind) {
    if (mNextMapId == 0) {
        mNextMapId = mapId;
        strcpy(mNextRecordName, recordName);
        mMapExitKind = 0;
        mExitFgmSequenceId = 0;
        mExitKind = 0;
        mExitBgAnim = NULL;
        mNextArrivalKind = arrivalKind;
        SetCharacterHandle(&mCarriedCharacter, NULL);
        mExitPos.x = 0;
        mExitPos.y = 0;
        mExitPos.z = 0;
        mFadesOnExit = 1;
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::RequestIndexedMapChangeNoScript(s32 mapIndex, s32 recordIndex) {
    if (mNextMapId == 0) {
        mNextMapIndex = mapIndex;
        mNextRecordIndex = recordIndex;
        mUsesArrivalRecord = 0;
        mRunsEntryScript = 0;
        mArrivalKind = 0;
        mFadesOnExit = 0;
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::RequestCompe(s32 scriptId) {
    if (mNextMapId == 0) {
        mCompeStartRequested = 1;
        mCompeScriptId = scriptId;
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::CancelCompe() {
    DeleteMenuCompeTimer(mModeField->mMenuMgr);
    mCompeResult.mCompeCancelled = 1;
    mCompeStartRequested = 0;
    mCompeScriptId = 0;
    GameData *gameData = gGameData;
    PlayerRecord *record = &gameData->mPlayerRecords[gameData->mPlayerRecordIndices[mPlayerIndex]];
    SetHp(record, record->mHpMax);
    return TRUE;
}

BOOL FieldPlayer::IsCompeRunning() {
    MapSnatch *map = mMapSnatch;
    if (map != NULL) {
        if (map->mIsCompe != 0 && mCompeScriptId != 0) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL FieldPlayer::StartTalk(s32 messageId, Character *character) {
    if (mTalkMessageId == 0) {
        mTalkMessageId = messageId;
        SetCharacterHandle(&mTalkCharacter, character);
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::AddMessagePair(Pokemon *firstCharacter, Pokemon *secondCharacter) {
    mMessagePairs[mMessagePairCount].mFirstNameId = firstCharacter->GetNameNo();
    mMessagePairs[mMessagePairCount].mSecondNameId = secondCharacter->GetNameNo();
    mMessagePairCount++;
    return TRUE;
}

BOOL FieldPlayer::SetHelpMessage(s32 messageId, Character *firstCharacter, Character *secondCharacter,
                                 Character *thirdCharacter) {
    mHelpMessageId = messageId;
    mHelpMessageArg3 = firstCharacter != NULL ? firstCharacter->GetNameNo() : 0;
    mHelpMessageArg4 = secondCharacter != NULL ? secondCharacter->GetNameNo() : 0;
    mHelpMessageArg2 = thirdCharacter != NULL ? thirdCharacter->GetNameNo() : 0;
    return TRUE;
}

BOOL FieldPlayer::SetHelpDoneScript(s32 scriptId) {
    mHelpDoneScriptId = scriptId;
    return TRUE;
}

BOOL FieldPlayer::RequestMenuOpen(BOOL open) {
    if (open != 0) {
        if (HasQueuedScript() != FALSE) {
            return FALSE;
        }
        if (mMenuBlocked != 0) {
            return FALSE;
        }
        if (mModeField->mFreezeFlags != 0) {
            return FALSE;
        }
        if (mState == FIELD_PLAYER_STATE_IDLE) {
            mMenuOpenRequested = 1;
            return TRUE;
        }
        return FALSE;
    }
    mMenuOpenRequested = 0;
    return TRUE;
}

void FieldPlayer::SetMenuBlocked(bool blocked) {
    mMenuBlocked = blocked;
}

BOOL FieldPlayer::StopMenuTint() {
    if (mMenuOpenRequested != 0) {
        StartMapExtraTint(mMapSnatch, 0x7fff, 10);
        MapSnatch *map = mMapSnatch;
        map->mFgmFadeState = MAP_FGM_FADE_STATE_IN;
        map->mFgmFadeTimer = 10;
    }
    return TRUE;
}

BOOL FieldPlayer::RequestReload() {
    mReloadRequested = 1;
    return TRUE;
}

void FieldPlayer::RequestTelop(s32 telopCode) {
    mTelopRequested = 1;
    mTelopCode = telopCode;
}

BOOL FieldPlayer::IsTelopDone() {
    if (mTelopRequested == 0 && mTelopStep == FIELD_TELOP_IDLE) {
        return TRUE;
    }
    return FALSE;
}

void FieldPlayer::RequestMissionClearTelop(BOOL requested) {
    if (requested != 0) {
        mMissionClearTelopRequested = 1;
        mUnk_61e = 0;
    }
    NopMissionClearTelop();
}

void FieldPlayer::NopMissionClearTelop() {}

BOOL FieldPlayer::SetEnabledFlag1(BOOL enabled) {
    if (enabled != 0) {
        mDisabledFlags &= ~1;
    } else {
        mDisabledFlags |= 1;
    }
    return mDisabledFlags == 0;
}

BOOL FieldPlayer::SetEnabledFlag32(BOOL enabled) {
    if (enabled != 0) {
        mDisabledFlags &= ~32;
    } else {
        mDisabledFlags |= 32;
    }
    return mDisabledFlags == 0;
}

BOOL FieldPlayer::SetEnabledFlag2(BOOL enabled) {
    if (enabled != 0) {
        mDisabledFlags &= ~2;
    } else {
        mDisabledFlags |= 2;
    }
    return mDisabledFlags == 0;
}

BOOL FieldPlayer::SetEnabledFlag4(BOOL enabled) {
    if (enabled != 0) {
        mDisabledFlags &= ~4;
    } else {
        mDisabledFlags |= 4;
    }
    return mDisabledFlags == 0;
}

BOOL FieldPlayer::SetEnabledFlag8(BOOL enabled) {
    if (enabled != 0) {
        mDisabledFlags &= ~8;
    } else {
        mDisabledFlags |= 8;
    }
    return mDisabledFlags == 0;
}

BOOL FieldPlayer::SetEnabledFlag16(BOOL enabled) {
    if (enabled != 0) {
        mDisabledFlags &= ~16;
    } else {
        mDisabledFlags |= 16;
    }
    return mDisabledFlags == 0;
}

Vec3 RoundDownVec(Vec3 *pos) {
    Vec3 result;
    result.x = pos->x & 0xfffffe00;
    result.y = pos->y & 0xfffffe00;
    result.z = pos->z & 0xfffffe00;
    return result;
}

static inline void CopyMapBounds(Vec3 *dest, Vec3 src) {
    dest->x = src.x;
    dest->y = src.y;
    dest->z = src.z;
}

static inline void SetPartySecondPosition(Party *party, const Vec3 &pos) {
    party->mCameraGoal.x = pos.x;
    party->mCameraGoal.y = pos.y;
    party->mCameraGoal.z = pos.z;
}

// On arrival, spawns the Pokemon being carried along and lets it bring the leader in from the air.
BOOL FieldPlayer::SpawnCarriedPokemon(MapRecord *recordIndex, MapSnatch *mapSnatch) {
    if (mCarriedPokemonId != NULL) {
        Player *leader = GetMemberCharacter(&gGameData->mParties[mPlayerIndex], 0);
        if (leader == NULL) {
            leader = GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]);
        }
        Vec3 recordPos;
        recordPos = GetMapRecordPosition(mapSnatch, recordIndex);
        Vec3 spawnPos;
        spawnPos.x = recordPos.x;
        spawnPos.y = recordPos.y;
        spawnPos.z = recordPos.z;
        SetPartySecondPosition(&gGameData->mParties[mPlayerIndex], RoundDownVec(&spawnPos));
        Vec3 startPos = spawnPos;
        startPos.x -= 0x14000;
        startPos.y += 0x10000;
        Vec3 mapMin;
        CopyMapBounds(&mapMin, mapSnatch->mOrigin);
        Vec3 mapMax;
        CopyMapBounds(&mapMax, mapSnatch->mSize);
        AddToVec(&mapMax, mapMin);
        if (startPos.x <= mapMin.x) {
            startPos.x = mapMin.x + 0x200;
        }
        if (startPos.z <= mapMin.z) {
            startPos.z = mapMin.z + 0x200;
        }
        if (startPos.x >= mapMax.x) {
            startPos.x = mapMax.x - 0x200;
        }
        if (startPos.z >= mapMax.z) {
            startPos.z = mapMax.z - 0x200;
        }
        PokemonSpawnParams pokemonParams;
        pokemonParams.mSpecies = mCarriedPokemonId;
        pokemonParams.mKind = POKEMON_KIND_FIELD;
        pokemonParams.mPokemonFlags = 0;
        pokemonParams.mPosition.mVec.x = startPos.x;
        pokemonParams.mPosition.mVec.y = startPos.y;
        pokemonParams.mPosition.mVec.z = startPos.z;
        pokemonParams.mHeading = RADIANS_HALF_TURN;
        pokemonParams.mSpawnMapId = 0;
        pokemonParams.mSpawnId = ~0;
        pokemonParams.mPartyIndex = 1;
        pokemonParams.mSourcePokemon = NULL;
        pokemonParams.mUnk_2a = 0;
        Character *pokemon = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&pokemonParams, mMap);
        pokemon->mCharacterFlags |= 0x80000;
        pokemon->mCharacterFlags |= CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
        pokemon->mCharacterFlags |= CHARACTER_FLAG_ALWAYS_UPDATE;
        pokemon->SetDeliverState(leader, &spawnPos);
        leader->HoldInCatchState();
        leader->SetPosition(&startPos);
        RecallFollowers(&gGameData->mParties[mPlayerIndex], FALSE);
        mFollowersRecalled = 1;
        return TRUE;
    }
    return FALSE;
}

// Reads the kind of each Pokemon outside the party and does nothing with it.
void MapSnatch::NopTintEffectPokemon() {
    Pokemon *character = GetPokemonList()->mFirst;
    while (character != NULL) {
        if (character->GetMemberIndex() == 255) {
            character->GetPosition();
        }
        character = character->mNext;
    }
}

void MapSnatch::NopWaveEffectPokemon() {
    Pokemon *character = GetPokemonList()->mFirst;
    while (character != NULL) {
        if (character->GetMemberIndex() == 255) {
            character->GetPosition();
        }
        character = character->mNext;
    }
}

static inline ScreenPoint GetScreenPointOfPos(Vec3 *pos, MapSnatch *mapSnatch) {
    ScreenPoint screenPos;
    EnumInt y = (EnumInt) (((pos->z - mapSnatch->mLookAtInMap.z - mapSnatch->mOrigin.z) >> 9) -
                           ((pos->y - mapSnatch->mLookAtInMap.y - mapSnatch->mOrigin.y) >> 9));
    screenPos.mX = ((pos->x - mapSnatch->mLookAtInMap.x - mapSnatch->mOrigin.x) >> 9) + 128;
    screenPos.mY = y + 96;
    return screenPos;
}

// Runs the field action of the member used alone; returns 0 once it is over.
BOOL FieldPlayer::UpdateSoloAction() {
    s32 actionCode = GetCharacterWazaKind(&mSoloMember);
    GetCharacterLineType(&mSoloMember);
    if (actionCode == 17) {
        if (mStep == 0) {
            StartMapExtraTint(mMapSnatch, 0x7c1f, 30);
        } else if (mStep == 60) {
            mMapSnatch->NopTintEffectPokemon();
        } else if (mStep == 90) {
            SetMapDim(mMapSnatch, TRUE, 0);
        } else if (mStep > 120) {
            return FALSE;
        }
        mStep++;
    } else if (actionCode == FIELD_ACTION_LINE_WAVE) {
        if (mStep == 0) {
            StartLineScrollWave(gLineScrollMgr, 8, 32, 2, 2, 120, 127);
        } else if (mStep == 60) {
            mMapSnatch->NopWaveEffectPokemon();
        } else if (mStep == 120) {
            StopLineScrollWaves(gLineScrollMgr, 255);
        } else if (mStep > 120) {
            return FALSE;
        }
        mStep++;
    } else if (actionCode == 48) {
        return FALSE;
    } else if (actionCode == FIELD_ACTION_CARRY) {
        return FALSE;
    } else if (actionCode == FIELD_ACTION_WHITE_CIRCLE) {
        MapWeatherSet *weather = &mMapSnatch->mWeather;
        if (mStep == 0) {
            Vec3 *characterPos = GetCharacterHandlePosition(&mSoloMember);
            MapSnatch *map = mMapSnatch;
            ScreenPoint screenPos = GetScreenPointOfPos(characterPos, map);
            StartMapWeatherWCircleAt(weather, &screenPos);
            mStep++;
        } else if (mStep == 1 && IsMapWeatherWCircleWhite(&weather->mWCircle)) {
            PlayWazaSound(gWazaSound, SOUND_WAZA_ID(SE_WAZA_FLASH));
            SetMapDarkTint(mMapSnatch, FALSE, 0, 0xffff);
            s32 mapId = mMapSnatch->mMapId;
            if (mapId == MAP_CAVE_G) {
                SetVariable(gMissionState, 0x100006, 0);
            } else if (mapId == MAP_CAVE2_F) {
                SetVariable(gMissionState, 0x100007, 0);
            } else if (mapId == MAP_ENEMYBASE_F) {
                SetVariable(gMissionState, 0x100009, 0);
            } else if (mapId == MAP_CITY_O2) {
                SetVariable(gMissionState, 0x100069, 0);
            }
            mStep = 2;
        } else if (mStep == 2) {
            if (weather->mWCircle.mRunning == 0) {
                return FALSE;
            }
        }
    } else if (actionCode == FIELD_ACTION_HEAL) {
        if (mStep == 60) {
            Vec3 playerPos = *GetPlayerCharacter(&gGameData->mParties[mPlayerIndex])->GetPosition();
            EffectHandle effect;
            SetEffectHandle(&effect,
                            SpawnEffect(&mMapSnatch->mEffectMgr, 0x10c, NULL, &playerPos, NULL, NULL, 0xffff, 0, 0, 6));
        } else if (mStep == 90) {
            GameData *gameData = gGameData;
            PlayerRecord *record = &gameData->mPlayerRecords[gameData->mPlayerRecordIndices[mPlayerIndex]];
            u16 maxHp = record->mHpMax;
            SetHp(record, maxHp);
            SetMenuHpGaugeHp(mModeField->mMenuMgr, maxHp);
        } else if (mStep > 120) {
            return FALSE;
        }
        mStep++;
    } else if (actionCode == 7) {
        if (mStep == 0) {
            if (HasCharacterFinishedApproachAction(&mSoloMember)) {
                mStep = 1;
            }
        } else {
            GameData *gameData = gGameData;
            SetHp(&gameData->mPlayerRecords[gameData->mPlayerRecordIndices[mPlayerIndex]], gMenuMgr->mHp);
            return FALSE;
        }
    } else if (actionCode == 49) {
        s32 value = GetCharacterWazaLevel(&mSoloMember);
        if (value == 0) {
            value = 1;
        }
        if (mMapSnatch->mSpecial != NULL) {
            mMapSnatch->mSpecial->SpeedUpScroll(value);
        }
        return FALSE;
    }
    return TRUE;
}

// Sends a character toward another, stopping short of it or at a wall.
void FieldPlayer::MoveCharacterNear(Character *character, Character *anchor) {
    Vec3 destination;
    Vec3 offset;
    Vec3 sweepStart;
    Vec3 sweepEnd;
    Vec3 anchorPos;
    Vec3 anchorPos2;
    Vec3 startPos;
    MapColl probe;
    s32 stepCount;
    s32 i;
    offset = *character->GetPosition();
    anchorPos = *anchor->GetPosition();
    SubtractFromVec(&offset, anchorPos);
    if (GetVecLengthXZ(&offset) < 0x4000) {
        destination = *character->GetPosition();
    } else {
        ResizeVec(&offset, 0x4000);
        anchorPos2 = *anchor->GetPosition();
        AddToVec(&offset, anchorPos2);
        destination = offset;
        startPos = *character->GetPosition();
        SubtractFromVec(&offset, startPos);
        stepCount = GetVecLengthXZ(&offset) / 0x2000 + 1;
        DivideVec(&offset, stepCount << 12);
        sweepStart = *character->GetPosition();
        sweepEnd = sweepStart;
        AddToVec(&sweepEnd, offset);
        probe = *character;
        if (SetProbeMap(probe, character->mAccessMap) != FALSE) {
            for (i = 0; i < stepCount; i++) {
                if (SweepProbeAgainstWalls(probe, &sweepStart, &sweepEnd) != FALSE) {
                    Vec3 hitPos = probe.mHitPos;
                    destination = hitPos;
                    break;
                } else {
                    CopyVec(&sweepStart, &sweepEnd);
                    AddToVec(&sweepEnd, offset);
                }
            }
            NopMapCollProbe(probe);
        }
    }
    SetRunControl(gCharacterMgr, character, &destination);
}

void FieldPlayer::MoveCharacterTo(Character *character, Character *anchor) {
    CharacterMgr *characterMgr;
    character->mDisabled = 1;
    characterMgr = gCharacterMgr;
    SetRunControl(characterMgr, character, anchor->GetPosition());
}

// Position of the map record closest below the given one.
Vec3 Map::FindRecordPosBelow(Vec3 *pos) {
    Vec3 result = *pos;
    s32 nearest;
    s32 recordCount;
    s32 i;
    s32 distanceX;
    s32 distanceZ;
    result.z -= 0x10000;
    nearest = 0x7fffffff;
    if (mCollHeader != NULL) {
        recordCount = mCollHeader->mRecordCount;
    } else {
        recordCount = 0;
    }
    for (i = 1; i < recordCount; i++) {
        MapRecord *mapRecord = this->GetMapRecord(i);
        if (mapRecord->mIsJumpEndPoint != 0) {
            Vec3 recordPos = GetMapRecordPosition(this, mapRecord);
            distanceX = recordPos.x - pos->x;
            if (distanceX < 0) {
                distanceX = -distanceX;
            }
            if (distanceX < 0x4000) {
                distanceZ = pos->z;
                distanceZ -= recordPos.z;
                if (distanceZ > 0 && nearest > distanceZ) {
                    result = recordPos;
                    nearest = distanceZ;
                }
            }
        }
    }
    return result;
}

Vec3 Pokemon::InitPokemonYakumonoAbility(Yakumono *yakumono) {
    EnterOutOfPlayState();
    Vec3 pos = InitYakumonoAbility(yakumono, this);
    return pos;
}

void StartFieldYakumonoAbility(Yakumono *yakumono, Character *character) {
    StartYakumonoAbility(yakumono, character);
}

BOOL IsFieldYakumonoAbilityDone(Yakumono *yakumono) {
    return IsYakumonoAbilityDone(yakumono);
}

void FinishFieldYakumonoAbility(Yakumono *yakumono, Character *character) {
    FinishYakumonoAbility(yakumono, character);
}

void Pokemon::ReleasePokemonYakumonoAbility(Yakumono *yakumono) {
    LeaveOutOfPlayState();
    ReleaseYakumonoAbility(yakumono);
}

// Free position next to a given one, on the side facing another.
Vec3 FindFreePosBeside(Map *map, Vec3 *from, Vec3 *center) {
    MapColl probe(0x800);
    Vec3 offset;
    Vec3 result;
    Vec3 fromPos;
    Vec3 posPlusX;
    Vec3 posMinusX;
    Vec3 posPlusZ;
    Vec3 posMinusZ;
    Vec3 posPlusZ2;
    Vec3 posMinusZ2;
    Vec3 posPlusX2;
    Vec3 posMinusX2;
    Vec3 centerPos;
    s32 absX;
    s32 absZ;
    offset.x = center->x;
    offset.y = center->y;
    offset.z = center->z;
    fromPos.x = from->x;
    fromPos.y = from->y;
    fromPos.z = from->z;
    SubtractFromVec(&offset, fromPos);
    offset.y = 0;
    if (GetVecLengthXZ(&offset) > 0) {
        NormalizeVec(&offset);
    }
    result.z = 0;
    result.y = 0;
    result.x = 0;
    SetProbeMap(probe, map);
    absZ = offset.z < 0 ? -offset.z : offset.z;
    absX = offset.x < 0 ? -offset.x : offset.x;
    do {
        if (absX > absZ) {
            if (offset.x > 0) {
                posPlusX = *center;
                CopyVec(&result, &posPlusX);
                result.x += 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            } else {
                posMinusX = *center;
                CopyVec(&result, &posMinusX);
                result.x -= 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            }
            if (offset.z > 0) {
                posPlusZ = *center;
                CopyVec(&result, &posPlusZ);
                result.z += 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            } else {
                posMinusZ = *center;
                CopyVec(&result, &posMinusZ);
                result.z -= 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            }
        } else {
            if (offset.z > 0) {
                posPlusZ2 = *center;
                CopyVec(&result, &posPlusZ2);
                result.z += 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            } else {
                posMinusZ2 = *center;
                CopyVec(&result, &posMinusZ2);
                result.z -= 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            }
            if (offset.x > 0) {
                posPlusX2 = *center;
                CopyVec(&result, &posPlusX2);
                result.x += 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            } else {
                posMinusX2 = *center;
                CopyVec(&result, &posMinusX2);
                result.x -= 0x2000;
                if (IsProbeAreaFree(probe, &result) != FALSE) {
                    break;
                }
            }
        }
        centerPos = *center;
        CopyVec(&result, &centerPos);
    } while (0);
    NopMapCollProbe(probe);
    return result;
}

BOOL FieldPlayer::IsHelpRunning() {
    if (mHelpState != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::IsNotHelping() {
    if (mHelpState == FIELD_HELP_IDLE) {
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::CanAddHelper() {
    return FALSE;
}

// Runs the help action of the helpers gathered on an object.
void FieldPlayer::UpdateHelpers() {
    Character *noCharacter;
    Character *x;
    Player *character;
    s32 i;
    s32 helperCount;
    s32 allDone;
    s32 choice;
    s32 memberCount;
    if (mHelpState == FIELD_HELP_IDLE && AreHelpersReady() != FALSE) {
        if (IsAutoMode() != FALSE) {
            mModeField->SetFreezeFlag1(TRUE);
        } else {
            mHelpFrames = 10;
        }
        mModeField->SetHpGaugeHideRequested(TRUE);
        if (mMap->mSpecial != NULL) {
            mMap->mSpecial->SetSunlightPaused(TRUE);
        }
        if (mMap->mSpecial != NULL) {
            mMap->mSpecial->SetPaused(TRUE);
        }
        character = GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]);
        if (character != NULL) {
            character->mHitDisabled = 1;
        }
        mHelpState = FIELD_HELP_PREPARE;
    }
    if (mHelpState == FIELD_HELP_PREPARE) {
        if (AreHelpersReady() == FALSE) {
            noCharacter = NULL;
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                SetCharacterHandle(&mHelpers[i].mCharacter, noCharacter);
            }
            CloseMessageWindow(3);
            mHelpState = FIELD_HELP_END;
        } else if (mModeField->IsMenuRequestDone() != FALSE) {
            if (IsAutoMode() != FALSE) {
                mHelpState = FIELD_HELP_ASK;
            } else if (mHelpFrames != 0) {
                mHelpFrames--;
                if (mHelpFrames == 0) {
                    MessageWindow *window;
                    window = ShowMessageWithArgs(3, 0x012e0043, GetCharacterNameNo(&mHelpers[0].mCharacter), 0, 0, 0);
                    window->mKeyWaitFgmNumber = 0;
                    window->mEndFgmNumber = 0;
                }
            } else if (IsMessageWindowBusy(3) == FALSE) {
                RequestMenuByKind(gMenuMgr, MENU_KIND_YES_NO, 0x80, 0x60, 0);
                mHelpState = FIELD_HELP_ASK;
            }
        }
    }
    if (mHelpState == FIELD_HELP_ASK) {
        if (IsAutoMode() != FALSE) {
            choice = 0;
        } else if (gMenuMgr->mMenu != NULL) {
            choice = gMenuMgr->mMenu->GetMenuChoice();
        } else {
            choice = -1;
        }
        if (AreHelpersReady() == FALSE) {
            CloseMessageWindow(3);
            if (gMenuMgr->mMenu != NULL) {
                gMenuMgr->mMenu->CloseMenuIconSet(15);
            }
            mHelpFrames = 0;
            mHelpState = FIELD_HELP_CANCELLED;
        } else if (choice == 0) {
            RequestAllStopFollowing();
            mHelpFrames = 0;
            mHelpState = FIELD_HELP_ACCEPTED;
        } else if (choice == 1) {
            RequestAllStopFollowing();
            mHelpFrames = 0;
            mHelpState = FIELD_HELP_CANCELLED;
        }
    }
    if (mHelpState == FIELD_HELP_ACCEPTED) {
        if (IsAutoMode() != FALSE || mHelpFrames++ > 60) {
            CloseMessageWindow(3);
            if (AreHelpersReady() == FALSE) {
                mHelpState = FIELD_HELP_END;
            } else {
                mHelpDoneRequested = 0;
                mActionYakumono = (Yakumono *) mActionObject.GetCharacter();
                if (GetHelpActionKind() == FIELD_ACTION_JUMP_TWO) {
                    Character *object;
                    Character *member;
                    object = mActionObject.GetCharacter();
                    member = mSelectedMember.GetCharacter();
                    MoveCharacterNear(member, object);
                    SetMapDim(mMap, TRUE, 0);
                    object = mActionObject.GetCharacter();
                    SetOtherCharactersHidden(TRUE, object, NULL, 0, FALSE);
                    member = mSelectedMember.GetCharacter();
                    TurnPlayerTo(mPlayerIndex, member);
                    mHelpSucceeded = 1;
                    mHelpState = FIELD_HELP_JUMP_TWO_APPROACH;
                } else if (GetHelpActionKind() == FIELD_ACTION_JUMP_ONE) {
                    Character *object;
                    Character *member;
                    object = mActionObject.GetCharacter();
                    member = mSelectedMember.GetCharacter();
                    MoveCharacterTo(member, object);
                    SetMapDim(mMap, TRUE, 0);
                    object = mActionObject.GetCharacter();
                    SetOtherCharactersHidden(TRUE, object, NULL, 0, FALSE);
                    member = mSelectedMember.GetCharacter();
                    TurnPlayerTo(mPlayerIndex, member);
                    mHelpSucceeded = 1;
                    mHelpState = FIELD_HELP_JUMP_ONE_APPROACH;
                } else {
                    ClearYakumonoTotals(mActionYakumono);
                    for (i = 0; i < FIELD_HELPER_MAX; i++) {
                        if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE) {
                            x = mActionObject.GetCharacter();
                            StartCharacterApproach(&mHelpers[i].mCharacter, x, i);
                        }
                    }
                    x = mActionObject.GetCharacter();
                    RemoveActionControl(gCharacterMgr, x);
                    SetMapDim(mMap, TRUE, 0);
                    x = mActionObject.GetCharacter();
                    SetOtherCharactersHidden(TRUE, x, NULL, GetHelpActionKind(), TRUE);
                    mHelpState = FIELD_HELP_ACTING;
                }
                mCameraMoved = 0;
            }
        }
    } else if (mHelpState == FIELD_HELP_CANCELLED) {
        if (mHelpFrames++ > 60) {
            CloseMessageWindow(3);
            noCharacter = NULL;
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                SetCharacterHandle(&mHelpers[i].mCharacter, noCharacter);
            }
            mModeField->SetHpGaugeHideRequested(FALSE);
            if (mMap->mSpecial != NULL) {
                mMap->mSpecial->SetSunlightPaused(FALSE);
            }
            if (mMap->mSpecial != NULL) {
                mMap->mSpecial->SetPaused(FALSE);
            }
            ClearSelections(0);
            mHelpFrames = 0;
            mHelpState = FIELD_HELP_COOLDOWN;
        }
    }
    if (mHelpState == FIELD_HELP_ACTING) {
        if (IsCharacterHandleValid(&mActionObject) == FALSE) {
            noCharacter = NULL;
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE) {
                    CancelCharacterApproach(&mHelpers[i].mCharacter);
                }
                SetCharacterHandle(&mHelpers[i].mCharacter, noCharacter);
            }
            mHelpSucceeded = 0;
            mHelpState = FIELD_HELP_END;
        } else if (mHelpDoneRequested != 0) {
            s32 i;
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE && mHelpers[i].mStartDelay > 0) {
                    CancelCharacterApproach(&mHelpers[i].mCharacter);
                    SetCharacterHandle(&mHelpers[i].mCharacter, NULL);
                }
            }
            mHelpSucceeded = 1;
            mHelpState = FIELD_HELP_WAIT_DONE;
        } else {
            s32 i;
            allDone = 1;
            helperCount = 0;
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE) {
                    helperCount++;
                    if (mHelpers[i].mStartDelay > 0) {
                        if (HasCharacterFinishedApproach(&mHelpers[i].mCharacter) != FALSE) {
                            if (--mHelpers[i].mStartDelay == 0) {
                                StartCharacterApproachAction(&mHelpers[i].mCharacter);
                                if (mCameraMoved == 0) {
                                    mCamera->LookAtPoint(GetCharacterHandlePosition(&mActionObject), 20);
                                    mCameraMoved = 1;
                                }
                            }
                        }
                        allDone = 0;
                    } else if (HasCharacterFinishedApproachAction(&mHelpers[i].mCharacter) != FALSE) {
                        x = mHelpers[i].mCharacter.GetCharacter();
                        SetWaitControl(gCharacterMgr, x);
                    } else {
                        allDone = 0;
                    }
                }
            }
            if (helperCount == 0) {
                mHelpSucceeded = 0;
                mHelpState = FIELD_HELP_END;
            } else if (allDone != 0) {
                mModeField->SetFreezeFlag1(FALSE);
                mModeField->SetFreezeFlag1(TRUE);
                if (IsCharacterHandleValid(&mSelectedMember) == FALSE) {
                    mHelpMessageId = 0;
                }
                if (mHelpMessageId != 0) {
                    ShowMessageWithArgs(5, mHelpMessageId, GetCharacterNameNo(&mSelectedMember), mHelpMessageArg2,
                                        mHelpMessageArg3, mHelpMessageArg4);
                }
                mHelpSucceeded = 0;
                mHelpState = FIELD_HELP_MESSAGE;
            }
        }
    }
    if (mHelpState == FIELD_HELP_WAIT_DONE) {
        if (IsCharacterHandleValid(&mActionObject) == FALSE ||
            HasCharacterFinishedApproachAction(&mActionObject) != FALSE) {
            mModeField->SetFreezeFlag1(FALSE);
            mModeField->SetFreezeFlag1(TRUE);
            if (IsCharacterHandleValid(&mSelectedMember) == FALSE) {
                mHelpMessageId = 0;
            }
            if (mModeField->mMessagesDisabled != 0) {
                mHelpMessageId = 0;
            }
            if (mHelpMessageId != 0) {
                ShowMessageWithArgs(5, mHelpMessageId, GetCharacterNameNo(&mSelectedMember), mHelpMessageArg2,
                                    mHelpMessageArg3, mHelpMessageArg4);
            }
            AddStat(gPlayStats, 0x11000012, 1);
            mHelpSucceeded = 1;
            mHelpState = FIELD_HELP_MESSAGE;
        }
    }
    if (mHelpState == FIELD_HELP_MESSAGE) {
        if (mHelpMessageId == 0 || IsMessageWindowBusy(5) == FALSE) {
            SetMapDim(mMap, FALSE, 0);
            SetOtherCharactersHidden(FALSE, 0, 0, 0, FALSE);
            mMap->mWeather.mLayersHidden = 0;
            if (mCameraMoved != 0) {
                ResetCameraToPlayer(20);
            }
            if (mHelpMessageId != 0) {
                CloseMessageWindow(5);
            }
            mHelpMessageId = 0;
            mHelpState = FIELD_HELP_CAMERA_BACK;
        }
    }
    if (mHelpState == FIELD_HELP_JUMP_ONE_APPROACH && IsCharacterControlDone(&mSelectedMember) != FALSE) {
        Vec3 startPos = mSelectedMember.GetPokemon()->InitPokemonYakumonoAbility(mActionYakumono);
        character = GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]);
        if (character != NULL) {
            character->mFallDisabled = 1;
        }
        RunPlayerTo(mPlayerIndex, &startPos);
        mCamera->LookAtPoint(GetCharacterHandlePosition(&mActionObject), 20);
        mCameraMoved = 1;
        mHelpState = FIELD_HELP_JUMP_ONE_WAIT_PLAYER;
    }
    if (mHelpState == FIELD_HELP_JUMP_TWO_APPROACH && IsCharacterControlDone(&mSelectedMember) != FALSE) {
        GetCharacterHandlePosition(&mActionObject);
        x = mActionObject.GetCharacter();
        StartCharacterApproach(&mSelectedMember, x, 0);
        StartCharacterApproachAction(&mSelectedMember);
        character = GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]);
        if (character != NULL) {
            character->mFallDisabled = 1;
        }
        SetPlayerProbeDisabled(mPlayerIndex, 1);
        RunPlayerTo(mPlayerIndex, GetCharacterHandlePosition(&mSelectedMember));
        mCamera->LookAtPoint(GetCharacterHandlePosition(&mActionObject), 20);
        mCameraMoved = 1;
        mHelpState = FIELD_HELP_JUMP_TWO_WAIT;
    }
    if (mHelpState == FIELD_HELP_JUMP_ONE_WAIT_PLAYER && IsPlayerControlDone(mPlayerIndex) != FALSE) {
        StartFieldYakumonoAbility(mActionYakumono, GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]));
        mHelpState = FIELD_HELP_JUMP_ONE_WAIT_OBJECT;
    }
    if (mHelpState == FIELD_HELP_JUMP_TWO_WAIT && HasCharacterFinishedApproachAction(&mSelectedMember) != FALSE &&
        IsPlayerControlDone(mPlayerIndex) != FALSE) {
        Vec3 *characterPos;
        Vec3 *objectPos;
        SetPlayerProbeDisabled(mPlayerIndex, 0);
        characterPos = GetCharacterHandlePosition(&mSelectedMember);
        objectPos = GetCharacterHandlePosition(&mActionObject);
        mJumpEndPos = FindFreePosBeside(mMap, characterPos, objectPos);
        x = mSelectedMember.GetCharacter();
        mJumps[0].Start(x, &mJumpEndPos, 0);
        mJumps[1].Start(GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]), &mJumpEndPos, 1);
        mHelpState = FIELD_HELP_JUMP_TWO;
    }
    if (mHelpState == FIELD_HELP_JUMP_ONE_WAIT_OBJECT && IsFieldYakumonoAbilityDone(mActionYakumono) != FALSE) {
        mJumpEndPos = (mMap)->FindRecordPosBelow(GetCharacterHandlePosition(&mActionObject));
        FinishFieldYakumonoAbility(mActionYakumono, GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]));
        mJumps[0].Start(GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]), &mJumpEndPos, 0);
        mHelpState = FIELD_HELP_JUMP_ONE;
    }
    if (mHelpState == FIELD_HELP_JUMP_TWO) {
        mJumps[0].Update();
        mJumps[1].Update();
        if (mJumps[0].mDone != 0 && mJumps[1].mDone != 0) {
            RecordPlayerYakumonoReaction(mActionYakumono, mPlayerIndex);
            memberCount = gGameData->mParties[mPlayerIndex].mMemberCount;
            for (i = 0; i < memberCount; i++) {
                character = GetMemberCharacter(&gGameData->mParties[mPlayerIndex], i);
                Vec3 memberPos = *character->GetPosition();
                memberPos.x = mJumpEndPos.x;
                memberPos.z = mJumpEndPos.z;
                character->SetPosition(&memberPos);
            }
            character = GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]);
            if (character != NULL) {
                character->mFallDisabled = 0;
            }
            ResetTrail(&gGameData->mParties[mPlayerIndex]);
            SetMapDim(mMap, FALSE, 0);
            SetOtherCharactersHidden(FALSE, 0, 0, 0, FALSE);
            mMap->mWeather.mLayersHidden = 0;
            if (mCameraMoved != 0) {
                ResetCameraToPlayer(20);
            }
            mHelpMessageId = 0;
            mHelpState = FIELD_HELP_CAMERA_BACK;
        }
    }
    if (mHelpState == FIELD_HELP_JUMP_ONE) {
        mJumps[0].Update();
        if (mJumps[0].mDone != 0) {
            RecordPlayerYakumonoReaction(mActionYakumono, mPlayerIndex);
            mSelectedMember.GetPokemon()->ReleasePokemonYakumonoAbility(mActionYakumono);
            memberCount = gGameData->mParties[mPlayerIndex].mMemberCount;
            for (i = 0; i < memberCount; i++) {
                character = GetMemberCharacter(&gGameData->mParties[mPlayerIndex], i);
                x = mSelectedMember.GetCharacter();
                if (character != x) {
                    Vec3 memberPos = *character->GetPosition();
                    memberPos.x = mJumpEndPos.x;
                    memberPos.z = mJumpEndPos.z;
                    character->SetPosition(&memberPos);
                }
            }
            character = GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]);
            if (character != NULL) {
                character->mFallDisabled = 0;
            }
            ResetTrail(&gGameData->mParties[mPlayerIndex]);
            SetMapDim(mMap, FALSE, 0);
            SetOtherCharactersHidden(FALSE, 0, 0, 0, FALSE);
            mMap->mWeather.mLayersHidden = 0;
            if (mCameraMoved != 0) {
                ResetCameraToPlayer(20);
            }
            mHelpMessageId = 0;
            mHelpState = FIELD_HELP_CAMERA_BACK;
        }
    }
    if (mHelpState == FIELD_HELP_CAMERA_BACK) {
        if (mCameraMoved != 0) {
            if (mCamera->mBlendFrames == mCamera->mBlendFrameCount) {
                mCameraMoved = 0;
            }
        } else {
            noCharacter = NULL;
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE) {
                    x = mHelpers[i].mCharacter.GetCharacter();
                    RemoveActionControl(gCharacterMgr, x);
                }
            }
            if (mHelpSucceeded != 0) {
                AddStat(gPlayStats, 0x11000012, 1);
                helperCount = 0;
                for (i = 0; i < FIELD_HELPER_MAX; i++) {
                    if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE) {
                        StartCharacterForcedLeave(&mHelpers[i].mCharacter);
                        SetCharacterKindOutline(&mHelpers[i].mCharacter, FALSE);
                        SetCharacterCyanOutline(&mHelpers[i].mCharacter, FALSE);
                        SetCharacterOrangeOutline(&mHelpers[i].mCharacter, FALSE);
                        AddStat(gPlayStats, 0x11000011, 1);
                        if (helperCount == 0) {
                            x = mHelpers[i].mCharacter.GetCharacter();
                            TurnPlayerTo(mPlayerIndex, x);
                        }
                        helperCount++;
                    }
                }
                if (IsCharacterHandleValid(&mModeField->mMessageCharacter) != FALSE) {
                    CharacterHandle *handle = &mModeField->mMessageCharacter;
                    Character *messageCharacter;
                    messageCharacter = handle->GetCharacter();
                    s32 characterIndex = FindOrAddCharacterHandle(gCharacterMgr, messageCharacter);
                    gMessageWindowMgr->mSpeciesNo1 = GetCharacterNameNo(&mSelectedMember);
                    ShowCharacterMessage(1, characterIndex, 0x012e0041);
                } else if (mModeField->mMessagesDisabled == 0) {
                    if (helperCount == 1) {
                        (ShowMessageWithArgs(3, 0x012e0041, GetCharacterNameNo(&mSelectedMember), 0, 0, 0))
                            ->SetSize(1, 0);
                    } else {
                        s32 messageIds[4] = {0x012e0041, 0x012e0041, 0x012e0041, 0x012e0041};
                        gHelpMessageIndex = (gHelpMessageIndex + 1) & 3;
                        (ShowMessageWithArgs(3, messageIds[gHelpMessageIndex], GetCharacterNameNo(&mSelectedMember), 0,
                                             0, 0))
                            ->SetSize(1, 0);
                    }
                }
            }
            mHelpState = FIELD_HELP_LEAVE;
        }
    }
    if (mHelpState == FIELD_HELP_LEAVE) {
        allDone = 1;
        if (mHelpSucceeded != 0) {
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE) {
                    if (HasCharacterFinishedForcedLeave(&mHelpers[i].mCharacter) != FALSE) {
                        x = mHelpers[i].mCharacter.GetCharacter();
                        RemoveMemberCharacter(&gGameData->mParties[mPlayerIndex], x);
                        x = mHelpers[i].mCharacter.GetCharacter();
                        delete x;
                    }
                    allDone = 0;
                }
            }
            if (IsCharacterHandleValid(&mModeField->mMessageCharacter) != FALSE) {
                if (allDone != 0 && IsMessageWindowClosed(6) == FALSE) {
                    CloseMessageWindow(6);
                }
            } else if (allDone != 0 && IsMessageWindowClosed(3) == FALSE) {
                CloseMessageWindow(3);
            }
        } else {
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                if (IsCharacterHandleValid(&mHelpers[i].mCharacter) != FALSE &&
                    IsCharacterStillBusy(&mHelpers[i].mCharacter) != FALSE) {
                    allDone = 0;
                }
            }
        }
        if (allDone != 0) {
            noCharacter = NULL;
            for (i = 0; i < FIELD_HELPER_MAX; i++) {
                SetCharacterHandle(&mHelpers[i].mCharacter, noCharacter);
            }
            mHelpState = FIELD_HELP_END;
        }
    }
    if (mHelpState == FIELD_HELP_END) {
        SetCharacterHandle(&mModeField->mMessageCharacter, NULL);
        mModeField->SetHpGaugeHideRequested(FALSE);
        SetMapDim(mMap, FALSE, 0);
        SetOtherCharactersHidden(FALSE, 0, 0, 0, FALSE);
        mMap->mWeather.mLayersHidden = 0;
        if (mMap->mSpecial != NULL) {
            mMap->mSpecial->SetSunlightPaused(FALSE);
        }
        if (mMap->mSpecial != NULL) {
            mMap->mSpecial->SetPaused(FALSE);
        }
        if (mCameraMoved != 0) {
            ResetCameraToPlayer(20);
            mCameraMoved = 0;
        }
        if (mHelpSucceeded != 0 && mHelpDoneScriptId != 0) {
            gModeMgr->StartScriptThread(mPlayerIndex, mHelpDoneScriptId, 0);
        }
        mHelpDoneScriptId = 0;
        mHelpDoneRequested = 0;
        ClearSelections(0);
        mHelpFrames = 0;
        mHelpState = FIELD_HELP_COOLDOWN;
    }
    if (mHelpState == FIELD_HELP_COOLDOWN) {
        if (mHelpFrames++ > 20) {
            mHelpState = FIELD_HELP_IDLE;
        }
    }
    if (mHelpState == FIELD_HELP_IDLE) {
        SetEnabledFlag8(TRUE);
        mModeField->SetFreezeFlag1(FALSE);
    } else {
        SetEnabledFlag8(FALSE);
        mModeField->SetFreezeFlag1(TRUE);
    }
}

s32 FieldPlayer::AddHelper(Character *character) {
    s32 i;
    s32 helpState = mHelpState;
    if (helpState == FIELD_HELP_IDLE || helpState == FIELD_HELP_PREPARE || helpState == FIELD_HELP_ASK ||
        helpState == FIELD_HELP_ACTING) {
        for (i = 0; i < FIELD_HELPER_MAX; i++) {
            HelperSlot *slot = &mHelpers[i];
            if (IsCharacterHandleValid(slot) == FALSE) {
                SetCharacterHandle(&slot->mCharacter, character);
                mHelpers[i].mStartDelay = 20;
                if (mHelpState == FIELD_HELP_ACTING) {
                    Character *x;
                    x = mActionObject.GetCharacter();
                    character->StartApproach(x, i);
                }
                return i;
            }
        }
    }
    return -1;
}

void FieldPlayer::RemoveHelper(Character *character) {
    s32 i;
    Character *noCharacter = NULL;
    for (i = 0; i < FIELD_HELPER_MAX; i++) {
        HelperSlot *slot = &mHelpers[i];
        Character *x;
        if (IsCharacterHandleValid(slot) != FALSE) {
            x = mHelpers[i].mCharacter.mCharacter;
        } else {
            x = noCharacter;
        }
        if (x == character) {
            SetCharacterHandle(&slot->mCharacter, NULL);
            break;
        }
    }
}

BOOL FieldPlayer::IsHelper(Character *character) {
    s32 i;
    Character *noCharacter = NULL;
    for (i = 0; i < FIELD_HELPER_MAX; i++) {
        HelperSlot *slot = &mHelpers[i];
        if (IsCharacterHandleValid(slot) != FALSE) {
            Character *x;
            if (IsCharacterHandleValid(slot) != FALSE) {
                x = mHelpers[i].mCharacter.mCharacter;
            } else {
                x = noCharacter;
            }
            if (x == character) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL FieldPlayer::CanRemoveHelper(Character *character) {
    return FALSE;
}

void FieldPlayer::SetPartyCyanOutline(BOOL set) {
    s32 i;
    s32 memberCount = gGameData->mParties[mPlayerIndex].mMemberCount;
    Character *noCharacter = NULL;
    for (i = 0; i < memberCount; i++) {
        Party *party = &gGameData->mParties[mPlayerIndex];
        PartyMember *members = party->mMembers;
        PartyMember *member = &members[i];
        if (members[i].mKind == PARTY_MEMBER_POKEMON) {
            Character *pokemon = member->mCharacter.GetCharacter();
            if (pokemon != NULL) {
                if (set != 0) {
                    pokemon->mCharacterFlags |= CHARACTER_FLAG_CYAN_OUTLINE;
                } else {
                    pokemon->mCharacterFlags &= ~CHARACTER_FLAG_CYAN_OUTLINE;
                }
            }
        }
    }
}

s32 FieldPlayer::RequestRemoveMember(u32 memberIndex) {
    Party *party;
    if (mRemoveMemberIndex == -1) {
        if (memberIndex == 0) {
            mRemoveMemberIndex = memberIndex;
            mModeField->SetMainScreenFadeDelay(3);
            mModeField->SetSubScreenFadeDelay(3);
            mMap->mFgmFadeDelayTimer = 3;
        }
        party = &gGameData->mParties[mPlayerIndex];
        if (memberIndex < party->mMemberCount) {
            if (party->mMembers[memberIndex].mKind == PARTY_MEMBER_POKEMON) {
                mRemoveMemberIndex = memberIndex;
            }
        }
    }
    return 0;
}

BOOL FieldPlayer::TryRemoveMember(u32 memberIndex, BOOL withEffect) {
    Party *party = &gGameData->mParties[mPlayerIndex];
    if (memberIndex < party->mMemberCount) {
        PartyMember *members = party->mMembers;
        PartyMember *member = &members[memberIndex];
        if (members[memberIndex].mKind == PARTY_MEMBER_POKEMON) {
            Character *character = member->mCharacter.GetCharacter();
            if (character != NULL) {
                RemoveActionControl(gCharacterMgr, character);
                character->mDisabled = 1;
                if (withEffect != 0) {
                    character->StartForcedLeaveWithEffect();
                } else {
                    character->StartForcedLeave();
                }
                AddStat(gPlayStats, 0x11000011, 1);
                return TRUE;
            }
        }
    }
    return FALSE;
}

void FieldPlayer::AddLeavingMember(u32 memberIndex) {
    s32 i;
    CharacterHandle *slot;
    Player *noCharacter = NULL;
    for (i = 0; i < FIELD_LEAVING_MAX; i++) {
        if (IsCharacterHandleValid(&mLeavingCharacters[i]) == FALSE) {
            break;
        }
    }
    slot = &mLeavingCharacters[i];
    SetCharacterHandle(slot, GetMemberCharacter(&gGameData->mParties[mPlayerIndex], memberIndex));
    mLeavingFrames[i] = 0;
    {
        s32 isRidden = 0;
        Party *party = &gGameData->mParties[mPlayerIndex];
        if (party->mMembers[memberIndex].mKind == PARTY_MEMBER_POKEMON) {
            if (party->mMembers[memberIndex].mData.mRidden != 0) {
                isRidden = 1;
            }
        }
        if (isRidden != 0) {
            StopPartyRide(mPlayerIndex, *GetPlayerCharacter(party)->GetPosition(), 1, 1);
        } else {
            TryRemoveMember(memberIndex, FALSE);
            if (IsCharacterHandleValid(slot) != FALSE) {
                Character *x;
                x = slot->GetCharacter();
                TurnPlayerTo(mPlayerIndex, x);
            }
        }
    }
}

// 0 while any slot is filled; one not hidden out of play is deleted once it left or took too long.
s32 FieldPlayer::UpdateLeavingCharacters() {
    s32 result = 1;
    s32 i = 0;
    Character *zeroCharacter = 0;
    Character *noCharacter = 0;
    s32 stillWalking = 0;
    CharacterHandle *slot;
    for (; i < FIELD_LEAVING_MAX; i++) {
        slot = &mLeavingCharacters[i];
        if (IsCharacterHandleValid(slot) != FALSE) {
            Character *x;
            if (IsCharacterHandleValid(slot) != FALSE) {
                x = mLeavingCharacters[i].mCharacter;
            } else {
                x = zeroCharacter;
            }
            if (x->IsHiddenOutOfPlay() == FALSE) {
                if (x->HasFinishedForcedLeave() != FALSE || ++mLeavingFrames[i] > 400) {
                    RemoveMemberCharacter(&gGameData->mParties[mPlayerIndex], x);
                    delete x;
                    SetCharacterHandle(slot, noCharacter);
                }
            }
            result = stillWalking;
        }
    }
    return result;
}

static inline Party *GetRemovalPlayerParty(s32 playerIndex) {
    return &gGameData->mParties[playerIndex];
}

// Removes a randomly chosen member that may be removed, and gives back which one.
BOOL FieldPlayer::PickRandomMember(s32 *removedIndex, BOOL withEffect) {
    s32 candidateCount = 0;
    s32 i;
    s32 candidates[24];
    Player *memberCharacter;
    Party *parties;
    if (CountRemovableMembers(GetRemovalPlayerParty(mPlayerIndex)) != 0) {
        for (i = 0; i < GetRemovalPlayerParty(mPlayerIndex)->mMemberCount; i++) {
            memberCharacter = GetMemberCharacter(GetRemovalPlayerParty(mPlayerIndex), i);
            if (memberCharacter != NULL) {
                if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                    parties = gGameData->mParties;
                    Party *party = &parties[mPlayerIndex];
                    // A ridden member ends the ride here and is not among the choices.
                    s32 isRidden = 0;
                    if (party->mMembers[i].mKind == PARTY_MEMBER_POKEMON) {
                        if (party->mMembers[i].mData.mRidden != 0) {
                            isRidden = 1;
                        }
                    }
                    if (isRidden != 0) {
                        parties = gGameData->mParties;
                        StopPartyRide(mPlayerIndex, *GetPlayerCharacter(&parties[mPlayerIndex])->GetPosition(), 1, 0);
                    } else if (IsAllowedCharacter(memberCharacter) != FALSE) {
                        if (GetRemovalPlayerParty(mPlayerIndex)->mMembers[i].mRecalled != 0) {
                            ReturnRecalledMember(&GetRemovalPlayerParty(mPlayerIndex)->mMembers[i],
                                                 &GetRemovalPlayerParty(mPlayerIndex)->mPosition);
                        } else {
                            if (memberCharacter->IsHiddenOutOfPlay() != FALSE) {
                                memberCharacter->LeaveOutOfPlayState();
                            }
                        }
                        candidates[candidateCount++] = i;
                    }
                }
            }
        }
        if (candidateCount > 0) {
            s32 candidateIndex = RandomBelow(&gMapMgr->mRandom, candidateCount);
            s32 memberIndex = candidates[candidateIndex];
            if (TryRemoveMember(memberIndex, withEffect) != FALSE) {
                *removedIndex = memberIndex;
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL FieldPlayer::SetMenuItem19Enabled(BOOL enabled) {
    MenuBase *x;
    if (mPlayerIndex != gGameData->mLocalPlayerIndex) {
        return FALSE;
    }
    if (enabled != 0) {
        if ((mCaptureRequested != 0 && mCaptureOwner.mNoPartners == 0) || mTrialRequested != 0) {
            x = mModeField->mMenuMgr->mMenu;
            if (x != NULL) {
                x->SetMenuIconKindParked(MENU_ICON_KIND_PEN, FALSE);
            }
            return TRUE;
        }
    } else {
        x = mModeField->mMenuMgr->mMenu;
        if (x != NULL) {
            x->SetMenuIconKindParked(MENU_ICON_KIND_PEN, TRUE);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL FieldPlayer::SetMenuItem18Enabled(BOOL enabled) {
    MenuBase *x;
    if (mPlayerIndex != gGameData->mLocalPlayerIndex) {
        return FALSE;
    }
    if (enabled != 0) {
        if ((mCaptureRequested != 0 && mCaptureOwner.mIcon18Forbidden == 0) || mTrialRequested != 0) {
            x = mModeField->mMenuMgr->mMenu;
            if (x != NULL) {
                x->SetMenuIconKindParked(MENU_ICON_KIND_ESCAPE, FALSE);
            }
            return TRUE;
        }
    } else {
        x = mModeField->mMenuMgr->mMenu;
        if (x != NULL) {
            x->SetMenuIconKindParked(MENU_ICON_KIND_ESCAPE, TRUE);
        }
        return TRUE;
    }
    return FALSE;
}

void FieldPlayer::SetOtherCharactersHidden(BOOL set, Character *keptObject, Character *keptCharacter, s32 unused,
                                           BOOL includesAllKinds) {
    Player *object;
    Pokemon *character;
    Yakumono *yakumono;
    Item *item;
    if (set != 0) {
        gShadowMgr->mHidden = 1;
        for (object = mMap->mCharacterList.mFirst; object != NULL; object = object->mNextCharacter) {
            if (includesAllKinds != 0 || object->GetCharacterKind() == CHARACTER_KIND_NPC) {
                SetCharacterHidden(object, 1);
            }
        }
        for (character = mMap->GetPokemonList()->mFirst; character != NULL; character = character->mNext) {
            if (character != keptCharacter) {
                if (IsHelper(character) == FALSE) {
                    character->mDrawFlags |= BILLBOARD_FLAG_HIDDEN_AS_OTHER;
                }
            }
        }
        for (yakumono = mMap->mYakumonoList.mHead; yakumono != NULL; yakumono = yakumono->mNext) {
            if (yakumono != keptObject) {
                SetCharacterHidden(yakumono, 1);
            }
        }
        for (item = mMap->mItemList.mHead; item != NULL; item = item->mNext) {
            SetCharacterHidden(item, 1);
        }
    } else {
        gShadowMgr->mHidden = 0;
        for (object = mMap->mCharacterList.mFirst; object != NULL; object = object->mNextCharacter) {
            SetCharacterHidden(object, 0);
        }
        for (character = mMap->GetPokemonList()->mFirst; character != NULL; character = character->mNext) {
            character->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN_AS_OTHER;
        }
        for (yakumono = mMap->mYakumonoList.mHead; yakumono != NULL; yakumono = yakumono->mNext) {
            SetCharacterHidden(yakumono, 0);
        }
        for (item = mMap->mItemList.mHead; item != NULL; item = item->mNext) {
            SetCharacterHidden(item, 0);
        }
    }
}

struct OriginVec3 : Vec3 {
    OriginVec3(s32 originX, s32 originY, s32 originZ) {
        x = originX;
        y = originY;
        z = originZ;
    }
};

// Returns the nearest object near the middle of the view that the given move can be used on.
Character *FieldPlayer::FindActionObject(s32 actionKind, s32 actionParam) {
    s32 nearestDistance;
    Character *nearest;
    Yakumono *object;
    s32 originX;
    s32 originY;
    s32 originZ;
    if (mMap == NULL) {
        return NULL;
    }
    if (gMapMgr->mMainCamera == NULL) {
        return NULL;
    }
    Vec3 origin = GetCameraLookAt(gMapMgr->mMainCamera);
    nearestDistance = 0x7fffffff;
    nearest = NULL;
    object = mMap->mYakumonoList.mHead;
    originX = origin.x;
    originY = origin.y;
    originZ = origin.z;
    for (; object != NULL; object = object->mNext) {
        if (object->IsInView() != FALSE) {
            Vec3 offset;
            s32 x;
            s32 z;
            offset = *object->GetPosition();
            SubtractFromVec(&offset, OriginVec3(originX, originY, originZ));
            x = offset.x;
            if (x < 0) {
                x = -x;
            }
            if (x < 0xf000) {
                z = offset.z;
                if (z < 0) {
                    z = -z;
                }
                if (z < 0xb000) {
                    if (object->CheckRequirement(actionKind, actionParam, TRUE) == 1) {
                        s32 distance = GetVecLengthXZ(&offset);
                        if (nearestDistance > distance) {
                            nearestDistance = distance;
                            nearest = object;
                        }
                    }
                }
            }
        }
    }
    return nearest;
}

// In auto mode, has the first partner in the party use its move.
BOOL FieldPlayer::TryStartMemberAction() {
    s32 i;
    s32 memberCount;
    s32 actionKind;
    s32 canAct;
    Player *memberCharacter;
    Character *object;
    if (IsAutoMode() == FALSE) {
        return FALSE;
    }
    if (mModeField->IsPlayerMenuOpen(mPlayerIndex) != FALSE) {
        return FALSE;
    }
    if (IsHelpIdle() == FALSE) {
        return FALSE;
    }
    if (IsPriorityAllowed(*mModeField, gGameData->mPlayerInputIndices[mPlayerIndex], 5) == FALSE) {
        return FALSE;
    }
    if (IsHelpRunning() != FALSE || mState != FIELD_PLAYER_STATE_IDLE) {
        return FALSE;
    }
    memberCount = gGameData->mParties[mPlayerIndex].mMemberCount;
    for (i = 0; i < memberCount; i++) {
        if (IsRemovableMember(&gGameData->mParties[mPlayerIndex], i) != FALSE) {
            memberCharacter = GetMemberCharacter(&gGameData->mParties[mPlayerIndex], i);
            if (memberCharacter != NULL) {
                s32 actionParam;
                actionKind = memberCharacter->GetWazaKind();
                actionParam = memberCharacter->GetWazaLevel();
                if (actionKind == FIELD_ACTION_WHITE_CIRCLE) {
                    canAct = 1;
                } else if (actionKind == 24) {
                    canAct = 0;
                } else if (actionKind == FIELD_ACTION_CARRY) {
                    canAct = 1;
                } else if (actionKind == FIELD_ACTION_HEAL) {
                    canAct = 1;
                } else if (actionKind == 48) {
                    canAct = 1;
                } else if (actionKind == 49) {
                    canAct = 1;
                } else if (actionKind == 7) {
                    canAct = 1;
                } else if (actionKind > 16 && actionKind < 21) {
                    canAct = 1;
                } else {
                    canAct = 0;
                }
                if (canAct != 0) {
                    StartSoloAction(i);
                    return TRUE;
                }
                // A move that needs an object and finds none sends its member off.
                object = FindActionObject(actionKind, actionParam);
                if (object != NULL) {
                    SetCharacterHandle(&mActionObject, object);
                    SetCharacterHandle(&mSelectedMember, memberCharacter);
                    AddHelper(memberCharacter);
                    return TRUE;
                }
                RequestRemoveMember(i);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// Runs the delayed script, or the idle script once the player stands still.
BOOL FieldPlayer::UpdateDelayedScripts() {
    Player *playerCharacter;
    s32 scriptId = mDelayedScriptId;
    if (scriptId > 0) {
        if (mDelayedScriptTimer != 0) {
            mDelayedScriptTimer--;
        } else {
            gModeMgr->QueueScript(mPlayerIndex, scriptId, NULL, 0);
            mDelayedScriptId = 0;
            return TRUE;
        }
    }
    if (mIdleScriptId > 0) {
        playerCharacter = GetPlayerCharacter(&gGameData->mParties[mPlayerIndex]);
        if (playerCharacter != NULL) {
            if (playerCharacter->mControl == NULL && playerCharacter->mScriptThread == NULL &&
                playerCharacter->mScriptControl == NULL) {
                if (GetCharacterMoveX(playerCharacter) == 0 && GetCharacterMoveY(playerCharacter) == 0) {
                    if (mIdleScriptTimer != 0) {
                        mIdleScriptTimer--;
                    } else {
                        gModeMgr->QueueScript(mPlayerIndex, mIdleScriptId, NULL, 0);
                        mIdleScriptId = 0;
                        return TRUE;
                    }
                } else if (mCancelsIdleScript != 0) {
                    mIdleScriptId = 0;
                } else {
                    mIdleScriptTimer = mIdleScriptDelay;
                }
            }
        }
    }
    return FALSE;
}

BOOL FieldPlayer::UpdateSelectionTimer() {
    if (IsIdle() != FALSE && mSelectionTimer != 0) {
        if (IsPriorityAllowed(*mModeField, gGameData->mPlayerInputIndices[mPlayerIndex], 5) != FALSE) {
            if (IsHelpRunning() == FALSE) {
                mSelectionTimer -= 1;
                if (mSelectionTimer == 0) {
                    ClearSelectionsIfIdle(0);
                    return TRUE;
                }
            }
        }
    }
    return FALSE;
}

void FieldPlayer::RequestTrial(TrialParams *params) {
    mTrialParams = *params;
    mTrialRequested = 1;
}

BOOL FieldPlayer::RequestSave(s32 saveKind, s32 saveArgument) {
    mSaveKind = saveKind;
    mNextMissionId = saveArgument;
    mState = FIELD_PLAYER_STATE_SAVE_START;
    return TRUE;
}

BOOL FieldPlayer::IsSaveDone() {
    if ((u32) (mState - FIELD_PLAYER_STATE_SAVE_START) <= 3) {
        return FALSE;
    }
    return TRUE;
}

// Also refills the player's HP; maps with stat index 12 or 20 get the shorter compe time.
void FieldPlayer::InitCompe(s32 mapId) {
    PlayerRecord *record;
    mCompeResult.mCompeTimeUp = 0;
    mCompeResult.mCompeCancelled = 0;
    mCompeResult.mCompeKnockedOut = 0;
    mCompeResult.mCompeScore = 0;
    mCompeResult.mCompeCaptureCount = 0;
    switch (gMapMgr->mMapParams[mapId].mStatIndex) {
        case 20:
            mCompeTimer = FIELD_COMPE_SHORT_FRAME_COUNT;
            break;
        case 12:
            mCompeTimer = FIELD_COMPE_SHORT_FRAME_COUNT;
            break;
        default:
            mCompeTimer = FIELD_COMPE_FRAME_COUNT;
            break;
    }
    ClearMenuCaptureList(gMenuMgr);
    record = &gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]];
    SetHp(record, record->mHpMax);
}

void FieldPlayer::AddCompeScore(s32 geneId) {
    s32 geneScore = GetGeneScore(gGeneList, geneId);
    AddMenuCaptureListEntry(gMenuMgr, gPokemonDataTable->mEntries[geneId].mRecord->mSpeciesNo, geneScore);
    mCompeResult.mCompeScore += geneScore;
    mCompeResult.mCompeCaptureCount += 1;
}

BOOL FieldPlayer::UpdateCompeTimer() {
    if ((mModeField->mFreezeFlags & 4) > 0) {
        return FALSE;
    }
    if (mEncountWipe != NULL) {
        return FALSE;
    }
    if (mMap != NULL && mMap->mIsCompe != 0) {
        switch (mState) {
            case FIELD_PLAYER_STATE_IDLE:
            case FIELD_PLAYER_STATE_RESUME:
            case 3:
            case FIELD_PLAYER_STATE_ENCOUNT_WIPE:
            case FIELD_PLAYER_STATE_CAPTURE_START:
            case FIELD_PLAYER_STATE_CAPTURE:
            case FIELD_PLAYER_STATE_RESULT0_FADE:
            case FIELD_PLAYER_STATE_CAPTURE_CLOSE_FADE:
            case FIELD_PLAYER_STATE_CAPTURE_ENDED_FADE:
            case FIELD_PLAYER_STATE_CAPTURE_APPLY:
            case FIELD_PLAYER_STATE_CAPTURE_RETURN:
                if (mCompeTimer > 0) {
                    mCompeTimer -= 1;
                } else {
                    mCompeTimer = 0;
                }
                return TRUE;
            default:
                return FALSE;
        }
    }
    return TRUE;
}

BOOL FieldPlayer::IsKeepingBestResults() {
    if (mTrial != NULL) {
        return mTrial->mKeepsBestResults;
    }
    return FALSE;
}

s32 FieldPlayer::GetTrialScore() {
    if ((u32) (mState - FIELD_PLAYER_STATE_TRIAL_FADE_IN) <= 3 && mTrial != NULL) {
        return mTrial->mScore;
    }
    if (mTrialResult.mKeepsBestResults != 0) {
        return mTrialResult.mScore;
    }
    return 0;
}

void FieldPlayer::AddTrialScore(s32 score) {
    if (mTrial != NULL) {
        mTrial->mScore += score;
    }
}

s32 FieldPlayer::GetTrialRemovedCount() {
    if ((u32) (mState - FIELD_PLAYER_STATE_TRIAL_FADE_IN) <= 3 && mTrial != NULL) {
        return mTrial->mCaptureCount;
    }
    if (mTrialResult.mKeepsBestResults != 0) {
        return mTrialResult.mCaptureCount;
    }
    return 0;
}

s32 FieldPlayer::GetPlayerTrialTime() {
    if ((u32) (mState - FIELD_PLAYER_STATE_TRIAL_FADE_IN) <= 3 && mTrial != NULL) {
        return GetTrialTime(mTrial);
    }
    if (mTrialResult.mKeepsBestResults != 0) {
        return mTrialTime;
    }
    return 0;
}

void FieldPlayer::NopFieldPlayer(s32 unused) {}

void FieldPlayer::SetRestartScript() {
    mRestartScriptId = gMissionState->mRestartScriptId;
}

void FieldPlayer::QueueScript(s32 script, Character *owner, u8 lowPriority) {
    s32 i;
    s32 j;
    for (i = 0; i < FIELD_QUEUED_SCRIPT_MAX; i++) {
        if (script == mQueuedScripts[i].mScript) {
            return;
        }
    }
    for (j = 0; j < FIELD_QUEUED_SCRIPT_MAX; j++) {
        if (mQueuedScripts[j].mScript == NULL) {
            mQueuedScripts[j].mScript = script;
            mQueuedScripts[j].mOwner = owner;
            mQueuedScripts[j].mLowPriority = lowPriority;
            break;
        }
    }
}

void FieldPlayer::ClearQueuedScripts(BOOL lowPriorityOnly) {
    s32 i;
    for (i = 0; i < FIELD_QUEUED_SCRIPT_MAX; i++) {
        if (lowPriorityOnly == 0 || mQueuedScripts[i].mLowPriority != 0) {
            mQueuedScripts[i].mScript = NULL;
            mQueuedScripts[i].mOwner = NULL;
            mQueuedScripts[i].mLowPriority = 0;
        }
    }
}

BOOL FieldPlayer::HasQueuedScript() {
    s32 i;
    for (i = 0; i < FIELD_QUEUED_SCRIPT_MAX; i++) {
        if (mQueuedScripts[i].mScript != NULL) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL FieldPlayer::StartQueuedScripts() {
    s32 i = 0;
    BOOL ran = FALSE;
    s32 z = 0;
    s32 j;
    s32 y;
    for (i = 0; i < FIELD_QUEUED_SCRIPT_MAX; i++) {
        if (mQueuedScripts[i].mScript != 0 && mQueuedScripts[i].mLowPriority == 0) {
            StartPartyScriptThread(gScriptMgr, mQueuedScripts[i].mScript, mPlayerIndex, mQueuedScripts[i].mOwner);
            ran = TRUE;
            mQueuedScripts[i].mScript = z;
            mQueuedScripts[i].mOwner = 0;
            mQueuedScripts[i].mLowPriority = z;
        }
    }

    if (ran) {
        ClearQueuedScripts(TRUE);
    } else {
        j = 0;
        y = 0;
        for (j = 0; j < FIELD_QUEUED_SCRIPT_MAX; j++) {
            if (mQueuedScripts[j].mScript != 0 && mQueuedScripts[j].mLowPriority != 0) {
                StartPartyScriptThread(gScriptMgr, mQueuedScripts[j].mScript, mPlayerIndex, mQueuedScripts[j].mOwner);
                ran = TRUE;
                mQueuedScripts[j].mScript = y;
                mQueuedScripts[j].mOwner = 0;
                mQueuedScripts[j].mLowPriority = y;
            }
        }
    }

    return ran;
}

void FieldPlayer::RequestRecall() {
    mRecallRequested = 1;
}

void FieldPlayer::RequestAllStopFollowing() {
    if (mMap != NULL) {
        Pokemon *object = mMap->GetPokemonList()->mFirst;
        while (object != NULL) {
            RequestStopFollowing(object);
            object = object->mNext;
        }
    }
}

// A higher jump index starts later: its frame count begins further below zero.
void CharacterJump::Start(Character *character, Vec3 *endPos, s16 jumpIndex) {
    Vec3 *position;
    SetCharacterHandle(this, character);
    mDone = 0;
    mJumpIndex = jumpIndex;
    mJumpFrames = -(jumpIndex * 10);
    position = character->GetPosition();
    mStartPos.x = position->x;
    mStartPos.y = position->y;
    mStartPos.z = position->z;
    mEndPos.x = endPos->x;
    mEndPos.y = endPos->y;
    mEndPos.z = endPos->z;
    mHeightPerFrame = 0x44c;
    mHeight = 0;
}

// Moves the jumping character one frame along its arc.
void CharacterJump::Update() {
    Player *character;
    Vec3 pos;
    Vec3 offset;
    Vec3 startPos;
    Vec3 startPos2;
    Vec3 endPos;
    Vec3 endPos2;
    s32 angle;
    if (IsCharacterHandleValid(this) == FALSE) {
        return;
    }
    if (mDone != 0) {
        return;
    }
    if (IsCharacterHandleValid(this) != FALSE) {
        character = (Player *) mCharacter;
    } else {
        character = NULL;
    }
    mJumpFrames = mJumpFrames + 1;
    if (mJumpFrames <= 0) {
        return;
    }
    if (mJumpIndex == 0 && mJumpFrames == 1) {
        mFgmHandle.Play(SE_JUMP);
    }
    pos.z = 0;
    pos.y = 0;
    pos.x = 0;
    offset.x = mEndPos.x;
    offset.y = mEndPos.y;
    offset.z = mEndPos.z;
    startPos.x = mStartPos.x;
    startPos.y = mStartPos.y;
    startPos.z = mStartPos.z;
    SubtractFromVec(&offset, startPos);
    if (mJumpFrames < 45) {
        if (VEC_Mag(&offset) > 0) {
            CopyVec(&pos, &offset);
            ScaleVec(&pos, mJumpFrames * 91);
            startPos2.x = mStartPos.x;
            startPos2.y = mStartPos.y;
            startPos2.z = mStartPos.z;
            AddToVec(&pos, startPos2);
        } else {
            endPos.x = mEndPos.x;
            endPos.y = mEndPos.y;
            endPos.z = mEndPos.z;
            CopyVec(&pos, &endPos);
        }
    } else {
        endPos2.x = mEndPos.x;
        endPos2.y = mEndPos.y;
        endPos2.z = mEndPos.z;
        CopyVec(&pos, &endPos2);
    }
    mHeight = mHeight + mHeightPerFrame;
    if (mHeight < 0) {
        mHeight = 0;
    }
    mHeightPerFrame = mHeightPerFrame - 50;
    pos.y = pos.y + mHeight;
    offset.y = 0;
    if (GetVecLengthXZ(&offset) > 0) {
        NormalizeVec(&offset);
        angle = FX_Atan2(-offset.x, -offset.z);
    } else {
        angle = 0;
    }
    if (mJumpFrames == 1 && character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
        character->StartCharacterJump();
    }
    character->SetPosition(&pos);
    character->SetHeading(angle);
    character->mDisabled = 1;
    if (mJumpFrames >= 45 && mHeight == 0) {
        character->mDisabled = 0;
        mDone = 1;
        if (character->GetCharacterKind() == CHARACTER_KIND_PLAYER) {
            character->StopCharacterJump();
        }
    }
}

// Creates the requested trial, with its wipe or a fade.
void FieldPlayer::CreateTrial() {
    TrialHeapSettings heapState;
    EncountWipeParams wipeParams;
    s32 trialId = mTrialParams.mTrialId;
    s32 prevSoundSeqId;
    s32 trialSoundSeqId;
    EncountWipe *wipe;
    if (gTrialData->mTable[trialId].mKeepsDataFiles == 0) {
        SetDeleteOnRelease(GetDataFileCache(), TRUE);
    }
    u8 z = 0;
    mTrialResult.mCleared = z;
    mTrialResult.mEndRequested = z;
    if (gTrialData->mTable[trialId].mKeepsBestResults != 0) {
        z = 1;
    }
    mTrialResult.mKeepsBestResults = z;
    mTrialResult.mUnk_03 = 0;
    prevSoundSeqId = gModeMgr->GetSoundSeqId();
    mTrial = new Trial(&mTrialParams);
    StartTrial(mTrial);
    trialSoundSeqId = mTrial->mSoundSeqId;
    if (gTrialData->mTable[trialId].mEncountKind != 0) {
        switch (gTrialData->mTable[trialId].mEncountKind) {
            case 1:
                if (gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]].mPlayerKind == 0) {
                    wipeParams.mKind = 0;
                } else {
                    wipeParams.mKind = 1;
                }
                break;
            case 2:
                wipeParams.mKind = 2;
                break;
        }
        wipeParams.mMap = mMap;
        wipeParams.mCaptureMap = GetTrialMap(mTrial);
        if (trialSoundSeqId != -65536) {
            wipeParams.mSoundSeqId = trialSoundSeqId;
        } else {
            wipeParams.mSoundSeqId = SOUND_SEQ_ID(GROUP_RANGER_TEST, SEQ_RANGER_TEST);
        }
        {
            Vec3 *pos = mMap->GetLookAt();
            wipeParams.mPosX = pos->x;
            wipeParams.mPosY = pos->y;
            wipeParams.mPosZ = pos->z;
        }
        wipeParams.mSpeciesNo = 0;
        {
            Pokemon *object = wipeParams.mCaptureMap->GetPokemonList()->mFirst;
            while (object != NULL) {
                if (object->mKind != POKEMON_KIND_ASSIST) {
                    wipeParams.mSpeciesNo = object->GetNameNo();
                    break;
                }
                object = object->mNext;
            }
        }
        wipeParams.mTextId = gTrialData->mTable[trialId].mEncountTextId;
        heapState.mAllocFromLow = 0;
        HSN::HeapExpBase *heap = gHeapMgr->mCurrentHeap;
        heapState.mHeap = heap;
        heapState.mAlignment = 4;
        heapState.mSavedAlignment = ExchangeFirstByte(&heap->mAlignment, &heapState.mAlignment);
        heapState.mSavedAllocFromLow = ExchangeSecondByte(&heap->mAllocFromLow, &heapState.mAllocFromLow);
        wipe = new EncountWipe(&wipeParams);
        heapState.mHeap->mAllocFromLow = heapState.mSavedAllocFromLow;
        heapState.mHeap->mAlignment = heapState.mSavedAlignment;
        mEncountWipe = wipe;
    } else {
        mTrialSoundSeqId = trialSoundSeqId;
        if (mModeField->IsMainScreenFadedOut() == FALSE) {
            mModeField->StartMainFadeToBlack(60);
        }
        if (trialSoundSeqId != -65536 && prevSoundSeqId != trialSoundSeqId) {
            mModeField->StopCurrentSoundSeq(40);
        }
    }
}

// Creates the map showing the party members that are not partners.
void FieldPlayer::CreatePartyMap() {
    s32 i;
    Party *party;
    s32 memberCount;
    SetDeleteOnRelease(GetDataFileCache(), TRUE);
    Map *map = mMap;
    map->mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
    map->mFgmFadeTimer = 0;
    StopStream(gStreamSound, 0);
    gStreamSoundVolumeFollowsFade = 1;
    gWazaVolumeFollowsFade = 0;
    ReleaseMenuHpGauge(mModeField->mMenuMgr);
    Vec3 pos = gGameData->mParties[mPlayerIndex].mPosition;
    MapCreateParams mapParams = MakeCaptureMapParams(mPlayerIndex, mMap, &pos);
    mapParams.mIcon18Allowed = 0;
    mapParams.mIcon19Allowed = 0;
    mapParams.mIsReleaseMap = 1;
    party = &gGameData->mParties[mPlayerIndex];
    memberCount = party->mMemberCount;
    for (i = 0; i < memberCount; i++) {
        Player *memberCharacter = GetMemberCharacter(party, i);
        if (memberCharacter != NULL) {
            if (memberCharacter->GetCharacterKind() == CHARACTER_KIND_FOLLOWER) {
                if (IsPartnerMember(&gGameData->mParties[mPlayerIndex], i) == FALSE) {
                    if (IsExtraPokemonMember(&gGameData->mParties[mPlayerIndex], i) == FALSE) {
                        mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mSpecies = memberCharacter->GetSpeciesId();
                        mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mIsPartner = 0;
                        mapParams.mSecondSpawns[mapParams.mSecondSpawnCount].mMemberIndex = i;
                        mapParams.mSecondSpawnCount++;
                    }
                }
            }
        }
    }
    mPartyMap = LoadCaptureMap(gMapMgr, &mapParams);
    MapCamera *camera = gMapMgr->mMainCamera;
    Vec3 cameraPos;
    Vec3 mapOrigin = mPartyMap->mOrigin;
    cameraPos.x = mapOrigin.x;
    cameraPos.y = mapOrigin.y;
    cameraPos.z = mapOrigin.z;
    cameraPos.x = cameraPos.x + 0x11000;
    cameraPos.z = cameraPos.z + 0xc800;
    camera->LookAtPoint(&cameraPos, 0);
    s32 limit = gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[mPlayerIndex]].mPokemonMax;
    mPartyOverLimit = limit < CountPokemonTowardLimit(&gGameData->mParties[mPlayerIndex]) ? 1 : 0;
}

s32 FieldPlayer::GetReleaseCount() {
    if (mPartyMap != NULL) {
        return mPartyMap->GetReleaseCount();
    }
    return 0;
}

// Loads the capture transition for its kind, stops the music and starts the capture tune.
EncountWipe::EncountWipe(EncountWipeParams *params)
    : EncountWipeParams(*params), mCharBillboard(NULL), mBgBillboard(NULL), mMirroredBgBillboard(NULL),
      mStandBillboard(NULL), mEncountFile(NULL), mCaptureonFile(NULL) {
    EncountWipeNames paths;
    DataFile encData;
    DataFile wipeData;
    Vec3 cameraPos;
    Vec3 viewDir;
    Vec3 upDir;
    Vec3 viewDirCopy;
    Vec3 upDirCopy;
    CompressibleFile encFile;
    CompressibleFile wipeFile;
    u32 fileSize;
    u8 *charDesc;
    u8 *data;
    const char *name;
    mWipeFrames = 0;
    mConfirmPressed = 0;
    StopStream(gStreamSound, 0);
    gModeMgr->SetVolumeLimit(0);
    gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_FIELD_BGM, SEQ_ENCOUNT02), 0);
    mCaptureMap->mUpdateDisabled = 1;
    const char *wipePath = "wipe/captureon.dat";
    paths = gEncountWipeNames;
    name = paths.mNames[mKind];
    mCamera.mProjectionMode = CAMERA_PROJECTION_ORTHO;
    mCamera.mAspectOrTop = 125;
    mCamera.mBottom = -6019;
    mCamera.mFovSinOrLeft = 0;
    mCamera.mFovCosOrRight = 0x2000;
    SetVec(&cameraPos, 0, 0, 256);
    SetCameraPosition(&mCamera, &cameraPos);
    SetVec(&viewDir, 0, 0, -255);
    viewDirCopy.x = viewDir.x;
    viewDirCopy.y = viewDir.y;
    viewDirCopy.z = viewDir.z;
    CopyVec(&mCamera.mLookAt, &viewDirCopy);
    SetVec(&upDir, 0, 256, 0);
    upDirCopy.x = upDir.x;
    upDirCopy.y = upDir.y;
    upDirCopy.z = upDir.z;
    CopyVec(&mCamera.mUpVector, &upDirCopy);
    InitFile(&encFile);
    OpenCompressibleFile(&encFile, name);
    fileSize = GetFileDataSize(&encFile);
    mEncountFile = (u8 *) AllocBlock(fileSize);
    ReadFileData(&encFile, mEncountFile, 0);
    DC_FlushRange(mEncountFile, fileSize);
    data = mEncountFile;
    ClearDataFile(&encData);
    LoadDataFileData(&encData, data, fileSize);
    charDesc = FindDataFileEntry(&encData, "enc_charObjDesc");
    data = FindDataFileEntry(&encData, "enc_bgObjDesc");
    mBgBillboard = CreateBillboard(gBillboardPool, (ObjDescEntry *) data);
    mBgBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mBgBillboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
    mBgBillboard->mBillboardPos.x = 0x1000;
    mBgBillboard->mBillboardPos.y = -0x1000;
    mBgBillboard->mBillboardPos.z = 0;
    mMirroredBgBillboard = CreateBillboard(gBillboardPool, (ObjDescEntry *) data);
    mMirroredBgBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mMirroredBgBillboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
    mMirroredBgBillboard->mBillboardPos.x = 0x1000;
    mMirroredBgBillboard->mBillboardPos.y = -0x1000;
    mMirroredBgBillboard->mBillboardPos.z = 0;
    mCharBillboard = CreateBillboard(gBillboardPool, (ObjDescEntry *) charDesc);
    mCharBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mCharBillboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
    mCharBillboard->mBillboardPos.x = 0x2600;
    mCharBillboard->mBillboardPos.y = -0x1400;
    mCharBillboard->mBillboardPos.z = 0;
    if (IsFileOpen(&encFile) != FALSE) {
        FS_CloseFile(&encFile);
    }
    InitFile(&wipeFile);
    OpenCompressibleFile(&wipeFile, wipePath);
    fileSize = GetFileDataSize(&wipeFile);
    mCaptureonFile = (u8 *) AllocBlock(fileSize);
    ReadFileData(&wipeFile, mCaptureonFile, 0);
    DC_FlushRange(mCaptureonFile, fileSize);
    data = mCaptureonFile;
    ClearDataFile(&wipeData);
    LoadDataFileData(&wipeData, data, fileSize);
    mStandBillboard = CreateBillboard(gBillboardPool, FindObjDesc(&wipeData, gStandObjDescName));
    mStandBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    mStandBillboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
    mStandBillboard->mBillboardPos.x = 0x1800;
    mStandBillboard->mBillboardPos.y = -0x1000;
    mStandBillboard->mBillboardPos.z = 0;
    if (IsFileOpen(&wipeFile) != FALSE) {
        FS_CloseFile(&wipeFile);
    }
    Map *map = mMap;
    map->mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
    map->mFgmFadeTimer = 30;
}

EncountWipe::~EncountWipe() {
    FreeBillboard(gBillboardPool, mCharBillboard);
    FreeBillboard(gBillboardPool, mStandBillboard);
    FreeBillboard(gBillboardPool, mMirroredBgBillboard);
    FreeBillboard(gBillboardPool, mBgBillboard);
    FreeBlock(mEncountFile);
    FreeBlock(mCaptureonFile);
    SetMapWhiteCover(mMap, FALSE, 0);
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG3_PRIORITY, 2);
    if (mMap->mParams->mSecondBgKind == SECOND_BG_KIND_FRONT) {
        gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, 1);
    }
}

BOOL EncountWipe::IsDone() {
    if (mWipeFrames > 248) {
        return TRUE;
    }
    return FALSE;
}

// Runs one frame of the encount wipe.
void EncountWipe::Update() {
    MapCamera *camera = gMapMgr->mMainCamera;
    if (mWipeFrames == 0) {
        gModeMgr->StartMainScreenFadeToWhite(5);
    } else if (mWipeFrames == 6) {
        gModeMgr->FadeInMainScreen(5);
    }
    if (mWipeFrames == 12) {
        gModeMgr->StartMainScreenFadeToWhite(5);
    } else if (mWipeFrames == 18) {
        gModeMgr->FadeInMainScreen(5);
    }
    if (mWipeFrames == 30) {
        Map *map = mMap;
        SetMapWhiteCover(map, TRUE, 20);
        map = mMap;
        map->mFgmFadeState = MAP_FGM_FADE_STATE_OUT;
        map->mFgmFadeTimer = 20;
        gMenuMgr->mHpGauge.mSlideState = HP_GAUGE_SLIDE_OUT;
        if (gMenuMgr->mCompeTimer.mShowMode != -1) {
            gMenuMgr->mCompeTimer.mState = MENU_COMPE_TIMER_STATE_SLIDE_OUT;
        }
    }
    if (mWipeFrames == 60) {
        Vec3 pos;
        Vec3 mapOrigin = mCaptureMap->mOrigin;
        pos.x = mapOrigin.x;
        pos.y = mapOrigin.y;
        pos.z = mapOrigin.z;
        pos.x = pos.x + 0x11000;
        pos.z = pos.z + 0xc800;
        camera->LookAtPoint(&pos, 0);
        gModeMgr->OpenPlayerCaptureMenu(0);
    }
    if (mWipeFrames >= 110 && mWipeFrames <= 118) {
        s32 stretch = (mWipeFrames - 110) * 480 + 256;
        Billboard *billboard;
        mBgBillboard->mBillboardPos.x = 0x1000;
        mBgBillboard->mBillboardPos.y = -0x1000;
        billboard = mBgBillboard;
        billboard->mScale.x = 0x1000;
        billboard->mScale.y = stretch;
        billboard->mScale.z = 0x1000;
        mBgBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
        mMirroredBgBillboard->mBillboardPos.x = 0x1000;
        mMirroredBgBillboard->mBillboardPos.y = -0x1000;
        billboard = mMirroredBgBillboard;
        billboard->mScale.x = 0x1000;
        billboard->mScale.y = -stretch;
        billboard->mScale.z = 0x1000;
        mMirroredBgBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    }
    if (mWipeFrames >= 138 && mWipeFrames <= 153) {
        mCharBillboard->mBillboardPos.x = ((mWipeFrames - 138) * -17 + 304) << 5;
        mCharBillboard->mBillboardPos.y = -0x1400;
        mCharBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
    } else if (mWipeFrames >= 203 && mWipeFrames <= 218) {
        mCharBillboard->mBillboardPos.x = ((mWipeFrames - 203) * -17 + 48) << 5;
        mCharBillboard->mBillboardPos.y = -0x1400;
    }
    if (mWipeFrames == 218) {
        mBgBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        mMirroredBgBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
        mCharBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    }
    if (mWipeFrames == 218) {
        mStandBillboard->mDrawFlags |= BILLBOARD_FLAG_HIDDEN;
    }
    if (mWipeFrames == 118) {
        ShowMessageWithArgs(4, mTextId, mSpeciesNo, 0, 0, 0);
    } else if (mWipeFrames == 218) {
        CloseMessageWindow(4);
    }
    if (mWipeFrames == 154) {
        gModeMgr->UnloadSoundGroupsFromKind1();
        gModeMgr->LoadKind1SoundGroup(GROUP_CAPTURE_FGM);
        gModeMgr->StopCurrentSoundSeq(0);
        gModeMgr->SetVolumeLimit(127);
        gModeMgr->StartSoundSeqById(mSoundSeqId, 0);
    }
    if (IsDone() == FALSE) {
        if (mWipeFrames >= 30 && mWipeFrames <= 155) {
            InputState *touch = &gInputMgr->mDirectInput;
            s32 pressedKeys = GetPressedKeys(touch);
            if (pressedKeys & GetTouchOrKeyMask(touch)) {
                mConfirmPressed = 1;
            }
        }
        if (mWipeFrames == 155) {
            if (mConfirmPressed != 0) {
                mCharBillboard->mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                mStandBillboard->mDrawFlags &= ~BILLBOARD_FLAG_HIDDEN;
                mStandBillboard->mAnim.mFlags &= ~ANIM_FLAG_PAUSED;
                mWipeFrames = mWipeFrames + 1;
            }
        } else {
            mWipeFrames = mWipeFrames + 1;
        }
    }
}

void EncountWipe::Draw() {
    gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG3_PRIORITY, 2);
    if (mMap->mParams->mSecondBgKind == SECOND_BG_KIND_FRONT) {
        gCallQueue->QueueCallOneArg(QUEUED_CALL_SET_MAIN_BG2_PRIORITY, 2);
    }
    if (mCharBillboard != NULL) {
        AdvanceBillboardAnim(mCharBillboard);
        if (mCharBillboard->mAnim.IsAnimEnding(mCharBillboard->mData)) {
            mCharBillboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
        }
    }
    if (mStandBillboard != NULL) {
        AdvanceBillboardAnim(mStandBillboard);
        if (mStandBillboard->mAnim.IsAnimEnding(mStandBillboard->mData)) {
            mStandBillboard->mAnim.mFlags |= ANIM_FLAG_PAUSED;
        }
    }
    if (mBgBillboard != NULL) {
        AdvanceBillboardAnim(mBgBillboard);
    }
    if (mMirroredBgBillboard != NULL) {
        AdvanceBillboardAnim(mMirroredBgBillboard);
    }
    mCamera.SetupView();
    reg_G3_POLYGON_ATTR = 0x031e00c0;
    if (mCharBillboard != NULL) {
        mCharBillboard->Draw();
    }
    if (mStandBillboard != NULL) {
        mStandBillboard->Draw();
    }
    if (mBgBillboard != NULL) {
        mBgBillboard->Draw();
    }
    if (mMirroredBgBillboard != NULL) {
        mMirroredBgBillboard->Draw();
    }
    mCamera.ReleaseView();
}

ModeField::TPTargetHpgauge::TPTargetHpgauge() {
    SetTouchListed(*this, TRUE);
    mTouchFlags |= TOUCH_TARGET_FLAG_TOUCHABLE;
    mTouchPriority = 1;
    mTouchFlags |= TOUCH_TARGET_FLAG_MENU_KEY;
    mTouchShape = TOUCH_SHAPE_CUSTOM;
}

ModeField::TPTargetHpgauge::~TPTargetHpgauge() {}

BOOL ModeField::TPTargetHpgauge::ContainsPoint(s32 touchX, s32 touchY) {
    return IsPointOnHpGaugeDisk(&gMenuMgr->mHpGauge, touchX, touchY);
}

BOOL ModeField::TPTargetHpgauge::TryTouch(s32 playerIndex, s32 mode) {
    if (mode == 0) {
        s32 result;
        Player *playerCharacter = GetPlayerCharacter(&gGameData->mParties[playerIndex]);
        if (playerCharacter == NULL) {
            result = 0;
        } else {
            result = IsMenuOpenAllowed(playerCharacter);
        }
        if (result == 0) {
            return FALSE;
        }
        return gModeMgr->RequestMenuOpen(playerIndex, TRUE);
    }
    return FALSE;
}

void ModeField::StartDrag(s32 index) {
    mTouchLines[index].mDragging = 1;
    mTouchLines[index].mDragLocked = 0;
    mTouchLines[index].mHoldTimer = 16;
}

void ModeField::SetHoldAfterDrag(s32 playerIndex, u8 holdAfterDrag) {
    mTouchLines[playerIndex].mHoldAfterDrag = holdAfterDrag;
}

void ModeField::StopDrag(s32 playerIndex) {
    mTouchLines[playerIndex].mDragging = 0;
}

void ModeField::FinishDrag(s32 playerIndex) {
    mTouchLines[playerIndex].mDragging = 0;
}

void ModeField::SetDragLocked(s32 playerIndex, BOOL isLocked) {
    mTouchLines[playerIndex].mDragLocked = isLocked;
}

void ModeField::SetDragStartPoint(s32 playerIndex, Vec3 *point) {
    if (mTouchLines[playerIndex].mDragLocked == 0) {
        mTouchLines[playerIndex].mStartPos.x = point->x;
        mTouchLines[playerIndex].mStartPos.y = point->y;
        mTouchLines[playerIndex].mStartPos.z = point->z;
    }
}

void ModeField::SetDragEndPoint(s32 playerIndex, Vec3 *point) {
    if (mTouchLines[playerIndex].mDragLocked == 0) {
        mTouchLines[playerIndex].mEndPos.x = point->x;
        mTouchLines[playerIndex].mEndPos.y = point->y;
        mTouchLines[playerIndex].mEndPos.z = point->z;
    }
}

void ModeField::DrawDrag(s32 playerIndex) {
    mTouchLines[playerIndex].Draw();
}

void ModeField::NopAfterPlayerTouch(s32 player) {}

void ModeField::SetDragHidden(s32 playerIndex, BOOL isHidden) {
    mTouchLines[playerIndex].mHidden = isHidden;
}

void ModeField::SetRestartScript(s32 playerIndex) {
    if (mPlayers[playerIndex] != NULL) {
        mPlayers[playerIndex]->SetRestartScript();
    }
}

BOOL ModeField::IsHealDone(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        if (player->mHealAmount == 0) {
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}

void ModeField::AddHealAmount(s32 playerIndex, s32 amount, bool showsEffect) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->mHealAmount += amount;
        player->mHealShowsEffect = showsEffect;
    }
}

BOOL ModeField::IsMenuSaveEnabled() {
    return mMenuSaveEnabled;
}

void ModeField::SetMenuSaveEnabled(bool enabled) {
    mMenuSaveEnabled = enabled;
}

void ModeField::SetMessageCharacter(Character *character) {
    SetCharacterHandle(&mMessageCharacter, character);
}

void ModeField::SetMessagesDisabled(bool disabled) {
    mMessagesDisabled = disabled;
}

void ModeField::SetTouchDragDisabled(bool disabled) {
    mTouchDragDisabled = disabled;
}

void ModeField::SetMenuOpenMode(s32 openMode) {
    mMenuOpenMode = openMode;
}

void ModeField::RequestStaffroll(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->mStaffrollRequested = 1;
    }
}

void ModeField::RequestHelpDone(s32 playerIndex) {
    FieldPlayer *player = mPlayers[playerIndex];
    if (player != NULL) {
        player->mHelpDoneRequested = 1;
    }
}

s32 ModeField::GetBaseSoundSeqId() {
    return mBaseSoundSeqId;
}

s32 ModeField::GetSoundSeqId() {
    return mCurrentSoundSeqId;
}

void ModeField::SetCaptureBlockScript(s32 playerIndex, s32 scriptId) {
    mPlayers[playerIndex]->mCaptureBlockScriptId = scriptId;
}

void ModeField::SetMenuCloseScript(s32 playerIndex, s32 scriptId) {
    mPlayers[playerIndex]->mMenuCloseScriptId = scriptId;
}

s32 ModeField::GetDelayedScript(s32 playerIndex) {
    return mPlayers[playerIndex]->mDelayedScriptId;
}

void ModeField::SetDelayedScript(s32 playerIndex, s32 scriptId, s32 delayFrames) {
    FieldPlayer *player = mPlayers[playerIndex];
    player->mDelayedScriptTimer = delayFrames;
    player->mDelayedScriptId = scriptId;
}

s32 ModeField::GetIdleScript(s32 playerIndex) {
    return mPlayers[playerIndex]->mIdleScriptId;
}

void ModeField::SetIdleScript(s32 playerIndex, s32 scriptId, s32 delayFrames, bool cancelsOnMove) {
    FieldPlayer *player = mPlayers[playerIndex];
    player->mIdleScriptTimer = player->mIdleScriptDelay = delayFrames;
    player->mIdleScriptId = scriptId;
    player->mCancelsIdleScript = cancelsOnMove;
}

s32 ModeField::GetCaptureEndScript(s32 playerIndex) {
    return mPlayers[playerIndex]->mCaptureEndScriptId;
}

void ModeField::SetCaptureEndScript(s32 playerIndex, s32 scriptId, bool keepsScript) {
    FieldPlayer *player = mPlayers[playerIndex];
    player->mCaptureEndScriptId = scriptId;
    player->mKeepsCaptureEndScript = keepsScript;
}

void ModeField::RequestEffects(s32 playerIndex, s32 effectCount) {
    FieldPlayer *player = mPlayers[playerIndex];
    player->mEffectRequested = 1;
    player->mEffectCount = effectCount;
}

void ModeField::RequestItem(s32 playerIndex, s32 itemKind) {
    FieldPlayer *player = mPlayers[playerIndex];
    player->mItemRequested = 1;
    player->mItemKind = itemKind;
}

void ModeField::RequestMissionClearTelop(s32 playerIndex, BOOL requested) {
    mPlayers[playerIndex]->RequestMissionClearTelop(requested);
}

BOOL ModeField::IsTelopDone(s32 playerIndex) {
    return mPlayers[playerIndex]->IsTelopDone();
}

void ModeField::RequestTelop(s32 playerIndex, s32 telopCode) {
    mPlayers[playerIndex]->RequestTelop(telopCode);
}

CompeResult *ModeField::GetCompeResult(s32 playerIndex) {
    return &mPlayers[playerIndex]->mCompeResult;
}

BOOL ModeField::IsTrialRequested(s32 playerIndex) {
    return mPlayers[playerIndex]->mTrialRequested;
}

TrialResult *ModeField::GetTrialResult(s32 playerIndex) {
    return &mPlayers[playerIndex]->mTrialResult;
}

BOOL ModeField::IsDraggingOrHelping() {
    return mPlayers[0]->IsDraggingOrHelping();
}

BOOL ModeField::IsCaptureRequested(s32 playerIndex) {
    return mPlayers[playerIndex]->mCaptureRequested;
}

CaptureResults *ModeField::GetCaptureResult(s32 playerIndex) {
    return &mPlayers[playerIndex]->mCaptureResults;
}

void ModeField::RequestExit() {
    mExitRequested = 1;
}

BOOL ModeField::SetEnabledFlag4(BOOL enabled) {
    return mPlayers[0]->SetEnabledFlag4(enabled);
}

BOOL ModeField::SetEnabledFlag2(BOOL enabled) {
    return mPlayers[0]->SetEnabledFlag2(enabled);
}

BOOL ModeField::SetEnabledFlag1(BOOL enabled) {
    return mPlayers[0]->SetEnabledFlag1(enabled);
}

void ModeField::ResetCameraToPlayer(s32 playerIndex, s32 frames) {
    mPlayers[playerIndex]->ResetCameraToPlayer(frames);
}

MapCamera *ModeField::GetCamera(s32 playerIndex) {
    return mPlayers[playerIndex]->mCamera;
}

BOOL ModeField::IsIdle(s32 playerIndex) {
    return mPlayers[playerIndex]->IsIdle();
}

void ModeField::UnfreezeMap() {
    mMapFrozen = mMapUpdateFrozen = 0;
}

void ModeField::FreezeMapUpdate() {
    mMapFrozen = 0;
    mMapUpdateFrozen = 1;
}

void ModeField::FreezeMap() {
    mMapFrozen = 1;
    mMapUpdateFrozen = 0;
}
