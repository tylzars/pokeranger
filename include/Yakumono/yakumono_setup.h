#pragma once

#include "types.h"
#include "Yakumono/yakumono.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"

extern char *gCharacterObjDescNames[];

void SetYakumonoMovePosition(Yakumono *yakumono, Vec3 *position);
Vec3 *GetYakumonoMovePosition(Yakumono *yakumono);
BOOL IsMapSpawnYakumono(Map *map, s32 spawnId);
MapObjectSpawnView *FindMapObjectSpawn(Map *map, s32 spawnId);
