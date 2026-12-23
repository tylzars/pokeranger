#pragma once

#include "types.h"
#include "Map/map_params.h"
#include "Collision/map_coll_types.h"
#include "File/data_file.h"
#include "Runtime/string_functions.h"
#include "Map/map_bg.h"

// mArrivalWalkKind: the players slide in at once, or after a delay.
#define ARRIVAL_WALK_AT_ONCE 1
#define ARRIVAL_DIRECTION_FALL_IN 100
#define ARRIVAL_DIRECTION_JUMP_DOWN_IN 101
#define ARRIVAL_DIRECTION_SLIDE_IN 102
#define ARRIVAL_DIRECTION_FADE_IN 103
#define ARRIVAL_DIRECTION_SPIN_IN 104
#define ARRIVAL_WALK_DELAYED 2

struct MapRecord {
    /* 00 */ char *mName;
    /* 04 */ u16 mCellX;
    /* 06 */ u16 mCellZ;
    /* 08 */ s8 mOffsetX;
    /* 09 */ s8 mOffsetZ;
    /* 0a */ u8 mDirection;
    /* 0b */ u8 mUnk_0b;
    /* 0c */ u8 pad_0c;
    /* 0d */ u8 mIsJumpEndPoint;
    /* 0e */ u8 mArrivalWalkKind;
    /* 0f */ u8 mSpawnsYakumono;
    /* 10 */ u8 mFgmSequenceId;
    /* 11 */ u8 pad_11[0x3];
    /* 14 */ BgAnimCommand *mBgAnimScript;
};

struct MapBmpData {
    /* 00 */ u16 mWidth;
    /* 02 */ u16 mHeight;
    /* 04 */ u16 mColorCount;
    /* 06 */ u16 mBlockTiles;
    /* 08 */ u8 *mChars;
    /* 0c */ const u8 *mPalette;
};

struct MapCollEntry;
struct MapArrows;

struct MapBgParts {
    /* 00 */ u16 *mScreenMap;
    /* 04 */ u8 *mChars;
    /* 08 */ const u8 *mPalette;
    /* 0c */ u16 mMapWidth;
    /* 0e */ u16 mMapHeight;
    /* 10 */ s32 mCharsSize;
    /* 14 */ u16 mPaletteSize;
    /* 16 */ u8 pad_16[0x2];
};

class MapBase {
public:
    virtual ~MapBase();
};

class MapData {
public:
    MapData(s32 mapId);
    inline void LocateGraphicsBlocks(const u8 *charFile, const u8 *screenFile, const u8 *paletteFile);
    virtual ~MapData();
    MapCollEntry *GetMapCollEntry(s32 entryIndex);
    s32 LookupMapRecordIndex();
    s32 FindMapRecordIndex(const char *name);
    MapRecord *GetMapRecord(s32 index);

    /* 0004 */ s32 mMapId;
    /* 0008 */ MapCellAttr mDefaultCellAttr;
    /* 0010 */ MapTerrainParams mTerrainParams[32];
    /* 0310 */ void *mMapFile;
    /* 0314 */ DataFile *mData;
    /* 0318 */ MapBgParts mBgParts[2];
    /* 0348 */ u16 mMapCellWidth;
    /* 034a */ u16 mMapCellHeight;
    /* 034c */ u16 mCellTiles;
    /* 034e */ u8 pad_034e[0x2];
    /* 0350 */ MapCollHeader *mCollHeader;
    /* 0354 */ u8 *mArrowSources;
    /* 0358 */ s32 mArrowCount;
    /* 035c */ BgAnimCommand **mAnimScripts;
    /* 0360 */ s32 mCollEntryCount;
    /* 0364 */ MapArrows *mArrows;
};
