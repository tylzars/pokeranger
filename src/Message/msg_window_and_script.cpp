#include "Message/msg_window_and_script.h"
#include "Message/msg_window_and_mgr.h"
#include "Input/input_key_getters.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "Memory/region_allocator.h"
#include "Memory/region_block_offset.h"
#include "Memory/range_allocator.h"
#include "Menu/menu_screens.h"
#include "Sprite/obj_vram_free.h"
#include "Sprite/obj_position_and_draw_settings.h"
#include "Sprite/obj_park.h"
#include "Sprite/obj_set_desc.h"
#include "Message/text_printer.h"
#include "Math/vector_arithmetic.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "File/file_seek.h"
#include "File/compressible_file_open.h"
#include "File/file_init_and_open.h"
#include "processor_copy_and_fill_loops.h"
#include "background_sprite_and_palette_loading.h"
#include "file_open_read_and_seek.h"
#include "Memory/region_allocator_global.h"
#include "File/compressible_file.h"
#include "Sprite/obj_attr_bits_and_parked.h"
#include "Memory/range_allocator_global.h"
#include "Graphics/bg_chars_blocks.h"
#include "Map/map_bg.h"
#include "Memory/block_heap.h"
#include "Memory/region_alloc_main_sub.h"
#include "Message/message_window.h"
#include "Capture/flash_palette_and_table_includes.h"
#include "Sound/stream_and_waza_sound.h"
#include "Sound/sound_mgr.h"

MsgWindowMgr *gMsgWindowMgr;

KeyWaitObj::KeyWaitObj() : ObjBase(0, 0) {
    LoadDataFile("obj_next_msg.dat");
    mStandDesc = FindDesc("standObjDesc");
    SetKeyWaitObjParked(this, TRUE);
    Vec3 position;
    SetVec(&position, 0x100, 0x100, 0x800);
    SetObjPositionVec(this, &position);
}

void SetKeyWaitObjParked(KeyWaitObj *obj, s32 parked) {
    SetObjParked(obj, parked);
    if (parked == FALSE) {
        SetObjDesc(obj, obj->mStandDesc, 1, TRUE);
    } else {
        FreeObjCharsVram(obj);
        FreeObjPaletteVram(obj);
    }
}

MsgWindow::MsgWindow()
    : mPrev(0), mNext(0), mIsLinked(0), mCharsBlock(0), mTextPrinter(), mScreenMapPending(0), mCharsPending(0),
      mTextIndex(-1), mNewlineDelay(0), mCharDelay(0), mKeyWaitPending(0), mKeyDownFrames(0) {}

MsgWindow::~MsgWindow() {
    if (mCharsBlock != NULL) {
        if (mBgNumber < 4) {
            FreeMainRegionBlock(gRegionAllocator, &mCharsBlock->mNode);
        } else {
            FreeSubRegionBlock(gRegionAllocator, &mCharsBlock->mNode);
        }
    }
}

void UpdateMsgWindow(MsgWindow *win) {
    if (win->mTextIndex != -1) {
        InputState *keys = &gInputMgr->mInput;
        if ((GetHeldKeys(keys) & GetTouchOrKeyMask(keys)) != 0) {
            if (win->mKeyDownFrames < MSG_SKIP_KEY_DOWN_FRAMES) {
                win->mKeyDownFrames = win->mKeyDownFrames + 1;
            } else {
                win->mPrintTimer = 0;
            }
        } else {
            win->mKeyDownFrames = 0;
        }
        if (win->mPrintTimer != 0) {
            win->mPrintTimer = win->mPrintTimer - 1;
            return;
        }
        if (win->mTextPrinter.mScrollRemaining != 0) {
            ScrollRemainingTextRows(&win->mTextPrinter);
            win->mCharsPending = TRUE;
            return;
        }
        if (win->mKeyWaitPending != 0) {
            UpdateMsgWindowKeyWait(gMsgWindowMgr, win);
            return;
        }
        while (win->mPrintTimer == 0 && win->mTextIndex != -1 && IsMsgWindowScrolling(win) == FALSE &&
               win->mKeyWaitPending == 0) {
            ProcessMsgWindowCode(win);
        }
    } else {
        win->mKeyDownFrames = 0;
    }
}

