#include "Message/message_window.h"
#include "Memory/region_alloc.h"
#include "Graphics/bg_chars_blocks.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Sprite/obj_park.h"
#include "Sprite/obj_vram_free.h"
#include "Sprite/obj_set_desc.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Graphics/call_queue.h"
#include "Sound/sound_mgr.h"
#include "Capture/flash_palette_and_table_includes.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_load.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/compressible_file_open.h"
#include "file_open_read_and_seek.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "File/compressible_file.h"
#include "Memory/block_heap.h"
#include "Message/message_bitmap_class.h"
#include "Message/message_colors.h"
#include "Character/character_mgr.h"
#include "Mission/mission_variables.h"
#include "Math/random_below.h"
#include "File/file_init_and_open.h"
#include "processor_copy_and_fill_loops.h"
#include "Memory/range_allocator.h"
#include "Memory/range_allocator_global.h"
#include "Memory/heap_setting_exchange.h"
#include "Memory/region_block_offset.h"
#include "File/file_seek.h"
#include "types.h"
#include "Message/msg_window_and_mgr.h"
#include "Map/map_bg.h"
#include "Message/message_bitmap.h"
#include "Input/input_key_getters.h"
#include "Save/play_stats_add.h"
#include "Script/script_commands.h"
#include "Character/script_control_and_microphone.h"
#include "Trial/trial.h"
#include "Message/message_text_mgr.h"
#include "Map/map.h"

#pragma thumb on

static BgLoadFunc gMessageBgLoadFuncs[8][2] = {
    QueueBg0ScreenUpload,    QueueBg0CharsUpload,    QueueBg1ScreenUpload,    QueueBg1CharsUpload,
    QueueBg2ScreenUpload,    QueueBg2CharsUpload,    QueueBg3ScreenUpload,    QueueBg3CharsUpload,
    QueueSubBg0ScreenUpload, QueueSubBg0CharsUpload, QueueSubBg1ScreenUpload, QueueSubBg1CharsUpload,
    QueueSubBg2ScreenUpload, QueueSubBg2CharsUpload, QueueSubBg3ScreenUpload, QueueSubBg3CharsUpload,
};
static MessageWindowStyle gMessageWindowStyles[17] = {
    {"", "", "", 0},
    {"window/msgwin0_cg.dat", "window/msgwin0_cl.dat", "window/msgwin0_b_cl.dat", 0},
    {"window/msgwin0_cg.dat", "window/msgwin0_cl.dat", "window/msgwin0_b_cl.dat", 1},
    {"window/msgwin0_cg.dat", "window/msgwin0_cl.dat", "window/msgwin0_b_cl.dat", 2},
    {"window/msgwin0_cg.dat", "window/msgwin0_cl.dat", "window/msgwin0_b_cl.dat", 3},
    {"window/msgwin0_cg.dat", "window/msgwin0_cl.dat", "window/msgwin0_b_cl.dat", 4},
    {"window/msgwin1_cg.dat", "window/msgwin1_cl.dat", "window/msgwin1_b_cl.dat", 0},
    {"window/msgwin2_cg.dat", "window/msgwin2_cl.dat", "window/msgwin2_b_cl.dat", 0},
    {"window/msgwin3_cg.dat", "window/msgwin3_cl.dat", "window/msgwin3_b_cl.dat", 0},
    {"window/msgwin4_cg.dat", "window/msgwin4_cl.dat", "window/msgwin4_b_cl.dat", 0},
    {"window/msgwin5_cg.dat", "window/msgwin5_cl.dat", "window/msgwin5_b_cl.dat", 0},
    {"window/msgwin6_cg.dat", "window/msgwin6_cl.dat", "window/msgwin6_b_cl.dat", 0},
    {"window/msgwin7_cg.dat", "window/msgwin7_cl.dat", "window/msgwin7_b_cl.dat", 0},
    {"window/msgwin8_cg.dat", "window/msgwin8_cl.dat", "window/msgwin8_b_cl.dat", 0},
    {"window/msgwin9_cg.dat", "window/msgwin9_cl.dat", "window/msgwin9_b_cl.dat", 0},
    {"window/msgwin10_cg.dat", "window/msgwin10_cl.dat", "window/msgwin10_b_cl.dat", 0},
    {"window/msgwin11_cg.dat", "window/msgwin11_cl.dat", "window/msgwin11_b_cl.dat", 0},
};
MessageWindowMgr *gMessageWindowMgr;
static MessageWindow *gMessageWindow;

void QueueMessagePlttLoad(s32 bgNumber, void *source, u32 offset, s32 size) {
    switch (bgNumber) {
        case 0:
        case 1:
        case 2:
        case 3:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, source, offset, size);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, source, offset, size);
            break;
        case 8:
        case 9:
            break;
    }
}

