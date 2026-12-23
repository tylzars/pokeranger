#include "ov014/code_020fa3a0_ov014.h"
#include "main/code_02006e80.h"
#include "main/code_020e89dc.h"
#include "main/code_0201f034.h"
#include "main/code_0201dba4.h"
#include "main/code_0201ca90.h"
#include "main/code_0201cff4.h"
#include "main/code_020148d4.h"
#include "main/code_02064494.h"
#include "main/code_020644a0.h"
#include "main/code_020b1064.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020b44a0.h"
#include "main/code_020b45b8.h"
#include "main/code_020b4f84.h"
#include "main/code_020b4fb0.h"
#include "main/code_020b5148.h"
#include "main/code_020b5504.h"
#include "main/code_020b6508.h"
#include "main/code_0202b6cc.h"
#include "main/code_0202b688.h"
#include "main/code_0202b5c8.h"
#include "main/code_0202b708.h"
#include "code_020c39b8.h"
#include "code_020c1f28.h"
#include "code_020cbe2c.h"
#include "cpu_copy_fill_2.h"
#include "file_archive_access_7.h"
#include "registers.h"
#include "main/code_020147d4.h"
#include "main/code_0201cf54.h"
#include "main/code_02047210.h"
#include "main/code_02092d04.h"
#include "main/code_0209b0fc.h"
#include "main/code_02007bc4.h"
#include "main/code_0209b2f0.h"
#include "main/code_02001afc.h"
#include "main/code_0201ce4c.h"
#include "main/code_02001184.h"
#include "main/code_02097f4c.h"
#include "main/code_0202c330.h"
#include "main/code_0201f8d4.h"
#include "main/code_02029f5c.h"
#include "main/code_02029ee4.h"
#include "main/code_020295fc.h"
#include "main/code_0202a088.h"
#include "main/code_020b46d8.h"
#include "main/code_02096248.h"
#include "main/code_0202b680.h"
#include "main/code_0201cf50.h"
#include "main/code_02001af4.h"
#include "code_020c4954.h"
#include "code_020c5034.h"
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

static inline BOOL IsBgOrParamFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetBgOrParamBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline BOOL IsSubBgFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline BOOL IsFontOrIconFileOpen(CompressibleFile *file) {
    return (file->mStat & 0x10) != 0 ? TRUE : FALSE;
}

static inline u32 GetIconBufferSize(CompressibleFile *file, s32 count) {
    return (((GetFileDataSize(file) >> 2) + 1) << 2) * count;
}

static inline FontHolder *LoadDictionaryFont() {
    CompressibleFile file;
    u32 size;
    const char *tableName;
    const char *fontName;
    FontHolder *font;
    FontTableRow *fontEntry;
    FontTableRow *candidate;
    s32 i;
    FontData *fontData;
    font = gFontHolder;
    if (font->mFont == NULL) {
        fontEntry = gMenuFontTable;
        for (i = 0; i < 1; i++) {
            candidate = &gMenuFontTable[i];
            if (candidate->mId == 0) {
                fontEntry = candidate;
                break;
            }
        }
        fontData = new FontData;
        if (fontData != NULL) {
            u8 height = fontEntry->mGlyphHeight;
            tableName = fontEntry->mWidthFileName;
            fontName = fontEntry->mGlyphFileName;
            fontData->mCellWidth = fontEntry->mCellWidth;
            fontData->mGlyphHeight = height;
            InitAndOpenFile(&file, fontName);
            size = GetFileDataSize(&file);
            fontData->mGlyphs = (u8 *) AllocBlock(size);
            ReadFileData(&file, fontData->mGlyphs, 0);
            DC_FlushRange(fontData->mGlyphs, size);
            OpenCompressibleFile(&file, tableName);
            size = GetFileDataSize(&file);
            fontData->mWidths = (u8 *) AllocBlock(size);
            ReadFileData(&file, fontData->mWidths, 0);
            DC_FlushRange(fontData->mWidths, size);
            if (IsFontOrIconFileOpen(&file) != 0) {
                FS_CloseFile(&file);
            }
        }
        font->mFont = fontData;
    }
    return font;
}

