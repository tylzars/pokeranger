#include "main/code_0205a898.h"
#include "main/code_02003260.h"
#include "main/code_02007818.h"
#include "main/code_0201c184.h"
#include "main/code_0201c21c.h"
#include "main/code_02040018.h"
#include "main/code_02048acc.h"
#include "main/code_02053a20.h"
#include "main/code_02053f40.h"
#include "main/code_020588e0.h"
#include "main/code_02006e80.h"
#include "main/code_020588cc.h"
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
#include "main/code_02058918.h"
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

static inline Vec3 GetPlayerSpawnPosition(Unk02040018E *map, s32 x, s32 z) {
    Vec3 position = map->mUnk_19ec;
    position.x += x << 9;
    position.z += z << 9;
    return position;
}

static inline Vec3 GetSpawnPosition(Unk02040018E *map, s32 x, s32 z) {
    Vec3 position = map->mUnk_19ec;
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
    Vec3 position = GetSpawnPosition((Unk02040018E *) map, x, z);
    if (map->vfunc_13(&position) == 0) {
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
    slot->mCharacter.mUnk_00 = NULL;
    slot->mUnk_16 = 0;
    slot->mScriptId = 0;
}

void InitEmptySpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, Map *map, s32 slotId) {
    slot->mPlayerSpawn = NULL;
    slot->mCharacterSpawn = NULL;
    slot->mUnk_0c = 0;
    slot->mEnabled = 0;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mUnk_00 = NULL;
    slot->mUnk_16 = 0;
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
    slot->mUnk_0c = 0;
    slot->mEnabled = 1;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mUnk_00 = NULL;
    if (spawn == 0) {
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
        SpawnYakumono(slot, spawn->mId, spawn->mX, spawn->mZ, (Unk02040018E *) map, slotId, manager);
    } else if (spawn->mKind == SPAWN_KIND_POKEMON) {
        option = spawn->mOption;
        if (option != NULL) {
            character = NULL;
            if (option->mUnk_00 != 0) {
                character = SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, (Unk02040018E *) map, slotId,
                                         option->mUnk_00, option->mUnk_02);
            } else if (option->mUnk_01 != 0) {
                character = SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, (Unk02040018E *) map, slotId, 2,
                                         option->mUnk_02);
            } else if (option->mUnk_04 != 0) {
                character = SpawnRaisedPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, (Unk02040018E *) map, slotId,
                                               option->mUnk_04, option->mHeight);
            } else if (option->mUnk_05 != 0) {
                character = SpawnState18Pokemon(slot, spawn->mId, spawn->mX, spawn->mZ, (Unk02040018E *) map, slotId,
                                                option->mUnk_02);
            }
            if (character != NULL) {
                if (option->mUnk_08 == 2) {
                    ((UnkStruct_020346f0 *) character)->SetIgnoresHomeArea(0);
                } else if (option->mUnk_08 == 1) {
                    ((UnkStruct_020346f0 *) character)->SetIgnoresHomeArea(1);
                }
            }
        } else {
            SpawnPokemon(slot, spawn->mId, spawn->mX, spawn->mZ, 0, (Unk02040018E *) map, slotId, 0, 0);
        }
    } else if (spawn->mKind == 2) {
        InitGeneListSpawnSlot(slot, manager, spawn, map, slotId);
    } else if (spawn->mKind == SPAWN_KIND_ITEM) {
        SpawnItem(slot, spawn->mId, spawn->mX, spawn->mZ, (Unk02040018E *) map, slotId);
    }
    character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mUnk_00 : NULL;
    if (character != NULL) {
        if (spawn->mUnk_04 != 0) {
            character->mUnk_478 = spawn->mUnk_04;
        }
        scriptId = func_0201ad40(gMissionData, character);
        if (scriptId > 0) {
            SetCharacterScript(data_020f1884, character, scriptId);
        }
        slot->mUnk_16 = spawn->mUnk_04;
        slot->mScriptId = scriptId;
    }
    return slot;
}

