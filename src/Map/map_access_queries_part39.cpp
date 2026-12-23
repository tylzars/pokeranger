#include "Map/terrain_params_and_gene_lists.h"
#include "Save/play_stats.h"
#include "Save/game_data.h"
#include "Math/random.h"
#include "Memory/new_and_delete.h"
#include "File/compressible_file.h"
#include "File/data_file_entry_get.h"
#include "File/data_file_relocate.h"
#include "File/data_file_entry_find.h"
#include "File/data_file_load.h"
#include "Menu/menu_screens.h"
#include "dma_and_halfword_copy_and_fill.h"
#include "file_open_read_and_seek.h"
#include "Character/character_mgr.h"
#include "types.h"
#include "Character/character.h"
#include "Character/spawns_from_character.h"
#include "Map/map.h"
#include "Map/spawn_slot.h"
#include "Player/player_states_and_movement.h"
#include "Map/map_special.h"

#pragma thumb on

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
