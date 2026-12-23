#pragma once

#include "types.h"
#include "Menu/hp_gauge.h"
#include "Message/text_printer.h"
#include "Menu/menu_screens.h"
#include "Sprite/obj_base.h"
#include "Character/character_mgr.h"
#include "Message/message_text_reader.h"
#include "Sound/fgm_handle.h"

class MessageScript;
class MsgWindowMgr;

s32 ExecMessageCommand(MessageScript *runner);
void UpdateMessageScript(MessageScript *runner);
void SetMessageDefaultColor(MessageScript *runner);
void SetMessageHighlightColor(MessageScript *runner);

void QueueBg0CharsUpload(const void *source, s32 offset, s32 size);
void QueueBg1CharsUpload(const void *source, s32 offset, s32 size);
void QueueSubBg0CharsUpload(const void *source, s32 offset, s32 size);
void QueueSubBg1CharsUpload(const void *source, s32 offset, s32 size);
void QueueSubBg2CharsUpload(const void *source, s32 offset, s32 size);
void QueueSubBg3CharsUpload(const void *source, s32 offset, s32 size);
void QueueBg0ScreenUpload(const void *source, s32 offset, s32 size);
void QueueBg1ScreenUpload(const void *source, s32 offset, s32 size);
void QueueSubBg0ScreenUpload(const void *source, s32 offset, s32 size);
void QueueSubBg1ScreenUpload(const void *source, s32 offset, s32 size);
void QueueSubBg2ScreenUpload(const void *source, s32 offset, s32 size);
void QueueSubBg3ScreenUpload(const void *source, s32 offset, s32 size);


struct RegionBlock;

// control codes in message text
#define MSG_CODE_CLEAR 12
#define MSG_CODE_KEY_WAIT 13
#define MSG_SKIP_KEY_DOWN_FRAMES 10
#define MSG_WINDOW_KIND_COUNT 16
extern MsgWindowMgr *gMsgWindowMgr;

struct FontTableRow {
    /* 00 */ s32 mId;
    /* 04 */ const char *mGlyphFileName;
    /* 08 */ const char *mWidthFileName;
    /* 0c */ u8 mCellWidth;
    /* 0d */ u8 mGlyphHeight;
    /* 0e */ u8 pad_0e[0x2];
};

FontData *FindOrLoadFont(FontData **fonts, s32 slot);
void LoadMsgWindowKind(MsgWindowMgr *mgr, s32 kind);
void LoadDefaultMsgWindowKind(MsgWindowMgr *mgr);

class MsgWindow {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MsgWindow();
    virtual ~MsgWindow();
    virtual void BuildBorder();

    /* 004 */ MsgWindow *mPrev;
    /* 008 */ MsgWindow *mNext;
    /* 00c */ u8 mIsLinked;
    /* 00d */ u8 pad_00d[0x3];
    /* 010 */ u8 mBgNumber;
    /* 011 */ u8 mCol;
    /* 012 */ u8 mRow;
    /* 013 */ u8 mWidth;
    /* 014 */ u8 mHeight;
    /* 015 */ u8 mTextWidth;
    /* 016 */ u8 mTextHeight;
    /* 017 */ u8 mTextCol;
    /* 018 */ u8 mTextRow;
    /* 019 */ u8 pad_019[0x7];
    /* 020 */ BOOL mHasBorder;
    /* 024 */ u16 mScreenMap[0x300];
    /* 624 */ RegionBlock *mCharsBlock;
    /* 628 */ TextPrinter mTextPrinter;
    /* 64c */ u8 mScreenMapPending;
    /* 64d */ u8 mCharsPending;
    /* 64e */ u16 mText[0x201];
    /* a50 */ s32 mTextIndex;
    /* a54 */ u16 mPrintTimer;
    /* a56 */ u16 mNewlineDelay;
    /* a58 */ u16 mCharDelay;
    /* a5a */ u8 mPaletteIndex;
    /* a5b */ u8 pad_a5b[0x1];
    /* a5c */ u16 mBorderTile;
    /* a5e */ u8 mKeyWaitPending;
    /* a5f */ u8 pad_a5f[0x1];
    /* a60 */ s32 mKeyDownFrames;
    /* a64 */ void (*mUploadScreenMapFunc)(const void *source, s32 offset, s32 size);
    /* a68 */ void (*mUploadCharsFunc)(const void *source, s32 offset, s32 size);
};

u32 GetMsgWindowFirstTile(MsgWindow *win);
u32 GetMsgWindowCharsOffset(MsgWindow *win);
u32 GetMsgWindowScreenMapSize(MsgWindow *win);
u32 GetMsgWindowScreenOffset(MsgWindow *win);
void FillMsgWindowTextCells(MsgWindow *win);
void ProcessMsgWindowCode(MsgWindow *win);
u32 GetMsgWindowPenY(MsgWindow *win);
u32 GetMsgWindowPenX(MsgWindow *win);
void SetMsgWindowTextColors(MsgWindow *win, u8 textColor, u8 secondColor, u8 backColor);
void ClearMsgWindowKeyWait(MsgWindow *win);
BOOL IsMsgWindowPrinting(MsgWindow *win);
BOOL IsMsgWindowScrolling(MsgWindow *win);
void ScrollMsgWindowText(MsgWindow *win);
void PrintMsgWindowNewline(MsgWindow *win);
void ClearMsgWindowText(MsgWindow *win);
void PrintMsgWindowChar(MsgWindow *win, s32 code);
void ClearMsgWindowScreenMap(MsgWindow *win);
void CloseMsgWindow(MsgWindow *win);
void RefreshMsgWindow(MsgWindow *win);
void OpenMsgWindow(MsgWindow *win, u8 col, u8 row);
void UploadMsgWindow(MsgWindow *msgWindow);
void UpdateMsgWindow(MsgWindow *win);

