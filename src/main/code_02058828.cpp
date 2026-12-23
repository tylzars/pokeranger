#include "main/code_02058828.h"
#include "main/code_02006e80.h"
#include "main/code_0200f410.h"
#include "main/code_020d93b4.h"
#include "main/code_020dac8c.h"
#include "main/code_02002770.h"
#include "main/code_0200405c.h"
#include "main/code_0202cb30.h"
#include "main/code_0202c42c.h"
#include "main/code_02002e90.h"
#include "main/code_0204307c.h"
#include "main/code_020148d4.h"
#include "main/code_0205a33c.h"
#include "main/code_02048acc.h"
#include "main/code_02092d04.h"
#include "main/code_02020478.h"
#include "main/code_02007818.h"
#include "main/code_02047210.h"
#include "main/code_0201a654.h"
#include "main/code_0201c424.h"
#include "main/code_0205611c.h"
#include "main/code_0206fd84.h"
#include "main/code_020027b8.h"
#include "main/code_02007bc4.h"
#include "main/code_02003e88.h"
#include "main/code_020af688.h"
#include "main/code_020da9a4.h"

void RefreshMissionProgress(MapSpawnMgr *mgr) {
    GameData *gameData = gGameData;
    mgr->mMissionProgress =
        GetMissionProgress(&gameData->mPlayerRecords[gameData->mPlayerRecordIndices[gameData->mLocalPlayerIndex]]);
}

MapSpawnMgr *ConstructMapSpawnMgr(MapSpawnMgr *mgr, Map *map, MapObjectSpawnList *objectSpawns, Unk020519ccB *saved) {
    u32 i;
    u32 emptyIndex;
    s32 j;
    s32 charSlotIndex;
    BOOL usesPlayerSpawns;
    mgr->mMissionProgress = 0;
    InitGeneConditions(&mgr->mGeneConditions);
    mgr->mObjectSpawns = NULL;
    mgr->mObjectSlots = NULL;
    mgr->mObjectSpawnCount = 0;
    mgr->mCharacterSlots = NULL;
    mgr->mCharacterSlotCount = 0;
    mgr->mPlayerSpawns = NULL;
    mgr->mPlayerSpawnCount = 0;
    mgr->mCharacterSpawns = NULL;
    mgr->mCharacterSpawnCount = 0;
    RefreshMissionProgress(mgr);
    if (objectSpawns != NULL) {
        mgr->mObjectSpawns = objectSpawns->mEntries;
        mgr->mObjectSpawnCount = objectSpawns->mCount;
    }
    mgr->mUsedObjectSlotCount = mgr->mObjectSpawnCount;
    mgr->mObjectSlotCount = mgr->mObjectSpawnCount + 32;
    if (map != NULL && map->mMapId == 29) {
        Unk020f18b4 *missionData = gMissionData;
        if (missionData != NULL) {
            s32 missionId = missionData->mMissionId;
            if (missionId >= 0x1000) {
                s32 scenarioIndex = missionId - 0x1000;
                if (scenarioIndex < 0) {
                    scenarioIndex = 0;
                }
                missionId = missionData->mScenarioList[scenarioIndex].mMapMissionId;
            }
            if (missionId == 100) {
                for (i = 0; i < objectSpawns->mCount - 46; i++) {
                    mgr->mObjectSpawns[i].mKind = 99;
                }
            }
        }
    }
    if (saved != NULL && saved->mIsMapStateWritten != 0) {
        mgr->mGeneListSeed = saved->mRandomValue;
    } else {
        mgr->mGeneListSeed = gMapMgr->mRandom.mValue;
    }
    {
        GeneList *geneList = gGeneList;
        geneList->mRandom.mValue = mgr->mGeneListSeed;
        geneList->mRandom.mSeed = geneList->mRandom.mValue;
    }
    if (mgr->mObjectSlotCount != 0) {
        mgr->mObjectSlots = (MapSpawnSlot *) __cxa_vec_new(
            mgr->mObjectSlotCount, 36, 8, (void (*)(void *)) ConstructSpawnSlot, (void (*)(void *)) DestructSpawnSlot);
        for (i = 0; i < mgr->mObjectSpawnCount; i++) {
            if (&mgr->mObjectSlots[i] != NULL) {
                InitObjectSpawnSlot(&mgr->mObjectSlots[i], mgr, &mgr->mObjectSpawns[i], map, i);
            }
        }
        emptyIndex = mgr->mObjectSpawnCount;
        for (; emptyIndex < mgr->mObjectSlotCount; emptyIndex++) {
            if (&mgr->mObjectSlots[emptyIndex] != NULL) {
                InitEmptySpawnSlot(&mgr->mObjectSlots[emptyIndex], mgr, map, emptyIndex);
            }
        }
    }
    {
        Unk020f18b4B *loadedData = gMissionData->mLoadedData;
        mgr->mCharacterSpawns = loadedData != NULL ? loadedData->mNpcList : NULL;
    }
    {
        Unk020f18b4B *loadedData = gMissionData->mLoadedData;
        mgr->mCharacterSpawnCount = loadedData != NULL ? loadedData->mNpcCount : 0;
    }
    if (mgr->mCharacterSpawns != NULL && mgr->mCharacterSpawns->mX != 0 && mgr->mCharacterSpawns->mZ != 0) {
        usesPlayerSpawns = FALSE;
        mgr->mPlayerSpawns = NULL;
        mgr->mPlayerSpawnCount = 0;
    } else {
        usesPlayerSpawns = TRUE;
        mgr->mPlayerSpawns = (PlayerSpawn *) mgr->mCharacterSpawns;
        mgr->mPlayerSpawnCount = mgr->mCharacterSpawnCount;
        mgr->mCharacterSpawns = NULL;
        mgr->mCharacterSpawnCount = 0;
    }
    mgr->mCharacterSlotCount = 0;
    for (j = 0; j < mgr->mPlayerSpawnCount; j++) {
        s32 mapId = mgr->mPlayerSpawns[j].mMapId;
        if (mapId == map->mMapId) {
            mgr->mCharacterSlotCount++;
        }
    }
    for (j = 0; j < mgr->mCharacterSpawnCount; j++) {
        s32 mapId = mgr->mCharacterSpawns[j].mMapId;
        if (mapId == map->mMapId) {
            mgr->mCharacterSlotCount++;
        }
    }
    if (mgr->mCharacterSlotCount != 0) {
        mgr->mCharacterSlots =
            (MapSpawnSlot *) __cxa_vec_new(mgr->mCharacterSlotCount, 36, 8, (void (*)(void *)) ConstructSpawnSlot,
                                           (void (*)(void *)) DestructSpawnSlot);
        if (usesPlayerSpawns != 0) {
            charSlotIndex = 0;
            for (j = 0; j < mgr->mPlayerSpawnCount; j++) {
                s32 mapId = mgr->mPlayerSpawns[j].mMapId;
                if (mapId == map->mMapId) {
                    if (&mgr->mCharacterSlots[charSlotIndex] != NULL) {
                        InitPlayerSpawnSlot(&mgr->mCharacterSlots[charSlotIndex], mgr, &mgr->mPlayerSpawns[j], map,
                                            j + SPAWN_ID_CHARACTER_BASE);
                    }
                    charSlotIndex++;
                }
            }
        } else {
            charSlotIndex = 0;
            for (j = 0; j < mgr->mCharacterSpawnCount; j++) {
                s32 mapId = mgr->mCharacterSpawns[j].mMapId;
                if (mapId == map->mMapId) {
                    if (&mgr->mCharacterSlots[charSlotIndex] != NULL) {
                        InitCharacterSpawnSlot(&mgr->mCharacterSlots[charSlotIndex], mgr, &mgr->mCharacterSpawns[j],
                                               map, j + SPAWN_ID_CHARACTER_BASE);
                    }
                    charSlotIndex++;
                }
            }
        }
    }
    if (saved != NULL && saved->mIsMapStateWritten != 0 && saved->mMapId == map->mMapId) {
        RestoreMapCharacters(mgr, saved, map);
    }
    return mgr;
}

