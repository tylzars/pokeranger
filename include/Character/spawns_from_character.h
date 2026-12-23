#pragma once

#include "types.h"
#include "Character/character.h"
#include "Effect/effect_handle.h"
#include "Effect/effect_emitter.h"
#include "Pokemon/pokemon_spawn_params.h"
#include "Math/map_random.h"
#include "Weather/smoke_starts.h"
#include "Weather/map_weather_and_scroll_paths.h"
#include "Pokemon/pokemon.h"
#include "Character/character_mgr.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Collision/cell_terrain.h"
#include "Pokemon/pokemon_position_and_distance.h"
#include "Pokemon/pokemon_facing_and_animation.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Capture/line_end_map_positions.h"
#include "Graphics/color_fade_class.h"
#include "Map/map_bg.h"

class Character;

void SpawnPlainEffect(EffectHandle *handle, Character *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                      Vec3 *offset, u16 duration);

// mSightedLineEnd and mPreferredLineEnd
#define LINE_END_TAIL 1
#define LINE_END_HEAD 2
class MapSpecial;

struct MapArrows;
class MapBg;
struct BgAnimCommand;
struct YakumonoMessage;
struct CharacterMgr;

extern CharacterMgr *gCharacterMgr;

struct MapSpawnMgr;

struct MapObjectSpawnParams {
    /* 00 */ s32 mObjectId;
    /* 04 */ Vec3 mPosition;
    /* 10 */ s16 mSpawnMapId;
    /* 12 */ s16 mSpawnId;
};

u16 GetCharacterEffectFlags(Pokemon *pokemon);
void SpawnCharacterEffect(EffectHandle *handle, Pokemon *character, u32 effectId, Vec3 *position, Vec3 *direction,
                          Vec3 *offset, u16 duration);
struct Yakumono;
Yakumono *SpawnYakumonoFromCharacter(Pokemon *character, s32 yakumonoId, Vec3 *position);
Pokemon *SpawnPokemonFromCharacter(Pokemon *character, s32 species, Vec3 *position, s32 heading);
BOOL IsOutOfPlayDeoxysCaptured(Pokemon *pokemon);
void RequestStopFollowing(Pokemon *pokemon);
BOOL IsNotInHiddenWait(Pokemon *pokemon);
BOOL ShouldLeaveMap(Pokemon *pokemon);
BOOL IsFlyingOrGrounded(Pokemon *pokemon);
BOOL IsFullyInView(Pokemon *character);
BOOL IsHeadingOutOfView(Pokemon *character);
BOOL FindLineEndInSight(Pokemon *character, Vec3 *outPosition, s32 *outHeading, s32 *outDistance);
Vec3 GetPointPastFocus(Pokemon *pokemon);

Vec3 GetViewSidePoint(Pokemon *character, BOOL farSide);
Vec3 PickWanderPoint(Pokemon *character);
BOOL HasRisenOutOfView(Pokemon *character);
BOOL IsNearViewSide(Pokemon *character);
void PickMoveTarget(Pokemon *pokemon);

void SpawnKindFlagOffsetEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                               Vec3 *offset, u16 duration);
void SpawnKindFlagEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                         u16 duration);
