#include "Dictionary/dictionary_mode.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Sound/sound_mgr.h"
#include "Message/menu_font_load.h"
#include "Mode/mode_bank.h"
#include "Mode/mode_mgr_classes.h"
#include "Memory/region_ranges.h"
#include "Memory/range_allocator_global.h"
#include "Save/game_data.h"
#include "File/data_file_cache_instance.h"
#include "File/data_file_cache_sweep.h"
#include "Graphics/vblank_interrupt.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file.h"
#include "File/compressible_file_open.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Graphics/texture_vram_mgr.h"
#include "Graphics/call_queue.h"
#include "Graphics/bg_sizes_set.h"
#include "Graphics/bg_external_screen_map.h"
#include "Graphics/bg_init.h"
#include "Graphics/bg_setup.h"
#include "color_blend_and_background_affine.h"
#include "geometry_engine_reset_and_state.h"
#include "geometry_rotation_and_camera_matrices.h"
#include "display_mode_and_brightness.h"
#include "file_open_read_and_seek.h"
#include "processor_copy_and_fill_loops.h"
#include "registers.h"
#include "Player/player_data.h"
#include "Memory/range_allocator.h"
#include "Map/map.h"
#include "Yakumono/yakumono_state_update.h"
#include "Script/script_threads.h"
#include "Player/player_states_and_movement.h"
#include "Script/script_commands.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Memory/region_allocator_global.h"
#include "Mode/sound_mgr_and_game.h"
#include "Message/message_text_mgr.h"
#include "Graphics/bg_list.h"
#include "Graphics/screen_fade.h"
#include "Sprite/obj_park.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Sprite/obj.h"
#include "Sprite/obj_set_desc.h"
#include "File/file_init_and_open.h"
#include "Message/text_printer.h"
#include "Graphics/bg_chars_block.h"
#include "Memory/region_block_offset.h"
#include "Input/input_key_getters.h"
#include "background_sprite_and_palette_loading.h"
#include "Input/input_mgr_and_random_player_id.h"
#define DICTIONARY_STATE_LIST 0
#define DICTIONARY_STATE_DETAIL1 1
#define DICTIONARY_STATE_DETAIL2 2
#define DICTIONARY_STATE_DETAIL3 3
#define DICTIONARY_STEP_SETUP 0
#define DICTIONARY_STEP_FADE_IN 1
#define DICTIONARY_STEP_INPUT 2
#define DICTIONARY_STEP_PICKED 3
#define DICTIONARY_STEP_TO_DETAIL 4
#define DICTIONARY_STEP_LEAVE 5
#define DICTIONARY_STEP_WAIT_LEAVE 6

inline BgMgrBase::~BgMgrBase() {}

inline BgMgr::~BgMgr() {
    gBgMgr = NULL;
}

static const char *gDictionarySubBgNames[66] = {"mainmenu/ziten_hyousi_BG.dat", "mainmenu/ziten_BG.dat"};

#pragma thumb on

// Returns the shared font holder, loading the menu font into it if it holds none.
static inline FontHolder *LoadDictionaryFont() {
    FontHolder *font;
    font = LoadFont(0);
    return font;
}

void ModeDictionaryVBlank() {
    IRQ_CHECK_FLAGS |= 1;
}

// Sets up video memory, both screens, sounds and music for the dictionary.
ModeDictionaryInit::ModeDictionaryInit() {
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 3);
    SetSubBgBank(*this, 4);
    SetBgBank(*this, 8);
    SetTexPlttBank(*this, 0x10);
    SetObjBank(*this, 0x60);
    SetSubObjBank(*this, 0x100);
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_SET_MAIN_DISPLAY_MODE, 1, 0, 1);
    GXS_SetGraphicsMode(0);
    reg_GX_DISPCNT = reg_GX_DISPCNT & 0xffffe0ff;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcffd) | 2;
    reg_G3X_DISP3DCNT = (reg_G3X_DISP3DCNT & 0xffffcfff) | 0x10;
    G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
    reg_G3_VIEWPORT = 0xbfff0000;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 8;
    reg_G2_BG1OFS = 0;
    reg_G2_BG1CNT &= ~3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x10c;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 1;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x214;
    reg_G2_BG3OFS = 0;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x108;
    reg_G2S_DB_BG1OFS = 0;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 1;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x20c;
    reg_G2S_DB_BG2OFS = 0;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & ~3) | 2;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x410;
    reg_G2S_DB_BG3OFS = 0;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & ~3) | 3;
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffcfffef) | 0x10;
    ResetVramHeaps(gTextureVramMgr, 0x20000, 0x10000);
    SetRegionRangesEx(gRegionAllocator, 0x4000, 0x8000, 0x8000, 0xc000, 0xc000, 0x14000, 0x14000, 0x1c000, 0x4000,
                      0x8000, 0x8000, 0xc000, 0xc000, 0x10000, 0x10000, 0x18000);
    ResetRanges(gRangeAllocator);
    gModeMgr->ResetSoundGroups();
    gModeMgr->LoadKind1SoundGroup(GROUP_COMMON);
    gModeMgr->LoadKind1SoundGroup(GROUP_SYSTEM);
    StartSoundSeqById(SOUND_SEQ_ID(GROUP_CHARACTER, SEQ_CHARACTER), 30);
    SetIntrHandler(1, ModeDictionaryVBlank);
}

