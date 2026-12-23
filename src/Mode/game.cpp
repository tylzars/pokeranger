#include "Mode/game.h"
#include "Mode/game_construct.h"
#include "Mode/sound_mgr_and_game.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Memory/new_and_block_alloc.h"
#include "Sound/sound_mgr.h"
#include "Trial/trial.h"
#include "Mode/mode_mgr_classes.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Mode/game_main_loop.h"
#include "Memory/initialize_class_and_arena_heap.h"
#include "Runtime/hsn_templates.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Memory/new_and_delete.h"
#include "touch_panel_calibration_and_sampling.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Input/touch_and_keys.h"
#include "Player/player_states_and_movement.h"
#include "Script/script_commands.h"
#include "Graphics/screen_fade.h"

Game::Game() : mController(), mInputMgr(), mModeMgr() {
    mResetCallback = NULL;
    u32 heapStart = (u32) AllocBlock(0x6df60);
    heapStart = heapStart + (0x40 - (heapStart & 0x3f));
    mSound = new SoundMgr((void *) heapStart, 0x6df40);
    LoadSoundArchive(mSound, (const u8 *) "tycho.sad");
    mStreamSound = new StreamSound;
    gModeMgr->ResetSoundGroups();
    CreateModeFactories(gModeMgr);
    mSwapBuffersBit0 = 1;
    mSwapBuffersBit1 = 0;
}

ArenaHeap *gArenaHeaps;
s32 *gUnusedVBlankWord;
HSN::Initialize *gInitialize;
HeapMgr *gHeapMgr;
HSN::MainLoop<Game> *gMainLoop;
HSN::ControllerStd *gController;

Game::~Game() {
    delete mSound;
    FreeBlock(mUnk_146e0);
}

BOOL UpdateGameSystem(Game *system) {
    u16 input[6];
    u16 *copy;
    gController->UpdateController();
    input[2] = gController->mHeldKeys;
    input[0] = GetTouchSamplerX(&gController->mTouchSampler);
    input[1] = GetTouchSamplerY(&gController->mTouchSampler);
    if (IsTouchSamplerTouching(&gController->mTouchSampler) != FALSE) {
        input[2] |= KEY_TOUCH;
    } else {
        input[2] &= ~KEY_TOUCH;
    }
    copy = &input[3];
    copy[0] = 0;
    copy[1] = 0;
    copy[2] = 0;
    input[3] = input[0];
    input[4] = input[1];
    input[5] = input[2];
    UpdateDemoPen(gInputMgr);
    UpdateInputStates(gInputMgr,
                      INPUT_UPDATE_MAIN | INPUT_UPDATE_PLAYERS | INPUT_UPDATE_CAPTURE_LINE | INPUT_UPDATE_DIRECT, input,
                      &input[3]);
    gModeMgr->Update();
    return FALSE;
}

void Mode::DrawMode() {}

void DrawGameSystem(Game *system) {
    if (system->mModeMgr.mCurrentMode != NULL) {
        system->mModeMgr.mCurrentMode->DrawMode();
    }
    system->mModeMgr.DrawScreenFades();
}

BOOL IsResetAllowed(Game *system) {
    if (gSaveFileMgr != NULL) {
        if (AdvanceSaveRequests(gSaveFileMgr) == SAVE_FILE_RESULT_PENDING) {
            return FALSE;
        }
    }
    if (system->mModeMgr.mResetEnabled == 0) {
        return FALSE;
    }
    return TRUE;
}

BOOL IsSleepAllowed(Game *system) {
    if (gSaveFileMgr != NULL) {
        if (AdvanceSaveRequests(gSaveFileMgr) == SAVE_FILE_RESULT_PENDING) {
            return FALSE;
        }
    }
    if (system->mModeMgr.mSleepEnabled == 0) {
        return FALSE;
    }
    return TRUE;
}
