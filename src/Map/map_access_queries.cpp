#include "Map/map_access_queries.h"
#include "Map/map.h"
#include "Map/gene_list_and_conditions.h"
#include "Save/play_stats.h"
#include "Save/game_data.h"
#include "Math/random.h"
#include "Memory/new_and_delete.h"
#include "File/compressible_file.h"
#include "File/data_file_entries.h"
#include "File/data_file_load.h"
#include "Menu/menu_screens.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "file_open_read_and_seek.h"
#include "Character/character_mgr.h"
#include "types.h"
#include "Character/character.h"
#include "Character/spawns_from_character.h"
#include "Map/spawn_slot.h"
#include "Player/player_motions.h"
#include "Map/map_special.h"

Vec3 GetMapOrigin(Map **map) {
    return (*map)->mOrigin;
}

Vec3 GetMapSize(Map **map) {
    return (*map)->mSize;
}

// World position to screen pixels; height moves a point up the screen.
ScreenPoint GetMapScreenPosition(Map **map, Vec3 *position) {
    Map *view = *map;
    ScreenPoint screen;
    s32 flatZ = (position->z - view->mLookAtInMap.z - view->mOrigin.z) >> 9;
    s32 relativeY = (position->y - view->mLookAtInMap.y - view->mOrigin.y) >> 9;
    s32 relativeX = (position->x - view->mLookAtInMap.x - view->mOrigin.x) >> 9;
    flatZ = flatZ - relativeY;
    screen.mX = relativeX + 128;
    screen.mY = flatZ + 96;
    return screen;
}

s32 GetTerrainSpeedScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainSpeedScale(terrain);
}

s32 GetTerrainAccelScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainAccelScale(terrain);
}

s32 GetTerrainDecelScale(Map **map, s32 terrain) {
    return (*map)->GetMapTerrainDecelScale(terrain);
}

u32 GetMapTintColor0(Map **map) {
    if (*map != NULL) {
        return GetMapDarkTintColor(*map);
    }
    return 0x7fff;
}

u32 GetMapTintColor3(Map **map) {
    if (*map != NULL) {
        return GetMapExtraTintColor(*map);
    }
    return 0x7fff;
}

Vec3 GetMapRecordOrCenter(Map **map, s32 unused) {
    return ComputeMapRecordOrCenter(*map);
}

s32 GetTerrainStepFgm(Map **map, u32 mask) {
    return GetMapTerrainStepFgm(*map, mask);
}