MessageWindowObject::MessageWindowObject(s32 kind, s32 x, s32 y, u8 *desc) : Obj(0) {
    DataFile dataFile;
    CompressibleFile file;
    InitFile(&file);
    ClearDataFile(&dataFile);
    mFileData = NULL;
    mOwnsVram = TRUE;
    switch (kind) {
        case MESSAGE_OBJECT_NEXT_MSG:
            mPaletteCount = 1;
            OpenCompressibleFile(&file, "obj_next_msg.dat");
            mFileData = AllocBlock(GetFileBufferSize(&file, 1));
            ReadFileData(&file, mFileData, 0);
            DC_FlushRange(mFileData, GetFileDataSize(&file));
            LoadDataFileData(&dataFile, mFileData, GetFileDataSize(&file));
            mDesc = GetDataFileEntry(&dataFile, 0);
            SetMessageObjectPosition(this, x, y);
            SetObjParked(this, FALSE);
            SetObjDesc(this, mDesc, mPaletteCount, TRUE);
            break;
        case MESSAGE_OBJECT_MSG_ICON:
            mPaletteCount = 1;
            OpenCompressibleFile(&file, "obj_msg_icon.dat");
            mFileData = AllocBlock(GetFileBufferSize(&file, 1));
            ReadFileData(&file, mFileData, 0);
            DC_FlushRange(mFileData, GetFileDataSize(&file));
            LoadDataFileData(&dataFile, mFileData, GetFileDataSize(&file));
            mDesc = GetDataFileEntry(&dataFile, 0);
            SetMessageObjectPosition(this, x - 10, y - 11);
            SetObjParked(this, FALSE);
            SetObjDesc(this, mDesc, mPaletteCount, TRUE);
            break;
        // The other kinds pick an animation from the sprite set handed in.
        default:
            mPaletteCount = 4;
            SetObjDesc(this, desc, mPaletteCount, TRUE);
            mDesc = desc;
            SetObjAnim(this, kind - 3);
            SetMessageObjectPosition(this, x - 10, y - 11);
            break;
    }
    mKind = kind;
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

MessageWindowObject::MessageWindowObject(Obj &source, s32 kind, s32 x, s32 y) : Obj(source) {
    mOwnsVram = FALSE;
    mFileData = NULL;
    SetMessageObjectPosition(this, x - 10, y - 11);
    SetObjParked(this, FALSE);
    SetObjAnim(this, kind - 3);
    mKind = kind;
}

MessageWindowObject::~MessageWindowObject() {
    if (mFileData != NULL) {
        FreeBlock(mFileData);
    }
    mFileData = NULL;
    if (mOwnsVram != FALSE) {
        FreeObjCharsVram(this);
        FreeObjPaletteVram(this);
    }
}

void SetMessageObjectPosition(Obj *object, s32 x, s32 y) {
    Vec3 position;
    SetVec(&position, x, y, 0x800);
    SetObjPositionVec(object, &position);
}

MessageWindowObject *FindMessageObjectByKind(MessageWindowObject *object, s32 kind) {
    if (object == NULL) {
        return NULL;
    }
    while (object != NULL) {
        if (kind == object->mKind) {
            return object;
        }
        object = object->mNext;
    }
    return NULL;
}

MessageWindow::MessageWindow(MessageWindowParams *params) {
    gMessageWindow = this;
    InitWindow(params);
}

MessageWindow::MessageWindow(s32 bgNumber, s32 col, s32 row, s32 width, s32 height) {
    MessageWindowParams params;
    gMessageWindow = this;
    params.mBgNumber = bgNumber;
    params.mCol = col;
    params.mRow = row;
    params.mWidth = width;
    params.mHeight = height;
    MessageColors textColors = {1, 5, 15};
    params.mTextColors = textColors;
    MessageColors highlightColors = {3, 5, 15};
    params.mHighlightColors = highlightColors;
    params.mFontId = 0;
    params.mStyle = gGameData->mMessageWindowStyle;
    InitWindow(&params);
}

MessageWindow::~MessageWindow() {
    ReleaseVram(TRUE);
    FreeBlock(mTextBuffer);
    FreeBlock(mBlankChar);
    if (mBorderCharsFile != NULL) {
        FreeBlock(mBorderCharsFile);
    }
    if (mFirstPaletteData != NULL) {
        FreeBlock(mFirstPaletteData);
    }
    if (mSecondPaletteData != NULL) {
        FreeBlock(mSecondPaletteData);
    }
    if (mIconFile != NULL) {
        FreeBlock(mIconFile);
    }
    DeleteObjects(mObjects);
    mSourceObject = NULL;
    RemoveMessageWindow(gMessageWindowMgr, this);
}
// Sets up a new message window: placement, speeds, colours, buffers, font and sounds.
void MessageWindow::InitWindow(MessageWindowParams *params) {
    CompressibleFile file;
    MissionState *missionState;
    s32 i;
    FontHolder *fonts;
    s32 fontId;
    FontTableRow *entry;
    FontData *font;
    s32 size;
    const char *glyphFileName;
    const char *widthFileName;

    mBgNumber = params->mBgNumber;
    AddMessageWindow(gMessageWindowMgr, this, FALSE);
    missionState = gMissionState;
    if (missionState != NULL) {
        SetVariable(missionState, 0x001000d4, RandomBelow(&gMapMgr->mRandom, 12));
    }
    mCol = params->mCol;
    mRow = params->mRow;
    mWidth = params->mWidth;
    mWidthMax = mWidth;
    mHeight = params->mHeight;
    mHeightMax = mHeight;
    mTextX = 0;
    mTextY = 0;
    mCharSpacing = 0;
    mLineSpacing = 0;
    mKeyDownFrames = 0;
    mKeyDownEnabled = FALSE;
    mIconFile = NULL;
    mIconDesc = NULL;
    mSourceObject = NULL;
    mObjects = NULL;
    mNextCode = NULL;
    mPrintTimer = 0;
    // A faster text setting means a shorter delay per character.
    mCharDelay = 3 - gGameData->mTextSpeed;
    mNewlineDelay = 7;
    mSavedCharDelay = 0;
    mTextColors.mTextColor = params->mTextColors.mTextColor;
    mTextColors.mSecondColor = params->mTextColors.mSecondColor;
    mTextColors.mBackColor = params->mTextColors.mBackColor;
    mHighlightColors.mTextColor = params->mHighlightColors.mTextColor;
    mHighlightColors.mSecondColor = params->mHighlightColors.mSecondColor;
    mHighlightColors.mBackColor = params->mHighlightColors.mBackColor;
    mTextBuffer = (u16 *) AllocBlock(0x1000);
    mBlankChar = (u8 *) AllocBlock(0x20);
    for (i = 0; i < 32; i++) {
        mBlankChar[i] = 0;
    }
    InitMessageBitmap(this, params->mWidth, params->mHeight, 0);
    fonts = gFontHolder;
    fontId = params->mFontId;
    // The font is loaded on first use and then kept.
    if (fonts[fontId].mFont == NULL) {
        entry = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            if (fontId == gMenuFontTable[i].mId) {
                entry = &gMenuFontTable[i];
                break;
            }
        }
        fonts[fontId].mFont = CreateFont(entry);
    }
    mFont = fonts[fontId].mFont;
    SetMessageColors(this, params->mTextColors);
    Reset();
    ResetFlagsAndArgs();
    ReleaseVram(FALSE);
    MI_CpuFill8(&mStyle, 0, 24);
    mStyle = params->mStyle;
    mUseFirstPalette = TRUE;
    mBlinkEnabled = FALSE;
    mFgmHandle.Play(SE_OPEN_B);
    mKeyWaitFgmNumber = SE_ENTER_B;
    mEndFgmNumber = SE_CLOSE_B;
}

void MessageWindow::ResetFlagsAndArgs() {
    mWindowFlags = 0;
    mWindowFlags = mWindowFlags | MESSAGE_WINDOW_DIRTY;
    mArgs.mSpeciesNo1 = gMessageWindowMgr->mSpeciesNo1;
    mArgs.mSpeciesNo2 = gMessageWindowMgr->mSpeciesNo2;
    mArgs.mSpeciesNo3 = gMessageWindowMgr->mSpeciesNo3;
    mArgs.mYakumonoId1 = gMessageWindowMgr->mYakumonoId1;
    mArgs.mYakumonoId2 = gMessageWindowMgr->mYakumonoId2;
    mArgs.mNumber1 = gMessageWindowMgr->mNumber1;
    mArgs.mNumber2 = gMessageWindowMgr->mNumber2;
    mArgs.mText1 = gMessageWindowMgr->mText1;
    mArgs.mText2 = gMessageWindowMgr->mText2;
}

