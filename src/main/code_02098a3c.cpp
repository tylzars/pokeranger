#include "main/code_02098a3c.h"
#include "main/code_0201c9c4.h"
#include "main/code_0209aaf8.h"
#include "main/code_02029ee4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029d60.h"
#include "main/code_0202a088.h"
#include "main/code_020346f0.h"
#include "main/code_020b6508.h"
#include "main/code_0206fd84.h"
#include "main/code_020b4f84.h"
#include "main/code_020b5148.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b45b8.h"
#include "code_020cbe2c.h"
#include "code_020c833c.h"
#include "main/code_020147d4.h"
#include "main/code_020148d4.h"
#include "main/code_02001afc.h"
#include "main/code_020b44a0.h"
#include "main/code_020b51f8.h"
#include "main/code_02097e70.h"
#include "main/code_02097e5c.h"
#include "main/code_02003260.h"
#include "main/code_0201c21c.h"
#include "main/code_020b2bd4.h"
#include "main/code_020b46d8.h"
#include "cpu_copy_fill_2.h"
#include "main/code_0201cf54.h"
#include "main/code_0201cff4.h"
#include "main/code_020621c0.h"
#include "main/code_0201cf50.h"
#include "main/code_020b447c.h"
#include "types.h"
#include "main/code_02096af4.h"
#include "main/code_02053f70.h"
#include "main/code_02097c4c.h"
#include "main/code_02001af4.h"
#include "main/code_0201a3d8.h"
#include "main/code_0209b2f0.h"
#include "main/code_020a5584.h"
#include "main/code_020a604c.h"
#include "main/code_02097f4c.h"
#include "main/code_02047210.h"

#pragma thumb on

