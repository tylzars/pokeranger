#include "main/code_0205a898.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_0201c184.h"
#include "main/code_0201c21c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_02053a20.h"
#include "main/code_02053f40.h"
#include "main/code_02058828.h"
#include "main/code_02006e80.h"
#include "main/code_0205f6f8.h"
#include "main/code_020b126c.h"
#include "main/code_020b132c.h"
#include "main/code_020b20b0.h"
#include "main/code_020b20e8.h"
#include "main/code_020daa10.h"
#include "main/code_020dab14.h"
#include "main/code_020dac8c.h"
#include "fixed_vector_math_4.h"
#include "code_020c1734.h"
#include "code_020c1b28.h"
#include "main/code_02047210.h"
#include "main/code_0205e7d4.h"
#include "main/code_0201a654.h"
#include "main/code_020027b8.h"
#include "main/code_02003e88.h"
#include "main/code_02002770.h"
#include "main/code_0202cb30.h"
#include "main/code_020346f0.h"
#include "main/code_0205f738.h"
#include "main/code_020148d4.h"
#include "main/code_02091280.h"
#include "main/code_02092d04.h"
#include "main/code_02095958.h"
#include "main/code_020b12fc.h"
#include "main/code_020b2bd4.h"
#include "main/code_02059db8.h"
#include "main/code_0206fd84.h"
#include "main/code_02007bc4.h"
#include "main/code_0200f410.h"
#include "main/code_02002e90.h"
#include "main/code_0202c42c.h"
#include "main/code_0204307c.h"
#include "main/code_0205611c.h"
#include "main/code_020d93b4.h"
#include "main/code_0205ed84.h"
#include "main/code_0205f778.h"
#include "main/code_0206a390.h"
#include "main/code_0206a318.h"
#include "main/code_020b2bb8.h"
#include "main/code_02096248.h"
#include "main/code_020af688.h"

#pragma thumb on

static const s32 gDirectionAngles[8] = {0, -3217, -6434, -9651, 12868, 9651, 6434, 3217};

static inline Vec3 GetPlayerSpawnPosition(Map *map, s32 x, s32 z) {
    Vec3 position = map->mOrigin;
    position.x += x << 9;
    position.z += z << 9;
    return position;
}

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
    s32 angle = degrees * 0x3244 / 180;
    if (angle > 0x3244) {
        angle -= 0x6488;
    } else if (angle < -0x3244) {
        angle += 0x6488;
    }
    return angle;
}

// Disables the slot when the map rejects its position.
s32 CheckSpawnSlotPosition(MapSpawnSlot *slot, Map *map, s32 x, s32 z) {
    Vec3 position = GetSpawnPosition(map, x, z);
    if (map->ContainsPoint(&position) == 0) {
        slot->mEnabled = 0;
        return FALSE;
    }
    return TRUE;
}

void ConstructSpawnSlot(MapSpawnSlot *slot) {
    slot->mPlayerSpawn = NULL;
    slot->mCharacterSpawn = NULL;
    slot->mEnabled = 0;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = -1;
    slot->mUnk_14 = 0;
    slot->mCharacter.mCharacter = NULL;
    slot->mCharacterId = 0;
    slot->mScriptId = 0;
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
    slot->mCharacterId = 0;
    slot->mScriptId = 0;
}

MapSpawnSlot *InitObjectSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map,
                                  s32 slotId) {
    MapObjectSpawnOption *option;
    Unk02003260A *character;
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
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == 0) {
        return slot;
    }
    progress = manager->mMissionProgress;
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
            character = NULL;
            if (option->mStartMode != 0) {
                character = SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, map, slotId, option->mStartMode,
                                         option->mDirection);
            } else if (option->mStartsInState21 != 0) {
                character = SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, map, slotId, 2, option->mDirection);
            } else if (option->mRaisedMode != 0) {
                character = SpawnRaisedPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, map, slotId, option->mRaisedMode,
                                               option->mHeight);
            } else if (option->mStartsInState18 != 0) {
                character =
                    SpawnState18Pokemon(slot, spawn->mId, spawn->mX, spawn->mZ, map, slotId, option->mDirection);
            }
            if (character != NULL) {
                if (option->mHomeAreaMode == 2) {
                    ((Pokemon *) character)->SetIgnoresHomeArea(0);
                } else if (option->mHomeAreaMode == 1) {
                    ((Pokemon *) character)->SetIgnoresHomeArea(1);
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
    character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
    if (character != NULL) {
        if (spawn->mCharacterId != 0) {
            character->mUnk_478 = spawn->mCharacterId;
        }
        scriptId = FindYakuScriptId(gMissionData, character);
        if (scriptId > 0) {
            SetCharacterScript(gCharacterMgr, character, scriptId);
        }
        slot->mCharacterId = spawn->mCharacterId;
        slot->mScriptId = scriptId;
    }
    return slot;
}

MapSpawnSlot *InitPlayerSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, PlayerSpawn *spawn, Map *map, s32 slotId) {
    Unk02003260A *character;
    slot->mPlayerSpawn = spawn;
    slot->mCharacterSpawn = NULL;
    slot->mNeedsRepick = 0;
    slot->mEnabled = 1;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mCharacter = NULL;
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == 0) {
        return slot;
    }
    character = UpdatePlayerSpawnSlot(slot, map, slotId);
    if (character != NULL) {
        if (spawn->mScriptId != 0) {
            SetCharacterScript(gCharacterMgr, character, spawn->mScriptId);
        }
        slot->mCharacterId = 0;
        slot->mScriptId = spawn->mScriptId;
    }
    return slot;
}