// Lists the entries the player has unlocked and loads the list screen.
ModeDictionary::ModeDictionary()
    : mRangerDict1File(0), mRangerDict2File(0), mRangerDict3File(0), mZitenTXFile(0), mSubBgFile(0), mRangerDict1Bg(0),
      mPageBg(0), mSubTextBg(0), mSubBg(0), mRowButtonFile(0), mUnreadMarkFile(0), mBackButtonFile(0),
      mZitenFrameFile(0), mZitenICNFile(0), mRowButtonDesc(0), mUnreadMarkDesc(0), mBackButtonDesc(0),
      mZitenFrameDesc(0), mZitenICNDesc(0), mBackButton(0), mZitenFrameObj(0), mZitenICNObj(0), mScrollBar(5) {
    s32 i;
    mParamFile = NULL;
    mParamTable = NULL;
    mEntryCount = 0;
    mTappedRow = -1;
    mState = DICTIONARY_STATE_LIST;
    mStep = DICTIONARY_STEP_SETUP;
    mEntryIndex = 0;
    mScroll = 0;
    mScrolling = FALSE;
    for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
        mRowButtons[i] = NULL;
        mUnreadMarks[i] = NULL;
    }
    MI_CpuFill8(mEntryIds, 0, DICTIONARY_ENTRY_COUNT);
    for (i = 0; i < DICTIONARY_ENTRY_COUNT; i++) {
        if (IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != FALSE ||
            IsDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != FALSE) {
            mEntryIds[mEntryCount++] = i + 1;
        }
    }
    LoadParams();
    LoadSubBgs();
    LoadMainBgs();
    LoadListObjs();
    LoadZitenObjs();
}

// Frees the buttons, marks and every file the dictionary loaded.
ModeDictionary::~ModeDictionary() {
    s32 i;
    WhitePaletteCursorObj *button;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    reg_G2_BG2OFS = 0;
    for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
        button = mRowButtons[i];
        if (button != NULL) {
            delete button;
            mRowButtons[i] = NULL;
        }
        if (mUnreadMarks[i] != NULL) {
            delete mUnreadMarks[i];
            mUnreadMarks[i] = NULL;
        }
    }
    button = mBackButton;
    if (button != NULL) {
        delete button;
    }
    if (mZitenFrameObj != NULL) {
        delete mZitenFrameObj;
    }
    if (mZitenICNObj != NULL) {
        delete mZitenICNObj;
    }
    if (mRowButtonFile != NULL) {
        FreeBlock(mRowButtonFile);
    }
    if (mUnreadMarkFile != NULL) {
        FreeBlock(mUnreadMarkFile);
    }
    if (mBackButtonFile != NULL) {
        FreeBlock(mBackButtonFile);
    }
    if (mZitenFrameFile != NULL) {
        FreeBlock(mZitenFrameFile);
    }
    if (mZitenICNFile != NULL) {
        FreeBlock(mZitenICNFile);
    }
    if (mRangerDict1File != NULL) {
        FreeBlock(mRangerDict1File);
    }
    if (mRangerDict2File != NULL) {
        FreeBlock(mRangerDict2File);
    }
    if (mRangerDict3File != NULL) {
        FreeBlock(mRangerDict3File);
    }
    if (mZitenTXFile != NULL) {
        FreeBlock(mZitenTXFile);
    }
    if (mSubBgFile != NULL) {
        FreeBlock(mSubBgFile);
    }
    if (mParamFile != NULL) {
        FreeBlock(mParamFile);
    }
    RemoveUnusedDataFiles(GetDataFileCache());
    SetIntrHandler(1, NULL);
}

FactoryBase *ModeDictionary::UpdateMode() {
    u16 touchX = gInputMgr->mInput.mTouchX;
    u16 touchY = gInputMgr->mInput.mTouchY;
    switch (mState) {
        case DICTIONARY_STATE_LIST:
            return UpdateList(touchX, touchY);
        case DICTIONARY_STATE_DETAIL1:
            return UpdateDetailState1();
        case DICTIONARY_STATE_DETAIL2:
            return UpdateDetailState2();
        case DICTIONARY_STATE_DETAIL3:
            return UpdateDetailState3();
        default:
            return NULL;
    }
}

void ModeDictionary::DrawMode() {}

void ModeDictionary::LoadParams() {
    DataFile pack;
    CompressibleFile file;
    if (mParamTable == NULL) {
        ClearDataFile(&pack);
        InitFile(&file);
        OpenCompressibleFile(&file, "mainmenu/dictionary_csv.dat");
        if (mParamFile == NULL) {
            mParamFile = AllocBlock(GetFileBufferSize(&file, 1));
        }
        ReadFileData(&file, mParamFile, 0);
        DC_FlushRange(mParamFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mParamFile, GetFileDataSize(&file));
        mParamTable = (DictionaryEntry *) FindDataFileEntry(&pack, "dictionary_param");
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
    }
}

