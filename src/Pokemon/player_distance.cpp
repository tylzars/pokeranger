#include "Pokemon/player_distance.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Player/player_position.h"

#pragma thumb on

s32 Pokemon::GetPlayerDistance() {
    Vec3 *position = GetPosition();
    Vec3 *player = GetPlayerPosition();
    Vec3 *positionAgain = GetPosition();
    Vec3 *playerAgain = GetPlayerPosition();
    return ComputeLength2D(position->x - player->x, positionAgain->z - playerAgain->z);
}
