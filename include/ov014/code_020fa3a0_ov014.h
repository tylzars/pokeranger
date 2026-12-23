#pragma once

#include "types.h"

struct DictionaryFontRow {
    /* 00 */ s32 mId;
    /* 04 */ const char *mGlyphFileName;
    /* 08 */ const char *mWidthFileName;
    /* 0c */ u8 mCellWidth;
    /* 0d */ u8 mGlyphHeight;
    /* 0e */ u8 pad_0e[0x2];
};

#include "main/code_0206fd84.h"
#include "main/code_0202c330.h"
#include "main/code_02064648.h"
#include "main/code_02096af4.h"
#include "main/code_02097f4c.h"
#include "main/code_0201f150.h"
#include "main/code_0202ad04.h"
#define DICTIONARY_ROW_COUNT 6

struct BgDesc;
class CursorObjBase;

void ModeDictionaryVBlank();

#define DICTIONARY_ENTRY_COUNT 80
#define DICTIONARY_BODY_LINE_COUNT 9
#define DICTIONARY_BODY_LINE_CHARS 19
struct DictionaryParam {
    /* 00 */ signed char mDetailState;
    /* 01 */ signed char mSubBgIndex;
    /* 02 */ u16 mNameId;
    /* 04 */ u16 mBodyId;
    /* 06 */ u16 mCaptionId;
};

class ModeDictionaryInit : public Mode {
public:
    ModeDictionaryInit();
    virtual ~ModeDictionaryInit();
};

// Mode with a scrolling list of known dictionary entries and a detail page per entry
class ModeDictionary : public ModeDictionaryInit {
public:
    ModeDictionary();
    virtual ~ModeDictionary();
    virtual FactoryBase *func_v118();
    virtual void func_v119();
    void LoadSubBgByIndex(u32 index);
    FactoryBase *UpdateList(s32 touchX, s32 touchY);
    void SetState(signed char state);
    BOOL IsBackPressed(s32 touchX, s32 touchY);
    s32 GetTappedRow(s32 touchX, s32 touchY);
    void PrintRowName(s32 row, u16 *name);
    void PrintSubScreenHeading(u16 *text);
    void LoadSubBgByIndex(signed char index);
    void SetupListPage();
    FactoryBase *UpdateDetailState3();
    FactoryBase *UpdateDetailState2();
    FactoryBase *UpdateDetailState1();
    void PrintBackLabel();
    void PrintBody(u16 *text);
    void PrintTitle();
    void LoadZitenObjs();
    void LoadListObjs();
    void SetupDetailPage();
    void LoadMainBgs();
    void LoadSubBgs();
    void LoadParams();

    /* 0034 */ DataFileCache mDataFileCache;
    /* 003c */ BgMgr mBgMgr;
    /* 008c */ HSN::FgmHandle mSoundPlayer;
    /* 009c */ u32 mTextPixels;
    /* 00a0 */ u8 pad_00a0[0x207c];
    /* 211c */ u32 mBackLabelPixels;
    /* 2120 */ u8 pad_2120[0xfc];
    /* 221c */ u32 mRowTextPixels[0x170];
    /* 27dc */ u8 pad_27dc[0x1cc0];
    /* 449c */ TextPrinter mTextPrinter;
    /* 44c0 */ MsgWindowMgr mMsgWindowMgr;
    /* 7aa4 */ MessageTextMgr mMessages;
    /* 7ad4 */ u8 mRangerDict1ScreenMap[0x800];
    /* 82d4 */ u8 mPageScreenMap[0x800];
    /* 8ad4 */ u8 mSubTextScreenMap[0x800];
    /* 92d4 */ u8 mSubBgScreenMap;
    /* 92d5 */ u8 pad_92d5[0x7ff];
    /* 9ad4 */ void *mRangerDict1File;
    /* 9ad8 */ void *mRangerDict2File;
    /* 9adc */ void *mRangerDict3File;
    /* 9ae0 */ void *mZitenTXFile;
    /* 9ae4 */ void *mSubBgFile;
    /* 9ae8 */ Bg mRangerDict1Bg;
    /* 9b10 */ Bg mPageBg;
    /* 9b38 */ Bg mSubTextBg;
    /* 9b60 */ Bg mSubBg;
    /* 9b88 */ BgDesc *mListBgDesc;
    /* 9b8c */ BgDesc *mDetailBgDesc;
    /* 9b90 */ void *mRowButtonFile;
    /* 9b94 */ void *mUnreadMarkFile;
    /* 9b98 */ void *mBackButtonFile;
    /* 9b9c */ void *mZitenFrameFile;
    /* 9ba0 */ void *mZitenICNFile;
    /* 9ba4 */ u8 *mRowButtonDesc;
    /* 9ba8 */ u8 *mUnreadMarkDesc;
    /* 9bac */ u8 *mBackButtonDesc;
    /* 9bb0 */ u8 *mZitenFrameDesc;
    /* 9bb4 */ u8 *mZitenICNDesc;
    /* 9bb8 */ CursorObjBase *mRowButtons[DICTIONARY_ROW_COUNT];
    /* 9bd0 */ Obj *mUnreadMarks[DICTIONARY_ROW_COUNT];
    /* 9be8 */ CursorObjBase *mBackButton;
    /* 9bec */ Obj *mZitenFrameObj;
    /* 9bf0 */ Obj *mZitenICNObj;
    /* 9bf4 */ DictionaryScrollBarCtrl mScrollBar;
    /* 9c28 */ void *mParamFile;
    /* 9c2c */ DictionaryParam *mParamTable;
    /* 9c30 */ u8 mEntryIds[DICTIONARY_ENTRY_COUNT];
    /* 9c80 */ u8 mEntryCount;
    /* 9c81 */ u8 pad_9c81[0x3];
    /* 9c84 */ s32 mTappedRow;
    /* 9c88 */ s16 mState;
    /* 9c8a */ u8 mStep;
    /* 9c8b */ u8 pad_9c8b[0x1];
    /* 9c8c */ s32 mEntryIndex;
    /* 9c90 */ u8 mScroll;
    /* 9c91 */ u8 mScrolling;
};

inline ModeDictionaryInit::~ModeDictionaryInit() {}
