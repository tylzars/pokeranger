#include "main/code_02001418.h"
#include "main/code_020015a4.h"
#include "main/code_02001184.h"
#include "main/code_02001650.h"
#include "main/code_02006e80.h"
#include "main/code_020b20e8.h"
#include "main/code_020b7ce0.h"
#include "main/code_020a604c.h"
#include "main/code_0201dba4.h"
#include "main/code_0201f150.h"
#include "main/code_020346f0.h"
#include "main/code_02000b88.h"
#include "main/code_02000f90.h"
#include "main/hsn.h"
#include "main/code_02001afc.h"
#include "main/code_020b20b0.h"
#include "touch_panel_sampling.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_020b27dc.h"
#include "main/code_02007bc4.h"
#include "main/code_0209b2f0.h"
#include "main/code_0201f8d4.h"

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
s32 *data_020f186c;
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