static const MessageColors gHighlightColorsFF07 = {2, 5, 15};
static const MessageColors gDefaultTextColors = {1, 5, 15};
static const MessageColors gDefaultKindHighlightColors = {1, 5, 15};
static const MessageColors gHighlightColorsKind0 = {3, 5, 15};
static const MessageColors gHighlightColorsKind2 = {4, 5, 15};
static const MessageColors gHighlightColorsKind1 = {2, 5, 15};
static char gFont10x11DatName[] = "font10x11.dat";
static char gPtbl10x11DatName[] = "ptbl10x11.dat";
static const MessageColors gDefaultHighlightColors = {3, 5, 15};
MessageWindowMgr *gMessageWindowMgr;
static char gMsgwin8CgDatName[] = "window/msgwin8_cg.dat";
static char gMsgwin3CgDatName[] = "window/msgwin3_cg.dat";
static char gMsgwin0ClDatName[] = "window/msgwin0_cl.dat";
static char gMsgwin1ClDatName[] = "window/msgwin1_cl.dat";
static char gMsgwin2CgDatName[] = "window/msgwin2_cg.dat";
static char gMsgwin0BClDatName[] = "window/msgwin0_b_cl.dat";
static char gMsgwin2ClDatName[] = "window/msgwin2_cl.dat";
static char gMsgwin3ClDatName[] = "window/msgwin3_cl.dat";
static char gMsgwin4CgDatName[] = "window/msgwin4_cg.dat";
#pragma explicit_zero_data on
static char gEmptyStyleFileName[] = "";
#pragma explicit_zero_data reset
static char gMsgwin2BClDatName[] = "window/msgwin2_b_cl.dat";
static char gMsgwin8ClDatName[] = "window/msgwin8_cl.dat";
static char gMsgwin5ClDatName[] = "window/msgwin5_cl.dat";
static char gMsgwin4BClDatName[] = "window/msgwin4_b_cl.dat";
static char gMsgwin6CgDatName[] = "window/msgwin6_cg.dat";
static char gMsgwin5BClDatName[] = "window/msgwin5_b_cl.dat";
static MessageFontEntry gMessageFonts[1] = {
    {0, gFont10x11DatName, gPtbl10x11DatName, 0xa, 0xe},
};
static char gMsgwin6ClDatName[] = "window/msgwin6_cl.dat";
static char gMsgwin6BClDatName[] = "window/msgwin6_b_cl.dat";
static char gMsgwin7CgDatName[] = "window/msgwin7_cg.dat";
static char gMsgwin7ClDatName[] = "window/msgwin7_cl.dat";
static const MessageColors gHighlightColorsFF06 = {3, 5, 15};
static char gMsgwin11CgDatName[] = "window/msgwin11_cg.dat";
static char gMsgwin9CgDatName[] = "window/msgwin9_cg.dat";
static MessageWindow *gMessageWindow;
static char gMsgwin7BClDatName[] = "window/msgwin7_b_cl.dat";
static char gMsgwin8BClDatName[] = "window/msgwin8_b_cl.dat";
static char gMsgwin9ClDatName[] = "window/msgwin9_cl.dat";
static char gMsgwin9BClDatName[] = "window/msgwin9_b_cl.dat";
static char gMsgwin0CgDatName[] = "window/msgwin0_cg.dat";
static char gMsgwin1CgDatName[] = "window/msgwin1_cg.dat";
static BgLoadFunc gMessageBgLoadFuncs[8][2] = {
    QueueBg0ScreenUpload,    QueueBg0CharsUpload,    QueueBg1ScreenUpload,    QueueBg1CharsUpload,
    QueueBg2ScreenUpload,    QueueBg2CharsUpload,    QueueBg3ScreenUpload,    QueueBg3CharsUpload,
    QueueSubBg0ScreenUpload, QueueSubBg0CharsUpload, QueueSubBg1ScreenUpload, QueueSubBg1CharsUpload,
    QueueSubBg2ScreenUpload, QueueSubBg2CharsUpload, QueueSubBg3ScreenUpload, QueueSubBg3CharsUpload,
};
static char gMsgwin1BClDatName[] = "window/msgwin1_b_cl.dat";
static char gMsgwin4ClDatName[] = "window/msgwin4_cl.dat";
static char gMsgwin5CgDatName[] = "window/msgwin5_cg.dat";
static char gMsgwin3BClDatName[] = "window/msgwin3_b_cl.dat";
static char gMsgwin10CgDatName[] = "window/msgwin10_cg.dat";
static char gMsgwin10BClDatName[] = "window/msgwin10_b_cl.dat";
static char gMsgwin11BClDatName[] = "window/msgwin11_b_cl.dat";
static char gMsgwin10ClDatName[] = "window/msgwin10_cl.dat";
static char gMsgwin11ClDatName[] = "window/msgwin11_cl.dat";
static MessageWindowStyle gMessageWindowStyles[17] = {
    {gEmptyStyleFileName, gEmptyStyleFileName, gEmptyStyleFileName, 0},
    {gMsgwin0CgDatName, gMsgwin0ClDatName, gMsgwin0BClDatName, 0},
    {gMsgwin0CgDatName, gMsgwin0ClDatName, gMsgwin0BClDatName, 1},
    {gMsgwin0CgDatName, gMsgwin0ClDatName, gMsgwin0BClDatName, 2},
    {gMsgwin0CgDatName, gMsgwin0ClDatName, gMsgwin0BClDatName, 3},
    {gMsgwin0CgDatName, gMsgwin0ClDatName, gMsgwin0BClDatName, 4},
    {gMsgwin1CgDatName, gMsgwin1ClDatName, gMsgwin1BClDatName, 0},
    {gMsgwin2CgDatName, gMsgwin2ClDatName, gMsgwin2BClDatName, 0},
    {gMsgwin3CgDatName, gMsgwin3ClDatName, gMsgwin3BClDatName, 0},
    {gMsgwin4CgDatName, gMsgwin4ClDatName, gMsgwin4BClDatName, 0},
    {gMsgwin5CgDatName, gMsgwin5ClDatName, gMsgwin5BClDatName, 0},
    {gMsgwin6CgDatName, gMsgwin6ClDatName, gMsgwin6BClDatName, 0},
    {gMsgwin7CgDatName, gMsgwin7ClDatName, gMsgwin7BClDatName, 0},
    {gMsgwin8CgDatName, gMsgwin8ClDatName, gMsgwin8BClDatName, 0},
    {gMsgwin9CgDatName, gMsgwin9ClDatName, gMsgwin9BClDatName, 0},
    {gMsgwin10CgDatName, gMsgwin10ClDatName, gMsgwin10BClDatName, 0},
    {gMsgwin11CgDatName, gMsgwin11ClDatName, gMsgwin11BClDatName, 0},
};

