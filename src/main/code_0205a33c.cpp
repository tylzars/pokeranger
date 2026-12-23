#include "main/code_0205a33c.h"
#include "main/code_0201a654.h"
#include "main/code_02002770.h"
#include "main/code_02007818.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_02059db8.h"

#pragma thumb on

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
