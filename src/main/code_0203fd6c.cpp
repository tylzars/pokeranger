#include "main/code_0203fd6c.h"

// For kind 2, also sets whether hits and line hits are ignored in the new state.
void Pokemon::SetState(s32 state) {
    mState = state;
    mStep = 0;
    if (mKind == POKEMON_KIND_CAPTURE) {
        switch (state) {
            case POKEMON_STATE_DROP_SHAKE:
            case POKEMON_STATE_NEW_SPECIES:
            case POKEMON_STATE_RANDOM_EFFECT:
            case POKEMON_STATE_START_EFFECT_SERIES:
            case POKEMON_STATE_SPAWN_FLANKS:
            case POKEMON_STATE_AIMED_EFFECT:
                mIgnoresHits = 1;
                break;
            default:
                mIgnoresHits = 0;
                break;
        }
        switch (state) {
            case POKEMON_STATE_HOP_THEN_RUN:
            case POKEMON_STATE_HOP_BACK:
            case 59:
            case POKEMON_STATE_KNOCKBACK:
                mLineHitIgnored = 1;
                break;
            default:
                mLineHitIgnored = 0;
                break;
        }
    }
}