void QueueMessagePlttLoad(s32 bgNumber, void *source, u32 offset, s32 size) {
    switch (bgNumber) {
        case 0:
        case 1:
        case 2:
        case 3:
            QueueCallThreeArgs(gCallQueue, 0x36, (s32) source, offset, size);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            QueueCallThreeArgs(gCallQueue, 0x67, (s32) source, offset, size);
            break;
        case 8:
        case 9:
            break;
    }
}

static inline BOOL IsMessageFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetPaddedFileSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

MessageWindowObject::MessageWindowObject(s32 b, s32 c, s32 d, u8 *e) : Obj(0) {
    DataFile g;
    CompressibleFile f;
    InitFile(&f);
    ClearDataFile(&g);
    mFileData = NULL;
    mOwnsVram = TRUE;
    switch (b) {
        case MESSAGE_OBJECT_NEXT_MSG:
            mPaletteCount = 1;
            OpenCompressibleFile(&f, "obj_next_msg.dat");
            mFileData = AllocBlock(GetPaddedFileSize(&f, 1));
            ReadFileData(&f, mFileData, 0);
            DC_FlushRange(mFileData, GetFileDataSize(&f));
            LoadDataFileData(&g, mFileData, GetFileDataSize(&f));
            mDesc = GetDataFileEntry(&g, 0);
            SetMessageObjectPosition(this, c, d);
            SetObjParked(this, FALSE);
            SetObjDesc(this, mDesc, mPaletteCount, TRUE);
            break;
        case MESSAGE_OBJECT_MSG_ICON:
            mPaletteCount = 1;
            OpenCompressibleFile(&f, "obj_msg_icon.dat");
            mFileData = AllocBlock(GetPaddedFileSize(&f, 1));
            ReadFileData(&f, mFileData, 0);
            DC_FlushRange(mFileData, GetFileDataSize(&f));
            LoadDataFileData(&g, mFileData, GetFileDataSize(&f));
            mDesc = GetDataFileEntry(&g, 0);
            SetMessageObjectPosition(this, c - 10, d - 11);
            SetObjParked(this, FALSE);
            SetObjDesc(this, mDesc, mPaletteCount, TRUE);
            break;
        default:
            mPaletteCount = 4;
            SetObjDesc(this, e, mPaletteCount, TRUE);
            mDesc = e;
            SetObjAnim(this, b - 3);
            SetMessageObjectPosition(this, c - 10, d - 11);
            break;
    }
    mKind = b;
    if (IsMessageFileOpen(&f) != FALSE) {
        FS_CloseFile(&f);
    }
}

