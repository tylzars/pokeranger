#include "main/code_0203fe78.h"

void Pokemon::ClearCaptureBlockedFlag() {
    mPokemonFlags &= ~0x10;
}
