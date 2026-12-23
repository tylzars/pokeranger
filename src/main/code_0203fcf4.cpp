#include "main/code_0203fcf4.h"

s32 Pokemon::GetRestState() {
    switch (mMoveKind) {
        case 15:
        case 17:
        case POKEMON_MOVE_KIND_WEAVE_FLY:
        case 19:
        case POKEMON_MOVE_KIND_HOVER:
        case POKEMON_MOVE_KIND_ZIGZAG_FLY:
        case POKEMON_MOVE_KIND_GLIDE_RANDOM_HEIGHT:
        case POKEMON_MOVE_KIND_RANDOM_BOB:
            return POKEMON_STATE_AIR_REST;
        case POKEMON_MOVE_KIND_STEADY_HEIGHT:
        case POKEMON_MOVE_KIND_RISE_AND_FALL:
        case POKEMON_MOVE_KIND_GLIDE:
        case POKEMON_MOVE_KIND_SLOPE:
            if (GetPosition()->y > 0) {
                return POKEMON_STATE_AIR_REST;
            }
            break;
    }
    return POKEMON_STATE_GROUND_REST;
}