MessageWindowObject::MessageWindowObject(Obj &a, s32 b, s32 c, s32 d) : Obj(a) {
    mOwnsVram = FALSE;
    mFileData = NULL;
    SetMessageObjectPosition(this, c - 10, d - 11);
    SetObjParked(this, FALSE);
    SetObjAnim(this, b - 3);
    mKind = b;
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

MessageWindow::MessageWindow(MessageWindowParams *b) {
    gMessageWindow = this;
    InitWindow(b);
}

MessageWindow::MessageWindow(s32 b, s32 c, s32 d, s32 e, s32 f) {
    MessageWindowParams s;
    gMessageWindow = this;
    s.mBgNumber = b;
    s.mCol = c;
    s.mRow = d;
    s.mWidth = e;
    s.mHeight = f;
    MessageColors t = gDefaultTextColors;
    s.mTextColors = t;
    MessageColors u = gDefaultHighlightColors;
    s.mHighlightColors = u;
    s.mFontId = 0;
    s.mStyle = gGameData->mMessageWindowStyle;
    InitWindow(&s);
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
void MessageWindow::InitWindow(MessageWindowParams *params) {
    CompressibleFile f;
    MissionState *missionState;
    s32 i;
    FontHolder *fonts;
    s32 fontId;
    MessageFontEntry *entry;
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
    mBlankChar = AllocBlock(0x20);
    for (i = 0; i < 32; i++) {
        ((u8 *) mBlankChar)[i] = 0;
    }
    InitMessageBitmap(this, params->mWidth, params->mHeight, 0);
    fonts = gFontHolder;
    fontId = params->mFontId;
    if (fonts[fontId].mFont == NULL) {
        entry = gMessageFonts;
        for (i = 0; i < 1; i++) {
            if (fontId == gMessageFonts[i].mFontId) {
                entry = &gMessageFonts[i];
                break;
            }
        }
        font = new FontData;
        if (font != NULL) {
            u8 glyphHeight = entry->mGlyphHeight;
            widthFileName = entry->mWidthFileName;
            glyphFileName = entry->mGlyphFileName;
            font->mCellWidth = entry->mCellWidth;
            font->mGlyphHeight = glyphHeight;
            InitAndOpenFile(&f, glyphFileName);
            size = GetFileDataSize(&f);
            font->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&f, font->mGlyphs, 0);
            DC_FlushRange(font->mGlyphs, size);
            OpenCompressibleFile(&f, widthFileName);
            size = GetFileDataSize(&f);
            font->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&f, font->mWidths, 0);
            DC_FlushRange(font->mWidths, size);
            if (IsMessageFileOpen(&f) != FALSE) {
                FS_CloseFile(&f);
            }
        }
        fonts[fontId].mFont = font;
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
    mFgmHandle.Play(31);
    mKeyWaitFgmNumber = 0x22;
    mEndFgmNumber = 0x20;
}

void MessageWindow::ResetFlagsAndArgs() {
    mWindowFlags = 0;
    mWindowFlags = mWindowFlags | MESSAGE_WINDOW_DIRTY;
    mArgs.mPokemonId1 = gMessageWindowMgr->mPokemonId1;
    mArgs.mPokemonId2 = gMessageWindowMgr->mPokemonId2;
    mArgs.mPokemonId3 = gMessageWindowMgr->mPokemonId3;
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

void MessageWindow::ReleaseVram(s32 shouldFree) {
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
        if (IsMessageFileOpen(&file) != FALSE) {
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
        gMessageBgLoadFuncs[bgNum][1]((s32) mBorderCharsFile, GetBlockOffset(mBorderCharsBlock), size);
    }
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
    if (IsMessageFileOpen(&file) != FALSE) {
        FS_CloseFile(&file);
    }
}

void SetMessageWindowPalette(MessageWindow *window, s32 useFirst) {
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
            if (IsMessageFileOpen(&file) != FALSE) {
                FS_CloseFile(&file);
            }
            break;
        default:
            if (mIconFile != NULL) {
                if (IsMessageFileOpen(&file) != FALSE) {
                    FS_CloseFile(&file);
                }
            } else {
                OpenCompressibleFile(&file, "menu/icon_zukanwaza.dat");
                mIconFile = AllocBlock(GetPaddedFileSize(&file, 1));
                ReadFileData(&file, mIconFile, 0);
                DC_FlushRange(mIconFile, GetFileDataSize(&file));
                LoadDataFileData(&dataFile, mIconFile, GetFileDataSize(&file));
                mIconDesc = GetDataFileEntry(&dataFile, 0);
                if (IsMessageFileOpen(&file) != FALSE) {
                    FS_CloseFile(&file);
                }
            }
            break;
    }
}

MessageWindowObject *MessageWindow::CreateObject(s32 kind, s32 x, s32 y) {
    MessageWindowObject *object;
    if ((u32) (kind - 1) <= 1) {
        object = new MessageWindowObject(kind, x, y, mIconDesc);
    } else if (mSourceObject != NULL) {
        object = new MessageWindowObject(*mSourceObject, kind, x, y);
    } else {
        object = new MessageWindowObject(kind, x, y, mIconDesc);
        mSourceObject = object;
    }
    return object;
}

void MessageWindow::ShowObject(s32 kind, s32 x, s32 y, s32 shouldReuse) {
    MessageWindowObject *object;
    if (shouldReuse == TRUE) {
        object = FindMessageObjectByKind(mObjects, kind);
        if (object != 0) {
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

void MessageWindow::DeleteObjects(MessageWindowObject *b) {
    if (b != NULL) {
        DeleteObjects(b->mNext);
        delete b;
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

static inline s32 GetPrintGlyphAdvance(MessageWindow *a, s32 g) {
    s32 h;
    if ((a->mFlags & MESSAGE_BITMAP_PROPORTIONAL) != 0) {
        FontData *p = a->mFont;
        if (g < 32) {
            h = 0;
        } else {
            h = *(p->mWidths + g - 32);
            if (h == 0) {
                h = 3;
            }
        }
    } else {
        h = a->mFont->mCellWidth;
    }
    return h;
}

void MessageWindow::PrintGlyph(s32 code, s32 keepPen) {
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
            MessageColors colors = gHighlightColorsKind0;
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
        case 1: {
            MessageColors colors = gHighlightColorsKind1;
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
        case 2: {
            MessageColors colors = gHighlightColorsKind2;
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
        default: {
            MessageColors colors = gDefaultKindHighlightColors;
            mHighlightColors.mTextColor = colors.mTextColor;
            mHighlightColors.mSecondColor = colors.mSecondColor;
            mHighlightColors.mBackColor = colors.mBackColor;
            break;
        }
    }
}

#pragma thumb off

#pragma thumb on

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
#pragma thumb off

#pragma thumb on

void SetupMessageWindowBg(MessageWindow *window, u32 bgNum) {
    window->ReleaseVram(TRUE);
    window->mBgNumber = bgNum;
    AddMessageWindow(gMessageWindowMgr, window, TRUE);
    window->InitTextVram(window->mWidth, window->mHeight);
    window->LoadStyle();
}

#pragma thumb off

#pragma thumb on

struct MessageColorsView {
    /* 00 */ u32 mUnk_00[3];
};

static inline s32 GetAllowedPressedKeys(InputMgr *p) {
    Unk02001af4 *q = &p->mDirectInput;
    return GetPressedKeys(q) & GetTouchOrKeyMask(q);
}

void MessageWindow::ExecCodes() {
    MessageColorsView words1;
    MessageColorsView words2;
    s32 printedCount = 0;
    BOOL isWaiting = FALSE;
    BOOL isPressed;
    s32 code;
    s32 x;
    s32 y;
    Unk02001af4 *keys;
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
    MessageColors colorsFF06 = gHighlightColorsFF06;
    MessageColors colorsFF07 = gHighlightColorsFF07;
    while (mPrintTimer == 0) {
        code = *mNextCode;
        switch (code) {
            case MSG_CODE_END:
                isPressed = GetAllowedPressedKeys(gInputMgr) ? TRUE : FALSE;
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
                PlaySharedStream((u8 *) this + 0x108, *mNextCode, 0);
                break;
            case MSG_CODE_SOUND:
            case MSG_CODE_SOUND_FF08:
                mNextCode = mNextCode + 1;
                func_020a5b90(*mNextCode);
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
                SetMessageColors(this, *(MessageColors *) &gMessageColorsFF01);
                break;
            case MSG_CODE_COLORS_FF02:
                SetMessageColors(this, *(MessageColors *) &gMessageColorsFF02);
                break;
            case MSG_CODE_COLORS_FF03:
                SetMessageColors(this, *(MessageColors *) &gMessageColorsFF03);
                break;
            case MSG_CODE_COLORS_FF04:
                SetMessageColors(this, *(MessageColors *) &gMessageColorsFF04);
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
                mSavedPenPositions[*mNextCode * 2] = x;
                savedPos = &mSavedPenPositions[*mNextCode * 2];
                savedPos[1] = y;
                break;
            }
            case MSG_CODE_RESTORE_PEN:
                mNextCode = mNextCode + 1;
                {
                    u8 *savedPos = (u8 *) this + *mNextCode * 2;
                    y = savedPos[0xf1];
                    x = savedPos[0xf0];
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

const MessageColors gMessageColorsFF03 = {3, 5, 15};
const MessageColors gMessageColorsFF01 = {2, 5, 15};
const MessageColors gMessageColorsFF02 = {4, 5, 15};
const MessageColors gMessageColorsFF04 = {6, 7, 15};

#pragma thumb off

#pragma thumb on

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
    gMessageBgLoadFuncs[bgNum][1]((s32) window->mBlankChar, GetBlockOffset(window->mBlankCharBlock), 32);
    DC_FlushRange(pixels, size);
    bgNum = window->mBgNumber;
    gMessageBgLoadFuncs[bgNum][1]((s32) pixels, GetBlockOffset(window->mTextCharsBlock), size);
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

void AddMessageWindow(MessageWindowMgr *mgr, MessageWindow *window, s32 isAdded) {
    s32 i;
    if (IsMainScreenBg(window->mBgNumber) != FALSE) {
        if (mgr->mMainFontNPaletteBlock == NULL) {
            mgr->mMainFontNPaletteBlock = AllocInRange(gRangeAllocator, 32, TRUE);
            QueueCallThreeArgs(gCallQueue, 54, (s32) FindOrLoadFontPalette(mgr, TRUE),
                               (*mgr->mMainFontNPaletteBlock)->mStart, 32);
        }
    } else if (mgr->mSubFontNPaletteBlock == NULL) {
        mgr->mSubFontNPaletteBlock = AllocInRange(gRangeAllocator, 32, FALSE);
        QueueCallThreeArgs(gCallQueue, 103, (s32) FindOrLoadFontPalette(mgr, TRUE),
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

static inline BOOL IsFontFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

void *FindOrLoadFontPalette(MessageWindowMgr *mgr, s32 useFirst) {
    CompressibleFile f;
    void *data;
    InitFile(&f);
    if (useFirst != FALSE) {
        if (mgr->mFontNPalette == NULL) {
            OpenCompressibleFile(&f, "window/msgwin_font_n.dat");
            mgr->mFontNPalette = AllocBlock(GetFileDataSize(&f) / 2 * 2);
            ReadFileData(&f, mgr->mFontNPalette, 0);
            DC_FlushRange(mgr->mFontNPalette, GetFileDataSize(&f));
        }
        data = mgr->mFontNPalette;
        if (IsFontFileOpen(&f) != FALSE) {
            FS_CloseFile(&f);
        }
        return data;
    }
    if (mgr->mFontBPalette == NULL) {
        OpenCompressibleFile(&f, "window/msgwin_font_b.dat");
        mgr->mFontBPalette = AllocBlock(GetFileDataSize(&f) / 2 * 2);
        ReadFileData(&f, mgr->mFontBPalette, 0);
        DC_FlushRange(mgr->mFontBPalette, GetFileDataSize(&f));
    }
    data = mgr->mFontBPalette;
    if (IsFontFileOpen(&f) != FALSE) {
        FS_CloseFile(&f);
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
            (*loadFunc)((s32) (screenMap + runStart), runStart * 2, runLength * 2);
            inRun = FALSE;
        } else {
            runLength++;
        }
    }
}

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
            gMessageBgLoadFuncs[bgNum][0]((s32) mgr->mScreenMap, 0, 0x800);
        } else {
            blankTile = (GetBlockOffset((*windowSlot)->mBlankCharBlock) << 11) >> 16;
            UploadNonBlankCells(mgr, bgNum, blankTile);
        }
        if (mgr->mMainFontNPaletteBlock != NULL) {
            QueueCallThreeArgs(gCallQueue, 54, (s32) FindOrLoadFontPalette(mgr, TRUE),
                               bgNum = (*mgr->mMainFontNPaletteBlock)->mStart, 32);
        }
        if (mgr->mMainFontBPaletteBlock != NULL) {
            QueueCallThreeArgs(gCallQueue, 54, (s32) FindOrLoadFontPalette(mgr, FALSE),
                               bgNum = (*mgr->mMainFontBPaletteBlock)->mStart, 32);
        }
        if (mgr->mSubFontNPaletteBlock != NULL) {
            QueueCallThreeArgs(gCallQueue, 103, (s32) FindOrLoadFontPalette(mgr, TRUE),
                               bgNum = (*mgr->mSubFontNPaletteBlock)->mStart, 32);
        }
        if (mgr->mSubFontBPaletteBlock != NULL) {
            QueueCallThreeArgs(gCallQueue, 103, (s32) FindOrLoadFontPalette(mgr, FALSE),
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

#pragma thumb off

#pragma thumb on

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
        if (window != 0 && kind == window->mKind) {
            return window;
        }
    }
    return NULL;
}

#pragma thumb off

#pragma thumb on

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
