#pragma once

#include "types.h"
#include "itcm/code_01ffb4f0.h"
#include "main/code_02003260.h"
#include "main/code_02058450.h"
#include "main/code_02048acc.h"
#include "main/code_02053a20.h"

struct Unk02057214B {
    /* 00 */ u8 pad_00[0x3c];
    /* 3c */ s32 mBaseFlowX;
    /* 40 */ s32 mBaseFlowY;
    /* 44 */ s32 mBaseFlowZ;
    /* 48 */ s32 mBaseFlowSpeed;
};

s32 IsFlowLockedAt(MapColl *probe, Vec3 *pos);
u8 GetFlowKindLock(Unk02058450E *mapSpecial, s32 kind);
Unk02053e88A GetFlowPushAt(MapColl *probe, Vec3 *pos, s32 applyAll);
u8 GetFlowKindCentering(Unk02058450E *mapSpecial, s32 kind);
s32 GetFlowKindSpeed(Unk02058450E *mapSpecial, s32 kind);
s32 GetFlowKindMode(Unk02058450E *mapSpecial, s32 kind);
Vec3 GetBaseFlowVelocity(Unk02057214B *mapSpecial);
s32 GetBaseFlowMode(Unk02058450E *mapSpecial);
s32 MoveAndStopAtHit(MapColl *probe, Vec3 *pos, Vec3 *target, Vec3 *result);
s32 MoveWithoutCollision(MapColl *probe, Vec3 *pos, Vec3 *target, Vec3 *result);
s32 FindSidestepDirection(MapColl *probe, Vec3 *pos, Vec3 *move, Vec3 *direction);
BOOL IsAreaFreeAtCellOffset(MapColl *probe, Vec3 *pos, s32 cellsX, s32 cellsZ);
s32 IsMapCellOverridden(Vec3 *pos);
s32 GetMapTerrainAt(Vec3 *pos);
s32 GetMapNonFlowCollisionBitsAt(Vec3 *pos, s32 mask);
s32 GetMapNonFlowCollisionAt(Vec3 *pos);
s32 GetMapCollisionAt(Vec3 *pos);
u16 *FindBaseMapCell(Vec3 *pos);
