#pragma once

#include "types.h"
#include "main/code_02092d04.h"
#include "main/code_02058828.h"
#include "main/code_020935ec.h"

extern char *gCharacterObjDescNames[];

void SetYakumonoMovePosition(Yakumono *yakumono, Vec3 *position);
Vec3 *GetYakumonoMovePosition(Yakumono *yakumono);
BOOL IsMapSpawnYakumono(Map *map, s32 spawnId);
MapObjectSpawnView *FindMapObjectSpawn(Map *map, s32 spawnId);