s32 MessageWindow::GetPixelsSize() {
    return (mWidth * mHeight) << 5;
}

void MessageWindow::InitTextVram(s32 width, s32 height) {
    mBlankCharBlock = AllocBgCharsBlock(mBgNumber, 0x20);
    mTextCharsBlock = AllocBgCharsBlock(mBgNumber, (width * height) << 5);
    UploadMessageChars(this);
}

void MessageWindow::ReleaseVram(BOOL shouldFree) {
    if (shouldFree != FALSE) {
        if (mBlankCharBlock != NULL) {
            FreeBgCharsBlock(mBgNumber, &mBlankCharBlock->mNode);
        }
        if (mTextCharsBlock != NULL) {
            FreeBgCharsBlock(mBgNumber, &mTextCharsBlock->mNode);
        }
        if (mBorderCharsBlock != NULL) {
            FreeBgCharsBlock(mBgNumber, &mBorderCharsBlock->mNode);
        }
        if (mBorderPaletteBlock != NULL) {
            FreeRangeBlock(gRangeAllocator, mBorderPaletteBlock);
        }
    }
    mBlankCharBlock = NULL;
    mTextCharsBlock = NULL;
    mBorderCharsBlock = NULL;
    mBorderPaletteBlock = NULL;
}
void MessageWindow::LoadStyle() {
    HeapSettingsScope scope;
    CompressibleFile file;
    s32 bgNum;
    u32 size;

    InitFile(&file);
    if (mStyle == 0) {
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
        return;
    }
    if (OpenCompressibleFile(&file, gMessageWindowStyles[mStyle].mCharsFileName)) {
        if (mBorderCharsFile != NULL) {
            FreeBlock(mBorderCharsFile);
        }
        size = GetFileDataSize(&file);
        mBorderCharsFile = AllocBlock(size);
        ReadFileData(&file, mBorderCharsFile, 0);
        DC_FlushRange(mBorderCharsFile, size);
        if (mBorderCharsBlock == NULL) {
            mBorderCharsBlock = AllocBgCharsBlock(mBgNumber, size);
        }
        bgNum = mBgNumber;
        gMessageBgLoadFuncs[bgNum][1](mBorderCharsFile, GetBlockOffset(mBorderCharsBlock), size);
    }
    // The style picks one palette row of each of the two files.
    if (OpenCompressibleFile(&file, gMessageWindowStyles[mStyle].mFirstPaletteFileName)) {
        if (mFirstPaletteData != NULL) {
            FreeBlock(mFirstPaletteData);
        }
        mFirstPaletteData = AllocBlock(0x20);
        SeekFileFromStart(&file, gMessageWindowStyles[mStyle].mPaletteIndex << 5);
        ReadFileData(&file, mFirstPaletteData, 0x20);
        if (mBorderPaletteBlock == NULL) {
            RangeAllocator *allocator = gRangeAllocator;
            mBorderPaletteBlock = AllocInRange(allocator, 0x20, IsMainScreenBg(mBgNumber));
        }
    }
    if (OpenCompressibleFile(&file, gMessageWindowStyles[mStyle].mSecondPaletteFileName)) {
        if (mSecondPaletteData != NULL) {
            FreeBlock(mSecondPaletteData);
        }
        mSecondPaletteData = AllocBlock(0x20);
        SeekFileFromStart(&file, gMessageWindowStyles[mStyle].mPaletteIndex << 5);
        ReadFileData(&file, mSecondPaletteData, 0x20);
        if (mBorderPaletteBlock == NULL) {
            RangeAllocator *allocator = gRangeAllocator;
            mBorderPaletteBlock = AllocInRange(allocator, 0x20, IsMainScreenBg(mBgNumber));
        }
    }
    SetMessageWindowPalette(this, TRUE);
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void SetMessageWindowPalette(MessageWindow *window, BOOL useFirst) {
    if (useFirst != FALSE) {
        DC_FlushRange(window->mFirstPaletteData, 32);
        QueueMessagePlttLoad(window->mBgNumber, window->mFirstPaletteData, (*window->mBorderPaletteBlock)->mStart, 32);
    } else {
        DC_FlushRange(window->mSecondPaletteData, 32);
        QueueMessagePlttLoad(window->mBgNumber, window->mSecondPaletteData, (*window->mBorderPaletteBlock)->mStart, 32);
    }
    window->mUseFirstPalette = useFirst;
}

void MessageWindow::LoadIconFile(s32 kind) {
    DataFile dataFile;
    CompressibleFile file;
    InitFile(&file);
    ClearDataFile(&dataFile);
    switch (kind) {
        case MESSAGE_OBJECT_NEXT_MSG:
        case MESSAGE_OBJECT_MSG_ICON:
            if (IsFileOpen(&file) != FALSE) {
                FS_CloseFile(&file);
            }
            break;
        default:
            if (mIconFile != NULL) {
                if (IsFileOpen(&file) != FALSE) {
                    FS_CloseFile(&file);
                }
            } else {
                OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
                mIconFile = AllocBlock(GetFileBufferSize(&file, 1));
                ReadFileData(&file, mIconFile, 0);
                DC_FlushRange(mIconFile, GetFileDataSize(&file));
                LoadDataFileData(&dataFile, mIconFile, GetFileDataSize(&file));
                mIconDesc = GetDataFileEntry(&dataFile, 0);
                if (IsFileOpen(&file) != FALSE) {
                    FS_CloseFile(&file);
                }
            }
            break;
    }
}

MessageWindowObject *MessageWindow::CreateObject(s32 kind, s32 x, s32 y) {
    MessageWindowObject *object;
    if (kind == 1 || kind == 2) {
        object = new MessageWindowObject(kind, x, y, mIconDesc);
    } else if (mSourceObject != NULL) {
        object = new MessageWindowObject(*mSourceObject, kind, x, y);
    } else {
        object = new MessageWindowObject(kind, x, y, mIconDesc);
        mSourceObject = object;
    }
    return object;
}

void MessageWindow::ShowObject(s32 kind, s32 x, s32 y, BOOL shouldReuse) {
    MessageWindowObject *object;
    if (shouldReuse == TRUE) {
        object = FindMessageObjectByKind(mObjects, kind);
        if (object != NULL) {
            SetMessageObjectPosition(object, x, y);
            return;
        }
    }
    LoadIconFile(kind);
    if (mObjects == NULL) {
        mObjects = CreateObject(kind, x, y);
        mObjects->mNext = NULL;
    } else {
        MessageWindowObject *newObject = CreateObject(kind, x, y);
        newObject->mNext = mObjects;
        mObjects = newObject;
    }
}

void MessageWindow::DeleteObjects(MessageWindowObject *object) {
    if (object != NULL) {
        DeleteObjects(object->mNext);
        delete object;
    }
}

void MessageWindow::StartText(u16 *text) {
    SetMessageColors(this, mTextColors);
    mNextCode = text;
    mPrintTimer = 0;
}

void RestartMessageWithText(MessageWindow *window, u16 *text) {
    if (window->mBlinkEnabled == TRUE) {
        StopMessageBlink(window);
    }
    window->mWindowFlags = 0;
    window->StartText(text);
}

void StartMessageTextById(MessageWindow *window, s32 textId) {
    if (textId != 0) {
        LoadMessageText(&window->mArgs, textId, window->mTextBuffer);
        window->StartText(window->mTextBuffer);
    }
}

void MessageWindow::RestartWithTextId(s32 textId) {
    if (mBlinkEnabled == TRUE) {
        StopMessageBlink(this);
    }
    mWindowFlags = 0;
    StartMessageTextById(this, textId);
}

static inline s32 GetPrintGlyphAdvance(MessageWindow *window, s32 code) {
    s32 width;
    if ((window->mFlags & MESSAGE_BITMAP_PROPORTIONAL) != 0) {
        FontData *font = window->mFont;
        if (code < 32) {
            width = 0;
        } else {
            width = *(font->mWidths + code - 32);
            if (width == 0) {
                width = 3;
            }
        }
    } else {
        width = window->mFont->mCellWidth;
    }
    return width;
}

// Draws nothing when the glyph would leave the window; keepPen leaves the pen where it was.
void MessageWindow::PrintGlyph(s32 code, BOOL keepPen) {
    s32 penX = mPenX;
    s32 penY = mPenY;
    s32 maxX = mTileWidth << 3;
    s32 maxY = mTileHeight << 3;
    s32 advance;
    FontData *font;
    if ((mFlags & MESSAGE_BITMAP_PROPORTIONAL) != 0) {
        font = mFont;
        if (code < 32) {
            advance = 0;
        } else {
            advance = *(font->mWidths + code - 32);
            if (advance == 0) {
                advance = 3;
            }
        }
    } else {
        font = mFont;
        advance = font->mCellWidth;
    }
    if (penX + advance <= maxX && penY + font->mGlyphHeight <= maxY) {
        DrawMessageGlyph(this, code);
        if (keepPen == FALSE) {
            s32 penAdvance = GetPrintGlyphAdvance(this, code);
            mPenX = mPenX + (s8) (mCharSpacing + penAdvance);
        }
    }
}

void MessageWindow::Reset() {
    MessageBitmap::Reset();
    u8 textY = mTextY;
    mPenX = mTextX;
    mPenY = textY;
    DeleteObjects(mObjects);
    mObjects = NULL;
    mSourceObject = NULL;
    StopMessageBlink(this);
    mWindowFlags |= MESSAGE_WINDOW_DIRTY;
}

// Scrolls the text up when another line would not fit, else moves the pen down.
void MessageWindow::PrintNewline() {
    u8 penY = mPenY;
    s32 height = mTileHeight << 3;
    s32 glyphHeight = mFont->mGlyphHeight;
    s32 nextY = penY + glyphHeight;
    s32 space = height - nextY;
    if (space < glyphHeight) {
        s32 textY = mTextY;
        s32 srcY = mLineSpacing + (textY + glyphHeight);
        s32 rows = height - srcY;
        ScrollMessageRows(this, textY, srcY, rows, height - rows);
        mPenX = mTextX;
        mPenY = penY;
    } else {
        s32 newY = mLineSpacing + nextY;
        mPenX = mTextX;
        mPenY = newY;
    }
}

void SetMessageTextOrigin(MessageWindow *window, u8 textX, u8 textY) {
    window->mTextX = textX;
    window->mTextY = textY;
    s32 penX = window->mPenX;
    s32 penY = window->mPenY;
    if (penX < window->mTextX) {
        penX = window->mTextX;
    }
    if (penY < window->mTextY) {
        penY = window->mTextY;
    }
    window->mPenX = penX;
    window->mPenY = penY;
}

void MessageWindow::SetHighlightColors(s32 kind) {
    switch (kind) {
        case 0: {
            MessageColors colors = {3, 5, 15};
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
        case 1: {
            MessageColors colors = {2, 5, 15};
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
        case 2: {
            MessageColors colors = {4, 5, 15};
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
        default: {
            MessageColors colors = {1, 5, 15};
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
    }
}

// Shrinks the text area, two tile rows per line (0 keeps a size); a lower window goes to the bottom.
void MessageWindow::SetSize(s32 lineCount, s32 width) {
    if (width != 0 && width < mWidthMax) {
        mWidth = width;
    }
    s32 height = lineCount * 2;
    if (height != 0 && height < mHeightMax) {
        mHeight = height;
    }
    if (mRow != 0) {
        mRow = 25 - (mHeight + 2);
    }
    mWindowFlags |= MESSAGE_WINDOW_DIRTY;
}

void SetupMessageWindowBg(MessageWindow *window, u32 bgNum) {
    window->ReleaseVram(TRUE);
    window->mBgNumber = bgNum;
    AddMessageWindow(gMessageWindowMgr, window, TRUE);
    window->InitTextVram(window->mWidth, window->mHeight);
    window->LoadStyle();
}

struct MessageColorsView {
    /* 00 */ u32 mWords[3];
};

static inline s32 GetAllowedPressedKeys(InputMgr *inputMgr) {
    InputState *input = &inputMgr->mDirectInput;
    return GetPressedKeys(input) & GetTouchOrKeyMask(input);
}

// Prints message text each frame, obeying its embedded codes until the next delay or wait.
void MessageWindow::ExecCodes() {
    MessageColorsView words1;
    MessageColorsView words2;
    s32 printedCount = 0;
    BOOL isWaiting = FALSE;
    BOOL isPressed;
    s32 code;
    s32 x;
    s32 y;
    InputState *keys;
    // Holding a key or the screen speeds printing up, but only while text is at the normal speed.
    if (mCharDelay == (u16) (3 - gGameData->mTextSpeed) &&
        (keys = &gInputMgr->mDirectInput, (GetHeldKeys(keys) & GetTouchOrKeyMask(keys)) != 0)) {
        if (mKeyDownEnabled != FALSE && mKeyDownFrames < 250) {
            mKeyDownFrames++;
            if (mKeyDownFrames == 1) {
                AddStat(gPlayStats, 0x11000010, 1);
            }
        }
    } else {
        mKeyDownFrames = 0;
        mKeyDownEnabled = TRUE;
    }
    MessageColors colorsFF06 = {3, 5, 15};
    MessageColors colorsFF07 = {2, 5, 15};
    while (mPrintTimer == 0) {
        code = *mNextCode;
        switch (code) {
            // End of the text: wait for a press, then stop or hide the window, depending on its kind.
            case MSG_CODE_END:
                isPressed = GetAllowedPressedKeys(gInputMgr) ? TRUE : FALSE;
                // No press is taken in the same frame as text was printed.
                if (printedCount != 0) {
                    isPressed = FALSE;
                }
                if (isPressed != FALSE) {
                    mNextCode = NULL;
                    if (mEndFgmNumber != 0) {
                        HSN::FgmHandle *y = &mFgmHandle;
                        y->Play(mEndFgmNumber);
                    }
                    code = mKind;
                    if (code == 3 || code == 5 || code == 6) {
                        mWindowFlags = mWindowFlags | MESSAGE_WINDOW_STOPPED;
                    } else {
                        mWindowFlags = mWindowFlags | MESSAGE_WINDOW_HIDDEN;
                    }
                } else {
                    isWaiting = TRUE;
                }
                mPrintTimer = 1;
                break;
            case '\n':
                PrintNewline();
                if (mKeyDownFrames < 1 && mCharDelay != 0) {
                    mPrintTimer = mNewlineDelay;
                }
                break;
            case MSG_CODE_CLEAR:
                Reset();
                break;
            // Show the prompt icon after the text and wait for a press.
            case MSG_CODE_KEY_WAIT:
                x = mPenX;
                y = mPenY;
                x += mCol * 8 + 8;
                y += mRow * 8 + 9;
                ShowObject(MESSAGE_OBJECT_NEXT_MSG, x, y, TRUE);
                isPressed = GetAllowedPressedKeys(gInputMgr) ? TRUE : FALSE;
                if (isPressed != FALSE) {
                    DeleteObjects(mObjects);
                    mObjects = NULL;
                    mSourceObject = NULL;
                    if (mKeyWaitFgmNumber != 0) {
                        HSN::FgmHandle *y = &mFgmHandle;
                        y->Play(mKeyWaitFgmNumber);
                    }
                    mKeyDownEnabled = FALSE;
                } else {
                    isWaiting = TRUE;
                }
                mPrintTimer = 1;
                break;
            case MSG_CODE_STOP:
                isWaiting = TRUE;
                mPrintTimer = 1;
                mWindowFlags = mWindowFlags | MESSAGE_WINDOW_STOPPED;
                break;
            // Highlighted text is printed all at once; the previous speed is kept for later.
            case MSG_CODE_HIGHLIGHT_ON:
                if (mSavedCharDelay == 0) {
                    mSavedCharDelay = mCharDelay;
                }
                mCharDelay = 0;
                SetMessageColors(this, mHighlightColors);
                break;
            case MSG_CODE_HIGHLIGHT_OFF:
                mCharDelay = mSavedCharDelay;
                mSavedCharDelay = 0;
                SetMessageColors(this, mTextColors);
                break;
            case MSG_CODE_PAUSE:
                mNextCode = mNextCode + 1;
                mPrintTimer = *mNextCode << 4;
                break;
            case MSG_CODE_CHAR_FRAMES:
                mNextCode = mNextCode + 1;
                mCharDelay = *mNextCode;
                mPrintTimer = 1;
                break;
            case MSG_CODE_DEFAULT_CHAR_FRAMES:
                mCharDelay = 3 - gGameData->mTextSpeed;
                break;
            case MSG_CODE_ICON:
                mNextCode = mNextCode + 1;
                x = mPenX;
                y = mPenY;
                x += mCol * 8 + 8;
                y += mRow * 8 + 9;
                ShowObject(*mNextCode, x, y, FALSE);
                mPenX = mPenX + 16;
                if (mKeyDownFrames < 1) {
                    mPrintTimer = mCharDelay;
                }
                break;
            case MSG_CODE_STREAM_SOUND:
                mNextCode = mNextCode + 1;
                PlaySharedStream(&mChoice, *mNextCode, FALSE);
                break;
            case MSG_CODE_SOUND:
            case MSG_CODE_SOUND_FF08:
                mNextCode = mNextCode + 1;
                PlayMessageSound(*mNextCode);
                break;
            case 8:
            case 0xff09:
                mNextCode = mNextCode + 1;
                break;
            case 9:
            case 0xff0a:
                mNextCode = mNextCode + 1;
                break;
            case MSG_CODE_COLORS_FF01:
                SetMessageColors(this, (MessageColors){2, 5, 15});
                break;
            case MSG_CODE_COLORS_FF02:
                SetMessageColors(this, (MessageColors){4, 5, 15});
                break;
            case MSG_CODE_COLORS_FF03:
                SetMessageColors(this, (MessageColors){3, 5, 15});
                break;
            case MSG_CODE_COLORS_FF04:
                SetMessageColors(this, (MessageColors){6, 7, 15});
                break;
            case MSG_CODE_TEXT_COLORS:
                SetMessageColors(this, mTextColors);
                break;
            case MSG_CODE_HIGHLIGHT_FF06:
                words1 = *(MessageColorsView *) &colorsFF06;
                mHighlightColors = *(MessageColors *) &words1;
                break;
            case MSG_CODE_HIGHLIGHT_FF07:
                words2 = *(MessageColorsView *) &colorsFF07;
                mHighlightColors = *(MessageColors *) &words2;
                break;
            case MSG_CODE_STYLE:
                mNextCode = mNextCode + 1;
                SetMessageWindowStyle(this, *mNextCode);
                break;
            case MSG_CODE_BLINK: {
                u16 **fgmHandle = &mNextCode;
                mNextCode = mNextCode + 1;
                ReadBlinkText(this, fgmHandle);
                mPrintTimer = 1;
                break;
            }
            case MSG_CODE_SAVE_PEN: {
                u8 *savedPos;
                mNextCode = mNextCode + 1;
                y = mPenY;
                x = mPenX;
                mSavedPenPositions[*mNextCode][0] = x;
                savedPos = mSavedPenPositions[*mNextCode];
                savedPos[1] = y;
                break;
            }
            case MSG_CODE_RESTORE_PEN:
                mNextCode = mNextCode + 1;
                {
                    y = mSavedPenPositions[*mNextCode][1];
                    x = mSavedPenPositions[*mNextCode][0];
                    mPenX = x;
                    mPenY = y;
                }
                break;
            case MSG_CODE_DICTIONARY_ENTRY:
                mNextCode = mNextCode + 1;
                AddDictionaryEntry(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], *mNextCode);
                break;
            case MSG_CODE_SET_VARIABLE: {
                u32 fgmHandle;
                mNextCode = mNextCode + 1;
                fgmHandle = *mNextCode | VARIABLE_SCOPE_RECORD;
                mNextCode = mNextCode + 1;
                SetVariable(gMissionState, fgmHandle, *mNextCode);
                break;
            }
            case 2:
            case 3:
                break;
            default:
                PrintGlyph(code, FALSE);
                printedCount = printedCount + 1;
                if (mKeyDownFrames < 1) {
                    mPrintTimer = mCharDelay;
                } else if (mCharDelay != 0) {
                    mPrintTimer = 1;
                }
                break;
        }
        // A waiting code is read again next frame.
        if (isWaiting == FALSE && mNextCode != NULL) {
            mNextCode = mNextCode + 1;
        }
    }
    mPrintTimer--;
    if (printedCount != 0) {
        UploadMessageChars(this);
        mWindowFlags = mWindowFlags | MESSAGE_WINDOW_DIRTY;
    }
}

void ReadBlinkText(MessageWindow *window, u16 **source) {
    window->mBlinkFrameCount = **source;
    *source = *source + 1;
    window->mBlinkTimer = 0;
    window->mBlinkVisible = FALSE;
    window->mBlinkX = window->mPenX;
    window->mBlinkY = window->mPenY;
    window->mBlinkCodeCount = 0;
    while (**source != MSG_CODE_BLINK_END) {
        window->mBlinkCodes[window->mBlinkCodeCount++] = **source;
        *source = *source + 1;
    }
    window->mBlinkEnabled = TRUE;
}

void StopMessageBlink(MessageWindow *window) {
    window->mBlinkEnabled = FALSE;
}

static inline s32 GetBlinkGlyphAdvance(MessageWindow *window, s32 code) {
    s32 advance;
    if ((window->mFlags & MESSAGE_BITMAP_PROPORTIONAL) != 0) {
        FontData *font = window->mFont;
        if (code < 32) {
            advance = 0;
        } else {
            advance = *(font->mWidths + code - 32);
            if (advance == 0) {
                advance = 3;
            }
        }
    } else {
        advance = window->mFont->mCellWidth;
    }
    return advance;
}

// Draws or erases the blinking text in turn; the pen moves past it only if it stood at its start.
void UpdateMessageBlink(MessageWindow *window) {
    u8 penX;
    u8 penY;
    s32 blinkX;
    s32 blinkY;
    s32 i;
    if (window->mBlinkTimer == 0) {
        penX = window->mPenX;
        penY = window->mPenY;
        blinkY = window->mBlinkY;
        blinkX = window->mBlinkX;
        window->mPenX = blinkX;
        window->mPenY = blinkY;
        window->mBlinkVisible ^= 1;
        if (window->mBlinkVisible != FALSE) {
            for (i = 0; i < window->mBlinkCodeCount; i++) {
                window->PrintGlyph(window->mBlinkCodes[i], FALSE);
            }
        } else {
            for (i = 0; i < window->mBlinkCodeCount; i++) {
                EraseMessageGlyph(window, window->mBlinkCodes[i]);
                window->mPenX =
                    window->mPenX + (s8) (window->mCharSpacing + GetBlinkGlyphAdvance(window, window->mBlinkCodes[i]));
            }
        }
        window->mBlinkTimer = window->mBlinkFrameCount;
        UploadMessageChars(window);
        window->mWindowFlags |= MESSAGE_WINDOW_DIRTY;
        if (penX != window->mBlinkX || penY != window->mBlinkY) {
            window->mPenX = penX;
            window->mPenY = penY;
        }
    }
    window->mBlinkTimer = window->mBlinkTimer - 1;
}

void UpdateMessageWindow(MessageWindow *window) {
    if (window->mNextCode != NULL && (window->mWindowFlags & MESSAGE_WINDOW_STOPPED) <= 0) {
        if ((window->mWindowFlags & MESSAGE_WINDOW_HAS_VRAM) == 0) {
            window->mWindowFlags |= MESSAGE_WINDOW_HAS_VRAM;
            SetupMessageWindowBg(window, window->mBgNumber);
        }
        window->ExecCodes();
        if (window->mBlinkEnabled == TRUE) {
            UpdateMessageBlink(window);
        }
    }
}

void UploadMessageChars(MessageWindow *window) {
    void *pixels = window->mPixels;
    u32 size = window->GetPixelsSize();
    u8 bgNum;
    DC_FlushRange(window->mBlankChar, 32);
    bgNum = window->mBgNumber;
    gMessageBgLoadFuncs[bgNum][1](window->mBlankChar, GetBlockOffset(window->mBlankCharBlock), 32);
    DC_FlushRange(pixels, size);
    bgNum = window->mBgNumber;
    gMessageBgLoadFuncs[bgNum][1](pixels, GetBlockOffset(window->mTextCharsBlock), size);
}

void WriteMessageTextCells(MessageWindow *window, u16 *screenMap) {
    if ((window->mWindowFlags & MESSAGE_WINDOW_HIDDEN) <= 0 || (window->mWindowFlags & MESSAGE_WINDOW_FORCE_DRAW) > 0) {
        u8 bgNum = window->mBgNumber;
        s32 col;
        s32 row;
        MessageWindowMgr *mgr = gMessageWindowMgr;
        u32 firstTile = (GetBlockOffset(window->mTextCharsBlock) << 11) >> 16;
        u16 entry = firstTile + (FindOrLoadFontPaletteNumber(mgr, bgNum, window->mUseFirstPalette) << 12);
        for (row = window->mRow; row < window->mRow + window->mHeight; row++) {
            for (col = window->mCol; col < window->mCol + window->mWidth; col++) {
                screenMap[col + row * 32] = entry++;
            }
        }
    }
}

void SetMessageWindowStyle(MessageWindow *window, u32 style) {
    if (window->mStyle != style) {
        window->mStyle = style;
        if ((window->mWindowFlags & MESSAGE_WINDOW_HAS_VRAM) != 0) {
            window->LoadStyle();
        }
    }
}

// Writes the eight border tiles around the window, unless it has style 0 or is hidden and not forced.
void WriteMessageBorderCells(MessageWindow *window, u16 *screenMap) {
    u32 palette;
    u32 firstTile;
    u16 entry;
    s32 row;
    s32 left;
    s32 top;
    s32 rightOffset;
    s32 bottomOffset;
    s32 col;
    if (window->mStyle != 0 && ((window->mWindowFlags & MESSAGE_WINDOW_HIDDEN) <= 0 ||
                                (window->mWindowFlags & MESSAGE_WINDOW_FORCE_DRAW) > 0)) {
        palette = (*window->mBorderPaletteBlock)->mStart >> 5;
        firstTile = (GetBlockOffset(window->mBorderCharsBlock) << 11) >> 16;
        entry = firstTile + (palette << 12);
        left = window->mCol - 1;
        top = window->mRow - 1;
        rightOffset = window->mWidth + 1;
        bottomOffset = window->mHeight + 1;
        screenMap[left + top * 32] = entry;
        screenMap[rightOffset + (left + top * 32)] = entry + 2;
        screenMap[left + (top + bottomOffset) * 32] = entry + 6;
        screenMap[rightOffset + (left + (top + bottomOffset) * 32)] = entry + 8;
        for (row = window->mRow; row < window->mRow + window->mHeight; row++) {
            screenMap[left + row * 32] = entry + 3;
            screenMap[rightOffset + (left + row * 32)] = entry + 5;
        }
        for (col = window->mCol; col < window->mCol + window->mWidth; col++) {
            screenMap[col + top * 32] = entry + 1;
            screenMap[col + (top + bottomOffset) * 32] = entry + 7;
        }
    }
}

MessageWindowMgr *InitMessageWindowMgr(MessageWindowMgr *mgr) {
    s32 i;
    ResetMessageArgs(mgr);
    gMessageWindowMgr = mgr;
    for (i = 0; i < 8; i++) {
        mgr->mWindows[i] = NULL;
    }
    mgr->mMainFontNPaletteBlock = NULL;
    mgr->mSubFontNPaletteBlock = NULL;
    mgr->mMainFontBPaletteBlock = NULL;
    mgr->mSubFontBPaletteBlock = NULL;
    mgr->mScreenMap = (u16 *) AllocBlock(0x800);
    mgr->mUploadNonBlankOnly = 0;
    mgr->mFontNPalette = NULL;
    FindOrLoadFontPalette(mgr, TRUE);
    mgr->mFontBPalette = NULL;
    FindOrLoadFontPalette(mgr, FALSE);
    return mgr;
}

MessageWindowMgr *ReleaseMessageWindowMgr(MessageWindowMgr *mgr) {
    s32 i;
    for (i = 0; i < 8; i++) {
        MessageWindow *window = mgr->mWindows[i];
        if (window != NULL) {
            delete window;
        }
        mgr->mWindows[i] = NULL;
    }
    FreeBlock(mgr->mScreenMap);
    if (mgr->mMainFontNPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mgr->mMainFontNPaletteBlock);
    }
    if (mgr->mSubFontNPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mgr->mSubFontNPaletteBlock);
    }
    if (mgr->mMainFontBPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mgr->mMainFontBPaletteBlock);
    }
    if (mgr->mSubFontBPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mgr->mSubFontBPaletteBlock);
    }
    if (mgr->mFontNPalette != NULL) {
        FreeBlock(mgr->mFontNPalette);
    }
    if (mgr->mFontBPalette != NULL) {
        FreeBlock(mgr->mFontBPalette);
    }
    gMessageWindowMgr = NULL;
    return mgr;
}