void ModeDictionary::LoadSubBgs() {
    DataFile pack;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&pack);
    InitFile(&file);
    OpenCompressibleFile(&file, "mainmenu/ziten_TX.dat");
    mZitenTXFile = AllocBlock(GetFileBufferSize(&file, 1));
    ReadFileData(&file, mZitenTXFile, 0);
    DC_FlushRange(mZitenTXFile, GetFileDataSize(&file));
    LoadDataFileData(&pack, mZitenTXFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) FindDataFileEntry(&pack, "ziten_TXDesc");
    bgDesc->mChars->mSize = 0x40;
    SetBgScreenEntryCount(&mSubTextBg, 0x400);
    SetBgScreenMap(&mSubTextBg, &mSubTextScreenMap);
    InitBg(&mSubTextBg, 5, 0x2000, 0x20, 0x400);
    SetupBg(&mSubTextBg, bgDesc, 5, 0, 0);
    LoadSubBgByIndex(0u);
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & 0xffffe0ff) | 0x1600;
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

// Loads the main screen backgrounds, reading only the files not yet held.
void ModeDictionary::LoadMainBgs() {
    DataFile pack;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&pack);
    InitFile(&file);
    if (mRangerDict1File == NULL) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict1.dat");
        mRangerDict1File = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRangerDict1File, 0);
        DC_FlushRange(mRangerDict1File, GetFileDataSize(&file));
        LoadDataFileData(&pack, mRangerDict1File, GetFileDataSize(&file));
        bgDesc = (BgDesc *) FindDataFileEntry(&pack, "menu_rangerdict1Desc");
        bgDesc->mChars->mSize = 0x4c0;
        SetBgScreenEntryCount(&mRangerDict1Bg, 0x400);
        SetBgScreenMap(&mRangerDict1Bg, &mRangerDict1ScreenMap);
        InitBg(&mRangerDict1Bg, 1, 0x4000, 0x40, 0x400);
        SetupBg(&mRangerDict1Bg, bgDesc, 1, 0, 0);
        PrintTitle();
    }
    if (mRangerDict2File == NULL) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict2.dat");
        mRangerDict2File = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRangerDict2File, 0);
        DC_FlushRange(mRangerDict2File, GetFileDataSize(&file));
        LoadDataFileData(&pack, mRangerDict2File, GetFileDataSize(&file));
        mListBgDesc = (BgDesc *) FindDataFileEntry(&pack, "menu_rangerdict2Desc");
    }
    if (mRangerDict3File == NULL) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict3.dat");
        mRangerDict3File = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRangerDict3File, 0);
        DC_FlushRange(mRangerDict3File, GetFileDataSize(&file));
        LoadDataFileData(&pack, mRangerDict3File, GetFileDataSize(&file));
        mDetailBgDesc = (BgDesc *) FindDataFileEntry(&pack, "menu_rangerdict3Desc");
        mDetailBgDesc->mChars->mSize = 0;
    }
    SetBgScreenEntryCount(&mPageBg, 0x400);
    SetBgScreenMap(&mPageBg, &mPageScreenMap);
    InitBg(&mPageBg, 2, 0x4000, 0x20, 0x400);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeDictionary::SetupListPage() {
    SetupBg(&mPageBg, mListBgDesc, 2, 0, 0);
    if (gGameData->mKeyLayout == 0) {
        reg_G2_BG2OFS = 212;
    } else {
        reg_G2_BG2OFS = 0;
    }
}

void ModeDictionary::SetupDetailPage() {
    SetupBg(&mPageBg, mDetailBgDesc, 2, 0, 0);
    reg_G2_BG2OFS = 0;
    PrintBody(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mBodyTextId));
}

void ModeDictionary::LoadSubBgByIndex(u32 index) {
    DataFile pack;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&pack);
    InitFile(&file);
    if (mSubBgFile == NULL) {
        mSubBgFile = AllocBlock(0x4000);
    }
    OpenCompressibleFile(&file, gDictionarySubBgNames[index]);
    ReadFileData(&file, mSubBgFile, 0);
    DC_FlushRange(mSubBgFile, GetFileDataSize(&file));
    LoadDataFileData(&pack, mSubBgFile, GetFileDataSize(&file));
    bgDesc = (BgDesc *) GetDataFileEntry(&pack, 0);
    SetBgScreenEntryCount(&mSubBg, 0x400);
    SetBgScreenMap(&mSubBg, &mSubBgScreenMap);
    InitBg(&mSubBg, 6, 0x4000, 0x20, 0x400);
    SetupBg(&mSubBg, bgDesc, 6, 0, 0);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