MapSpawnMgr *DestructMapSpawnMgr(MapSpawnMgr *mgr) {
    if (mgr->mObjectSlots != NULL) {
        __cxa_vec_delete(mgr->mObjectSlots, 36, 8, (void (*)(void *)) DestructSpawnSlot);
    }
    if (mgr->mCharacterSlots != NULL) {
        __cxa_vec_delete(mgr->mCharacterSlots, 36, 8, (void (*)(void *)) DestructSpawnSlot);
    }
    NopGeneConditions(&mgr->mGeneConditions);
    return mgr;
}

static inline StatusValues func_0205978c_inline(Unk02003260A *character) {
    return *(StatusValues *) &character->mSleepStatus;
}

s32 TrySaveCharacter(MapSpawnMgr *mgr, Unk020519ccB *saved, u32 entryIndex, MapSpawnSlot *slot,
                     Unk02003260A *character) {
    BOOL needsSave;
    s32 spawnId;
    s32 kind;
    Vec3 *position;
    if (character == NULL) {
        return FALSE;
    }
    if (((UnkStruct_02007bc4 *) character)->vfunc_18c() != 255) {
        return FALSE;
    }
    needsSave = FALSE;
    if (slot == NULL) {
        needsSave = TRUE;
        spawnId = -1;
    } else {
        if (slot->mCharacterId != character->mUnk_478) {
            needsSave = TRUE;
        }
        if (slot->mScriptId != GetCharacterControlScriptId(character)) {
            needsSave = TRUE;
        }
        spawnId = slot->mSpawnId;
        if (spawnId >= mgr->mObjectSpawnCount) {
            needsSave = TRUE;
        }
    }
    kind = character->GetCharacterKind();
    if (kind == 2) {
        needsSave = TRUE;
        saved->mCharacters[entryIndex].mKindValue = func_0205978c_inline(character);
    } else if (kind == 3) {
        if ((*(u32 *) &character->mUnk_4a8 & 0x20) == 0) {
            needsSave = TRUE;
            *(u32 *) &saved->mCharacters[entryIndex].mKindValue = *(u32 *) &character->mUnk_4a8;
        }
    } else if (kind == 4) {
        needsSave = TRUE;
        *(u32 *) &saved->mCharacters[entryIndex].mKindValue = *(u32 *) &character->mUnk_4a8;
    } else if (kind == 5) {
        if (character->vfunc_c4() != 0) {
            needsSave = TRUE;
        }
        *(u32 *) &saved->mCharacters[entryIndex].mKindValue = character->vfunc_c4();
    }
    if (character->mUnk_46c > 0) {
        needsSave = TRUE;
    }
    if (character->mUnk_470 > 0) {
        needsSave = TRUE;
    }
    if (needsSave != 0) {
        saved->mCharacters[entryIndex].mSpawnId = spawnId;
        saved->mCharacters[entryIndex].mCharacterId = character->GetCharacterId();
        position = character->vfunc_130();
        saved->mCharacters[entryIndex].mPosition.x = position->x;
        saved->mCharacters[entryIndex].mPosition.y = position->y;
        saved->mCharacters[entryIndex].mPosition.z = position->z;
        saved->mCharacters[entryIndex].mHeading = character->vfunc_138();
        saved->mCharacters[entryIndex].mKind = kind;
        saved->mCharacters[entryIndex].mSpawnCharacterId = character->mUnk_478;
        saved->mCharacters[entryIndex].mCharacterFlags = character->mCharacterFlags & 0x1de9e01f;
        saved->mCharacters[entryIndex].mTalkScriptId = character->mUnk_46c;
        saved->mCharacters[entryIndex].mScriptId = GetCharacterControlScriptId(character);
        saved->mCharacters[entryIndex].mTalkMessageId = character->mUnk_470;
        if (character->mUnk_468 != NULL) {
            character->mUnk_468->func_v8(&saved->mCharacters[entryIndex].mScriptControlState);
        }
        return TRUE;
    }
    return FALSE;
}