void ModeDictionaryVBlank() {
    ((u32 *) data_027c0000 + 0xc00)[0x3fe] |= 1;
}

ModeDictionaryInit::ModeDictionaryInit() {
    QueueClearVideoMemory(*this);
    SetTexBank(*this, 3);
    SetSubBgBank(*this, 4);
    SetBgBank(*this, 8);
    SetTexPlttBank(*this, 0x10);
    SetObjBank(*this, 0x60);
    SetSubObjBank(*this, 0x100);
    QueueCallThreeArgs(gCallQueue, 0x27, 1, 0, 1);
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
    gModeMgr->LoadKind1SoundGroup(3);
    gModeMgr->LoadKind1SoundGroup(2);
    StartSoundSeqById(0x281024, 30);
    SetIntrHandler(1, ModeDictionaryVBlank);
}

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
        if (IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != 0 ||
            IsDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], i) != 0) {
            mEntryIds[mEntryCount++] = i + 1;
        }
    }
    LoadParams();
    LoadSubBgs();
    LoadMainBgs();
    LoadListObjs();
    LoadZitenObjs();
}

ModeDictionary::~ModeDictionary() {
    s32 i;
    CursorObjBase *button;
    reg_GX_POWCNT = reg_GX_POWCNT & 0xffff7fff;
    reg_G2_BG2OFS = 0;
    for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
        button = mRowButtons[i];
        if (button != NULL) {
            if (button != NULL) {
                DestructWhitePaletteCursorObj(button);
                ::operator delete(button);
            }
            mRowButtons[i] = NULL;
        }
        if (mUnreadMarks[i] != NULL) {
            delete mUnreadMarks[i];
            mUnreadMarks[i] = NULL;
        }
    }
    button = mBackButton;
    if (button != NULL) {
        if (button != NULL) {
            DestructWhitePaletteCursorObj(button);
            ::operator delete(button);
        }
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
            mParamFile = AllocBlock(GetBgOrParamBufferSize(&file, 1));
        }
        ReadFileData(&file, mParamFile, 0);
        DC_FlushRange(mParamFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mParamFile, GetFileDataSize(&file));
        mParamTable = (DictionaryParam *) FindDataFileEntry(&pack, "dictionary_param");
        if (IsBgOrParamFileOpen(&file) != 0) {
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
    mZitenTXFile = AllocBlock(GetBgOrParamBufferSize(&file, 1));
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
    if (IsBgOrParamFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void ModeDictionary::LoadMainBgs() {
    DataFile pack;
    CompressibleFile file;
    BgDesc *bgDesc;
    ClearDataFile(&pack);
    InitFile(&file);
    if (mRangerDict1File == NULL) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict1.dat");
        mRangerDict1File = AllocBlock(GetBgOrParamBufferSize(&file, 1));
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
        mRangerDict2File = AllocBlock(GetBgOrParamBufferSize(&file, 1));
        ReadFileData(&file, mRangerDict2File, 0);
        DC_FlushRange(mRangerDict2File, GetFileDataSize(&file));
        LoadDataFileData(&pack, mRangerDict2File, GetFileDataSize(&file));
        mListBgDesc = (BgDesc *) FindDataFileEntry(&pack, "menu_rangerdict2Desc");
    }
    if (mRangerDict3File == NULL) {
        OpenCompressibleFile(&file, "mainmenu/menu_rangerdict3.dat");
        mRangerDict3File = AllocBlock(GetBgOrParamBufferSize(&file, 1));
        ReadFileData(&file, mRangerDict3File, 0);
        DC_FlushRange(mRangerDict3File, GetFileDataSize(&file));
        LoadDataFileData(&pack, mRangerDict3File, GetFileDataSize(&file));
        mDetailBgDesc = (BgDesc *) FindDataFileEntry(&pack, "menu_rangerdict3Desc");
        mDetailBgDesc->mChars->mSize = 0;
    }
    SetBgScreenEntryCount(&mPageBg, 0x400);
    SetBgScreenMap(&mPageBg, &mPageScreenMap);
    InitBg(&mPageBg, 2, 0x4000, 0x20, 0x400);
    if (IsBgOrParamFileOpen(&file) != 0) {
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
    PrintBody(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mBodyId));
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
    if (IsSubBgFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void ModeDictionary::LoadListObjs() {
    DataFile pack;
    CompressibleFile file;
    s32 i;
    s32 buttonX;
    s32 markX;
    CursorObjBase *button;
    Obj *mark;
    ClearDataFile(&pack);
    InitFile(&file);
    if (gGameData->mKeyLayout == 0) {
        buttonX = 142;
        markX = 22;
    } else {
        buttonX = 115;
        markX = 22;
    }
    if (mRowButtonFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict1.dat");
        mRowButtonFile = AllocBlock(GetIconBufferSize(&file, 1));
        ReadFileData(&file, mRowButtonFile, 0);
        DC_FlushRange(mRowButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mRowButtonFile, GetFileDataSize(&file));
        mRowButtonDesc = FindDataFileEntry(&pack, "standObjDesc");
    }
    if (mRowButtons[0] == NULL) {
        button = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
        mRowButtons[0] = button;
        InitCursorObjWithWhitePalette(mRowButtons[0], mRowButtonDesc, 0, 0, 2, 1, 0);
        SetCursorObjPosition(mRowButtons[0], buttonX, 49);
        SetCursorObjAnim(mRowButtons[0], 0);
        SetCursorObjPriority(mRowButtons[0], 3, 1);
        SetTouchObjArea(mRowButtons[0], TOUCH_AREA_AT_OBJ, -100, -16, 100, 16);
        mRowButtons[0]->mTouchEnabled = TRUE;
    }
    for (i = 1; i < DICTIONARY_ROW_COUNT; i++) {
        if (mRowButtons[i] == NULL) {
            button = &(new WhitePaletteCursorObj(*mRowButtons[0]))->mCursorObj;
            mRowButtons[i] = button;
            SetCursorObjPosition(mRowButtons[i], buttonX, i * 30 + 49);
            SetCursorObjAnim(mRowButtons[i], i);
            SetCursorObjPriority(mRowButtons[i], 3, 1);
            SetTouchObjArea(mRowButtons[i], TOUCH_AREA_AT_OBJ, -100, -16, 100, 16);
            mRowButtons[i]->mTouchEnabled = TRUE;
        }
    }
    if (mUnreadMarkFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/icon_rangerdict4.dat");
        mUnreadMarkFile = AllocBlock(GetIconBufferSize(&file, 1));
        ReadFileData(&file, mUnreadMarkFile, 0);
        DC_FlushRange(mUnreadMarkFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mUnreadMarkFile, GetFileDataSize(&file));
        mUnreadMarkDesc = FindDataFileEntry(&pack, "standObjDesc");
    }
    if (mUnreadMarks[0] == NULL) {
        mUnreadMarks[0] = new Obj(0);
        SetObjDesc(mUnreadMarks[0], mUnreadMarkDesc, 1, 1);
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
        mBackButtonFile = AllocBlock(GetIconBufferSize(&file, 1));
        ReadFileData(&file, mBackButtonFile, 0);
        DC_FlushRange(mBackButtonFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mBackButtonFile, GetFileDataSize(&file));
        mBackButtonDesc = FindDataFileEntry(&pack, "standObjDesc");
    }
    if (mBackButton == NULL) {
        button = &(new WhitePaletteCursorObj(0x800))->mCursorObj;
        mBackButton = button;
        InitCursorObjWithWhitePalette(mBackButton, mBackButtonDesc, 0, 2, 2, 1, 1);
        SetCursorObjPosition(mBackButton, 215, 20);
        SetCursorObjAnim(mBackButton, 0);
        SetCursorObjPriority(mBackButton, 0, 1);
        SetTouchObjArea(mBackButton, TOUCH_AREA_AT_OBJ, -40, -10, 40, 10);
        mBackButton->mTouchEnabled = TRUE;
    }
    PrintBackLabel();
    mScrollBar.InitArrows();
    if (IsFontOrIconFileOpen(&file) != 0) {
        FS_CloseFile(&file);
    }
}

void ModeDictionary::LoadZitenObjs() {
    DataFile pack;
    CompressibleFile file;
    ClearDataFile(&pack);
    InitFile(&file);
    if (mZitenFrameFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/ziten_ICN_frame.dat");
        mZitenFrameFile = AllocBlock(GetIconBufferSize(&file, 1));
        ReadFileData(&file, mZitenFrameFile, 0);
        DC_FlushRange(mZitenFrameFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mZitenFrameFile, GetFileDataSize(&file));
        mZitenFrameDesc = GetDataFileEntry(&pack, 0);
    }
    if (mZitenFrameObj == NULL) {
        mZitenFrameObj = new Obj(32);
        SetObjDesc(mZitenFrameObj, mZitenFrameDesc, 1, 1);
        SetObjPosition(mZitenFrameObj, 0x80, 0x60);
        SetObjAnim(mZitenFrameObj, 0);
        SetObjPriority(mZitenFrameObj, 0);
        SetObjParked(mZitenFrameObj, TRUE);
    }
    if (mZitenICNFile == NULL) {
        OpenCompressibleFile(&file, "mainmenu/ziten_ICN.dat");
        mZitenICNFile = AllocBlock(GetIconBufferSize(&file, 1));
        ReadFileData(&file, mZitenICNFile, 0);
        DC_FlushRange(mZitenICNFile, GetFileDataSize(&file));
        LoadDataFileData(&pack, mZitenICNFile, GetFileDataSize(&file));
        mZitenICNDesc = FindDataFileEntry(&pack, "type1ObjDesc");
    }
    if (mZitenICNObj == NULL) {
        mZitenICNObj = new Obj(96);
        SetObjDesc(mZitenICNObj, mZitenICNDesc, 1, 1);
        SetObjPosition(mZitenICNObj, 0x80, 0x60);
        SetObjAnim(mZitenICNObj, 0);
        SetObjPriority(mZitenICNObj, 0);
        SetObjParked(mZitenICNObj, TRUE);
    }
    if (IsFontOrIconFileOpen(&file) != 0) {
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

void ModeDictionary::PrintBody(u16 *text) {
    u16 *lineText;
    s32 line;
    s32 pos;
    s32 length;
    CompressibleFile file;
    CompressibleFile file2;
    FontTableRow *fontEntry;
    FontTableRow *fontEntry2;
    FontTableRow *candidate;
    FontTableRow *candidate2;
    s32 fontIndex;
    s32 fontIndex2;
    const char *tableName;
    const char *tableName2;
    FontHolder *font;
    FontHolder *font2;
    u32 size;
    u32 size2;
    const char *fontName;
    const char *fontName2;
    FontData *fontData;
    FontData *fontData2;
    u32 *pixels;
    u32 *pixels2;
    lineText = (u16 *) AllocBlock(40);
    pos = 0;
    length = 0;
    line = 0;
    while (text[pos] != 0 && line < DICTIONARY_BODY_LINE_COUNT) {
        lineText[length++] = text[pos++];
        if (length == DICTIONARY_BODY_LINE_CHARS || text[pos] == '\n' || text[pos] == 0) {
            lineText[length] = 0;
            SetTextBuffer(&mTextPrinter, 25, 2, &mTextPixels);
            font = gFontHolder;
            if (font->mFont == NULL) {
                fontEntry = gMenuFontTable;
                for (fontIndex = 0; fontIndex < 1; fontIndex++) {
                    candidate = &gMenuFontTable[fontIndex];
                    if (candidate->mId == 0) {
                        fontEntry = candidate;
                        break;
                    }
                }
                fontData = new FontData;
                if (fontData != NULL) {
                    u8 height = fontEntry->mGlyphHeight;
                    tableName = fontEntry->mWidthFileName;
                    fontName = fontEntry->mGlyphFileName;
                    fontData->mCellWidth = fontEntry->mCellWidth;
                    fontData->mGlyphHeight = height;
                    InitAndOpenFile(&file, fontName);
                    size = GetFileDataSize(&file);
                    fontData->mGlyphs = (u8 *) AllocBlock(size);
                    ReadFileData(&file, fontData->mGlyphs, 0);
                    DC_FlushRange(fontData->mGlyphs, size);
                    OpenCompressibleFile(&file, tableName);
                    size = GetFileDataSize(&file);
                    fontData->mWidths = (u8 *) AllocBlock(size);
                    ReadFileData(&file, fontData->mWidths, 0);
                    DC_FlushRange(fontData->mWidths, size);
                    if (((file.mStat & 0x10) != 0 ? TRUE : FALSE) != 0) {
                        FS_CloseFile(&file);
                    }
                }
                font->mFont = fontData;
            }
            SetTextFont(&mTextPrinter, font->mFont);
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
    lineText[0] = 0;
    for (; line < DICTIONARY_BODY_LINE_COUNT; line++) {
        SetTextBuffer(&mTextPrinter, 25, 2, &mTextPixels);
        font2 = gFontHolder;
        if (font2->mFont == NULL) {
            fontEntry2 = gMenuFontTable;
            for (fontIndex2 = 0; fontIndex2 < 1; fontIndex2++) {
                candidate2 = &gMenuFontTable[fontIndex2];
                if (candidate2->mId == 0) {
                    fontEntry2 = candidate2;
                    break;
                }
            }
            fontData2 = new FontData;
            if (fontData2 != NULL) {
                u8 height2 = fontEntry2->mGlyphHeight;
                tableName2 = fontEntry2->mWidthFileName;
                fontName2 = fontEntry2->mGlyphFileName;
                fontData2->mCellWidth = fontEntry2->mCellWidth;
                fontData2->mGlyphHeight = height2;
                InitAndOpenFile(&file2, fontName2);
                size2 = GetFileDataSize(&file2);
                fontData2->mGlyphs = (u8 *) AllocBlock(size2);
                ReadFileData(&file2, fontData2->mGlyphs, 0);
                DC_FlushRange(fontData2->mGlyphs, size2);
                OpenCompressibleFile(&file2, tableName2);
                size2 = GetFileDataSize(&file2);
                fontData2->mWidths = (u8 *) AllocBlock(size2);
                ReadFileData(&file2, fontData2->mWidths, 0);
                DC_FlushRange(fontData2->mWidths, size2);
                if (((file2.mStat & 0x10) != 0 ? TRUE : FALSE) != 0) {
                    FS_CloseFile(&file2);
                }
            }
            font2->mFont = fontData2;
        }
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
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mTextPrinter.mPixels,
                      mBackButton->mCharsVram->mBlock->mStart + 0x400, mTextPrinter.mPixelsSize);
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
        dest = offset + mRowButtons[0]->mCharsVram->mBlock->mStart;
    } else {
        dest = mRowButtons[0]->mCharsVram->mBlock->mStart + 0x580;
    }
    QueueCallFourArgs(gCallQueue, 150, (s32) GX_LoadOBJ, (s32) mTextPrinter.mPixels, dest, mTextPrinter.mPixelsSize);
}

s32 ModeDictionary::GetTappedRow(s32 touchX, s32 touchY) {
    s32 i;
    s32 row;
    row = -1;
    for (i = 0; i < 5; i++) {
        if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
            if (IsPointInTouchArea(mRowButtons[(mScroll + i) % DICTIONARY_ROW_COUNT], touchX, touchY) != 0) {
                row = i;
            }
        }
    }
    return row;
}

BOOL ModeDictionary::IsBackPressed(s32 touchX, s32 touchY) {
    if ((GetPressedKeys(&gInputMgr->mInput) & 0x4000) != 0) {
        if (IsPointInTouchArea(mBackButton, touchX, touchY) != 0) {
            return TRUE;
        }
    } else if ((GetPressedKeys(&gInputMgr->mInput) & 2) != 0 || (GetPressedKeys(&gInputMgr->mInput) & 8) != 0) {
        return TRUE;
    }
    return FALSE;
}

FactoryBase *ModeDictionary::UpdateList(s32 touchX, s32 touchY) {
    s32 i;
    s32 rowButton;
    s32 button;
    s32 coord;
    u8 newScroll;
    u8 oldScroll;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            rowButton = mScroll % DICTIONARY_ROW_COUNT;
            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                button = (rowButton + i) % DICTIONARY_ROW_COUNT;
                PrintRowName(button, GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIds[mScroll + i]].mNameId));
                SetCursorObjParked(mRowButtons[button], FALSE);
                SetCursorObjPosition(mRowButtons[button], GetObjX(mRowButtons[0]), i * 30 + 49);
                SetObjParked(mUnreadMarks[button],
                             IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                     mEntryIds[mScroll + i]) == 0
                                 ? TRUE
                                 : FALSE);
            }
            if (mEntryCount > DICTIONARY_ROW_COUNT) {
                SetupScrollBar(&mScrollBar, mEntryCount - DICTIONARY_ROW_COUNT, mScroll);
            } else {
                SetupScrollBar(&mScrollBar, 0, 0);
            }
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable->mCaptionId));
            SetupListPage();
            LoadSubBgByIndex(mParamTable->mSubBgIndex);
            reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xffffe0ff) | 0x1600;
            FadeInMainScreen(this, 10);
            FadeInSubScreen(this, 10);
            mStep = DICTIONARY_STEP_FADE_IN;
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            UpdateScrollBar(&mScrollBar, touchX, touchY);
            if (mScrolling == TRUE) {
                for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                    if (mRowButtons[i]->mDelayed != 0) {
                        break;
                    }
                    if (mRowButtons[i]->mMoving != 0) {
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
                        if (newScroll - oldScroll > 1) {
                            mScroll = newScroll - 1;
                            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                                rowButton = (mScroll + i) % DICTIONARY_ROW_COUNT;
                                PrintRowName(rowButton, GetKindText(gMessageTextMgr, 18,
                                                                    mParamTable[mEntryIds[mScroll + i]].mNameId));
                                SetCursorObjParked(mRowButtons[rowButton], FALSE);
                                SetCursorObjPosition(mRowButtons[rowButton], GetObjX(mRowButtons[0]), i * 30 + 49);
                                StartCursorObjMove(mRowButtons[rowButton], GetObjX(mRowButtons[i]), (i - 1) * 30 + 49,
                                                   0, 10);
                                SetObjParked(mUnreadMarks[rowButton],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mEntryIds[mScroll + i]) == 0
                                                 ? TRUE
                                                 : FALSE);
                            }
                        } else {
                            PrintRowName(button, GetKindText(gMessageTextMgr, 18,
                                                             mParamTable[mEntryIds[oldScroll + 5]].mNameId));
                            SetObjParked(
                                mUnreadMarks[button],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mEntryIds[mScroll + 5]) == 0);
                            coord = GetObjX(mRowButtons[0]);
                            SetCursorObjPosition(mRowButtons[button], (s16) coord, 199);
                            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                                rowButton = (mScroll + i) % DICTIONARY_ROW_COUNT;
                                coord = GetObjX(mRowButtons[i]);
                                StartCursorObjMove(mRowButtons[rowButton], coord, (i - 1) * 30 + 49, 0, 10);
                                SetCursorObjParked(mRowButtons[rowButton], FALSE);
                                if (button != rowButton) {
                                    SetObjParked(mUnreadMarks[rowButton],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mEntryIds[mScroll + i]) == 0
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
                                                                    mParamTable[mEntryIds[mScroll + i]].mNameId));
                                SetCursorObjParked(mRowButtons[rowButton], FALSE);
                                SetCursorObjPosition(mRowButtons[rowButton], GetObjX(mRowButtons[0]),
                                                     (i - 1) * 30 + 49);
                                StartCursorObjMove(mRowButtons[rowButton], GetObjX(mRowButtons[i]), i * 30 + 49, 0, 10);
                                SetObjParked(mUnreadMarks[rowButton],
                                             IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                         gGameData->mPlayerRecordIndices[0],
                                                                     mEntryIds[mScroll + i]) == 0
                                                 ? TRUE
                                                 : FALSE);
                            }
                        } else {
                            PrintRowName(button, GetKindText(gMessageTextMgr, 18,
                                                             mParamTable[mEntryIds[oldScroll - 1]].mNameId));
                            coord = GetObjX(mRowButtons[0]);
                            SetCursorObjPosition(mRowButtons[button], (s16) coord, 19);
                            SetObjParked(
                                mUnreadMarks[button],
                                IsDictionaryEntryUnread(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0],
                                                        mEntryIds[mScroll - 1]) == 0
                                    ? TRUE
                                    : FALSE);
                            for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                                rowButton = (mScroll + i) % DICTIONARY_ROW_COUNT;
                                coord = GetObjX(mRowButtons[i]);
                                StartCursorObjMove(mRowButtons[rowButton], coord,
                                                   ((i + 1) % DICTIONARY_ROW_COUNT) * 30 + 49, 0, 10);
                                SetCursorObjParked(mRowButtons[rowButton], FALSE);
                                if (button != rowButton) {
                                    SetObjParked(mUnreadMarks[rowButton],
                                                 IsDictionaryEntryUnread(gGameData->mPlayerRecords +
                                                                             gGameData->mPlayerRecordIndices[0],
                                                                         mEntryIds[mScroll + i]) == 0
                                                     ? TRUE
                                                     : FALSE);
                                }
                            }
                            mScroll--;
                        }
                    }
                    mScrolling = TRUE;
                    if (mScrollBar.mKnobGrabbed != 0) {
                        mSoundPlayer.Play(37);
                    }
                } else {
                    mTappedRow = GetTappedRow(touchX, touchY);
                }
            }
            if (mTappedRow != -1) {
                PressCursorObj(mRowButtons[(mScroll + mTappedRow) % DICTIONARY_ROW_COUNT], 0, 0, 1, 0, 0);
                mEntryIndex = mEntryIds[mScroll + mTappedRow];
                SetDictionaryEntryRead(gGameData->mPlayerRecords + gGameData->mPlayerRecordIndices[0], mEntryIndex);
                mSoundPlayer.Play(29);
                mStep = DICTIONARY_STEP_PICKED;
            } else {
                if (IsBackPressed(touchX, touchY) != 0) {
                    PressCursorObj(mBackButton, 0, 2, 1, 0, 0);
                    mSoundPlayer.Play(32);
                    mStep = DICTIONARY_STEP_LEAVE;
                }
            }
            break;
        case DICTIONARY_STEP_PICKED:
            if (mRowButtons[(mScroll + mTappedRow) % DICTIONARY_ROW_COUNT]->mPressTimer == 0) {
                StartMainScreenFadeToWhite(this, 10);
                StartSubScreenFadeToWhite(this, 10);
                mStep = DICTIONARY_STEP_TO_DETAIL;
            }
            break;
        case DICTIONARY_STEP_TO_DETAIL:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
                        SetCursorObjParked(mRowButtons[i], TRUE);
                        SetObjParked(mUnreadMarks[i], TRUE);
                    }
                    mScrollBar.SetParked(TRUE);
                    SetState(mParamTable[mEntryIndex].mDetailState);
                }
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mPressTimer == 0) {
                StartMainScreenFadeToWhite(this, 10);
                StartSubScreenFadeToWhite(this, 10);
                StopCurrentSoundSeq(30);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    return gFactoryModeField;
                }
            }
            break;
    }
    for (i = 0; i < DICTIONARY_ROW_COUNT; i++) {
        coord = GetObjY(mRowButtons[i]);
        SetObjPosition(mUnreadMarks[i], GetObjX(mUnreadMarks[i]), coord);
    }
    return NULL;
}