// Loads the list screen's row buttons, unread marks and back button, creating each only once.
void ModeDictionary::LoadListObjs() {
    DataFile pack;
    CompressibleFile file;
    s32 i;
    s32 buttonX;
    s32 markX;
    WhitePaletteCursorObj *button;
    Obj *mark;
    ClearDataFile(&pack);
    InitFile(&file);
    // The key layout moves the buttons.
    if (gGameData->mKeyLayout == 0) {
        buttonX = 142;
        markX = 22;
    } else {
        buttonX = 115;
        markX = 22;
    }
    if (mRowButtonFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict1.dat");
        mRowButtonFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mRowButtonFile, 0);
        DC_FlushRange(mRowButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mRowButtonFile, GetFileDataSize(&file));
        mRowButtonDesc = FindDataFileEntry(&pack, "standObjDesc");
    }
    if (mRowButtons[0] == NULL) {
        button = new WhitePaletteCursorObj(0x800);
        mRowButtons[0] = button;
        InitCursorObjWithWhitePalette(mRowButtons[0], mRowButtonDesc, 0, 0, 2, 1, 0);
        SetCursorObjPosition(&mRowButtons[0]->mCursorObj, buttonX, 49);
        SetCursorObjAnim(&mRowButtons[0]->mCursorObj, 0);
        SetCursorObjPriority(&mRowButtons[0]->mCursorObj, 3, TRUE);
        SetTouchObjArea(&mRowButtons[0]->mCursorObj, TOUCH_AREA_AT_OBJ, -100, -16, 100, 16);
        mRowButtons[0]->mCursorObj.mTouchEnabled = TRUE;
    }
    for (i = 1; i < DICTIONARY_ROW_COUNT; i++) {
        if (mRowButtons[i] == NULL) {
            button = new WhitePaletteCursorObj(mRowButtons[0]->mCursorObj);
            mRowButtons[i] = button;
            SetCursorObjPosition(&mRowButtons[i]->mCursorObj, buttonX, i * 30 + 49);
            SetCursorObjAnim(&mRowButtons[i]->mCursorObj, i);
            SetCursorObjPriority(&mRowButtons[i]->mCursorObj, 3, TRUE);
            SetTouchObjArea(&mRowButtons[i]->mCursorObj, TOUCH_AREA_AT_OBJ, -100, -16, 100, 16);
            mRowButtons[i]->mCursorObj.mTouchEnabled = TRUE;
        }
    }
    if (mUnreadMarkFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict4.dat");
        mUnreadMarkFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mUnreadMarkFile, 0);
        DC_FlushRange(mUnreadMarkFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mUnreadMarkFile, GetFileDataSize(&file));
        mUnreadMarkDesc = FindDataFileEntry(&pack, "standObjDesc");
    }
    if (mUnreadMarks[0] == NULL) {
        mUnreadMarks[0] = new Obj(0);
        SetObjDesc(mUnreadMarks[0], mUnreadMarkDesc, 1, TRUE);
        SetObjPosition(mUnreadMarks[0], markX, 49);
        SetObjAnim(mUnreadMarks[0], 0);
        SetObjPriority(mUnreadMarks[0], 2);
        SetObjParked(mUnreadMarks[0], TRUE);
    }
    for (i = 1; i < DICTIONARY_ROW_COUNT; i++) {
        if (mUnreadMarks[i] == NULL) {
            mUnreadMarks[i] = new Obj(*mUnreadMarks[0]);
            SetObjPosition(mUnreadMarks[i], markX, i * 30 + 49);
        }
    }
    if (mBackButtonFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict2.dat");
        mBackButtonFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mBackButtonFile, 0);
        DC_FlushRange(mBackButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mBackButtonFile, GetFileDataSize(&file));
        mBackButtonDesc = FindDataFileEntry(&pack, "standObjDesc");
    }
    if (mBackButton == NULL) {
        button = new WhitePaletteCursorObj(0x800);
        mBackButton = button;
        InitCursorObjWithWhitePalette(mBackButton, mBackButtonDesc, 0, 2, 2, 1, 1);
        SetCursorObjPosition(&mBackButton->mCursorObj, 215, 20);
        SetCursorObjAnim(&mBackButton->mCursorObj, 0);
        SetCursorObjPriority(&mBackButton->mCursorObj, 0, TRUE);
        SetTouchObjArea(&mBackButton->mCursorObj, TOUCH_AREA_AT_OBJ, -40, -10, 40, 10);
        mBackButton->mCursorObj.mTouchEnabled = TRUE;
    }
    PrintBackLabel();
    mScrollBar.InitArrows();
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

