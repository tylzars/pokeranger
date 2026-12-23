#include "main/code_0203fe78.h"

void Pokemon::ClearCaptureBlockedFlag() {
    mPokemonFlags &= ~POKEMON_FLAG_CAPTURE_BLOCKED;
}
