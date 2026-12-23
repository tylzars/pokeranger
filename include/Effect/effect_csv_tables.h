#pragma once

#include "types.h"
#include "Memory/new_and_delete.h"

struct EffectCsvRow;

typedef struct EffectFilePath {
    /* 00 */ char mText[0x24];
} EffectFilePath;

typedef struct EffectReqCsvRow {
    /* 00 */ u32 pad_00_0 : 11;
    /* 00 */ u32 mUnk_00_11 : 4;
    /* 00 */ u32 mMoveKind : 4;
    /* 00 */ u32 mKeptOnHit : 5;
    /* 03 */ u32 mPriority : 8;
    /* 04 */ s32 mHitTypeBits;
    /* 08 */ s16 mHitOffsetX;
    /* 0a */ s16 mHitOffsetZ;
    /* 0c */ char mFileName[0x20];
    /* 2c */ u8 mStrength;
    /* 2d */ u8 mEmitCount;
    /* 2e */ u8 mInterval;
    /* 2f */ u8 mEmitPattern;
    /* 30 */ s16 mSpeed;
    /* 32 */ u16 mDurationFrameCount;
    /* 34 */ u16 mTrailEffectId;
    /* 36 */ u16 mEndEffectId;
    /* 38 */ u32 mEndHitEffectId : 11;
    /* 38 */ u32 mChildEffectId : 11;
    /* 38 */ u32 mHitBonus : 7;
    /* 38 */ u32 mUseSoundQueue : 1;
    /* 38 */ u32 pad_38_30 : 2;
    /* 3c */ u16 mStartSoundId;
    /* 3e */ u16 mEndSoundId;
} EffectReqCsvRow;

typedef struct EffectCsvTables {
    EffectCsvTables();
    ~EffectCsvTables();
    /* 00 */ EffectReqCsvRow *mEffectReqCsv;
    /* 04 */ EffectCsvRow *mEffectCsv;
    /* 08 */ EffectFilePath mPath;
} EffectCsvTables;

EffectFilePath *BuildEffectFilePath(EffectCsvTables *tables, const char *fileName);

EffectReqCsvRow *GetEffectReqCsvRow(EffectCsvTables *tables, s32 index);

// EffectCsvRow::mOptionBits
#define EFFECT_OPTION_SHADOW 1
#define EFFECT_OPTION_HIT_AREA_FOLLOWS_ANIM 2
#define EFFECT_OPTION_END_EFFECTS_SCALED 4
#define EFFECT_OPTION_ANIM_OFFSET 8
typedef struct EffectCsvRow {
    /* 00 */ u32 pad_00_0 : 11;
    /* 00 */ u32 mLifeFrameCount : 12;
    /* 00 */ u32 mColorAnimId : 5;
    /* 00 */ u32 mOptionBits : 4;
    /* 04 */ u16 mStartAlpha : 5;
    /* 04 */ u16 mFadeDelayFrameCount : 11;
    /* 06 */ u16 mEndAlpha : 5;
    /* 06 */ u16 mFadeFrameCount : 11;
    /* 08 */ u32 mDepthLayer : 7;
    /* 08 */ u32 mStartSizePercent : 12;
    /* 08 */ u32 mEndSizePercent : 12;
    /* 08 */ u32 mCullDisabled : 1;
    /* 0c */ u32 mResizeFrameCount : 11;
    /* 0c */ u32 mHitExtentPercent : 10;
    /* 0c */ u32 mHitHoleExtentPercent : 10;
    /* 0c */ u32 mStopAnimAtEnd : 1;
    /* 10 */ s16 mSpinSpeed;
    /* 12 */ u8 mResizeKind : 4;
    /* 12 */ u8 mEndKind : 4;
    /* 13 */ u8 mSpinKind : 4;
    /* 13 */ u8 mBeamWidthKind : 4;
} EffectCsvRow;

EffectCsvRow *GetEffectCsvRow(EffectCsvTables *tables, s32 index);
EffectFilePath *BuildEffectReqFilePath(EffectCsvTables *tables, const EffectReqCsvRow *row);

extern EffectCsvTables *gEffectCsvTables;