// Loads the frame and icon that one kind of entry page shows, leaving both parked.
void ModeDictionary::LoadZitenObjs() {
    DataFile pack;
    CompressibleFile file;
    ClearDataFile(&pack);
    InitFile(&file);
    if (mZitenFrameFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/ziten_ICN_frame.dat");
        mZitenFrameFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mZitenFrameFile, 0);
        DC_FlushRange(mZitenFrameFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mZitenFrameFile, GetFileDataSize(&file));
        mZitenFrameDesc = GetDataFileEntry(&pack, 0);
    }
    if (mZitenFrameObj == NULL) {
        mZitenFrameObj = new Obj(32);
        SetObjDesc(mZitenFrameObj, mZitenFrameDesc, 1, TRUE);
        SetObjPosition(mZitenFrameObj, 0x80, 0x60);
        SetObjAnim(mZitenFrameObj, 0);
        SetObjPriority(mZitenFrameObj, 0);
        SetObjParked(mZitenFrameObj, TRUE);
    }
    if (mZitenICNFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/ziten_ICN.dat");
        mZitenICNFile = AllocBlock(GetFileBufferSize(&file, 1));
        ReadFileData(&file, mZitenICNFile, 0);
        DC_FlushRange(mZitenICNFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mZitenICNFile, GetFileDataSize(&file));
        mZitenICNDesc = FindDataFileEntry(&pack, "type1ObjDesc");
    }
    if (mZitenICNObj == NULL) {
        mZitenICNObj = new Obj(96);
        SetObjDesc(mZitenICNObj, mZitenICNDesc, 1, TRUE);
        SetObjPosition(mZitenICNObj, 0x80, 0x60);
        SetObjAnim(mZitenICNObj, 0);
        SetObjPriority(mZitenICNObj, 0);
        SetObjParked(mZitenICNObj, TRUE);
    }
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void ModeDictionary::PrintTitle() {
    FontHolder *font;
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 15, 3, &mTextPixels);
    font = LoadDictionaryFont();
    SetTextFont(&mTextPrinter, font->mFont);
    SetTextColors(&mTextPrinter, 1, 3, 2);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 6);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintTextCentered(&mTextPrinter, GetKindText(gMessageTextMgr, 18, 0xd80001));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1Char(pixels, GetBlockOffset(GetBgCharsBlock(&mRangerDict1Bg)) + 0x4c0, mTextPrinter.mPixelsSize);
}

// Splits an entry's text into lines, prints each on the page and blanks the lines left over.
void ModeDictionary::PrintBody(u16 *text) {
    u16 *lineText;
    s32 line;
    s32 pos;
    s32 length;
    FontHolder *font;
    FontHolder *font2;
    u32 *pixels;
    u32 *pixels2;
    lineText = (u16 *) AllocBlock(40);
    pos = 0;
    length = 0;
    line = 0;
    // A line ends at a newline, at the end of the text or when it is full.
    while (text[pos] != 0 && line < DICTIONARY_BODY_LINE_COUNT) {
        lineText[length++] = text[pos++];
        if (length == DICTIONARY_BODY_LINE_CHARS || text[pos] == '\n' || text[pos] == 0) {
            lineText[length] = 0;
            SetTextBuffer(&mTextPrinter, 25, 2, &mTextPixels);
            font = LoadFont(0);
            SetTextFont(&mTextPrinter, font->mFont);
            // Alternate lines use a different colour.
            if ((line & 1) != 0) {
                SetTextColors(&mTextPrinter, 1, 4, 3);
            } else {
                SetTextColors(&mTextPrinter, 1, 4, 2);
            }
            mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
            SetTextStart(&mTextPrinter, 0, 2);
            SetTextSpacing(&mTextPrinter, 0, 3);
            ClearTextBuffer(&mTextPrinter);
            PrintText(&mTextPrinter, lineText);
            DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
            pixels = mTextPrinter.mPixels;
            LoadBG2Char(pixels, GetBlockOffset(GetBgCharsBlock(&mPageBg)) + line * 0x640, mTextPrinter.mPixelsSize);
            length = 0;
            line++;
            if (text[pos] == '\n') {
                pos++;
            }
        }
    }
    // Draw empty lines to erase what was there.
    lineText[0] = 0;
    for (; line < DICTIONARY_BODY_LINE_COUNT; line++) {
        SetTextBuffer(&mTextPrinter, 25, 2, &mTextPixels);
        font2 = LoadFont(0);
        SetTextFont(&mTextPrinter, font2->mFont);
        if ((line & 1) != 0) {
            SetTextColors(&mTextPrinter, 1, 4, 3);
        } else {
            SetTextColors(&mTextPrinter, 1, 4, 2);
        }
        mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
        SetTextStart(&mTextPrinter, 0, 2);
        SetTextSpacing(&mTextPrinter, 0, 3);
        ClearTextBuffer(&mTextPrinter);
        PrintText(&mTextPrinter, lineText);
        DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
        pixels2 = mTextPrinter.mPixels;
        LoadBG2Char(pixels2, GetBlockOffset(GetBgCharsBlock(&mPageBg)) + line * 0x640, mTextPrinter.mPixelsSize);
    }
    FreeBlock(lineText);
}

void ModeDictionary::PrintSubScreenHeading(u16 *text) {
    FontHolder *font;
    u32 *pixels;
    SetTextBuffer(&mTextPrinter, 23, 4, &mTextPixels);
    font = LoadDictionaryFont();
    SetTextFont(&mTextPrinter, font->mFont);
    SetTextColors(&mTextPrinter, 1, 2, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 2, 3);
    SetTextSpacing(&mTextPrinter, 0, 3);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, text);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    pixels = mTextPrinter.mPixels;
    LoadBG1CharSub(pixels, GetBlockOffset(GetBgCharsBlock(&mSubTextBg)) + 0x40, mTextPrinter.mPixelsSize);
}

