#pragma once

#include "types.h"
#include "main/code_0201c184.h"

struct Unk02003260A;
struct Unk0201b174;
class Unk02040018E;

struct Unk0201b854A {
    /* 0x0000 */ u8 pad_0000[0x1544];
    /* 0x1544 */ u32 mUnk_1544[32];
    /* 0x15c4 */ u32 mUnk_15c4[32];
};

#define AREA_TRIGGER_INSIDE 1
#define AREA_TRIGGER_LEAVE 2
struct Unk0201b854D {
    /* 0x00 */ s32 mEventId;
    /* 0x04 */ u16 mMapId;
    /* 0x06 */ u16 mKind;
    /* 0x08 */ s32 mCorners[8];
    /* 0x28 */ Unk0201c184 mUnk_28;
    /* 0x34 */ Unk0201c184 mUnk_34;
    /* 0x40 */ Unk0201c184 mUnk_40;
    /* 0x4c */ Unk0201c184 mUnk_4c;
};

struct Unk02056854B;

struct Unk0201b854E {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ Unk0201b854D *mEventList;
    /* 0x1c */ u8 pad_1c[0xc];
    /* 0x28 */ u16 mEventCount;
};

struct Unk0201b854G {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ Unk02056854B *mUnk_14;
    /* 0x18 */ s32 mUnk_18;
};

void func_0201b854(Unk0201b174 *missionData);
void func_0201b8c0(Unk0201b174 *missionData);
Unk0201b174 *func_0201b900(Unk0201b174 *missionData);
Unk0201b174 *func_0201b944(Unk0201b174 *missionData);
void func_0201ba6c(Unk0201b174 *missionData, Unk0201b854A *save);
void func_0201baa4(Unk0201b174 *missionData);
Vec3 func_0201bac8(Unk02040018E *map);
s32 func_0201bc7c(Unk02003260A *a, s32 playerIndex, Unk02040018E *map, Vec3 *position);
s32 func_0201bd74(Unk02003260A *a, s32 playerIndex, Unk02040018E *map, Vec3 *oldPos, Vec3 *newPos, s32 fire);
BOOL AreTriggerConditionsMet(void *a, Unk0201b854D *trigger);
