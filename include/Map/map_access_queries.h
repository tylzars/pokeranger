#pragma once

#include "types.h"
#include "Character/spawns_from_character.h"

ScreenPoint GetMapScreenPosition(Map **map, Vec3 *position);

Vec3 GetMapSize(Map **map);

Vec3 GetMapOrigin(Map **map);

s32 GetTerrainStepFgm(Map **map, u32 mask);
Vec3 GetMapRecordOrCenter(Map **map, s32 unused);
u32 GetMapTintColor3(Map **map);
u32 GetMapTintColor0(Map **map);
s32 GetTerrainDecelScale(Map **map, s32 terrain);
s32 GetTerrainAccelScale(Map **map, s32 terrain);
s32 GetTerrainSpeedScale(Map **map, s32 terrain);
