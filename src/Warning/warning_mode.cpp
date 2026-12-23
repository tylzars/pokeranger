#include "Warning/warning_mode.h"
#include "Script/script_commands.h"
#include "Sound/stream_and_waza_sound.h"
#include "Trial/trial.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "registers.h"
#include "Warning/warning_title_anim.h"
#include "Mode/mode_mgr_classes.h"
#include "Graphics/screen_fade.h"
#include "Menu/menu_screens.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "background_sprite_and_palette_loading.h"
#include "display_mode_and_brightness.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Mission/mission_data_and_triggers.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Player/player_states_and_movement.h"
#include "File/file_init_and_open.h"
#include "File/file_system_and_microphone.h"
#include "Character/character_mgr.h"
#include "Sound/mode_sound_load.h"
#include "Map/map.h"
#include "Input/touch_and_keys.h"
#include "Runtime/array_template_methods.h"
#include "Mode/game.h"
#include "File/compressible_file.h"
#include "program_exit_and_flush_all.h"
#include "memory_copy_fill_and_search.h"
#include "formatted_print_to_buffer_and_stream.h"
#include "Sound/sound_mgr.h"
#include "Runtime/memory_clear.h"
#include "Runtime/array_templates.h"
#include "Character/script_control_and_microphone.h"

// Third page: held for 270 frames, faded to white and finished after 300.
inline BOOL State2::Update() {
    mShownFrames++;
    if (mShownFrames == 270) {
        gModeMgr->StartMainScreenFadeToWhite(30);
        gModeMgr->StartSubScreenFadeToWhite(30);
    }
    return mShownFrames > 300;
}

