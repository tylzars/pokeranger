#pragma once

#include "types.h"
#include "Graphics/bg_handle_construct.h"
#include "Memory/new_and_delete.h"
#include "identity_and_scale_matrices.h"

#define MAP_BG_ANIM_COUNT 16
// tint color that leaves the palette as it is
#define MAP_BG_TINT_NONE 0x7fff
struct RegionBlock;

struct BgAnimCommand;

struct MapBgParams {
    union {
        struct {
            /* 00 */ u8 mAnimsWriteCopies;
            /* 01 */ u8 mIsBlank;
            /* 02 */ s16 mBgNumber;
            /* 04 */ s16 mPriority;
            /* 06 */ u8 pad_06[0x2];
            /* 08 */ u8 *mChars;
            /* 0c */ s32 mCharsSize;
            /* 10 */ u16 mTileBytes;
            /* 12 */ u8 pad_12[0x2];
            /* 14 */ const u8 *mPalette;
            /* 18 */ u32 mPaletteSize;
            /* 1c */ u16 *mScreenMap;
            /* 20 */ s16 mMapWidth;
            /* 22 */ s16 mMapHeight;
            /* 24 */ s16 mMapCellWidth;
            /* 26 */ s16 mMapCellHeight;
            /* 28 */ s16 mCellTiles;
            /* 2a */ u8 pad_2a[0x2];
            /* 2c */ BgAnimCommand **mAnimScripts;
        };
        u32 mWords[12];
    };
};

struct BgAnimRect {
    /* 00 */ s16 mEdges[4];
};

struct BgAnimBounds {
    /* 00 */ s16 mColorRange[2];
    /* 04 */ BgAnimRect mMapRect;
    /* 0c */ BgAnimRect mTileRect;
};

struct BgAnimDest {
    /* 00 */ u16 *mPalette;
    /* 04 */ u16 *mScreenMap;
    /* 08 */ u8 *mChars;
    /* 0c */ u16 mMapWidth;
    /* 0e */ u16 mTileBytes;
};

struct BgAnim {
    /* 00 */ const void *mSourcePalette;
    /* 04 */ const u16 *mSourceScreenMap;
    /* 08 */ u8 *mSourceChars;
    /* 0c */ BgAnimBounds mBounds;
    /* 20 */ BgAnimDest mDest;
    /* 30 */ BgAnimCommand *mScript;
    /* 34 */ BgAnimCommand *mCommand;
    /* 38 */ s32 mRunFrames;
    /* 3c */ s32 mWaitTimer;
};

// A scrolling map background on BG2 or BG3, streamed around the scroll position, with animations and tint.
class MapBg : public BgHandle {
public:
    static void *operator new(unsigned long size) {
        return ::operator new(size);
    }
    MapBg(MapBgParams *params);
    virtual ~MapBg();
    virtual void SetupHandleBg();
    virtual void ReleaseBg();
    /* 00c */ RegionBlock *mCharsBlock;
    /* 010 */ MapBgParams mParams;
    /* 040 */ u8 mIsActivated;
    /* 041 */ u8 mFullUploadPending;
    /* 042 */ u8 mPaletteUploadPending;
    /* 043 */ u8 mScreenMapUploadPending;
    /* 044 */ u8 mColorsInverted;
    /* 045 */ u8 pad_045[0x1];
    /* 046 */ s16 mBgNumber;
    /* 048 */ s16 mVramMapWidth;
    /* 04a */ s16 mVramMapHeight;
    /* 04c */ s32 mCharsVramSize;
    /* 050 */ s16 mScrollX;
    /* 052 */ s16 mScrollY;
    /* 054 */ s16 mWindowOffsetX;
    /* 056 */ s16 mWindowOffsetY;
    /* 058 */ s16 mLoadedScrollX;
    /* 05a */ s16 mLoadedScrollY;
    /* 05c */ s16 mWindowCol;
    /* 05e */ s16 mWindowRow;
    /* 060 */ u8 *mCharsCopy;
    /* 064 */ u16 *mPaletteCopy;
    /* 068 */ u16 *mScreenMapCopy;
    /* 06c */ u8 *mCurrentChars;
    /* 070 */ u16 *mCurrentScreenMap;
    /* 074 */ s16 *mWindowScreenMap;
    /* 078 */ s16 *mUploadedSlotCells;
    /* 07c */ s16 *mSlotCells;
    /* 080 */ s16 *mCellSlots;
    /* 084 */ s16 mWindowCellWidth;
    /* 086 */ s16 mWindowCellHeight;
    /* 088 */ const void *mCurrentPalette;
    /* 08c */ s32 mWaveAmplitude;
    /* 090 */ s32 mWaveFrequencyShift;
    /* 094 */ s32 mWaveSpeed;
    /* 098 */ u8 mBlankTile[0x40];
    /* 0d8 */ u16 mTintColor;
    /* 0da */ u8 pad_0da[0x2];
    /* 0dc */ u16 *mTintedPalette;
    /* 0e0 */ s32 mScale;
    /* 0e4 */ BgAnimBounds mAnimBounds;
    /* 0f8 */ BgAnim mAnims[MAP_BG_ANIM_COUNT];
};

