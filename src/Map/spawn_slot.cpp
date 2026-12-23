#include "Map/spawn_slot.h"
#include "Map/spawn_slot_setup_and_spawns.h"
#include "Character/character_mgr.h"
#include "Character/character_handle_set.h"
#include "Mission/mission_condition.h"
#include "Mission/mission_variables.h"
#include "Pokemon/move_target_view_and_spawn.h"
#include "Map/map_base_and_mgr_parts.h"
#include "Camera/map_camera.h"
#include "Camera/map_camera_class.h"
#include "Map/map_spawn_mgr_and_fgm_handles.h"
#include "Sprite/billboard_pool_alloc.h"
#include "Weather/kaze_switch.h"
#include "Math/vector_length_xz.h"
#include "Math/vector_arithmetic.h"
#include "Memory/new_and_delete.h"
#include "Memory/new_and_block_alloc.h"
#include "Runtime/array_cleanup.h"
#include "Runtime/array_construct.h"
#include "Runtime/array_new.h"
#include "fixed_vector_operations.h"
#include "fixed_divide_and_square_root.h"
#include "fixed_arctangent.h"
#include "Map/map.h"
#include "Map/dragon_fire_entries_106.h"
#include "Mission/mission_load_and_play_stats.h"
#include "Character/script_control_create.h"
#include "Character/character_talk.h"
#include "Character/character_script_set.h"
#include "Pokemon/pokemon.h"
#include "Pokemon/states_fly_away_and_circle.h"
#include "Weather/pulse_kiri_switch.h"
#include "Save/game_data.h"
#include "Yakumono/yakumono_reactions.h"
#include "Yakumono/yakumono_state_update.h"
#include "Yakumono/map_object_records.h"
#include "Math/vector_resize.h"
#include "Math/random_below.h"
#include "Menu/menu_screens.h"
#include "Player/player_states_and_movement.h"
#include "Player/player.h"
#include "Map/map_point_spawns.h"
#include "Pokemon/pokemon_data.h"
#include "Pokemon/pokemon_capture_and_state_sets.h"
#include "Map/terrain_params_and_gene_lists.h"
#include "Runtime/memory_clear.h"
#include "Map/scroll_path.h"
#include "Weather/map_weather_layers.h"
#include "Effect/effect_spawn.h"
#include "Effect/emitter_alloc.h"
#include "Math/random.h"
#include "Message/text_printer.h"
#include "Item/item.h"
#include "Map/object_spawn_slot.h"

static const s32 gDirectionAngles[8] = {0,    -RADIANS_EIGHTH_TURN, -RADIANS_QUARTER_TURN, -9651, RADIANS_HALF_TURN,
                                        9651, RADIANS_QUARTER_TURN, RADIANS_EIGHTH_TURN};

static inline Vec3 GetSpawnPosition(Map *map, s32 x, s32 z) {
    Vec3 position = map->mOrigin;
    position.x += x << 9;
    position.z += z << 9;
    return position;
}

s32 GetDirectionAngle(s32 direction) {
    if (direction < 0 || direction > 7) {
        direction = 4;
    }
    return gDirectionAngles[direction];
}

s32 GetAngleFromDegrees(s32 degrees) {
    s32 angle = degrees * RADIANS_HALF_TURN / 180;
    if (angle > RADIANS_HALF_TURN) {
        angle -= RADIANS_FULL_TURN;
    } else if (angle < -RADIANS_HALF_TURN) {
        angle += RADIANS_FULL_TURN;
    }
    return angle;
}

// Disables the slot when the map rejects its position.
BOOL CheckSpawnSlotPosition(MapSpawnSlot *slot, Map *map, s32 x, s32 z) {
    Vec3 position = GetSpawnPosition(map, x, z);
    if (map->ContainsPoint(&position) == FALSE) {
        slot->mEnabled = 0;
        return FALSE;
    }
    return TRUE;
}

MapSpawnSlot::MapSpawnSlot() {
    mPlayerSpawn = NULL;
    mCharacterSpawn = NULL;
    mEnabled = 0;
    mRespawnTimer = 0;
    mSpawnId = -1;
    mUnk_14 = 0;
    mCharacter.mCharacter = NULL;
    mSpawnCharacterId = 0;
    mScriptId = 0;
}

void InitEmptySpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, s32 slotId) {
    slot->mPlayerSpawn = NULL;
    slot->mCharacterSpawn = NULL;
    slot->mNeedsRepick = 0;
    slot->mEnabled = 0;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mCharacter = NULL;
    slot->mSpawnCharacterId = 0;
    slot->mScriptId = 0;
}