MapSpawnSlot *InitCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, CharacterSpawn *spawn, Map *map,
                                     s32 slotId) {
    Unk02003260A *character;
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
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == 0) {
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
            if (CheckCondition(gMissionState, &spawn->mFirstCondition) != 0) {
                firstMet = TRUE;
            }
        }
        if (firstMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mSecondCondition) != 0) {
                secondMet = TRUE;
            }
        }
        if (secondMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mThirdCondition) != 0) {
                thirdMet = TRUE;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mFourthCondition) != 0) {
                allMet = TRUE;
            }
        }
        if (allMet != 0) {
            if (spawn->mPokemonId != 0) {
                character = SpawnPokemon(slot, spawn->mPokemonId, spawn->mX, spawn->mZ, spawn->mHeadingDegrees, map,
                                         slotId, (spawn->mFlags & 1) != 0 ? 1 : 0, 0);
                if (character != NULL) {
                    if ((spawn->mFlags & 2) != 0) {
                        character->mCharacterFlags |= 0x80000;
                    }
                    if ((spawn->mFlags & 8) != 0) {
                        character->mCharacterFlags |= 0x1000000;
                    }
                    if ((spawn->mFlags & 4) != 0) {
                        character->mProbe.mDisabled = 1;
                    }
                    if ((spawn->mFlags & 0x100) != 0) {
                        character->mCharacterFlags |= 0x200000;
                    }
                    if ((spawn->mFlags & SPAWN_FLAG_KEEPS_HOME_AREA) != 0) {
                        ((Pokemon *) character)->SetIgnoresHomeArea(0);
                    } else if ((spawn->mFlags & SPAWN_FLAG_IGNORES_HOME_AREA) != 0) {
                        ((Pokemon *) character)->SetIgnoresHomeArea(1);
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
        if (spawn->mCharacterId != 0) {
            character->mUnk_478 = spawn->mCharacterId;
        }
        scriptId = FindYakuScriptId(gMissionData, character);
        if (scriptId == 0) {
            scriptId = spawn->mScriptId;
        }
        if (scriptId > 0) {
            SetCharacterScript(gCharacterMgr, character, scriptId);
        }
        slot->mCharacterId = spawn->mCharacterId;
        slot->mScriptId = scriptId;
    }
    return slot;
}

void *DestructSpawnSlot(MapSpawnSlot *slot) {
    Unk02003260A *character;
    if (IsCharacterHandleValid(&slot->mCharacter) != 0) {
        character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
        if (character != NULL) {
            character->vfunc_04();
        }
    }
    return slot;
}

Vec3 GetPartyPosition(s32 party) {
    return gGameData->mParties[party].mPosition;
}

// Sets up a slot that draws its Pokemon from a gene list.
void InitGeneListSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map, s32 slotId) {
    manager->mGeneConditions.mEntries[spawn->mId].mUsedOnMap = 1;
    slot->mPokemonId = PickGeneListItem(gGeneList, spawn->mId);
}

Unk02003260A *SpawnGeneListPokemon(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Map *map,
                                   s32 slotId) {
    MapObjectSpawnOption *option;
    Unk02003260A *character;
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
                if (CanPickGeneListItem(&manager->mGeneConditions, value) != 0) {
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
                } else if (option->mStartsInState21 != 0) {
                    character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId, 1, 0);
                } else if (option->mStartsInState18 != 0) {
                    character = SpawnState18Pokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, map, slotId,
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
                slot->mCharacterId = 0;
                slot->mScriptId = value;
            }
            return character;
        }
    }
    return NULL;
}

