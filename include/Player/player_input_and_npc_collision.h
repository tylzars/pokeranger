#pragma once

#include "types.h"
#include "Player/player_states_and_movement.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "Character/turning_and_obj_desc_load.h"
#define MEMBER_RECALL_DELAY_FRAMES 120
#include "Collision/probe_map_and_free_tests.h"
#include "Player/player_pad.h"

void UpdateNpcWallPass(Player *npc);