// Fills a map object's slot and, if position and progress allow, spawns it or picks its gene list Pokemon.
MapSpawnSlot *InitObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map,
                                  s32 slotId) {
    MapObjectSpawnOption *option;
    Character *character;
    s32 scriptId;
    u16 progress;
    slot->mPlayerSpawn = NULL;
    slot->mCharacterSpawn = NULL;
    slot->mNeedsRepick = 0;
    slot->mEnabled = 1;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mCharacter = NULL;
    if (spawn == NULL) {
        return slot;
    }
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == FALSE) {
        return slot;
    }
    progress = manager->mMissionProgress;
    // A start that is not before the end means the range of progress wraps around.
    if (spawn->mProgressBounds == (SPAWN_HAS_START | SPAWN_HAS_END) && spawn->mStartProgress >= spawn->mEndProgress) {
        if (spawn->mStartProgress > progress && spawn->mEndProgress <= progress) {
            return slot;
        }
    } else {
        if ((spawn->mProgressBounds & SPAWN_HAS_START) != 0 && spawn->mStartProgress > progress) {
            return slot;
        }
        if ((spawn->mProgressBounds & SPAWN_HAS_END) != 0 && spawn->mEndProgress <= progress) {
            return slot;
        }
    }
    if (spawn->mKind == SPAWN_KIND_YAKUMONO) {
        SpawnYakumono(slot, spawn->mId, spawn->mX, spawn->mZ, map, slotId, manager);
    } else if (spawn->mKind == SPAWN_KIND_POKEMON) {
        option = spawn->mOption;
        if (option != NULL) {
            Pokemon *pokemon = NULL;
            if (option->mStartMode != 0) {
                pokemon = SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, map, slotId, option->mStartMode,
                                       option->mDirection);
            } else if (option->mStartsInHiddenWait != 0) {
                pokemon = SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, map, slotId, 2, option->mDirection);
            } else if (option->mRaisedMode != 0) {
                pokemon = SpawnRaisedPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, map, slotId, option->mRaisedMode,
                                             option->mHeight);
            } else if (option->mStartsJumpingAhead != 0) {
                pokemon =
                    SpawnJumpAheadPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, map, slotId, option->mDirection);
            }
            if (pokemon != NULL) {
                if (option->mHomeAreaMode == SPAWN_HOME_AREA_KEPT) {
                    pokemon->SetIgnoresHomeArea(0);
                } else if (option->mHomeAreaMode == SPAWN_HOME_AREA_IGNORED) {
                    pokemon->SetIgnoresHomeArea(1);
                }
            }
        } else {
            SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, map, slotId, 0, 0);
        }
    } else if (spawn->mKind == SPAWN_KIND_GENE_LIST) {
        InitGeneListSpawnSlot(slot, manager, spawn, map, slotId);
    } else if (spawn->mKind == SPAWN_KIND_ITEM) {
        SpawnItem(slot, spawn->mId, spawn->mX, spawn->mZ, map, slotId);
    }
    character = slot->mCharacter.GetCharacter();
    if (character != NULL) {
        if (spawn->mSpawnCharacterId != 0) {
            character->mSpawnCharacterId = spawn->mSpawnCharacterId;
        }
        scriptId = FindYakuScriptId(gMissionData, character);
        if (scriptId > 0) {
            SetCharacterScript(gCharacterMgr, character, scriptId);
        }
        slot->mSpawnCharacterId = spawn->mSpawnCharacterId;
        slot->mScriptId = scriptId;
    }
    return slot;
}

MapSpawnSlot *InitPlayerSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, PlayerSpawn *spawn, Map *map, s32 slotId) {
    Character *character;
    slot->mPlayerSpawn = spawn;
    slot->mCharacterSpawn = NULL;
    slot->mNeedsRepick = 0;
    slot->mEnabled = 1;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mCharacter = NULL;
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == FALSE) {
        return slot;
    }
    character = UpdatePlayerSpawnSlot(slot, map, slotId);
    if (character != NULL) {
        if (spawn->mScriptId != 0) {
            SetCharacterScript(gCharacterMgr, character, spawn->mScriptId);
        }
        slot->mSpawnCharacterId = 0;
        slot->mScriptId = spawn->mScriptId;
    }
    return slot;
}