FactoryBase *ModeDictionary::UpdateDetailState1() {
    s32 touchX;
    s32 touchY;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mCaptionId));
            SetupDetailPage();
            LoadSubBgByIndex(mParamTable[mEntryIndex].mSubBgIndex);
            FadeInMainScreen(this, 10);
            FadeInSubScreen(this, 10);
            mStep = DICTIONARY_STEP_FADE_IN;
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            if (IsBackPressed(touchX, touchY) != 0) {
                PressCursorObj(mBackButton, 0, 2, 1, 0, 0);
                mSoundPlayer.Play(37);
                mStep = DICTIONARY_STEP_LEAVE;
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mPressTimer == 0) {
                StartMainScreenFadeToWhite(this, 10);
                StartSubScreenFadeToWhite(this, 10);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    SetState(DICTIONARY_STATE_LIST);
                }
            }
            break;
    }
    return NULL;
}

FactoryBase *ModeDictionary::UpdateDetailState2() {
    s32 touchX;
    s32 touchY;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mCaptionId));
            SetupDetailPage();
            LoadSubBgByIndex(mParamTable[mEntryIndex].mSubBgIndex);
            FadeInMainScreen(this, 10);
            FadeInSubScreen(this, 10);
            mStep = DICTIONARY_STEP_FADE_IN;
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            if (IsBackPressed(touchX, touchY) != 0) {
                PressCursorObj(mBackButton, 0, 2, 1, 0, 0);
                mSoundPlayer.Play(37);
                mStep = DICTIONARY_STEP_LEAVE;
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mPressTimer == 0) {
                StartMainScreenFadeToWhite(this, 10);
                StartSubScreenFadeToWhite(this, 10);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    SetState(DICTIONARY_STATE_LIST);
                }
            }
            break;
    }
    return NULL;
}