void ModeDictionary::PrintBackLabel() {
    FontHolder *font;
    SetTextBuffer(&mTextPrinter, 4, 2, &mBackLabelPixels);
    font = LoadDictionaryFont();
    SetTextFont(&mTextPrinter, font->mFont);
    SetTextColors(&mTextPrinter, 2, 3, 0);
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 2);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, GetKindText(gMessageTextMgr, 18, 0xd80002));
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels,
                                  mBackButton->mCursorObj.mCharsVram->mBlock->mStart + 0x400, mTextPrinter.mPixelsSize);
}

void ModeDictionary::PrintRowName(s32 row, u16 *name) {
    FontHolder *font;
    s32 dest;
    s32 offset;
    SetTextBuffer(&mTextPrinter, 23, 2, &mRowTextPixels[row * 0x170]);
    font = LoadDictionaryFont();
    SetTextFont(&mTextPrinter, font->mFont);
    if ((row & 1) != 0) {
        SetTextColors(&mTextPrinter, 1, 4, 3);
    } else {
        SetTextColors(&mTextPrinter, 1, 4, 2);
    }
    mTextPrinter.mFlags &= ~TEXT_PRINTER_FIXED_WIDTH;
    SetTextStart(&mTextPrinter, 0, 2);
    ClearTextBuffer(&mTextPrinter);
    PrintText(&mTextPrinter, name);
    DC_FlushRange(mTextPrinter.mPixels, mTextPrinter.mPixelsSize);
    if (row != 0) {
        offset = (row * 46 + 88) * 32;
        dest = offset + mRowButtons[0]->mCursorObj.mCharsVram->mBlock->mStart;
    } else {
        dest = mRowButtons[0]->mCursorObj.mCharsVram->mBlock->mStart + 0x580;
    }
    gCallQueue->QueueCallFourArgs(QUEUED_CALL_FUNCTION_THREE_ARGS, GX_LoadOBJ, mTextPrinter.mPixels, dest,
                                  mTextPrinter.mPixelsSize);
}

s32 ModeDictionary::GetTappedRow(s32 touchX, s32 touchY) {
    s32 i;
    s32 row;
    row = -1;
    for (i = 0; i < 5; i++) {
        if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
            if (IsPointInTouchArea(&mRowButtons[(mScroll + i) % DICTIONARY_ROW_COUNT]->mCursorObj, touchX, touchY) !=
                FALSE) {
                row = i;
            }
        }
    }
    return row;
}

BOOL ModeDictionary::IsBackPressed(s32 touchX, s32 touchY) {
    if ((GetPressedKeys(&gInputMgr->mInput) & KEY_TOUCH) != 0) {
        if (IsPointInTouchArea(&mBackButton->mCursorObj, touchX, touchY) != FALSE) {
            return TRUE;
        }
    } else if ((GetPressedKeys(&gInputMgr->mInput) & KEY_B) != 0 ||
               (GetPressedKeys(&gInputMgr->mInput) & KEY_START) != 0) {
        return TRUE;
    }
    return FALSE;
}

