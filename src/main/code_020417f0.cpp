#include "main/code_020417f0.h"
#include "main/code_0202cb30.h"
#include "main/code_02007bc4.h"
#include "main/code_02058084.h"
#include "main/code_020b7ce0.h"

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
