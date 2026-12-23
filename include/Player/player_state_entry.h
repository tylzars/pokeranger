#pragma once

#include "types.h"
#include "Player/player_states_and_movement.h"
#include "Character/character_mgr.h"
#include "Character/character_talk.h"
#include "Character/turning_and_obj_desc_load.h"
#include "Character/character_handle_position.h"
#include "Math/vector_arithmetic.h"
#include "fixed_vector_operations.h"
#include "fixed_arctangent.h"
#include "Map/map_special.h"
#include "Map/spawn_slot_setup_and_spawns.h"
#include "Collision/probe_terrain.h"

void EnterDelayedSlideInState(Player *self, s32 startDelay, s32 endDelay);
void EnterExitWalkState(Player *self, Vec3 *goal, s32 riseHeight, s32 startDelay, s32 hideDelay);
