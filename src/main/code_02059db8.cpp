#include "main/code_02059db8.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_0204307c.h"

#pragma thumb on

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