void UploadMsgWindow(MsgWindow *msgWindow) {
    if (msgWindow->mCharsPending != 0) {
        DC_FlushRange(msgWindow->mTextPrinter.mPixels, msgWindow->mTextPrinter.mPixelsSize);
        u32 *pixels = msgWindow->mTextPrinter.mPixels;
        msgWindow->mUploadCharsFunc(pixels, GetMsgWindowCharsOffset(msgWindow),
                                    msgWindow->mTextPrinter.mPixelsSize);
        msgWindow->mCharsPending = FALSE;
    }
    if (msgWindow->mScreenMapPending != 0) {
        s32 i;
        DC_FlushRange(msgWindow->mScreenMap, GetMsgWindowScreenMapSize(msgWindow));
        for (i = 0; i < msgWindow->mHeight; i++) {
            msgWindow->mUploadScreenMapFunc(&msgWindow->mScreenMap[msgWindow->mWidth * i],
                                            i * 64 + GetMsgWindowScreenOffset(msgWindow), msgWindow->mWidth * 2);
        }
        msgWindow->mScreenMapPending = FALSE;
    }
}

void OpenMsgWindow(MsgWindow *win, u8 col, u8 row) {
    win->mCol = col;
    win->mRow = row;
    RefreshMsgWindow(win);
}

void RefreshMsgWindow(MsgWindow *win) {
    ClearMsgWindowText(win);
    win->BuildBorder();
    FillMsgWindowTextCells(win);
    win->mScreenMapPending = TRUE;
}

void CloseMsgWindow(MsgWindow *win) {
    ClearMsgWindowScreenMap(win);
    if (win->mCharsBlock != NULL) {
        if (win->mBgNumber < 4) {
            FreeMainRegionBlock(gRegionAllocator, &win->mCharsBlock->mNode);
        } else {
            FreeSubRegionBlock(gRegionAllocator, &win->mCharsBlock->mNode);
        }
        win->mCharsBlock = NULL;
    }
}

void ClearMsgWindowScreenMap(MsgWindow *win) {
    MI_CpuFill8(win->mScreenMap, 0, GetMsgWindowScreenMapSize(win));
    win->mScreenMapPending = TRUE;
}

void PrintMsgWindowChar(MsgWindow *win, s32 code) {
    PrintChar(&win->mTextPrinter, code);
    win->mCharsPending = TRUE;
}

void ClearMsgWindowText(MsgWindow *win) {
    ClearTextBuffer(&win->mTextPrinter);
    win->mCharsPending = TRUE;
}

void PrintMsgWindowNewline(MsgWindow *win) {
    PrintTextNewline(&win->mTextPrinter);
}

void ScrollMsgWindowText(MsgWindow *win) {
    ScrollRemainingTextRows(&win->mTextPrinter);
    win->mCharsPending = TRUE;
}

