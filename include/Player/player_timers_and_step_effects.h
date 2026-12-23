#pragma once

#include "types.h"
#include "Player/player_states_and_movement.h"
#include "Character/character_mgr.h"
#include "Character/slow_condition_effect.h"
#include "Character/condition4_effect.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Player/player.h"
#include "Camera/map_camera.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_spawn.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "Map/map_screen_position.h"
#include "fixed_arctangent.h"
#include "Collision/map_collision.h"

struct TerrainStepEffects {
    /* 0x00 */ u16 mFirstEffectId;
    /* 0x02 */ u16 mSecondEffectId;
};

void SpawnSurfaceEffect(EffectHandle *handle, Player *character, s32 height, BOOL isRiding);
void NopSpawnLandingEffects(Map *map, Vec3 *position);
void SpawnStepEffects(Map *map, Vec3 *position, s32 heading);
