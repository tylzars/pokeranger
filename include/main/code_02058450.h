#pragma once

#include "types.h"

#define FLOW_DIR_NEG_Z 0
#define FLOW_DIR_POS_Z 0x10
#define FLOW_DIR_NEG_X 0x20
#define FLOW_DIR_POS_X 0x30
struct Unk02003260C;
struct Unk0204fc00B;

struct Unk02058450D {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
};

struct Unk02058450M {
    /* 00 */ u16 *mUnk_00;
    /* 04 */ u32 mUnk_04;
    /* 08 */ u32 mUnk_08;
    /* 0c */ Unk02058450D *mUnk_0c;
};

struct Unk02058450A {
    /* 0000 */ u8 pad_0000[0xc];
    /* 000c */ Unk02058450D mUnk_000c;
    /* 0014 */ u8 pad_0014[0x340];
    /* 0354 */ Unk02058450M *mUnk_0354;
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

    /* 00 */ u8 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0c */ Unk02058450D mUnk_0c;
    /* 14 */ u8 mUnk_14;
    /* 15 */ u8 mUnk_15;
    /* 18 */ Vec3 mUnk_18;
    /* 24 */ Vec3 mUnk_24;
    /* 30 */ Vec3 mUnk_30;
    /* 3c */ Unk02058450D mUnk_3c;
    /* 44 */ Unk02003260C *mUnk_44;
};

struct Unk02058450E {
    /* 00 */ u8 pad_00[0x4c];
    /* 4c */ s32 mUnk_4c;
    /* 50 */ FlowKind mUnk_50[1];
};

s32 GetCellTerrain(MapColl *probe, Unk02058450D *cell);
