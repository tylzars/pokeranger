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
#include "Effect/effect_emitter.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "Map/map_screen_position.h"
#include "fixed_arctangent.h"
#include "Collision/map_collision.h"
#include "Collision/hit_area_find.h"
#include "Collision/coll_common.h"
#include "Collision/hit_area.h"
#include "Collision/wall_moves_and_map_bg.h"
#include "Collision/wall_sweep.h"
#include "Save/game_data.h"
#include "Character/character_talk.h"
#include "Map/map.h"
#include "Map/map_size_get.h"
#include "Player/player_input_and_npc_collision.h"
#include "Player/player_state_entry.h"

struct TerrainStepEffects {
    /* 0x00 */ u16 mFirstEffectId;
    /* 0x02 */ u16 mSecondEffectId;
};

void SpawnSurfaceEffect(EffectHandle *handle, Player *character, s32 height, BOOL isRiding);
void NopSpawnLandingEffects(Map *map, Vec3 *position);
void SpawnStepEffects(Map *map, Vec3 *position, s32 heading);

struct MapChangeOption {
    /* 00 */ u8 pad_00[0xa];
    /* 0a */ u16 mMapId;
    /* 0c */ const char *mRecordName;
};

struct MapChangeSpawnView {
    /* 00 */ u8 pad_00[0x10];
    /* 10 */ MapChangeOption *mOption;
};

BOOL TryPassTriggersAndMapEntries(Player *character, Vec3 *oldPos, Vec3 *newPos);
BOOL PushPlayerOutOfCharacters(Player *character, Vec3 *newPosition, Vec3 *pushedPosition);
BOOL PopRecentPosition(Player *character, Vec3 *position);
void PushRecentPosition(Player *character, Vec3 *position);
BOOL MoveAndSlideToFreeSide(Player *character, Vec3 pos, Vec3 target, Vec3 *result);
s32 GetCharacterDrawAlpha(Player *character);
void UpdateCharacterAfterMove(Player *character);

s32 GetPlayerVecLength(Vec3 *vector);
void SetPlayerVecDifference(Vec3 *dest, Vec3 *from, Vec3 *amount);
void SetScaledPlayerVec(Vec3 *dest, Vec3 *source, s32 scale);
void CopyPlayerMoveVec(Vec3 *dest, Vec3 *source);
s32 GetPlayerVecDotProduct(Vec3 *left, Vec3 *right);
void CopyPlayerVelocity(Vec3 *dest, Vec3 *source);