BOOL IsMsgWindowScrolling(MsgWindow *win) {
    if (win->mTextPrinter.mScrollRemaining != 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL IsMsgWindowPrinting(MsgWindow *win) {
    return win->mTextIndex != -1;
}

void ClearMsgWindowKeyWait(MsgWindow *win) {
    win->mKeyWaitPending = FALSE;
}

void SetMsgWindowTextColors(MsgWindow *win, u8 textColor, u8 secondColor, u8 backColor) {
    SetTextColors(&win->mTextPrinter, textColor, secondColor, backColor);
}

u32 GetMsgWindowPenX(MsgWindow *win) {
    s32 originX = (win->mCol + win->mTextCol) * 8;
    return originX + win->mTextPrinter.mPenX;
}

u32 GetMsgWindowPenY(MsgWindow *win) {
    s32 originY = (win->mRow + win->mTextRow) * 8;
    return originY + win->mTextPrinter.mPenY;
}

void ProcessMsgWindowCode(MsgWindow *win) {
    u16 code = win->mText[win->mTextIndex];
    switch (code) {
        case MSG_CODE_END:
            win->mTextIndex = -1;
            return;
        case '\n':
            PrintMsgWindowNewline(win);
            win->mPrintTimer = win->mNewlineDelay;
            win->mTextIndex = win->mTextIndex + 1;
            return;
        case MSG_CODE_CLEAR:
            ClearMsgWindowText(win);
            win->mTextIndex = win->mTextIndex + 1;
            return;
        case MSG_CODE_KEY_WAIT:
            win->mKeyWaitPending = TRUE;
            win->mTextIndex = win->mTextIndex + 1;
            return;
    }
    PrintChar(&win->mTextPrinter, code);
    win->mCharsPending = TRUE;
    win->mPrintTimer = win->mCharDelay;
    win->mTextIndex = win->mTextIndex + 1;
}

u32 GetMsgWindowScreenOffset(MsgWindow *win) {
    return (win->mCol + (win->mRow << 5)) * 2;
}

u32 GetMsgWindowScreenMapSize(MsgWindow *win) {
    return win->mHeight * win->mWidth * 2;
}

u32 GetMsgWindowCharsOffset(MsgWindow *win) {
    return GetBlockOffset(win->mCharsBlock);
}

u32 GetMsgWindowFirstTile(MsgWindow *win) {
    return (GetBlockOffset(win->mCharsBlock) << 11) >> 16;
}

void FillMsgWindowTextCells(MsgWindow *win) {
    u16 entry = (win->mPaletteIndex << 12) + GetMsgWindowFirstTile(win);
    s32 i;
    s32 j;
    for (i = 0; i < win->mTextHeight; i++) {
        for (j = 0; j < win->mTextWidth; j++) {
            win->mScreenMap[win->mTextCol + (j + win->mWidth * (i + win->mTextRow))] = entry;
            entry = entry + 1;
        }
    }
}

void MsgWindow::BuildBorder() {
    if (mHasBorder != FALSE) {
        u16 base = mBorderTile + (mPaletteIndex << 12);
        s32 right = mWidth - 1;
        s32 bottom = (mHeight - 1) * mWidth;
        mScreenMap[0] = base;
        mScreenMap[right] = base + 2;
        mScreenMap[bottom] = base + 6;
        mScreenMap[bottom + right] = base + 8;
        u16 bottomEntry = base + 7;
        s32 i;
        for (i = 1; i < right; i++) {
            mScreenMap[i] = base + 1;
            mScreenMap[bottom + i] = bottomEntry;
        }
        s32 j = 1;
        s32 leftEntry = base + 3;
        s32 rightEntry = base + 5;
        for (; j < mHeight - 1; j++) {
            mScreenMap[j * mWidth] = leftEntry;
            mScreenMap[right + j * mWidth] = rightEntry;
        }
    }
}

FontData *FindOrLoadFont(FontData **fonts, s32 slot) {
    if (fonts[slot] == NULL) {
        FontTableRow *row = gMenuFontTable;
        s32 i;
        for (i = 0; i < 1; i++) {
            FontTableRow *candidate = &gMenuFontTable[i];
            if (slot == candidate->mId) {
                row = candidate;
                break;
            }
        }
        fonts[slot] = CreateFont(row);
    }
    return fonts[slot];
}

MsgWindowMgr::MsgWindowMgr()
    : mTextReader(0x400), mFont(), mClosesWindowOnKey(0), mWindow(), mWindowKind(0), mCharsBlock(0), mPaletteBlock(0),
      mWindowHead(0), mCloseDelayTimer(0), mScript(), mKeyWaitObj(0) {
    gMsgWindowMgr = this;
    mKeyWaitObj = new KeyWaitObj;
    HideKeyWaitObj(this);
}

MsgWindowMgr::~MsgWindowMgr() {
    while (mWindowHead != NULL) {
        RemoveMsgWindow(this, mWindowHead);
    }
    ReleaseMsgWindowVram(this);
    if (mKeyWaitObj != NULL) {
        delete mKeyWaitObj;
    }
    gMsgWindowMgr = NULL;
}

void LoadDefaultMsgWindowKind(MsgWindowMgr *mgr) {
    LoadMsgWindowKind(mgr, 1);
}

// Loads the border tiles and window palettes of a kind, unless it is already loaded.
void LoadMsgWindowKind(MsgWindowMgr *mgr, s32 kind) {
    CompressibleFile charsFile;
    CompressibleFile palFile;
    CompressibleFile palBFile;
    if (kind != 0 && kind != mgr->mWindowKind) {
        mgr->mWindowKind = kind;
        if (kind >= MSG_WINDOW_KIND_COUNT) {
            kind = 1;
        }
        const char *charsNames[MSG_WINDOW_KIND_COUNT] = {
            "",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin0_cg.dat",
            "window/msgwin1_cg.dat",
            "window/msgwin2_cg.dat",
            "window/msgwin3_cg.dat",
            "window/msgwin4_cg.dat",
            "window/msgwin5_cg.dat",
            "window/msgwin6_cg.dat",
            "window/msgwin7_cg.dat",
            "window/msgwin8_cg.dat",
            "window/msgwin9_cg.dat",
            "window/msgwin10_cg.dat",
        };
        InitAndOpenFile(&charsFile, charsNames[kind]);
        ReadFileData(&charsFile, mgr->mBorderChars, 0x120);
        if (IsFileOpen(&charsFile) != FALSE) {
            FS_CloseFile(&charsFile);
        }
        const char *palNames[MSG_WINDOW_KIND_COUNT] = {
            "",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin0_cl.dat",
            "window/msgwin1_cl.dat",
            "window/msgwin2_cl.dat",
            "window/msgwin3_cl.dat",
            "window/msgwin4_cl.dat",
            "window/msgwin5_cl.dat",
            "window/msgwin6_cl.dat",
            "window/msgwin7_cl.dat",
            "window/msgwin8_cl.dat",
            "window/msgwin9_cl.dat",
            "window/msgwin10_cl.dat",
        };
        // Some kinds share a file and take different rows of it.
        s32 palRows[MSG_WINDOW_KIND_COUNT] = {
            0, 0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        };
        InitAndOpenFile(&palFile, palNames[kind]);
        SeekFileFromStart(&palFile, palRows[kind] << 5);
        ReadFileData(&palFile, mgr->mPalette, 0x20);
        OpenCompressibleFile(&palFile, "window/msgmoji_cl.dat");
        ReadFileData(&palFile, mgr->mPalette, 0);
        if (IsFileOpen(&palFile) != FALSE) {
            FS_CloseFile(&palFile);
        }
        const char *palBNames[MSG_WINDOW_KIND_COUNT] = {
            "",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin0_b_cl.dat",
            "window/msgwin1_b_cl.dat",
            "window/msgwin2_b_cl.dat",
            "window/msgwin3_b_cl.dat",
            "window/msgwin4_b_cl.dat",
            "window/msgwin5_b_cl.dat",
            "window/msgwin6_b_cl.dat",
            "window/msgwin7_b_cl.dat",
            "window/msgwin8_b_cl.dat",
            "window/msgwin9_b_cl.dat",
            "window/msgwin10_b_cl.dat",
        };
        s32 palBRows[MSG_WINDOW_KIND_COUNT] = {
            0, 0, 1, 2, 3, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        };
        InitAndOpenFile(&palBFile, palBNames[kind]);
        SeekFileFromStart(&palBFile, palBRows[kind] << 5);
        ReadFileData(&palBFile, mgr->mPaletteB, 0x20);
        OpenCompressibleFile(&palBFile, "window/msgmoji_b_cl.dat");
        ReadFileData(&palBFile, mgr->mPaletteB, 0);
        if (IsFileOpen(&palBFile) != FALSE) {
            FS_CloseFile(&palBFile);
        }
    }
}

#pragma thumb off

inline void QueueSubBg3ScreenUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG3_SCREEN_MAP, source, offset, size);
}