MapSpawnSlot *InitPlayerSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, PlayerSpawn *spawn, Map *map, s32 slotId) {
    Unk02003260A *character;
    slot->mPlayerSpawn = spawn;
    slot->mCharacterSpawn = 0;
    slot->mUnk_0c = 0;
    slot->mEnabled = 1;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mUnk_00 = NULL;
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == 0) {
        return slot;
    }
    character = UpdatePlayerSpawnSlot(slot, (Unk02040018E *) map, slotId);
    if (character != NULL) {
        if (spawn->mScriptId != 0) {
            SetCharacterScript(data_020f1884, character, spawn->mScriptId);
        }
        slot->mUnk_16 = 0;
        slot->mScriptId = spawn->mScriptId;
    }
    return slot;
}

MapSpawnSlot *InitCharacterSpawnSlot(MapSpawnSlot *slot, MapSpawnMgr *manager, CharacterSpawn *spawn, Map *map,
                                     s32 slotId) {
    Unk02003260A *character;
    s32 allMet;
    s32 thirdMet;
    s32 secondMet;
    s32 firstMet;
    s32 scriptId;
    slot->mPlayerSpawn = NULL;
    slot->mCharacterSpawn = spawn;
    slot->mUnk_0c = 0;
    slot->mEnabled = 1;
    slot->mRespawnTimer = 0;
    slot->mSpawnId = slotId;
    slot->mUnk_14 = 0;
    slot->mCharacter.mUnk_00 = NULL;
    if (CheckSpawnSlotPosition(slot, map, spawn->mX, spawn->mZ) == 0) {
        return slot;
    }
    character = NULL;
    if (spawn->mPlayerId != 0) {
        character = UpdatePlayerSpawnSlot(slot, (Unk02040018E *) map, slotId);
    } else {
        allMet = 0;
        thirdMet = 0;
        secondMet = 0;
        firstMet = 0;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &spawn->mFirstCondition) != 0) {
                firstMet = 1;
            }
        }
        if (firstMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mSecondCondition) != 0) {
                secondMet = 1;
            }
        }
        if (secondMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mThirdCondition) != 0) {
                thirdMet = 1;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &spawn->mFourthCondition) != 0) {
                allMet = 1;
            }
        }
        if (allMet != 0) {
            if (spawn->mPokemonId != 0) {
                character = SpawnPokemon(slot, spawn->mPokemonId, spawn->mX, spawn->mZ, spawn->mHeadingDegrees,
                                         (Unk02040018E *) map, slotId, (spawn->mFlags & 1) != 0 ? 1 : 0, 0);
                if (character != NULL) {
                    if ((spawn->mFlags & 2) != 0) {
                        character->mUnk_418 |= 0x80000;
                    }
                    if ((spawn->mFlags & 8) != 0) {
                        character->mUnk_418 |= 0x1000000;
                    }
                    if ((spawn->mFlags & 4) != 0) {
                        character->mUnk_2fc.mDisabled = 1;
                    }
                    if ((spawn->mFlags & 0x100) != 0) {
                        character->mUnk_418 |= 0x200000;
                    }
                    if ((spawn->mFlags & 0x10) != 0) {
                        ((UnkStruct_020346f0 *) character)->SetIgnoresHomeArea(0);
                    } else if ((spawn->mFlags & 0x20) != 0) {
                        ((UnkStruct_020346f0 *) character)->SetIgnoresHomeArea(1);
                    }
                }
            } else if (spawn->mYakumonoId != 0) {
                character = SpawnYakumono(slot, spawn->mYakumonoId, spawn->mX, spawn->mZ, (Unk02040018E *) map, slotId,
                                          manager);
            } else if (spawn->mItemId != 0) {
                character = SpawnItem(slot, spawn->mItemId, spawn->mX, spawn->mZ, (Unk02040018E *) map, slotId);
            }
        }
    }
    if (character != NULL) {
        if (spawn->mUnk_08 != 0) {
            character->mUnk_478 = spawn->mUnk_08;
        }
        scriptId = func_0201ad40(gMissionData, character);
        if (scriptId == 0) {
            scriptId = spawn->mScriptId;
        }
        if (scriptId > 0) {
            SetCharacterScript(data_020f1884, character, scriptId);
        }
        slot->mUnk_16 = spawn->mUnk_08;
        slot->mScriptId = scriptId;
    }
    return slot;
}

