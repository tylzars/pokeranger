#pragma once

#include "types.h"
#include "Math/map_random_below.h"
#include "Weather/smoke_starts.h"
#include "Weather/map_weather_and_scroll_paths.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Character/character_mgr.h"
#include "Effect/emitter_alloc.h"
#include "Effect/effect_spawn.h"
#include "Weather/pulse_kiri_switch.h"
#include "Effect/jagged_beam_create_and_stops.h"
#include "Pokemon/view_points.h"
#include "Collision/cell_terrain.h"
#include "Pokemon/growth_position_vanish_and_hop.h"
#include "Pokemon/home_distance.h"
#include "Pokemon/pokemon_turn.h"
#include "Pokemon/move_distance_range.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Capture/line_end_map_positions.h"
#include "Graphics/color_fade_class.h"
#include "Effect/effect_scale_alpha_and_flags.h"
#include "Math/map_random.h"

// mSightedLineEnd and mPreferredLineEnd
#define LINE_END_TAIL 1
#define LINE_END_HEAD 2
class MapSpecial;

struct MapArrows;
class Character;
class MapBg;
struct BgAnimCommand;
struct YakumonoMessage;
struct CharacterMgr;

extern CharacterMgr *gCharacterMgr;

struct MapSpawnMgr;

struct PokemonSpawnParams {
    /* 00 */ s32 mSpecies;
    /* 04 */ s32 mKind;
    /* 08 */ s32 mPokemonFlags;
    /* 0c */ Vec3 mPosition;
    /* 18 */ s32 mHeading;
    /* 1c */ s32 mUnk_1c;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s16 mSpawnMapId;
    /* 26 */ s16 mSpawnId;
    /* 28 */ s16 mPartyIndex;
    /* 2a */ u8 mUnk_2a;
    /* 2c */ Pokemon *mSourcePokemon;
};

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