s32 Yakumono::GetSpawnId() {
    return mSpawnId;
}

s32 Yakumono::GetCharacterKind() {
    return 5;
}

s32 Item::GetSpawnId() {
    return mSpawnId;
}

s32 Item::GetCharacterKind() {
    return 6;
}

void SaveMapCharacters(MapSpawnMgr *mgr, Unk020519ccB *saved, Map *map) {
    u32 count = 0;
    u32 j;
    u32 k;
    s32 charIndex;
    Unk02003260A *character;
    Unk02003260A *noObject = NULL;
    Unk02003260A *noCharacter = NULL;
    saved->mRandomValue = mgr->mGeneListSeed;
    for (j = 0; j < mgr->mObjectSpawnCount; j++) {
        MapSpawnSlot *slot = &mgr->mObjectSlots[j];
        if (slot->mEnabled != 0) {
            CharacterHandle *handle = &slot->mCharacter;
            character = IsCharacterHandleValid(handle) != 0 ? handle->mCharacter : noObject;
            if (TrySaveCharacter(mgr, saved, count, &mgr->mObjectSlots[j], character) != 0) {
                count++;
            }
        }
    }
    for (k = mgr->mObjectSpawnCount; k < mgr->mUsedObjectSlotCount; k++) {
        MapSpawnSlot *slot = &mgr->mObjectSlots[k];
        if (slot->mEnabled != 0) {
            CharacterHandle *handle = &slot->mCharacter;
            character = IsCharacterHandleValid(handle) != 0 ? handle->mCharacter : NULL;
            if (TrySaveCharacter(mgr, saved, count, &mgr->mObjectSlots[k], character) != 0) {
                count++;
            }
        }
    }
    for (charIndex = 0; charIndex < mgr->mCharacterSlotCount; charIndex++) {
        MapSpawnSlot *slot = &mgr->mCharacterSlots[charIndex];
        if (slot->mEnabled != 0) {
            CharacterHandle *handle = &slot->mCharacter;
            character = IsCharacterHandleValid(handle) != 0 ? handle->mCharacter : noCharacter;
            if (TrySaveCharacter(mgr, saved, count, &mgr->mCharacterSlots[charIndex], character) != 0) {
                count++;
            }
        }
    }
    for (character = (Unk02003260A *) map->mCharacterList.mFirst; character != NULL;
         character = character->mNextCharacter) {
        if (character->GetSpawnId() == -1 && character->GetCharacterKind() == 2) {
            if (TrySaveCharacter(mgr, saved, count, NULL, character) != 0) {
                count++;
            }
        }
    }
    for (character = (Unk02003260A *) map->mPokemonList.mFirst; character != NULL;
         character = (Unk02003260A *) character->mUnk_490) {
        if (character->GetSpawnId() == -1) {
            if (character->GetCharacterKind() == 3) {
                if (TrySaveCharacter(mgr, saved, count, NULL, character) != 0) {
                    count++;
                }
            } else if (character->GetCharacterKind() == 4) {
                if (((UnkStruct_02007bc4 *) character)->vfunc_18c() == 255) {
                    if (TrySaveCharacter(mgr, saved, count, NULL, character) != 0) {
                        count++;
                    }
                }
            }
        }
    }
    for (character = *(Unk02003260A **) &map->mYakumonoList; character != NULL; character = character->mUnk_488) {
        if (character->GetSpawnId() == -1 && character->GetCharacterKind() == 5) {
            if (TrySaveCharacter(mgr, saved, count, NULL, character) != 0) {
                count++;
            }
        }
    }
    for (character = map->mItemList.mHead; character != NULL; character = character->mNextCharacter) {
        if (character->GetSpawnId() == -1 && character->GetCharacterKind() == 6) {
            if (TrySaveCharacter(mgr, saved, count, NULL, character) != 0) {
                count++;
            }
        }
    }
    saved->mCharacterCount = count;
}

