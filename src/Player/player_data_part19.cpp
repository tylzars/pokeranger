#include "Weather/map_weather_and_scroll_paths.h"
#include "Player/player_pad.h"
#include "Player/player.h"
#include "Memory/new_and_delete.h"
#include "Input/input_mgr_and_random_player_id.h"
#include "Save/save_file_mgr_and_key_masks.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Character/character_mgr.h"
#include "Character/character.h"
#include "Menu/menu_screens.h"
#include "Math/vector_resize.h"
#include "Player/player_data.h"
#include "Save/game_data.h"
#include "Mode/mode_mgr_classes.h"
#include "Math/vector_arithmetic.h"

#pragma thumb on

PlayerData::~PlayerData() {
    FreeBlock(mPlayerFile);
    FreeBlock(mMyCharFile);
    gPlayerData = NULL;
}