void AddMessageWindow(MessageWindowMgr *mgr, MessageWindow *window, BOOL isAdded) {
    s32 i;
    if (IsMainScreenBg(window->mBgNumber) != FALSE) {
        if (mgr->mMainFontNPaletteBlock == NULL) {
            mgr->mMainFontNPaletteBlock = AllocInRange(gRangeAllocator, 32, TRUE);
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, (s32) FindOrLoadFontPalette(mgr, TRUE),
                                           (*mgr->mMainFontNPaletteBlock)->mStart, 32);
        }
    } else if (mgr->mSubFontNPaletteBlock == NULL) {
        mgr->mSubFontNPaletteBlock = AllocInRange(gRangeAllocator, 32, FALSE);
        gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, (s32) FindOrLoadFontPalette(mgr, TRUE),
                                       (*mgr->mSubFontNPaletteBlock)->mStart, 32);
    }
    if (isAdded == FALSE) {
        for (i = 0; i < 8; i++) {
            if (mgr->mWindows[i] == NULL) {
                mgr->mWindows[i] = window;
                break;
            }
        }
    }
}

void *FindOrLoadFontPalette(MessageWindowMgr *mgr, BOOL useFirst) {
    CompressibleFile file;
    void *data;
    InitFile(&file);
    if (useFirst != FALSE) {
        if (mgr->mFontNPalette == NULL) {
            OpenCompressibleFile(&file, "window/msgwin_font_n.dat");
            mgr->mFontNPalette = AllocBlock(GetFileDataSize(&file) / 2 * 2);
            ReadFileData(&file, mgr->mFontNPalette, 0);
            DC_FlushRange(mgr->mFontNPalette, GetFileDataSize(&file));
        }
        data = mgr->mFontNPalette;
        if (IsFileOpen(&file) != FALSE) {
            FS_CloseFile(&file);
        }
        return data;
    }
    if (mgr->mFontBPalette == NULL) {
        OpenCompressibleFile(&file, "window/msgwin_font_b.dat");
        mgr->mFontBPalette = AllocBlock(GetFileDataSize(&file) / 2 * 2);
        ReadFileData(&file, mgr->mFontBPalette, 0);
        DC_FlushRange(mgr->mFontBPalette, GetFileDataSize(&file));
    }
    data = mgr->mFontBPalette;
    if (IsFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
    return data;
}

HeapBlock **AllocFontPaletteBlock(MessageWindowMgr *mgr, u32 bgNum) {
    if (IsMainScreenBg(bgNum) != FALSE) {
        return AllocInRange(gRangeAllocator, 32, TRUE);
    }
    return AllocInRange(gRangeAllocator, 32, FALSE);
}

// Uploads the screen map runs that differ from the blank tile; a run reaching the end is skipped.
void UploadNonBlankCells(MessageWindowMgr *mgr, s32 bgNum, u32 blankTile) {
    BOOL inRun;
    s32 pos;
    u16 *screenMap;
    s32 runStart;
    s32 runLength;
    BgLoadFunc *loadFunc;
    screenMap = mgr->mScreenMap;
    inRun = FALSE;
    pos = inRun;
    loadFunc = &gMessageBgLoadFuncs[bgNum][0];
    for (; pos < 0x400; pos++) {
        if (inRun == FALSE) {
            if (blankTile != screenMap[pos]) {
                inRun = TRUE;
                runLength = 1;
                runStart = pos;
            }
        } else if (blankTile == screenMap[pos]) {
            (*loadFunc)(screenMap + runStart, runStart * 2, runLength * 2);
            inRun = FALSE;
        } else {
            runLength++;
        }
    }
}

// Updates every message window, redraws a changed layer and deletes the windows marked for it.
void UpdateMessageWindows(MessageWindowMgr *mgr) {
    s32 i;
    s32 dirtyIndex;
    u32 blankTile;
    u16 blankEntry[2];
    s32 bgNum = -1;
    s32 j;
    s32 slot;
    for (i = 0; i < 8; i++) {
        if (mgr->mWindows[i] != NULL) {
            UpdateMessageWindow(mgr->mWindows[i]);
        }
    }
    // Only one background layer is rebuilt per call.
    for (j = 0; j < 8; j++) {
        MessageWindow *window = mgr->mWindows[j];
        if (window != NULL && (window->mWindowFlags & MESSAGE_WINDOW_DIRTY) != 0 && window->mTextCharsBlock != NULL) {
            bgNum = window->mBgNumber;
            dirtyIndex = j;
            break;
        }
    }
    if (bgNum != -1) {
        MessageWindow **windowSlot = &mgr->mWindows[dirtyIndex];
        *(u16 *) blankEntry = GetBlockOffset((*windowSlot)->mBlankCharBlock) >> 5;
        MIi_CpuClear16(blankEntry[0], mgr->mScreenMap, 0x800);
        for (slot = 0; slot < 8; slot++) {
            MessageWindow *window = mgr->mWindows[slot];
            if (window != NULL && window->mTextCharsBlock != NULL && bgNum == window->mBgNumber) {
                WriteMessageTextCells(window, mgr->mScreenMap);
                WriteMessageBorderCells(mgr->mWindows[slot], mgr->mScreenMap);
                mgr->mWindows[slot]->mWindowFlags &= ~MESSAGE_WINDOW_DIRTY;
                mgr->mWindows[slot]->mWindowFlags &= ~MESSAGE_WINDOW_FORCE_DRAW;
            }
        }
        DC_FlushRange(mgr->mScreenMap, 0x800);
        if (mgr->mUploadNonBlankOnly == 0) {
            gMessageBgLoadFuncs[bgNum][0](mgr->mScreenMap, 0, 0x800);
        } else {
            blankTile = (GetBlockOffset((*windowSlot)->mBlankCharBlock) << 11) >> 16;
            UploadNonBlankCells(mgr, bgNum, blankTile);
        }
        if (mgr->mMainFontNPaletteBlock != NULL) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, FindOrLoadFontPalette(mgr, TRUE),
                                           bgNum = (*mgr->mMainFontNPaletteBlock)->mStart, 32);
        }
        if (mgr->mMainFontBPaletteBlock != NULL) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE, FindOrLoadFontPalette(mgr, FALSE),
                                           bgNum = (*mgr->mMainFontBPaletteBlock)->mStart, 32);
        }
        if (mgr->mSubFontNPaletteBlock != NULL) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, FindOrLoadFontPalette(mgr, TRUE),
                                           bgNum = (*mgr->mSubFontNPaletteBlock)->mStart, 32);
        }
        if (mgr->mSubFontBPaletteBlock != NULL) {
            gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG_PALETTE, FindOrLoadFontPalette(mgr, FALSE),
                                           bgNum = (*mgr->mSubFontBPaletteBlock)->mStart, 32);
        }
    }
    for (slot = 0; slot < 8; slot++) {
        MessageWindow *window = mgr->mWindows[slot];
        if (window != NULL && (window->mWindowFlags & MESSAGE_WINDOW_DELETE) > 0) {
            delete window;
            mgr->mWindows[slot] = NULL;
        }
    }
}

