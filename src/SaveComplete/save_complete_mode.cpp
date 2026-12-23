#include "SaveComplete/save_complete_mode.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Input/input_key_getters.h"
#include "Save/play_stats_get.h"
#include "Save/game_data.h"
#include "Menu/menu_screens.h"
#include "Mode/mode_mgr_classes.h"
#include "Mode/mode_bank.h"
#include "Graphics/screen_fade.h"
#include "Memory/region_ranges.h"
#include "Memory/range_allocator_global.h"
#include "Message/message_window.h"
#include "Message/message_window_show_close.h"
#include "Graphics/call_queue.h"
#include "Graphics/vblank_interrupt.h"
#include "registers.h"
#include "Message/msg_window_and_mgr.h"
#include "Player/player_data.h"
#include "Mission/mission_data_and_triggers.h"
#include "Memory/range_allocator.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Player/player_states_and_movement.h"
#include "Script/script_commands.h"
#include "Mode/game.h"
#include "Memory/region_allocator_global.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Sound/sound_mgr.h"

inline SaveDialog::~SaveDialog() {}

inline BOOL Error::Update() {
    mShownFrames++;
    if (mShownFrames > ERROR_FRAME_COUNT) {
        return TRUE;
    }
    return FALSE;
}

inline BOOL RengerNet::Update() {
    if ((mMessage.mMessage->mWindow->mWindowFlags & MESSAGE_WINDOW_HIDDEN) > 0) {
        return TRUE;
    }
    return FALSE;
}

ModeSaveCompleteInit::ModeSaveCompleteInit() {
    QueueClearVideoMemory(*this);
    SetBgBank(*this, 1);
    SetObjBank(*this, 2);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 0, 1);
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 4;
    reg_G2_BG1OFS = 0;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 1;
    reg_G2_BG1CNT = reg_G2_BG1CNT & ~3;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
}

ModeSaveComplete::ModeSaveComplete() : mUnk_34(0), mUnk_38(0) {
    GameData *saveCopy;
    GameData *gameData;
    mCurrentState = NULL;
    mSaveBuffer = (GameData *) ::operator new((sizeof(GameDataCopy) + sizeof(SaveDataCopy)));
    saveCopy = mSaveBuffer;
    gameData = gGameData;
    *(GameDataCopy *) saveCopy = *(GameDataCopy *) gameData;
    *(SaveDataCopy *) &saveCopy->mSaveData = *(SaveDataCopy *) &gameData->mSaveData;
    DC_FlushRange(&mSaveBuffer, (sizeof(GameDataCopy) + sizeof(SaveDataCopy)));
    FadeInMainScreen(1);
    FadeInSubScreen(1);
    SetRegionRanges(gRegionAllocator, 0x4000, 0x8000, 0xc000, 0x10000, 0, 0, 0, 0);
    ResetRanges(gRangeAllocator);
}

ModeSaveComplete::~ModeSaveComplete() {
    SetIntrHandler(1, NULL);
    ::operator delete(mSaveBuffer);
}

