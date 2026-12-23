#include "Character/spawns_from_character.h"
#include "fixed_arctangent.h"
#include "Pokemon/hit_rate.h"
#include "Sprite/billboard.h"
#include "Yakumono/yakumono.h"
#include "Pokemon/pokemon_speeds_and_rest_times.h"
#include "Pokemon/move_target_and_line_search.h"
#include "Pokemon/pokemon_record_values.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/pokemon_data_table.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Map/map.h"
#include "Map/spawn_slot.h"
#include "Player/player_states_and_movement.h"
#include "Pokemon/carry_and_condition_starts.h"
#include "Map/map_screen_position.h"
#include "Map/map_origin_get.h"
#include "Mode/mode_mgr_classes.h"
#include "types.h"
#include "Graphics/screen_point.h"
#include "Character/character_mgr.h"
#include "Capture/line_end_map_positions.h"
#include "Math/wrap_radians.h"
#include "Math/sin_cos.h"

static inline s32 GetFocusHeading(Pokemon *pokemon);

Pokemon *SpawnPokemonFromCharacter(Pokemon *character, s32 species, Vec3 *position, s32 heading) {
    PokemonSpawnParams params;
    params.mSpecies = species;
    params.mKind = character->mKind;
    params.mPokemonFlags = 0;
    params.mPosition.mVec.x = position->x;
    params.mPosition.mVec.y = position->y;
    params.mPosition.mVec.z = position->z;
    params.mHeading = heading;
    params.mSpawnMapId = 0;
    params.mSpawnId = -1;
    params.mPartyIndex = 1;
    params.mUnk_2a = 0;
    params.mSourcePokemon = character;
    return new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, character->mAccessMap);
}

Yakumono *SpawnYakumonoFromCharacter(Pokemon *character, s32 yakumonoId, Vec3 *position) {
    MapObjectSpawnParams params;
    params.mObjectId = yakumonoId;
    params.mPosition.x = position->x;
    params.mPosition.y = position->y;
    params.mPosition.z = position->z;
    params.mSpawnMapId = character->GetSpawnMapId();
    params.mSpawnId = character->GetSpawnId();
    Yakumono *yakumono = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&params, character->mAccessMap);
    SetSpawnSlotCharacter(character->mAccessMap->mSpawnMgr, yakumono, character->mSpawnId);
    yakumono->mSpawnCharacterId = character->mSpawnCharacterId;
    return yakumono;
}

// Effect flags that depend on mKind
u16 GetCharacterEffectFlags(Pokemon *pokemon) {
    int skipBaseFlags = 1;
    int kind = pokemon->mKind;
    if (kind != POKEMON_KIND_FOLLOWER && kind != POKEMON_KIND_ASSIST) {
        skipBaseFlags = 0;
    }
    u16 flags = skipBaseFlags ? 0 : (HIT_AREA_TARGET_CAPTURE_LINE | HIT_AREA_TARGET_PLAYER);
    if (kind == POKEMON_KIND_ASSIST) {
        flags = flags | HIT_AREA_TARGET_OTHER_POKEMON;
    }
    return flags;
}

void SpawnCharacterEffect(EffectHandle *handle, Pokemon *character, u32 effectId, Vec3 *position, Vec3 *direction,
                          Vec3 *offset, u16 duration) {
    u16 flags = GetCharacterEffectFlags(character);
    if (effectId == 0x123) {
        flags = flags | HIT_AREA_TARGET_OWNER | HIT_AREA_TARGET_OTHER_POKEMON;
    }
    if (effectId - 0x19c <= 1) {
        flags = HIT_AREA_TARGET_OTHER_POKEMON;
    }
    EffectEmitter *emitter = SpawnEffect(&character->mAccessMap->mEffectMgr, effectId, character, position, direction,
                                         offset, duration, flags, character->mEffectStrength, EFFECT_END_ANIM_LOOPS);
    SetEffectHandle(handle, emitter);
    SetEffectViewCull(handle, FALSE);
}

void SpawnKindFlagEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                         u16 duration) {
    SpawnCharacterEffect(handle, owner, effectId, position, direction, 0, duration);
}

void SpawnKindFlagOffsetEffect(EffectHandle *handle, Pokemon *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                               Vec3 *offset, u16 duration) {
    SpawnCharacterEffect(handle, owner, effectId, position, direction, offset, duration);
}

void SpawnPlainEffect(EffectHandle *handle, Character *owner, u32 effectId, Vec3 *position, Vec3 *direction,
                      Vec3 *offset, u16 duration) {
    SetEffectHandle(handle, SpawnEffect(&owner->mAccessMap->mEffectMgr, effectId, owner, position, direction, offset,
                                        duration, 0, 0, EFFECT_END_ANIM_LOOPS));
}