// Second page: fades out on a press or after 3600 frames, not before 90.
inline BOOL State1::Update() {
    if (mFadeOutFrames == 0) {
        mShownFrames++;
        if (mShownFrames > 120 && ((mShownFrames / 30) & 1)) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (mShownFrames > 90 && (mShownFrames > 0xe10 || gController->mPressedKeys != 0)) {
            mFadeOutFrames = 1;
            gModeMgr->StartSubScreenFadeToWhite(30);
        }
    } else {
        mFadeOutFrames++;
        if (mFadeOutFrames > 30) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

// First page: a window blinks until a press, then the sub screen fades out.
inline BOOL State0::Update() {
    if (mFadeOutFrames == 0) {
        mShownFrames++;
        if ((mShownFrames / 30) & 1) {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
        } else {
            reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
        }
        if (gController->mPressedKeys != 0) {
            mFadeOutFrames = 1;
            gModeMgr->StartSubScreenFadeToWhite(30);
        }
    } else {
        mFadeOutFrames++;
        if (mFadeOutFrames > 30) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

inline State0::State0() : mShownFrames(0), mFadeOutFrames(0) {
    VBlankIntrWait();
    reg_G2S_DB_BG0OFS = 0xaa0000;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x20;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0x5d67;
}

inline State1::State1() : mShownFrames(0), mFadeOutFrames(0) {
    VBlankIntrWait();
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    reg_G2S_DB_BG0OFS = 0;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 0x20;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 1;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0xa0b4;
    gModeMgr->FadeInSubScreen(30);
}

inline State2::State2() : mShownFrames(0) {
    VBlankIntrWait();
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    reg_G2S_DB_BG0OFS = 0x840000;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffff1fff) | 0x2000;
    reg_G2S_DB_WININ = (reg_G2S_DB_WININ & ~0x3f) | 1;
    reg_G2S_DB_WINOUT = (reg_G2S_DB_WINOUT & ~0x3f) | 0x20;
    reg_G2S_DB_WIN0H = 0xff;
    reg_G2S_DB_WIN0V = 0x3c82;
    gModeMgr->FadeInSubScreen(30);
}

struct WarningTitleAnimRef {
    WarningTitleAnim *mAnim;
};

struct WarningTitleAnimPointer {
    WarningTitleAnimPointer(WarningTitleAnim *anim) : mAnim(anim) {}
    ~WarningTitleAnimPointer() {
        delete mAnim;
    }
    WarningTitleAnimRef Detach() {
        WarningTitleAnim *anim = mAnim;
        mAnim = NULL;
        WarningTitleAnimRef ref;
        ref.mAnim = anim;
        return ref;
    }

    WarningTitleAnim *mAnim;
};

static inline void SetWarningTitleAnim(ModeWarning *mode, WarningTitleAnimRef result) {
    WarningTitleAnim *title = result.mAnim;
    WarningTitleAnim *previous = mode->mTitleAnim;
    if (previous != result.mAnim) {
        delete previous;
        mode->mTitleAnim = title;
    }
}

// Loads the warning picture onto the sub screen and starts the title animation on the main one.
ModeWarning::ModeWarning() {
    State0 *state;
    CompressibleFile charsFile;
    CompressibleFile paletteFile;
    CompressibleFile screenFile;
    mTitleAnim = NULL;
    state = new State0;
    mCurrentState = state;
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    QueueClearVideoMemory(*this);
    SetSubBgBank(*this, 4);
    SetTexBank(*this, 3);
    SetTexPlttBank(*this, 0x70);
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x8084;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x100;
    VBlankIntrWait();
    InitAndOpenFile(&charsFile, "/title/warning_c.dat");
    {
        ZeroedTable<u8> chars((GetFileDataSize(&charsFile) + 15) & ~15);
        ReadFileData(&charsFile, chars.mItems, 0);
        DC_FlushRange(chars.mItems, chars.mCount);
        LoadBG0CharSub(chars.mItems, 0, chars.mCount);
    }
    if (IsFileOpen(&charsFile) != FALSE) {
        FS_CloseFile(&charsFile);
    }
    InitAndOpenFile(&paletteFile, "/title/warning_p.dat");
    {
        ZeroedTable<u8> palette((GetFileDataSize(&paletteFile) + 15) & ~15);
        ReadFileData(&paletteFile, palette.mItems, 0);
        DC_FlushRange(palette.mItems, palette.mCount);
        GXS_LoadBGPltt(palette.mItems, 0, palette.mCount);
    }
    if (IsFileOpen(&paletteFile) != FALSE) {
        FS_CloseFile(&paletteFile);
    }
    InitAndOpenFile(&screenFile, "/title/warning_s.dat");
    {
        ZeroedTable<u8> screenMap((GetFileDataSize(&screenFile) + 15) & ~15);
        ReadFileData(&screenFile, screenMap.mItems, 0);
        DC_FlushRange(screenMap.mItems, screenMap.mCount);
        LoadBG0ScrSub(screenMap.mItems, 0, screenMap.mCount);
    }
    if (IsFileOpen(&screenFile) != FALSE) {
        FS_CloseFile(&screenFile);
    }
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind0SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind0SoundGroup(GROUP_SYSTEM);
    gModeMgr->LoadKind1SoundGroup(GROUP_FIELD_FGM);
    gModeMgr->LoadKind3SoundGroup(GROUP_TITLE);
    {
        WarningTitleAnimPointer titleAnim(new WarningTitleAnim);
        SetWarningTitleAnim(this, titleAnim.Detach());
    }
    gModeMgr->FadeInMainScreen(30);
    gModeMgr->FadeInSubScreen(30);
}

ModeWarning::~ModeWarning() {
    VBlankIntrWait();
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
    reg_G2S_DB_BG0OFS = 0;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffff1fff;
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, 0x20, 0);
    if (mCurrentState != NULL) {
        delete mCurrentState;
    }
    delete mTitleAnim;
}

// Steps the three pages in turn, then asks for the next mode; the title picture runs beside them.
FactoryBase *ModeWarning::UpdateMode() {
    if (mCurrentState->Update()) {
        if (dynamic_cast<State0 *>(mCurrentState)) {
            delete mCurrentState;
            mCurrentState = new State1;
        } else if (dynamic_cast<State1 *>(mCurrentState)) {
            delete mCurrentState;
            mCurrentState = new State2;
        } else if (dynamic_cast<State2 *>(mCurrentState)) {
            return gFactoryModeCopyright;
        }
    }
    mTitleAnim->Update();
    return NULL;
}

void ModeWarning::DrawMode() {
    mTitleAnim->Draw();
}