// Fills a character spawn's slot with a player or, if its conditions hold, what the spawn names.
MapSpawnSlot *InitCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, CharacterSpawn *spawn, Map *map,
                                     s32 slotId) {
    Character *character;
    BOOL allMet;
    BOOL thirdMet;
    BOOL secondMet;
    BOOL firstMet;
    s32 scriptId;
    slot->mPlayerSpawn = NULL;
    slot->mCharacterSpawn = spawn;
    slot->mNeedsRepick = 0;
    slot->mEnabled = 1;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mCharacter = NULL;
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == FALSE) {
        return slot;
    }
    character = NULL;
    if (spawn->mPlayerId != 0) {
        character = UpdatePlayerSpawnSlot(slot, map, slotId);
    } else {
        allMet = FALSE;
        thirdMet = FALSE;
        secondMet = FALSE;
        firstMet = FALSE;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &spawn->mFirstCondition) != FALSE) {
                firstMet = TRUE;
            }
        }
        if (firstMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mSecondCondition) != FALSE) {
                secondMet = TRUE;
            }
        }
        if (secondMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mThirdCondition) != FALSE) {
                thirdMet = TRUE;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mFourthCondition) != FALSE) {
                allMet = TRUE;
            }
        }
        if (allMet != 0) {
            if (spawn->mPokemonId != 0) {
                Pokemon *pokemon =
                    SpawnPokemon(slot, spawn->mPokemonId, spawn->mX, spawn->mZ, spawn->mHeadingDegrees, map, slotId,
                                 (spawn->mFlags & SPAWN_FLAG_STARTS_HIDDEN) != 0 ? 1 : 0, 0);
                character = pokemon;
                if (pokemon != NULL) {
                    if ((spawn->mFlags & 2) != 0) {
                        pokemon->mCharacterFlags |= 0x80000;
                    }
                    if ((spawn->mFlags & SPAWN_FLAG_NOT_REMOVABLE) != 0) {
                        pokemon->mCharacterFlags |= CHARACTER_FLAG_NOT_REMOVABLE;
                    }
                    if ((spawn->mFlags & SPAWN_FLAG_DISABLED) != 0) {
                        pokemon->mDisabled = 1;
                    }
                    if ((spawn->mFlags & SPAWN_FLAG_NOT_SHOWN_ON_MAP) != 0) {
                        pokemon->mCharacterFlags |= CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
                    }
                    if ((spawn->mFlags & SPAWN_FLAG_KEEPS_HOME_AREA) != 0) {
                        pokemon->SetIgnoresHomeArea(0);
                    } else if ((spawn->mFlags & SPAWN_FLAG_IGNORES_HOME_AREA) != 0) {
                        pokemon->SetIgnoresHomeArea(1);
                    }
                }
            } else if (spawn->mYakumonoId != 0) {
                character = SpawnYakumono(slot, spawn->mYakumonoId, spawn->mX, spawn->mZ, map, slotId, manager);
            } else if (spawn->mItemId != 0) {
                character = SpawnItem(slot, spawn->mItemId, spawn->mX, spawn->mZ, map, slotId);
            }
        }
    }
    if (character != NULL) {
        if (spawn->mSpawnCharacterId != 0) {
            character->mSpawnCharacterId = spawn->mSpawnCharacterId;
        }
        scriptId = FindYakuScriptId(gMissionData, character);
        // A mission script comes before the one the spawn names.
        if (scriptId == 0) {
            scriptId = spawn->mScriptId;
        }
        if (scriptId > 0) {
            SetCharacterScript(gCharacterMgr, character, scriptId);
        }
        slot->mSpawnCharacterId = spawn->mSpawnCharacterId;
        slot->mScriptId = scriptId;
    }
    return slot;
}

MapSpawnSlot::~MapSpawnSlot() {
    Character *character;
    if (IsCharacterHandleValid(&mCharacter) != FALSE) {
        character = mCharacter.GetCharacter();
        delete character;
    }
}

Vec3 GetPartyPosition(s32 party) {
    return gGameData->mParties[party].mPosition;
}

// Sets up a slot that draws its Pokemon from a gene list.
void InitGeneListSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId) {
    manager->mGeneConditions.mEntries[spawn->mId].mUsedOnMap = 1;
    slot->mPokemonId = PickGeneListItem(gGeneList, spawn->mId);
}

// Spawns the slot's gene list Pokemon while its gene condition is in effect, repicking if asked.
Character *SpawnGeneListPokemon(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId) {
    MapObjectSpawnOption *option;
    Character *character;
    BOOL ready;
    s32 value;
    if (slot->mPokemonId != 0) {
        value = spawn->mId;
        ready = FALSE;
        if (manager->mGeneConditions.mEntries[value].mInEffect != 0 &&
            manager->mGeneConditions.mEntries[value].mBlocked == 0) {
            ready = TRUE;
        }
        if (ready != 0) {
            if (slot->mNeedsRepick != 0) {
                if (CanPickGeneListItem(&manager->mGeneConditions, value) != FALSE) {
                    slot->mPokemonId = PickGeneListItem(gGeneList, spawn->mId);
                    if (slot->mPokemonId == 0) {
                        return NULL;
                    }
                    slot->mNeedsRepick = 0;
                } else {
                    return NULL;
                }
            }
            option = spawn->mOption;
            if (option != NULL) {
                if (option->mStartMode != 0) {
                    character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId,
                                             option->mStartMode, option->mDirection);
                } else if (option->mStartsInHiddenWait != 0) {
                    character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId, 1, 0);
                } else if (option->mStartsJumpingAhead != 0) {
                    character = SpawnJumpAheadPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, map, slotId,
                                                      option->mDirection);
                } else {
                    character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId, 0, 0);
                }
            } else {
                character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId, 0, 0);
            }
            if (character != NULL) {
                value = FindYakuScriptId(gMissionData, character);
                if (value > 0) {
                    SetCharacterScript(gCharacterMgr, character, value);
                }
                slot->mSpawnCharacterId = 0;
                slot->mScriptId = value;
            }
            return character;
        }
    }
    return NULL;
}

