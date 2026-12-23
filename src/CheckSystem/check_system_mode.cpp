#include "CheckSystem/check_system_mode.h"
#include "Memory/region_ranges.h"
#include "Memory/range_allocator_global.h"
#include "Mode/mode_mgr_classes.h"
#include "Sound/mode_sound_load.h"
#include "Mode/mode_bank.h"
#include "Message/msg_window_and_mgr.h"
#include "Message/message_window.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Graphics/vblank_interrupt.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Camera/camera.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "vertical_and_horizontal_blank_interrupts.h"
#include "overlay_load_start_and_unload.h"
#include "registers.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Memory/range_allocator.h"
#include "Graphics/bg_list.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Graphics/bg.h"
#include "Menu/menu_screens.h"
#include "Mode/capture_request_and_factory_calls.h"
#include "Message/message_bitmap_class.h"
#include "Script/script_commands.h"
#include "Memory/region_allocator_global.h"
#include "Wireless/wireless_link_and_beacon.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Graphics/screen_fade.h"
#include "Message/message_window_show_close.h"
#include "File/cartridge_data_read.h"
#include "types.h"
#include "Mode/game.h"
#include "File/compressible_file_open.h"
#include "File/compressible_file.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_load.h"
#include "Graphics/bg_init.h"
#include "Graphics/bg_external_screen_map.h"
#include "Graphics/bg_sizes_set.h"
#include "Graphics/bg_setup.h"
#include "Sound/sound_mgr.h"
#include "file_open_read_and_seek.h"

extern "C" char SDK_OVERLAY_OV015_ID[];
#define CHECK_STATE_STOPPED 0
#define CHECK_STATE_READ_DATA0 1
#define CHECK_STATE_WAIT_DATA0 2
#define CHECK_STATE_SHOW_ERROR0 3
#define CHECK_STATE_CLOSE_ERROR0 4
#define CHECK_STATE_REWRITE_DATA0 5
#define CHECK_STATE_WAIT_WRITE0 6
#define CHECK_STATE_READ_DATA1 7
#define CHECK_STATE_WAIT_DATA1 8
#define CHECK_STATE_SHOW_ERROR1 9
#define CHECK_STATE_CLOSE_ERROR1 10
#define CHECK_STATE_REWRITE_DATA1 11
#define CHECK_STATE_WAIT_WRITE1 12
#define CHECK_STATE_WRITE_FAILED 13
#define CHECK_STATE_LEAVE 15
#define CHECK_STATE_STOP_BEACON 16

#pragma thumb on

ModeCheckSystem *gModeCheckSystem;

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = NULL;
}

void ModeCheckSystemVBlank() {
    IRQ_CHECK_FLAGS |= 1;
}

inline ModeCheckSystemInit::~ModeCheckSystemInit() {}

ModeCheckSystemInit::ModeCheckSystemInit() {
    FS_LoadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
    DC_FlushAll();
    IC_InvalidateAll();
    QueueClearVideoMemory(*this);
    SetSubBgBank(*this, 4);
    SetBgBank(*this, 8);
    SetObjBank(*this, 0x60);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0xa00;
    reg_GXS_DB_DISPCNT = reg_GXS_DB_DISPCNT & 0xffffe0ff;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x8008;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 1;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x218;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    SetRegionRangesEx(gRegionAllocator, 0x4000, 0x8000, 0x8000, 0x10000, 0x10000, 0x18000, 0x18000, 0x20000, 0x4000,
                      0x8000, 0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    ResetRanges(gRangeAllocator);
    SetIntrHandler(1, ModeCheckSystemVBlank);
    EnableIntrWithVBlank(1);
    GX_VBlankIntr(1);
    u16 oldIme = reg_OS_IME;
    reg_OS_IME = 1;
}

ModeCheckSystem::ModeCheckSystem() : mMessageWindow(0), mSaveBlackFile(0), mSaveBlackBg(0) {
    mUnk_6038 = 0;
    mBeaconDownloadWork = NULL;
    mUnk_6040 = NULL;
    mState = CHECK_STATE_READ_DATA0;
    mDelayTimer = 0;
    LoadSaveBlackBg();
    mBeaconDownloadWork = new PixelByte[GetBeaconDownloadWorkSize()];
    mUnk_6040 = AllocBlock(0xf000);
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind1SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind1SoundGroup(GROUP_SYSTEM);
    gModeCheckSystem = this;
}

ModeCheckSystem::~ModeCheckSystem() {
    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
        delete mMessageWindow;
    }
    if (mBeaconDownloadWork != NULL) {
        FreeBlock(mBeaconDownloadWork);
    }
    if (mUnk_6040 != NULL) {
        FreeBlock(mUnk_6040);
    }
    if (mSaveBlackFile != NULL) {
        FreeBlock(mSaveBlackFile);
    }
    SetIntrHandler(1, NULL);
    DC_FlushAll();
    IC_InvalidateAll();
    FS_UnloadOverlay(0, (s32) SDK_OVERLAY_OV015_ID);
}