inline void QueueSubBg2ScreenUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG2_SCREEN_MAP, source, offset, size);
}

inline void QueueSubBg1ScreenUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG1_SCREEN_MAP, source, offset, size);
}

inline void QueueSubBg0ScreenUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG0_SCREEN_MAP, source, offset, size);
}

inline void QueueBg1ScreenUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG1_SCREEN_MAP, source, offset, size);
}

inline void QueueBg0ScreenUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG0_SCREEN_MAP, source, offset, size);
}

inline void QueueSubBg3CharsUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG3_CHARS, source, offset, size);
}

inline void QueueSubBg2CharsUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG2_CHARS, source, offset, size);
}

inline void QueueSubBg1CharsUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG1_CHARS, source, offset, size);
}

inline void QueueSubBg0CharsUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_SUB_BG0_CHARS, source, offset, size);
}

inline void QueueBg1CharsUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG1_CHARS, source, offset, size);
}

inline void QueueBg0CharsUpload(const void *source, s32 offset, s32 size) {
    gCallQueue->QueueCallThreeArgs(QUEUED_CALL_UPLOAD_MAIN_BG0_CHARS, source, offset, size);
}

#pragma thumb on

// Sets up a window on a BG: its upload functions, font, text area and colors, and the VRAM of its text and border.
void InitMsgWindow(MsgWindowMgr *mgr, MsgWindow *win, s32 bgNumber, s32 width, s32 height, BOOL hasBorder) {
    BgLoadFunc screenMapFuncs[8] = {
        QueueBg0ScreenUpload,    QueueBg1ScreenUpload,    QueueBg2ScreenUpload,    QueueBg3ScreenUpload,
        QueueSubBg0ScreenUpload, QueueSubBg1ScreenUpload, QueueSubBg2ScreenUpload, QueueSubBg3ScreenUpload,
    };
    BgLoadFunc charsFuncs[8] = {
        QueueBg0CharsUpload,    QueueBg1CharsUpload,    QueueBg2CharsUpload,    QueueBg3CharsUpload,
        QueueSubBg0CharsUpload, QueueSubBg1CharsUpload, QueueSubBg2CharsUpload, QueueSubBg3CharsUpload,
    };
    MessageColors borderedColors = {1, 2, 15};
    MessageColors plainColors = {1, 2, 0};
    MessageColors *colors;
    if (mgr->mCharsBlock == NULL) {
        mgr->mBgNumber = bgNumber;
        mgr->mCharsBlock = AllocBgCharsBlock(bgNumber, 0x120);
        mgr->mPaletteBlock = AllocInRange(gRangeAllocator, 0x20, IsMainScreenBg(bgNumber));
        DC_FlushRange(mgr->mBorderChars, 0x120);
        charsFuncs[bgNumber](mgr->mBorderChars, GetBlockOffset(mgr->mCharsBlock), 0x120);
        DC_FlushRange(mgr->mPalette, 0x20);
        gCallQueue->QueueCallThreeArgs(bgNumber < 4 ? QUEUED_CALL_UPLOAD_MAIN_BG_PALETTE
                                                    : QUEUED_CALL_UPLOAD_SUB_BG_PALETTE,
                                       (s32) mgr->mPalette, (*mgr->mPaletteBlock)->mStart, 0x20);
    }
    win->mBgNumber = bgNumber;
    win->mWidth = width;
    win->mHeight = height;
    win->mHasBorder = hasBorder;
    win->mUploadScreenMapFunc = screenMapFuncs[bgNumber];
    win->mUploadCharsFunc = charsFuncs[bgNumber];
    win->mBorderTile = GetBlockOffset(mgr->mCharsBlock) >> 5;
    win->mPaletteIndex = (*mgr->mPaletteBlock)->mStart >> 5;
    // The border takes one cell on each side.
    if (hasBorder != FALSE) {
        win->mTextCol = 1;
        win->mTextRow = 1;
        win->mTextWidth = width - 2;
        win->mTextHeight = height - 2;
        colors = &borderedColors;
    } else {
        win->mTextCol = 0;
        win->mTextRow = 0;
        win->mTextWidth = width;
        win->mTextHeight = height;
        colors = &plainColors;
    }
    SetTextBuffer(&win->mTextPrinter, win->mTextWidth, win->mTextHeight, NULL);
    SetTextFont(&win->mTextPrinter, FindOrLoadFont(&mgr->mFont.mFont, 0));
    SetMsgWindowTextColors(win, colors->mTextColor, colors->mSecondColor, colors->mBackColor);
    win->mCharsBlock = AllocBgCharsBlock(bgNumber, win->mTextPrinter.mPixelsSize);
}

