#pragma once

#include "types.h"
#include "Map/stored_map_special.h"

#define MAP_CELL_OVERRIDE 0x8000
#define MAP_CELL_OVERRIDE_INDEX 0x7fff
#define MAP_CELL_ATTR_INDEX 0xff
#define MAP_CELL_COLL_ENTRY 0x7f00
#define FLOW_DIR_NEG_Z 0
#define FLOW_DIR_POS_Z 0x10
#define FLOW_DIR_NEG_X 0x20
#define FLOW_DIR_POS_X 0x30
#define MAP_ATTR_FLOW 0x80000000
#define MAP_ATTR_FLOW_KIND 3
#define MAP_ATTR_FLOW_DIR 0x30
// MapCellAttr::mCollision bits of a cell without MAP_ATTR_FLOW
#define MAP_ATTRS_BLOCKED 6
#define MAP_ATTR_LADDER 0x10
#define MAP_ATTR_JUMP_DOWN 0x20
#define MAP_ATTR_FALL 0x40
#define MAP_ATTR_RECALL_LADDER 0x80
#define MAP_ATTR_JUMP0_POS_Z 0x100
#define MAP_ATTR_JUMP0_NEG_X 0x200
#define MAP_ATTR_JUMP0_POS_X 0x400
#define MAP_ATTR_JUMP1_POS_Z 0x800
#define MAP_ATTR_JUMP1_NEG_X 0x1000
#define MAP_ATTR_JUMP1_POS_X 0x2000
#define MAP_ATTR_BLOCKS_POKEMON 0x20000000
class Map;
struct MapCellOverride;

struct MapCellAttr {
    /* 00 */ s32 mCollision;
    /* 04 */ s32 mTerrain;
};

struct MapCollEntry;
struct MapRecord;

struct MapCollHeader {
    /* 00 */ u16 *mCells;
    /* 04 */ u32 mWidth;
    /* 08 */ u32 mHeight;
    /* 0c */ MapCellAttr *mAttrs;
    /* 10 */ MapCollEntry *mCollEntries;
    /* 14 */ MapRecord *mRecords;
    /* 18 */ s32 mRecordCount;
};

class MapColl {
public:
    MapColl() {}
    MapColl(s32 radius);
    void SetRadius(s32 radius);
    BOOL RestoreMapCell(Map *map, MapCellAttr *cell, MapCellOverride *override);
    void OverrideMapCell(Map *map, MapCellAttr *cell, MapCellOverride *override);

    /* 00 */ u8 mDisabled;
    /* 04 */ s32 mUnroundedRadius;
    /* 08 */ s32 mRadius;
    /* 0c */ MapCellAttr mCollisionMask;
    /* 14 */ u8 mHit;
    /* 15 */ u8 mStuck;
    /* 18 */ Vec3 mHitPos;
    /* 24 */ Vec3 mContactPos;
    /* 30 */ Vec3 mReflectPos;
    /* 3c */ MapCellAttr mHitCollision;
    /* 44 */ Map *mMap;
};

s32 GetCellTerrain(MapColl &probe, MapCellAttr *cell);
