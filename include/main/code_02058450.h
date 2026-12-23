#pragma once

#include "types.h"

#define FLOW_DIR_NEG_Z 0
#define FLOW_DIR_POS_Z 0x10
#define FLOW_DIR_NEG_X 0x20
#define FLOW_DIR_POS_X 0x30
#define MAP_ATTR_FLOW 0x80000000
#define MAP_ATTR_FLOW_KIND 3
#define MAP_ATTR_FLOW_DIR 0x30
class Map;
struct Unk0204fc00B;

struct MapCellAttr {
    /* 00 */ s32 mCollision;
    /* 04 */ s32 mTerrain;
};

struct Unk020519ccM;
struct MapRecord;

struct MapCollHeader {
    /* 00 */ u16 *mCells;
    /* 04 */ u32 mWidth;
    /* 08 */ u32 mHeight;
    /* 0c */ MapCellAttr *mAttrs;
    /* 10 */ Unk020519ccM *mUnk_10;
    /* 14 */ MapRecord *mRecords;
    /* 18 */ s32 mRecordCount;
};

struct Unk02058450A {
    /* 0000 */ u8 pad_0000[0xc];
    /* 000c */ MapCellAttr mUnk_000c;
    /* 0014 */ u8 pad_0014[0x340];
    /* 0354 */ MapCollHeader *mUnk_0354;
    /* 0358 */ u8 pad_0358[0x1790];
    /* 1ae8 */ Unk0204fc00B *mUnk_1ae8;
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
    /* 04 */ s32 mUnk_04;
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

struct Unk02058450E {
    /* 00 */ u8 pad_00[0x4c];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ FlowKind mUnk_50[1];
};

s32 GetCellTerrain(MapColl *probe, MapCellAttr *cell);