void ReleaseMsgWindowVram(MsgWindowMgr *mgr) {
    if (mgr->mCharsBlock != NULL) {
        if (mgr->mBgNumber < 4) {
            FreeMainRegionBlock(gRegionAllocator, &mgr->mCharsBlock->mNode);
        } else {
            FreeSubRegionBlock(gRegionAllocator, &mgr->mCharsBlock->mNode);
        }
        mgr->mCharsBlock = NULL;
    }
    if (mgr->mPaletteBlock != NULL) {
        FreeRangeBlock(gRangeAllocator, mgr->mPaletteBlock);
        mgr->mPaletteBlock = NULL;
    }
}

void UpdateMsgWindows(MsgWindowMgr *mgr) {
    MsgWindow *win;
    for (win = mgr->mWindowHead; win != NULL; win = win->mNext) {
        UpdateMsgWindow(win);
    }
    UpdateMessageScript(&mgr->mScript);
    if (mgr->mCloseDelayTimer > 0) {
        if (IsMsgWindowPrinting(&mgr->mWindow) == FALSE) {
            mgr->mCloseDelayTimer = mgr->mCloseDelayTimer - 1;
        }
        return;
    }
    if (mgr->mClosesWindowOnKey != 0) {
        InputState *keys = &gInputMgr->mInput;
        if ((GetHeldKeys(keys) & GetTouchOrKeyMask(keys)) != 0) {
            CloseMsgWindow(&mgr->mWindow);
            mgr->mClosesWindowOnKey = FALSE;
        }
    }
}

