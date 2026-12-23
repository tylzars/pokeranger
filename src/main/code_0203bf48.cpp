#include "main/code_0203bf48.h"
#include "main/code_0203bb40.h"
#include "main/code_0203bb8c.h"
#include "main/code_0203bb90.h"
#include "main/code_0203fd6c.h"

#pragma thumb on

void Pokemon::SetCaptureIdleState() {
    u16 state = 0;
    NopPickIdleState();
    PickRecordEffectState(&state);
    if (state == 0) {
        state = PickCaptureIdleState();
    }
    if (state == 0) {
        state = POKEMON_STATE_MOVE;
    }
    if (mMoveKind == POKEMON_MOVE_KIND_STAY_PUT && state == POKEMON_STATE_MOVE) {
        state = POKEMON_STATE_GROUND_REST;
    }
    SetState(state);
}
