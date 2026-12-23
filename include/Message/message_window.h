#pragma once

#include "types.h"
#include "Sprite/obj.h"
#include "Message/message_text_mgr.h"
#include "Message/message_bitmap.h"
#include "Sound/fgm_handle.h"
#define MESSAGE_WINDOW_DIRTY 1
#define MESSAGE_WINDOW_HIDDEN 2
#define MESSAGE_WINDOW_DELETE 4
#define MESSAGE_WINDOW_STOPPED 8
#define MESSAGE_WINDOW_HAS_VRAM 0x10
#define MESSAGE_WINDOW_FORCE_DRAW 0x40
#define MESSAGE_WINDOW_CLOSE 7
#include "Message/text_printer.h"

struct RegionBlock;

struct MessageWindowMgr;
class MessageWindow;

BOOL IsMessageWindowAdded(MessageWindowMgr *mgr, MessageWindow *window);
void RequestMessageForceDraw(MessageWindowMgr *mgr, s32 bgNumber);

extern MessageWindowMgr *gMessageWindowMgr;

MessageWindow *FindMessageWindowByKind(MessageWindowMgr *mgr, u8 kind);
void RemoveMessageWindow(MessageWindowMgr *mgr, MessageWindow *window);

struct MessageColors;
struct HeapBlock;

typedef void (*BgLoadFunc)(const void *source, s32 offset, s32 size);

struct MessageWindowStyle {
    /* 00 */ char *mCharsFileName;
    /* 04 */ char *mFirstPaletteFileName;
    /* 08 */ char *mSecondPaletteFileName;
    /* 0c */ s32 mPaletteIndex;
};

u32 FindOrLoadFontPaletteNumber(MessageWindowMgr *mgr, u32 bgNumber, s32 useFirst);
void UpdateMessageWindows(MessageWindowMgr *mgr);
void UploadNonBlankCells(MessageWindowMgr *mgr, s32 bgNumber, u32 blankTile);
HeapBlock **AllocFontPaletteBlock(MessageWindowMgr *mgr, u32 bgNumber);
void *FindOrLoadFontPalette(MessageWindowMgr *mgr, BOOL useFirst);
void AddMessageWindow(MessageWindowMgr *mgr, MessageWindow *window, BOOL isAdded);
MessageWindowMgr *ReleaseMessageWindowMgr(MessageWindowMgr *mgr);
MessageWindowMgr *InitMessageWindowMgr(MessageWindowMgr *mgr);
void WriteMessageBorderCells(MessageWindow *window, u16 *screenMap);
void SetMessageWindowStyle(MessageWindow *window, u32 style);
void WriteMessageTextCells(MessageWindow *window, u16 *screenMap);
void UploadMessageChars(MessageWindow *window);
void UpdateMessageWindow(MessageWindow *window);
void UpdateMessageBlink(MessageWindow *window);
void StopMessageBlink(MessageWindow *window);
void ReadBlinkText(MessageWindow *window, u16 **source);

void SetupMessageWindowBg(MessageWindow *window, u32 bgNumber);

class MessageWindowObject;

struct MessageColors {
    /* 00 */ u32 mTextColor;
    /* 04 */ u32 mSecondColor;
    /* 08 */ u32 mBackColor;
};

void SetMessageTextOrigin(MessageWindow *window, u8 textX, u8 textY);

void StartMessageTextById(MessageWindow *window, s32 textId);
void RestartMessageWithText(MessageWindow *window, u16 *text);

void SetMessageWindowPalette(MessageWindow *window, BOOL useFirst);

struct MessageWindowParams {
    /* 0x00 */ s32 mBgNumber;
    /* 0x04 */ s32 mCol;
    /* 0x08 */ s32 mRow;
    /* 0x0c */ s32 mWidth;
    /* 0x10 */ s32 mHeight;
    /* 0x14 */ MessageColors mTextColors;
    /* 0x20 */ MessageColors mHighlightColors;
    /* 0x2c */ s32 mFontId;
    /* 0x30 */ s32 mStyle;
};

// MessageWindowObject kinds with a drawing file of their own
#define MESSAGE_OBJECT_NEXT_MSG 1
#define MESSAGE_OBJECT_MSG_ICON 2
class MessageWindowObject : public Obj {
public:
    MessageWindowObject(Obj &source, s32 kind, s32 x, s32 y);
    MessageWindowObject(s32 kind, s32 x, s32 y, u8 *desc);
    virtual ~MessageWindowObject();

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }

    /* 4c */ MessageWindowObject *mNext;
    /* 50 */ s32 mKind;
    /* 54 */ void *mFileData;
    /* 58 */ u8 mPaletteCount;
    /* 59 */ u8 mOwnsVram;
    /* 5a */ u8 pad_5a[0x2];
    /* 5c */ u8 *mDesc;
};