// One command of a background animation script.
#define BG_ANIM_WAIT 1
#define BG_ANIM_HOLD 2
#define BG_ANIM_JUMP 3
#define BG_ANIM_ROTATE_UP 5
#define BG_ANIM_ROTATE_DOWN 6
#define BG_ANIM_COPY_TILES 7
#define BG_ANIM_WRITE_MAP 8
#define BG_ANIM_PALETTE_CHANGED 1
#define BG_ANIM_MAP_CHANGED 2
#define BG_ANIM_CHARS_CHANGED 4
struct BgAnimCommand {
    union {
        struct {
// Opcode; in the word after a map write command it holds the destination row.
            /* 00 */ u16 mOpcode;
            /* 02 */ u8 mPaletteRow;
            /* 03 */ u8 mFirstColor;
            /* 04 */ u8 mLastColor;
            /* 05 */ u8 mUnk_05;
            /* 06 */ u16 mUnk_06;
        };
        struct {
            /* 00 */ u16 pad_00;
            /* 02 */ u16 mRectStart;
            /* 04 */ u16 mRectEnd;
            /* 06 */ u16 mDestPosition;
        };
        struct {
            /* 00 */ u16 pad_00w;
            /* 02 */ u16 pad_02w;
            /* 04 */ s32 mAmount;
        };
    };
};

extern const BgAnimBounds gEmptyBgAnimBounds;

BgAnimBounds ComputeBgAnimBounds(BgAnimCommand **scripts, s32 width, u32 tileBytes);
s32 AdvanceBgAnim(BgAnim *anim, s32 background, s32 vramOffset);

struct BgAnimCommand;
class MapBg;

typedef struct BgAffineMatrices {
    /* 00 */ Matrix2x2 mMatrices[4];
} BgAffineMatrices;

typedef struct BgScrollValues {
    /* 00 */ s32 mValues[4];
} BgScrollValues;

// The affine matrix and scroll position of each BG, written during the frame and copied over at VBlank.
typedef struct BgAffineMgr {
    BgAffineMgr();
    ~BgAffineMgr();
    void CopyNextToCurrent();

    /* 00 */ BgAffineMatrices mCurrentMatrices;
    /* 40 */ BgScrollValues mCurrentScrollX;
    /* 50 */ BgScrollValues mCurrentScrollY;
    /* 60 */ BgAffineMatrices mNextMatrices;
    /* a0 */ BgScrollValues mNextScrollX;
    /* b0 */ BgScrollValues mNextScrollY;
} BgAffineMgr;

struct DispCntBgBits {
    /* 00 */ u32 mBgMode : 3;
    /* 00 */ u32 mBg0Is3d : 1;
    /* 00 */ u32 pad_00_4 : 4;
    /* 00 */ u32 mVisibleLayers : 5;
    /* 00 */ u32 pad_00_13 : 19;
};

union DispCntBgWord {
    /* 00 */ u32 mRaw;
    /* 00 */ DispCntBgBits mBits;
};

void StartMapBgAnimWrapper(MapBg *mapBg, BgAnimCommand *script);
void StopMapBgAnim(MapBg *mapBg, BgAnimCommand *script);
s32 StartMapBgAnimByIndex(MapBg *mapBg, s32 index);
s32 StartMapBgAnim(MapBg *mapBg, BgAnimCommand *script);
void SetMapBgColorsInverted(MapBg *mapBg, BOOL inverted);
void SetMapBgTintColor(MapBg *mapBg, u16 tintColor);
void BuildMapBgPalette(MapBg *mapBg);
void SetMapBgScroll(MapBg *mapBg, s32 scrollX, s32 scrollY);
void NopMapBg(MapBg *mapBg);
BOOL QueueMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY);
void QueueBlankMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY);
void QueueBg3ScreenUpload(const void *src, s32 destOffset, s32 size);
void QueueBg2ScreenUpload(const void *src, s32 destOffset, s32 size);
void QueueCellMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY);
void QueuePlainMapBgScreenMap(MapBg *mapBg, s32 scrollX, s32 scrollY);
void ClearMapBgPaletteUploadPending(MapBg *mapBg);
void ClearMapBgFullUploadPending(MapBg *mapBg);
BOOL IsMapBgPaletteUploadPending(MapBg *mapBg);
BOOL IsMapBgFullUploadPending(MapBg *mapBg);

struct LineScrollMgr;

extern BgAffineMgr *gBgAffineMgr;

BOOL QueueMapBgPalette(MapBg *mapBg);
void QueueBlankMapBgPalette(MapBg *mapBg);
void QueueCellMapBgPalette(MapBg *mapBg);
void QueuePlainMapBgPalette(MapBg *mapBg);
BOOL QueueMapBgChars(MapBg *mapBg);
BOOL QueueBlankMapBgChars(MapBg *mapBg);
void QueueBg3CharsUpload(const void *src, s32 destOffset, s32 size);
void QueueBg2CharsUpload(const void *src, s32 destOffset, s32 size);
BOOL QueueCellMapBgChars(MapBg *mapBg, BOOL uploadAll);
BOOL QueuePlainMapBgChars(MapBg *mapBg);
void SetMapBgLayout(MapBg *mapBg, s32 bgNumber, s32 vramMapWidth, s32 vramMapHeight, s32 charsVramSize);

extern "C" void MI_CpuCopy8(const void *srcp, void *dstp, u32 size);

s32 GetBgBit(s32 background);
