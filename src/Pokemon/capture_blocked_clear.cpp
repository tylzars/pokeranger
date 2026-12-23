#include "Pokemon/capture_blocked_clear.h"

void Pokemon::ClearCaptureBlockedFlag() {
    mPokemonFlags &= ~POKEMON_FLAG_CAPTURE_BLOCKED;
}