void RestoreCharacter(Unk020519ccB *saved, u32 entryIndex, Unk02003260A *character) {
    u32 kind = saved->mCharacters[entryIndex].mKind;
    BOOL hadBit9;
    if (kind != character->GetCharacterKind()) {
        return;
    }
    hadBit9 = FALSE;
    if (kind == 2) {
        ((UnkStruct_02007bc4 *) character)->SetStatusValues(saved->mCharacters[entryIndex].mKindValue);
    } else if (kind == 3) {
        u32 flags = *(u32 *) &saved->mCharacters[entryIndex].mKindValue;
        if ((flags & 0x200) != 0) {
            flags &= ~0x200;
            hadBit9 = TRUE;
        }
        *(u32 *) &character->mUnk_4a8 = flags;
        ((Pokemon *) character)->ApplyPokemonFlags(*(u32 *) &character->mUnk_4a8);
    } else if (kind == 4) {
        u32 flags = *(u32 *) &saved->mCharacters[entryIndex].mKindValue;
        if ((flags & 0x200) != 0) {
            flags &= ~0x200;
            hadBit9 = TRUE;
        }
        *(u32 *) &character->mUnk_4a8 = flags;
        ((Pokemon *) character)->ApplyPokemonFlags(*(u32 *) &character->mUnk_4a8);
    } else if (kind == 5) {
        character->vfunc_c0(*(u32 *) &saved->mCharacters[entryIndex].mKindValue);
    }
    character->vfunc_128(&saved->mCharacters[entryIndex].mPosition);
    character->vfunc_134(saved->mCharacters[entryIndex].mHeading);
    character->mUnk_478 = saved->mCharacters[entryIndex].mSpawnCharacterId;
    if ((saved->mCharacters[entryIndex].mCharacterFlags & 0x4000) != 0 || hadBit9 != 0) {
        SetCharacterScriptHidden((Character *) character, 1);
    }
    character->mCharacterFlags =
        (character->mCharacterFlags & 0xe2161fe0) | saved->mCharacters[entryIndex].mCharacterFlags;
    character->mUnk_46c = saved->mCharacters[entryIndex].mTalkScriptId;
    if (saved->mCharacters[entryIndex].mScriptId != 0) {
        SetCharacterScript(gCharacterMgr, character, saved->mCharacters[entryIndex].mScriptId);
        character->mUnk_468->func_v9(&saved->mCharacters[entryIndex].mScriptControlState);
    }
    character->mUnk_470 = saved->mCharacters[entryIndex].mTalkMessageId;
}

void RestoreSlotCharacter(MapSpawnSlot *slot, Unk020519ccB *saved, u32 entryIndex, Map *map) {
    Unk02003260A *character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
    if (character != NULL) {
        RestoreCharacter(saved, entryIndex, character);
    }
}

