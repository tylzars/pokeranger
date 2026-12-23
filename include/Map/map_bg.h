#pragma once

#include "types.h"
#include "Message/text_printer.h"
#include "identity_and_scale_matrices.h"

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
