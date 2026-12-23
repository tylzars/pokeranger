#pragma once

#include "types.h"
#include "main/code_020b20b0.h"

struct EffectCsvRow;

typedef struct EffectFilePath {
    /* 00 */ char mText[1];
} EffectFilePath;

typedef struct EffectPathView {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ EffectFilePath mPath;
} EffectPathView;

EffectFilePath *BuildEffectFilePath(EffectPathView *view, const char *fileName);

typedef struct EffectReqCsvRow {
    /* 00 */ u8 mUnk_00[3];
    /* 03 */ u8 mPriority;
    /* 04 */ u8 pad_04[0x29];
    /* 2d */ u8 mUnk_2d;
    /* 2e */ u8 mUnk_2e;
    /* 2f */ u8 mEmitPattern;
    /* 30 */ s16 mSpeed;
    /* 32 */ u16 mUnk_32;
    /* 34 */ u16 mUnk_34;
    /* 36 */ u16 mUnk_36;
    /* 38 */ u32 mUnk_38_0 : 11;
    /* 38 */ u32 mChildEffectId : 11;
    /* 38 */ u32 mUnk_38_22 : 10;
    /* 3c */ u16 mUnk_3c;
    /* 3e */ u8 pad_3e[2];
} EffectReqCsvRow;

typedef struct EffectCsvTables {
    /* 00 */ EffectReqCsvRow *mEffectReqCsv;
    /* 04 */ EffectCsvRow *mEffectCsv;
} EffectCsvTables;

EffectReqCsvRow *GetEffectReqCsvRow(EffectCsvTables *tables, s32 index);

typedef struct EffectCsvRow {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ u32 mDepthLayer : 7;
    /* 08 */ u32 mUnk_8_7 : 12;
    /* 08 */ u32 mUnk_8_19 : 13;
    /* 0c */ u32 mUnk_c_0 : 11;
    /* 0c */ u32 mHitExtentPercent : 10;
    /* 0c */ u32 mUnk_c_21 : 11;
    /* 10 */ u8 mUnk_10[3];
    /* 13 */ u8 mUnk_13_0 : 4;
    /* 13 */ u8 mBeamWidthKind : 4;
} EffectCsvRow;

EffectCsvRow *GetEffectCsvRow(EffectCsvTables *tables, s32 index);
EffectFilePath *BuildEffectReqFilePath(EffectPathView *view, const char *row);
EffectCsvTables *ReleaseEffectCsvTables(EffectCsvTables *tables);
EffectCsvTables *LoadEffectCsvTables(EffectCsvTables *tables);

extern EffectCsvTables *gEffectCsvTables;