void UploadMsgWindows(MsgWindowMgr *mgr) {
    MsgWindow *win;
    for (win = mgr->mWindowHead; win != NULL; win = win->mNext) {
        UploadMsgWindow(win);
    }
}

void AddMsgWindow(MsgWindowMgr *mgr, MsgWindow *win) {
    MsgWindow *last = mgr->mWindowHead;
    if (last == NULL) {
        mgr->mWindowHead = win;
        win->mNext = NULL;
        win->mPrev = win->mNext;
    } else {
        while (last->mNext != NULL) {
            last = last->mNext;
        }
        win->mPrev = last;
        last->mNext = win;
        win->mNext = NULL;
    }
    win->mIsLinked = TRUE;
}

void RemoveMsgWindow(MsgWindowMgr *mgr, MsgWindow *win) {
    if (win->mIsLinked != 0) {
        if (win->mNext != NULL) {
            win->mNext->mPrev = win->mPrev;
        }
        if (win->mPrev != NULL) {
            win->mPrev->mNext = win->mNext;
        }
        if (win == mgr->mWindowHead) {
            mgr->mWindowHead = win->mNext;
        }
        win->mNext = NULL;
        win->mPrev = win->mNext;
        win->mIsLinked = FALSE;
    }
}

void UpdateMsgWindowKeyWait(MsgWindowMgr *mgr, MsgWindow *win) {
    InputState *keys = &gInputMgr->mInput;
    if ((GetPressedKeys(keys) & GetTouchOrKeyMask(keys)) != 0) {
        ClearMsgWindowKeyWait(win);
        HideKeyWaitObj(mgr);
    }
}

void ShowKeyWaitObj(MsgWindowMgr *mgr, s32 x, s32 y) {
    Vec3 pos;
    if (mgr->mKeyWaitObj == NULL) {
        mgr->mKeyWaitObj = new KeyWaitObj;
    }
    SetVec(&pos, x, y, 0x800);
    SetObjPositionVec(mgr->mKeyWaitObj, &pos);
    SetKeyWaitObjParked(mgr->mKeyWaitObj, FALSE);
}

void HideKeyWaitObj(MsgWindowMgr *mgr) {
    if (mgr->mKeyWaitObj != NULL) {
        SetKeyWaitObjParked(mgr->mKeyWaitObj, TRUE);
    }
}

ObjOpenWin::ObjOpenWin() : ObjBase(0, 0) {
    mIsBusy = FALSE;
    mPos.z = 0;
    mPos.y = mPos.z;
    mPos.x = mPos.y;
    mVelocity.z = 0;
    mVelocity.y = mVelocity.z;
    mVelocity.x = mVelocity.y;
    mTimer = 0;
    LoadDataFile("window/msg_anime.dat");
    mStandDesc = FindDesc("standObjDesc");
}

ObjOpenWin::~ObjOpenWin() {
    if (mIsBusy != 0) {
        FreeObjOpenWinVram(this);
    }
}

void CloseObjOpenWin(ObjOpenWin *openWin) {
    SetObjParked(openWin, TRUE);
    FreeObjOpenWinVram(openWin);
}

BOOL IsObjOpenWinBusy(ObjOpenWin *openWin) {
    return openWin->mIsBusy;
}

void ObjOpenWin::UpdateObj() {
    if (mIsBusy != 0) {
        mTimer = mTimer - 1;
        if (mTimer > 10) {
            AddToVec(&mPos, mVelocity);
            SetObjPositionVec(this, &mPos);
            mUnk_70 = mScale;
            mUnk_74 = 0;
            mUnk_78 = 0;
            mUnk_7c = mScale;
            if (mScale > 0x1000) {
                mScale = mScale - 0x400;
            } else {
                mScale = 0x1000;
            }
        } else if (mTimer <= 0) {
            mIsBusy = FALSE;
            SetObjAnimPaused(this, TRUE);
        }
    }
}

