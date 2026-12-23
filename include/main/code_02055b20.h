#pragma once

#include "types.h"
#include "main/code_02096248.h"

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

struct BgAnim {
    /* 00 */ u8 pad_00[0x8];
    /* 08 */ u8 *mSourceChars;
    /* 0c */ u8 pad_0c[0xc];
    /* 18 */ s16 mOriginX;
    /* 1a */ s16 mOriginY;
    /* 1c */ s16 mSourceMaxX;
    /* 1e */ u8 pad_1e[0x2];
    /* 20 */ u16 *mPalette;
    /* 24 */ u16 *mScreenMap;
    /* 28 */ u8 *mChars;
    /* 2c */ u16 mMapWidth;
    /* 2e */ u16 mTileBytes;
    /* 30 */ s32 mScript;
    /* 34 */ BgAnimCommand *mCommand;
    /* 38 */ s32 mRunFrames;
    /* 3c */ s32 mWaitTimer;
};

extern const Unk02096248D gEmptyBgAnimBounds;

Unk02096248D ComputeBgAnimBounds(BgAnimCommand **scripts, s32 width, u32 tileBytes);
s32 AdvanceBgAnim(BgAnim *anim, s32 background, s32 vramOffset);
