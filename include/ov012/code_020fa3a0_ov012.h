#pragma once

#include "types.h"

#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_0202c330.h"
#include "main/code_0206fd84.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#include "main/code_02097f4c.h"
#include "main/code_02098a3c.h"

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