Unk02003260A *CreateSavedCharacter(MapSpawnMgr *mgr, Unk020519ccB *saved, u32 entryIndex, Map *map, s32 spawnId) {
    Unk02003260A *character;
    s32 mapId = spawnId != -1 ? map->mMapId : 0;
    if (saved->mCharacters[entryIndex].mKind == 2) {
        Unk02003260D params;
        params.mPlayerKind = 2;
        params.mRideKind = 0;
        __clear(&params.mClearedStatusValues, 12);
        params.mStatusValues = params.mClearedStatusValues;
        params.mPlayerIndex = -1;
        params.mHeading = saved->mCharacters[entryIndex].mHeading;
        params.mPosition.x = saved->mCharacters[entryIndex].mPosition.x;
        params.mPosition.y = saved->mCharacters[entryIndex].mPosition.y;
        params.mPosition.z = saved->mCharacters[entryIndex].mPosition.z;
        params.mCharacterIndex = -1;
        params.mSpawnId = -1;
        params.mPlayerIdOrDataIndex = saved->mCharacters[entryIndex].mCharacterId;
        character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Player(&params, map);
    } else if (saved->mCharacters[entryIndex].mKind == 3) {
        PokemonSpawnParams params;
        params.mSpecies = saved->mCharacters[entryIndex].mCharacterId;
        params.mKind = 0;
        params.mPokemonFlags = 0;
        params.mPosition = saved->mCharacters[entryIndex].mPosition;
        params.mHeading = saved->mCharacters[entryIndex].mHeading;
        params.mUnk_1c = 0;
        params.mUnk_20 = 1;
        params.mSpawnMapId = mapId;
        params.mSpawnId = spawnId;
        params.mPartyIndex = 1;
        params.mUnk_2c = 0;
        params.mUnk_2a = 0;
        character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    } else if (saved->mCharacters[entryIndex].mKind == 4) {
        PokemonSpawnParams params;
        params.mSpecies = saved->mCharacters[entryIndex].mCharacterId;
        params.mKind = 1;
        params.mPokemonFlags = 0;
        params.mPosition = saved->mCharacters[entryIndex].mPosition;
        params.mHeading = saved->mCharacters[entryIndex].mHeading;
        params.mUnk_1c = 0;
        params.mUnk_20 = 1;
        params.mSpawnMapId = 0;
        params.mSpawnId = -1;
        params.mPartyIndex = 0;
        params.mUnk_2c = 0;
        params.mUnk_2a = 0;
        character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Pokemon(&params, map);
    } else if (saved->mCharacters[entryIndex].mKind == 5) {
        MapObjectSpawnParams params;
        params.mObjectId = saved->mCharacters[entryIndex].mCharacterId;
        params.mPosition.x = saved->mCharacters[entryIndex].mPosition.x;
        params.mPosition.y = saved->mCharacters[entryIndex].mPosition.y;
        params.mPosition.z = saved->mCharacters[entryIndex].mPosition.z;
        params.mSpawnMapId = 0;
        params.mSpawnId = -1;
        character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Yakumono(&params, map);
    } else if (saved->mCharacters[entryIndex].mKind == 6) {
        MapObjectSpawnParams params;
        params.mObjectId = saved->mCharacters[entryIndex].mCharacterId;
        params.mPosition.x = saved->mCharacters[entryIndex].mPosition.x;
        params.mPosition.y = saved->mCharacters[entryIndex].mPosition.y;
        params.mPosition.z = saved->mCharacters[entryIndex].mPosition.z;
        params.mSpawnMapId = 0;
        params.mSpawnId = -1;
        character = (Unk02003260A *) new (TakeFreeCharacter(gCharacterMgr)) Item(&params, map, NULL);
    }
    RestoreCharacter(saved, entryIndex, character);
    return character;
}

void RestoreMapCharacters(MapSpawnMgr *mgr, Unk020519ccB *saved, Map *map) {
    u32 i;
    s32 j;
    s32 spawnId;
    Unk02003260A *character;
    MapSpawnSlot *slot;
    Unk02003260A *noCharacter = NULL;
    for (i = 0; i < saved->mCharacterCount; i++) {
        spawnId = saved->mCharacters[i].mSpawnId;
        if (spawnId == -1) {
            CreateSavedCharacter(mgr, saved, i, map, -1);
        } else if (spawnId < SPAWN_ID_CHARACTER_BASE) {
            if (spawnId < mgr->mObjectSpawnCount) {
                slot = &mgr->mObjectSlots[spawnId];
                character = IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : noCharacter;
                if (character != NULL) {
                    if (character != NULL) {
                        character->vfunc_04();
                    }
                }
                UpdateObjectSpawnSlot(&mgr->mObjectSlots[spawnId], mgr, &mgr->mObjectSpawns[spawnId], map, 1);
                RestoreSlotCharacter(&mgr->mObjectSlots[spawnId], saved, i, map);
            } else {
                SetSpawnSlotCharacter(mgr, CreateSavedCharacter(mgr, saved, i, map, spawnId), spawnId);
            }
        } else {
            for (j = 0; j < mgr->mCharacterSlotCount; j++) {
                if (spawnId == mgr->mCharacterSlots[j].mSpawnId) {
                    slot = &mgr->mCharacterSlots[j];
                    character =
                        IsCharacterHandleValid(&slot->mCharacter) != 0 ? slot->mCharacter.mCharacter : noCharacter;
                    if (character != NULL) {
                        if (character != NULL) {
                            character->vfunc_04();
                        }
                    }
                    UpdateCharacterSpawnSlot(&mgr->mCharacterSlots[j], mgr, map, 0, 1);
                    RestoreSlotCharacter(&mgr->mCharacterSlots[j], saved, i, map);
                }
            }
        }
    }
}

