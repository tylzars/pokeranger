#include "main/code_02059db8.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_0204307c.h"

#pragma thumb on

static inline s32 IsCharacterPointNearScreen(Map *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsXyzNearScreen(map, point.x, point.y, point.z);
    }
    return FALSE;
}
static inline s32 IsCharacterPointNearPlayer(Map *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsNearAnyPlayerWrapper(&point);
    }
    return FALSE;
}
void UpdateCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, s32 ignoreScreen, u8 force) {
    CharacterSpawn *spawn;
    Unk02003260A *character;
    Unk02003260A *object;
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
    if (gMissionState != NULL) {
        if (CheckCondition(gMissionState, &spawn->mFirstCondition) != 0) {
            firstMet = TRUE;
        }
    }
    if (firstMet != 0) {
        if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mSecondCondition) != 0) {
            secondMet = TRUE;
        }
    }
    if (secondMet != 0) {
        if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mThirdCondition) != 0) {
            thirdMet = TRUE;
        }
    }
    if (thirdMet != 0) {
        if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFourthCondition) != 0) {
            fourthMet = TRUE;
        }
    }
    if (IsCharacterHandleValid(&slot->mCharacter) == 0) {
        if (fourthMet == 0) {
            return;
        }
        if (slot->mRespawnTimer != 0) {
            slot->mRespawnTimer--;
            return;
        }
        if (ignoreScreen == 0 && force == 0) {
            if (IsCharacterPointNearScreen(map, slot->mCharacterSpawn->mX, slot->mCharacterSpawn->mZ) != 0) {
                return;
            }
        }
        if (kind == SPAWN_KIND_YAKUMONO) {
            spawn = slot->mCharacterSpawn;
            SpawnYakumono(slot, spawn->mYakumonoId, spawn->mX, spawn->mZ, map, slot->mSpawnId, manager);
            slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
        } else if (kind == SPAWN_KIND_POKEMON) {
            u16 offsetZ = slot->mCharacterSpawn->mZ;
            u16 offsetX = slot->mCharacterSpawn->mX;
            if (IsCharacterPointNearPlayer(map, offsetX, offsetZ) != 0 || force != 0) {
                spawn = slot->mCharacterSpawn;
                s32 pokemonId = spawn->mPokemonId;
                s32 startMode = (spawn->mFlags & 1) != 0 ? 1 : 0;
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
                    if ((slot->mCharacterSpawn->mFlags & 8) != 0) {
                        character->mCharacterFlags |= 0x1000000;
                    }
                    if ((slot->mCharacterSpawn->mFlags & 4) != 0) {
                        character->mProbe.mDisabled = 1;
                    }
                    if ((slot->mCharacterSpawn->mFlags & 0x100) != 0) {
                        character->mCharacterFlags |= 0x200000;
                    }
                    u16 spawnFlags = slot->mCharacterSpawn->mFlags;
                    if ((spawnFlags & SPAWN_FLAG_KEEPS_HOME_AREA) != 0) {
                        ((Pokemon *) character)->SetIgnoresHomeArea(0);
                    } else if ((spawnFlags & SPAWN_FLAG_IGNORES_HOME_AREA) != 0) {
                        ((Pokemon *) character)->SetIgnoresHomeArea(1);
                    }
                }
                slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
            }
        } else if (kind == 5) {
            spawn = slot->mCharacterSpawn;
            SpawnItem(slot, spawn->mItemId, spawn->mX, spawn->mZ, map, slot->mSpawnId);
            slot->mRespawnTimer = SPAWN_RESPAWN_FRAMES;
        }
        object = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
        if (object == NULL) {
            return;
        }
        if (slot->mCharacterSpawn->mCharacterId != 0) {
            object->mUnk_478 = slot->mCharacterSpawn->mCharacterId;
        }
        scriptId = FindYakuScriptId(gMissionData, object);
        if (scriptId == 0) {
            scriptId = slot->mCharacterSpawn->mScriptId;
        }
        if (scriptId > 0) {
            SetCharacterScript(gCharacterMgr, object, scriptId);
        }
        slot->mCharacterId = object->mUnk_478;
        slot->mScriptId = scriptId;
        FindOrAddCharacterHandle(gCharacterMgr, object);
    } else if (fourthMet == 0) {
        if (GetCharacterHandleKind(&slot->mCharacter) == 4) {
            return;
        }
        object = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
        if (object != NULL) {
            object->vfunc_04();
        }
        SetCharacterHandle(&slot->mCharacter, NULL);
        slot->mRespawnTimer = 0;
    } else {
        Vec3 *position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsVecNearScreen(map, position) != 0) {
            return;
        }
        position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsNearAnyPlayer(position) != 0) {
            return;
        }
        if (GetCharacterHandleKind(&slot->mCharacter) == 5) {
            return;
        }
        if (GetCharacterHandleKind(&slot->mCharacter) == 6) {
            return;
        }
        if (GetCharacterHandleKind(&slot->mCharacter) == 4) {
            return;
        }
        object = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
        if (object != NULL) {
            object->vfunc_04();
        }
        SetCharacterHandle(&slot->mCharacter, NULL);
        slot->mRespawnTimer = 0;
    }
}