// Runs every frame on the dictionary's list: scrolls the rows and opens a tapped entry, marking it read.
FactoryBase *ModeDictionary::UpdateList(s32 touchX, s32 touchY) {
    s32 i;
    s32 rowButton;
    s32 button;
    s32 coord;
    u8 newScroll;
    u8 oldScroll;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            // The row buttons are reused in a ring as the list scrolls.
            rowButton = mScroll % DICTIONARY_ROW_COUNT;
            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                button = (rowButton + i) % DICTIONARY_ROW_COUNT;
                PrintRowName(button,
                             GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIds[mScroll + i]].mTitleTextId));
                SetCursorObjParked(&mRowButtons[button]->mCursorObj, FALSE);
                SetCursorObjPosition(&mRowButtons[button]->mCursorObj, GetObjX(&mRowButtons[0]->mCursorObj),
                                     i * 30 + 49);
                SetObjParked(mUnreadMarks[button],
                             IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                     mEntryIds[mScroll + i]) == FALSE
                                 ? TRUE
                                 : FALSE);
            }
            if (mEntryCount > DICTIONARY_ROW_COUNT) {
                SetupScrollBar(&mScrollBar, mEntryCount - DICTIONARY_ROW_COUNT, mScroll);
            } else {
                SetupScrollBar(&mScrollBar, 0, 0);
            }
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable->mListTextId));
            SetupListPage();
            LoadSubBgByIndex(mParamTable->mPictureIndex);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            FadeInMainScreen(10);
            FadeInSubScreen(10);
            mStep = DICTIONARY_STEP_FADE_IN;
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            UpdateScrollBar(&mScrollBar, touchX, touchY);
            // Ignore the scroll bar until the rows have stopped sliding.
            if (mScrolling == TRUE) {
                for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                    if (mRowButtons[i]->mCursorObj.mDelayed != 0) {
                        break;
                    }
                    if (mRowButtons[i]->mCursorObj.mMoving != 0) {
                        break;
                    }
                }
                if (i == DICTIONARY_ROW_COUNT) {
                    mScrolling = FALSE;
                }
            }
            if (mScrolling == FALSE) {
                newScroll = mScrollBar.mScroll;
                oldScroll = mScroll;
                if (newScroll != oldScroll) {
                    button = (oldScroll + 5) % DICTIONARY_ROW_COUNT;
                    if (oldScroll < newScroll) {
                        // A jump of several entries redraws every row and slides them in from one row away.
                        if (newScroll - oldScroll > 1) {
                            mScroll = newScroll - 1;
                            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                                rowButton = (mScroll + i) % DICTIONARY_ROW_COUNT;
                                PrintRowName(rowButton, GetKindText(gMessageTextMgr, 18,
                                                                    mParamTable[mEntryIds[mScroll + i]].mTitleTextId));
                                SetCursorObjParked(&mRowButtons[rowButton]->mCursorObj, FALSE);
                                SetCursorObjPosition(&mRowButtons[rowButton]->mCursorObj,
                                                     GetObjX(&mRowButtons[0]->mCursorObj), i * 30 + 49);
                                StartCursorObjMove(&mRowButtons[rowButton]->mCursorObj,
                                                   GetObjX(&mRowButtons[i]->mCursorObj), (i - 1) * 30 + 49, 0, 10);
                                SetObjParked(mUnreadMarks[rowButton],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mEntryIds[mScroll + i]) == FALSE
                                                 ? TRUE
                                                 : FALSE);
                            }
                        } else {
                            // A single step only fills the row that comes into view.
                            PrintRowName(button, GetKindText(gMessageTextMgr, 18,
                                                             mParamTable[mEntryIds[oldScroll + 5]].mTitleTextId));
                            SetObjParked(
                                mUnreadMarks[button],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mEntryIds[mScroll + 5]) == FALSE);
                            coord = GetObjX(&mRowButtons[0]->mCursorObj);
                            SetCursorObjPosition(&mRowButtons[button]->mCursorObj, (s16) coord, 199);
                            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                                rowButton = (mScroll + i) % DICTIONARY_ROW_COUNT;
                                coord = GetObjX(&mRowButtons[i]->mCursorObj);
                                StartCursorObjMove(&mRowButtons[rowButton]->mCursorObj, coord, (i - 1) * 30 + 49, 0,
                                                   10);
                                SetCursorObjParked(&mRowButtons[rowButton]->mCursorObj, FALSE);
                                if (button != rowButton) {
                                    SetObjParked(mUnreadMarks[rowButton],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mEntryIds[mScroll + i]) == FALSE
                                                     ? TRUE
                                                     : FALSE);
                                }
                            }
                        }
                        mScroll++;
                    } else {
                        if (oldScroll - newScroll > 1) {
                            mScroll = newScroll;
                            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                                rowButton = (mScroll + i) % DICTIONARY_ROW_COUNT;
                                PrintRowName(rowButton, GetKindText(gMessageTextMgr, 18,
                                                                    mParamTable[mEntryIds[mScroll + i]].mTitleTextId));
                                SetCursorObjParked(&mRowButtons[rowButton]->mCursorObj, FALSE);
                                SetCursorObjPosition(&mRowButtons[rowButton]->mCursorObj,
                                                     GetObjX(&mRowButtons[0]->mCursorObj), (i - 1) * 30 + 49);
                                StartCursorObjMove(&mRowButtons[rowButton]->mCursorObj,
                                                   GetObjX(&mRowButtons[i]->mCursorObj), i * 30 + 49, 0, 10);
                                SetObjParked(mUnreadMarks[rowButton],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mEntryIds[mScroll + i]) == FALSE
                                                 ? TRUE
                                                 : FALSE);
                            }
                        } else {
                            PrintRowName(button, GetKindText(gMessageTextMgr, 18,
                                                             mParamTable[mEntryIds[oldScroll - 1]].mTitleTextId));
                            coord = GetObjX(&mRowButtons[0]->mCursorObj);
                            SetCursorObjPosition(&mRowButtons[button]->mCursorObj, (s16) coord, 19);
                            SetObjParked(
                                mUnreadMarks[button],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mEntryIds[mScroll - 1]) == FALSE
                                    ? TRUE
                                    : FALSE);
                            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                                rowButton = (mScroll + i) % DICTIONARY_ROW_COUNT;
                                coord = GetObjX(&mRowButtons[i]->mCursorObj);
                                StartCursorObjMove(&mRowButtons[rowButton]->mCursorObj, coord,
                                                   ((i + 1) % DICTIONARY_ROW_COUNT) * 30 + 49, 0, 10);
                                SetCursorObjParked(&mRowButtons[rowButton]->mCursorObj, FALSE);
                                if (button != rowButton) {
                                    SetObjParked(mUnreadMarks[rowButton],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mEntryIds[mScroll + i]) == FALSE
                                                     ? TRUE
                                                     : FALSE);
                                }
                            }
                            mScroll--;
                        }
                    }
                    mScrolling = TRUE;
                    if (mScrollBar.mKnobGrabbed != 0) {
                        mSoundPlayer.Play(SE_TAPCANCEL);
                    }
                } else {
                    mTappedRow = GetTappedRow(touchX, touchY);
                }
            }
            if (mTappedRow != -1) {
                PressCursorObj(&mRowButtons[(mScroll + mTappedRow) % DICTIONARY_ROW_COUNT]->mCursorObj, 0, 0, 1, 0, 0);
                mEntryIndex = mEntryIds[mScroll + mTappedRow];
                SetDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mEntryIndex);
                mSoundPlayer.Play(SE_OPEN_A);
                mStep = DICTIONARY_STEP_PICKED;
            } else {
                if (IsBackPressed(touchX, touchY) != FALSE) {
                    PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                    mSoundPlayer.Play(SE_CLOSE_B);
                    mStep = DICTIONARY_STEP_LEAVE;
                }
            }
            break;
        case DICTIONARY_STEP_PICKED:
            if (mRowButtons[(mScroll + mTappedRow) % DICTIONARY_ROW_COUNT]->mCursorObj.mPressTimer == 0) {
                StartMainScreenFadeToWhite(10);
                StartSubScreenFadeToWhite(10);
                mStep = DICTIONARY_STEP_TO_DETAIL;
            }
            break;
        case DICTIONARY_STEP_TO_DETAIL:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                        SetCursorObjParked(&mRowButtons[i]->mCursorObj, TRUE);
                        SetObjParked(mUnreadMarks[i], TRUE);
                    }
                    mScrollBar.SetParked(TRUE);
                    SetState(mParamTable[mEntryIndex].mView);
                }
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                StartMainScreenFadeToWhite(10);
                StartSubScreenFadeToWhite(10);
                StopCurrentSoundSeq(30);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    return gFactoryModeField;
                }
            }
            break;
    }
    // The unread marks follow their rows.
    for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
        coord = GetObjY(&mRowButtons[i]->mCursorObj);
        SetObjPosition(mUnreadMarks[i], GetObjX(mUnreadMarks[i]), coord);
    }
    return NULL;
}