void *DestructSpawnSlot(MapSpawnSlot *slot) {
    Unk02003260A *character;
    if (IsCharacterHandleValid(&slot->mCharacter) != 0) {
        character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mUnk_00 : NULL;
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
    manager->mUnk_08.mUnk_08[spawn->mId].mUnk_04 = 1;
    slot->mPokemonId = PickGeneListItem(gGeneList, spawn->mId);
}

Unk02003260A *SpawnGeneListPokemon(MapSpawnSlot *slot, MapSpawnMgr *manager, MapObjectSpawn *spawn, Unk02040018E *map,
                                   s32 slotId) {
    MapObjectSpawnOption *option;
    Unk02003260A *character;
    s32 ready;
    s32 value;
    if (slot->mPokemonId != 0) {
        value = spawn->mId;
        ready = 0;
        if (manager->mUnk_08.mUnk_08[value].mUnk_00 != 0 && manager->mUnk_08.mUnk_08[value].mUnk_02 == 0) {
            ready = 1;
        }
        if (ready != 0) {
            if (slot->mUnk_0c != 0) {
                if (CanPickGeneListItem(&manager->mUnk_08, value) != 0) {
                    slot->mPokemonId = PickGeneListItem(gGeneList, spawn->mId);
                    if (slot->mPokemonId == 0) {
                        return NULL;
                    }
                    slot->mUnk_0c = 0;
                } else {
                    return NULL;
                }
            }
            option = spawn->mOption;
            if (option != NULL) {
                if (option->mUnk_00 != 0) {
                    character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId,
                                             option->mUnk_00, option->mUnk_02);
                } else if (option->mUnk_01 != 0) {
                    character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId, 1, 0);
                } else if (option->mUnk_05 != 0) {
                    character =
                        SpawnState18Pokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, map, slotId, option->mUnk_02);
                } else {
                    character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId, 0, 0);
                }
            } else {
                character = SpawnPokemon(slot, slot->mPokemonId, spawn->mX, spawn->mZ, 0, map, slotId, 0, 0);
            }
            if (character != NULL) {
                value = func_0201ad40(gMissionData, character);
                if (value > 0) {
                    SetCharacterScript(data_020f1884, character, value);
                }
                slot->mUnk_16 = 0;
                slot->mScriptId = value;
            }
            return character;
        }
    }
    return NULL;
}

Unk02003260A *SpawnYakumono(MapSpawnSlot *slot, s32 yakumonoId, s32 x, s32 z, Unk02040018E *map, s32 slotId,
                            MapSpawnMgr *manager) {
    Unk02040018R params;
    Unk02003260A *object;
    Unk02092d04K *record;
    if (yakumonoId != 0) {
        record = FindMapObjectData(gMapObjectRecords, map->mUnk_08, slotId);
        if (record != NULL) {
            if (record->mUnk_04 == 5) {
                return NULL;
            }
            if (record->mUnk_08 != -1) {
                func_02058dcc(manager, record->mUnk_08);
            }
        }
        params.mUnk_00 = yakumonoId;
        Vec3 position = GetSpawnPosition(map, x, z);
        params.mUnk_04.x = position.x;
        params.mUnk_04.y = position.y;
        params.mUnk_04.z = position.z;
        params.mUnk_10 = map->mUnk_08;
        params.mUnk_12 = slotId;
        object = (Unk02003260A *) new (func_020038b0(data_020f1884)) Yakumono(&params, map);
        SetCharacterHandle(&slot->mCharacter, object);
        return object;
    }
    return NULL;
}