#pragma thumb on

// Runs every frame at start-up: reads both parts of the save and rebuilds a damaged one.
FactoryBase *ModeCheckSystem::UpdateMode() {
    UpdateMessageWindows(&mWindowMgr);
    switch (mState) {
        // First the common data, then the game data.
        case CHECK_STATE_READ_DATA0:
            mSaveResult = ReadSaveFile(gSaveFileMgr, &mSaveCommonData, sizeof(CommonData), 0);
            switch (mSaveResult) {
                case SAVE_FILE_RESULT_OK:
                case SAVE_FILE_RESULT_PENDING:
                    mState = CHECK_STATE_WAIT_DATA0;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    mState = CHECK_STATE_SHOW_ERROR0;
                    FadeInMainScreen(30);
                    break;
                // Nothing to read: start with fresh data.
                default:
                    InitCommonData(&mSaveCommonData);
                    InitSaveData(&mSaveData1);
                    SetCommonData(gGameData, &mSaveCommonData);
                    ApplySaveData(gGameData, &mSaveData1);
                    mState = CHECK_STATE_LEAVE;
                    break;
            }
            break;
        case CHECK_STATE_WAIT_DATA0:
            mSaveResult = AdvanceSaveRequests(gSaveFileMgr);
            switch (mSaveResult) {
                case SAVE_FILE_RESULT_OK:
                    SetCommonData(gGameData, &mSaveCommonData);
                    mState = CHECK_STATE_READ_DATA1;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    mState = CHECK_STATE_SHOW_ERROR0;
                    FadeInMainScreen(30);
                    break;
            }
            break;
        case CHECK_STATE_SHOW_ERROR0:
            if (IsMainScreenFadeDone() != FALSE) {
                switch (mSaveResult) {
                    case SAVE_FILE_RESULT_FAILED:
                    case SAVE_FILE_RESULT_BAD_DATA:
                        mMessageWindow = ShowMessageWithArgs(6, 0x12e0064, 0, 0, 0, 0);
                        mState = CHECK_STATE_CLOSE_ERROR0;
                        break;
                    // One kind of failure stops here with reset turned off.
                    case SAVE_FILE_RESULT_UNREADABLE:
                        gModeMgr->mResetEnabled = 0;
                        mMessageWindow = ShowMessageWithArgs(6, 0x12e0066, 0, 0, 0, 0);
                        mState = CHECK_STATE_STOPPED;
                        break;
                }
            }
            break;
        case CHECK_STATE_CLOSE_ERROR0:
            if (IsMessageWindowBusy(6) == FALSE) {
                CloseMessageWindow(6);
                mState = CHECK_STATE_REWRITE_DATA0;
                mDelayTimer = 2;
            }
            break;
        // Show the second message after a short wait, then write fresh common data over the bad copy.
        case CHECK_STATE_REWRITE_DATA0:
            if (mDelayTimer != 0) {
                mDelayTimer = mDelayTimer - 1;
                if (mDelayTimer == 0) {
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                        delete mMessageWindow;
                    }
                    mMessageWindow = ShowMessageWithArgs(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 result;
                InitCommonData(&mSaveCommonData);
                SetCommonData(gGameData, &mSaveCommonData);
                result = WriteSaveFile(gSaveFileMgr, &mSaveCommonData, sizeof(CommonData), 0, 0);
                switch (result) {
                    case SAVE_FILE_RESULT_FAILED:
                    case SAVE_FILE_RESULT_UNREADABLE:
                    case SAVE_FILE_RESULT_BAD_DATA:
                        mState = CHECK_STATE_WRITE_FAILED;
                        break;
                    default:
                        mState = CHECK_STATE_WAIT_WRITE0;
                        break;
                }
            }
            break;
        case CHECK_STATE_WAIT_WRITE0: {
            s32 result = AdvanceSaveRequests(gSaveFileMgr);
            // Fresh common data is followed by fresh game data.
            if (result == SAVE_FILE_RESULT_OK) {
                InitSaveData(&mSaveData1);
                ApplySaveData(gGameData, &mSaveData1);
                result = WriteSaveFile(gSaveFileMgr, &mSaveData1, 0x30d4, 1, 0);
                mState = CHECK_STATE_WAIT_WRITE1;
            }
            switch (result) {
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    mState = CHECK_STATE_WRITE_FAILED;
                    break;
            }
            break;
        }
        case CHECK_STATE_READ_DATA1:
            gGameData->mSaveDataLoaded = 0;
            mSaveResult = ReadSaveFile(gSaveFileMgr, &mSaveData1, 0x30d4, 1);
            switch (mSaveResult) {
                case SAVE_FILE_RESULT_OK:
                case SAVE_FILE_RESULT_PENDING:
                    mState = CHECK_STATE_WAIT_DATA1;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    mState = CHECK_STATE_SHOW_ERROR1;
                    FadeInMainScreen(30);
                    break;
                default:
                    InitSaveData(&mSaveData1);
                    ApplySaveData(gGameData, &mSaveData1);
                    mState = CHECK_STATE_LEAVE;
                    break;
            }
            break;
        case CHECK_STATE_WAIT_DATA1:
            mSaveResult = AdvanceSaveRequests(gSaveFileMgr);
            switch (mSaveResult) {
                case SAVE_FILE_RESULT_OK:
                    ApplySaveData(gGameData, &mSaveData1);
                    gGameData->mSaveDataLoaded = 1;
                    mState = CHECK_STATE_LEAVE;
                    break;
                case SAVE_FILE_RESULT_FAILED:
                case SAVE_FILE_RESULT_UNREADABLE:
                case SAVE_FILE_RESULT_BAD_DATA:
                    mState = CHECK_STATE_SHOW_ERROR1;
                    FadeInMainScreen(30);
                    break;
            }
            break;
        case CHECK_STATE_SHOW_ERROR1:
            if (IsMainScreenFadeDone() != FALSE) {
                switch (mSaveResult) {
                    case SAVE_FILE_RESULT_FAILED:
                    case SAVE_FILE_RESULT_BAD_DATA:
                        mMessageWindow = ShowMessageWithArgs(6, 0x12e0064, 0, 0, 0, 0);
                        mState = CHECK_STATE_CLOSE_ERROR1;
                        break;
                    case SAVE_FILE_RESULT_UNREADABLE:
                        gModeMgr->mResetEnabled = 0;
                        mMessageWindow = ShowMessageWithArgs(6, 0x12e0066, 0, 0, 0, 0);
                        mState = CHECK_STATE_STOPPED;
                        break;
                }
            }
            break;
        case CHECK_STATE_CLOSE_ERROR1:
            if (IsMessageWindowBusy(6) == FALSE) {
                CloseMessageWindow(6);
                mState = CHECK_STATE_REWRITE_DATA1;
                mDelayTimer = 2;
            }
            break;
        // The same for the game data alone.
        case CHECK_STATE_REWRITE_DATA1:
            if (mDelayTimer != 0) {
                mDelayTimer = mDelayTimer - 1;
                if (mDelayTimer == 0) {
                    if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                        delete mMessageWindow;
                    }
                    mMessageWindow = ShowMessageWithArgs(6, 0x12e0067, 0, 0, 0, 0);
                }
            } else {
                s32 result;
                InitSaveData(&mSaveData1);
                ApplySaveData(gGameData, &mSaveData1);
                result = WriteSaveFile(gSaveFileMgr, &mSaveData1, 0x30d4, 1, 0);
                switch (result) {
                    case SAVE_FILE_RESULT_FAILED:
                    case SAVE_FILE_RESULT_UNREADABLE:
                    case SAVE_FILE_RESULT_BAD_DATA:
                        mState = CHECK_STATE_WRITE_FAILED;
                        break;
                    default:
                        mState = CHECK_STATE_WAIT_WRITE0;
                        break;
                }
                mState = CHECK_STATE_WAIT_WRITE1;
            }
            break;
        case CHECK_STATE_WAIT_WRITE1:
            if (IsMessageWindowBusy(6) == FALSE) {
                switch (AdvanceSaveRequests(gSaveFileMgr)) {
                    case SAVE_FILE_RESULT_OK:
                        StartMainScreenFadeToWhite(30);
                        mState = CHECK_STATE_LEAVE;
                        break;
                    case SAVE_FILE_RESULT_FAILED:
                    case SAVE_FILE_RESULT_UNREADABLE:
                    case SAVE_FILE_RESULT_BAD_DATA:
                        mState = CHECK_STATE_WRITE_FAILED;
                        break;
                }
            }
            break;
        case CHECK_STATE_WRITE_FAILED:
            if (IsMessageWindowAdded(gMessageWindowMgr, mMessageWindow) != FALSE) {
                delete mMessageWindow;
            }
            mMessageWindow = ShowMessageWithArgs(6, 0x12e0069, 0, 0, 0, 0);
            mState = CHECK_STATE_STOPPED;
            break;
        // A cartridge with data on it leads to the connection screen instead of the usual start.
        case CHECK_STATE_LEAVE:
            if (IsMainScreenFadeDone() != FALSE) {
                if (GetCartridgeDataSize() != 0) {
                    return gFactoryModeCommu;
                }
                return gFactoryModeCopyright;
            }
            break;
        // These two wait for a beacon download to stop before moving on.
        case CHECK_STATE_STOP_BEACON:
            if (mDelayTimer != 0) {
                if (mUnk_6038 == 2) {
                    gGameData->mUnk_56e0 = 1;
                    StopBeaconDownload();
                    mState = 17;
                }
                mDelayTimer = mDelayTimer - 1;
            } else {
                StopBeaconDownload();
                mState = 17;
            }
            break;
        case 17:
            if (mUnk_6038 - 4 <= 2) {
                gModeMgr->mSleepEnabled = 1;
                gModeMgr->mResetEnabled = 1;
                return gFactoryModeCopyright;
            }
            break;
    }
    return NULL;
}

#pragma thumb off
#pragma thumb on

#pragma thumb on

void ModeCheckSystem::LoadSaveBlackBg() {
    DataFile pack;
    CompressibleFile file;
    ClearDataFile(&pack);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/menu_saveblack.dat");
    if (mSaveBlackFile == NULL) {
        mSaveBlackFile = AllocBlock(GetFileBufferSize(&file, 1));
    }
    ReadFileData(&file, mSaveBlackFile, 0);
    DC_FlushRange(mSaveBlackFile, GetFileDataSize(&file));
    LoadDataFileData(&pack, mSaveBlackFile, GetFileDataSize(&file));
    BgDesc *bgDesc = (BgDesc *) GetDataFileEntry(&pack, 0);
    SetBgScreenEntryCount(&mSaveBlackBg, 0x400);
    SetBgScreenMap(&mSaveBlackBg, mScreenMap);
    InitBg(&mSaveBlackBg, 3, 0x4000, 64, 0x400);
    SetupBg(&mSaveBlackBg, bgDesc, 3, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeCheckSystem::DrawMode() {}