// Creates a yakumono at a spawn position, unless its saved record keeps it away.
Character *SpawnYakumono(MapSpawnSlot *slot, s32 yakumonoId, s32 x, s32 z, Map *map, s32 slotId, MapSpawnMgr *manager) {
    MapObjectSpawnParams params;
    Character *object;
    YakumonoObjectData *record;
    if (yakumonoId != 0) {
        record = FindMapObjectData(gMapObjectRecords, map->mMapId, slotId);
        // A saved record can keep the object away, or switch on the spawn slot it names.
        if (record != NULL) {
            if (record->mYakumonoStatus == YAKUMONO_STATUS_REMOVED) {
                return NULL;
            }
            if (record->mSpawnSlotId != -1) {
                EnableObjectSpawnSlot(manager, record->mSpawnSlotId);
            }
        }
        params.mObjectId = yakumonoId;
        Vec3 position = GetSpawnPosition(map, x, z);
        params.mPosition.x = position.x;
        params.mPosition.y = position.y;
        params.mPosition.z = position.z;
        params.mSpawnMapId = map->mMapId;
        params.mSpawnId = slotId;
        object = new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&params, map);
        SetCharacterHandle(&slot->mCharacter, object);
        return object;
    }
    return NULL;
}

// Mode 1 or 2 starts it hidden and waiting; keeps only bit 0 of the species' capture count.
Pokemon *SpawnPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, s32 degrees, Map *map, s32 slotId, s32 mode,
                      s32 direction) {
    PokemonSpawnParams params;
    Pokemon *character;
    s32 index;
    params.mSpecies = pokemonId;
    params.mKind = POKEMON_KIND_FIELD;
    params.mPokemonFlags = 0;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mPosition.mVec.x = position.x;
    params.mPosition.mVec.y = position.y;
    params.mPosition.mVec.z = position.z;
    params.mHeading = GetAngleFromDegrees(degrees);
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    params.mPartyIndex = 1;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    if (mode == 1) {
        character->SetHiddenWaitState();
    } else if (mode == 2) {
        character->SetHiddenWaitStateWithAngle(GetDirectionAngle(direction));
    }
    index = character->GetNoInKind();
    if (map->mSpeciesNoCaptureCounts != NULL) {
        map->mSpeciesNoCaptureCounts[index] = map->mSpeciesNoCaptureCounts[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

// Raised by height; mode 1 or 2 starts it hidden, to fall or to fall and attack.
Pokemon *SpawnRaisedPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId, s32 mode,
                            s32 height) {
    Vec3 position = GetSpawnPosition(map, x, z);
    PokemonSpawnParams params;
    Pokemon *character;
    s32 index;
    position.y += height << 9;
    params.mSpecies = pokemonId;
    params.mKind = POKEMON_KIND_FIELD;
    params.mPokemonFlags = 0;
    params.mPosition.mVec.x = position.x;
    params.mPosition.mVec.y = position.y;
    params.mPosition.mVec.z = position.z;
    params.mHeading = RADIANS_HALF_TURN;
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    params.mPartyIndex = 1;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    if (mode == 1) {
        character->SetHiddenWaitStateWithFall();
    } else if (mode == 2) {
        character->SetHiddenWaitStateWithFallAttack();
    }
    index = character->GetNoInKind();
    if (map->mSpeciesNoCaptureCounts != NULL) {
        map->mSpeciesNoCaptureCounts[index] = map->mSpeciesNoCaptureCounts[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

// Spawns it already jumping ahead in the direction and keeps bit 0 of the species' capture count.
Pokemon *SpawnJumpAheadPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId, s32 direction) {
    PokemonSpawnParams params;
    Pokemon *character;
    s32 index;
    params.mSpecies = pokemonId;
    params.mKind = POKEMON_KIND_FIELD;
    params.mPokemonFlags = 0;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mPosition.mVec.x = position.x;
    params.mPosition.mVec.y = position.y;
    params.mPosition.mVec.z = position.z;
    params.mHeading = RADIANS_HALF_TURN;
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    params.mPartyIndex = 1;
    params.mSourcePokemon = NULL;
    params.mUnk_2a = 0;
    character = new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    character->StartJumpAheadStateWithAngle(GetDirectionAngle(direction));
    index = character->GetNoInKind();
    if (map->mSpeciesNoCaptureCounts != NULL) {
        map->mSpeciesNoCaptureCounts[index] = map->mSpeciesNoCaptureCounts[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

Item *SpawnItem(MapSpawnSlot *slot, s32 itemId, s32 x, s32 z, Map *map, s32 slotId) {
    MapObjectSpawnParams params;
    Item *item;
    if (IsItemUnobtained(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[gGameData->mLocalPlayerIndex]],
                         itemId) == FALSE) {
        return NULL;
    }
    params.mObjectId = itemId;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    item = new (TakeFreeCharacter(gCharacterMgr)) Item(&params, map, NULL);
    SetCharacterHandle(&slot->mCharacter, item);
    return item;
}

// Spawns a spawn point's extra player character while its conditions hold; returns a new one.
Character *UpdatePlayerSpawnSlot(MapSpawnSlot *slot, Map *map, s32 slotId) {
    BOOL allMet;
    BOOL thirdMet;
    s32 value;
    s32 firstMetOrFlags;
    PlayerMemberRecord params;
    u16 zeroes[6];
    PlayerSpawn *playerSpawn;
    CharacterSpawn *characterSpawn;
    Character *character;
    if (slot->mPlayerSpawn != NULL) {
        allMet = FALSE;
        thirdMet = FALSE;
        value = 0;
        firstMetOrFlags = 0;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mFirstCondition) != FALSE) {
                firstMetOrFlags = 1;
            }
        }
        if (firstMetOrFlags != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mSecondCondition) != FALSE) {
                value = 1;
            }
        }
        if (value != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mThirdCondition) != FALSE) {
                thirdMet = TRUE;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mFourthCondition) != FALSE) {
                allMet = TRUE;
            }
        }
    } else if (slot->mCharacterSpawn != NULL) {
        allMet = FALSE;
        thirdMet = FALSE;
        value = 0;
        firstMetOrFlags = 0;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFirstCondition) != FALSE) {
                firstMetOrFlags = 1;
            }
        }
        if (firstMetOrFlags != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mSecondCondition) != FALSE) {
                value = 1;
            }
        }
        if (value != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mThirdCondition) != FALSE) {
                thirdMet = TRUE;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFourthCondition) != FALSE) {
                allMet = TRUE;
            }
        }
    } else {
        allMet = FALSE;
    }
    if (IsCharacterHandleValid(&slot->mCharacter) == FALSE) {
        if (allMet != 0) {
            firstMetOrFlags = 0;
            if (slot->mCharacterSpawn != NULL) {
                firstMetOrFlags = slot->mCharacterSpawn->mFlags;
            }
            params.mPlayerKind = 2;
            params.mRideKind = PLAYER_RIDE_KIND_NONE;
            __clear(zeroes, 12);
            params.mStatusValues.mValues[0] = zeroes[0];
            params.mStatusValues.mValues[1] = zeroes[1];
            params.mStatusValues.mValues[2] = zeroes[2];
            params.mStatusValues.mValues[3] = zeroes[3];
            params.mStatusValues.mValues[4] = zeroes[4];
            params.mStatusValues.mValues[5] = zeroes[5];
            params.mPlayerIndex = -1;
            params.mIds.mCharacterIndex = -1;
            params.mIds.mSpawnId = slotId;
            // The spot comes from the player entry or the character entry, whichever the slot has.
            if (slot->mPlayerSpawn != NULL) {
                params.mIds.mPlayerIdOrDataIndex = slot->mPlayerSpawn->mPlayerId;
                playerSpawn = slot->mPlayerSpawn;
                Vec3 position = GetSpawnPosition(map, playerSpawn->mX, playerSpawn->mZ);
                params.mPosition.mVec.x = position.x;
                params.mPosition.mVec.y = position.y;
                params.mPosition.mVec.z = position.z;
            } else if (slot->mCharacterSpawn != NULL) {
                params.mIds.mPlayerIdOrDataIndex = slot->mCharacterSpawn->mPlayerId;
                characterSpawn = slot->mCharacterSpawn;
                Vec3 position = GetSpawnPosition(map, characterSpawn->mX, characterSpawn->mZ);
                params.mPosition.mVec.x = position.x;
                params.mPosition.mVec.y = position.y;
                params.mPosition.mVec.z = position.z;
            } else {
                params.mIds.mPlayerIdOrDataIndex = 1;
                params.mPosition.mVec.z = 0;
                params.mPosition.mVec.y = 0;
                params.mPosition.mVec.x = 0;
            }
            value = 0;
            if (slot->mPlayerSpawn != NULL) {
                value = slot->mPlayerSpawn->mHeadingDegrees;
            } else if (slot->mCharacterSpawn != NULL) {
                value = slot->mCharacterSpawn->mHeadingDegrees;
            }
            params.mHeading = GetAngleFromDegrees(value);
            // Spawn flags can put the character on a ride, disable it or make it hover.
            if ((firstMetOrFlags & SPAWN_FLAG_STARTS_RIDING) != 0) {
                params.mRideKind = PLAYER_RIDE_KIND_DODORIO;
            }
            Player *player = new (TakeFreeCharacter(gCharacterMgr)) Player(&params, map);
            character = player;
            if (slot->mCharacterSpawn != NULL && slot->mCharacterSpawn->mSpawnCharacterId != 0) {
                character->mSpawnCharacterId = slot->mCharacterSpawn->mSpawnCharacterId;
            }
            value = FindYakuScriptId(gMissionData, character);
            if (value == 0) {
                if (slot->mPlayerSpawn != NULL) {
                    value = slot->mPlayerSpawn->mScriptId;
                }
                if (slot->mCharacterSpawn != NULL) {
                    value = slot->mCharacterSpawn->mScriptId;
                }
            }
            if (value > 0) {
                SetCharacterScript(gCharacterMgr, character, value);
            }
            if ((firstMetOrFlags & SPAWN_FLAG_DISABLED) != 0) {
                character->mDisabled = 1;
            }
            if ((firstMetOrFlags & SPAWN_FLAG_NOT_SHOWN_ON_MAP) != 0) {
                character->mCharacterFlags |= CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
            }
            if ((firstMetOrFlags & SPAWN_FLAG_STARTS_HOVERING) != 0) {
                player->StartHover(0);
            }
            slot->mSpawnCharacterId = character->mSpawnCharacterId;
            slot->mScriptId = value;
            SetCharacterHandle(&slot->mCharacter, character);
            FindOrAddCharacterHandle(gCharacterMgr, character);
            return character;
        }
    } else if (allMet == 0) {
        // When the conditions stop holding, one that is in no party is removed.
        if (IsCharacterHandleValid(&slot->mCharacter) != FALSE) {
            character = slot->mCharacter.GetCharacter();
            if (character->GetCharacterPartyIndex() == -1) {
                character = slot->mCharacter.GetCharacter();
                delete character;
                SetCharacterHandle(&slot->mCharacter, NULL);
            }
        }
    }
    return NULL;
}

