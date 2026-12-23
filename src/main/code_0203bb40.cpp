#include "main/code_0203bb40.h"
#include "main/code_0206efd8.h"
#include "main/code_02040018.h"

#pragma thumb on

void Pokemon::PickRecordEffectState(u16 *state) {
    switch (GetNoInKind()) {
        case SPECIES_NO_REGIROCK:
        case SPECIES_NO_REGICE:
        case SPECIES_NO_REGISTEEL:
        case SPECIES_NO_KYOGRE:
            if (IsEffectAlive(&mRecordEffect) == FALSE) {
                if (IsFullyInView(this) != FALSE) {
                    *state = POKEMON_STATE_KEPT_RECORD_EFFECT;
                }
            }
            break;
    }
}
