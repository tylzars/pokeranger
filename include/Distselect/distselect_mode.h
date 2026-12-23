#pragma once

#include "types.h"
#include "Graphics/screen_fade.h"
#include "Effect/effect_base.h"
#include "Effect/polygon_effect_spawn_and_list.h"

class EffectFadeBase : public EffectBase {
public:
    EffectFadeBase();
    virtual ~EffectFadeBase();
    virtual void Update();
    virtual void AdvanceEffect();
    virtual void DrawEffect();

    /* 2b6 */ u16 mFadeTimer;
    /* 2b8 */ u16 mFadeFrameCount;
    /* 2ba */ u8 mFadeIn;
};

#include "Camera/camera.h"
#include "Graphics/color_fade_class.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "File/data_file_cache_class.h"
#include "Graphics/zsort_and_polygon_attr.h"
#include "Message/message_window.h"
#include "Graphics/bg_list.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Message/message_text_mgr.h"
#include "Menu/menu_screens.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Graphics/bg.h"
#include "Sound/fgm_handle_class.h"

void ModeDistselectVBlank();

class DistselectPlayer : public EffectFadeBase {
public:
    DistselectPlayer(BOOL isHeroine);
    virtual ~DistselectPlayer();
    virtual void Update();
    virtual void DrawEffect();
    void UpdateColorFade();
    void StartShrink();
    void UpdateShrink();
    void StartMove(s32 moveKind);
    void UpdateMove();

    /* 2bb */ u8 pad_2bb[0x1];
    /* 2bc */ ObjDescEntry *mStandDesc;
    /* 2c0 */ ColorFade mColorFade;
    /* 2d4 */ Vec3 mTargetPos;
    /* 2e0 */ s32 mMoveTimer;
    /* 2e4 */ BOOL mIsHeroine;
    /* 2e8 */ s32 mShrinkPerFrame;
    /* 2ec */ u8 mShrinking;
    /* 2ed */ u8 mShrinkTimer;
};

// ModeDistselect::mState
#define DISTSELECT_STATE_START 0
#define DISTSELECT_STATE_FADE_IN 1
#define DISTSELECT_STATE_CHOOSE 2
#define DISTSELECT_STATE_MOVE_WAIT 3
#define DISTSELECT_STATE_ASK 4
#define DISTSELECT_STATE_CANCEL 5
#define DISTSELECT_STATE_CONFIRM 6
#define DISTSELECT_STATE_FADE_OUT 7
#define DISTSELECT_STATE_LEAVE 8
class ModeDistselectInit : public Mode {
public:
    ModeDistselectInit();
};

class ModeDistselect : public ModeDistselectInit {
public:
    ModeDistselect();
    virtual ~ModeDistselect();
    virtual FactoryBase *UpdateMode();
    virtual void DrawMode();
    s32 GetPromptButton(s32 x, s32 y);

    /* 0034 */ DataFileCache mDataFileCache;
    /* 003c */ ZSortCamera mCamera;
    /* 009c */ HSN::FgmHandle mFgmHandle;
    /* 00ac */ SaveData mSaveData;
    /* 3180 */ BgMgr mBgMgr;
    /* 31d0 */ FontHolder mFont;
    /* 31d4 */ ModeMessageArgs mMessageArgs;
    /* 3200 */ MessageTextMgr mMessages;
    /* 3230 */ MessageWindowMgr mWindowMgr;
    /* 329c */ MessageWindow *mMessageWindow;
    /* 32a0 */ u8 mScreenMap[0x800];
    /* 3aa0 */ void *mCharmakeBackFile;
    /* 3aa4 */ Bg mCharmakeBackBg;
    /* 3acc */ BillboardPool mBillboardPool;
    /* 90d4 */ DistselectPlayer mHeroIcon;
    /* 93c4 */ DistselectPlayer mHeroineIcon;
    /* 96b4 */ MenuIconGroup mPromptButtons;
    /* 9724 */ s32 mBrightness;
    /* 9728 */ u8 mState;
};
