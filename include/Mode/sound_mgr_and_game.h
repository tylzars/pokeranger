#pragma once

#include "Input/touch_and_keys.h"
#include "types.h"
#include "Runtime/hsn_templates.h"
#include "Sound/sound_mgr.h"
#include "Menu/menu_screens.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Mode/mode_mgr_classes.h"
#include "Graphics/vblank_interrupt.h"

struct StreamSound;

struct Game {
    Game();
    ~Game();

    /* 00000 */ SoundMgr *mSound;
    /* 00004 */ HSN::Controller mController;
    /* 0000c */ InputMgr mInputMgr;
    /* 000cc */ ModeMgr mModeMgr;
    /* 146d8 */ StreamSound *mStreamSound;
    /* 146dc */ void (*mResetCallback)();
    /* 146e0 */ void *mUnk_146e0;
    /* 146e4 */ u32 mSwapBuffersBit0;
    /* 146e8 */ u32 mSwapBuffersBit1;
};

extern "C" void StopDmaSendPxiThenWaitForReset(u32 resetParameter);
extern "C" void VBlankIntrWait();