void AdvanceSpawnGeneConditions(MapSpawnMgr *mgr, Map *map) {
    AdvanceGeneConditions(&mgr->mGeneConditions, map);
}

void UpdateSpawnSlots(MapSpawnMgr *mgr, Map *map, s32 ignoreScreen) {
    u32 i;
    s32 j;
    for (i = 0; i < mgr->mObjectSpawnCount; i++) {
        if (mgr->mObjectSlots[i].mEnabled != 0) {
            UpdateObjectSpawnSlot(&mgr->mObjectSlots[i], mgr, &mgr->mObjectSpawns[i], map, 0);
        }
    }
    for (j = 0; j < mgr->mCharacterSlotCount; j++) {
        if (mgr->mCharacterSlots[j].mEnabled != 0) {
            UpdateCharacterSpawnSlot(&mgr->mCharacterSlots[j], mgr, map, ignoreScreen, 0);
        }
    }
}

MapObjectSpawn *GetObjectSpawn(MapSpawnMgr *mgr, s32 spawnId) {
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return &mgr->mObjectSpawns[spawnId];
    }
    return NULL;
}

BOOL IsYakumonoSpawn(MapSpawnMgr *mgr, s32 spawnId) {
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        if (mgr->mObjectSpawns != NULL) {
            if (mgr->mObjectSpawns[spawnId].mKind == SPAWN_KIND_YAKUMONO) {
                return TRUE;
            }
            return FALSE;
        }
    } else {
        if (mgr->mCharacterSpawns != NULL) {
            if (mgr->mCharacterSpawns[spawnId - SPAWN_ID_CHARACTER_BASE].mYakumonoId != 0) {
                return TRUE;
            }
            return FALSE;
        }
    }
    return FALSE;
}

s32 TakeObjectSpawnSlot(MapSpawnMgr *mgr) {
    u32 slotIndex = mgr->mUsedObjectSlotCount;
    if (slotIndex < mgr->mObjectSlotCount) {
        mgr->mObjectSlots[slotIndex].mEnabled = 1;
        mgr->mUsedObjectSlotCount++;
        return slotIndex;
    }
    return -1;
}

s32 EnableObjectSpawnSlot(MapSpawnMgr *mgr, u32 slotIndex) {
    if (slotIndex < mgr->mObjectSlotCount) {
        if (mgr->mUsedObjectSlotCount <= slotIndex) {
            mgr->mUsedObjectSlotCount = slotIndex + 1;
        }
        mgr->mObjectSlots[slotIndex].mEnabled = 1;
        return slotIndex;
    }
    return -1;
}

s32 FindSpawnId(MapSpawnMgr *mgr, Unk02003260A *character) {
    u32 i;
    s32 j;
    Unk02003260A *noCharacter = NULL;
    for (i = 0; i < mgr->mUsedObjectSlotCount; i++) {
        MapSpawnSlot *objectSlot = &mgr->mObjectSlots[i];
        Unk02003260A *held =
            IsCharacterHandleValid(&objectSlot->mCharacter) != 0 ? objectSlot->mCharacter.mCharacter : noCharacter;
        if (character == held) {
            return i;
        }
    }
    for (j = 0; j < mgr->mCharacterSlotCount; j++) {
        MapSpawnSlot *characterSlot = &mgr->mCharacterSlots[j];
        Unk02003260A *held = IsCharacterHandleValid(&characterSlot->mCharacter) != 0
                                 ? characterSlot->mCharacter.mCharacter
                                 : noCharacter;
        if (character == held) {
            MapSpawnSlot *found = &mgr->mCharacterSlots[j];
            PlayerSpawn *playerSpawn = mgr->mCharacterSlots[j].mPlayerSpawn;
            CharacterSpawn *characterSpawn = found->mCharacterSpawn;
            if (playerSpawn != NULL && mgr->mPlayerSpawns != NULL) {
                return (playerSpawn - mgr->mPlayerSpawns) + SPAWN_ID_CHARACTER_BASE;
            }
            if (characterSpawn != NULL && mgr->mCharacterSpawns != NULL) {
                return (characterSpawn - mgr->mCharacterSpawns) + SPAWN_ID_CHARACTER_BASE;
            }
            return -1;
        }
    }
    return -1;
}

