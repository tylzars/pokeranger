#include "Pokemon/landing_fgm.h"
#include "Pokemon/pokemon.h"
#include "Player/player_states_and_movement.h"
#include "Collision/probe_terrain.h"
#include "Sound/sound_mgr.h"

#pragma thumb on

void Pokemon::PlayLandingFgm() {
    u32 terrain = GetProbeTerrainAt(*this, GetPosition());
    switch (terrain) {
        case 2:
        case 0x80:
        case 0x100:
        case 0x200000:
            mFgmHandle[0].Play(SE_POKE_BUSH);
            break;
        case 4:
        case 8:
        case 0x10:
            mFgmHandle[0].Play(SE_POKE_DIVE);
            break;
    }
}
