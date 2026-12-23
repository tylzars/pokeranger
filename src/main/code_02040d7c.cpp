#include "main/code_02040d7c.h"
#include "main/code_02044934.h"
#include "main/code_02040018.h"
#include "main/code_0205683c.h"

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