Unk02003260A *GetSpawnedCharacter(MapSpawnMgr *mgr, s32 spawnId) {
    Unk02003260A *character;
    s32 i;
    s32 count;
    if (spawnId < 0) {
        character = NULL;
    } else if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        MapSpawnSlot *objectSlot = &mgr->mObjectSlots[spawnId];
        if (IsCharacterHandleValid(&objectSlot->mCharacter) != 0) {
            character = objectSlot->mCharacter.mCharacter;
        } else {
            character = NULL;
        }
    } else {
        character = NULL;
        i = 0;
        count = mgr->mCharacterSlotCount;
        for (; i < count; i++) {
            MapSpawnSlot *slot = &mgr->mCharacterSlots[i];
            MapSpawnSlot *slots = mgr->mCharacterSlots;
            if (spawnId == slot->mSpawnId) {
                character = IsCharacterHandleValid(&slots[i].mCharacter) != 0 ? slot->mCharacter.mCharacter : NULL;
                break;
            }
        }
    }
    return character;
}

void SetSpawnSlotCharacter(MapSpawnMgr *mgr, Unk02003260A *character, s32 spawnId) {
    s32 i;
    if (spawnId >= 0) {
        if (spawnId < SPAWN_ID_CHARACTER_BASE) {
            SetCharacterHandle(&mgr->mObjectSlots[spawnId].mCharacter, character);
        } else {
            for (i = 0; i < mgr->mCharacterSlotCount; i++) {
                MapSpawnSlot *slot = &mgr->mCharacterSlots[i];
                if (spawnId == slot->mSpawnId) {
                    SetCharacterHandle(&slot->mCharacter, character);
                }
            }
        }
    }
}

// Returns the id of the spawn entry with this character id (a gene list entry gives its row), else 0
s32 FindSpawnTypeId(MapSpawnMgr *mgr, u32 characterId) {
    u32 i;
    s32 j;
    CharacterSpawn *spawn;
    for (i = 0; i < mgr->mObjectSpawnCount; i++) {
        if (characterId == *(const u16 *) &mgr->mObjectSpawns[i].mCharacterId) {
            return mgr->mObjectSpawns[i].mId;
        }
    }

    for (j = 0; j < mgr->mCharacterSpawnCount; j++) {
        spawn = (CharacterSpawn *) &mgr->mCharacterSpawns[(u32) j];
        if (characterId == spawn->mCharacterId) {
            if (mgr->mCharacterSpawns[j].mPlayerId != 0) {
                return mgr->mCharacterSpawns[j].mPlayerId;
            }
            if (mgr->mCharacterSpawns[j].mPokemonId != 0) {
                return mgr->mCharacterSpawns[j].mPokemonId;
            }
            if (mgr->mCharacterSpawns[j].mYakumonoId != 0) {
                return mgr->mCharacterSpawns[j].mYakumonoId;
            }
            if (mgr->mCharacterSpawns[j].mItemId != 0) {
                return mgr->mCharacterSpawns[(u32) j].mItemId;
            }
            return 0;
        }
    }

    return 0;
}

s32 GetSpawnTalkMessageId(MapSpawnMgr *mgr, s32 spawnId) {
    s32 i;
    CharacterSpawn *spawns;
    s32 messageId = 0;
    GameData *gameData;
    if (spawnId == -1) {
        return messageId;
    }
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return messageId;
    }
    i = spawnId - SPAWN_ID_CHARACTER_BASE;
    if (mgr->mPlayerSpawns != NULL) {
        return mgr->mPlayerSpawns[i].mTalkMessageId;
    }
    spawns = mgr->mCharacterSpawns;
    if (spawns != NULL) {
        gameData = gGameData;
        if (gameData->mPlayerRecords[gameData->mPlayerRecordIndices[gameData->mLocalPlayerIndex]].mPlayerKind == 0 &&
                spawns[i].mTalkMessageId != 0 ||
            spawns[i].mAltTalkMessageId == 0) {
            return spawns[i].mTalkMessageId;
        }
        return spawns[i].mAltTalkMessageId;
    }
    return messageId;
}

s32 GetCharacterTalkMessageId(MapSpawnMgr *mgr, Unk02003260A *character) {
    return GetSpawnTalkMessageId(mgr, FindSpawnId(mgr, character));
}

s32 GetSpawnTalkScriptId(MapSpawnMgr *mgr, s32 spawnId) {
    s32 scriptId = 0;
    s32 i;
    if (spawnId == -1) {
        return scriptId;
    }
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return scriptId;
    }
    i = spawnId - SPAWN_ID_CHARACTER_BASE;
    if (mgr->mPlayerSpawns != NULL) {
        return mgr->mPlayerSpawns[i].mTalkScriptId;
    }
    if (mgr->mCharacterSpawns != NULL) {
        scriptId = mgr->mCharacterSpawns[i].mTalkScriptId;
    }
    return scriptId;
}

s32 GetCharacterTalkScriptId(MapSpawnMgr *mgr, Unk02003260A *character) {
    return GetSpawnTalkScriptId(mgr, FindSpawnId(mgr, character));
}