Unk02003260A *SpawnYakumono(MapSpawnSlot *slot, s32 yakumonoId, s32 x, s32 z, Map *map, s32 slotId,
                            MapSpawnMgr *manager) {
    MapObjectSpawnParams params;
    Unk02003260A *object;
    YakumonoObjectData *record;
    if (yakumonoId != 0) {
        record = FindMapObjectData(gMapObjectRecords, map->mMapId, slotId);
        if (record != NULL) {
            if (record->mUnk_04 == 5) {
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
        object = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&params, map);
        SetCharacterHandle(&slot->mCharacter, object);
        return object;
    }
    return NULL;
}

Unk02003260A *SpawnPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, s32 degrees, Map *map, s32 slotId, s32 mode,
                           s32 direction) {
    PokemonSpawnParams params;
    Unk02003260A *character;
    s32 index;
    params.mSpecies = pokemonId;
    params.mKind = 0;
    params.mPokemonFlags = 0;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = GetAngleFromDegrees(degrees);
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    params.mPartyIndex = 1;
    params.mUnk_2c = 0;
    params.mUnk_2a = 0;
    character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    if (mode == 1) {
        ((Pokemon *) character)->SetState21();
    } else if (mode == 2) {
        ((Pokemon *) character)->SetState21WithAngle(GetDirectionAngle(direction));
    }
    index = character->vfunc_1c();
    if (map->mSpeciesCaptureCounts != NULL) {
        map->mSpeciesCaptureCounts[index] = map->mSpeciesCaptureCounts[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

Unk02003260A *SpawnRaisedPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId, s32 mode,
                                 s32 height) {
    Vec3 position = GetSpawnPosition(map, x, z);
    PokemonSpawnParams params;
    Unk02003260A *character;
    s32 index;
    position.y += height << 9;
    params.mSpecies = pokemonId;
    params.mKind = 0;
    params.mPokemonFlags = 0;
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = 0x3244;
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    params.mPartyIndex = 1;
    params.mUnk_2c = 0;
    params.mUnk_2a = 0;
    character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    if (mode == 1) {
        ((Pokemon *) character)->SetState21WithBit6();
    } else if (mode == 2) {
        ((Pokemon *) character)->SetState21WithBit7();
    }
    index = character->vfunc_1c();
    if (map->mSpeciesCaptureCounts != NULL) {
        map->mSpeciesCaptureCounts[index] = map->mSpeciesCaptureCounts[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

Unk02003260A *SpawnState18Pokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Map *map, s32 slotId,
                                  s32 direction) {
    PokemonSpawnParams params;
    Unk02003260A *character;
    s32 index;
    params.mSpecies = pokemonId;
    params.mKind = 0;
    params.mPokemonFlags = 0;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mHeading = 0x3244;
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    params.mPartyIndex = 1;
    params.mUnk_2c = 0;
    params.mUnk_2a = 0;
    character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    ((Pokemon *) character)->StartState18WithAngle(GetDirectionAngle(direction));
    index = character->vfunc_1c();
    if (map->mSpeciesCaptureCounts != NULL) {
        map->mSpeciesCaptureCounts[index] = map->mSpeciesCaptureCounts[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

Unk02003260A *SpawnItem(MapSpawnSlot *slot, s32 itemId, s32 x, s32 z, Map *map, s32 slotId) {
    MapObjectSpawnParams params;
    Unk02003260A *item;
    if (IsItemUnobtained(&gGameData->mPlayerRecords[gGameData->mPlayerRecordIndices[gGameData->mLocalPlayerIndex]],
                         itemId) == 0) {
        return NULL;
    }
    params.mObjectId = itemId;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mPosition.x = position.x;
    params.mPosition.y = position.y;
    params.mPosition.z = position.z;
    params.mSpawnMapId = map->mMapId;
    params.mSpawnId = slotId;
    item = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Item(&params, map, NULL);
    SetCharacterHandle(&slot->mCharacter, item);
    return item;
}

Unk02003260A *UpdatePlayerSpawnSlot(MapSpawnSlot *slot, Map *map, s32 slotId) {
    BOOL allMet;
    BOOL thirdMet;
    s32 value;
    s32 firstMetOrFlags;
    Unk02003260D params;
    PlayerSpawn *playerSpawn;
    CharacterSpawn *characterSpawn;
    Unk02003260A *character;
    if (slot->mPlayerSpawn != NULL) {
        allMet = FALSE;
        thirdMet = FALSE;
        value = 0;
        firstMetOrFlags = 0;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mFirstCondition) != 0) {
                firstMetOrFlags = 1;
            }
        }
        if (firstMetOrFlags != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mSecondCondition) != 0) {
                value = 1;
            }
        }
        if (value != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mThirdCondition) != 0) {
                thirdMet = TRUE;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mFourthCondition) != 0) {
                allMet = TRUE;
            }
        }
    } else if (slot->mCharacterSpawn != NULL) {
        allMet = FALSE;
        thirdMet = FALSE;
        value = 0;
        firstMetOrFlags = 0;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFirstCondition) != 0) {
                firstMetOrFlags = 1;
            }
        }
        if (firstMetOrFlags != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mSecondCondition) != 0) {
                value = 1;
            }
        }
        if (value != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mThirdCondition) != 0) {
                thirdMet = TRUE;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFourthCondition) != 0) {
                allMet = TRUE;
            }
        }
    } else {
        allMet = FALSE;
    }
    if (IsCharacterHandleValid(&slot->mCharacter) == 0) {
        if (allMet != 0) {
            firstMetOrFlags = 0;
            if (slot->mCharacterSpawn != NULL) {
                firstMetOrFlags = slot->mCharacterSpawn->mFlags;
            }
            params.mPlayerKind = 2;
            params.mRideKind = 0;
            __clear(&params.mClearedStatusValues, 12);
            params.mStatusValues = params.mClearedStatusValues;
            params.mPlayerIndex = -1;
            params.mCharacterIndex = -1;
            params.mSpawnId = slotId;
            if (slot->mPlayerSpawn != NULL) {
                params.mPlayerIdOrDataIndex = slot->mPlayerSpawn->mPlayerId;
                playerSpawn = slot->mPlayerSpawn;
                Vec3 position = GetPlayerSpawnPosition(map, playerSpawn->mX, playerSpawn->mZ);
                params.mPosition.x = position.x;
                params.mPosition.y = position.y;
                params.mPosition.z = position.z;
            } else if (slot->mCharacterSpawn != NULL) {
                params.mPlayerIdOrDataIndex = slot->mCharacterSpawn->mPlayerId;
                characterSpawn = slot->mCharacterSpawn;
                Vec3 position = GetPlayerSpawnPosition(map, characterSpawn->mX, characterSpawn->mZ);
                params.mPosition.x = position.x;
                params.mPosition.y = position.y;
                params.mPosition.z = position.z;
            } else {
                params.mPlayerIdOrDataIndex = 1;
                params.mPosition.z = 0;
                params.mPosition.y = 0;
                params.mPosition.x = 0;
            }
            value = 0;
            if (slot->mPlayerSpawn != NULL) {
                value = slot->mPlayerSpawn->mHeadingDegrees;
            } else if (slot->mCharacterSpawn != NULL) {
                value = slot->mCharacterSpawn->mHeadingDegrees;
            }
            params.mHeading = GetAngleFromDegrees(value);
            if ((firstMetOrFlags & 0x80) != 0) {
                params.mRideKind = 2;
            }
            character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Player(&params, map);
            if (slot->mCharacterSpawn != NULL && slot->mCharacterSpawn->mCharacterId != 0) {
                character->mUnk_478 = slot->mCharacterSpawn->mCharacterId;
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
            if ((firstMetOrFlags & 4) != 0) {
                character->mProbe.mDisabled = 1;
            }
            if ((firstMetOrFlags & 0x100) != 0) {
                character->mCharacterFlags |= 0x200000;
            }
            if ((firstMetOrFlags & 0x40) != 0) {
                ((UnkStruct_02007bc4 *) character)->StartHover(0);
            }
            slot->mCharacterId = character->mUnk_478;
            slot->mScriptId = value;
            SetCharacterHandle(&slot->mCharacter, character);
            FindOrAddCharacterHandle(gCharacterMgr, character);
            return character;
        }
    } else if (allMet == 0) {
        if (IsCharacterHandleValid(&slot->mCharacter) != 0) {
            character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
            if (character->GetCharacterPartyIndex() == -1) {
                character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
                if (character != NULL) {
                    character->vfunc_04();
                }
                SetCharacterHandle(&slot->mCharacter, NULL);
            }
        }
    }
    return NULL;
}

#pragma thumb off
