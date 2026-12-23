#pragma once

#include "types.h"
#include "Collision/wall_moves_and_map_bg.h"
#include "Player/player_states_and_movement.h"
#include "Collision/wall_sweep.h"
#include "Player/player.h"
#include "Save/game_data.h"
#include "Character/character_talk.h"
#include "Map/map.h"
#include "Collision/shape_refresh_and_pushing.h"
#include "Map/map_size_get.h"
#include "Collision/map_collision.h"
#include "Collision/probe_terrain.h"
#include "Collision/probe_collision.h"
#include "Collision/probe_map_and_free_tests.h"
#include "Player/player_input_and_npc_collision.h"

BOOL TryPassTriggersAndMapEntries(Player *character, Vec3 *oldPos, Vec3 *newPos);
BOOL PushPlayerOutOfCharacters(Player *character, Vec3 *newPosition, Vec3 *pushedPosition);
BOOL PopRecentPosition(Player *character, Vec3 *position);
void PushRecentPosition(Player *character, Vec3 *position);
BOOL MoveAndSlideToFreeSide(Player *character, Vec3 pos, Vec3 target, Vec3 *result);
s32 GetCharacterDrawAlpha(Player *character);
void UpdateCharacterAfterMove(Player *character);