MessageWindowObject *FindMessageObjectByKind(MessageWindowObject *object, s32 kind);
void SetMessageObjectPosition(Obj *object, s32 x, s32 y);
void QueueMessagePlttLoad(s32 bgNumber, void *source, u32 offset, s32 size);

class MessageWindow : public MessageString, public MessageBitmap {
public:
    MessageWindow(s32 bgNumber, s32 col, s32 row, s32 width, s32 height);
    MessageWindow(MessageWindowParams *params);

    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    ~MessageWindow();
    virtual void Reset();
    virtual s32 GetPixelsSize();
    void DeleteObjects(MessageWindowObject *object);
    void SetHighlightColors(s32 kind);
    void PrintNewline();
    void PrintGlyph(s32 code, BOOL keepPen);
    void RestartWithTextId(s32 textId);
    void StartText(u16 *text);
    void ShowObject(s32 kind, s32 x, s32 y, BOOL shouldReuse);
    MessageWindowObject *CreateObject(s32 kind, s32 x, s32 y);
    void LoadIconFile(s32 kind);
    void LoadStyle();
    void ReleaseVram(BOOL shouldFree);
    void InitTextVram(s32 width, s32 height);
    void ResetFlagsAndArgs();
    void InitWindow(MessageWindowParams *params);
    void SetSize(s32 lineCount, s32 width);
    void ExecCodes();

    /* 48 */ u16 *mTextBuffer;
    /* 4c */ u8 mKind;
    /* 4d */ u8 mWindowFlags;
    /* 4e */ u8 mBgNumber;
    /* 4f */ u8 mTextX;
    /* 50 */ u8 mTextY;
    /* 51 */ u8 mCol;
    /* 52 */ u8 mRow;
    /* 53 */ u8 mWidth;
    /* 54 */ u8 mHeight;
    /* 55 */ u8 mWidthMax;
    /* 56 */ u8 mHeightMax;
    /* 57 */ u8 mCharSpacing;
    /* 58 */ u8 mLineSpacing;
    /* 59 */ u8 mUseFirstPalette;
    /* 5a */ u8 mKeyDownFrames;
    /* 5b */ u8 mKeyDownEnabled;
    /* 5c */ void *mIconFile;
    /* 60 */ u8 *mIconDesc;
    /* 64 */ RegionBlock *mTextCharsBlock;
    /* 68 */ RegionBlock *mBlankCharBlock;
    /* 6c */ u8 *mBlankChar;
    /* 70 */ u32 mStyle;
    /* 74 */ void *mBorderCharsFile;
    /* 78 */ void *mFirstPaletteData;
    /* 7c */ void *mSecondPaletteData;
    /* 80 */ RegionBlock *mBorderCharsBlock;
    /* 84 */ HeapBlock **mBorderPaletteBlock;
    /* 88 */ u16 *mNextCode;
    /* 8c */ u16 mPrintTimer;
    /* 8e */ u16 mCharDelay;
    /* 90 */ u16 mNewlineDelay;
    /* 92 */ u16 mSavedCharDelay;
    /* 94 */ MessageColors mTextColors;
    /* a0 */ MessageColors mHighlightColors;
    /* ac */ u16 mBlinkCodes[0x16];
    /* d8 */ u16 mBlinkCodeCount;
    /* da */ u8 mBlinkTimer;
    /* db */ u8 mBlinkFrameCount;
    /* dc */ u8 mBlinkVisible;
    /* dd */ u8 mBlinkEnabled;
    /* de */ u8 pad_de[0x2];
    /* e0 */ s32 mBlinkX;
    /* e4 */ s32 mBlinkY;
    /* e8 */ MessageWindowObject *mObjects;
    /* ec */ MessageWindowObject *mSourceObject;
    /* f0 */ u8 mSavedPenPositions[2][2];
    /* f4 */ u16 mKeyWaitFgmNumber;
    /* f6 */ u16 mEndFgmNumber;
    /* f8 */ HSN::FgmHandle mFgmHandle;
    /* 108 */ u8 mChoice;
    /* 109 */ u8 mTouchDisabled;
};

typedef struct MessageWindowMgr : MessageArgs {
    MessageWindowMgr();
    ~MessageWindowMgr();

    /* 2c */ u16 *mScreenMap;
    /* 30 */ u16 mUploadNonBlankOnly;
    /* 32 */ u8 pad_32[0x2];
    /* 34 */ MessageWindow *mWindows[8];
    /* 54 */ HeapBlock **mMainFontNPaletteBlock;
    /* 58 */ HeapBlock **mMainFontBPaletteBlock;
    /* 5c */ HeapBlock **mSubFontNPaletteBlock;
    /* 60 */ HeapBlock **mSubFontBPaletteBlock;
    /* 64 */ void *mFontNPalette;
    /* 68 */ void *mFontBPalette;
} MessageWindowMgr;

inline MessageWindowMgr::MessageWindowMgr() {
    InitMessageWindowMgr(this);
}

inline MessageWindowMgr::~MessageWindowMgr() {
    ReleaseMessageWindowMgr(this);
}
