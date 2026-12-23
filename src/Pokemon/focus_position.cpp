#include "Pokemon/focus_position.h"
#include "Player/player_position.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map_origin_get.h"

Vec3 GetFocusPosition(Pokemon *object) {
    Vec3 position;
    if (object->mKind == POKEMON_KIND_FIELD) {
        position = *GetPlayerPosition();
    } else {
        position = GetMapOrigin(&object->mAccessMap);
        position.x = position.x + 0x10000;
        position.z = position.z + 0xc000;
    }
    return position;
}
