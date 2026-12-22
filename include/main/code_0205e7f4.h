#pragma once

#include "types.h"
#include "main/code_020b62ac.h"
// Way a map arrow points and moves.
#define MAP_ARROW_NEG_Z 1
#define MAP_ARROW_POS_Z 2
#define MAP_ARROW_NEG_X 3
#define MAP_ARROW_POS_X 4

class Map;

struct MapArrowSource {
    /* 00 */ u16 mMapCollEntryIndex;
    /* 02 */ u16 mUnk_02;
};

struct MapArrow {
    /* 00 */ s32 mMinX;
    /* 04 */ s32 mMinZ;
    /* 08 */ s32 mMaxX;
    /* 0c */ s32 mMaxZ;
    /* 10 */ s32 mX;
    /* 14 */ s32 mZ;
    /* 18 */ u8 mEnabled;
    /* 19 */ u8 mFacing;
    /* 1a */ u8 mDirection;
    /* 1b */ u8 mFadeLevel;
};

struct Unk0205e7f4 {
    /* 00 */ Map *mMap;
    /* 04 */ u8 mHidden;
    /* 05 */ u8 mAnyShown;
    /* 06 */ u16 mScrollFrames;
    /* 08 */ s32 mScrollOffset;
    /* 0c */ Unk020b63a0 mTexture;
    /* 18 */ s32 mArrowCount;
    /* 1c */ MapArrow *mArrows;
};

void func_0205e7f4(Unk0205e7f4 *arrows);
void func_0205e9fc(Unk0205e7f4 *arrows);
void func_0205eab0(Unk0205e7f4 *arrows);
void BuildMapArrows(Unk0205e7f4 *arrows);
Unk0205e7f4 *func_0205ed34(Unk0205e7f4 *arrows);
Unk0205e7f4 *func_0205ed54(Unk0205e7f4 *arrows, Map *map);
