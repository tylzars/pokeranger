#include "main/code_02043054.h"
#include "main/code_02042474.h"
#include "main/code_0203fd6c.h"

#pragma thumb on

void Pokemon::StartHopHitState(s32 hitValue) {
    SpawnSizedEffectfb();
    if (hitValue > 10) {
        SetState(POKEMON_STATE_HOP_THEN_RUN);
    } else {
        SetState(POKEMON_STATE_HOP_BACK);
    }
}

#pragma thumb off