static inline BOOL IsObjectNearPlayer(Map *map, MapObjectSpawn *spawn) {
    if (map != NULL) {
        Vec3 point = map->mOrigin;
        point.x += spawn->mX << 9;
        point.y = 0;
        point.z += spawn->mZ << 9;
        return IsNearAnyPlayerWrapper(&point);
    }
    return FALSE;
}
static inline BOOL IsGeneListSpawnNearPlayer(Map *map, MapObjectSpawn *spawn) {
    if (map != NULL) {
        Vec3 point = map->mOrigin;
        point.x += spawn->mX << 9;
        point.y = 0;
        point.z += spawn->mZ << 9;
        return IsNearAnyPlayerOuterWrapper(&point);
    }
    return FALSE;
}
// Runs an object's spawn slot: spawns when the mission allows, removes it once far away.
void UpdateObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, BOOL force) {
    Character *object;
    Character *character;
    s32 progress;
    s32 value;
    MapObjectSpawnOption *option;
    if (spawn == NULL) {
        return;
    }
    progress = manager->mMissionProgress;
    // A range that wraps round excludes only the middle part.
    if (spawn->mProgressBounds == (SPAWN_HAS_START | SPAWN_HAS_END) && spawn->mStartProgress >= spawn->mEndProgress) {
        if (spawn->mStartProgress > progress && spawn->mEndProgress <= progress) {
            return;
        }
    } else {
        if ((spawn->mProgressBounds & SPAWN_HAS_START) != 0 && spawn->mStartProgress > progress) {
            return;
        }
        if ((spawn->mProgressBounds & SPAWN_HAS_END) != 0 && spawn->mEndProgress <= progress) {
            return;
        }
    }
    // Nothing there: after the respawn delay, spawn by kind, out of sight unless forced.
    if (IsCharacterHandleValid(&slot->mCharacter) == FALSE) {
        if (slot->mRespawnTimer != 0) {
            slot->mRespawnTimer--;
            return;
        }
        value = IsMapPointNearScreen(map, spawn->mX, spawn->mZ);
        if (value != 0 && force == 0) {
            return;
        }
        if (spawn->mKind == SPAWN_KIND_YAKUMONO) {
            SpawnYakumono(slot, spawn->mId, spawn->mX, spawn->mZ, map, slot->mSpawnId, manager);
            slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
        } else if (spawn->mKind == SPAWN_KIND_POKEMON) {
            value = IsObjectNearPlayer(map, spawn);
            if (value != 0 || force != 0) {
                s32 pokemonId = spawn->mId;
                s32 startMode = 0;
                BOOL startsJumpingAhead = FALSE;
                s32 raisedMode = 0;
                s32 height = 0;
                s32 directionIndex = 0;
                option = spawn->mOption;
                if (option != NULL) {
                    if (option->mStartMode != 0) {
                        startMode = option->mStartMode;
                        directionIndex = option->mDirection;
                    } else if (option->mStartsJumpingAhead != 0) {
                        startsJumpingAhead = TRUE;
                        directionIndex = option->mDirection;
                    } else if (option->mRaisedMode != 0) {
                        raisedMode = option->mRaisedMode;
                        height = option->mHeight;
                    }
                }
                // A forced spawn ignores the start mode and the raised mode.
                if (force != 0 && startsJumpingAhead == 0) {
                    SpawnPokemon(slot, pokemonId, spawn->mX, spawn->mZ, 0, map, slot->mSpawnId, 0, 0);
                } else if (raisedMode != 0) {
                    SpawnRaisedPokemon(slot, pokemonId, spawn->mX, spawn->mZ, map, slot->mSpawnId, raisedMode, height);
                } else if (startsJumpingAhead != 0) {
                    character = SpawnJumpAheadPokemon(slot, pokemonId, spawn->mX, spawn->mZ, map, slot->mSpawnId,
                                                      directionIndex);
                    if (force != 0 && character != NULL) {
                        character->EnterOutOfPlayState();
                        character->LeaveOutOfPlayState();
                    }
                } else {
                    SpawnPokemon(slot, pokemonId, spawn->mX, spawn->mZ, 0, map, slot->mSpawnId, startMode,
                                 directionIndex);
                }
                slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
            }
        } else if (spawn->mKind == SPAWN_KIND_GENE_LIST) {
            value = IsGeneListSpawnNearPlayer(map, spawn);
            if (value != 0 || force != 0) {
                SpawnGeneListPokemon(slot, manager, spawn, map, slot->mSpawnId);
                slot->mRespawnTimer = 600;
            }
        } else if (spawn->mKind == 5) {
            SpawnItem(slot, spawn->mId, spawn->mX, spawn->mZ, map, slot->mSpawnId);
        }
        object = slot->mCharacter.GetCharacter();
        if (object == NULL) {
            return;
        }
        if (spawn->mSpawnCharacterId != 0) {
            object->mSpawnCharacterId = spawn->mSpawnCharacterId;
        }
        value = FindYakuScriptId(gMissionData, object);
        if (value > 0) {
            SetCharacterScript(gCharacterMgr, object, value);
        }
        slot->mSpawnCharacterId = object->mSpawnCharacterId;
        slot->mScriptId = value;
    } else {
        // Still there: delete it once off screen and away from the players; some kinds always stay.
        if (spawn->mKind == 0 || spawn->mKind == 5) {
            return;
        }
        Vec3 *position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsVecNearScreen(map, position) != FALSE) {
            return;
        }
        position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsNearAnyPlayer(position) != FALSE) {
            return;
        }
        if (GetCharacterHandleKind(&slot->mCharacter) == 4) {
            return;
        }
        object = slot->mCharacter.GetCharacter();
        delete object;
        SetCharacterHandle(&slot->mCharacter, NULL);
        slot->mRespawnTimer = 0;
    }
}