Unk02003260A *SpawnPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, s32 degrees, Unk02040018E *map, s32 slotId,
                           s32 mode, s32 direction) {
    Unk02040018S params;
    Unk02003260A *character;
    s32 index;
    params.mUnk_00 = pokemonId;
    params.mUnk_04 = 0;
    params.mUnk_08 = 0;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mUnk_0c.x = position.x;
    params.mUnk_0c.y = position.y;
    params.mUnk_0c.z = position.z;
    params.mUnk_18 = GetAngleFromDegrees(degrees);
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mUnk_24 = map->mUnk_08;
    params.mUnk_26 = slotId;
    params.mUnk_28 = 1;
    params.mUnk_2c = 0;
    params.mUnk_2a = 0;
    character = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&params, map);
    if (mode == 1) {
        ((UnkStruct_020346f0 *) character)->SetState21();
    } else if (mode == 2) {
        ((UnkStruct_020346f0 *) character)->SetState21WithAngle(GetDirectionAngle(direction));
    }
    index = character->vfunc_1c();
    if (map->mUnk_1a38 != NULL) {
        map->mUnk_1a38[index] = map->mUnk_1a38[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

Unk02003260A *SpawnRaisedPokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Unk02040018E *map, s32 slotId,
                                 s32 mode, s32 height) {
    Vec3 position = GetSpawnPosition(map, x, z);
    Unk02040018S params;
    Unk02003260A *character;
    s32 index;
    position.y += height << 9;
    params.mUnk_00 = pokemonId;
    params.mUnk_04 = 0;
    params.mUnk_08 = 0;
    params.mUnk_0c.x = position.x;
    params.mUnk_0c.y = position.y;
    params.mUnk_0c.z = position.z;
    params.mUnk_18 = 0x3244;
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mUnk_24 = map->mUnk_08;
    params.mUnk_26 = slotId;
    params.mUnk_28 = 1;
    params.mUnk_2c = 0;
    params.mUnk_2a = 0;
    character = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&params, map);
    if (mode == 1) {
        ((UnkStruct_020346f0 *) character)->SetState21WithBit6();
    } else if (mode == 2) {
        ((UnkStruct_020346f0 *) character)->SetState21WithBit7();
    }
    index = character->vfunc_1c();
    if (map->mUnk_1a38 != NULL) {
        map->mUnk_1a38[index] = map->mUnk_1a38[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

Unk02003260A *SpawnState18Pokemon(MapSpawnSlot *slot, s32 pokemonId, s32 x, s32 z, Unk02040018E *map, s32 slotId,
                                  s32 direction) {
    Unk02040018S params;
    Unk02003260A *character;
    s32 index;
    params.mUnk_00 = pokemonId;
    params.mUnk_04 = 0;
    params.mUnk_08 = 0;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mUnk_0c.x = position.x;
    params.mUnk_0c.y = position.y;
    params.mUnk_0c.z = position.z;
    params.mUnk_18 = 0x3244;
    params.mUnk_1c = 0;
    params.mUnk_20 = 1;
    params.mUnk_24 = map->mUnk_08;
    params.mUnk_26 = slotId;
    params.mUnk_28 = 1;
    params.mUnk_2c = 0;
    params.mUnk_2a = 0;
    character = (Unk02003260A *) new (func_020038b0(data_020f1884)) Pokemon(&params, map);
    ((UnkStruct_020346f0 *) character)->StartState18WithAngle(GetDirectionAngle(direction));
    index = character->vfunc_1c();
    if (map->mUnk_1a38 != NULL) {
        map->mUnk_1a38[index] = map->mUnk_1a38[index] & 1;
    }
    SetCharacterHandle(&slot->mCharacter, character);
    return character;
}

Unk02003260A *SpawnItem(MapSpawnSlot *slot, s32 itemId, s32 x, s32 z, Unk02040018E *map, s32 slotId) {
    Unk02040018R params;
    Unk02003260A *item;
    if (func_02019408(&gGameData->mPlayerRecords[gGameData->mUnk_56e6[gGameData->mLocalPlayerIndex]], itemId) == 0) {
        return NULL;
    }
    params.mUnk_00 = itemId;
    Vec3 position = GetSpawnPosition(map, x, z);
    params.mUnk_04.x = position.x;
    params.mUnk_04.y = position.y;
    params.mUnk_04.z = position.z;
    params.mUnk_10 = map->mUnk_08;
    params.mUnk_12 = slotId;
    item = (Unk02003260A *) new (func_020038b0(data_020f1884)) Item(&params, (Unk02003260C *) map, 0);
    SetCharacterHandle(&slot->mCharacter, item);
    return item;
}

Unk02003260A *UpdatePlayerSpawnSlot(MapSpawnSlot *slot, Unk02040018E *map, s32 slotId) {
    s32 allMet;
    s32 thirdMet;
    s32 value;
    s32 temp;
    Unk02003260D params;
    PlayerSpawn *playerSpawn;
    CharacterSpawn *characterSpawn;
    Unk02003260A *character;
    if (slot->mPlayerSpawn != NULL) {
        allMet = 0;
        thirdMet = 0;
        value = 0;
        temp = 0;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mFirstCondition) != 0) {
                temp = 1;
            }
        }
        if (temp != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mSecondCondition) != 0) {
                value = 1;
            }
        }
        if (value != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mThirdCondition) != 0) {
                thirdMet = 1;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &slot->mPlayerSpawn->mFourthCondition) != 0) {
                allMet = 1;
            }
        }
    } else if (slot->mCharacterSpawn != NULL) {
        allMet = 0;
        thirdMet = 0;
        value = 0;
        temp = 0;
        if (gMissionState != NULL) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFirstCondition) != 0) {
                temp = 1;
            }
        }
        if (temp != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mSecondCondition) != 0) {
                value = 1;
            }
        }
        if (value != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mThirdCondition) != 0) {
                thirdMet = 1;
            }
        }
        if (thirdMet != 0) {
            if (CheckCondition(gMissionState, &slot->mCharacterSpawn->mFourthCondition) != 0) {
                allMet = 1;
            }
        }
    } else {
        allMet = 0;
    }
    if (IsCharacterHandleValid(&slot->mCharacter) == 0) {
        if (allMet != 0) {
            temp = 0;
            if (slot->mCharacterSpawn != NULL) {
                temp = slot->mCharacterSpawn->mFlags;
            }
            params.mUnk_04 = 2;
            params.mUnk_08 = 0;
            __clear(&params.mUnk_30, 12);
            params.mUnk_0c = params.mUnk_30;
            params.mUnk_00 = -1;
            params.mUnk_2a = -1;
            params.mUnk_2c = slotId;
            if (slot->mPlayerSpawn != NULL) {
                params.mUnk_28 = slot->mPlayerSpawn->mPlayerId;
                playerSpawn = slot->mPlayerSpawn;
                Vec3 position = GetPlayerSpawnPosition(map, playerSpawn->mX, playerSpawn->mZ);
                params.mUnk_18.x = position.x;
                params.mUnk_18.y = position.y;
                params.mUnk_18.z = position.z;
            } else if (slot->mCharacterSpawn != NULL) {
                params.mUnk_28 = slot->mCharacterSpawn->mPlayerId;
                characterSpawn = slot->mCharacterSpawn;
                Vec3 position = GetPlayerSpawnPosition(map, characterSpawn->mX, characterSpawn->mZ);
                params.mUnk_18.x = position.x;
                params.mUnk_18.y = position.y;
                params.mUnk_18.z = position.z;
            } else {
                params.mUnk_28 = 1;
                params.mUnk_18.z = 0;
                params.mUnk_18.y = 0;
                params.mUnk_18.x = 0;
            }
            value = 0;
            if (slot->mPlayerSpawn != NULL) {
                value = slot->mPlayerSpawn->mHeadingDegrees;
            } else if (slot->mCharacterSpawn != NULL) {
                value = slot->mCharacterSpawn->mHeadingDegrees;
            }
            params.mUnk_24 = GetAngleFromDegrees(value);
            if ((temp & 0x80) != 0) {
                params.mUnk_08 = 2;
            }
            character = (Unk02003260A *) new (func_020038b0(data_020f1884)) Player(&params, (Unk02003260C *) map);
            if (slot->mCharacterSpawn != NULL && slot->mCharacterSpawn->mUnk_08 != 0) {
                character->mUnk_478 = slot->mCharacterSpawn->mUnk_08;
            }
            value = func_0201ad40(gMissionData, character);
            if (value == 0) {
                if (slot->mPlayerSpawn != NULL) {
                    value = slot->mPlayerSpawn->mScriptId;
                }
                if (slot->mCharacterSpawn != NULL) {
                    value = slot->mCharacterSpawn->mScriptId;
                }
            }
            if (value > 0) {
                SetCharacterScript(data_020f1884, character, value);
            }
            if ((temp & 4) != 0) {
                character->mUnk_2fc.mDisabled = 1;
            }
            if ((temp & 0x100) != 0) {
                character->mUnk_418 |= 0x200000;
            }
            if ((temp & 0x40) != 0) {
                ((UnkStruct_02007bc4 *) character)->func_0200820c(0);
            }
            slot->mUnk_16 = character->mUnk_478;
            slot->mScriptId = value;
            SetCharacterHandle(&slot->mCharacter, character);
            func_02003810(data_020f1884, character);
            return character;
        }
    } else if (allMet == 0) {
        if (IsCharacterHandleValid(&slot->mCharacter) != 0) {
            character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mUnk_00 : NULL;
            if (character->vfunc_34() == -1) {
                character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mUnk_00 : NULL;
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