FactoryBase *ModeDictionary::UpdateDetailState3() {
    s32 touchX;
    s32 touchY;
    switch (mStep) {
        case DICTIONARY_STEP_SETUP:
            PrintSubScreenHeading(GetKindText(gMessageTextMgr, 18, mParamTable[mEntryIndex].mCaptionId));
            SetupDetailPage();
            LoadSubBgByIndex(mParamTable[mEntryIndex].mSubBgIndex);
            FadeInMainScreen(this, 10);
            FadeInSubScreen(this, 10);
            mStep = DICTIONARY_STEP_FADE_IN;
            SetObjParked(mZitenFrameObj, FALSE);
            SetObjParked(mZitenICNObj, FALSE);
            break;
        case DICTIONARY_STEP_FADE_IN:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
                    mStep = DICTIONARY_STEP_INPUT;
                }
            }
            break;
        case DICTIONARY_STEP_INPUT:
            if (IsBackPressed(touchX, touchY) != 0) {
                PressCursorObj(mBackButton, 0, 2, 1, 0, 0);
                mSoundPlayer.Play(37);
                mStep = DICTIONARY_STEP_LEAVE;
            }
            break;
        case DICTIONARY_STEP_LEAVE:
            if (mBackButton->mPressTimer == 0) {
                StartMainScreenFadeToWhite(this, 10);
                StartSubScreenFadeToWhite(this, 10);
                mStep = DICTIONARY_STEP_WAIT_LEAVE;
            }
            break;
        case DICTIONARY_STEP_WAIT_LEAVE:
            if (IsMainScreenFadeDone(this) != 0) {
                if (IsSubScreenFadeDone(this) != 0) {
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
