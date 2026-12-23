#include "Pokemon/hop_hit_start.h"
#include "Pokemon/sized_effect_fb.h"
#include "Pokemon/state_set.h"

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
