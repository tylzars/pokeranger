#pragma once

#include "types.h"
#include "main/code_02007bc4.h"
#include "main/code_02003260.h"
#include "main/code_02005008.h"
#include "main/code_02004f14.h"
#include "main/code_020054e0.h"
#include "main/code_0200f410.h"
#include "main/code_02053a20.h"
#include "main/code_0206a318.h"
#include "main/code_0206a390.h"
#include "main/code_020346f0.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020567c4.h"
#include "code_020c1b28.h"
#include "main/code_02057214.h"

struct TerrainStepEffects {
    /* 0x00 */ u16 mFirstEffectId;
    /* 0x02 */ u16 mSecondEffectId;
};

s32 IsNotPlayingNumber(Unk02003260A *handle, s32 number);
void SpawnSurfaceEffect(Unk0206a318C *handle, UnkStruct_02007bc4 *character, s32 height, s32 isRiding);
void NopSpawnLandingEffects(Unk02040018E *map, Vec3 *position);
void SpawnStepEffects(Unk02040018E *map, Vec3 *position, s32 heading);