u32 FindOrLoadFontPaletteNumber(MessageWindowMgr *mgr, u32 bgNum, s32 useFirst) {
    if (IsMainScreenBg(bgNum) != FALSE) {
        if (useFirst != FALSE) {
            return (*mgr->mMainFontNPaletteBlock)->mStart >> 5;
        }
        if (mgr->mMainFontBPaletteBlock == NULL) {
            FindOrLoadFontPalette(mgr, useFirst);
            mgr->mMainFontBPaletteBlock = AllocFontPaletteBlock(mgr, bgNum);
        }
        return (*mgr->mMainFontBPaletteBlock)->mStart >> 5;
    }
    if (useFirst != FALSE) {
        return (*mgr->mSubFontNPaletteBlock)->mStart >> 5;
    }
    if (mgr->mSubFontBPaletteBlock == NULL) {
        FindOrLoadFontPalette(mgr, useFirst);
        mgr->mSubFontBPaletteBlock = AllocFontPaletteBlock(mgr, bgNum);
    }
    return (*mgr->mSubFontBPaletteBlock)->mStart >> 5;
}

void RemoveMessageWindow(MessageWindowMgr *mgr, MessageWindow *window) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (mgr->mWindows[i] == window) {
            mgr->mWindows[i] = NULL;
        }
    }
}

MessageWindow *FindMessageWindowByKind(MessageWindowMgr *mgr, u8 kind) {
    s32 i;
    for (i = 0; i < 8; i++) {
        MessageWindow *window = mgr->mWindows[i];
        if (window != NULL && kind == window->mKind) {
            return window;
        }
    }
    return NULL;
}

void RequestMessageForceDraw(MessageWindowMgr *mgr, s32 bgNum) {
    s32 i;
    for (i = 0; i < 8; i++) {
        MessageWindow *window = mgr->mWindows[i];
        if (window != NULL && bgNum == window->mBgNumber) {
            window->mWindowFlags |= MESSAGE_WINDOW_FORCE_DRAW;
        }
    }
}

BOOL IsMessageWindowAdded(MessageWindowMgr *mgr, MessageWindow *window) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (mgr->mWindows[i] == window) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb off