// Shows an entry page until the player goes back to the list.
FactoryBase *ModeDictionary::UpdateDetailState1() {
    s32 touchX;
    s32 touchY;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mListTextId));
            SetupDetailPage();
            LoadSubBgByIndex(mParamTable[mEntryIndex].mPictureIndex);
            FadeInMainScreen(10);
            FadeInSubScreen(10);
            mStep = DICTIONARY_STEP_FADE_IN;
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            if (IsBackPressed(touchX, touchY) != FALSE) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mSoundPlayer.Play(SE_TAPCANCEL);
                mStep = DICTIONARY_STEP_LEAVE;
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                StartMainScreenFadeToWhite(10);
                StartSubScreenFadeToWhite(10);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    SetState(DICTIONARY_STATE_LIST);
                }
            }
            break;
    }
    return NULL;
}

// Shows an entry page until the player goes back to the list.
FactoryBase *ModeDictionary::UpdateDetailState2() {
    s32 touchX;
    s32 touchY;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mListTextId));
            SetupDetailPage();
            LoadSubBgByIndex(mParamTable[mEntryIndex].mPictureIndex);
            FadeInMainScreen(10);
            FadeInSubScreen(10);
            mStep = DICTIONARY_STEP_FADE_IN;
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            if (IsBackPressed(touchX, touchY) != FALSE) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mSoundPlayer.Play(SE_TAPCANCEL);
                mStep = DICTIONARY_STEP_LEAVE;
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                StartMainScreenFadeToWhite(10);
                StartSubScreenFadeToWhite(10);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    SetState(DICTIONARY_STATE_LIST);
                }
            }
            break;
    }
    return NULL;
}

// Shows an entry page, with a frame and icon over it, until the player goes back to the list.
FactoryBase *ModeDictionary::UpdateDetailState3() {
    s32 touchX;
    s32 touchY;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mListTextId));
            SetupDetailPage();
            LoadSubBgByIndex(mParamTable[mEntryIndex].mPictureIndex);
            FadeInMainScreen(10);
            FadeInSubScreen(10);
            mStep = DICTIONARY_STEP_FADE_IN;
            SetObjParked(mZitenFrameObj, FALSE);
            SetObjParked(mZitenICNObj, FALSE);
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            if (IsBackPressed(touchX, touchY) != FALSE) {
                PressCursorObj(&mBackButton->mCursorObj, 0, 2, 1, 0, 0);
                mSoundPlayer.Play(SE_TAPCANCEL);
                mStep = DICTIONARY_STEP_LEAVE;
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mCursorObj.mPressTimer == 0) {
                StartMainScreenFadeToWhite(10);
                StartSubScreenFadeToWhite(10);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone() != FALSE) {
                if (IsSubScreenFadeDone() != FALSE) {
                    SetObjParked(mZitenFrameObj, TRUE);
                    SetObjParked(mZitenICNObj, TRUE);
                    SetState(DICTIONARY_STATE_LIST);
                }
            }
            break;
    }
    return NULL;
}

void ModeDictionary::SetState(signed char state) {
    mState = state;
    mStep = DICTIONARY_STEP_SETUP;
    mTappedRow = -1;
}
