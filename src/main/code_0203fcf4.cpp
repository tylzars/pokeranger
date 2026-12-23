#include "main/code_0203fcf4.h"

s32 Pokemon::GetRestState() {
    switch (mMoveKind) {
        case 15:
        case 17:
        case 18:
        case 19:
        case 20:
        case 23:
        case 24:
        case 37:
            return POKEMON_STATE_AIR_REST;
        case 2:
        case 16:
        case 21:
        case 22:
            if (GetPosition()->y > 0) {
                return POKEMON_STATE_AIR_REST;
            }
            break;
    }
    return POKEMON_STATE_GROUND_REST;
}