void ObjOpenWin::DrawObj() {
    if (IsObjParked(this) == FALSE) {
        Obj::DrawObj();
    }
}

void FreeObjOpenWinVram(ObjOpenWin *openWin) {
    FreeObjCharsVram(openWin);
    FreeObjPaletteVram(openWin);
}

MessageScript::MessageScript()
    : mCodeIndex(-1), mState(MSG_STATE_IDLE), mPrintTimer(0), mUnk_2420(0xff), mKeyDownFrames(0), mSkipsDelays(0),
      mIsHighlighted(0), mFgmHandle(), mOpenWin() {
    mWindow = new MsgWindow;
}

MessageScript::~MessageScript() {
    if (mWindow != NULL) {
        RemoveMsgWindow(gMsgWindowMgr, mWindow);
        delete mWindow;
    }
}

// Set the highlighted span's text color, one of four.
void SetMessageHighlightColor(MessageScript *runner) {
    u8 textColor;
    switch (runner->mHighlightKind) {
        case 1:
            textColor = 5;
            break;
        case 2:
            textColor = 3;
            break;
        case 3:
            textColor = 7;
            break;
        default:
            textColor = 1;
            break;
    }
    SetMsgWindowTextColors(runner->mWindow, textColor, textColor + 1, 15);
}