// Marks the slot so a gene list spawn draws a new Pokemon, and counts the capture for the gene conditions
void SetSpawnCaptured(MapSpawnMgr *mgr, Unk02003260A *character, s32 spawnId) {
    s32 geneRow = 0;
    if (spawnId >= 0) {
        if (spawnId < SPAWN_ID_CHARACTER_BASE) {
            if (mgr->mObjectSpawns[spawnId].mKind == SPAWN_KIND_GENE_LIST) {
                geneRow = mgr->mObjectSpawns[spawnId].mId;
            }
            mgr->mObjectSlots[spawnId].mNeedsRepick = 1;
        } else {
            s32 i;
            u16 count = mgr->mCharacterSlotCount;
            for (i = geneRow; i < count; i++) {
                MapSpawnSlot *slot = &mgr->mCharacterSlots[i];
                if (spawnId == slot->mSpawnId) {
                    slot->mNeedsRepick = 1;
                    break;
                }
            }
        }
    }
    AddGeneConditionHits(&mgr->mGeneConditions, character, geneRow);
}

u8 func_020589d4(MapSpawnMgr *mgr, s32 spawnId) {
    if (spawnId == -1) {
        return 255;
    }
    if (spawnId < SPAWN_ID_CHARACTER_BASE) {
        return mgr->mObjectSpawns[spawnId].mUnk_08;
    }
    return 255;
}

s32 GetMapFgmScaledVolume(MapFgmHandle *handle) {
    MapFgmList *list = handle->mList;
    if (list != NULL) {
        s32 volume = (handle->mVolume * list->mVolume) >> 7;
        if (volume < 0) {
            return 0;
        }
        if (volume > 127) {
            return 127;
        }
        return volume;
    }
    return handle->mVolume;
}

s32 MapFgmHandle::Play(s32 soundId) {
    TryAddMapFgmHandle(this);
    if (HSN::FgmHandle::Play(soundId) != 0) {
        HSN::FgmHandle::SetVolume(GetMapFgmScaledVolume(this));
        return TRUE;
    }
    return FALSE;
}

s32 MapFgmHandle::Replay(s32 soundId) {
    TryAddMapFgmHandle(this);
    if (HSN::FgmHandle::Replay(soundId) != 0) {
        HSN::FgmHandle::SetVolume(GetMapFgmScaledVolume(this));
        return TRUE;
    }
    return FALSE;
}

void RefreshMapFgmVolume(MapFgmHandle *handle) {
    handle->HSN::FgmHandle::SetVolume(GetMapFgmScaledVolume(handle));
}

void MapFgmHandle::SetVolume(s32 volume) {
    BOOL changed = TryAddMapFgmHandle(this);
    if (mVolume != volume) {
        mVolume = volume;
        changed = TRUE;
    }
    if (changed != 0) {
        RefreshMapFgmVolume(this);
    }
}

s32 GetMapFgmVolume(MapFgmHandle *handle) {
    return handle->mVolume;
}

MapFgmList *GetMapFgmList() {
    return gMapFgmList;
}

BOOL TryAddMapFgmHandle(MapFgmHandle *handle) {
    if (handle->mList == NULL && gMapFgmList != NULL) {
        AddMapFgmHandle(GetMapFgmList(), handle);
        return TRUE;
    }
    return FALSE;
}

void RemoveMapFgmHandleFromList(MapFgmHandle *handle) {
    if (handle->mList) {
        RemoveMapFgmHandle(handle->mList, handle);
    }
}

MapFgmList *gMapFgmList;

MapFgmList::~MapFgmList() {
    if (gMapFgmList == this) {
        gMapFgmList = NULL;
    }
    while (mHead != NULL) {
        RemoveMapFgmHandle(this, mHead);
    }
}

void SetMapFgmListVolume(MapFgmList *list, s32 volume) {
    MapFgmHandle *handle;
    if (list->mVolume != volume) {
        list->mVolume = volume;
        handle = list->mHead;
        while (handle != NULL) {
            RefreshMapFgmVolume(handle);
            handle = handle->mNextHandle;
        }
    }
}

void AddMapFgmHandle(MapFgmList *list, MapFgmHandle *handle) {
    handle->mPrevHandle = NULL;
    handle->mNextHandle = list->mHead;
    if (handle->mNextHandle != NULL) {
        handle->mNextHandle->mPrevHandle = handle;
    }
    handle->mList = list;
    list->mHead = handle;
}

int RemoveMapFgmHandle(MapFgmList *list, MapFgmHandle *handle) {
    if (handle->mPrevHandle != NULL) {
        handle->mPrevHandle->mNextHandle = handle->mNextHandle;
    }
    if (handle->mNextHandle != NULL) {
        handle->mNextHandle->mPrevHandle = handle->mPrevHandle;
    }
    if (list->mHead == handle) {
        list->mHead = handle->mNextHandle;
    }
    handle->mNextHandle = NULL;
    handle->mPrevHandle = NULL;
    handle->mList = NULL;
    return 0;
}

inline MapFgmHandle::~MapFgmHandle() {
    RemoveMapFgmHandleFromList(this);
}
