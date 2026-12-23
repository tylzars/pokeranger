#include "main/code_0205a33c.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"

#pragma thumb on

static inline s32 IsObjectPointNearScreen(Map *map, s32 offsetX, s32 offsetZ) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += offsetX << 9;
        point.y = 0;
        point.z += offsetZ << 9;
        return IsXyzNearScreen(map, point.x, point.y, point.z);
    }
    return FALSE;
}
static inline s32 IsObjectNearPlayer(Map *map, MapObjectSpawn *spawn) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += spawn->mX << 9;
        point.y = 0;
        point.z += spawn->mZ << 9;
        return IsNearAnyPlayerWrapper(&point);
    }
    return FALSE;
}
static inline s32 IsGeneListSpawnNearPlayer(Map *map, MapObjectSpawn *spawn) {
    if (map != NULL) {
        Vec3 point = map->mUnk_19ec;
        point.x += spawn->mX << 9;
        point.y = 0;
        point.z += spawn->mZ << 9;
        return IsNearAnyPlayerOuterWrapper(&point);
    }
    return FALSE;
}
void UpdateObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 force) {
    Unk02003260A *object;
    Unk02003260A *character;
    s32 progress;
    s32 value;
    MapObjectSpawnOption *option;
    if (spawn == NULL) {
        return;
    }
    progress = manager->mMissionProgress;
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
    if (IsCharacterHandleValid(&slot->mCharacter) == 0) {
        if (slot->mRespawnTimer != 0) {
            slot->mRespawnTimer--;
            return;
        }
        value = IsObjectPointNearScreen(map, spawn->mX, spawn->mZ);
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
                BOOL useState18 = FALSE;
                s32 raisedMode = 0;
                s32 height = 0;
                s32 directionIndex = 0;
                option = spawn->mOption;
                if (option != NULL) {
                    if (option->mStartMode != 0) {
                        startMode = option->mStartMode;
                        directionIndex = option->mDirection;
                    } else if (option->mStartsInState18 != 0) {
                        useState18 = TRUE;
                        directionIndex = option->mDirection;
                    } else if (option->mRaisedMode != 0) {
                        raisedMode = option->mRaisedMode;
                        height = option->mHeight;
                    }
                }
                if (force != 0 && useState18 == 0) {
                    SpawnPokemon(slot, pokemonId, spawn->mX, spawn->mZ, 0, map, slot->mSpawnId, 0, 0);
                } else if (raisedMode != 0) {
                    SpawnRaisedPokemon(slot, pokemonId, spawn->mX, spawn->mZ, map, slot->mSpawnId, raisedMode, height);
                } else if (useState18 != 0) {
                    character =
                        SpawnState18Pokemon(slot, pokemonId, spawn->mX, spawn->mZ, map, slot->mSpawnId, directionIndex);
                    if (force != 0 && character != NULL) {
                        character->vfunc_cc();
                        character->vfunc_d0();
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
        object = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
        if (object == NULL) {
            return;
        }
        if (spawn->mCharacterId != 0) {
            object->mUnk_478 = spawn->mCharacterId;
        }
        value = FindYakuScriptId(gMissionData, object);
        if (value > 0) {
            SetCharacterScript(gCharacterMgr, object, value);
        }
        slot->mCharacterId = object->mUnk_478;
        slot->mScriptId = value;
    } else {
        if (spawn->mKind == 0 || spawn->mKind == 5) {
            return;
        }
        Vec3 *position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsVecNearScreen(map, position) != 0) {
            return;
        }
        position = GetCharacterHandlePosition(&slot->mCharacter);
        if (IsNearAnyPlayer(position) != 0) {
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