static inline BOOL IsTouchOrKeyHeld(InputState *input) {
    if ((GetHeldKeys(input) & GetTouchOrKeyMask(input)) != 0) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsTouchOrKeyPressed(InputState *input) {
    if ((GetPressedKeys(input) & GetTouchOrKeyMask(input)) != 0) {
        return TRUE;
    }
    return FALSE;
}

void SetMessageDefaultColor(MessageScript *runner) {
    runner->mHighlightKind = 0;
    SetMsgWindowTextColors(runner->mWindow, 1, 2, 15);
}

// Runs a message each frame: opens its window, prints it with delays and key waits, then closes it.
void UpdateMessageScript(MessageScript *runner) {
    BOOL isHeld;
    BOOL isPressed;
    if (IsObjOpenWinBusy(&runner->mOpenWin) != FALSE) {
        return;
    }
    if (runner->mUnk_2423 != 8 && runner->mUnk_2423 != 2) {
        isHeld = IsTouchOrKeyHeld(&gInputMgr->mInput);
    } else {
        isHeld = IsTouchOrKeyHeld(&gInputMgr->mDirectInput);
    }
    // Holding a key or the screen long enough skips the print delays.
    if (isHeld != 0) {
        if (runner->mKeyDownFrames < MSG_SKIP_KEY_DOWN_FRAMES) {
            runner->mKeyDownFrames++;
        } else {
            runner->mSkipsDelays = 1;
        }
    }
    if (runner->mPrintTimer != 0 && runner->mSkipsDelays == 0) {
        runner->mPrintTimer = runner->mPrintTimer - 1;
        return;
    }
    if (runner->mUnk_2423 != 8 && runner->mUnk_2423 != 2) {
        isPressed = IsTouchOrKeyPressed(&gInputMgr->mInput);
    } else {
        isPressed = IsTouchOrKeyPressed(&gInputMgr->mDirectInput);
    }
    switch (runner->mState) {
        case MSG_STATE_OPEN:
            AddMsgWindow(gMsgWindowMgr, runner->mWindow);
            OpenMsgWindow(runner->mWindow, runner->mWindowCol, runner->mWindowRow);
            runner->mFgmHandle.Play(SE_OPEN_B);
            runner->mState = MSG_STATE_PRINT;
            break;
        case MSG_STATE_KEY_WAIT:
            if (isPressed != 0) {
                HideKeyWaitObj(gMsgWindowMgr);
                runner->mFgmHandle.Play(SE_ENTER_B);
                StopWazaSound(gWazaSound, 0);
                runner->mKeyDownFrames = 0;
                runner->mSkipsDelays = 0;
                runner->mState = MSG_STATE_PRINT;
            }
            break;
        case MSG_STATE_END_WAIT:
            if (isPressed != 0) {
                runner->mState = MSG_STATE_CLOSE_WAIT;
            }
            break;
        case MSG_STATE_CLOSE_WAIT:
            if ((isPressed & 0x100) != 0) {
                runner->mState = MSG_STATE_CLOSE;
            }
            break;
        case MSG_STATE_CLOSE:
            CloseObjOpenWin(&runner->mOpenWin);
            CloseMsgWindow(runner->mWindow);
            runner->mState = MSG_STATE_REMOVE;
            break;
        case MSG_STATE_REMOVE:
            RemoveMsgWindow(gMsgWindowMgr, runner->mWindow);
            runner->mFgmHandle.Play(SE_CLOSE_B);
            runner->mState = MSG_STATE_IDLE;
            break;
        case MSG_STATE_PRINT:
            if (IsMsgWindowScrolling(runner->mWindow) != FALSE) {
                ScrollMsgWindowText(runner->mWindow);
            } else {
                while (ExecMessageCommand(runner) != 0) {
                }
            }
            break;
    }
}

// Run one script command; nonzero when the next one may run at once.
s32 ExecMessageCommand(MessageScript *runner) {
    s32 runNext = 0;
    switch (runner->mCodes[runner->mCodeIndex]) {
        case MSG_CODE_END:
            runner->mCodeIndex = -1;
            runner->mState = MSG_STATE_END_WAIT;
            break;
        case MSG_CODE_HIGHLIGHT_ON:
            runner->mIsHighlighted = 1;
            runner->mCodeIndex++;
            SetMessageHighlightColor(runner);
            break;
        case MSG_CODE_HIGHLIGHT_OFF:
            runner->mIsHighlighted = runNext;
            runner->mCodeIndex++;
            SetMessageDefaultColor(runner);
            break;
        case '\n':
            PrintMsgWindowNewline(runner->mWindow);
            if (runner->mIsHighlighted != 0) {
                runner->mPrintTimer = runNext;
            } else {
                runner->mPrintTimer = runner->mNewlineDelay;
            }
            runner->mCodeIndex++;
            if (runner->mPrintTimer == 0 || runner->mSkipsDelays != 0) {
                runNext = 1;
            }
            break;
        case MSG_CODE_CLEAR:
            ClearMsgWindowText(runner->mWindow);
            runner->mCodeIndex++;
            break;
        case MSG_CODE_KEY_WAIT: {
            runner->mState = MSG_STATE_KEY_WAIT;
            MsgWindowMgr *mgr = gMsgWindowMgr;
            u32 cursorX = GetMsgWindowPenX(runner->mWindow);
            ShowKeyWaitObj(mgr, cursorX + 8, GetMsgWindowPenY(runner->mWindow) + 9);
            runner->mCodeIndex++;
            break;
        }
        case MSG_CODE_STOP:
            runner->mState = MSG_STATE_STOP;
            runner->mCodeIndex++;
            break;
        case MSG_CODE_PAUSE:
            runner->mCodeIndex = runner->mCodeIndex + 1;
            runner->mPrintTimer = runner->mCodes[runner->mCodeIndex] << 4;
            runner->mCodeIndex++;
            break;
        case MSG_CODE_CHAR_FRAMES:
            runner->mCodeIndex = runner->mCodeIndex + 1;
            runner->mPrintTimer = runner->mCodes[runner->mCodeIndex];
            runner->mCodeIndex++;
            break;
        case 8:
        case 9:
        case MSG_CODE_SOUND:
            runner->mCodeIndex = runner->mCodeIndex + 1;
            runner->mCodeIndex++;
            break;
        case MSG_CODE_COLORS_FF01:
        case MSG_CODE_COLORS_FF02:
        case MSG_CODE_COLORS_FF03:
        case MSG_CODE_COLORS_FF04:
        case MSG_CODE_TEXT_COLORS:
            runner->mCodeIndex++;
            break;
        default:
            PrintMsgWindowChar(runner->mWindow, runner->mCodes[runner->mCodeIndex]);
            if (runner->mIsHighlighted != 0) {
                runner->mPrintTimer = 0;
            } else {
                runner->mPrintTimer = runner->mCharDelay;
            }
            runner->mCodeIndex++;
            if (runner->mPrintTimer == 0 || runner->mSkipsDelays != 0 || runner->mIsHighlighted != 0) {
                runNext = 1;
            }
            break;
    }
    return runNext;
}