static inline BOOL IsCharacterPointNearPlayer(Map *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mOrigin;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsNearAnyPlayerWrapper(&point);
    }
    return FALSE;
}
// Updates one spawn point: spawns when its conditions hold and removes what should be gone.
void UpdateCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, BOOL ignoreScreen, u8 force) {
    CharacterSpawn *spawn;
    Pokemon *character;
    Character *object;
    s32 kind;
    BOOL fourthMet;
    BOOL thirdMet;
    BOOL secondMet;
    BOOL firstMet;
    s32 scriptId;
    if (slot->mPlayerSpawn != NULL || (slot->mCharacterSpawn != NULL && slot->mCharacterSpawn->mPlayerId != 0)) {
        UpdatePlayerSpawnSlot(slot, map, slot->mSpawnId);
        return;
    }
    spawn = slot->mCharacterSpawn;
    if (spawn == NULL) {
        return;
    }
    if (spawn->mPokemonId != 0) {
        kind = SPAWN_KIND_POKEMON;
    } else if (spawn->mYakumonoId != 0) {
        kind = SPAWN_KIND_YAKUMONO;
    } else if (spawn->mItemId != 0) {
        kind = SPAWN_KIND_ITEM;
    } else {
        return;
    }
    fourthMet = FALSE;
    thirdMet = FALSE;
    secondMet = FALSE;
    firstMet = FALSE;
    // The four conditions are checked in order; all must hold.
    if (gMissionState != NULL) {
        if (CheckCondition(gMissionState, &spawn->mFirstCondition) != FALSE) {
            firstMet = TRUE;
        }
    }
    if (firstMet != 0) {
        if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mSecondCondition) != FALSE) {
            secondMet = TRUE;
        }
    }
    if (secondMet != 0) {
        if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mThirdCondition) != FALSE) {
            thirdMet = TRUE;
        }
    }
    if (thirdMet != 0) {
        if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFourthCondition) != FALSE) {
            fourthMet = TRUE;
        }
    }
    if (IsCharacterHandleValid(&slot->mCharacter) == FALSE) {
        if (fourthMet == 0) {
            return;
        }
        if (slot->mRespawnTimer != 0) {
            slot->mRespawnTimer--;
            return;
        }
        // Unless told otherwise, nothing appears while its spot is on screen.
        if (ignoreScreen == 0 && force == 0) {
            if (IsMapPointNearScreen(map, slot->mCharacterSpawn->mX, slot->mCharacterSpawn->mZ) != FALSE) {
                return;
            }
        }
        if (kind == SPAWN_KIND_YAKUMONO) {
            spawn = slot->mCharacterSpawn;
            SpawnYakumono(slot, spawn->mYakumonoId, spawn->mX, spawn->mZ, map, slot->mSpawnId, manager);
            slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
        } else if (kind == SPAWN_KIND_POKEMON) {
            // A Pokemon also waits until a player is near, unless forced.
            u16 offsetZ = slot->mCharacterSpawn->mZ;
            u16 offsetX = slot->mCharacterSpawn->mX;
            if (IsCharacterPointNearPlayer(map, offsetX, offsetZ) != FALSE || force != 0) {
                spawn = slot->mCharacterSpawn;
                s32 pokemonId = spawn->mPokemonId;
                s32 startMode = (spawn->mFlags & SPAWN_FLAG_STARTS_HIDDEN) != 0 ? 1 : 0;
                if (force != 0) {
                    character = SpawnPokemon(slot, pokemonId, spawn->mX, spawn->mZ, spawn->mHeadingDegrees, map,
                                             slot->mSpawnId, 0, 0);
                } else {
                    character = SpawnPokemon(slot, pokemonId, spawn->mX, spawn->mZ, spawn->mHeadingDegrees, map,
                                             slot->mSpawnId, startMode, 0);
                }
                if (character != NULL) {
                    if ((slot->mCharacterSpawn->mFlags & 2) != 0) {
                        character->mCharacterFlags |= 0x80000;
                    }
                    if ((slot->mCharacterSpawn->mFlags & SPAWN_FLAG_NOT_REMOVABLE) != 0) {
                        character->mCharacterFlags |= CHARACTER_FLAG_NOT_REMOVABLE;
                    }
                    if ((slot->mCharacterSpawn->mFlags & SPAWN_FLAG_DISABLED) != 0) {
                        character->mDisabled = 1;
                    }
                    if ((slot->mCharacterSpawn->mFlags & SPAWN_FLAG_NOT_SHOWN_ON_MAP) != 0) {
                        character->mCharacterFlags |= CHARACTER_FLAG_NOT_SHOWN_ON_MAP;
                    }
                    u16 spawnFlags = slot->mCharacterSpawn->mFlags;
                    if ((spawnFlags & SPAWN_FLAG_KEEPS_HOME_AREA) != 0) {
                        character->SetIgnoresHomeArea(0);
                    } else if ((spawnFlags & SPAWN_FLAG_IGNORES_HOME_AREA) != 0) {
                        character->SetIgnoresHomeArea(1);
                    }
                }
                slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
            }
        } else if (kind == 5) {
            spawn = slot->mCharacterSpawn;
            SpawnItem(slot, spawn->mItemId, spawn->mX, spawn->mZ, map, slot->mSpawnId);
            slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
        }
        object = slot->mCharacter.GetCharacter();
        if (object == NULL) {
            return;
        }
        if (slot->mCharacterSpawn->mSpawnCharacterId != 0) {
            object->mSpawnCharacterId = slot->mCharacterSpawn->mSpawnCharacterId;
        }
        // A script from the mission data wins over the one in the spawn entry.
        scriptId = FindYakuScriptId(gMissionData, object);
        if (scriptId == 0) {
            scriptId = slot->mCharacterSpawn->mScriptId;
        }
        if (scriptId > 0) {
            SetCharacterScript(gCharacterMgr, object, scriptId);
        }
        slot->mSpawnCharacterId = object->mSpawnCharacterId;
        slot->mScriptId = scriptId;
        FindOrAddCharacterHandle(gCharacterMgr, object);
    } else if (fourthMet == 0) {
        if (GetCharacterHandleKind(&slot->mCharacter) == 4) {
            return;
        }
        object = slot->mCharacter.GetCharacter();
        delete object;
        SetCharacterHandle(&slot->mCharacter, NULL);
        slot->mRespawnTimer = 0;
    } else {
        // Still there: once far off screen and from every player, remove it so it can spawn afresh.
        Vec3 *position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsVecNearScreen(map, position) != FALSE) {
            return;
        }
        position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsNearAnyPlayer(position) != FALSE) {
            return;
        }
        // Some kinds are never removed this way.
        if (GetCharacterHandleKind(&slot->mCharacter) == 5) {
            return;
        }
        if (GetCharacterHandleKind(&slot->mCharacter) == 6) {
            return;
        }
        if (GetCharacterHandleKind(&slot->mCharacter) == 4) {
            return;
        }
        object = slot->mCharacter.GetCharacter();
        delete object;
        SetCharacterHandle(&slot->mCharacter, NULL);
        slot->mRespawnTimer = 0;
    }
}
