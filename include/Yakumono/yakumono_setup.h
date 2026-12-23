#pragma once

#include "types.h"
#include "Yakumono/yakumono_state_update.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Yakumono/yakumono_spawns_and_extras.h"

extern char *gCharacterObjDescNames[];

void SetYakumonoMovePosition(Yakumono *yakumono, Vec3 *position);
Vec3 *GetYakumonoMovePosition(Yakumono *yakumono);
BOOL IsMapSpawnYakumono(Map *map, s32 spawnId);
MapObjectSpawnView *FindMapObjectSpawn(Map *map, s32 spawnId);
