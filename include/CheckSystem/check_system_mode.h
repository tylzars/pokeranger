#pragma once

#include "types.h"

#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Graphics/bg_list.h"
#include "Menu/menu_screens.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Graphics/bg.h"
#include "Message/message_text_mgr.h"
#include "Message/message_window.h"

struct PixelByte;

class ModeCheckSystemInit : public Mode {
public:
    ModeCheckSystemInit();
    virtual ~ModeCheckSystemInit();
};

// Mode that reads the two save blocks and rewrites bad ones with defaults (a bad first block redoes both)
class ModeCheckSystem : public ModeCheckSystemInit {
public:
    ModeCheckSystem();
    void LoadSaveBlackBg();
    virtual ~ModeCheckSystem();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();

    /* 0034 */ CommonData mSaveCommonData;
    /* 2640 */ SaveData mSaveData1;
    /* 5714 */ s32 mSaveResult;
    /* 5718 */ BgMgr mBgMgr;
    /* 5768 */ FontHolder mFont;
    /* 576c */ MessageTextMgr mMessages;
    /* 579c */ MessageWindowMgr mWindowMgr;
    /* 5808 */ MessageWindow *mMessageWindow;
    /* 580c */ u8 mScreenMap[0x800];
    /* 600c */ void *mSaveBlackFile;
    /* 6010 */ Bg mSaveBlackBg;
    /* 6038 */ u32 mUnk_6038;
    /* 603c */ PixelByte *mBeaconDownloadWork;
    /* 6040 */ void *mUnk_6040;
    /* 6044 */ u16 mState;
    /* 6046 */ u8 mDelayTimer;
};

class ModeCheckSystem;

void ModeCheckSystemVBlank();

extern ModeCheckSystem *gModeCheckSystem;
