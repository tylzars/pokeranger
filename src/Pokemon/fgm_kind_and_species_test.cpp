#include "Pokemon/fgm_kind_and_species_test.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/hit_rate.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

void Pokemon::PlayFgmByKind() {
    switch (mRecord->mCaptureParams->mFgmKind) {
        case FLYING_SOUND_NORMAL:
            mFgmHandle[0].Play(SE_FLYINGBALL);
            break;
        case FLYING_SOUND_HEAVY:
            mFgmHandle[0].Play(SE_FLYINGBALL_HEAVY);
            break;
        case FLYING_SOUND_LIGHT:
            mFgmHandle[0].Play(SE_FLYINGBALL_LIGHT);
            break;
    }
}

BOOL Pokemon::IsDeoxysOtherThanN() {
    switch (GetCharacterId()) {
        case SPECIES_DEOXYS_A_TO_N:
        case SPECIES_DEOXYS_A_OUT_OF_PLAY:
        case SPECIES_DEOXYS_D_TO_N:
        case SPECIES_DEOXYS_D_OUT_OF_PLAY:
        case SPECIES_DEOXYS_S_TO_N:
        case SPECIES_DEOXYS_S_OUT_OF_PLAY:
            return TRUE;
    }
    return FALSE;
}
