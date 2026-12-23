#pragma once

#include "types.h"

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

struct FlowKind {
    /* 00 */ s32 mSpeed;
    /* 04 */ s32 mMode;
    /* 08 */ u8 mLock;
    /* 09 */ u8 mCentering;
    /* 0a */ u8 pad_0a[2];
};

class MapColl {
public:
    MapColl() {}
    MapColl(s32 a);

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

class MapAccess {
public:
    MapAccess(Map *a) {
        mUnk_00 = a;
    }

    /* 00 */ Map *mUnk_00;
};

struct Unk02058450E {
    /* 00 */ u8 pad_00[0x4c];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ FlowKind mUnk_50[1];
};

s32 GetCellTerrain(MapColl *probe, MapCellAttr *cell);