// TRUE once no prompt icon is left; A or the yes icon confirms, B or the no icon cancels.
BOOL ConfirmPrompt::UpdateConfirmPrompt() {
    u32 pressed;
    u8 icon;
    UpdateMenuIcons(&mPromptButtons);
    pressed = GetPressedKeys(&gInputMgr->mInput);
    if (IsAnyMenuIconOpen(&mPromptButtons) != FALSE && (pressed & (KEY_A | KEY_B | KEY_TOUCH)) != 0) {
        icon = GetTouchedMenuIcon(&mPromptButtons, gInputMgr->mInput.mTouchX, gInputMgr->mInput.mTouchY);
        if ((icon == MENU_ICON_KIND_YES && (pressed & KEY_TOUCH) != 0) || (pressed & KEY_A) != 0) {
            mConfirmed = TRUE;
            mFgmHandle.Play(SE_TAP_A);
            CloseMenuIcons(&mPromptButtons, MENU_ICON_KIND_YES, MENU_ICON_STATE_RETURN_RELEASE,
                           MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
        } else if ((icon == MENU_ICON_KIND_NO && (pressed & KEY_TOUCH) != 0) || (pressed & KEY_B) != 0) {
            mConfirmed = FALSE;
            mFgmHandle.Play(SE_TAPCANCEL);
            CloseMenuIcons(&mPromptButtons, MENU_ICON_KIND_NO, MENU_ICON_STATE_RETURN_RELEASE,
                           MENU_ICON_STATE_RETURN_RELEASE, 2, 10, 5);
        }
    }
    if (IsAnyMenuIconUsed(&mPromptButtons) == FALSE) {
        return TRUE;
    }
    return FALSE;
}

BOOL SaveDialog::Update() {
    BOOL answered = mPrompt.UpdateConfirmPrompt();
    if (mAnsweredFrames == 60) {
        reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x100;
    }
    if (mAnsweredFrames == 0) {
        if (answered != FALSE) {
            mAnsweredFrames++;
            if (mMessage.mMessage != NULL) {
                delete mMessage.mMessage;
                mMessage.mMessage = NULL;
            }
        }
    } else {
        mAnsweredFrames++;
        if (mAnsweredFrames > SAVE_DIALOG_CLOSE_FRAME_COUNT) {
            return TRUE;
        }
        return FALSE;
    }
    return FALSE;
}

BOOL Saving::Update() {
    if (mSaveFrames == SAVING_WRITE_FRAME) {
        DC_FlushRange(mSaveBuffer, sizeof(GameDataCopy));
        if (WriteSaveFile(gSaveFileMgr, mSaveBuffer, sizeof(GameDataCopy), 0, FALSE) == SAVE_FILE_RESULT_OK) {
            s32 result;
            DC_FlushRange(&mSaveBuffer->mSaveData, sizeof(SaveDataCopy));
            result = WriteSaveFile(gSaveFileMgr, &mSaveBuffer->mSaveData, sizeof(SaveDataCopy), 1, FALSE);
            if (result != 0 && result != 6) {
                mFailed = TRUE;
            }
        } else {
            mFailed = TRUE;
        }
    } else if (mSaveFrames > SAVING_WRITE_FRAME) {
        if (mFailed == FALSE) {
            if (mSaveRequestsDone == FALSE) {
                u32 requestResult = AdvanceSaveRequests(gSaveFileMgr);
                if (requestResult != SAVE_FILE_RESULT_PENDING) {
                    if (requestResult != SAVE_FILE_RESULT_OK) {
                        mFailed = TRUE;
                        return TRUE;
                    }
                    mSaveRequestsDone = TRUE;
                }
            }
        } else {
            return TRUE;
        }
        if (mSaveFrames == 0x15e) {
            gModeMgr->StopCurrentSoundSeq(0);
        }
    }
    mSaveFrames++;
    if (mSaveFrames > SAVING_FRAME_COUNT) {
        return TRUE;
    }
    return FALSE;
}

// Whether the save starts by asking with a dialog.
BOOL ShouldShowSaveDialog() {
    if (gGameData->mSaveDataLoaded == 0) {
        return FALSE;
    }
    if (GetStat(gPlayStats, 0x11000013) <= 1) {
        return TRUE;
    }
    return FALSE;
}

SaveDialog::SaveDialog(s32 textId) : mAnsweredFrames(0), mMessage(textId) {}

inline BOOL State::Update() {
    return TRUE;
}

static inline void ShowSaveMessage(SaveMessage *message, s32 textId) {
    message->mWindow = NULL;
    {
        SaveMessageWindowPointer window(ShowMessageWithArgs(1, textId, 0, 0, 0, 0));
        message->SetWindow(window.Detach());
    }
    SetupMessageWindowBg(message->mWindow, 1);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1300;
    message->mWindow->mWindowFlags = message->mWindow->mWindowFlags & ~MESSAGE_WINDOW_STOPPED;
}

inline Saving::Saving(GameData *saveBuffer) : mFailed(FALSE), mSaveRequestsDone(FALSE), mSaveFrames(0) {
    SaveMessage *message = &mMessage;
    ShowSaveMessage(message, 0x012e0003);
    mSaveBuffer = saveBuffer;
    gModeMgr->StartSoundSeqById(SOUND_SEQ_ID(GROUP_JINGLE, SEQ_SAVE_BRIDGE), 0);
}

inline Error::Error(s32 textId) : mShownFrames(0) {
    SaveMessage *message = &mMessage;
    ShowSaveMessage(message, textId);
}

inline RengerNet::RengerNet() : mUnk_04(0), mMessage(0x012e008c) {}

inline SaveDialog2::SaveDialog2(s32 textId) : SaveDialog(textId) {}

inline SaveDialog1::SaveDialog1(s32 textId) : SaveDialog(textId) {}

inline SaveDialog0::SaveDialog0(s32 textId) : SaveDialog(textId) {}

// Walks the steps after the staff roll: the Ranger Net unlock, save dialogs and saving.
FactoryBase *ModeSaveComplete::UpdateMode() {
    UpdateMessageWindows(gMessageWindowMgr);
    if (mCurrentState == NULL) {
        if (IsRengerNetUnlocked(gGameData) == FALSE) {
            mCurrentState = new RengerNet();
            UnlockDeliveryMission(gGameData, 0x103a);
            SetRengerNetUnlocked(gGameData, TRUE);
            GameData *game = gGameData;
            GameData *buffer = mSaveBuffer;
            *(GameDataCopy *) buffer = *(GameDataCopy *) game;
            *(SaveDataCopy *) &buffer->mSaveData = *(SaveDataCopy *) &game->mSaveData;
        } else if (ShouldShowSaveDialog() != FALSE) {
            mCurrentState = new SaveDialog0(0x012e001d);
        } else {
            mCurrentState = new Saving(mSaveBuffer);
        }
    }
    if (mCurrentState->Update() != FALSE) {
        if (dynamic_cast<RengerNet *>(mCurrentState) != NULL) {
            delete mCurrentState;
            if (ShouldShowSaveDialog() != FALSE) {
                mCurrentState = new SaveDialog0(0x012e001d);
            } else {
                mCurrentState = new Saving(mSaveBuffer);
            }
        } else if (dynamic_cast<SaveDialog0 *>(mCurrentState) != NULL) {
            u8 confirmed = dynamic_cast<SaveDialog0 *>(mCurrentState)->mPrompt.mConfirmed;
            delete mCurrentState;
            if (confirmed != FALSE) {
                mCurrentState = new SaveDialog1(0x012e008e);
            } else {
                mCurrentState = new SaveDialog2(0x012e008f);
            }
        } else if (dynamic_cast<SaveDialog1 *>(mCurrentState) != NULL) {
            u8 confirmed = dynamic_cast<SaveDialog1 *>(mCurrentState)->mPrompt.mConfirmed;
            delete mCurrentState;
            if (confirmed != FALSE) {
                mCurrentState = new Saving(mSaveBuffer);
            } else {
                mCurrentState = new SaveDialog2(0x012e008f);
            }
        } else if (dynamic_cast<SaveDialog2 *>(mCurrentState) != NULL) {
            // Every refusal leads here, which leaves for the title or starts the prompts over.
            u8 confirmed = dynamic_cast<SaveDialog2 *>(mCurrentState)->mPrompt.mConfirmed;
            delete mCurrentState;
            if (confirmed != FALSE) {
                return gFactoryModeTitle;
            }
            mCurrentState = new SaveDialog0(0x012e001d);
        } else if (dynamic_cast<Saving *>(mCurrentState) != NULL) {
            u8 failed = dynamic_cast<Saving *>(mCurrentState)->mFailed;
            delete mCurrentState;
            if (failed != FALSE) {
                mCurrentState = new Error(0x012e0069);
            } else {
                return gFactoryModeTitle;
            }
        } else if (dynamic_cast<Error *>(mCurrentState) != NULL) {
            delete mCurrentState;
            return gFactoryModeTitle;
        }
    }
    return NULL;
}

void ModeSaveComplete::DrawMode() {
    reg_G3_POLYGON_ATTR = 0x1f00c0;
    reg_G3_COLOR = 0;
    reg_G3_BEGIN_VTXS = 1;
    reg_G3_VTX_16 = 0xf000f000;
    reg_G3_VTX_16 = 0;
    reg_G3_VTX_XY = 0xf0001000;
    reg_G3_VTX_XY = 0x10001000;
    reg_G3_VTX_XY = 0x1000f000;
    reg_G3_END_VTXS = 0;
}

inline Saving::~Saving() {
    gModeMgr->StopCurrentSoundSeq(0);
}