class KeyWaitObj : public ObjBase {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    KeyWaitObj();
    virtual ~KeyWaitObj() {}

    /* 50 */ u8 *mStandDesc;
};

void SetKeyWaitObjParked(KeyWaitObj *obj, s32 parked);

inline FontHolder::FontHolder() {
    gFontHolder = this;
    mFont = NULL;
    FindOrLoadFont(&mFont, 0);
}

inline FontHolder::~FontHolder() {
    FontData *p = mFont;
    if (p != NULL) {
        if (p != NULL) {
            if (p->mWidths != NULL) {
                FreeBlock(p->mWidths);
            }
            if (p->mGlyphs != NULL) {
                FreeBlock(p->mGlyphs);
            }
            ::operator delete(p);
        }
    }
    gFontHolder = NULL;
}


struct HeapBlock;

class ObjOpenWin : public ObjBase {
public:
    ObjOpenWin();
    virtual ~ObjOpenWin();
    virtual void UpdateObj();
    virtual void DrawObj();

    /* 50 */ u8 *mStandDesc;
    /* 54 */ u8 mIsBusy;
    /* 55 */ u8 pad_55[0x3];
    /* 58 */ Vec3 mPos;
    /* 64 */ Vec3 mVelocity;
    /* 70 */ s32 mUnk_70;
    /* 74 */ s32 mUnk_74;
    /* 78 */ s32 mUnk_78;
    /* 7c */ s32 mUnk_7c;
    /* 80 */ s32 mScale;
    /* 84 */ s32 mTimer;
};

// MessageScript::mState
#define MSG_STATE_IDLE 0
#define MSG_STATE_OPEN 1
#define MSG_STATE_PRINT 2
#define MSG_STATE_KEY_WAIT 3
#define MSG_STATE_END_WAIT 4
#define MSG_STATE_CLOSE_WAIT 5
#define MSG_STATE_STOP 6
#define MSG_STATE_CLOSE 7
#define MSG_STATE_REMOVE 8
class MessageScript {
public:
    MessageScript();
    ~MessageScript();

    /* 0000 */ MsgWindow *mWindow;
    /* 0004 */ u8 pad_0004[0x2000];
    /* 2004 */ u16 mCodes[0x1fe];
    /* 2400 */ u8 pad_2400[0x4];
    /* 2404 */ s32 mCodeIndex;
    /* 2408 */ s32 mState;
    /* 240c */ u16 mPrintTimer;
    /* 240e */ u16 mCharDelay;
    /* 2410 */ u16 mNewlineDelay;
    /* 2412 */ u8 pad_2412[0xe];
    /* 2420 */ u8 mUnk_2420;
    /* 2421 */ u8 mWindowCol;
    /* 2422 */ u8 mWindowRow;
    /* 2423 */ u8 mUnk_2423;
    /* 2424 */ s32 mKeyDownFrames;
    /* 2428 */ u8 mSkipsDelays;
    /* 2429 */ u8 mIsHighlighted;
    /* 242a */ u8 pad_242a[0x2];
    /* 242c */ s32 mHighlightKind;
    /* 2430 */ HSN::FgmHandle mFgmHandle;
    /* 2440 */ ObjOpenWin mOpenWin;
};

class MsgWindowMgr {
public:
    MsgWindowMgr();
    ~MsgWindowMgr();

    /* 000 */ MessageTextReader mTextReader;
    /* 074 */ u8 pad_074[0x4b0];
    /* 524 */ FontHolder mFont;
    /* 528 */ u8 mClosesWindowOnKey;
    /* 529 */ u8 pad_529[0x3];
    /* 52c */ MsgWindow mWindow;
    /* f98 */ s32 mWindowKind;
    /* f9c */ u8 mBorderChars[0x120];
    /* 10bc */ RegionBlock *mCharsBlock;
    /* 10c0 */ u8 pad_10c0[0x4];
    /* 10c4 */ s32 mBgNumber;
    /* 10c8 */ u8 mPalette[0x20];
    /* 10e8 */ u8 mPaletteB[0x20];
    /* 1108 */ HeapBlock **mPaletteBlock;
    /* 110c */ u8 pad_110c[0x4];
    /* 1110 */ MsgWindow *mWindowHead;
    /* 1114 */ s32 mCloseDelayTimer;
    /* 1118 */ MessageScript mScript;
    /* 35e0 */ KeyWaitObj *mKeyWaitObj;
};

void FreeObjOpenWinVram(ObjOpenWin *openWin);
BOOL IsObjOpenWinBusy(ObjOpenWin *openWin);
void CloseObjOpenWin(ObjOpenWin *openWin);
void HideKeyWaitObj(MsgWindowMgr *mgr);
void ShowKeyWaitObj(MsgWindowMgr *mgr, s32 x, s32 y);
void UpdateMsgWindowKeyWait(MsgWindowMgr *mgr, MsgWindow *win);
void RemoveMsgWindow(MsgWindowMgr *mgr, MsgWindow *win);
void AddMsgWindow(MsgWindowMgr *mgr, MsgWindow *win);
void UploadMsgWindows(MsgWindowMgr *mgr);
void UpdateMsgWindows(MsgWindowMgr *mgr);
void ReleaseMsgWindowVram(MsgWindowMgr *mgr);
void InitMsgWindow(MsgWindowMgr *mgr, MsgWindow *win, s32 bgNumber, s32 width, s32 height, BOOL hasBorder);
