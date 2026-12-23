#include "Player/player_position.h"
#include "Save/game_data.h"
#include "Player/player_data.h"
#include "Save/save_file_mgr_and_key_masks.h"

Vec3 *GetPlayerPosition() {
    return &gGameData->mParties[0].mPosition;
}
